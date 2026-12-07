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
    modification: Reprise sur le squelette de la documentation en ligne ; options vérifiées sur DevI/O 17.5
    version: '2.0'
---

# DevIOIESigFoxV2

## Introduction

L'interface **DevIOIESigFoxV2** fait dialoguer le serveur DevI/O avec le backend Sigfox au travers de son API REST v2 (URL par défaut `https://api.sigfox.com/v2/`). Une interface d'échanges est associée à un « API access » du backend Sigfox. Les trames de chaque modèle de capteur sont décodées par une bibliothèque de décodeurs livrée avec l'interface ; les modèles reconnus sont listés au paragraphe « Équipements supportés (`-ETYPE`) » des détails techniques.

Cette interface permet :

-   la lecture des historiques des messages des capteurs ;
-   la lecture des informations contractuelles de chaque capteur (bloc `INFO`) ;
-   la réception des messages en temps réel par callbacks HTTP, au moyen d'un serveur HTTP intégré à l'interface ;
-   l'envoi de messages descendants (downlink) aux capteurs qui les acceptent ;
-   l'activation et la désactivation des callbacks du backend depuis DevI/O ;
-   l'autodécouverte : création des blocs, données et historiques à partir d'un fichier d'import, et mise à jour correspondante du backend (device types, capteurs, callbacks).

**Compatibilité et fonctions supportées :**

| Fonction | Support |
|---|:---:|
| Lecture des historiques des messages | x |
| Lecture des informations des capteurs (bloc `INFO`) | x |
| Réception des messages par callbacks | x |
| Messages descendants (réponse aux callbacks BIDIR) | x |
| Écriture de données vers le backend | activation des callbacks seulement |
| Reprise des callbacks non délivrés | x |
| Autodécouverte par fichier d'import | x |
| Réorganisation du backend par modèle de capteur | x |
| Proxy HTTP | x |

**Prérequis :**

-   Le kit `setup_DevIOIESigFoxV2` installe dans le répertoire `Bin` de DevI/O l'exécutable `DevIOIESigFoxV2.exe` et les bibliothèques `IoTDecoderDLL.dll` (décodeurs des capteurs), `TechnilogHttpServer.dll` (serveur HTTP de réception des callbacks), `libcurl.dll`, `cryptopp.dll` et `sqlite3.dll`.
-   Un « API access » du backend Sigfox : identifiant (`-USER`) et mot de passe (`-PWD`).
-   Un accès sortant vers l'URL de l'API (`-BASEURL`), directement ou au travers d'un proxy (`-PROXY`).
-   Pour recevoir les callbacks : une URL (`-BACKURL`) joignable depuis le backend Sigfox et aboutissant au point d'écoute de l'interface (`-LISTEN`, ou `-BACKURL` à défaut).

**Attention** : l'interface ne vérifie pas le certificat du serveur HTTPS du backend.

### Principe de fonctionnement

**Connexion d'un équipement.** Il n'y a pas de connexion au sens classique : la connexion d'un équipement est logique et immédiate. Un équipement connecté est surveillé par le délai d'inactivité `-IT` (60 s par défaut), relancé à chaque réponse HTTP 200 du backend ; à son échéance, l'interface signale une déconnexion non sollicitée.

**Requêtes vers le backend.** Toutes les requêtes sont authentifiées avec `-USER` et `-PWD`. Le délai d'attente de réponse de l'équipement, s'il n'est pas nul, s'applique à chaque requête. Une requête en échec est relancée jusqu'au nombre de reprises de l'équipement ; au-delà, ou si le backend a répondu 429 (trop de requêtes), l'interface signale une déconnexion non sollicitée de l'équipement.

**Lecture.** Seuls les blocs `INFO` et `DOWNLINK` des capteurs sont lus. La lecture d'un bloc `INFO` interroge le backend sur le capteur, avec des restrictions destinées à limiter le nombre de requêtes (voir « Lecture du bloc INFO » dans les détails techniques). La lecture d'un bloc `DOWNLINK` envoie le message descendant en attente.

**Historiques.** L'historique d'un capteur est alimenté par la lecture des messages du capteur dans le backend, à partir du dernier message déjà remonté.

**Appels entrants.** Le backend envoie les messages des capteurs à l'interface par des callbacks HTTP. L'interface les décode et transmet les valeurs au serveur DevI/O ; si l'équipement destinataire n'est pas connecté, elle demande sa connexion.

**Messages descendants.** Un capteur qui accepte les messages descendants envoie un callback BIDIR avec demande d'acquittement ; l'interface y répond, à la lecture suivante du bloc `DOWNLINK`, avec les valeurs de ce bloc.

