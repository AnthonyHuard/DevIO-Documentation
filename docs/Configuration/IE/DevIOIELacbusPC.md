---
module: LacbusPC
version: '1.0'
executable: DevIOIELacbusPC.exe
kit: setup_DevIOIELacbusPC
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options et comportement vérifiés sur DevI/O 17.5
    version: '1.0'
---

# DevIOIELacbusPC

## Introduction

L'interface d'échanges **DevIOIELacbusPC** met en œuvre le protocole **LACBUS-PC** des concentrateurs de télégestion **FR1000 / FR4000** (LACROIX Sofrel). Le concentrateur dialogue avec les stations de télégestion (postes locaux) et transmet à DevI/O les données qu'il en reçoit ; DevI/O lui envoie les commandes et les consignes destinées aux stations.

Chaque **station** est un équipement DevI/O ; le **concentrateur** lui-même est l'équipement d'adresse `0`.

L'interface communique directement avec le concentrateur par TCP/IP, sans interface canal : elle se connecte au concentrateur (protocole BEEP, bibliothèque Vortex) et reste connectée en permanence.

**Fonctions supportées :**

| Fonction | Support |
|---|:---:|
| Réception des valeurs transmises par le concentrateur (temps réel) | x |
| Réception des historiques, alarmes et bilans | x |
| Réception des SMS de stations SOFREL (état courant, archives, bilans) | x |
| États du concentrateur et des stations (défauts de liaison, alarmes non acquittées…) | x |
| Connexion et déconnexion des stations signalées par le concentrateur | x |
| Demande de connexion d'une station | x |
| Écriture de consignes et commandes (une donnée par écriture), avec ou sans verrouillage | x |
| Mise à l'heure et arrêt du concentrateur | x |
| Lecture à la demande | — |
| Lecture des historiques à la demande | — |
| Autodécouverte | — |

**Stations prises en charge.** Le concentrateur relaie les protocoles LACBUS-RTU et SOFBUS-PL ainsi que des SMS. L'interface traite :

-   les stations **LACBUS-RTU** : données `AI`, `AO`, `DI`, `DO` ;
-   les stations **SOFBUS-PL** : données `TS`, `TM`, `TL`, `TC`, `TR` ;
-   les **SMS** de stations SOFREL : données `AI`, `DI`.

**Prérequis :**

-   Le kit `setup_DevIOIELacbusPC` installe dans le répertoire Bin de DevI/O l'exécutable `DevIOIELacbusPC.exe` et les bibliothèques Vortex (`libvortex-1.1.dll` et ses extensions, `libaxl.dll`, `libgsasl-7.dll`, `libeay32.dll`, `ssleay32.dll`).
-   Un concentrateur FR1000 ou FR4000 joignable en TCP/IP depuis le poste DevI/O (port 1503 par défaut).

### Principe de fonctionnement

**Connexion au concentrateur.** Au démarrage, l'interface se connecte au concentrateur indiqué par `-FR1000` (ou `-FR4000`), vérifie qu'il propose les services LACBUS-PC attendus et se présente avec le numéro de PC `-PC`. L'équipement `0` est alors déclaré connecté. En cas d'échec ou de perte de la liaison, l'équipement `0` est déclaré déconnecté et l'interface retente la connexion périodiquement.

**Réception.** Toutes les valeurs sont **transmises spontanément** par le concentrateur : l'interface les décode et les transmet au serveur DevI/O en lectures non sollicitées (valeurs temps réel) ou en enregistrements d'historique. Chaque message reçu est acquitté auprès du concentrateur.

**Lecture.** Une lecture demandée par le serveur DevI/O n'émet aucun message vers le concentrateur : chaque donnée lue est renvoyée avec le statut `DEVIO_NO_BD_REFRESH` (22). Une lecture d'historique renvoie `DEVIO_NO_DATA` (9).

