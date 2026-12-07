---
module: Trend iQxxx
version: '2.0'
executable: DevioIETrendIQNet.exe
kit: setup_DevIOIETrendIQNet
famille: à valider
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Mise au gabarit commun ; paramètres extraits du code DevI/O 17.5
    version: '2.0'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Option -AHB (historiques d’alarme rattachés au bloc de la donnée)
    version: '1.1'
  - date: 2024-03
    auteur: TECHNILOG
    modification: Mise à jour majeure du document
    version: '1.0'
---

# Documentation DevIO — Interface d'échanges Trend iQxxx

*Interface d'échanges Trend iQxxx — DevI/O 17.5.*

## 1. Présentation

L'interface d'échanges Trend iQxxx (exécutable `DevioIETrendIQNet.exe`) permet à DevI/O de dialoguer avec les contrôleurs IQ de la société Trend. Elle s'appuie sur la bibliothèque de communication Trend TCC (assemblies .NET livrées par le kit) : la connexion aux contrôleurs, aux cartes réseau Trend (3xtend, EINC) et aux modems Trend (TMNH, TMNE) est réalisée par cette bibliothèque.

Services assurés par l'interface :

- lecture des données temps réel (capteurs, entrées logiques, drivers, boutons, commutateurs, horloge du contrôleur) ;
- écriture des données temps réel (boutons, commutateurs, horloge, mise à l'heure du contrôleur) ;
- réception des alarmes émises par les contrôleurs et enregistrement dans un historique d'alarmes ;
- lecture des historiques de mesure (plots) ;
- lecture et écriture des programmes horaires ;
- autodécouverte des contrôleurs (chapitre 5).

**Familles de contrôleurs.** À la connexion, l'interface lit l'horloge et la référence du contrôleur (requête `T(H,N,D,M,Y),R(C)`) et classe le contrôleur d'après la réponse (DevioIETrendIq.cpp:578-630) :

| La réponse contient | Traitement par l'interface | Historiques de mesure (autodécouverte) |
|---|---|---|
| `IQ3` | famille IQ3 | par numéro de plot si la version (`Iss`) est supérieure ou égale à 2.1, sinon par numéro de capteur |
| `IQL`, `IQ2` ou `IQ1` | famille IQ2 (adresses avec le filtre `/?*`) | par numéro de capteur |
| autre (commentaire du code : IQ4, IQeco32 ou modèle futur) | famille IQ3 | par numéro de plot |

La liste commerciale des contrôleurs pris en charge (IQ21x, IQ22x, IQ23x, IQ241, IQ251, IQ3xcite, IQ3 BACnet) reprise de la documentation précédente n'est pas vérifiable dans le code : [à confirmer].

**Limites connues (code 17.5) :**

- les écritures périodiques ne sont pas transmises au contrôleur : la requête est acquittée avec le statut `DEVIO_NO_BD_REFRESH` (DevioIETrendIQxxx.cpp:1398-1402) ;
- les requêtes de lecture et d'écriture de l'heure équipement (`DEVIO_RID_READ_DAYTIME`, `DEVIO_RID_WRITE_DAYTIME`) sont refusées avec `DEVIO_NOT_SUPPORTED` (DevioIETrendIq.cpp:1696-1700) ; l'horloge se lit et s'écrit par les données `T(…)` et `SYNCHROTIME` (§4.4) ;
- les alarmes de boucle (`L`) ne sont historisées que sans l'option `-AHB` (DevioIETrendCallBack.cpp:240, 248).

## 2. Prérequis

Le kit `setup_DevIOIETrendIQNet` installe (setup_DevIOIETrendIQNet.iss:21-38) :

- l'exécutable de l'interface `DevioIETrendIQNet.exe` ;
- l'interface canal virtuelle `DevioICVirtual.exe` ;
- les DLL de la bibliothèque Trend TCC : `TccExePrivNet.dll`, `TccServer.dll`, `TccServices.dll`, `TcSupportBNET.dll`, `TcTuaCNET.dll`, `TpoLogA.dll`, `TpoTxtComms.dll` ;
- `LevelTCCTracer.dll` (réglage du niveau de trace de la bibliothèque TCC, option `-TCCLOG`) ;
- le fichier `TccServerNET.ini`, copié dans `C:\Windows` ;
- en option (tâche « Installer les fichiers debug de TCC »), les fichiers `.pdb` de la bibliothèque TCC.

**Interface canal.** Les canaux utilisés par l'interface sont rattachés à une interface canal pointant sur `DevioICVirtual.exe` : l'interface traite les requêtes `DEVIO_RID_INIT_INTERFACE_CHANNEL` et `DEVIO_RID_INCOMING_CALL_DESTINATION`, commentées « vient de IC virtual » dans le code (DevioIETrendIQxxx.cpp:1806-1818). L'adresse du canal est transmise à la bibliothèque TCC (voir §4.2).

**Réseau.** Les alarmes des contrôleurs sont reçues par un écouteur d'alarmes TCC ouvert sur le port 2774 par défaut, modifiable par l'option `-AP` (DevioIETrendIQxxx.cpp:411, 1593). Le protocole de transport de cet écouteur relève de la bibliothèque TCC : [à confirmer].

**Processus TCC.** Au démarrage, puis en cas d'exception non traitée, l'interface termine tout processus `TccExePriv.exe` en cours d'exécution (DevioIETrendIQxxx.cpp:1991-1993, 2022-2024).

**Licence.** Le code de l'interface ne contient aucune vérification de licence ; les conditions de licence du produit sont [à confirmer].

## 3. Principe de fonctionnement

**Connexion.** Sur une demande de connexion (canal ou connexion logique de l'équipement), l'interface construit l'adresse TCC du contrôleur à partir de l'adresse du canal, de l'adresse d'appel et de l'adresse de l'équipement (§4.2), puis envoie la requête `T(H,N,D,M,Y),R(C)`. Une réponse contenant `T(H=` valide la connexion ; l'interface mémorise alors la famille du contrôleur et l'écart entre son horloge et l'heure du PC (DevioIETrendIq.cpp:503-630). Si l'adresse TCC n'est pas exploitable, la connexion est refusée avec le statut `DEVIO_BAD_PARAMETERS` (DevioIETrendIq.cpp:271-289).

Plusieurs équipements de même adresse de canal et de même adresse d'appel (par exemple plusieurs contrôleurs derrière une même carte 3xtend) partagent un même contexte de communication ; à la déconnexion d'un équipement, le canal reste signalé connecté tant qu'un autre contrôleur de ce contexte est connecté (DevioIETrendIQxxx.cpp:1197-1232).

**Mise à l'heure automatique.** Avec l'option `-MCD n` (n > 0), lors d'une connexion logique de l'équipement, si l'horloge du contrôleur diffère de l'heure du PC de plus de n secondes, l'interface écrit l'heure locale du PC dans le contrôleur (DevioIETrendIq.cpp:735-742, 783-794).

**Lecture.** Les données sans bloc (ou d'un bloc d'adresse `FREE`) sont lues en une requête formée de leurs adresses séparées par des virgules. Pour un bloc, l'interface construit une requête limitée aux numéros des données du bloc, regroupés par plages (DevioIETrendIq.cpp:1365-1532) ; avec l'option `-OLDR`, l'adresse du bloc est envoyée telle quelle (DevioIETrendIq.cpp:1596-1601).

**Écriture.** La valeur est insérée dans l'adresse de la donnée après le premier caractère qui suit la parenthèse ouvrante (par exemple `K5(V)` devient `K5(V=21.500000)`) ; formats : booléen `=I` / `=O`, entier `=n`, réel `=%f`, chaîne `="…"` (DevioIETrendIq.cpp:1301-1343, 1642-1660). Les écritures sont précédées du code PIN de l'équipement lorsqu'il est renseigné (DevioIETrendIq.cpp:1806-1812).

**Alarmes.** Les alarmes émises par les contrôleurs sont reçues par l'écouteur d'alarmes TCC (port `-AP`, 2774 par défaut). L'interface les traduit en données DevI/O d'après le type d'élément et le code d'alarme (DevioIETrendCallBack.cpp:173-276) :

| Élément | Codes d'alarme | Donnée |
|---|---|---|
| Capteur (`S`) | `HIGH`, `CHIH` | `Sn(M0)` |
| Capteur (`S`) | `LOW`, `CLOW` | `Sn(M1)` |
| Capteur (`S`) | `OUTL`, `COUT` | `Sn(M2)` |
| Capteur (`S`) | `READ`, `O/OK` | `Sn(M3)` |
| Entrée logique (`I`) | `DI=1`, `CDI1`, `DI=0`, `CDI0` | `In(S)` |
| Boucle (`L`) | `SDEV`, `CSDV` | `Ln(M0)` (sans `-AHB` uniquement) |
| Boucle (`L`) | `PVFL`, `CPVF` | `Ln(M1)` (sans `-AHB` uniquement) |
| Driver (`D`) | `SDGT`, `CDGT` | `Dn(M0)` et `Dn(r1(S))` |
| Driver (`D`) | `MINT`, `CMNT` | `Dn(M1)` et `Dn(m1(S))` |

La valeur enregistrée vaut vrai à l'apparition et faux à la disparition ; l'horodatage est celui transmis par le contrôleur, converti en heure locale (DevioIETrendCallBack.cpp:309-326). L'alarme est attribuée à l'équipement d'adresse `L<lan>O<station> <identifiant>` (§4.2). Elle est enregistrée dans l'historique d'adresse `Histoalarms` de cet équipement (§4.5).

Lorsque l'alarme ne provient pas d'un modem d'une carte 3xtend connue et qu'un canal d'interface canal de type Ethernet a été initialisé, l'interface signale au serveur une connexion non sollicitée de l'équipement avant l'enregistrement, puis une déconnexion non sollicitée, si l'équipement n'était pas déjà connecté (DevioIETrendCallBack.cpp:353-365, 405-417).

**Appels entrants par modem.** Lorsqu'un modem Trend d'une carte 3xtend passe de l'état libre à l'état connecté, l'interface signale au serveur une connexion non sollicitée sur le canal correspondant, avec l'adresse d'appel `-PSTN <numéro>` (DevioIETrendCallBack.cpp:677-714). Le modem est raccroché à l'expiration du délai `-TIMEOUT` du canal (§4.1).

**Historiques de mesure.** Voir §4.5. L'équipement doit être connecté ; sinon la requête est acquittée avec `DEVIO_EQUIPMENT_DISCONNECTION` (DevioIETrendIQxxx.cpp:1356-1363).

**Programmes horaires.** Les requêtes fichier (`DEVIO_RID_FILE`) lancent la lecture ou l'écriture des programmes horaires du contrôleur ; le codage diffère entre familles IQ2 et IQ3 (DevioIETrendIQxxx.cpp:1420-1426, DevioIETrendIq.cpp:9952-9986).

**Durée de vie du contexte.** Le contexte de communication d'un site est libéré après 120 s sans événement de la bibliothèque TCC (DevioIETrendIq.cpp:10865-10870, DevioIETrendIQxxx.cpp:1559-1576).

## 4. Configuration dans DevI/O Studio

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, `-SINGLEWRITE`, etc.)
sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 4.1 Interface d'échanges

- Exécutable associé : `DevioIETrendIQNet.exe`.
- Argument(s) : options décrites ci-dessous. Le serveur ajoute les arguments de l'interface à la ligne de commande de l'exécutable (InterfaceEquipement.c:268-275) ; l'interface les analyse au démarrage (DevioIETrendIQxxx.cpp:1596-1665 et 2001-2009). Ces options sont donc de niveau Interface. La comparaison ne tient pas compte de la casse ; `-AP` et `-MCD` attendent leur valeur dans l'argument suivant (exemple : `-AP 2775`).
- `-IHDC` est recherché, comme sous-chaîne sensible à la casse, dans les arguments de l'interface reçus à l'initialisation (DevioIETrendIQxxx.cpp:426-428).
- Trace (Écran) : active l'affichage détaillé des messages de l'interface (`bScreen`, DevioIETrendIQxxx.cpp:420).

**Paramètre de canal `-TIMEOUT n`.** Pour un canal dont l'adresse désigne un modem Trend (`/TMN,` ou `/TMNE,`), l'interface recherche `-TIMEOUT ` suivi d'un nombre de secondes dans les paramètres du canal. À l'expiration de ce délai, armé lors d'un appel entrant ou d'une alarme reçue par ce modem, l'interface raccroche le modem. Valeur par défaut : 120 s (DevioIETrendInterface.h:139-144, DevioIETrendCallBack.cpp:1164-1177, DevioIETrendIQxxx.cpp:1448-1461). Ce paramètre appartient au canal, pas à l'interface d'échanges.

#### Arguments de l'interface d'échanges

| Option | Valeur par défaut | Description |
|---|---|---|
| `-IHDC` | sans valeur | Autodécouverte : pour chaque historique de mesure, crée une donnée dédiée `<adresse>_H` (entrée, périodicité 0) et rattache le lien d'historique à cette donnée, sans bloc. Recherche par sous-chaîne, sensible à la casse. |
| `-LOG` | sans valeur | Enregistre les messages de l'interface dans un fichier du répertoire des journaux DevI/O, nommé `<nom interne>_<horodatage>_logNNNN.txt` (DevIOScreenMsgLog). |
| `-OLDR` | sans valeur | Lecture des blocs à l'ancien format : l'adresse du bloc est envoyée telle quelle au contrôleur, au lieu d'une requête limitée aux numéros des données du bloc. |
| `-OLDH` | sans valeur | Historiques de mesure : les adresses `P<n>,<période>` sont lues, comme les adresses `LOG,…`, par l'objet de journal de la bibliothèque TCC, au lieu des requêtes `P<n>(Y,T,P,R,C)`. |
| `-PH2ENGIE` | sans valeur | Programmes horaires : un fichier de version 2 ou plus est traité en version 3 (commentaire du code : format V3 spécifique ENGIE pour les PHV2). |
| `-AHB` | sans valeur | Historique d'alarmes : liens et enregistrements rattachés au bloc de la donnée d'alarme, adresse de la donnée sans suffixe `_AH` ; l'autodécouverte ne crée pas `BlocAlarms` et crée les blocs même pour un seul élément ; les alarmes de boucle ne sont pas historisées. Sans `-AHB` : bloc `BlocAlarms`, données `<adresse>_AH` (voir §4.5). |
| `-AP` | 2774 | `-AP <port>` : port d'écoute des alarmes passé à l'écouteur d'alarmes TCC (TplAlarmChannel). |
| `-MCD` | 0 | `-MCD <n>` : écart d'horloge maximal toléré, en secondes. À la connexion logique de l'équipement, si l'horloge du contrôleur diffère de l'heure du PC de plus de n s, l'interface écrit l'heure du PC dans le contrôleur. 0 : pas de mise à l'heure. |
| `-TCCLOG` | sans valeur | Active les traces de la bibliothèque TCC au niveau le plus détaillé (Verbose), affichées dans les messages de l'interface avec le préfixe `TCCTRACER`. |

### 4.2 Équipements

**Adresse de l'équipement** : `L<lan>O<station>[ <identifiant>]`

- `<lan>` : texte compris entre `L` et `O`, converti en entier ;
- `<station>` : texte qui suit `O` jusqu'au premier espace, converti en entier (DevioIETrendIq.cpp:10762-10783) ;
- `<identifiant>` : l'interface reconstitue l'adresse de l'équipement d'une alarme reçue sous la forme `L<lan>O<station> <identifiant>`, où `<identifiant>` est le premier mot de l'identifiant d'équipement transmis par le contrôleur, ou `L<lan>O<station>` s'il est vide (DevioIETrendCallBack.cpp:287-298). Pour que les alarmes soient rattachées à l'équipement, son adresse DevI/O doit être identique à cette forme.

Exemple : `L1O20 IQ3_TEST`.

**Adresse d'appel de l'équipement** (numéro d'appel associé au canal) (DevioIETrendIq.cpp:10636-10760) :

- `-PSTN <numéro>`, avec un canal dont l'adresse contient `/TMN,` ou `/TMNE,` : appel par modem Trend ; `<numéro>` est le numéro composé ;
- `-TCP S <adresse IP ou nom d'hôte> <port>` : liaison IP ; l'adresse et le port, séparés par une virgule, sont ajoutés à l'adresse du canal (canal `TCP,,,` : `TCP,,,192.168.1.54,10101`) ;
- `<adresse IP ou nom d'hôte>:<port>` : liaison IP, même traitement ;
- vide : liaison directe, l'adresse du canal est utilisée seule.

Pour une liaison IP, le numéro de LAN utilisé est 0, sauf avec le paramètre d'équipement `-USELAN` (tableau ci-dessous).

**Adresse du canal.** Elle est transmise à la bibliothèque TCC comme point d'accès local. Lorsqu'elle contient `/TMN,` (modem TMNH) ou `/TMNE,` (modem TMNE), la partie qui précède désigne la carte 3xtend ou EINC et la partie qui suit le modem, dont les numéros sont donnés par `,L<n>` ou `,I<n>` (DevioIETrendIq.cpp:10640-10717). Exemples :

- canal IP : `TCP,,,` ;
- canal modem : `TCP,,,192.168.1.54,10009/TMN,,L62`.

La syntaxe complète des adresses TCC relève de la bibliothèque Trend : [à confirmer].

![Canal IP](<Images/TrendIQxxx/ihm-parametrage-3.png>){width=325px}

![Canal modem TMNH](<Images/TrendIQxxx/ihm-parametrage-4.png>){width=324px}

**Mot de passe de l'équipement (code PIN).** Le champ mot de passe de l'équipement est utilisé comme code PIN du contrôleur. Il n'est pris en compte que s'il est numérique ; sinon il est ignoré avec le message `ignore PIN CODE malformated` (DevioIETrendIq.cpp:257-268, 10795-10805). Le code PIN précède les écritures, la mise à l'heure et l'écriture des programmes horaires (DevioIETrendIq.cpp:809, 1809, 4974, 5234).

#### Arguments de l'équipement

| Option | Valeur par défaut | Description |
|---|---|---|
| `-USELAN` | sans valeur | Équipement joint en IP (adresse d'appel `-TCP S <hôte> <port>` ou `<hôte>:<port>`) : utilise le numéro de LAN de l'adresse de l'équipement au lieu du LAN 0. Recherche par sous-chaîne, sensible à la casse. |

#### Mots-clés de l'adresse de l'équipement

Sans objet.

### 4.3 Blocs

L'adresse d'un bloc commence par la lettre de l'entité et contient une parenthèse ouvrante ; le filtre `/?*` éventuel (famille IQ2) est conservé dans la requête de lecture (DevioIETrendIq.cpp:1365-1377). Les adresses créées par l'autodécouverte sont données au §4.4 et au chapitre 5. Un bloc d'adresse `FREE` est lu comme des données sans bloc (DevioIETrendIq.cpp:1552-1553).

#### Arguments des blocs

Sans objet.

#### Mots-clés de l'adresse des blocs

Sans objet.

### 4.4 Données

L'adresse d'une donnée est le mnémonique Trend de l'élément, transmis tel quel au contrôleur en lecture. Adresses créées par l'autodécouverte (DevioIETrendIq.cpp:6451-6686) :

| Élément | Adresse de la donnée | Sens | Bloc IQ3 | Bloc IQ2 |
|---|---|---|---|---|
| Capteur | `Sn(V)` | Entrée | `S(V,S)` | `S/?*(V,S)` |
| Entrée logique | `In(S)` | Entrée | `I(S)` | `I/?*(S)` |
| Driver | `Dn(V)` | Entrée | `D(l,V)` | `D/?*(l,V)` |
| Bouton | `Kn(V)` | Entrée/sortie | `K(V)` | `K/?*(V)` |
| Commutateur | `Wn(S)` | Entrée/sortie | `W(S)` | `W/?*(S)` |

`n` est le numéro de l'élément (exemple : `S5(V)`). Le format de la donnée est déterminé à l'autodécouverte d'après la valeur renvoyée : chaîne si elle contient des guillemets, réel si elle contient un point, booléen si elle contient `I` ou `O`, entier sinon ; réel par défaut. Une donnée d'adresse `(S)` est booléenne (DevioIETrendIq.cpp:6471-6511).

Données d'alarme créées par l'autodécouverte (DevioIETrendIq.cpp:6217-6448), toutes booléennes en entrée :

| Alarme | Adresse IQ2 | Adresse IQ3 | Bloc IQ2 | Bloc IQ3 |
|---|---|---|---|---|
| Capteur, seuil haut | `Sn(M0)` | `Sn(M0)` | `S/?*(M0,M1,M2,M3)` | `S(M0,M1,M2,M3)` |
| Capteur, seuil bas | `Sn(M1)` | `Sn(M1)` | idem | idem |
| Capteur, hors limites | `Sn(M2)` | `Sn(M2)` | idem | idem |
| Capteur, défaut matériel | `Sn(M3)` | `Sn(M3)` | idem | idem |
| Driver, relecture | `Dn(M0)` | `Dn(r1(S))` | `D/?*(M0,M1,M2,M3)` | `D(m1(S),r1(S))` |
| Driver, maintenance | `Dn(M1)` | `Dn(m1(S))` | idem | idem |
| Entrée logique | `In(K)` | `In(!)` | `I/?*(K)` | `I(!)` |

Horloge et mise à l'heure (DevioIETrendIq.cpp:5508-5582, 1624-1638) :

| Adresse | Format | Sens | Description |
|---|---|---|---|
| `T(H)` | entier | Entrée/sortie | heure de l'horloge du contrôleur |
| `T(N)` | entier | Entrée/sortie | minutes |
| `T(D)` | entier | Entrée/sortie | jour |
| `T(M)` | entier | Entrée/sortie | mois |
| `T(Y)` | entier | Entrée/sortie | année |
| `SYNCHROTIME` | booléen | Sortie | l'écriture de la valeur vrai, seule dans la requête, envoie l'heure locale du PC au contrôleur |

Les données `T(…)` sont regroupées par l'autodécouverte dans le bloc `T(H,N,D,M,Y)`.

**Fichier des programmes horaires.** L'autodécouverte crée une donnée fichier d'adresse `Planning`, en entrée/sortie (DevioIETrendIq.cpp:5584-5597).

#### Paramètres des données

Sans objet.

#### Mots-clés de l'adresse des données

Sans objet.

### 4.5 Historiques et alarmes

**Historique d'alarmes.** Son adresse doit être exactement `Histoalarms` (comparaison sensible à la casse, DevioIETrendIQxxx.cpp:1345). Une demande de lecture de cet historique ne renvoie aucune donnée : il n'est alimenté que par les alarmes reçues (DevioIETrendIQxxx.cpp:1345-1353). L'autodécouverte le crée avec le paramètre `-ALARMS` (DevioIETrendIq.cpp:6833-6835) ; ce paramètre n'est pas lu par l'interface.

![Historique d'alarmes](<Images/TrendIQxxx/ihm-parametrage-11.png>){width=371px}

Adresses des enregistrements d'alarme selon l'option `-AHB` de l'interface (DevioIETrendCallBack.cpp:332, 372-402 ; DevioIETrendIq.cpp:6849-6861) :

| Option | Bloc des liens et des enregistrements | Adresse de la donnée | Autodécouverte |
|---|---|---|---|
| sans `-AHB` (défaut) | `BlocAlarms` | adresse de la donnée d'alarme suivie de `_AH` (exemple : `S1(M0)_AH`) | crée le bloc `BlocAlarms` et ses données `…_AH` ; ne crée pas de bloc pour un groupe d'un seul élément |
| `-AHB` | bloc de la donnée d'alarme (formes IQ2 et IQ3 enregistrées toutes deux) | adresse de la donnée d'alarme (exemple : `S1(M0)`) | ne crée pas `BlocAlarms` ; crée les blocs même pour un seul élément ; ne crée pas les données d'alarme des entrées logiques, dont les liens pointent sur `In(S)` |

**Attention** : changer l'option `-AHB` sur un site existant change l'adresse des liens de l'historique d'alarmes ; l'autodécouverte doit être refaite.

**Historiques de mesure.** Deux formes d'adresse sont traitées (DevioIETrendIQxxx.cpp:1366-1371, DevioIETrendIq.cpp:1979-2009, 2139-2219) :

- `LOG,<n° de capteur>,<période en s>` : lecture par l'objet de journal de la bibliothèque TCC ; la période est convertie en intervalle TCC, valeurs reconnues : 1, 60, 300, 600, 900, 1200, 1800, 3600, 21600, 86400 s (DevioIETrendIq.cpp:2054-2092) ;
- `P<n° de plot>,<période en s>` (toute adresse contenant `P`) : lecture du plot par requêtes `P<n>(Y,T,P,R,C)` ; avec l'option `-OLDH`, ces adresses sont lues par l'objet de journal de la bibliothèque TCC, comme la forme précédente (DevioIETrendIq.cpp:2284-2293).

Une adresse non décodable est refusée avec le statut `DEVIO_BAD_CONFIG`.

![Historique de mesure](<Images/TrendIQxxx/ihm-parametrage-12.png>){width=368px}

#### Paramètres des historiques

Sans objet.

### 4.6 Arguments à classer

#### Arguments dont le niveau n'est pas établi par le code

Sans objet.

## 5. Autodécouverte et autoconfiguration

L'interface traite les requêtes d'autodécouverte (`DEVIO_RID_DISCOVERY`) d'un équipement connecté (DevioIETrendIQxxx.cpp:1427-1433). L'outil d'autodécouverte et d'autoconfiguration (module AC-XML) et le modèle d'équipement sont décrits ci-dessous d'après la documentation précédente ; leur fonctionnement propre ne relève pas du code de l'interface.

#### Arguments d'autodécouverte

Sans objet.

### 5.1 Entités créées

L'interface interroge successivement les capteurs, entrées logiques, boutons, commutateurs, drivers et plots du contrôleur (requêtes `T(M),S(V)`, `T(M),I(S)`, `T(M),K(V)`, `T(M),W(S)`, `T(M),D(V)`, puis `T(M),P1-250(P,Sc)` et `T(M),P251-500(P,Sc)` en famille IQ3, `T(M),P{S>0}(P,S)` en famille IQ2 ; DevioIETrendIq.cpp:1708-1732), puis crée (DevioIETrendIq.cpp:7466-8130) :

- l'équipement, avec la version logicielle du contrôleur lorsqu'elle est connue (DevioIETrendIq.cpp:7001-7016) ;
- un bloc par type d'élément (descriptions `Sensors`, `Inputs`, `Drivers`, `Knobs`, `Switchs`) contenant les données du §4.4 ; les blocs de boutons et de commutateurs portent le paramètre `-SINGLEWRITE` ; sans `-AHB`, un type ne comptant qu'un élément est créé sans bloc ;
- les blocs et données d'alarme des capteurs, drivers et entrées logiques (§4.4) ;
- un historique par plot, lié à la donnée échantillonnée : adresse `P<n>,<période>` en famille IQ3 lorsque le contrôleur est interrogé par numéro de plot (tableau du chapitre 1), `LOG,<n° de capteur>,<période>` sinon (DevioIETrendIq.cpp:5600-6015) ;
- l'historique `Histoalarms` (paramètre `-ALARMS`) et ses liens, plus le bloc `BlocAlarms` sans `-AHB` (§4.5) ;
- le bloc `T(H,N,D,M,Y)` (description `TIME_IQ`, paramètre `-SINGLEWRITE`), la donnée `SYNCHROTIME` et le fichier `Planning`, toujours créés (DevioIETrendIq.cpp:5508-5598).

Périodes des plots : le code de période renvoyé par le contrôleur est converti en secondes : 0 → 3600, 1 → 900, 2 → 86400, 3 → 60, 4 → 300, 5 → 600, 6 → 1200, 7 → 1800, 8 → 21600, 9 → 1, autre → 0 (DevioIETrendIq.cpp:5630-5676).

Option d'interface `-IHDC` : pour chaque historique de mesure, l'autodécouverte crée une donnée dédiée d'adresse `<adresse de la donnée>_H` (entrée, périodicité 0) et rattache le lien d'historique à cette donnée, sans bloc (DevioIETrendIq.cpp:5715-5727, 5894-5907).

### 5.2 Modèle d'équipement

Exemple de modèle d'équipement utilisé pour l'autodécouverte de contrôleurs joints en IP derrière une carte 3xtend, avec le paramètre `-USELAN` :

![Modèle d'équipement](<Images/TrendIQxxx/ihm-parametrage-6.png>){width=383px}

**Remarque** : l'adresse `??` du modèle d'équipement et les champs de délai de session et d'inactivité ne sont pas lus par le code de l'interface : [à confirmer].

### 5.3 Mise en œuvre avec le module AC-XML

Dans le module d'auto-configuration, renseigner :

- Équipement : mnémonique de l'équipement découvert ;
- Modèle : modèle d'équipement ;
- Mot de passe : code PIN numérique du contrôleur, facultatif (§4.2) ;
- Adresse : `L<lan>O<station> <identifiant>` (§4.2), exemple `L1O25 chauff` ;
- N° d'appel : `-PSTN <numéro>` ou `-TCP S <adresse IP> <port>` selon le canal (§4.2) ;
- Outil : Découverte, puis bouton Découvrir.

![Module AC-XML](<Images/TrendIQxxx/ihm-parametrage-14.png>){width=349px}

Le module propose ensuite l'autoconfiguration de l'équipement :

![Autoconfiguration](<Images/TrendIQxxx/autoconfiguration.png>){width=288px}

![Autoconfiguration réalisée](<Images/TrendIQxxx/autoconfiguration-2.png>){width=280px}

## 6. Statistiques et variables internes

Sans objet.

## 7. Diagnostic

- `-LOG` : enregistre les messages de l'interface dans un fichier du répertoire des journaux DevI/O, nommé `<nom interne>_<horodatage>_logNNNN.txt` (DevioIETrendIQxxx.cpp:423, DevIOScreen.c:182-188).
- Trace (Écran) de l'interface : messages détaillés des échanges.
- `-TCCLOG` : traces de la bibliothèque TCC au niveau le plus détaillé, affichées sous la forme `TCCTRACER(niveau|source|message)` (DevioIETrendIQxxx.cpp:2003-2006, DevioIETrendTCCTracer.cpp).

Messages et statuts émis par le code :

| Message ou statut | Signification |
|---|---|
| `ignore PIN CODE malformated` | mot de passe de l'équipement non numérique, ignoré |
| `tua is not connectable` / `DEVIO_BAD_PARAMETERS` | adresse TCC du contrôleur inexploitable (adresses de canal, d'appel ou d'équipement) |
| `CHANNEL NOT AVAILABLE` | modem Trend déjà occupé par un autre numéro (DevioIETrendIQxxx.cpp:1037-1051) |
| `config Address histo Error` / `DEVIO_BAD_CONFIG` | adresse d'historique de mesure non décodable |
| `DEVIO_EQUIPMENT_DISCONNECTION` | requête sur un équipement non connecté |
| `DEVIO_NO_BD_REFRESH` | écriture périodique ignorée |
| `DEVIO_NOT_SUPPORTED` | lecture ou écriture de l'heure équipement non prise en charge |
| `<n> TccExePriv Kill` | nombre de processus `TccExePriv.exe` terminés au démarrage |

## 8. Exemples

Contrôleur IQ3 joint en IP :

- Interface d'échanges : exécutable `DevioIETrendIQNet.exe`, arguments `-LOG -AHB` ;
- Canal (interface canal `DevioICVirtual.exe`) : adresse `TCP,,,` ;
- Équipement : adresse `L1O25 chauff`, adresse d'appel `-TCP S 192.168.1.54 10101`, mot de passe `9999` ; paramètre `-USELAN` si le contrôleur doit être joint sur son LAN réel ;
- Historique d'alarmes : adresse `Histoalarms`, paramètre `-ALARMS` ;
- Historique de mesure : adresse `LOG,2,1800` (capteur 2, période 1800 s) ou `P2,1800` (plot 2).

Contrôleur joint par modem TMNH derrière une carte 3xtend :

- Canal : adresse `TCP,,,192.168.1.54,10009/TMN,,L62`, paramètre de canal `-TIMEOUT 60` ;
- Équipement : adresse d'appel `-PSTN <numéro>`.

## 9. Annexes

**Points à confirmer :**

- liste commerciale des contrôleurs pris en charge ;
- syntaxe complète des adresses TCC (canal, carte 3xtend ou EINC, modems) ;
- protocole de transport de l'écouteur d'alarmes (port `-AP`) ;
- rôle de l'adresse `??` et des délais de session du modèle d'équipement ;
- famille IQ2 avec `-AHB` : les liens et enregistrements d'alarme des drivers utilisent le bloc `D/?*(M0, M1, M2, M3)` (avec espaces, DevioIETrendIq.cpp:8061, DevioIETrendCallBack.cpp:254), alors que l'autodécouverte crée le bloc `D/?*(M0,M1,M2,M3)` (sans espaces, DevioIETrendIq.cpp:8004) ; incidence à vérifier.