**Écriture.** Les écritures ne sont pas transmises au backend, à une exception près : l'écriture d'une donnée booléenne de sortie d'adresse `EnableCallBack_<deviceTypeId>_<callbackId>` active ou désactive le callback correspondant du backend.

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Déclaration de l'interface d'échanges (`IE_SIGFOXV2`)

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIESigFoxV2.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIESigFoxV2.exe`.
-   **Mnémonique** : libre, par exemple `IE_SIGFOXV2`. Le nom du serveur DevI/O suivi de ce mnémonique forme le nom `<Nom>` des fichiers propres à l'interface, placés dans le répertoire de la base (voir « Fichiers de l'interface » dans les détails techniques).
-   **Arguments** : au minimum `-USER` et `-PWD`. L'interface démarre sans eux, mais ses requêtes partent alors avec un identifiant et un mot de passe vides. Les arguments peuvent aussi être placés dans le fichier `<Nom>_Arg.dvo` (voir « Fichier d'arguments » dans les détails techniques).
-   Délai d'attente de réponse et nombre de reprises de l'interface : valeurs initiales seulement ; à la connexion d'un équipement, ceux de l'équipement les remplacent.

**Remarque** : les valeurs envoyées dans un message descendant sont celles des données du bloc `DOWNLINK` au moment de sa lecture. L'argument commun `-OVERWRITE` (« Mémorisation consignes ») fait mémoriser les écritures par le serveur DevI/O jusqu'à cette lecture ; DevI/O Studio déclare `-OVERWRITE` comme option constante de cette interface.

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-ACT` | Mode réorganisation (`-BID`) : les capteurs transférés sont déclarés activables, et un capteur suspendu présent dans le fichier d'import n'est réactivé que si son jeton est à l'état 0 ou s'il n'a pas de jeton. Sans `-ACT`, les capteurs transférés ne sont pas activables et tout capteur suspendu présent dans le fichier est réactivé. | sans valeur |
| `-ALM` | Modèles Connit (TH, Pulse, TIC, LiveYellowTIC) seulement : les enregistrements d'historique sont de type alarme au lieu de mesure ou d'état. Sans effet sur les autres modèles. | sans valeur |
| `-BACKURL` | URL de base des callbacks que l'autodécouverte enregistre dans le backend Sigfox ; l'interface y ajoute `UPLINK`, `BIDIR` ou `ACKNOWLEDGE`. Si `-LISTEN` est vide, c'est aussi l'URL d'écoute du serveur HTTP de l'interface. En mode standard (sans `-BID`), si `-BACKURL` est vide, l'autodécouverte ne crée aucun callback et ne crée pas de bloc DOWNLINK à partir du fichier d'import. | chaîne vide |
| `-BASEURL` | URL de base de l'API REST du backend Sigfox, utilisée pour toutes les requêtes de l'interface et pour suivre les pages successives des réponses de l'API. | `https://api.sigfox.com/v2/` |
| `-BID` | Identifiant du serveur DevI/O pour la réorganisation du backend par modèle : renseigné, l'autodécouverte range les capteurs dans des device types nommés `<Modèle>[<BID>]` au lieu d'un device type par équipement. | chaîne vide |
| `-BIDIR` | Mode un capteur par équipement : l'autodécouverte crée le bloc DOWNLINK si `-BIDIR` figure à la fois dans les arguments de l'interface et dans les paramètres de l'équipement, et si le modèle gère la liaison descendante. Également accepté au niveau : Équipement. | sans valeur |
| `-CBD` | Supérieur à 0 : les callbacks de données créés par l'autodécouverte transmettent aussi le champ `rssi` et, si `-CBS` vaut 0, l'autodécouverte crée la donnée `RSSI`. Non relu dans le fichier d'arguments `<Nom>_Arg.dvo`. | 0 |
| `-CBS` | Callbacks de service DATA_ADVANCED. 0 : non utilisés. 1 : l'autodécouverte crée un callback DATA_ADVANCED (champs `lqi` et `seqNumber`) au lieu du callback de données UPLINK, ainsi que les données `LNK_QUALITY` et `SEQUENCE_NUMBER`. 2 ou plus : en plus, champ `duplicates` et données `SNR` et `RSSI`. | 0 |
| `-FORCEONE` | Comme `-ONE`, mais le fichier d'import n'est jamais lu. Également accepté au niveau : Équipement. | sans valeur |
| `-GRP` | Identifiant du groupe Sigfox. À l'autodécouverte, la recherche des device types est limitée à ce groupe et à ses sous-groupes. Nécessaire à la reprise des callbacks non délivrés (`-MISC`). | chaîne vide |
| `-IHDC` | Accepté dans les arguments de l'interface, mais sans effet dans DevI/O 17.5. | sans valeur |
| `-IT` | Délai d'inactivité d'un équipement, en secondes : sans réponse HTTP 200 du backend pendant ce délai, l'interface signale une déconnexion non sollicitée. 0 : pas de surveillance. Un équipement connecté par la réception d'un callback reçoit un délai de 10 s. | 60 |
| `-LISTEN` | URL d'écoute du serveur HTTP de l'interface, qui reçoit les callbacks. Renseignée, elle remplace `-BACKURL` pour l'écoute seulement. Si `-LISTEN` et `-BACKURL` sont vides, le serveur HTTP n'est pas démarré. | chaîne vide |
| `-LOG` | Enregistre les traces de l'interface dans des fichiers journaux. Lu dans le fichier d'arguments `<Nom>_Arg.dvo`, il est sans effet : les traces sont activées avant la lecture de ce fichier. | sans valeur |
| `-MAXD` | Profondeur, en jours, de la première lecture d'historique d'un capteur (historique sans contexte) et de la première reprise `-MISC`. 0 : pas de limite. | 0 |
| `-MAXR` | Nombre de jours. Lors d'une lecture d'historique sans contexte de décodage, l'interface transmet au décodeur un horodatage minimal égal à la date courante moins ce nombre de jours. Seuls les modèles Connit l'utilisent. 0 : pas de limite. | 0 |
| `-MISC` | Période, en minutes, de la reprise des callbacks non délivrés du groupe `-GRP` : l'interface les redemande au backend et les traite comme des callbacks reçus. 0, ou `-GRP` vide : pas de reprise. | 0 |
| `-NG` | Mode standard (sans `-BID`), sans device type corbeille : l'autodécouverte ne recherche ni ne crée le device type `GARBAGE_<contractId>`, n'y transfère pas les capteurs absents du fichier d'import, et ne supprime pas le device type de l'équipement quand aucun capteur ne lui est associé dans le fichier. | sans valeur |
| `-NUD` | Les messages reçus par callback ne sont ni décodés ni transmis au serveur DevI/O. Les callbacks non délivrés rejoués par `-MISC` restent traités. | sans valeur |
| `-ONE` | Un capteur par équipement : l'adresse de l'équipement est l'identifiant du capteur, et les mnémoniques ne sont pas préfixés par cet identifiant. Si le fichier d'import n'est pas fourni ou ne peut pas être ouvert, l'autodécouverte crée les blocs du seul capteur de modèle `-ETYPE`, sans dialogue avec le backend. Également accepté au niveau : Équipement. | sans valeur |
| `-PL` | Modèles Connit (TH, Pulse, TIC, LiveYellowTIC) seulement : l'autodécouverte crée dans le bloc DOWNLINK une donnée de trame brute `PAY_LOAD` à la place des données de commande détaillées. | sans valeur |
| `-PROXY` | Adresse du proxy utilisé pour les requêtes vers le backend Sigfox. Non relu dans le fichier d'arguments `<Nom>_Arg.dvo`. | chaîne vide |
| `-PWD` | Mot de passe de l'« API access » du backend Sigfox. Absent du fichier d'arguments `<Nom>_Arg.dvo`, la valeur des arguments de l'interface est conservée. | aucune |
| `-SNI` | Active l'option `sendSni` des callbacks créés par l'autodécouverte (désactivée sans `-SNI`). Non relu dans le fichier d'arguments `<Nom>_Arg.dvo`. | sans valeur |
| `-USER` | Identifiant de l'« API access » du backend Sigfox, utilisé pour authentifier toutes les requêtes (authentification HTTP Basic). Absent du fichier d'arguments `<Nom>_Arg.dvo`, la valeur des arguments de l'interface est conservée. | aucune |
| `-VERBOSE` | Trace détaillée de chaque échange HTTP avec le backend Sigfox (lignes `HttpRequest Debug`). | sans valeur |

