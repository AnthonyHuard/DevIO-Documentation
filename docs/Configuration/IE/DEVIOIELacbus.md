---
module: Lacbus
version: '2.0'
executable: DevIOIELacbus.exe
kit: setup_DevIOIELacbus
revisions:
  - date: 2024-03
    auteur: TECHNILOG
    modification: Mise à jour majeure du document
    version: '1.0'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options vérifiées sur DevI/O 17.5
    version: '2.0'
---

# DevIOIELacbus

## Introduction

L'interface d'échanges **DevIOIELacbus** met en œuvre dans DevI/O les protocoles **LACBUS-RTU** et **SOFBUS-PL** des postes locaux de télégestion LACROIX Sofrel. Ces protocoles sont transportés par des trames Modbus : l'interface échange avec le poste local des **unités d'information** (UI), lues et écrites sous forme de mots Modbus, et s'appuie sur une **table de contrôle** propre à chaque poste central, qui décrit l'emplacement des unités d'information dans le poste local.

Dans DevI/O Studio, chaque unité d'information correspond à un **bloc** de l'équipement.

Cette interface permet :

-   la lecture des états et valeurs instantanés du poste local ;
-   l'écriture des consignes et réglages, avec ou sans verrouillage ;
-   la lecture des historiques et du journal des alarmes, et l'acquittement des alarmes ;
-   la mise à l'heure du poste local ;
-   la lecture et l'écriture des plannings (programmes horaires) et des fichiers de badges ;
-   la lecture directe de mots et de bits Modbus ;
-   le traitement des appels entrants des postes locaux ;
-   l'autodécouverte des données d'un équipement.

**Compatibilité et fonctions supportées :**

| Fonction | Support |
|---|:---:|
| LACBUS-RTU (protocole par défaut) | x |
| SOFBUS-PL (`-SOFBUS`) | x |
| Liaison TCP/IP (bibliothèque `TCPIP`) | x |
| Liaison série ou modem (bibliothèque `RTUMaster`) | x |
| Lecture des états et valeurs instantanés | x |
| Écriture des consignes et réglages | x |
| Historiques et journal des alarmes | x |
| Acquittement des alarmes (`-ACQALARM`) | x |
| Mise à l'heure (`-UPDTIME`) | x |
| Bilans (SOFBUS-PL) | non opérationnel en 17.5 |
| Plannings | x |
| Badges | x |
| Appels entrants | x |
| Autodécouverte | x |

**Prérequis :**

-   Le kit `setup_DevIOIELacbus` installe dans le répertoire Bin de DevI/O :
    -   `DevIOIELacbus.exe` : l'interface d'échanges ;
    -   `DevIOIEDLLModbusTCPIP.dll` : bibliothèque de liaison Modbus sur TCP/IP ;
    -   `DevIOIEDLLModbusRTUMaster.dll` : bibliothèque de liaison Modbus sur liaison série ou modem.
-   Les bibliothèques de liaison sont chargées depuis le répertoire Bin de DevI/O et doivent être signées : sinon, l'interface affiche « Modbus layer ... not signed or invalid certificate » et son initialisation échoue.
-   Une interface canal et un canal pour joindre chaque équipement : les trames sont émises et reçues sur le canal associé à l'équipement. L'exemple de ce document utilise l'interface canal DevIOICSocket (TCP/IP).

### Principe de fonctionnement

**Connexion** : à la connexion d'un équipement, l'interface lit ses paramètres, puis lit la table de contrôle du poste local correspondant au numéro de poste central (`-PC`). Elle vérifie ensuite l'identité du poste local : le numéro de poste local et les codes d'identification lus doivent correspondre au champ Adresse de l'équipement (ou le numéro de série, avec `-ASN`). En LACBUS-RTU, lorsque le champ Mot de passe de l'équipement est renseigné, l'interface envoie ensuite le mot de passe au poste local. Tout échec refuse la connexion.

**Lecture** : chaque lecture d'un bloc lit l'unité d'information désignée par l'adresse du bloc, à l'emplacement indiqué par la table de contrôle (relue au préalable si l'unité d'information a déjà été lue depuis la dernière lecture de la table de contrôle). Les données du bloc sont reconnues par leur adresse (par exemple `TS3`, `AI12`) ; une donnée absente de l'unité d'information reçue conserve le statut `DEVIO_NO_BD_REFRESH` (22).

**Écriture** : l'écriture d'une donnée de consigne ou de réglage envoie au poste local une unité d'information de commande. Par défaut, la valeur est verrouillée (forcée) dans le poste local ; avec `-NOLOCK`, elle est envoyée sans verrouillage.

**Fin de communication** : à la déconnexion, l'interface envoie au poste local une unité d'information de fin d'échange, qui contient l'heure du serveur DevI/O si `-UPDTIME` est présent, et l'acquittement des alarmes si `-ACQALARM` est présent et que les états instantanés ont été lus pendant la connexion.

**Historiques** : la lecture d'un historique lit l'unité d'information des historiques du poste local ; avec `-FULLHISTO`, la lecture se poursuit tant que le poste local signale des historiques restants.

**Maintien de connexion** : lorsqu'aucun échange n'est en cours avec un équipement connecté, l'interface relit sa table de contrôle toutes les `-KAP` secondes, au plus `-KAM` fois de suite.