**Écriture.** Une écriture est encodée dans un message destiné à la station (ou au concentrateur), placée en file d'attente et envoyée au concentrateur. Le statut de l'écriture est rendu au serveur après la réponse du concentrateur.

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (connexion automatique, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Déclaration de l'interface d'échanges

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIELacbusPC.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIELacbusPC.exe`.
-   **Argument(s)** : arguments du tableau ci-dessous, séparés par des espaces. **`-FR1000` (ou `-FR4000`) est obligatoire**. Exemple : `-FR1000 192.168.1.20:1503 -PC 1 -CT 60 -LOG`.
-   **Attente réponse par défaut** : délai d'attente de base de l'interface (1000 ms si le champ vaut 0) ; il fixe aussi les délais de connexion et de reconnexion au concentrateur (voir « Détails techniques »).
-   **Nombre d'essais** : nombre d'essais de base pour l'envoi des messages (4 si le champ vaut 0).
-   **Trace (Écran)** : affiche les messages de trace de l'interface (voir « Diagnostic »).

**Remarque** : DevI/O Studio présente `-FR1000` et `-FR4000` sous les libellés « Fréquence 1000 » et « Fréquence 4000 », et `-PC` sous « Mode PC Fr1000 ». Il s'agit en réalité de l'adresse réseau du concentrateur et du numéro de PC (1 à 4).

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-CT` | Durée de connexion, en secondes, transmise au concentrateur avec chaque demande de connexion d'une station par le serveur DevI/O. Ne s'applique pas aux commandes `_CNX_CMD1` et `_CNX_CMD2`, qui utilisent la donnée `_CNX_TIME`. | 60 |
| `-FR1000` | Adresse du concentrateur FR1000 auquel l'interface se connecte, sous la forme `hôte[:port]` (adresse IP ou nom ; port TCP 1503 par défaut). `-FR1000` ou `-FR4000` est obligatoire : sans l'un ou l'autre, l'interface affiche « Missing parameters » et s'arrête. | aucune |
| `-FR4000` | Identique à `-FR1000` (même usage, même format `hôte[:port]`). `-FR1000` et `-FR4000` ne peuvent pas être présents ensemble : l'interface affiche alors « -FR1000 & -FR4000 cannot be set at the same time » et s'arrête. | aucune |
| `-IHDC` | Les valeurs d'historique reçues sont enregistrées avec l'adresse de bloc `BLOC_HISTO` au lieu de `BLOC_REALTIME` (sauf les bilans SOFBUS-PL, toujours sans adresse de bloc). Les valeurs temps réel restent dans `BLOC_REALTIME`. | sans valeur |
| `-LOG` | Enregistre les messages de trace de l'interface dans un fichier journal `<nom de l'interface>_<horodatage>_log<NNNN>.txt` du répertoire `log` de DevI/O ; un nouveau fichier est ouvert tous les 65 535 messages. | sans valeur |
| `-NUC` | Ignore les connexions et déconnexions des stations signalées par le concentrateur : les stations ne sont plus connectées ni déconnectées automatiquement dans DevI/O. Les connexions et déconnexions du concentrateur lui-même (équipement `0`) restent signalées. | sans valeur |
| `-PC` | Numéro de PC, de 1 à 4, présenté au concentrateur à l'ouverture de la session. Une autre valeur provoque le message « Invalid PC number » et l'arrêt de l'interface. | `1` |

### 2. Déclaration des équipements

**Concentrateur.** Déclarer un équipement d'**adresse `0`** pour recevoir les états du concentrateur et lui envoyer les commandes `_UPDATE_TIME` et `_SHUTDONE`. Cet équipement est connecté et déconnecté par l'interface selon l'état de la liaison avec le concentrateur.

**Stations.** Déclarer un équipement par station :

-   **Adresse** : numéro de la station (1 à 500), en décimal et sans zéro initial (par exemple `12`). C'est sous cette forme que l'interface désigne la station dans les valeurs transmises au serveur. Pour les SMS, la station est désignée par le numéro de site contenu dans le SMS.
-   **Paramètres** : paramètres du tableau ci-dessous.
-   L'adresse d'appel et le canal ne sont pas utilisés.

**Connexion d'une station.**

-   **Signalée par le concentrateur** : le concentrateur transmet l'état de connexion de chaque station ; l'interface connecte ou déconnecte l'équipement correspondant dans DevI/O. Avec `-NUC`, ces changements sont ignorés.
-   **Demandée par le serveur DevI/O** (par exemple avec `-AUTOCNX`) : l'interface envoie au concentrateur une demande de connexion de la station pour la durée `-CT` (60 s par défaut). L'équipement est déclaré connecté si le concentrateur accepte la demande, déconnecté s'il la refuse ou ne répond pas après tous les essais. Tant que le concentrateur n'est pas connecté, la demande reste en attente.
-   **Déconnexion demandée par le serveur DevI/O** : acceptée sans message vers le concentrateur.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-LOCK` | Écritures des sorties de la station avec verrouillage (forçage) : `DO` et `AO` en LACBUS-RTU, `TC` et `TR` en SOFBUS-PL. Sans `-LOCK`, la valeur est écrite sans verrouillage. Sans effet sur `AI` et `TL`. | — |

### 3. Blocs et données

L'interface transmet les valeurs avec l'adresse de bloc et l'adresse de donnée ci-dessous ; les blocs et les données de DevI/O Studio doivent porter ces adresses. Les données ne sont mises à jour que par les valeurs transmises par le concentrateur.

| Adresse de bloc | Contenu |
|---|---|
| `BLOC_DEVICE` | États du concentrateur (équipement `0`) et des stations |
| `BLOC_REALTIME` | Valeurs temps réel des stations ; valeurs d'historique sans `-IHDC` |
| `BLOC_HISTO` | Valeurs d'historique avec `-IHDC` |

L'historique de chaque station a l'adresse `HISTO_DEVICE` ; ses liens désignent les données par leur adresse de bloc et leur adresse.

#### États du concentrateur (équipement `0`, bloc `BLOC_DEVICE`)

Données BOOL, de type Entrée, horodatées à la réception :

| Adresse | Signification |
|---|---|
| `_Overflow` | Dépassement du nombre d'appels journaliers |
| `_S500Default` | Défaut de transmission en mode dégradé |
| `_Scada1Fault` à `_Scada4Fault` | Défaut de transmission vers le superviseur 1 à 4 |
| `_Com1Fault` à `_Com8Fault` | Défaut de la carte de communication 1 à 8 |

Commandes (BOOL, de type Sortie ou Entrée/Sortie), à écrire à 1 :

| Adresse | Effet |
|---|---|
| `_UPDATE_TIME` | Met le concentrateur à l'heure locale du PC |
| `_SHUTDONE` | Commande d'arrêt du concentrateur |

#### États et commandes d'une station (bloc `BLOC_DEVICE`)

| Adresse | Type | Signification |
|---|---|---|
| `_Default` | BOOL, Entrée | Défaut de la station |
| `_PrimaryLinkFault` | BOOL, Entrée | Défaut de la liaison principale |
| `_SecondaryLinkFault` | BOOL, Entrée | Défaut de la liaison secondaire |
| `_UnacknowledgedAlarm` | BOOL, Entrée | Présence d'alarmes non acquittées |
| `_LastCommunicationTime` | ULONG, Entrée | Heure de la dernière communication (secondes depuis le 01/01/1970) |
| `_CNX_TIME` | USHORT, Sortie | Durée de connexion, en secondes, utilisée par `_CNX_CMD1` et `_CNX_CMD2` ; mémorisée par l'interface, sans envoi |
| `_CNX_CMD1` | BOOL, Sortie | Demande de connexion de la station sur la liaison principale, pour la durée `_CNX_TIME` |
| `_CNX_CMD2` | BOOL, Sortie | Demande de connexion de la station sur la liaison secondaire, pour la durée `_CNX_TIME` |

Après la réponse du concentrateur, les commandes `_UPDATE_TIME`, `_SHUTDONE`, `_CNX_CMD1` et `_CNX_CMD2` reviennent à 0, et `_CNX_TIME` aussi après `_CNX_CMD1` ou `_CNX_CMD2` : écrire `_CNX_TIME` avant chaque commande de connexion. Écrire 0 sur une commande ne fait rien.

#### Données des stations LACBUS-RTU

`<n>` est le numéro de l'information dans la station.

| Adresse | Type | Accès | Réception | Écriture |
|---|---|---|---|---|
| `AI<n>` | DOUBLE | Entrée/Sortie | valeur, historique | valeur de compteur, sans verrouillage |
| `AO<n>` | DOUBLE | Entrée/Sortie | valeur, historique | consigne, avec verrouillage si `-LOCK` |
| `DI<n>` | BOOL | Entrée | valeur, historique | — |
| `DO<n>` | BOOL | Entrée/Sortie | valeur, historique | commande, avec verrouillage si `-LOCK` |
| `DIAlarm<n>` | BOOL | Entrée | alarme (historique, type alarme) : 1 apparition, 0 disparition | — |

#### Données des stations SOFBUS-PL

`<n>` est le numéro de l'information dans la station.

| Adresse | Type | Accès | Réception | Écriture |
|---|---|---|---|---|
| `TS<n>` | BOOL | Entrée | télésignalisation, historique | — |
| `TSAlarm<n>` | BOOL | Entrée | alarme (historique, type alarme) : 1 apparition, 0 disparition | — |
| `TM<n>` | USHORT | Entrée | télémesure, historique | — |
| `TL<n>` | ULONG | Entrée/Sortie | télécomptage, historique | valeur de compteur, sans verrouillage |
| `TC<n>` | BOOL | Sortie | — | télécommande, forcée si `-LOCK` |
| `TR<n>` | USHORT | Sortie | — | consigne, forcée si `-LOCK` |
| `TMAverage<n>`, `TMMax<n>`, `TMMin<n>` | USHORT | Entrée | bilans (historique) | — |
| `TLIndex<n>`, `TLP1<n>`, `TLP2<n>`, `TLP3<n>` | ULONG | Entrée | bilans de comptage (historique) | — |
| `TSCounter<n>`, `TSDuration<n>` | ULONG | Entrée | nombre et durée d'activation (historique) | — |

**Attention** : les bilans SOFBUS-PL sont transmis sans adresse de bloc. En 17.5, les bilans « minimum » et « maximum » sont publiés sous `TMMax<n>` et `TMMin<n>` dans l'ordre inverse de celui du décodage `[à confirmer]`.

#### Données reçues par SMS

| Adresse | Type | Contenu |
|---|---|---|
| `DI<n>` | BOOL | état courant d'une information logique (bloc `BLOC_REALTIME`) |
| `AI<n>` | DOUBLE | état courant d'une mesure (bloc `BLOC_REALTIME`) ; archives de compteurs, de débits et de mesures, et bilans (historique) |

Seuls les SMS de stations SOFREL de type état courant, archive ou bilan sont traités ; ils sont horodatés par la date contenue dans le SMS.

#### Écriture

-   **Une seule donnée par écriture** : une écriture de plusieurs données est refusée (« Write multi data not supported », statut `DEVIO_NOT_SUPPORTED` (5)). Utiliser l'écriture unitaire `-SINGLEWRITE` (voir [Paramètres communs des interfaces d'échanges](parametres-communs.md)).
-   Le type de la donnée doit être celui des tableaux ci-dessus : l'interface lit la valeur dans ce type sans contrôle.
-   L'adresse du bloc n'intervient pas : seule l'adresse de la donnée détermine le message envoyé.
-   Une adresse non reconnue est refusée (« Address Not Checked », `DEVIO_NOT_SUPPORTED` (5)) ; une donnée de type Entrée aussi (« not a output », `DEVIO_ILLEGAL` (7)).
-   Statut final : `DEVIO_OK` (0) si le concentrateur accepte le message, `DEVIO_NO_OK` (1) s'il le refuse ou après épuisement des essais.