### 2. Déclaration du modèle d'équipement

**Propriétés de l'équipement :**

-   **Adresse** : selon le mode de fonctionnement de l'interface :
    -   mode standard : nom du device type du backend Sigfox associé à l'équipement ; l'autodécouverte le crée s'il n'existe pas ;
    -   mode un capteur par équipement (`-ONE`, `-FORCEONE`) : identifiant du capteur ;
    -   mode réorganisation (`-BID`) : clé qui associe les capteurs à l'équipement dans la base locale de l'interface.
-   Délai d'attente de réponse : s'il n'est pas nul, délai d'attente de chaque requête vers le backend, en millisecondes.
-   Nombre de reprises : nombre de relances d'une requête en échec.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-BIDIR` | Mode un capteur par équipement : l'autodécouverte crée le bloc DOWNLINK si `-BIDIR` figure à la fois dans les arguments de l'interface et dans les paramètres de l'équipement, et si le modèle gère la liaison descendante. Également accepté au niveau : Interface. | sans valeur |
| `-ETYPE` | Modèle du capteur en mode un capteur par équipement (`-ONE`, `-FORCEONE`) : il désigne le décodeur utilisé pour créer les données à l'autodécouverte. Valeurs : voir « Équipements supportés (`-ETYPE`) ». | aucune |
| `-FORCEONE` | Comme `-ONE`, mais le fichier d'import n'est jamais lu. Également accepté au niveau : Interface. | sans valeur |
| `-FR` | Mnémoniques des données créées par l'autodécouverte en français (par exemple `Etat` au lieu de `State`). | sans valeur |
| `-ONE` | Un capteur par équipement : l'adresse de l'équipement est l'identifiant du capteur, et les mnémoniques ne sont pas préfixés par cet identifiant. Si le fichier d'import n'est pas fourni ou ne peut pas être ouvert, l'autodécouverte crée les blocs du seul capteur de modèle `-ETYPE`, sans dialogue avec le backend. Également accepté au niveau : Interface. | sans valeur |
| `-KEY` | Clé de déchiffrement des modèles KAMSTRUP-WM, KAMSTRUP-CMI4140, KAMSTRUP-OMS-LW-WM, SOFREL-TEMP, SOFREL-TEMP-S, SOFREL-TEMP-HR, SOFREL-TEMP-HR-S, SOFREL-TEMP-HR-CO2, SOFREL-TEMP-HR-CO2-S et DIEHL-IZAR-RC-IOT-LRW. Se place dans la colonne `parameters` du fichier d'import ou, en mode un capteur par équipement, dans les paramètres de l'équipement. | aucune |
| `-FILE` | Modèle DIEHL-IZAR-RC-IOT-LRW : chemin d'un fichier .ini de clés ; `-KEY` donne alors le nom de la section à lire. Sans `-FILE`, `-KEY` contient directement les clés. | aucune |

### 3. Blocs et données

L'autodécouverte crée deux ou trois blocs par capteur. L'adresse d'un bloc ou d'une donnée est `<deviceID>_<suffixe>`, où `<deviceID>` est l'identifiant du capteur ; en mode un capteur par équipement, les mnémoniques ne sont pas préfixés par cet identifiant.

| Bloc | Adresse | Type | Périodicité | Rôle |
|---|---|---|---|---|
| principal | `<deviceID>_<Modèle>` | Entrée | 0 | données décodées des messages, alimentées par l'historique et les callbacks |
| informations | `<deviceID>_INFO` | Entrée | 3600000 ms | informations du capteur lues dans le backend |
| liaison descendante | `<deviceID>_DOWNLINK` | Entrée/Sortie | 1000 ms | commandes et acquittements des messages descendants ; paramètres `-SINGLEWRITE -M <Modèle>` |

La lecture d'un bloc dont l'adresse ne se termine ni par `_INFO` ni par `_DOWNLINK` est refusée (statut `DEVIO_BAD_PARAMETERS`).

Le bloc `DOWNLINK` n'est créé que si le modèle gère la liaison descendante, et :

-   soit le fichier d'import demande un callback `BIDIR` et `-BACKURL` est renseigné ;
-   soit, en mode un capteur par équipement, `-BIDIR` figure à la fois dans les arguments de l'interface et dans les paramètres de l'équipement.

Les données du bloc principal et du bloc `DOWNLINK` propres à chaque modèle sont décrites dans [Données IoT — Formats par fournisseur](../../Références/dataIoT.md).

Données du bloc `INFO`, avec le mnémonique anglais puis français (`-FR`) :

| Suffixe d'adresse | Mnémonique | Format | Valeur |
|---|---|---|---|
| `LastMessage` | `LastMessage` / `DernierMessage` | ULONG | date du dernier message (champ `lastCom` du backend), en secondes depuis le 01/01/1970 |
| `State` | `State` / `Etat` | BYTE | état du capteur (champ `state`) |
| `ComState` | `ComState` / `EtatCommunication` | BYTE | état de communication (champ `comState`) |
| `ActivationTime` | `ActivationTime` / `DureeActivation` | ULONG | champ `activationTime`, en secondes ; 0 si absent |
| `CreationTime` | `CreationTime` / `DureeCreation` | ULONG | champ `creationTime`, en secondes ; 0 si absent |
| `TokenState` | `TokenState` / `EtatJeton` | BYTE | état du jeton (champ `token.state`) |
| `FreeMessages` | `FreeMessages` / `MessageLibreRestant` | INT | messages gratuits restants (champ `token.freeMessages`) ; -1 si absent |
| `TokenEnd` | `TokenEnd` / `FinJeton` | ULONG | fin du jeton (champ `token.end`), en secondes ; 0 si absent |

Données ajoutées au bloc principal selon les arguments :

