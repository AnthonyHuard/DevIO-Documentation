---
module: Sigfox V2
version: '2.0'
executable: DevIOIESigFoxV2.exe
kit: setup_DevIOIESigFoxV2
famille: à valider
revisions:
  - date: 2024-03
    auteur: TECHNILOG
    modification: Mise à jour majeure du document
    version: '1.0'
  - date: 2025-10
    auteur: TECHNILOG
    modification: Gestion du sendSni pour les callbacks
    version: '1.1'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Fichier d'arguments <IE>_Arg.dvo, options -ACT et -PROXY, callbacks BIDIR avec -CBS, arguments manquants
    version: '1.2'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Mise au gabarit commun ; paramètres extraits du code DevI/O 17.5
    version: '2.0'
---

# Documentation DevIO — Interface d'échanges Sigfox V2

*Interface d'échanges Sigfox V2 — DevI/O 17.5.*

## 1. Présentation

L'interface d'échanges Sigfox V2 (`DevIOIESigFoxV2.exe`) fait dialoguer le serveur DevI/O avec le backend Sigfox au travers de son API REST v2 (URL par défaut `https://api.sigfox.com/v2/`, argument `-BASEURL`). Une interface d'échanges est associée à un « API access » du backend Sigfox, dont l'identifiant et le mot de passe sont passés par `-USER` et `-PWD`.

L'interface assure :

- la lecture des historiques des messages des capteurs (sondes) par l'API ;
- la lecture en temps réel des informations contractuelles de chaque capteur (bloc `INFO`) ;
- la réception des messages par callbacks HTTP, au moyen d'un serveur HTTP interne (`TechnilogHttpServer.dll`) ;
- les messages descendants (downlink) vers les capteurs qui les acceptent ;
- l'autodécouverte : création des blocs, données et historiques à partir d'un fichier d'import, et mise à jour correspondante du backend (device types, capteurs, callbacks).

Le décodage des trames de chaque modèle de capteur est réalisé par la DLL commune `IoTDecoderDLL.dll`. Les modèles de capteurs et les données qu'ils produisent sont décrits dans [Données IoT — Formats par fournisseur](../Références/dataIoT.md).

**Remarque** : l'interface ne vérifie pas le certificat du serveur HTTPS (options libcurl `CURLOPT_SSL_VERIFYPEER` et `CURLOPT_SSL_VERIFYHOST` à 0, HttpRequest.cpp:66-72).

## 2. Prérequis

Le kit `setup_DevIOIESigFoxV2` installe dans le répertoire `Bin` de DevI/O (setup_DevIOIESigFoxV2.iss:14-24) :

- `DevIOIESigFoxV2.exe` : l'interface d'échanges ;
- `IoTDecoderDLL.dll` : les décodeurs et encodeurs des modèles de capteurs ;
- `TechnilogHttpServer.dll` : le serveur HTTP de réception des callbacks ;
- `libcurl.dll` : le client HTTP ;
- `cryptopp.dll` : le déchiffrement utilisé par certains décodeurs ;
- `sqlite3.dll` : la base locale des paramètres des capteurs.

Il faut également :

- un « API access » du backend Sigfox (identifiant et mot de passe) ;
- un accès sortant vers l'URL `-BASEURL`, directement ou au travers du proxy `-PROXY` ;
- pour recevoir les callbacks, une URL `-BACKURL` joignable depuis le backend Sigfox et redirigée vers le point d'écoute de l'interface (`-LISTEN`, ou `-BACKURL` à défaut).

L'interface crée et utilise les fichiers suivants dans le répertoire de la base de données DevI/O (voir le chapitre 9) :

- `SQLite_<Nom>.db` et `SQLite_<Nom>_backup.db` : base locale des paramètres des capteurs (Interface.cpp:311-316 ; DataBase.cpp:27) ;
- `<Nom>_Arg.dvo` : fichier d'arguments facultatif (Interface.cpp:268-304) ;
- `Http.dvo` : clé ajoutée aux callbacks (Interface.cpp:382-402) ;
- `MiscApis.dvo` : contexte de la reprise des callbacks en erreur (Interface.cpp:403-434).

`<Nom>` est le nom interne de l'interface, reçu par l'argument `-NAME` que le serveur DevI/O construit en accolant son propre nom et le mnémonique de l'interface (InterfaceEquipement.c:265-275).

## 3. Principe de fonctionnement

### 3.1 Connexion des équipements

Il n'y a pas de connexion au sens classique : la connexion d'un équipement est logique et immédiate (ActionConnect.cpp:42-65). Les paramètres de l'équipement (`-ETYPE`, `-BIDIR`, `-ONE`, `-FORCEONE`) sont lus à ce moment (Equipment.cpp:311-320 ; ActionConnect.cpp:44-45).

Un équipement connecté est surveillé par le délai d'inactivité `-IT` (60 s par défaut) : chaque réponse HTTP 200 relance ce délai ; à son échéance, l'interface signale une déconnexion non sollicitée au serveur (Equipment.cpp:214-222, 269-300). Un équipement connecté par la réception d'un callback reçoit un délai de 10 s (EventCallBack.cpp:143-146).

Toutes les requêtes vers le backend sont authentifiées en HTTP Basic avec `-USER` et `-PWD` (HttpRequest.cpp:74-80). Le temps d'attente de réponse de l'équipement, s'il n'est pas nul, est appliqué à chaque requête, en millisecondes (HttpRequest.cpp:82-87). En cas d'erreur de transport ou de réponse sans code HTTP, la requête est relancée jusqu'au nombre de réessais de l'équipement, sauf si le code est 429 ; au-delà, l'équipement est déconnecté (ActionHttp.cpp:41-55).

### 3.2 Lecture des données temps réel

Seuls les blocs dont l'adresse se termine par `_INFO` ou `_DOWNLINK` sont lus (ActionReadData.cpp:57-155) ; tout autre suffixe est refusé (`DEVIO_BAD_PARAMETERS`).

La lecture d'un bloc `INFO` interroge l'API `devices/<deviceID>` (ActionReadData.cpp:95). Pour limiter le nombre de requêtes, elle n'est pas effectuée (ActionReadData.cpp:69-115) :

- en lecture périodique ;
- pour un équipement connecté par un appel entrant (callback) ;
- si la valeur a moins de 3600 s ;
- si une liaison descendante est en attente pour l'équipement ;
- si l'équipement a reçu des callbacks et que le capteur n'en fait pas partie.