## Détails techniques

### Connexion au concentrateur

Avec T = attente réponse de l'interface (1000 ms par défaut) et R = nombre d'essais (4 par défaut) :

| Étape | Délai | En cas d'échec |
|---|---|---|
| Connexion TCP | 5 × T | « VortexConnection have failed », nouvelle tentative après 10 × T |
| Vérification des services du concentrateur | jusqu'à 6 contrôles espacés de T | « Max WaitProfiles », nouvelle tentative après 10 × T |
| Présentation avec le numéro de PC | réponse attendue pendant T (son absence vaut acceptation) | réponse d'erreur : nouvelle tentative après 10 × T |

Une surveillance de la liaison TCP (keep-alive) est activée : 10 s d'inactivité, puis contrôle toutes les 2 s. À la perte de la liaison (« Shutdown of connection of FR1000 »), l'équipement `0` est déclaré déconnecté et la reconnexion est retentée après 10 × T. Les stations ne sont pas déconnectées par l'interface.

### Envoi des messages

Chaque message envoyé au concentrateur attend une réponse pendant T. Le code d'erreur 432 et l'absence de réponse entraînent un nouvel essai ; le message est abandonné après (R + 1) × 2 essais. Les autres codes d'erreur (501, 531, 533, 541…) donnent le statut `DEVIO_NO_OK` (1). Après R + 1 échecs d'ouverture du canal d'envoi, la liaison est fermée puis rétablie ; les messages en attente sont envoyés après la reconnexion.