| Suffixe d'adresse | Mnémonique | Format | Condition |
|---|---|---|---|
| `LNK_QUALITY` | `LNK_QUALITY` / `QualiteSignal` | BYTE | `-CBS` 1 ou plus |
| `SEQUENCE_NUMBER` | `SEQUENCE_NUMBER` / `NUMERO_SEQUENCE` | ULONG | `-CBS` 1 ou plus |
| `SNR` | `NiveauSignalBruit` | DOUBLE | `-CBS` 2 ou plus |
| `RSSI` | `SignalStrengthIndicator` / `IndicateurForceSignal` | DOUBLE | `-CBS` 2 ou plus, ou `-CBS` 0 et `-CBD` 1 ou plus |
| `DOWNLINK_ALLOWED` | `DownlinkAllowed` / `LiaisonDescendanteValide` | BOOL | bloc `DOWNLINK` créé |

Lorsque le bloc `DOWNLINK` est créé, il contient, en plus des données du modèle, les données `DownlinkAck` (`AcquitTransmission`, BOOL), `DownlinkOverusage` (`QuotaQuotidien`, BOOL) et `InfoCode` (`StatutTransmission`, USHORT).

#### Arguments des blocs

| Option | Description | Valeur par défaut |
|---|---|---|
| `-M` | Modèle du capteur, utilisé pour encoder les messages descendants à la lecture du bloc DOWNLINK. L'autodécouverte le renseigne dans les paramètres du bloc DOWNLINK (`-SINGLEWRITE -M <Modèle>`). | chaîne vide |

#### Paramètres des données

| Option | Description | Valeur par défaut |
|---|---|---|
| `-coeffA` | Coefficient A de la mise à l'échelle `A x valeur + B`, renseigné par l'autodécouverte à partir de la colonne `coeffA` du fichier d'import. Utilisé par les modèles ATIM ACW-v2 (données d'index calculé) et par les modèles ENLESS hors série 600. | aucune |
| `-coeffB` | Coefficient B de la même mise à l'échelle, renseigné à partir de la colonne `coeffB` du fichier d'import ; utilisé comme `-coeffA`. | aucune |

### 4. Historiques et alarmes

L'autodécouverte crée un historique par capteur, d'adresse et de mnémonique `<deviceID>_H`, avec le paramètre `-ALARMS`, lié aux données du bloc principal.