La lecture d'un bloc `DOWNLINK` est décrite au paragraphe 3.4.

### 3.3 Lecture des historiques

L'historique d'un capteur (adresse `<deviceID>_H`) est lu par l'API `devices/<deviceID>/messages`, à partir de l'horodatage mémorisé dans le contexte de l'historique (paramètre `since`). Sans contexte, `-MAXD` limite la profondeur de la lecture en jours (ActionReadHistorical.cpp:100-140). Les pages suivantes sont demandées à 1 s d'intervalle (ActionReadHistorical.cpp:172-210), puis les messages sont décodés par le décodeur du modèle, déduit de l'adresse du bloc de la donnée (`<deviceID>_<Modèle>`, ActionReadHistorical.cpp:69-80, 229-256). Les paramètres du capteur mémorisés dans la base locale (colonne `parameters` du fichier d'import) sont transmis au décodeur (ActionReadHistorical.cpp:241-245).

### 3.4 Écriture et liaison descendante

L'interface ne transmet pas immédiatement les écritures au backend (ActionWriteData.cpp:70-78), à une exception près : l'écriture d'une donnée booléenne de sortie d'adresse `EnableCallBack_<deviceTypeId>_<callbackId>` active ou désactive le callback correspondant du backend (ActionWriteData.cpp:47-67).

Les messages descendants sont envoyés en réponse aux callbacks `BIDIR` qui demandent un acquittement (`ack` à `true`) : l'interface mémorise la demande, puis, à la lecture suivante du bloc `DOWNLINK` du capteur, encode les valeurs des données du bloc avec le modèle `-M` du bloc et répond au callback (ActionReadData.cpp:117-150 ; EventCallBack.cpp:157-182). Sans valeur à envoyer, la réponse est le code HTTP 204. Un callback `BIDIR` sans demande d'acquittement reçoit directement la réponse 204 (EventCallBack.cpp:185-189).

**Remarque** : les valeurs écrites dans le bloc `DOWNLINK` doivent donc être conservées par le serveur DevI/O jusqu'à la lecture du bloc. C'est le rôle de l'argument commun `-OVERWRITE`, traité par le serveur DevI/O (readwritedata.c:2807-2813) et non par l'interface ; le catalogue DevI/O Studio le déclare comme option constante de cette interface (`ConstantOptions="-OVERWRITE"`).

### 3.5 Callbacks

Si `-LISTEN` ou, à défaut, `-BACKURL` est renseigné, l'interface démarre un serveur HTTP (TechnilogHttpServer.dll) à l'écoute de cette URL et le redémarre s'il s'arrête (Interface.cpp:547-593). Le serveur n'accepte que des requêtes `POST` de type `application/json` dont le chemin contient `UPLINK`, `BIDIR` ou `ACKNOWLEDGE` (SimpleHTTPServer.cs:308-401).

À l'autodécouverte, l'interface crée dans le backend les callbacks qui pointent vers `-BACKURL` suivi de `UPLINK`, `BIDIR` ou `ACKNOWLEDGE` (ActionDiscovery.cpp:1690-1865 ; ActionDiscoveryReOrg.cpp:381-645). Si le fichier `Http.dvo` existe, sa première ligne est ajoutée à ces callbacks dans l'en-tête HTTP `API-KEY` (ActionDiscovery.cpp:1748-1754).

**Remarque** : le serveur HTTP de `TechnilogHttpServer.dll` ne contrôle pas la valeur de l'en-tête `API-KEY` (SimpleHTTPServer.cs:275-401).

À la réception d'un callback (EventCallBack.cpp:50-212) :

- l'équipement destinataire est celui dont l'adresse est le champ `deviceType` du message ; en mode un capteur par équipement (`-ONE`), c'est l'identifiant du capteur (champ `device`) ; pour les callbacks créés en mode réorganisation (`-BID`), l'adresse est retrouvée dans la base locale à partir du capteur ;
- si l'équipement n'est pas connecté, l'interface demande au serveur une connexion non sollicitée ;
- sauf avec `-NUD`, le message est décodé et les valeurs sont transmises au serveur DevI/O (ActionUnsollData.cpp ; ActionAcknowledgeUnsollData.cpp).

Avec `-CBS` supérieur à 0, l'autodécouverte crée un callback de service DATA_ADVANCED au lieu du callback de données UPLINK (ActionDiscovery.cpp:1661-1666, 1690-1757). Dans ce cas, un callback `BIDIR` sans demande d'acquittement, créé en mode réorganisation (en-tête `Model`), n'est pas décodé : le message est traité à la réception du callback DATA_ADVANCED (EventCallBack.cpp:102-110).

### 3.6 Reprise des callbacks en erreur

Si `-MISC` est supérieur à 0 et `-GRP` renseigné, l'interface interroge toutes les `-MISC` minutes l'API `groups/<GRP>/callbacks-not-delivered` (Interface.cpp:626-645 ; ActionMiscApi.cpp:44-66). Les callbacks non délivrés dont l'URL se termine par `/BIDIR`, `/UPLINK` ou `/ACKNOWLEDGE` sont rejoués comme s'ils avaient été reçus. L'horodatage du plus récent est mémorisé dans `MiscApis.dvo` ; sans ce contexte, `-MAXD` limite la profondeur de la première reprise.

### 3.7 Proxy

L'adresse donnée par `-PROXY` est appliquée à toutes les requêtes vers le backend (option libcurl `CURLOPT_PROXY`, HttpRequest.cpp:101-106). Sans `-PROXY`, l'interface ne positionne aucun proxy ; la prise en compte d'une variable d'environnement système (`all_proxy`) relève de libcurl et n'est pas établie par le code de l'interface [à confirmer].

### 3.8 Fichier d'arguments `<Nom>_Arg.dvo`

À l'initialisation, si le fichier `<Base>\<Nom>_Arg.dvo` existe et que sa première ligne n'est pas vide, l'interface relit ses arguments dans cette ligne (Interface.cpp:268-304), ce qui permet de dépasser la longueur du champ Arguments de l'interface. Le format et les règles de priorité sont décrits au paragraphe 9.1.

## 4. Configuration dans DevI/O Studio

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, `-SINGLEWRITE`, etc.)
sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 4.1 Interface d'échanges

L'interface d'échanges a un mnémonique libre et pointe sur l'exécutable `DevIOIESigFoxV2.exe`. Les arguments indispensables aux échanges avec le backend sont `-USER` et `-PWD` : l'interface démarre sans eux, mais ses requêtes partent alors avec un identifiant et un mot de passe vides (Interface.cpp:138-139, 182 ; HttpRequest.cpp:74-80).