**Appels entrants** : un poste local qui appelle DevI/O est identifié par sa table de contrôle (SOFBUS-PL, liaison série ou modem) ou par l'unité d'information qu'il envoie (LACBUS-RTU sur TCP/IP) ; voir « Appels entrants » dans les détails techniques.

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Déclaration de l'interface d'échanges (`IE_LACBUS`)

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIELacbus.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIELacbus.exe`.
-   **Argument(s)** : arguments du tableau ci-dessous, séparés par des espaces (par exemple `-DLL TCPIP -PC 1 -LOG`). L'argument `-DLL` est obligatoire.
-   **Attente réponse par défaut, Nb reprises** : utilisés pour les échanges avec un poste local entrant non encore connecté ; un équipement connecté utilise ses propres valeurs.
-   **Trace (Écran)** : affiche les messages de trace de l'interface (voir « Diagnostic »).

**Remarque** : la valeur de `-DLL` associe une bibliothèque de liaison à chaque canal. Par exemple, `-DLL TCPIP` utilise Modbus sur TCP/IP pour tous les canaux, et `-DLL Modem*:RTUMaster,Canal_TCP*:TCPIP` utilise la liaison série ou modem pour les canaux dont le nom commence par `Modem` et TCP/IP pour ceux dont le nom commence par `Canal_TCP`. Un équipement dont le canal ne correspond à aucun élément de la liste ne peut pas être joint (« no DLL found »). Les filtres sont essayés dans l'ordre alphabétique de leur texte : ils ne doivent pas se recouvrir.

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-ASN` | Le champ Adresse des équipements contient le numéro de série du poste local au lieu de `-MOD n -ID1 x -ID2 y`, au format `NN-NNN-NNNNN` (ancien format, adresse de moins de 15 caractères) ou `NN-NNNNN-NNNNNN` (13 chiffres). À la connexion, le numéro de série lu dans le poste local doit correspondre à l'adresse (les tirets sont ignorés), sinon la connexion est refusée. L'adresse Modbus et les codes d'identification sont alors appris de la table de contrôle. | sans valeur |
| `-CTO` | Appel entrant : délai maximal, en secondes, entre la réception de l'appel et la connexion de l'équipement par le serveur DevI/O. À l'échéance, l'interface envoie à l'équipement l'unité d'information de fin d'échange puis demande la déconnexion. 0 ou absent : pas de délai. | 0 (pas de délai) |
| `-DLL` | Bibliothèques de liaison Modbus, par canal : liste séparée par des virgules d'éléments `[<canal>:]<bibliothèque>`. Pour chaque élément, l'interface charge `DevIOIEDLLModbus<bibliothèque>.dll` depuis le répertoire Bin de DevI/O ; bibliothèques livrées par le kit : `TCPIP` et `RTUMaster`. `<canal>` est le nom du canal, où `*` remplace une suite de caractères et `?` un caractère ; sans `<canal>`, la bibliothèque s'applique à tous les canaux. Les filtres sont essayés dans l'ordre alphabétique de leur texte et non dans l'ordre de la liste : ne pas faire se recouvrir les filtres (un élément sans `<canal>` l'emporte sur tous les autres). Argument obligatoire : en son absence, l'initialisation échoue avec le statut `DEVIO_BAD_PARAMETERS` (11) ; une bibliothèque introuvable ou non signée donne le statut `DEVIO_ERROR_LOAD` (4). | aucune |
| `-IHDC` | Autodécouverte et appels entrants LACBUS-RTU : les données d'historique sont placées dans un bloc distinct `UI_H` (en plus des données temps réel du bloc `UI_I`), et les enregistrements reçus sur appel entrant portent l'adresse de bloc `UI_H`. Sans cet argument, les liens d'historique désignent les données du bloc `UI_I`. | sans valeur |
| `-KAM` | Maintien de connexion : nombre maximal de relectures consécutives de la table de contrôle. Le compteur est remis à zéro par tout autre échange avec l'équipement. 0 : pas de limite. | 12 |
| `-KAP` | Maintien de connexion : période en secondes. Lorsqu'aucun échange n'est en cours avec un équipement connecté, sa table de contrôle est relue à cette période. 0 : pas de maintien de connexion. | 5 |
| `-LOG` | Enregistre les messages de trace de l'interface dans un fichier journal portant le nom interne de l'interface, dans le répertoire des journaux DevI/O. | sans valeur |
| `-MAXD` | Profondeur de lecture des historiques en jours : en version 17.5, seul le message « Accepting data not older than `<n>` days » est affiché ; aucun enregistrement n'est écarté. | 0 |
| `-NOLOCK` | Écriture des consignes et réglages sans verrouillage : la valeur est envoyée sans forçage. Sans cet argument, les écritures de `TCx`, `TRx`, `DOx` et `AOx` sont accompagnées d'un verrouillage (forçage) de la valeur dans le poste local. Placé sur l'interface, s'applique à tous ses équipements ; il peut aussi être placé sur un équipement ou dans le champ Paramètres d'une donnée. Également accepté au niveau : Équipement, Donnée. | sans valeur |
| `-PC` | Numéro de poste central, de 1 à 4 : sélectionne la table de contrôle lue dans le poste local, donc la zone d'historiques propre à ce poste central. La valeur de l'équipement remplace celle de l'interface ; sans `-PC` ni sur l'équipement ni sur l'interface, le numéro 1 est utilisé. La valeur n'est pas contrôlée : utiliser uniquement 1 à 4. Une valeur non numérique sur l'équipement fait échouer la connexion (« Bad parameters »). Également accepté au niveau : Équipement. | 1 |
| `-SA` | Adresse d'esclave de DevI/O sur une liaison série SOFBUS-PL : une notification d'alarme (fonction Modbus 25) adressée à cette adresse est acquittée et provoque une demande de rappel de l'équipement émetteur (`-MOD <adresse émettrice> -ID1 0 -ID2 0`). Les notifications adressées à une autre adresse sont ignorées. Sans effet sur les canaux utilisant la bibliothèque `TCPIP`. | 0 |
| `-SOFBUS` | Protocole SOFBUS-PL au lieu de LACBUS-RTU (protocole par défaut). Placé sur l'interface, s'applique à tous ses équipements, sauf ceux qui portent `-LACBUS`. Également accepté au niveau : Équipement. | sans valeur |
| `-TFLOW` | Liaison série (`RTUMaster`) uniquement : délai inter-caractères en millisecondes au-delà duquel une trame reçue est considérée comme terminée. Le paramètre de l'équipement est utilisé s'il est présent et différent de 50, sinon l'argument de l'interface. Valeur séparée de la clé par un seul espace. | 50 |
| `-WAIT` | Liaison série (`RTUMaster`) uniquement : temporisation en millisecondes après chaque échange avec un équipement, avant l'échange suivant sur le canal (0 : pas d'attente). Valeur séparée de la clé par un seul espace. | 0 |
| `-WSLAVE` | Liaison série (`RTUMaster`) uniquement : temporisation en millisecondes entre un dialogue où l'interface répond en esclave et la reprise du dialogue maître (0 : pas d'attente). Valeur séparée de la clé par un seul espace. | 50 |