## FAQ et dépannage

### Problèmes courants

**L'interface s'arrête au démarrage avec « Missing parameters ».**
Ni `-FR1000` ni `-FR4000` n'est renseigné.

**« Invalid PC number ».**
`-PC` doit valoir 1, 2, 3 ou 4.

**L'équipement `0` reste déconnecté.**
Le concentrateur est injoignable à l'adresse `-FR1000` (vérifier l'adresse, le port et le pare-feu), ou il ne propose pas les services LACBUS-PC attendus (« Max WaitProfiles »).

**Les données d'une station ne sont jamais mises à jour.**
Vérifier que l'adresse de l'équipement est le numéro de station en décimal (`12` et non `012`), que l'adresse du bloc (`BLOC_REALTIME`, `BLOC_DEVICE`) et celle de la donnée correspondent aux tableaux ci-dessus, et que le concentrateur transmet bien les données de cette station au PC. Une lecture ne provoque aucun échange : les valeurs n'arrivent que lorsque le concentrateur les transmet.

**Une écriture est refusée avec « Write multi data not supported ».**
Activer l'écriture unitaire (`-SINGLEWRITE`) sur l'équipement ou le bloc.

**`_CNX_CMD1` ou `_CNX_CMD2` envoie une durée de connexion nulle.**
`_CNX_TIME` n'a pas été écrit avant la commande : il vaut 0 au démarrage et il est remis à 0 après chaque commande de connexion.