La lecture d'un historique demande au backend les messages du capteur par pages de 100, à partir du dernier message déjà remonté ; les pages suivantes sont demandées à 1 s d'intervalle. À la première lecture (historique sans contexte), `-MAXD` limite la profondeur de la lecture en jours. Les messages sont décodés selon le modèle du capteur, avec les paramètres du capteur (colonne `parameters` du fichier d'import).

Avec `-ALM`, les enregistrements d'historique des modèles Connit sont de type alarme ; cet argument est sans effet sur les autres modèles.

### 5. Autodécouverte et fichier d'import XML

Ce n'est pas une autodécouverte au sens classique : les capteurs sont décrits par un fichier d'import, et l'interface met le backend Sigfox à jour en conséquence. L'équipement doit être connecté.

Le chemin du fichier d'import est transmis par l'argument d'autodécouverte `-SIGFOX`. Dans une demande d'autodécouverte XML, il est donné par l'élément `Import` :

```
<Import PathFile="D:\Discovery\Request\capteurs.txt" Tool="SIGFOX"/>
```

**Format du fichier d'import.** Fichier texte dont les colonnes sont séparées par des tabulations. La première ligne contient les noms des colonnes, sensibles à la casse ; chaque ligne suivante décrit un capteur.

| deviceID | PAC | Model | coeffA | coeffB | group | contractId | callbackType | callbackEnabled |
|---|---|---|---|---|---|---|---|---|
| `<id capteur>` | `<code PAC>` | ACW-v2-DI2 | 0.01 | -100 | `<id groupe>` | `<id contrat>` | UPLINK | true |

Colonnes obligatoires (sinon l'autodécouverte échoue avec le statut `DEVIO_BAD_CONFIG`) :

-   `deviceID` : identifiant du capteur ;
-   `PAC` : code PAC, utilisé pour enregistrer le capteur dans le backend ;
-   `Model` : modèle du capteur, parmi les valeurs de « Équipements supportés (`-ETYPE`) » ; il détermine le décodeur et les données créées ;
-   `coeffA` et `coeffB` : coefficients de la mise à l'échelle `coeffA x valeur + coeffB` des modèles qui en gèrent ; les valeurs peuvent être vides ;
-   `group` : identifiant du groupe Sigfox dans lequel le device type est créé ;
-   `contractId` : identifiant du contrat utilisé pour créer le device type.

Colonnes facultatives :

-   `callbackType` : `UPLINK` crée un callback de données UPLINK ; `BIDIR` crée un callback de données BIDIR, qui permet les messages descendants, et un callback de service ACKNOWLEDGE ; sans `-BACKURL`, aucun callback n'est créé ;
-   `callbackEnabled` : `true` active les callbacks à leur création ; toute autre valeur les crée désactivés (sans effet en mode `-BID`, où les callbacks sont toujours actifs) ;
-   `slaves` : esclaves Modbus des capteurs qui en gèrent, sous forme de liste de numéros et de plages, par exemple `1,9,15,120-140` ;
-   `parameters` : paramètres propres au modèle, mémorisés dans la base locale et transmis au décodeur, par exemple `-KEY <clé>` ;
-   `productCertificate` et `updateModel` : utilisés en mode réorganisation (voir « Réorganisation du backend par modèle » dans les détails techniques).

Le déroulement de l'autodécouverte dépend du mode : standard, un capteur par équipement ou réorganisation (voir les détails techniques). Les statuts renvoyés sont décrits au paragraphe « Diagnostic ».

#### Arguments d'autodécouverte

| Option | Description | Valeur par défaut |
|---|---|---|
| `-SIGFOX` | Chemin complet du fichier d'import des capteurs. Une demande d'autodécouverte XML le transmet à partir de l'élément `Import` dont l'attribut `Tool` vaut `SIGFOX` (attribut `PathFile`). | aucune |

## Détails techniques

### Équipements supportés (`-ETYPE`)

Valeurs acceptées par `-ETYPE` et par la colonne `Model` du fichier d'import dans DevI/O 17.5. Un modèle absent de cette liste fait échouer l'autodécouverte (statut `DEVIO_NOT_SUPPORTED`, message `Decoder Not Found !!`). Les données créées pour chaque modèle sont décrites dans [Données IoT — Formats par fournisseur](../../Références/dataIoT.md).

| Fabricant | Valeurs |
|---|---|
| ATIM | `ACW-DAv`, `ACW-DAc`, `ACW-TMi`, `ACW-RS`, `ACW-DINRSM-V2-MSC-N1-2`, `ACW-DINRSM-V2-MAP4-34RJ`, `ACW-v2-DI2`, `ACW-v2-DI4`, `ACW-v2-TM1`, `ACW-v2-TM1DV5`, `ACW-v2-DA1`, `ACW-v2-TH`, `ACW-v2-TM2`, `ACW-v2-KEY1`, `ACW-v2-PC`, `ACW-v2-WL`, `ACW-v2-MIX`, `ACW-v2-BIN`, `ACW-v2-MR2-EX`, `ACW-v2-MR2`, `ACW-v2-PIR`, `ACW-v2-BTN`, `ACW-v3-MR4`, `ACW-v3-THAQ`, `ACW-v3-TMxP` |
| Adeunis | `ADEUNIS-TEMP`, `ADEUNIS-TEMP-V3`, `ADEUNIS-TEMP-V4`, `ADEUNIS-DRY-CONTACTS`, `ADEUNIS-DRY-CONTACTS-V2`, `ADEUNIS-COMFORT`, `ADEUNIS-COMFORT-V2`, `ADEUNIS-MODBUS`, `ADEUNIS-DELTA-P`, `ADEUNIS-PULSE`, `ADEUNIS-ANALOG`, `ADEUNIS-MOTION`, et toute valeur commençant par `ADEUNIS-TIC` |
| ASCOEL | `ASCOEL-CM868LR`, `ASCOEL-TH868LR` |
| Connit | `Connit-TH`, `Connit-Pulse`, `Connit-TIC`, `Connit-LiveYellowTIC` |
| DIEHL | `DIEHL-SHARKY-775`, `DIEHL-SCYLAR-INT8`, `DIEHL-HRLc-G3-Sigfox`, `DIEHL-HRLc-G3-LoRaWAN`, `DIEHL-IZAR-RC-IOT-LRW` |
| ELSYS | `ELSYS-ERS`, `ELSYS-ERS-LITE`, `ELSYS-ERS-DESK`, `ELSYS-ERS-EYE`, `ELSYS-ELT-1`, `ELSYS-ELT-2-HP`, `ELSYS-ESM-5K` |
| ENLESS | `TX-TEMP-AMB-200-001`, `TX-TEMP-AMB-HP-100-001`, `TX-TEMP-AMB-V2-100-001`, `TX-TEMP-HUM-AMB-200-002`, `TX-TEMP-HUM-AMB-HP-100-002`, `TX-TEMP-HUM-AMB-V2-100-002`, `TX-TEMP-CONT-300-002`, `TX-TEMP-CONT-HP-100-000`, `TX-TEMP-CONT-V2-100-000`, `TX-PULSE-ATEX-300-010`, `TX-PULSE-ATEX-HP-100-010`, `TX-PULSE-ATEX-V2-100-010`, `TX-PULSE-300-009`, `TX-PULSE-HP-100-009`, `TX-CONTACT-300-012`, `TX-CONTACT-V2-100-012`, `ENLESS-CO2`, `ENLESS-4-20mA`, `ENLESS-0-5V`, `ENLESS-0-10V` |
| ENLESS (série 600) | `TX-TH-AMB-600-021`, `TX-VOC-TH-AMB-600-022`, `TX-CO2-VOC-TH-AMB-600-023`, `TX-TEMP-INS-600-031`, `TX-TEMP-CONT1-600-032`, `TX-TEMP-CONT1-MP-600-033`, `TX-TH-600-034`, `TX-4-20-mA-600-035`, `TX-PULSE-600-036`, `TX-PULSE-ATEX-600-037`, `TX-PULSE-LED-600-038`, `TX-CONTACT-600-039`, `TX-TH-MINI-600-050`, `TX-TH-AMB-600-051`, `TX-TH-AMB-E-LINK-600-052`, `TX-CO2-TH-AMB-600-053`, `TX-TEMP-CONT2-600-232`, `TX-TEMP-CONT2-MP-600-233` |
| eWattch | `EWATTCH_AMB` |
| EVVOS | `EVVOS-ONESENSE-P-VOLT`, `EVVOS-ONESENSE-P-CURR`, `EVVOS-ONESENSE-P-VOLT-GNSS`, `EVVOS-ONESENSE-P-CURR-GNSS` |
| EXEM | `EXEM-OdO`, `EXEM-OdO-V2` |
| GESOP | `GESOP-CEGI-1`, `GESOP-CEGI-2`, `GESOP-CEGI-3-4` |
| INS | `INS-ACS-SWITCH` |
| Itron | `ITRON-CMI4130` |
| Kamstrup | `KAMSTRUP-WM`, `KAMSTRUP-CMI4140`, `KAMSTRUP-OMS-LW-WM` |
| MCF | `MCF-LW12CO2` |
| MClimate | `MCLIMATE-TVALVE`, `MCLIMATE-FLOOD` |
| Nexelec | `NEXELEC-INSAFE-CARBON`, `NEXELEC-INSAFE-CARBON-V2`, `NEXELEC-INSAFE-PILOT`, `NEXELEC-ATMO-LORA`, `NEXELEC-FEEL`, `NEXELEC-RISE`, `NEXELEC-MOVE`, `NEXELEC-SIGN` |
| NKE | `NKE-PILOT`, `NKE-INO`, `NKE-TIC-PMEPMI` |
| SECBOX | `SECBoxV1` |
| SENSUS | `SENSUS-POLLUTHERM` |
| Smilio | `SmilioAction_RC1`, `SmilioAction_RC2`, `SmilioAction_RC3` |
| SOFREL | `SOFREL-TEMP`, `SOFREL-TEMP-S`, `SOFREL-TEMP-HR`, `SOFREL-TEMP-HR-S`, `SOFREL-TEMP-HR-CO2`, `SOFREL-TEMP-HR-CO2-S` |
| STREGA | `STREGA-VALVE` |
| UnaBell | `UNABELL` |
| Modèle générique | `MODEL_GENERIQUE` |

**Remarque** : la bibliothèque de décodeurs est commune à d'autres interfaces IoT de DevI/O (DevIOIESigFox, DevIOIELoRaWan, DevIOIEObjenious, DevIOIEOrange) ; la liste comprend donc des modèles dont le nom désigne un capteur LoRaWAN.

### Lecture du bloc INFO

Pour limiter le nombre de requêtes vers le backend, la lecture d'un bloc `INFO` n'interroge pas le backend :

-   en lecture périodique ;
-   pour un équipement connecté par un appel entrant (callback) ;
-   si la valeur a moins de 3600 s (message `Rate limiting don't read the Bloc INFO`) ;
-   si un message descendant est en attente pour l'équipement (message `give priority to DOWNLINK Blocs`) ;
-   si l'équipement a reçu des callbacks et que le capteur n'en fait pas partie.

### Liaison descendante

À la réception d'un callback `BIDIR` qui demande un acquittement (`ack` à `true`), l'interface mémorise la demande. À la lecture suivante du bloc `DOWNLINK` du capteur, elle encode les valeurs des données du bloc selon le modèle `-M` du bloc et répond au callback. Sans valeur à envoyer, la réponse est le code HTTP 204. Un callback `BIDIR` sans demande d'acquittement reçoit directement la réponse 204.

La lecture d'un bloc `DOWNLINK` sans demande en attente est signalée par le message `not find a DOWNLINK to do for device(...)`.

### Réception des callbacks

Si `-LISTEN` ou, à défaut, `-BACKURL` est renseigné, l'interface démarre un serveur HTTP à l'écoute de cette URL et le redémarre s'il s'arrête. Ce serveur n'accepte que des requêtes `POST` de type `application/json` dont le chemin contient `UPLINK`, `BIDIR` ou `ACKNOWLEDGE`.

À la réception d'un callback :

-   l'équipement destinataire est celui dont l'adresse est le champ `deviceType` du message ; en mode un capteur par équipement, c'est l'identifiant du capteur (champ `device`) ; en mode réorganisation (`-BID`), l'équipement est retrouvé dans la base locale à partir du capteur ;
-   si l'équipement n'est pas connecté, l'interface demande au serveur DevI/O sa connexion ;
-   sauf avec `-NUD`, le message est décodé et les valeurs sont transmises au serveur DevI/O.

En mode réorganisation avec `-CBS` 1 ou plus, un callback `BIDIR` sans demande d'acquittement n'est pas décodé : le message est traité à la réception du callback DATA_ADVANCED.

Si le fichier `<Base>\Http.dvo` existe, sa première ligne (1023 caractères au plus) est ajoutée, dans l'en-tête HTTP `API-KEY`, aux callbacks créés par l'autodécouverte.

**Attention** : le serveur HTTP de l'interface ne contrôle pas la valeur de l'en-tête `API-KEY` des callbacks reçus.

### Reprise des callbacks non délivrés

Si `-MISC` est supérieur à 0 et `-GRP` renseigné, l'interface demande toutes les `-MISC` minutes au backend la liste des callbacks non délivrés du groupe. Ceux dont l'URL se termine par `/BIDIR`, `/UPLINK` ou `/ACKNOWLEDGE` sont traités comme s'ils avaient été reçus. L'horodatage du plus récent est mémorisé dans le fichier `<Base>\MiscApis.dvo` ; sans ce fichier, `-MAXD` limite la profondeur de la première reprise.

### Autodécouverte en mode standard

Sans `-BID`, l'autodécouverte enchaîne les étapes suivantes :

-   lecture du fichier d'import et création des blocs, données et historiques de chaque capteur ;
-   recherche des device types (limitée au groupe `-GRP` et à ses sous-groupes s'il est renseigné) : device type de même nom que l'adresse de l'équipement et, sauf avec `-NG`, device type « corbeille » dont le nom contient `GARBAGE` dans le même groupe ;
-   création des device types manquants (la corbeille sous le nom `GARBAGE_<contractId>`), ou mise à jour du device type de l'équipement ;
-   recherche des capteurs du device type : sauf avec `-NG`, ceux qui ne figurent pas dans le fichier d'import sont transférés vers la corbeille ;
-   si le fichier ne contient aucun capteur pour l'équipement, suppression du device type de l'équipement (sauf avec `-NG`) ;
-   recherche de chaque capteur du fichier : transfert vers le device type de l'équipement s'il est ailleurs, création avec son code PAC s'il n'existe pas ;
-   si `-BACKURL` est renseigné et que `callbackType` vaut `UPLINK` ou `BIDIR`, suppression des callbacks existants dont l'URL se termine par `/UPLINK`, `/BIDIR` ou `/ACKNOWLEDGE`, puis création des callbacks.

### Mode un capteur par équipement

Avec `-ONE`, si l'argument `-SIGFOX` est absent ou si le fichier ne peut pas être ouvert, et toujours avec `-FORCEONE`, l'autodécouverte crée les blocs du seul capteur dont l'identifiant est l'adresse de l'équipement et le modèle `-ETYPE`, sans dialogue avec le backend. Les paramètres de l'équipement deviennent les paramètres du capteur (par exemple `-KEY`).

### Réorganisation du backend par modèle (`-BID`)

Avec `-BID <identifiant>`, l'autodécouverte range les capteurs dans des device types nommés `<Modèle>[<identifiant>]` et ne crée plus de device type par adresse d'équipement. La base locale associe chaque capteur à son équipement. Les échanges avec le backend sont les suivants :

-   recherche des device types `<Modèle>[<identifiant>]` des modèles du fichier, et des device types `SUSPENDED`, `OFF CONTRACT` et `REPLACE` ;
-   création des device types manquants, ou mise à jour des existants si la colonne `updateModel` vaut `true` ;
-   création ou mise à jour des callbacks de ces device types, toujours actifs : UPLINK (ou DATA_ADVANCED avec `-CBS` 1 ou plus) pour les modèles sans liaison descendante ; BIDIR et ACKNOWLEDGE, plus DATA_ADVANCED avec `-CBS` 1 ou plus, pour les modèles avec liaison descendante ;
-   recherche de chaque capteur : transfert vers son device type s'il est ailleurs, création s'il n'existe pas ; la colonne `productCertificate` donne la clé de certificat produit des capteurs créés, sinon ils sont enregistrés comme prototypes ;
-   les capteurs retirés de l'équipement depuis l'autodécouverte précédente sont suspendus puis transférés vers `SUSPENDED` ;
-   les capteurs suspendus présents dans le fichier sont réactivés ; avec `-ACT`, seulement si leur jeton est à l'état 0 ou s'ils n'ont pas de jeton ;
-   les capteurs à transférer qui n'ont pas de jeton valide reçoivent si possible, par une opération de remplacement passant par le device type `REPLACE`, le jeton d'un capteur de `SUSPENDED`, en commençant par la date de fin de jeton la plus lointaine ;
-   les capteurs de `SUSPENDED` absents du fichier dont le jeton n'est pas à l'état 0, ou qui n'ont pas de jeton, sont transférés vers `OFF CONTRACT` ;
-   les opérations de masse (transfert, création, suspension, réactivation, remplacement) sont lancées sous forme de tâches du backend, dont l'interface attend la fin.

### Corps des callbacks créés

-   Callback de données UPLINK ou BIDIR (mode standard) : champs `deviceType` (adresse de l'équipement), `device`, `data`, `time`, `rssi` (avec `-CBD` 1 ou plus), `ack` (BIDIR seulement) et `decoders` (modèle et coefficients de chaque capteur).
-   Callback de service DATA_ADVANCED (`-CBS` 1 ou plus) : champs `deviceType`, `device`, `data`, `time`, `decoders`, `lqi`, `seqNumber`, et `duplicates` avec `-CBS` 2 ou plus.
-   Callback de service ACKNOWLEDGE : champs `deviceType`, `device`, `time`, `infoCode`, `infoMessage`, `downlinkAck`, `downlinkOverusage`.
-   En mode réorganisation, les corps ne contiennent ni `deviceType` ni `decoders`, et l'en-tête HTTP `Model` donne le modèle du device type.

### Fichier d'arguments `<Nom>_Arg.dvo`

À son initialisation, l'interface lit le fichier `<Base>\<Nom>_Arg.dvo` s'il existe. Seule sa première ligne est prise en compte ; elle contient des arguments au même format que le champ Arguments de l'interface, ce qui permet de dépasser la longueur de ce champ. Si le fichier est absent ou si sa première ligne est vide, il est ignoré. Son utilisation est signalée au démarrage par le message `Use Arguments[...] in file[...]`.

Lorsque la ligne est utilisée :

-   les options sans valeur (`-LOG`, `-VERBOSE`, `-PL`, `-ALM`, `-NG`, `-ONE`, `-FORCEONE`, `-BIDIR`, `-NUD`, `-ACT`) prennent la valeur lue dans la ligne : absentes de la ligne, elles sont désactivées même si elles figurent dans les arguments de l'interface ;
-   les options avec valeur par défaut (`-BASEURL`, `-GRP`, `-BID`, `-BACKURL`, `-LISTEN`, `-IT`, `-MISC`, `-CBS`, `-MAXD`, `-MAXR`) absentes de la ligne reprennent leur valeur par défaut ;
-   `-USER` et `-PWD` absents de la ligne gardent la valeur des arguments de l'interface ;
-   `-PROXY`, `-CBD`, `-SNI` et `-IHDC` ne sont jamais lus dans ce fichier : ils restent ceux des arguments de l'interface.

**Attention** : `-LOG` lu dans ce fichier est sans effet, les traces étant activées avant sa lecture.

### Fichiers de l'interface

L'interface crée ou utilise les fichiers suivants dans le répertoire de la base DevI/O (`<Base>`), où `<Nom>` est le nom du serveur DevI/O suivi du mnémonique de l'interface :

| Fichier | Contenu |
|---|---|
| `<Nom>_Arg.dvo` | arguments de l'interface (facultatif, voir ci-dessus) |
| `Http.dvo` | valeur de l'en-tête `API-KEY` des callbacks créés (facultatif) |
| `MiscApis.dvo` | horodatage, en millisecondes, du callback non délivré le plus récent traité par la reprise `-MISC` |
| `SQLite_<Nom>.db` | base locale : paramètres de chaque capteur et équipement associé |
| `SQLite_<Nom>_backup.db` | copie de la base locale faite au début de chaque autodécouverte ; elle est restaurée si la base ne peut pas être ouverte |

### Exemples

Arguments d'une interface en mode standard, avec callbacks et reprise des callbacks non délivrés toutes les 60 minutes :

```
-LOG -USER <login> -PWD <mot de passe> -BACKURL http://<adresse publique>:<port>/ -LISTEN http://<adresse locale>:<port>/ -GRP <id groupe> -MISC 60 -MAXD 7
```

Arguments d'une interface en mode réorganisation du backend, avec callbacks DATA_ADVANCED :

```
-USER <login> -PWD <mot de passe> -BACKURL http://<adresse publique>:<port>/ -BID PC1 -CBS 1 -ACT
```

Paramètres d'un équipement en mode un capteur par équipement, avec liaison descendante (`-BIDIR` aussi dans les arguments de l'interface) et mnémoniques en français :

```
-ONE -ETYPE ACW-v2-TH -BIDIR -FR
```

## FAQ et dépannage

### Problèmes courants

| Message ou situation | Cause | Correction |
|---|---|---|
| autodécouverte en échec, statut `DEVIO_EQUIPMENT_DISCONNECTION` | l'équipement n'est pas connecté | connecter l'équipement avant de lancer l'autodécouverte |
| `Decoder Not Found !!`, statut `DEVIO_NOT_SUPPORTED` | modèle (`-ETYPE` ou colonne `Model`) absent de la liste des équipements supportés | corriger la valeur du modèle |
| statut `DEVIO_AUTHENTICATION_FAILURE` | le backend refuse l'identifiant ou le mot de passe (HTTP 401) | vérifier `-USER` et `-PWD` de l'« API access » |
| statut `DEVIO_BAD_CONFIG` à l'autodécouverte | colonne obligatoire absente ou mal orthographiée dans le fichier d'import, valeur manquante, ou base locale inaccessible | corriger la première ligne du fichier (noms sensibles à la casse) |
| aucun callback créé dans le backend | `-BACKURL` vide, ou colonne `callbackType` absente ou différente de `UPLINK` et `BIDIR` (mode standard) | renseigner `-BACKURL` et `callbackType` |
| aucun callback reçu | `-LISTEN` et `-BACKURL` vides (serveur HTTP non démarré), ou `-BACKURL` non joignable depuis le backend | renseigner `-LISTEN` ou `-BACKURL` ; vérifier la redirection vers le point d'écoute |
| callbacks reçus mais valeurs non mises à jour | `-NUD` présent | retirer `-NUD` |
| bloc `DOWNLINK` absent après l'autodécouverte | modèle sans liaison descendante, ou conditions de création non remplies | voir les conditions au paragraphe « Blocs et données » |
| `Bad Suffix Bloc Address`, statut `DEVIO_BAD_PARAMETERS` | lecture d'un bloc dont l'adresse ne se termine ni par `_INFO` ni par `_DOWNLINK` | ne pas lire les blocs principaux : ils sont alimentés par l'historique et les callbacks |
| bloc `INFO` non rafraîchi | lecture périodique, valeur de moins de 3600 s ou message descendant en attente | voir « Lecture du bloc INFO » |
| reprise `-MISC` jamais effectuée | `-GRP` vide | renseigner `-GRP` |
| `-PROXY`, `-CBD` ou `-SNI` ignorés | ces options sont placées dans `<Nom>_Arg.dvo`, qui ne les relit pas | les placer dans les arguments de l'interface |
| options sans valeur désactivées malgré les arguments de l'interface | le fichier `<Nom>_Arg.dvo` est utilisé et ne les contient pas | les ajouter dans la première ligne du fichier |
| `Equipment(...): unsollicited disconnection` | délai d'inactivité `-IT` écoulé, ou requête en échec après les reprises | vérifier l'accès au backend ; ajuster `-IT` |

### Diagnostic

-   `-LOG` : enregistrement des traces de l'interface dans des fichiers journaux.
-   `-VERBOSE` : trace détaillée de chaque échange HTTP avec le backend (lignes `HttpRequest Debug`).
-   Les requêtes reçues par le serveur HTTP de l'interface (en-têtes, réponses) sont affichées dans la console de l'interface.

Messages fréquents :

| Message | Signification |
|---|---|
| `Decoder Not Found !!` | aucun décodeur pour le modèle du capteur |
| `Equipment(...) not connected` | requête reçue pour un équipement non connecté |
| `Bad Suffix Bloc Address` | lecture d'un bloc dont l'adresse ne se termine ni par `_INFO` ni par `_DOWNLINK` |
| `Rate limiting don't read the Bloc INFO` | lecture du bloc `INFO` ignorée : valeur de moins de 3600 s |
| `give priority to DOWNLINK Blocs` | lecture différée : un message descendant est en attente |
| `not find a DOWNLINK to do for device(...)` | lecture du bloc `DOWNLINK` sans message descendant en attente |
| `Equipment(...): unsollicited disconnection` | délai d'inactivité `-IT` écoulé, ou requête en échec après les reprises |
| `Use Arguments[...] in file[...]` | arguments lus dans le fichier `<Nom>_Arg.dvo` |

Statut des données selon la réponse HTTP du backend : 200, 201 et 204 donnent `DEVIO_OK` ; 400 `DEVIO_BAD_PARAMETERS` ; 401 `DEVIO_AUTHENTICATION_FAILURE` ; 403 `DEVIO_ACCES_DENIED` ; 300 à 310 et 404 `DEVIO_NOT_FOUND` ; 500 `DEVIO_ILLEGAL` ; tout autre code `DEVIO_MAX_ECHANGES`.

Statuts de l'autodécouverte (une étape du dialogue avec le backend en échec fait échouer l'autodécouverte) :

| Code | Statut DevI/O | Signification |
|---|---|---|
| 0 | `DEVIO_OK` | autodécouverte réussie |
| 5 | `DEVIO_NOT_SUPPORTED` | modèle de capteur sans décodeur |
| 6 | `DEVIO_SYSTEM_ERROR` | échec d'une requête HTTP après les reprises |
| 7 | `DEVIO_ILLEGAL` | réponse HTTP 500 du backend |
| 9 | `DEVIO_NO_DATA` | fichier d'import vide, ou aucun capteur à traiter |
| 10 | `DEVIO_NOT_FOUND` | réponse HTTP 404 ou 300 à 310 du backend |
| 11 | `DEVIO_BAD_PARAMETERS` | réponse HTTP 400, ou au moins un capteur n'a pas pu être créé |
| 12 | `DEVIO_BAD_OBJECT` | bloc d'un capteur : certificat produit invalide (mode `-BID`) |
| 13 | `DEVIO_BAD_CONFIG` | colonne obligatoire absente ou valeur manquante dans le fichier d'import, ou base locale inaccessible |
| 16 | `DEVIO_MAX_ECHANGES` | autre code HTTP, ou réponse du backend qui n'est pas du JSON |
| 26 | `DEVIO_ALREADY` | identifiant de capteur en double dans le fichier |
| 28 | `DEVIO_ERROR_OPEN` | fichier d'import impossible à ouvrir |
| 30 | `DEVIO_ACCES_DENIED` | réponse HTTP 403, ou échec du transfert vers la corbeille `GARBAGE_<contractId>` |
| 31 | `DEVIO_NOT_AVAILABLE` | au moins un capteur n'a pas pu être transféré |
| 39 | `DEVIO_AUTHENTICATION_FAILURE` | réponse HTTP 401 : identifiant ou mot de passe refusé |
| 41 | `DEVIO_EQUIPMENT_DISCONNECTION` | équipement non connecté |
| 56 | `DEVIO_TASK_INHIBITION_ON` | échec de la réactivation de capteurs suspendus (mode `-BID`) |
| 57 | `DEVIO_TASK_INHIBITION_OFF` | échec de la suspension de capteurs (mode `-BID`) |
| 64 | `DEVIO_DATA_ERROR` | bloc d'un capteur : code PAC invalide |

## Annexes et références utiles

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Variables internes](../../Exploitation/Variables%20internes.md)
-   [Données IoT — Formats par fournisseur](../../Références/dataIoT.md)