### 2. Déclaration du modèle d'équipement

**Propriétés de l'équipement :**

-   **Adresse** : identité du poste local, exactement sous la forme `-MOD <n> -ID1 <x> -ID2 <y>` (numéro du poste local et codes d'identification, séparés par un espace), par exemple `-MOD 12 -ID1 0 -ID2 0`. Avec l'argument `-ASN` de l'interface, l'adresse est le numéro de série du poste local (`NN-NNN-NNNNN` ou `NN-NNNNN-NNNNNN`).
-   **Paramètres** : paramètres du tableau ci-dessous, séparés par des espaces (par exemple `-EQPT S500 -UPDTIME -ACQALARM`). Le paramètre `-EQPT` est obligatoire.
-   **Mot de passe** : en LACBUS-RTU, mot de passe envoyé au poste local après la lecture de la table de contrôle (12 caractères au plus) ; laisser vide si le poste local n'en demande pas.
-   **Attente réponse, Nb reprises** : délai de réponse et nombre de reprises des échanges avec le poste local.
-   **Canaux** : canal de communication et adresse d'appel de l'équipement, au format de l'interface canal utilisée.

À la connexion, l'adresse reconstituée à partir de la table de contrôle du poste local doit être identique au champ Adresse, sinon la connexion est refusée (« not the right device called »). Écrire l'adresse sans espace superflu et avec les trois mots-clés, dans cet ordre.

**Remarque** : `-AUTOCNX` (connexion automatique de l'équipement), souvent placé dans les paramètres de l'équipement, est traité par le serveur DevI/O et non par l'interface : voir la page des paramètres communs.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-ACQALARM` | Acquittement des alarmes : à la fin de la communication, l'acquittement des alarmes est envoyé au poste local, à condition que les états instantanés (`UI_I`) aient été lus pendant la connexion. Sans ce paramètre, les alarmes ne sont pas acquittées par DevI/O. | sans valeur |
| `-DTC` | Table de contrôle : à chaque lecture de la table de contrôle, ses valeurs sont transmises au serveur dans le bloc `TC` de l'équipement, et l'autodécouverte crée ce bloc. | sans valeur |
| `-EQPT` | Type de poste local : `S500`, `S50`, `S15`, `S10`, `BOX` ou `LS`. Paramètre obligatoire : absent ou avec une autre valeur (par exemple `S550`), la connexion est refusée avec le message « Bad parameters ». Le type `LS` est refusé à la connexion (« not allowed to connect to a LS device »). Le type `S500` sélectionne le format de planning S500 en SOFBUS-PL. | aucune |
| `-EVERYDAY` | Lecture des plannings : une exception de planning sans plage horaire valide est restituée comme un seul jour « tous les jours ». | sans valeur |
| `-FULLHISTO` | Lecture de tous les historiques disponibles en une fois : après une lecture d'historique, l'interface relit la table de contrôle et poursuit la lecture tant que le poste local signale des historiques restants ou des alarmes non acquittées. | sans valeur |
| `-LACBUS` | Force le protocole LACBUS-RTU pour l'équipement, même si `-SOFBUS` est placé sur l'interface. Refusé (« LACBUS_RTU not supported by this interface ») lorsque l'exécutable est renommé `DevIOIESofbusPL.exe`. | sans valeur |
| `-NOLOCK` | Écriture des consignes et réglages sans verrouillage : la valeur est envoyée sans forçage. Sans cet argument, les écritures de `TCx`, `TRx`, `DOx` et `AOx` sont accompagnées d'un verrouillage (forçage) de la valeur dans le poste local. Placé sur l'interface, s'applique à tous ses équipements ; il peut aussi être placé sur un équipement ou dans le champ Paramètres d'une donnée. Également accepté au niveau : Interface, Donnée. | sans valeur |
| `-PC` | Numéro de poste central, de 1 à 4 : sélectionne la table de contrôle lue dans le poste local, donc la zone d'historiques propre à ce poste central. La valeur de l'équipement remplace celle de l'interface ; sans `-PC` ni sur l'équipement ni sur l'interface, le numéro 1 est utilisé. La valeur n'est pas contrôlée : utiliser uniquement 1 à 4. Une valeur non numérique sur l'équipement fait échouer la connexion (« Bad parameters »). Également accepté au niveau : Interface. | 1 |
| `-SOFBUS` | Protocole SOFBUS-PL au lieu de LACBUS-RTU (protocole par défaut). Placé sur l'interface, s'applique à tous ses équipements, sauf ceux qui portent `-LACBUS`. Également accepté au niveau : Interface. | sans valeur |
| `-UPDTIME` | Mise à l'heure du poste local : à la fin de chaque communication, l'heure du serveur DevI/O est envoyée à l'équipement. | sans valeur |
| `-TFLOW` | Liaison série (`RTUMaster`) uniquement : délai inter-caractères en millisecondes au-delà duquel une trame reçue est considérée comme terminée. Le paramètre de l'équipement est utilisé s'il est présent et différent de 50, sinon l'argument de l'interface. Valeur séparée de la clé par un seul espace. | 50 |

#### Mots-clés de l'adresse de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-ID1` | Premier code d'identification du poste local ; 0 s'il est absent. | 0 |
| `-ID2` | Second code d'identification du poste local. Il n'est pris en compte que si `-ID1` est présent ; 0 sinon ou s'il est absent. | 0 |
| `-MOD` | Numéro du poste local, également utilisé comme adresse Modbus (valeur prise modulo 256). Vaut 254 si `-MOD` est absent. Si la valeur n'est pas 254, la table de contrôle lue à la connexion doit contenir ce numéro et les codes `-ID1`, `-ID2`, sinon la connexion échoue (« Incorrect address in control table »). | 254 |

### 3. Blocs et données

L'adresse d'un bloc désigne l'unité d'information lue ou écrite :

| Adresse du bloc | Protocole | Contenu | Accès |
|---|---|---|---|
| `UI_I` | LACBUS-RTU et SOFBUS-PL | États et valeurs instantanés | Lecture ; écriture en LACBUS-RTU |
| `UI_C` | SOFBUS-PL | Consignes (`TCx`) | Lecture et écriture |
| `UI_R` | SOFBUS-PL | Réglages (`TRx`) | Lecture et écriture |
| `UI_B` | SOFBUS-PL | Bilans | non opérationnel en 17.5 |
| `TC` | LACBUS-RTU et SOFBUS-PL | Table de contrôle | Lecture |
| `W<adresse>` | LACBUS-RTU et SOFBUS-PL | Mots Modbus à partir de `<adresse>` (fonction 3) | Lecture |
| `B<adresse>` | LACBUS-RTU et SOFBUS-PL | Bits Modbus à partir de `<adresse>` (fonction 1) | Lecture |

Toute autre adresse de bloc est refusée avec le message « Bad bloc address » et le statut `DEVIO_BAD_CONFIG` (13) en lecture, et avec le statut `DEVIO_BAD_CONFIG` (13) en écriture. Le bloc `UI_H` est utilisé par les historiques (voir « Historiques et alarmes »).

L'adresse d'une donnée commence par sa nature, suivie de son numéro (le numéro est lu à partir du premier chiffre de l'adresse) :

| Adresse de la donnée | Protocole | Nature | Format | Bloc |
|---|---|---|---|---|
| `TSx` | SOFBUS-PL | Télésignalisation | BOOL | `UI_I` |
| `TMx` | SOFBUS-PL | Télémesure | USHORT | `UI_I` |
| `TLx` | SOFBUS-PL | Télécomptage | ULONG | `UI_I` |
| `TCx` | SOFBUS-PL | Consigne tout ou rien | BOOL | `UI_C` |
| `TRx` | SOFBUS-PL | Réglage | USHORT | `UI_R` |
| `DIx` | LACBUS-RTU | Entrée logique | BOOL | `UI_I` |
| `DOx` | LACBUS-RTU | Sortie logique | BOOL | `UI_I` |
| `AIx` | LACBUS-RTU | Entrée analogique ou compteur | DOUBLE | `UI_I` |
| `AOx` | LACBUS-RTU | Sortie analogique | DOUBLE | `UI_I` |
| `CI9996` à `CI9999` | LACBUS-RTU et SOFBUS-PL | Commande interne (voir « Commandes internes ») | BOOL ou USHORT | `UI_C`, `UI_R` ou `UI_I` |

En écriture :

-   `TCx` et `TRx` (blocs `UI_C` et `UI_R`), `DOx` et `AOx` (bloc `UI_I` en LACBUS-RTU) sont écrits avec verrouillage, sauf avec `-NOLOCK` ;
-   `AIx` (compteur, bloc `UI_I` en LACBUS-RTU) est écrit sans verrouillage ;
-   toute autre donnée (par exemple `TLx`) est refusée avec le statut `DEVIO_BAD_CONFIG` (13) ;
-   une écriture périodique sur un bloc ou une donnée de type Entrée/Sortie n'émet aucune trame : la donnée passe au statut `DEVIO_NO_BD_REFRESH` (22).

Un accès en lecture à un bloc ou une donnée de type Sortie, ou en écriture à un bloc ou une donnée de type Entrée, est refusé avec le message « Bad IO Type for input » ou « Bad IO Type for output » et le statut `DEVIO_ILLEGAL` (7).

**Bloc `TC`** : la lecture du bloc renvoie les valeurs de la dernière table de contrôle lue, pour les données d'adresse `NPL` (numéro du poste local), `ID1`, `ID2`, `IS0` à `IS5` (indicateurs d'état), `NBTS`, `NBTM`, `NBTL`, `NBTC` et `NBTR` (nombres de TS, TM, TL, TC et TR). Les données `IS7`, `IS8`, `VPL` et `SNPL` créées par l'autodécouverte ne sont renseignées que par l'envoi spontané de la table de contrôle avec `-DTC` : leur lecture ne renvoie pas leur valeur.

**Blocs `W` et `B`** : la taille d'un bloc `W` doit être un nombre entier de mots, sinon la lecture est refusée avec le statut `DEVIO_BAD_CONFIG` (13). Les valeurs sont décodées poids fort en tête (codage Motorola), selon l'adresse de chaque donnée dans le bloc [à confirmer : format des adresses de données dans ces blocs].

**Attention** : en version 17.5, les données du bloc `UI_B` (bilans SOFBUS-PL : `TMMoy`, `TMMin`, `TMMax`, `TL`, `TLHPt`, `TLHC`, `TLHPl`, `TSEvt`, `TSDur`) ne sont pas renseignées par la lecture du bloc.

#### Paramètres des données

| Option | Description | Valeur par défaut |
|---|---|---|
| `-NOLOCK` | Écriture des consignes et réglages sans verrouillage : la valeur est envoyée sans forçage. Sans cet argument, les écritures de `TCx`, `TRx`, `DOx` et `AOx` sont accompagnées d'un verrouillage (forçage) de la valeur dans le poste local. Placé sur l'interface, s'applique à tous ses équipements ; il peut aussi être placé sur un équipement ou dans le champ Paramètres d'une donnée. Également accepté au niveau : Interface, Équipement. | sans valeur |

### 4. Historiques et alarmes

L'historique s'appuie sur l'unité d'information des historiques du poste local, désignée par l'adresse de bloc `UI_H`. Chaque lien de l'historique désigne un bloc et une donnée de l'équipement : l'interface reconnaît la donnée par son adresse (`TSx`, `TSAlarmx`, `TMx`, `TLx`, `TCx`, `TRx` en SOFBUS-PL ; `DIx`, `DIAlarmx`, `DOx`, `AIx`, `AOx` en LACBUS-RTU) et place l'adresse du bloc du lien dans les enregistrements produits. Un échantillon dont la donnée n'est liée à aucun lien est ignoré.

-   Les télémesures, télécomptages et valeurs LACBUS-RTU sont enregistrés comme mesures.
-   Les événements du journal des alarmes (`TSx` en SOFBUS-PL, `DIx` en LACBUS-RTU) sont enregistrés comme alarmes ; ils sont associés au lien de la donnée d'alarme (`TSAlarmx`, `DIAlarmx`) s'il existe, sinon au lien de la donnée elle-même. Les autres changements d'état sont enregistrés comme mesures.
-   Avec `-FULLHISTO`, la lecture se poursuit tant que la table de contrôle signale des historiques restants ou des alarmes non acquittées.
-   Si la table de contrôle n'annonce aucune donnée d'historique, la lecture se termine avec le message « No historical data available (UI_H) » et le statut `DEVIO_NO_DATA` (9).
-   En cas d'échec de la lecture de l'historique, l'interface demande la déconnexion de l'équipement.

**Remarque** : l'argument `-MAXD` n'écarte aucun enregistrement en version 17.5 ; seul le message « Accepting data not older than ... days » est affiché.

**Acquittement des alarmes** : l'acquittement est envoyé au poste local à la fin de la communication, si `-ACQALARM` est présent sur l'équipement et que le bloc `UI_I` a été lu pendant la connexion. Sans `-ACQALARM`, DevI/O n'acquitte pas les alarmes.

### 5. Autodécouverte et fichier d'import XML

L'autodécouverte d'un équipement connecté crée :

-   en LACBUS-RTU : le bloc `UI_I` (paramètre `-SINGLEWRITE`, période 1000 ms, Entrée/Sortie) avec les données `DIx`, `DOx`, `AIx` et `AOx` déclarées dans le poste local ; avec `-IHDC`, le bloc `UI_H` avec les données d'historique et les alarmes `DIAlarmx` ; l'historique `Histo` (adresse `UI_H`, paramètre `-ALARMS`) ; avec `-DTC`, le bloc `TC` ; les fichiers `Planning` (adresse `PLANNING`) et `Badges` (adresse `BADGES`) ;
-   en SOFBUS-PL : le bloc `UI_I` (`TSx`, `TMx`, `TLx`), les blocs `UI_C` et `UI_R` (paramètre `-SINGLEWRITE`) ; avec `-IHDC`, le bloc `UI_H` ; l'historique `Histo` ; avec `-DTC`, le bloc `TC` ; le fichier `Planning`. Le bloc `UI_B` n'est pas créé.

Sans `-IHDC`, les liens de l'historique désignent les données du bloc `UI_I`.

**Fichier d'import XML** : pour importer une configuration, déposer un fichier XML dans le répertoire d'échange XML du projet, `..\Data\Base\<projet>_DB_BIN_XML\Update\Request`.

L'exemple ci-dessous déclare un poste local S500 en LACBUS-RTU joint par TCP/IP :

| Objet | Champ | Valeur |
|---|---|---|
| Interface d'échanges | Argument(s) | `-LOG -IHDC -DLL TCPIP -PC 1` |
| Équipement | Adresse | `-MOD 12 -ID1 0 -ID2 0` |
| Équipement | Paramètres | `-EQPT S500 -UPDTIME -FULLHISTO -ACQALARM` |
| Équipement | Adresse d'appel (canal) | `-TCP S 192.168.1.10 502` |

```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<DevioDbUpdate DevIO="17.5.16008" DLL="1.0" DateTime="2026/04/16 10:49:07" ResultatDecouverte="0">
  <IE Mnemonic="IE_LACBUS" Description="" Program="DevIOIELacbus.exe" Arguments="-LOG -IHDC -DLL TCPIP -PC 1" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
  <IC Mnemonic="IC_TCPIP" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
    <Channel Mnemonic="Canal_TCP" Description="" Address="Canal_TCP" Parameters="" Arguments="" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
      <In Interface="IE_LACBUS" Parameters="-TCP 502" ResultatDecouverte="0"/>
    </Channel>
  </IC>
  <Device Mnemonic="S500_LACBUS_IP" Address="-MOD 12 -ID1 0 -ID2 0" Modele="S500_LACBUS_IP" NumeroTelephone="192.168.1.10:502" ResultatDecouverte="0">
    <DeviceParameters Description="" Parameters="-EQPT S500 -UPDTIME -FULLHISTO -ACQALARM" Timeout="5000" Retries="3" Event="6" OPC="0" Archive="0" LastValue="0" SNMP="0"/>
    <Parameters>
      <Connection Channel="Canal_TCP" Parameters="_CParam_NULL" DeviceCall="-TCP S 192.168.1.10 502"/>
    </Parameters>
    <NoBlocks/>
  </Device>
</DevioDbUpdate>
```

**Remarque** : les arguments du canal et l'adresse d'appel (`-TCP ...`) relèvent de l'interface canal DevIOICSocket ; le port TCP dépend de la configuration du poste local [à confirmer].

## Détails techniques

### Choix du protocole

Le protocole par défaut est LACBUS-RTU. `-SOFBUS`, sur l'interface ou sur l'équipement, sélectionne SOFBUS-PL ; `-LACBUS` sur l'équipement force LACBUS-RTU même si `-SOFBUS` est placé sur l'interface. Sans `-SOFBUS`, l'interface retient ensuite, à chaque lecture de la table de contrôle, le protocole indiqué par le poste local (indicateur `IS8`).

Lorsque l'exécutable est renommé `DevIOIESofbusPL.exe`, SOFBUS-PL est imposé à tous les équipements et `-LACBUS` est refusé.

En LACBUS-RTU, la connexion est refusée (« not the right lacbus protocol version », code complémentaire `DEVIO_BAD_CONFIG` (13)) si la version de protocole indiquée par la table de contrôle n'est pas 0.

### Table de contrôle et numéro de poste central

Le poste local tient une table de contrôle de 16 mots par poste central. Le numéro de poste central (`-PC`, de 1 à 4) choisit la table lue :

| `-PC` | Adresses SOFBUS-PL | Adresses LACBUS-RTU |
|---|---|---|
| 1 | 2000 / 2100 | 32000 / 32100 |
| 2 | 2200 / 2300 | 32200 / 32300 |
| 3 | 2400 / 2500 | 32400 / 32500 |
| 4 | 2600 / 2700 | 32600 / 32700 |

La seconde adresse est utilisée lorsque la dernière unité d'information a été reçue correctement.

### Identification du poste local

-   Sans `-ASN`, l'adresse de l'équipement est `-MOD <n> -ID1 <x> -ID2 <y>`. `-MOD` donne aussi l'adresse Modbus. Si `-MOD` est absent, il vaut 254 ; `-ID1` et `-ID2` valent 0 par défaut, et `-ID2` n'est lu que si `-ID1` est présent.
-   Si `-MOD` est différent de 254, la table de contrôle doit contenir les mêmes numéro et codes, sinon la connexion échoue (« Incorrect address in control table »).
-   Sans `-ASN`, l'adresse reconstituée à partir de la table de contrôle doit en outre être identique au champ Adresse (« not the right device called » sinon).
-   Avec `-ASN`, l'adresse de l'équipement est le numéro de série ; le numéro de série lu dans le poste local doit lui correspondre, et le numéro de poste local et les codes d'identification sont appris de la table de contrôle.

Un échec d'identification refuse la connexion avec le code complémentaire `DEVIO_BAD_OBJECT` (12) ; une absence de réponse donne le code complémentaire `DEVIO_NO_ANSWER` (35).

### Mot de passe

En LACBUS-RTU, si le champ **Mot de passe** de l'équipement est renseigné, l'interface l'envoie au poste local après la lecture de la table de contrôle (complété par des espaces ou tronqué à 12 caractères). Un refus du poste local refuse la connexion avec le code complémentaire `DEVIO_ACCES_DENIED` (30). Le mot de passe n'est pas envoyé en SOFBUS-PL.

### Commandes internes

Les données d'adresse `CI9996` à `CI9999` d'un bloc accessible en écriture (`UI_C`, `UI_R`, ou `UI_I` en LACBUS-RTU) modifient, pour la connexion en cours, un réglage de l'équipement sans échange avec le poste local :

| Adresse | Effet de l'écriture |
|---|---|
| `CI9999` | Active (1) ou désactive (0) l'acquittement des alarmes (comme `-ACQALARM`) |
| `CI9998` | Active ou désactive la mise à l'heure (comme `-UPDTIME`) |
| `CI9997` | Active ou désactive la lecture complète des historiques (comme `-FULLHISTO`) |
| `CI9996` | Change le numéro de poste central (comme `-PC`) |

Les paramètres de l'équipement sont relus à chaque connexion.

### Plannings et badges

Les plannings et les badges sont des fichiers de l'équipement :

-   l'adresse du fichier, sans distinction de casse, est `PLANNING` ou `BADGES` ; toute autre adresse est refusée (« Bad file address », statut `DEVIO_BAD_CONFIG` (13)) ;
-   le fichier est lu ou écrit dans le répertoire de stockage source du fichier ;
-   en SOFBUS-PL, le format des plannings dépend du type d'équipement : `-EQPT S500` ou autre type ;
-   avec `-EVERYDAY`, une exception de planning lue sans plage horaire valide est restituée comme un seul jour « tous les jours ».

Le fichier de badges est un fichier texte, une ligne par badge : numéro d'information en décimal, point-virgule, code du badge en hexadécimal (deux caractères par octet).

```
<numéro d'information 1>;<code hexadécimal du badge 1>
<numéro d'information n>;<code hexadécimal du badge n>
```

### Appels entrants

-   **SOFBUS-PL** (canal utilisant une autre bibliothèque que `TCPIP`) : l'interface lit la table de contrôle du poste local appelant et demande au serveur DevI/O la connexion non sollicitée de l'équipement d'adresse `-MOD <n> -ID1 <x> -ID2 <y>`. En cas d'échec, l'appel est signalé comme non identifié.
-   **Notification d'alarme SOFBUS-PL** (liaison série) : une notification adressée à l'adresse d'esclave `-SA` est acquittée, puis l'interface demande le rappel de l'équipement `-MOD <adresse émettrice> -ID1 0 -ID2 0`.
-   **LACBUS-RTU** (canal utilisant la bibliothèque `TCPIP`) : le poste local est maître et envoie ses unités d'information spontanées. L'interface en extrait l'adresse `-MOD <n> -ID1 <x> -ID2 <y>` (ou le numéro de série avec `-ASN`), transmet les valeurs reçues au bloc `UI_I` de l'équipement et les événements au bloc `UI_H` (ou `UI_I` sans `-IHDC`). Lorsque le poste local demande un rappel, l'interface demande au serveur DevI/O le rappel de l'équipement à la fin de l'appel. Les requêtes reçues avec une adresse Modbus autre que 255 ou un code fonction non pris en charge mettent fin à l'appel.

Avec `-CTO`, si l'équipement n'est pas connecté par le serveur dans le délai indiqué après un appel entrant, l'interface termine l'échange et demande la déconnexion.

### Envoi spontané de la table de contrôle

Avec `-DTC`, chaque lecture de la table de contrôle est transmise au serveur dans le bloc `TC` de l'équipement : `NPL`, `ID1`, `ID2`, `IS0` à `IS5`, puis `NBTS` à `NBTR` en SOFBUS-PL, ou `IS7`, `IS8`, `VPL` et `SNPL` en LACBUS-RTU.

## FAQ et dépannage

### Problèmes courants

**L'interface ne démarre pas : « Bad parameter ».**
L'argument `-DLL` est absent (statut `DEVIO_BAD_PARAMETERS` (11)). Ajouter `-DLL TCPIP` ou `-DLL RTUMaster`, éventuellement avec des filtres de canaux.

**L'interface ne démarre pas : « Modbus layer not found » ou « not signed or invalid certificate ».**
Une bibliothèque nommée dans `-DLL` est introuvable dans le répertoire Bin ou n'est pas signée (statut `DEVIO_ERROR_LOAD` (4)). Utiliser `TCPIP` ou `RTUMaster` et les bibliothèques livrées par le kit.

**La connexion échoue avec « Bad parameters ».**
`-EQPT` est absent ou sa valeur n'est pas `S500`, `S50`, `S15`, `S10`, `BOX` ou `LS` (la valeur `S550` est refusée), ou `-PC` n'est pas numérique. Corriger les paramètres de l'équipement.

**La connexion échoue avec « not allowed to connect to a LS device ».**
Le type `-EQPT LS` est refusé à la connexion en version 17.5.

**La connexion échoue avec « not the right device called ».**
L'adresse reconstituée à partir de la table de contrôle (`-MOD <n> -ID1 <x> -ID2 <y>`), ou le numéro de série avec `-ASN`, ne correspond pas au champ Adresse de l'équipement. Recopier exactement l'adresse affichée dans le message.

**La connexion échoue avec « Incorrect address in control table ».**
Le numéro de poste local ou les codes d'identification lus dans le poste local diffèrent de `-MOD`, `-ID1`, `-ID2`. Corriger l'adresse de l'équipement, ou vérifier que le bon poste local est joint.

**La connexion échoue avec « LACBUS_RTU not supported by this interface ».**
`-LACBUS` est placé sur un équipement alors que l'exécutable est `DevIOIESofbusPL.exe`. Retirer `-LACBUS` ou utiliser `DevIOIELacbus.exe`.

**La connexion échoue avec « Incorrect length received for control table ».**
Le poste local n'a pas renvoyé une table de contrôle de 16 mots. Vérifier le protocole (`-SOFBUS`, `-LACBUS`) et le numéro de poste central (`-PC`).

**Les données d'un bloc passent au statut `DEVIO_BAD_CONFIG` (13) avec « Bad bloc address ».**
L'adresse du bloc n'est pas reconnue, ou le bloc n'existe pas dans le protocole de l'équipement (par exemple `UI_C` ou `UI_R` en LACBUS-RTU, ou `Infos_PL`). Utiliser une adresse du tableau « Blocs et données ».

**Les données de `UI_I` passent au statut `DEVIO_BAD_CONFIG` (13) avec « No current state available (UI_I) ».**
La table de contrôle n'annonce aucun état instantané. Vérifier le numéro de poste central (`-PC`) et la configuration du poste local.

**Une écriture passe au statut `DEVIO_BAD_CONFIG` (13).**
La donnée n'est pas modifiable (par exemple `TLx`), ou le bloc n'est pas accessible en écriture dans ce protocole (`UI_I` en SOFBUS-PL).

**Les alarmes ne sont pas acquittées.**
`-ACQALARM` est absent des paramètres de l'équipement, ou le bloc `UI_I` n'a pas été lu pendant la connexion.

**Seule une partie des historiques est lue.**
Ajouter `-FULLHISTO` aux paramètres de l'équipement pour poursuivre la lecture tant que le poste local signale des historiques restants.

**Les bilans du bloc `UI_B` ne sont pas mis à jour.**
Les bilans ne sont pas opérationnels en version 17.5.

### Diagnostic

Les messages de trace sont affichés lorsque la case « Trace (Écran) » de l'interface est cochée. L'argument `-LOG` les enregistre en outre dans un fichier journal portant le nom interne de l'interface, dans le répertoire des journaux DevI/O.

| Message | Signification |
|---|---|
| `Bad parameter` | `-DLL` absent (statut `DEVIO_BAD_PARAMETERS` (11)) |
| `Modbus layer <...> not signed or invalid certificate !!` | Bibliothèque de liaison non signée (statut `DEVIO_ERROR_LOAD` (4)) |
| `Modbus layer not found !!` | Bibliothèque de liaison introuvable (statut `DEVIO_ERROR_LOAD` (4)) |
| `Error: no DLL found for <...>` | Aucun élément de `-DLL` ne correspond au canal |
| `Equipment(<...>): Bad parameters: "<...>"` | `-EQPT` absent ou invalide, ou `-PC` non numérique : connexion refusée |
| `not allowed to connect to a LS device` | Type `-EQPT LS` : connexion refusée |
| `Incorrect length received for control table: <n>` | Table de contrôle de longueur incorrecte |
| `Incorrect address in control table: <...> vs <...>` | Identité lue différente de l'adresse de l'équipement |
| `not the right device called : <...>` | Adresse ou numéro de série du poste local différent du champ Adresse |
| `not the right lacbus protocol version : <n>` | Version LACBUS-RTU non prise en charge : connexion refusée (code complémentaire `DEVIO_BAD_CONFIG` (13)) |
| `password Error` | Mot de passe de l'équipement illisible |
| `Bad bloc address` | Adresse de bloc non reconnue (statut `DEVIO_BAD_CONFIG` (13)) |
| `Bad IO Type for input` / `Bad IO Type for output` | Sens d'accès incompatible avec le bloc ou la donnée (statut `DEVIO_ILLEGAL` (7)) |
| `No current state available (UI_I)` | Pas d'états instantanés dans la table de contrôle (statut `DEVIO_BAD_CONFIG` (13)) |
| `No historical data available (UI_H)` | Pas d'historique dans la table de contrôle (statut `DEVIO_NO_DATA` (9)) |
| `Disconnecting` | Demande reçue pendant la déconnexion de l'équipement (statut `DEVIO_MAX_ECHANGES` (16)) |
| `Accepting data not older than <n> days` | `-MAXD` présent (sans effet en 17.5) |
| `Bad file address` | Adresse de fichier autre que `PLANNING` ou `BADGES` (statut `DEVIO_BAD_CONFIG` (13)) |
| `Can't read file <...>` | Fichier de planning ou de badges introuvable ou illisible |
| `Bad UI type received` | Unité d'information reçue d'un type inattendu |
| `Unknown or malformed block <...>` | Bloc d'unité d'information non reconnu |
| `Modbus error <n>` | Réponse d'exception Modbus du poste local |
| `Equipment(<...>) in error <...>` | Erreur signalée par le canal : l'interface demande la déconnexion de l'équipement |
| `Inter slave communication ... not for us ... ignoring` | Notification SOFBUS-PL adressée à une autre adresse que `-SA` |

## Annexes et références utiles

**Options proposées par DevI/O Studio et non utilisées par l'interface** : `-PWD` sur l'équipement (le mot de passe est celui du champ Mot de passe de l'équipement) et `-USER`. `-KAP` et `-KAM` sont proposés sur l'équipement mais ne sont lus que dans les arguments de l'interface. `-TFLOW` n'est utilisé que par la bibliothèque `RTUMaster`.

**Options `-IAA` et `-OSEC` des exemples** : elles ne sont pas lues par l'interface mais par le serveur DevI/O : sur connexion entrante (`-IAA`) ou sortante (`-OSEC`), le serveur lance une commande de synchronisation, puis déconnecte l'équipement (`-IAA`) ou maintient la connexion (`-OSEC`) ; voir [Paramètres communs des interfaces d'échanges](parametres-communs.md).

**Liaisons sécurisées et modems** : la configuration TLS (certificats, arguments du canal) et le paramétrage des modems relèvent de l'interface canal ; voir la page de l'interface canal utilisée.

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Variables internes](../../Exploitation/Variables%20internes.md)
-   [Interface canal DevIOICSocket](../IC/DEVIOICSocket.md)