**L'interface s'arrête pendant le fonctionnement.**
Une demande non supportée par l'interface, ou une demande de connexion portant sur plusieurs équipements, arrête l'interface en 17.5.

### Diagnostic

Les messages de trace sont affichés lorsque la case « Trace (Écran) » de l'interface est cochée. L'argument `-LOG` les enregistre en outre dans un fichier `<nom de l'interface>_<horodatage>_log<NNNN>.txt` du répertoire `log` de DevI/O.

| Message | Signification |
|---|---|
| `Missing parameters` | `-FR1000` ou `-FR4000` absent : l'interface s'arrête |
| `-FR1000 & -FR4000 cannot be set at the same time` | Les deux arguments sont présents : l'interface s'arrête |
| `Invalid PC number` | `-PC` hors de 1 à 4 : l'interface s'arrête |
| `Try Connect FR1000(...)` | Tentative de connexion au concentrateur |
| `VortexConnection have failed: <raison>` | Connexion TCP impossible |
| `Max WaitProfiles` | Le concentrateur ne propose pas les services LACBUS-PC attendus |
| `Create ChannelIdentPC have failed` | Échec de la présentation au concentrateur |
| `Waiting <n> ms for Reconnect Fr1000` | Attente avant une nouvelle tentative de connexion |
| `Shutdown of connection of FR1000(...)` | Liaison perdue |
| `Read LACBUS-RTU Block(<b>) in RTU<n>` / `Read SOFBUS-PL Block...` | Bloc de données reçu d'une station |
| `RTU number of Msg(<a>) != Local Station Number of UI(<b>)` | Numéros de station incohérents : message ignoré |
| `Message Type '<t>' Not Supported for ...` | Type de message non traité |
| `Protocol Version <n> Not Supported` | Version de protocole non supportée |
| `Unknown block <b>` | Bloc de données non décodé |
| `SMS Erreur !!` | SMS non décodé |
| `Write multi data not supported` | Écriture de plusieurs données refusée |
| `not a output` | Écriture d'une donnée de type Entrée |
| `Address Not Checked @eq:<...> @data:<...>` | Adresse de station ou de donnée non reconnue en écriture |
| `Interface::EncodeCnxCmd: invalid @eq` / `@eq:<...> > 500` | Adresse de station invalide pour une demande de connexion |
| `FR1000(<n>): Error (<x>/<y>) for send Msg` | Échec d'envoi, nouvel essai |
| `... Abort Msg` | Message abandonné après tous les essais |
| `PC2FR Message <n> TimeOut Receive` | Pas de réponse du concentrateur à un message |
| `Unsupported request` | Demande non supportée |

## Annexes et références utiles

**Données déclarées sans effet** : la donnée `_Error` (état de la liaison avec le concentrateur) n'est jamais alimentée en 17.5.

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Interface d'échanges DevIOIELacbus](DEVIOIELacbus.md) : dialogue direct avec les postes locaux LACBUS-RTU et SOFBUS-PL