![](<Images/SigfoxV2/interface-echanges.png>){width=604px}

L'identifiant et le mot de passe sont ceux de l'« API access » du backend Sigfox :

![](<Images/SigfoxV2/arguments-principaux.png>){width=546px}

Le temps d'attente de réponse et le nombre de réessais de l'interface ne servent que de valeurs initiales : à la connexion, ceux de l'équipement les remplacent (Equipment.cpp:86-88 ; ActionConnect.cpp:47).

#### Arguments de l'interface d'échanges

| Option | Valeur par défaut | Description |
|---|---|---|
| `-ACT` | sans valeur | Mode réorganisation (-BID) : les capteurs transférés le sont avec l'option `activable` à vrai (faux sans -ACT), et un capteur suspendu (état 6) présent dans l'autodécouverte n'est réactivé que si l'état de son jeton vaut 0 ou s'il n'a pas de jeton ; sans -ACT, tout capteur suspendu présent est réactivé (ActionDiscoveryReOrg.cpp:978-1000). |
| `-ALM` | sans valeur | Les enregistrements d'historique produits par les décodeurs Connit (TH, Pulse, TIC, LiveYellowTIC) sont de type alarme au lieu de mesure/état (DecoderFactory.cpp:145-157 ; DecoderConnit_TH.cpp:88, 194). Sans effet sur les autres décodeurs. |
| `-BACKURL` | chaîne vide | URL de base des callbacks que l'autodécouverte enregistre dans le backend ; l'interface y ajoute `UPLINK`, `BIDIR` ou `ACKNOWLEDGE` (ActionDiscovery.cpp:1699-1702, 1771-1774, 1835-1838). Si -LISTEN est vide, c'est aussi l'URL d'écoute du serveur HTTP interne (Interface.cpp:551-557). Sans -BID, aucun callback n'est créé ni aucune liaison descendante par fichier d'import gérée si -BACKURL est vide (ActionDiscovery.cpp:650-660). |
| `-BASEURL` | `https://api.sigfox.com/v2/` | URL de base de l'API REST du backend Sigfox, préfixée à toutes les requêtes HTTP de l'interface (client HTTP créé à l'initialisation, Interface.cpp:182). Sert aussi à interpréter les liens de pagination renvoyés par l'API (Action.cpp:161-171). |
| `-BID` | chaîne vide | Identifiant du serveur DevI/O pour la réorganisation du backend : non vide, l'autodécouverte range les capteurs dans des device types nommés `<Modèle>[<BID>]` au lieu d'un device type par équipement (EventDiscovery.cpp:52-55 ; ActionDiscoveryReOrg.cpp:107-110). |
| `-BIDIR` | sans valeur | En mode un capteur par équipement, l'autodécouverte crée le bloc DOWNLINK si -BIDIR figure à la fois dans les arguments de l'interface et dans les paramètres de l'équipement (ActionDiscovery.cpp:657-660). Lu aussi au niveau : Équipement. |
| `-CBD` | 0 | Callbacks de données avec métadonnées réseau : si supérieur à 0, le corps des callbacks de données contient `rssi` et, si -CBS vaut 0, l'autodécouverte crée la donnée `RSSI` (ActionDiscovery.cpp:619-623, 1786-1787). Non relu depuis `_Arg.dvo`. |
| `-CBS` | 0 | Callbacks de service DATA_ADVANCED. 0 : non utilisés. 1 : l'autodécouverte crée un callback DATA_ADVANCED (corps avec `lqi` et `seqNumber`) et les données `LNK_QUALITY` et `SEQUENCE_NUMBER`. 2 (ou plus) : en plus, champ `duplicates` et données `SNR` et `RSSI` (ActionDiscovery.cpp:605-617, 1690-1745). |
| `-FORCEONE` | sans valeur | Comme -ONE, mais le fichier d'import n'est jamais lu (ActionDiscovery.cpp:697-699) ; implique -ONE (Interface.cpp:130 ; Equipment.cpp:136). Lu aussi au niveau : Équipement. |
| `-GRP` | chaîne vide | Identifiant du groupe Sigfox. À l'autodécouverte, la recherche des device types est limitée à ce groupe et à ses sous-groupes (paramètres `groupIds=` et `deep=1`, ActionDiscovery.cpp:735-737). Obligatoire pour -MISC : sans -GRP, la reprise des callbacks en erreur n'est pas lancée (Interface.h:117-121). |
| `-IHDC` | sans valeur | Lu à l'initialisation dans les arguments de l'interface (Interface.cpp:257-259), mais la valeur n'est utilisée nulle part dans le code 17.5 : sans effet. |
| `-IT` | 60 | Délai d'inactivité d'un équipement, en secondes : sans réponse HTTP 200 pendant ce délai, l'interface signale une déconnexion non sollicitée (Equipment.cpp:269-300). 0 : pas de surveillance. Un équipement connecté par la réception d'un callback reçoit un délai de 10 s (EventCallBack.cpp:145). |
| `-LISTEN` | chaîne vide | URL d'écoute du serveur HTTP interne (TechnilogHttpServer.dll) qui reçoit les callbacks ; si elle est renseignée, elle remplace -BACKURL pour l'écoute seulement (Interface.cpp:551-557). Si -BACKURL et -LISTEN sont vides, le serveur HTTP n'est pas démarré. |
| `-LOG` | sans valeur | Active l'enregistrement des traces de l'interface dans des fichiers (DevIOScreenMsgLog, Interface.cpp:249). La valeur relue dans `_Arg.dvo` (Interface.cpp:279) l'est après cette activation : elle est sans effet sur la journalisation. |
| `-MAXD` | 0 | Profondeur, en jours, de la première lecture : sans contexte d'historique, seuls les messages des N derniers jours sont demandés (`since=`, ActionReadHistorical.cpp:110-128) ; même limite pour la première reprise -MISC (ActionMiscApi.cpp:55-63). 0 : pas de limite. |
| `-MAXR` | 0 | Nombre de jours : sans contexte de décodage mémorisé, un horodatage minimal (maintenant moins N jours) est transmis au décodeur lors de la lecture d'historique (ActionReadHistorical.cpp:235-245). Seuls les décodeurs Connit l'utilisent dans le code 17.5 (DecoderFactory.cpp:145-157). 0 : pas de limite. |
| `-MISC` | 0 | Période, en minutes, de la reprise des callbacks non délivrés du groupe -GRP (`groups/<GRP>/callbacks-not-delivered`), rejoués comme des callbacks reçus (Interface.cpp:626-645 ; ActionMiscApi.cpp:44-66). 0 ou -GRP absent : pas de reprise. |
| `-NG` | sans valeur | « No Garbage » (autodécouverte sans -BID) : le device type `GARBAGE_<contractId>` n'est ni recherché ni créé, les capteurs absents du fichier d'import ne lui sont pas transférés et le device type de l'équipement n'est pas supprimé quand la liste est vide (ActionDiscovery.cpp:825-860, 1055-1060). |
| `-NUD` | sans valeur | « No Unsolicited Data » : les messages reçus par callback ne sont pas décodés ni transmis au serveur DevI/O (EventCallBack.cpp:190-198). Les callbacks rejoués par -MISC restent traités. |
| `-ONE` | sans valeur | Un capteur par équipement : l'adresse de l'équipement est l'identifiant du capteur. Si le fichier d'import n'est pas fourni ou ne peut pas être ouvert, l'autodécouverte crée les blocs du seul capteur de modèle -ETYPE, sans dialogue avec le backend (ActionDiscovery.cpp:697-728). Les mnémoniques ne sont pas préfixés par l'identifiant du capteur. Lu aussi au niveau : Équipement. |
| `-PL` | sans valeur | Transmis aux décodeurs lors de l'autodécouverte (ActionDiscovery.cpp:641). Dans le code 17.5, seuls les décodeurs Connit (TH, Pulse, TIC, LiveYellowTIC) l'exploitent : ils créent dans le bloc DOWNLINK une donnée de trame brute `PAY_LOAD` à la place des données de commande détaillées (DecoderConnit_TH.cpp:1517-1520). |
| `-PROXY` | chaîne vide | Adresse du proxy utilisé pour les requêtes HTTP vers le backend (option libcurl CURLOPT_PROXY, HttpRequest.cpp:101-106). Non relu depuis `_Arg.dvo`. |
| `-PWD` | aucune | Mot de passe de l'« API access » Sigfox (authentification HTTP Basic, HttpRequest.cpp:74-80). Absent de la ligne de `_Arg.dvo`, la valeur de la ligne de commande est conservée. |
| `-SNI` | sans valeur | Valeur du champ `sendSni` des callbacks créés par l'autodécouverte (ActionDiscovery.cpp:1707, 1779, 1843). Non relu depuis `_Arg.dvo`. |
| `-USER` | aucune | Identifiant de l'« API access » Sigfox, utilisé en authentification HTTP Basic pour toutes les requêtes vers le backend (HttpRequest.cpp:74-80). Absent de la ligne de `_Arg.dvo`, la valeur de la ligne de commande est conservée. |
| `-VERBOSE` | sans valeur | Trace détaillée (mode verbeux libcurl) de chaque échange HTTP avec le backend, affichée sous la forme `HttpRequest Debug` (HttpRequest.cpp:108-129, 185-195). |

### 4.2 Équipements

L'adresse de l'équipement dépend du mode de fonctionnement :

- mode standard : nom du device type du backend Sigfox associé à l'équipement ; l'autodécouverte le crée s'il n'existe pas (ActionDiscovery.cpp:766-775, 880-897) ;
- mode un capteur par équipement (`-ONE`, `-FORCEONE`) : identifiant du capteur (ActionDiscovery.cpp:704 ; EventCallBack.cpp:112) ;
- mode réorganisation (`-BID`) : l'adresse sert de clé dans la base locale qui associe chaque capteur à son équipement (DataBase.cpp:122 ; EventCallBack.cpp:104).

L'interface n'utilise pas les canaux de communication des équipements ; dans l'exemple ci-dessous, le modèle d'équipement est associé au canal `_Ch_NULL`.

![](<Images/SigfoxV2/modele-equipement-sigfox.png>){width=604px}

#### Arguments de l'équipement

| Option | Valeur par défaut | Description |
|---|---|---|
| `-BIDIR` | sans valeur | En mode un capteur par équipement, l'autodécouverte crée le bloc DOWNLINK si -BIDIR figure à la fois dans les arguments de l'interface et dans les paramètres de l'équipement (ActionDiscovery.cpp:657-660). Lu aussi au niveau : Interface. |
| `-ETYPE` | aucune | Modèle du capteur en mode un capteur par équipement (-ONE, -FORCEONE) : sélectionne le décodeur utilisé pour créer les données à l'autodécouverte (ActionDiscovery.cpp:703). |
| `-FORCEONE` | sans valeur | Comme -ONE, mais le fichier d'import n'est jamais lu (ActionDiscovery.cpp:697-699) ; implique -ONE (Interface.cpp:130 ; Equipment.cpp:136). Lu aussi au niveau : Interface. |
| `-FR` | sans valeur | Lu dans les paramètres de l'équipement transmis à l'autodécouverte : mnémoniques des données créées en français (par exemple `Etat` au lieu de `State`, ActionDiscovery.cpp:436-511). |
| `-ONE` | sans valeur | Un capteur par équipement : l'adresse de l'équipement est l'identifiant du capteur. Si le fichier d'import n'est pas fourni ou ne peut pas être ouvert, l'autodécouverte crée les blocs du seul capteur de modèle -ETYPE, sans dialogue avec le backend (ActionDiscovery.cpp:697-728). Les mnémoniques ne sont pas préfixés par l'identifiant du capteur. Lu aussi au niveau : Interface. |
| `-KEY` | aucune | Clé de déchiffrement lue par les décodeurs KAMSTRUP-WM, KAMSTRUP-CMI4140, KAMSTRUP-OMS-LW-WM (DecoderKamstrup.cpp:84-85, 1724), SOFREL-TEMP… (DecoderSOFREL_IoT_SENSOR.cpp:34-35, 245) et DIEHL-IZAR-RC-IOT-LRW (DecoderIzarRcIotLrw.cpp:160-162, 1434-1482). Se place dans la colonne `parameters` du fichier d'import ou, en mode -ONE/-FORCEONE, dans les paramètres de l'équipement (ActionDiscovery.cpp:705). |
| `-FILE` | aucune | Décodeur DIEHL-IZAR-RC-IOT-LRW : chemin d'un fichier .ini de clés ; -KEY donne alors le nom de la section à lire. Sans -FILE, -KEY contient directement les clés (DecoderIzarRcIotLrw.cpp:1454-1482). |

#### Mots-clés de l'adresse de l'équipement

Sans objet.

### 4.3 Blocs

L'autodécouverte crée deux ou trois blocs par capteur ; leur adresse est `<deviceID>_<suffixe>` (ActionDiscovery.cpp:386-404, 514-529, 593-598) :

| Bloc | Adresse | Type | Périodicité | Rôle |
|---|---|---|---|---|
| principal | `<deviceID>_<Modèle>` | Entrée | 0 | données décodées des messages, alimentées par l'historique et les callbacks |
| informations | `<deviceID>_INFO` | Entrée | 3600000 ms | informations du capteur lues par l'API (paragraphe 3.2) |
| liaison descendante | `<deviceID>_DOWNLINK` | Entrée/Sortie | 1000 ms | commandes et acquittements des messages descendants, paramètres `-SINGLEWRITE -M <Modèle>` |

Le bloc `DOWNLINK` n'est créé que si le décodeur du modèle gère la liaison descendante et si, soit le fichier d'import demande un callback `BIDIR` et `-BACKURL` est renseigné, soit `-BIDIR` est présent dans les arguments de l'interface et dans les paramètres de l'équipement en mode un capteur par équipement (ActionDiscovery.cpp:591-592, 657-660). En mode un capteur par équipement, les mnémoniques des données ne sont pas préfixés par l'identifiant du capteur (ActionDiscovery.cpp:388-390).

Exemple de bloc principal pour un capteur de modèle UNABELL d'identifiant `4D7CA0` :

![](<Images/SigfoxV2/bloc-principal.png>){width=604px}

#### Arguments des blocs

| Option | Valeur par défaut | Description |
|---|---|---|
| `-M` | chaîne vide | Modèle du capteur, passé à l'encodeur de liaison descendante lors de la lecture du bloc DOWNLINK (ActionReadData.cpp:128-130). Écrit par l'autodécouverte dans les paramètres du bloc DOWNLINK (`-SINGLEWRITE -M <Modèle>`, ActionDiscovery.cpp:528). |

#### Mots-clés de l'adresse des blocs

Sans objet.

### 4.4 Données

L'adresse d'une donnée est `<deviceID>_<suffixe>` (IDecoder.cpp:215-224). Les données du bloc principal et du bloc `DOWNLINK` propres à chaque modèle sont décrites dans [Données IoT — Formats par fournisseur](../Références/dataIoT.md).

Données du bloc `INFO` (ActionDiscovery.cpp:403-511 ; ActionReadData.cpp:171-309), avec le mnémonique anglais puis français (`-FR`) :

| Suffixe d'adresse | Mnémonique | Format | Valeur |
|---|---|---|---|
| `LastMessage` | `LastMessage` / `DernierMessage` | ULONG | champ `lastCom` de l'API, en secondes depuis le 01/01/1970 |
| `State` | `State` / `Etat` | BYTE | champ `state` de l'API |
| `ComState` | `ComState` / `EtatCommunication` | BYTE | champ `comState` de l'API |
| `ActivationTime` | `ActivationTime` / `DureeActivation` | ULONG | champ `activationTime`, en secondes ; 0 si absent |
| `CreationTime` | `CreationTime` / `DureeCreation` | ULONG | champ `creationTime`, en secondes ; 0 si absent |
| `TokenState` | `TokenState` / `EtatJeton` | BYTE | champ `token.state` de l'API |
| `FreeMessages` | `FreeMessages` / `MessageLibreRestant` | INT | champ `token.freeMessages` ; -1 si absent |
| `TokenEnd` | `TokenEnd` / `FinJeton` | ULONG | champ `token.end`, en secondes ; 0 si absent |

Données ajoutées au bloc principal selon les arguments (ActionDiscovery.cpp:605-626) :

| Suffixe d'adresse | Mnémonique | Format | Condition |
|---|---|---|---|
| `LNK_QUALITY` | `LNK_QUALITY` / `QualiteSignal` | BYTE | `-CBS` 1 ou plus |
| `SEQUENCE_NUMBER` | `SEQUENCE_NUMBER` / `NUMERO_SEQUENCE` | ULONG | `-CBS` 1 ou plus |
| `SNR` | `NiveauSignalBruit` | DOUBLE | `-CBS` 2 ou plus |
| `RSSI` | `SignalStrengthIndicator` / `IndicateurForceSignal` | DOUBLE | `-CBS` 2 ou plus, ou `-CBS` 0 et `-CBD` 1 ou plus |
| `DOWNLINK_ALLOWED` | `DownlinkAllowed` / `LiaisonDescendanteValide` | BOOL | bloc `DOWNLINK` créé |

Lorsque le bloc `DOWNLINK` est créé, il contient en plus des données du modèle les données `DownlinkAck` (`AcquitTransmission`, BOOL), `DownlinkOverusage` (`QuotaQuotidien`, BOOL) et `InfoCode` (`StatutTransmission`, USHORT) (ActionDiscovery.cpp:534-568).

#### Paramètres des données

| Option | Valeur par défaut | Description |
|---|---|---|
| `-coeffA` | aucune | Coefficient A de la mise à l'échelle `A x valeur + B`, généré par l'autodécouverte à partir de la colonne `coeffA` du fichier d'import (ActionDiscovery.cpp:305-313, 629-645). Lu dans les paramètres des données d'index calculé par le décodeur ATIM ACW v2 (DecoderATIM_ACW_v2.cpp:1328-1335) et dans les paramètres du capteur par le décodeur ENLESS (DecoderEnless.cpp:422). |
| `-coeffB` | aucune | Coefficient B de la même mise à l'échelle, généré à partir de la colonne `coeffB` du fichier d'import ; lu comme -coeffA (DecoderATIM_ACW_v2.cpp:2333 ; DecoderEnless.cpp:2211). |

#### Mots-clés de l'adresse des données

Sans objet.

### 4.5 Historiques et alarmes

L'autodécouverte crée un historique par capteur, d'adresse et de mnémonique `<deviceID>_H`, avec le paramètre `-ALARMS`, lié aux données du bloc principal (ActionDiscovery.cpp:599-603).

![](<Images/SigfoxV2/historiques.png>){width=494px}

![](<Images/SigfoxV2/historiques-2.png>){width=604px}

#### Paramètres des historiques

Sans objet.

### 4.6 Arguments à classer

#### Arguments dont le niveau n'est pas établi par le code

Sans objet.

## 5. Autodécouverte et autoconfiguration

#### Arguments d'autodécouverte

| Option | Valeur par défaut | Description |
|---|---|---|
| `-SIGFOX` | aucune | Chemin complet du fichier d'import des capteurs. Construit par le module d'autodécouverte XML à partir de l'élément `Import` (`Tool="SIGFOX"`, `PathFile`) sous la forme `-SIGFOX "<PathFile>"` (TelyoXmlDiscoveryResponse.c:297) ; à défaut, les arguments de l'interface sont transmis (ImportDiscoveryUpdate.c:744-745). |

### 5.1 Demande d'autodécouverte

Ce n'est pas une autodécouverte au sens classique : les capteurs sont décrits par un fichier d'import, et l'interface met à jour le backend Sigfox en conséquence. L'équipement doit être connecté (ActionDiscovery.cpp:684-688).

Le chemin du fichier d'import est transmis par l'argument d'autodécouverte `-SIGFOX`. Le module d'autodécouverte XML le construit à partir de l'élément `Import` de la demande, sous la forme `-SIGFOX "<PathFile>"` (TelyoXmlDiscoveryResponse.c:289-299) :

```
<Import PathFile="D:\Discovery\Request\UNABELL.txt" Tool="SIGFOX"/>
```

### 5.2 Format du fichier d'import

Le fichier d'import est un fichier texte dont les colonnes sont séparées par des tabulations. La première ligne contient les noms des colonnes, les lignes suivantes un capteur chacune (ActionDiscovery.cpp:100-200). Les noms de colonnes sont sensibles à la casse.

| deviceID | PAC | Model | coeffA | coeffB | group | contractId | callbackType | callbackEnabled |
|---|---|---|---|---|---|---|---|---|
| 18DF5 | FA07A8F6BBD641A1 | ACW-v2-DI2 | 0.01 | -100 | XXXXXXXXXXXXXXXXXXXXba0 | XXXXXXXXXXXXXXXXXXXXbd6 | UPLINK | true |
| 18DF6 | 5344982317915200 | ACW-v2-DI2 | 0.01 | -100 | XXXXXXXXXXXXXXXXXXXXba0 | XXXXXXXXXXXXXXXXXXXXbd6 | UPLINK | true |

Colonnes obligatoires dans la première ligne (sinon `DEVIO_BAD_CONFIG`, ActionDiscovery.cpp:167-172) :

- `deviceID` : identifiant du capteur ;
- `PAC` : code PAC, utilisé pour enregistrer le capteur dans le backend ;
- `Model` : modèle du capteur, qui choisit le décodeur et les données créées ;
- `coeffA` et `coeffB` : coefficients de la mise à l'échelle `coeffA x valeur + coeffB` des index des modèles qui en gèrent ; les valeurs peuvent être vides (ActionDiscovery.cpp:218-227, 305-313) ;
- `group` : identifiant du groupe dans lequel le device type est créé ;
- `contractId` : identifiant du contrat utilisé pour créer le device type.

L'identifiant du groupe apparaît dans l'adresse de la page du groupe dans le backend, celui du contrat dans l'adresse de la page « BILLING » :

![](<Images/SigfoxV2/format-fichier-import.png>){width=531px}

![](<Images/SigfoxV2/format-fichier-import-2.png>){width=530px}

Colonnes facultatives :

- `callbackType` : `UPLINK` crée un callback de données UPLINK ; `BIDIR` crée un callback de données BIDIR, qui permet les messages descendants, et un callback de service ACKNOWLEDGE (ActionDiscovery.cpp:1759-1865) ; sans `-BACKURL`, aucun callback n'est créé (ActionDiscovery.cpp:650-656) ;
- `callbackEnabled` : `true` active les callbacks à leur création ; toute autre valeur les crée désactivés (ActionDiscovery.cpp:285-295) ;
- `slaves` : esclaves Modbus des capteurs qui en gèrent, sous forme de liste de numéros et de plages, par exemple `1,9,15,120-140` (ActionDiscovery.cpp:239-276) ;
- `parameters` : chaîne de paramètres propre au modèle, mémorisée dans la base locale et transmise au décodeur, par exemple `-KEY <clé>` (ActionDiscovery.cpp:297-303, 372-378) ;
- `productCertificate` et `updateModel` : utilisés en mode réorganisation (paragraphe 5.5).

Callback UPLINK créé dans le backend :

![](<Images/SigfoxV2/format-fichier-import-3.png>){width=527px}

Callbacks BIDIR et ACKNOWLEDGE créés dans le backend :

![](<Images/SigfoxV2/format-fichier-import-4.png>){width=525px}

Callback créé avec `callbackEnabled` différent de `true` :

![](<Images/SigfoxV2/format-fichier-import-5.png>){width=521px}

### 5.3 Déroulement de l'autodécouverte standard

Sans `-BID`, l'autodécouverte enchaîne les étapes suivantes (ActionDiscovery.cpp:682-2000) :

- lecture du fichier d'import et création des blocs, données et historiques de chaque capteur ;
- recherche des device types (limitée au groupe `-GRP` et à ses sous-groupes s'il est renseigné) : device type de même nom que l'adresse de l'équipement et, sauf avec `-NG`, device type « corbeille » dont le nom contient `GARBAGE` dans le même groupe (ActionDiscovery.cpp:766-821) ;
- création des device types manquants (la corbeille sous le nom `GARBAGE_<contractId>`), ou mise à jour du device type de l'équipement (ActionDiscovery.cpp:847-912) ;
- recherche des capteurs du device type : sauf avec `-NG`, ceux qui ne figurent pas dans le fichier d'import sont transférés vers le device type `GARBAGE_<contractId>` ;
- si la liste des capteurs du fichier est vide, suppression du device type de l'équipement (sauf avec `-NG`) ;
- recherche de chaque capteur du fichier : transfert vers le device type de l'équipement s'il est ailleurs, création avec son code PAC s'il n'existe pas ;
- si `-BACKURL` est renseigné et que `callbackType` vaut `UPLINK` ou `BIDIR`, suppression des callbacks existants dont l'URL se termine par `/UPLINK`, `/BIDIR` ou `/ACKNOWLEDGE`, puis création des callbacks.

### 5.4 Mode un capteur par équipement

Avec `-ONE`, si l'argument `-SIGFOX` est absent ou si le fichier ne peut pas être ouvert, et toujours avec `-FORCEONE`, l'autodécouverte crée les blocs du seul capteur dont l'identifiant est l'adresse de l'équipement et le modèle `-ETYPE`, sans dialogue avec le backend ; les paramètres de l'équipement sont mémorisés comme paramètres du capteur (ActionDiscovery.cpp:696-728).

### 5.5 Réorganisation du backend par modèle de capteur (`-BID`)

Avec `-BID <identifiant>`, l'autodécouverte range les capteurs dans des device types nommés `<Modèle>[<identifiant>]` et ne crée plus de device type par adresse d'équipement (EventDiscovery.cpp:52-55 ; ActionDiscoveryReOrg.cpp:100-180). La base locale associe chaque capteur à son équipement.

Exemple avec `-BID PC1` pour un capteur de modèle ACW-v2-TH :

![](<Images/SigfoxV2/arguments-reorganisation-backend-modele.png>){width=597px}

Les interactions avec le backend sont les suivantes (ActionDiscoveryReOrg.cpp) :

- recherche des device types `<Modèle>[<identifiant>]` des modèles du fichier, et des device types `SUSPENDED`, `OFF CONTRACT` et `REPLACE` ;
- création des device types manquants, ou mise à jour des existants si la colonne `updateModel` vaut `true` ;
- pour ces device types, création ou mise à jour des callbacks, toujours actifs : UPLINK (ou DATA_ADVANCED avec `-CBS` 1 ou plus) pour les modèles sans liaison descendante ; BIDIR et ACKNOWLEDGE, plus DATA_ADVANCED avec `-CBS` 1 ou plus, pour les modèles avec liaison descendante (ActionDiscoveryReOrg.cpp:367-370, 381-645) ;
- recherche de chaque capteur : transfert vers son device type s'il est ailleurs, création s'il n'existe pas ; la colonne `productCertificate` donne la clé de certificat produit des capteurs créés, sinon ils sont enregistrés en prototype (ActionDiscoveryReOrg.cpp:1581-1588) ;
- les capteurs retirés de l'équipement depuis l'autodécouverte précédente sont suspendus puis transférés vers le device type `SUSPENDED` ;
- les capteurs suspendus (état 6) présents dans le fichier sont réactivés ; avec `-ACT`, seulement si l'état de leur jeton vaut 0 ou s'ils n'ont pas de jeton (ActionDiscoveryReOrg.cpp:987-1006) ;
- les capteurs à transférer qui n'ont pas de jeton (état 2 ou 7, ou non activables) reçoivent si possible, par une opération de remplacement passant par le device type `REPLACE`, le jeton d'un capteur du device type `SUSPENDED`, en commençant par la date de fin de jeton la plus lointaine (ActionDiscoveryReOrg.cpp:976-985, 1146-1306) ; les capteurs de `SUSPENDED` absents du fichier dont le jeton n'est pas dans l'état 0, ou qui n'ont pas de jeton, sont transférés vers `OFF CONTRACT` (ActionDiscoveryReOrg.cpp:1071-1123) ;
- les opérations de masse (transfert, création, suspension, réactivation, remplacement) sont lancées sous forme de jobs, dont l'interface attend la fin.

L'argument `-ACT` règle aussi l'option `activable` des capteurs transférés (ActionDiscoveryReOrg.cpp:162, 978, 1118).

### 5.6 Résultat de l'autodécouverte

Si une étape du dialogue avec le backend échoue, l'autodécouverte échoue. Codes renvoyés (ActionDiscovery.cpp ; ActionDiscoveryReOrg.cpp ; Action.cpp:120-143) :

| Code | Statut DevI/O | Signification |
|---|---|---|
| 0 | DEVIO_OK | Autodécouverte réussie. |
| 5 | DEVIO_NOT_SUPPORTED | Modèle de capteur sans décodeur. |
| 6 | DEVIO_SYSTEM_ERROR | Échec d'une requête HTTP (erreur de transport après les réessais). |
| 7 | DEVIO_ILLEGAL | Réponse HTTP 500 du backend. |
| 9 | DEVIO_NO_DATA | Fichier d'import vide, ou aucun capteur à traiter. |
| 10 | DEVIO_NOT_FOUND | Réponse HTTP 404 ou 300 à 310 du backend. |
| 11 | DEVIO_BAD_PARAMETERS | Réponse HTTP 400, ou au moins un capteur n'a pas pu être créé. |
| 12 | DEVIO_BAD_OBJECT | Bloc d'un capteur : certificat produit invalide (mode `-BID`). |
| 13 | DEVIO_BAD_CONFIG | Colonne obligatoire absente ou valeur manquante dans le fichier d'import, ou base locale inaccessible. |
| 16 | DEVIO_MAX_ECHANGES | Autre code HTTP, ou réponse du backend qui n'est pas du JSON. |
| 26 | DEVIO_ALREADY | Identifiant de capteur en double dans le fichier. |
| 28 | DEVIO_ERROR_OPEN | Fichier d'import impossible à ouvrir. |
| 30 | DEVIO_ACCES_DENIED | Réponse HTTP 403, ou échec du transfert vers `GARBAGE_<contractId>`. |
| 31 | DEVIO_NOT_AVAILABLE | Au moins un capteur n'a pas pu être transféré. |
| 39 | DEVIO_AUTHENTICATION_FAILURE | Réponse HTTP 401 : identifiant ou mot de passe refusé. |
| 41 | DEVIO_EQUIPMENT_DISCONNECTION | Équipement non connecté. |
| 56 | DEVIO_TASK_INHIBITION_ON | Échec de la réactivation de capteurs suspendus (mode `-BID`). |
| 57 | DEVIO_TASK_INHIBITION_OFF | Échec de la suspension de capteurs (mode `-BID`). |
| 64 | DEVIO_DATA_ERROR | Bloc d'un capteur : code PAC invalide. |

## 6. Statistiques et variables internes

Sans objet.

## 7. Diagnostic

- `-LOG` enregistre les traces de l'interface dans des fichiers (Interface.cpp:249).
- `-VERBOSE` trace en détail chaque échange HTTP avec le backend (lignes `HttpRequest Debug`, HttpRequest.cpp:185-195).
- Les traces du serveur HTTP interne (requêtes reçues, en-têtes, réponses) sont affichées dans la console de l'interface (Interface.cpp:542-545 ; SimpleHTTPServer.cs).
- Au démarrage, l'utilisation du fichier d'arguments est signalée par `Use Arguments[...] in file[...]` (Interface.cpp:278).

Messages fréquents :

| Message | Signification |
|---|---|
| `Decoder Not Found !!` | Aucun décodeur pour le modèle du capteur (ActionDiscovery.cpp:582 ; ActionReadHistorical.cpp:249). |
| `Equipment(...) not connected` | Requête reçue pour un équipement non connecté (EventReadWriteData.cpp:53 ; EventDiscovery.cpp:48). |
| `Bad Suffix Bloc Address` | Lecture d'un bloc dont l'adresse ne se termine ni par `_INFO` ni par `_DOWNLINK` (ActionReadData.cpp:153). |
| `Rate limiting don't read the Bloc INFO` | Lecture du bloc `INFO` ignorée : valeur de moins de 3600 s (ActionReadData.cpp:90). |
| `give priority to DOWNLINK Blocs` | Lecture différée : une liaison descendante est en attente (ActionReadData.cpp:112 ; ActionReadHistorical.cpp:96). |
| `not find a DOWNLINK to do for device(...)` | Lecture du bloc `DOWNLINK` sans demande de liaison descendante en attente (ActionReadData.cpp:147). |
| `Equipment(...): unsollicited disconnection` | Délai d'inactivité `-IT` écoulé, ou échec d'une requête après les réessais (Equipment.cpp:185-205). |

Correspondance entre code HTTP et statut DevI/O des données (Action.cpp:120-143) : 200, 201 et 204 donnent `DEVIO_OK` ; 400 `DEVIO_BAD_PARAMETERS` ; 401 `DEVIO_AUTHENTICATION_FAILURE` ; 403 `DEVIO_ACCES_DENIED` ; 300 à 310 et 404 `DEVIO_NOT_FOUND` ; 500 `DEVIO_ILLEGAL` ; tout autre code `DEVIO_MAX_ECHANGES`.

## 8. Exemples

Arguments d'une interface en mode standard avec callbacks et reprise des callbacks en erreur toutes les 60 minutes :

```
-LOG -USER <identifiant> -PWD <mot de passe> -BACKURL http://serveur.exemple:10110/ -LISTEN http://192.168.1.10:10110/ -GRP <id_groupe> -MISC 60 -MAXD 7
```

Arguments d'une interface en mode réorganisation du backend, avec callbacks DATA_ADVANCED :

```
-USER <identifiant> -PWD <mot de passe> -BACKURL http://serveur.exemple:10110/ -BID PC1 -CBS 1 -ACT
```

Paramètres d'un équipement en mode un capteur par équipement, avec liaison descendante (`-BIDIR` aussi dans les arguments de l'interface) et libellés en français :

```
-ONE -ETYPE ACW-v2-TH -BIDIR -FR
```

Première ligne d'un fichier `<Base>\<Nom>_Arg.dvo` (paragraphe 9.1) :

```
-USER <identifiant> -PWD <mot de passe> -BACKURL http://serveur.exemple:10110/ -BID PC1 -CBS 2 -ACT
```

## 9. Annexes

### 9.1 Fichier d'arguments `<Nom>_Arg.dvo`

Le fichier `<Base>\<Nom>_Arg.dvo` est lu à l'initialisation de l'interface (Interface.cpp:268-304). Seule sa première ligne est prise en compte ; elle contient des arguments au même format que le champ Arguments de l'interface. Si le fichier est absent ou si sa première ligne est vide, il est ignoré.

Lorsque la ligne est utilisée :

- les options sans valeur (`-LOG`, `-VERBOSE`, `-PL`, `-ALM`, `-NG`, `-ONE`, `-FORCEONE`, `-BIDIR`, `-NUD`, `-ACT`) prennent la valeur lue dans la ligne : absentes de la ligne, elles sont désactivées même si elles figurent dans les arguments de l'interface ;
- les options avec valeur par défaut (`-BASEURL`, `-GRP`, `-BID`, `-BACKURL`, `-LISTEN`, `-IT`, `-MISC`, `-CBS`, `-MAXD`, `-MAXR`) absentes de la ligne reprennent leur valeur par défaut ;
- `-USER` et `-PWD` absents de la ligne gardent la valeur des arguments de l'interface ;
- `-PROXY`, `-CBD`, `-SNI` et `-IHDC` ne sont jamais lus dans ce fichier.

**Attention** : `-LOG` lu dans ce fichier est sans effet, l'activation des traces ayant lieu avant la lecture du fichier (Interface.cpp:249, 261, 279).

### 9.2 Fichier `Http.dvo`

Si le fichier `<Base>\Http.dvo` existe, sa première ligne (1023 caractères au plus) est ajoutée dans l'en-tête `API-KEY` des callbacks créés par l'autodécouverte (Interface.cpp:382-402 ; ActionDiscovery.cpp:1748-1754).

### 9.3 Fichier `MiscApis.dvo` et base locale

`<Base>\MiscApis.dvo` contient l'horodatage, en millisecondes, du callback non délivré le plus récent traité par la reprise `-MISC` (Interface.cpp:403-434 ; ActionMiscApi.cpp).

La base SQLite `<Base>\SQLite_<Nom>.db` (table `T_PARAMETERS` : `deviceID`, `parameters`, `equipmentAddress`) mémorise les paramètres de chaque capteur et son équipement (DataBase.cpp:122). Elle est copiée dans `SQLite_<Nom>_backup.db` au début de chaque autodécouverte, et restaurée depuis cette copie si elle ne peut pas être ouverte (DataBase.cpp:55-100, 379-400).

### 9.4 Corps des callbacks créés

Callback de données UPLINK ou BIDIR créé en mode standard (ActionDiscovery.cpp:1780-1811) : champs `deviceType` (adresse de l'équipement), `device`, `data`, `time`, `rssi` (avec `-CBD` 1 ou plus), `ack` (BIDIR seulement) et `decoders` (modèle et coefficients de chaque capteur).

Callback de service DATA_ADVANCED (`-CBS` 1 ou plus, ActionDiscovery.cpp:1708-1745) : champs `deviceType`, `device`, `data`, `time`, `decoders`, `lqi`, `seqNumber`, et `duplicates` avec `-CBS` 2 ou plus.

Callback de service ACKNOWLEDGE (ActionDiscovery.cpp:1844-1851) : champs `deviceType`, `device`, `time`, `infoCode`, `infoMessage`, `downlinkAck`, `downlinkOverusage`.

En mode réorganisation, les corps ne contiennent ni `deviceType` ni `decoders`, et l'en-tête `Model` donne le modèle du device type (ActionDiscoveryReOrg.cpp:414-444).
