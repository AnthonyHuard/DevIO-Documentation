---
module: Perax
version: '1.0'
executable: DevIOIEPerax.exe
kit: setup_DevIOIEPerax
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options et comportement vérifiés sur DevI/O 17.5
    version: '1.0'
---

# DevIOIEPerax

## Introduction

L'interface d'échanges **DevIOIEPerax** dialogue en **Modbus** avec les stations de télégestion Perax **P400XI**, **P200XM**, **P200V4** et **P16XT**. Elle utilise une couche Modbus livrée avec le kit : **RTU maître** (liaison série ou modem) ou **Modbus TCP**.

**Fonctions supportées :**

| Fonction | P400XI | P200XM | P200V4 | P16XT |
|---|:---:|:---:|:---:|:---:|
| Lecture des voies et consignes | x | x | x | x |
| Écriture des voies et consignes | x | x | x | x (zone `$2000`) |
| Accès direct aux adresses Modbus (`B$`, `W$`) | x | x | — | x |
| Journal de bord (historique `LB`) | x | x | x | x |
| Fichiers de mémorisation des voies (historiques) | x | x | x | x |
| Lecture et écriture de la date et de l'heure | x | x | x | x |
| Contrôle du nom de station à la connexion | x | x | — | — |
| Appels entrants | x | x | x | x |
| Demande d'appel par XML-RPC | x | x | x | x |

L'interface ne traite ni les requêtes de fichier ni l'autodécouverte.

**Prérequis :**

-   Le kit `setup_DevIOIEPerax` installe `DevIOIEPerax.exe` et les couches Modbus `DevIOIEDLLModbusRTUMaster.dll` et `DevIOIEDLLModbusTCPIP.dll` dans le répertoire Bin de DevI/O.
-   Une interface canal adaptée à la liaison avec les stations (série, modem, TCP/IP).

### Principe de fonctionnement

**Identification.** À la connexion, l'interface lit le type de la station (P400XI, P200XM, P200V4 ou P16XT) et, pour P400XI et P200XM, son **nom de station**, qui doit être égal à l'adresse de l'équipement.

**Adresses symboliques.** Les données sont désignées par le type et le numéro de voie de la station (`B12`, `W3`, `R5`, `WSP2`…). L'interface calcule l'adresse Modbus selon le modèle de l'équipement (`-TYPE`).

**Historiques.** Le journal de bord et les fichiers de mémorisation sont lus de façon incrémentale, à partir de la dernière ligne lue, puis acquittés.

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (connexion automatique, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Déclaration de l'interface d'échanges

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIEPerax.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIEPerax.exe`.
-   **Argument(s)** : arguments du tableau ci-dessous (par exemple `-DLL TCPIP -IN 8080`). Aucun n'est obligatoire.
-   **Attente réponse par défaut** et **Nombre d'essais** : utilisés par la couche Modbus TCP pour les connexions entrantes.
-   **Trace (Écran)** : affiche les messages de trace de l'interface.

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-DLL` | Couche Modbus utilisée : `RTUMaster` (liaison série, `DevIOIEDLLModbusRTUMaster.dll`) ou `TCPIP` (Modbus TCP, `DevIOIEDLLModbusTCPIP.dll`). Plusieurs couches peuvent être associées à des interfaces canal différentes : `<canal>:<couche>,<canal>:<couche>` (voir « Couche Modbus »). | `RTUMaster` |
| `-IN` | Port HTTP du serveur XML-RPC de demande d'appel (`http://<PC>:<port>/RPC2`, méthode `scada.StationCall`) ; sans `-IN`, le serveur n'est pas démarré. Voir « Demande d'appel par XML-RPC ». | aucune (serveur XML-RPC inactif) |
| `-LOG` | Enregistre les messages de trace de l'interface dans un fichier journal `<nom de l'interface>_<horodatage>_log<NNNN>.txt` du répertoire `log` de DevI/O ; un nouveau fichier est ouvert tous les 65 535 messages. | sans valeur |
| `-LR` | Trace chaque requête HTTP reçue par le serveur XML-RPC (origine, chemin, méthode HTTP), sans son contenu. | sans valeur |
| `-UT` | Avant chaque déconnexion d'un équipement (y compris à l'arrêt de l'interface), écrit l'heure du PC dans l'équipement. Voir « Date et heure » pour les limites en 17.5. | sans valeur |
| `-TFLOW` | Liaison série (`RTUMaster`) uniquement : délai inter-caractères en millisecondes au-delà duquel une trame reçue est considérée comme terminée. Le paramètre de l'équipement est utilisé s'il est présent et différent de 50, sinon l'argument de l'interface. Valeur séparée de la clé par un seul espace. | 50 |
| `-WAIT` | Liaison série (`RTUMaster`) uniquement : temporisation en millisecondes après chaque échange avec un équipement, avant l'échange suivant sur le canal (0 : pas d'attente). Valeur séparée de la clé par un seul espace. | 0 |
| `-WSLAVE` | Liaison série (`RTUMaster`) uniquement : temporisation en millisecondes entre un dialogue où l'interface répond en esclave et la reprise du dialogue maître (0 : pas d'attente). Valeur séparée de la clé par un seul espace. | 50 |

#### Couche Modbus

`-DLL` désigne la couche Modbus par son nom court : `RTUMaster` ou `TCPIP`. Lorsque les équipements sont répartis sur plusieurs interfaces canal de natures différentes, `-DLL` accepte une liste `<canal>:<couche>` séparée par des virgules, où `<canal>` est le nom de l'interface canal (sans le préfixe du serveur), avec les jokers `?` et `*`. Exemple : `-DLL ICSocket:TCPIP,ICSerie:RTUMaster`.

Les couches Modbus sont vérifiées au chargement : une couche absente ou non signée arrête l'interface (« Modbus layer not found !! » ou « Modbus layer <...> not signed or invalid certificate !! »). Si aucune couche ne correspond à l'interface canal d'un équipement, sa connexion échoue (« Error: no DLL found for <...> »).

**Remarque** : un joker en première position du nom de canal (par exemple `*:TCPIP`) n'est pas pris en compte en 17.5.

#### Demande d'appel par XML-RPC

Avec `-IN <port>`, l'interface ouvre un serveur XML-RPC à l'adresse `http://<PC>:<port>/RPC2`. Un système tiers peut y demander l'appel d'une station par la méthode `scada.StationCall`, avec deux paramètres entiers (`<i4>`) `p1` et `p2` :

1.  l'interface demande au serveur DevI/O de rappeler l'équipement d'adresse `p1/p2` ;
2.  elle répond `OK` si l'équipement se connecte, une erreur 1 `Identification error` si l'identification échoue, une erreur 4 `Unknown device or DevIO overloaded.` sans réponse au bout d'environ 10 secondes.

La requête doit être un POST de type `text/xml` ; toute autre requête reçoit une erreur HTTP 400. Une autre méthode, ou un nombre de paramètres différent de 2, reçoit l'erreur 4 « Too many parameters. ».

**Remarque** : pour une P400XI dont l'adresse a la forme `<nombre>/<nombre>`, le nom de station n'est pas contrôlé à la connexion.

### 2. Déclaration des équipements

**Propriétés de l'équipement :**

-   **Adresse** : nom de station de l'équipement (P400XI : 24 caractères, P200XM : 22 caractères), sensible à la casse. Pour P200V4 et P16XT, l'adresse est libre ; elle doit être unique.
-   **Canal** : interface canal de la liaison.
-   **Adresse d'appel** : celle de l'interface canal. Si elle contient `-PSTN`, la séquence d'identification `$93` est envoyée à la connexion (voir ci-dessous).
-   **Attente réponse** : délai d'attente d'une réponse, en millisecondes (500 si 0 en liaison série).
-   **Nombre d'essais** : nombre d'envois d'une requête par la couche Modbus.
-   **Paramètres** : paramètres du tableau ci-dessous ; **`-TYPE` est obligatoire**, `-MOD` aussi sauf si l'adresse d'appel contient `-PSTN` (par exemple `-TYPE P400XI -MOD 1`).

**Remarque** : DevI/O Studio ne propose pas `-MOD` ; le saisir dans les paramètres de l'équipement.

**Connexion d'un équipement :**

1.  si l'adresse d'appel contient `-PSTN` : envoi de la séquence d'identification (10 octets `$93`) ; sans `-MOD`, l'adresse Modbus est apprise de la réponse (« Modbus address read from station : … ») ;
2.  lecture du type de la station (8 mots à l'adresse `$8000`) ; un type différent de `-TYPE` fait échouer la connexion (« Device type (…) does not match config ») ;
3.  P400XI et P200XM : lecture du nom de station (adresse `$2D00`) et comparaison avec l'adresse de l'équipement (« P400XI Station Name match » ou « … does not match config (…) »).

L'interface attend une seconde avant chacune des deux premières étapes. Elle ne refait pas d'essai en cas d'échec : les essais sont ceux de la couche Modbus.

**Déconnexion.** Avec `-UT`, l'heure du PC est d'abord écrite dans l'équipement. L'interface envoie ensuite la commande de fin de communication (bit `$040A` à 1) ; si l'équipement la refuse : « Equipment can't end the communication smoothly. ». L'équipement est déclaré déconnecté dans tous les cas. À l'arrêt de l'interface, chaque équipement connecté est déconnecté de la même façon.

**Appel entrant.** Lorsqu'une station appelle, l'interface l'identifie (séquence `$93`, type, nom de station), avec une attente de 3 secondes et 2 essais, puis demande au serveur DevI/O la connexion de l'équipement dont l'adresse est le nom de station lu (« IncomingCall Identification is successful!!!!!!!!!!! » ou « Error IncomingCall on Identification Sequence »).

**Attention** : pour P200V4 et P16XT, aucun nom de station n'est lu : un appel entrant de ces modèles ne peut pas être rattaché à un équipement en 17.5.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-MOD` | Adresse esclave Modbus de l'équipement, de 1 à 255. Sans `-MOD`, l'adresse est apprise de l'équipement par la séquence d'identification `$93`, qui n'est envoyée que si l'adresse d'appel contient `-PSTN` ou lors d'un appel entrant. | aucune |
| `-NOSIG` | Sans effet en 17.5. | sans valeur |
| `-TYPE` | Obligatoire. Modèle de l'équipement : `P400XI`, `P200XM`, `P200V4` ou `P16XT` (en majuscules). Il détermine les adresses de données disponibles. Toute autre valeur, ou l'absence du paramètre, affiche « Bad Equipment type » et empêche la lecture de `-MOD` et `-YO`. | aucune |
| `-YO` | Décalage d'année des enregistrements d'historique (l'équipement ne fournit que l'année modulo 16) : année = 1990 + YO + valeur lue. Avec 0, l'année est calculée par rapport à l'année courante. Sans effet sur la lecture de l'heure. | 0 |
| `-TFLOW` | Liaison série (`RTUMaster`) uniquement : délai inter-caractères en millisecondes au-delà duquel une trame reçue est considérée comme terminée. Le paramètre de l'équipement est utilisé s'il est présent et différent de 50, sinon l'argument de l'interface. Valeur séparée de la clé par un seul espace. | 50 |

### 3. Blocs et données

#### Adresses des données

Une donnée hors bloc a pour adresse `<voie>`. Un bloc a pour adresse `<voie>/<quantité>` (par exemple `W1/20`) ; ses données ont l'adresse d'une voie comprise dans le bloc, du même format. Les lettres sont en majuscules. Le numéro de voie est décimal ; les adresses `B$` et `W$` sont des adresses Modbus hexadécimales.

**P400XI, P200XM, P200V4 :**

| Adresse | Contenu | Voies | Format |
|---|---|---|---|
| `B<n>` | voie TOR | 1 à 1500 (P400XI), 1 à 400 | bit |
| `W<n>` | voie mot | 1 à 1500 (P400XI), 1 à 400 | 16 bits |
| `D<n>` | voie double mot (compteur) | 1 à 1500 (P400XI), 1 à 400 | 32 bits |
| `R<n>` | voie réelle | 1 à 1500 (P400XI), 1 à 400 | 32 bits |
| `WSP<n>` | consigne mot | 1 à 128 (P400XI), 1 à 100 | 16 bits |
| `RSP<n>` | consigne réelle | 1 à 64 (P400XI), 1 à 50 | 32 bits |
| `ST_NAME` | nom de station (lecture seule, hors bloc) | — | 12 mots (P400XI), 11 mots |
| `B$<hex>` | bit à l'adresse Modbus `<hex>` : P400XI 1000 à 15DB, P200XM 1000 à 118F | — | bit |
| `W$<hex>` | mot à l'adresse Modbus `<hex>`, dans les plages autorisées ci-dessous | — | 16 bits |

`B$` et `W$` ne sont pas disponibles sur P200V4. Plages `W$` (la plage complète `<hex>` à `<hex>+<quantité>-1` doit être dans une seule plage) :

-   P400XI : 1600-1BDB, 3000-3BB6, 5000-5BB6, 2000-207F, 0001-0004, 2D00-2D0B (lecture seule).
-   P200XM : 1400-158F, 1800-1B1F, 5000-531E, 2000-2063, 2100-2163, 2700-2777, 2800-280F, 2850-285F, 2900-293F, 2D00-2D0A (lecture seule).

**P16XT :**

| Adresse | Contenu | Plage | Accès |
|---|---|---|---|
| `B<n>` | voie TOR | 1 à 73 | lecture |
| `BD` | bit `$100A` | — | lecture |
| `W<n>_SD`, `W<n>_H`, `W<n>_L`, `W<n>_FL`, `W<n>_NV` | bits d'état des voies 9 et 10 | n = 9 ou 10 | lecture |
| `FR<n>_H`, `FR<n>_L` | bits | 1 à 8 | lecture |
| `W<n>` | voie mot | 1 à 202 | lecture |
| `BAT` | mot `$140A` | — | lecture |
| `D<n>` | double mot | 1 à 48 | lecture |
| `DW<n>`, `DW<n>_T`, `DW<n>_0` à `DW<n>_3` | double mot | 1 à 8 | lecture |
| `W<n>_TCP<z>` | mot | n 1 à 8, z 0 à 3 | lecture et écriture |
| `W<n>_TMI<z>`, `W<n>_TMA<z>` | mot | n 1 à 10, z 0 à 3 | lecture et écriture |
| `BAT_TMI0` | mot `$201A` | — | lecture et écriture |
| `WSTS<x>_<z>`, `WETS<x>_<z>` | mot | x 1 à 4, z 1 à 3 | lecture et écriture |
| `DSP<n>` | consigne double mot | 1 à 8 | lecture et écriture |
| `W<n>_WG` | consigne réelle | 1 à 8 | lecture et écriture |
| `TEL_A` à `TEL_E` | 10 mots (hors bloc) | — | lecture et écriture |
| `STEL_1`, `STEL_2` | 16 mots (hors bloc) | — | lecture et écriture |
| `B$<hex>` | bit : 1000-100A, 1010-1019, 1020-1029, 1038-1039, 1048-1049 | — | lecture |
| `W$<hex>` | mot : 1400-140A, 1410-1489, 1498-14C9, 1800-185F (lecture) ; 2000-2227 (lecture et écriture) | — | voir plage |

**Attention** : en 17.5 sur P16XT, la forme bloc `<voie>/<quantité>` n'est acceptée que pour les adresses sans suffixe (`B`, `W`, `D`, `DW`, `DSP`, `B$`, `W$`) ; les adresses `W<n>_MIN<z>`, `W<n>_MAX<z>`, `W<n>_AVG<z>` ne sont pas reconnues en lecture de données (utiliser `W$`) ; les adresses `W9_PMI`, `W9_PMA`, `W10_PMI`, `W10_PMA` ne sont pas utilisables.

#### Types de données

| Format de la voie | Types DevI/O acceptés |
|---|---|
| bit | BOOL, ou tableau de BOOL |
| 16 bits | SHORT, USHORT ; tableau de CHAR, UCHAR, BYTE, SHORT ou USHORT ; STRING |
| 32 bits (`D`, `R`, `RSP`, `DSP`, `_WG`) | LONG, ULONG, FLOAT |

Les mots sont transmis poids fort en premier ; une valeur 32 bits occupe deux registres, mot de poids fort en premier. Une voie réelle se lit en FLOAT. Un type incompatible donne le statut `DEVIO_BAD_CONFIG` (13).

**Écriture.** Une donnée bit est écrite par la fonction Modbus 5 (15 pour un bloc), une donnée 16 bits par la fonction 6 (16 pour un bloc), une donnée 32 bits par la fonction 16. Un bloc est écrit en une seule trame : la requête doit contenir autant de valeurs que la quantité du bloc, sauf avec `-SINGLEWRITE`, qui permet d'écrire une seule donnée.

#### Blocs au format Modbus

Avec le paramètre de bloc `-MODBUSFORMATBLOC`, le bloc (adresse `<voie>/<quantité>`) est décodé comme un bloc de l'interface [DevIOIEModbus](DEVIOIEModbus.md) : les données sont adressées par leur rang dans le bloc (`[<rang>]`, `[<rang>/<bit>]`, `[W<rang>]`, `[D<rang>]`…), et les paramètres de donnée `MOTO` et `WCHAR` s'appliquent. Avec `-SINGLEWRITE`, une écriture unitaire accepte `[B<octet>/<bit>]` (bloc de bits), `[W<n>]` ou `[D<n>]` (bloc de mots).

#### Règles de type d'accès et statuts

-   Une lecture d'une donnée ou d'un bloc de type Sortie est refusée (« Bad IO Type for input », `DEVIO_BAD_CONFIG` (13)) ; une écriture d'une donnée ou d'un bloc de type Entrée aussi.
-   Une écriture périodique d'une donnée Entrée/Sortie n'envoie rien.
-   Une exception renvoyée par l'équipement donne `DEVIO_NO_OK` (1) et le message `Modbus error (<code>): <libellé>`.
-   Une absence de réponse donne le statut posé par la couche Modbus.
-   Une requête sur un équipement non connecté donne `DEVIO_EQUIPMENT_DISCONNECTION` (41) (« Equipment not connected »).

#### Arguments des blocs

| Option | Description | Valeur par défaut |
|---|---|---|
| `-SINGLEWRITE` | Une écriture d'une seule donnée (Sortie ou Entrée/Sortie) dans ce bloc est envoyée pour cette seule donnée, au lieu de réécrire tout le bloc. Également paramètre commun du serveur (écriture unitaire). | — |
| `-MODBUSFORMATBLOC` | Le bloc est décodé et encodé au format standard des blocs Modbus de DevI/O : adresses de données `[<rang>]`, `[<rang>/<bit>]`, `[B…]`, `[W…]`, `[D…]` relatives au début du bloc, paramètres de donnée `MOTO` et `WCHAR`. Voir « Blocs au format Modbus ». | — |

### 4. Historiques

L'interface reconnaît l'historique par son **adresse** :

| Adresse | Contenu | Données de l'historique | Enregistrements |
|---|---|---|---|
| `LB` | Journal de bord de la station | une ou plusieurs voies | alarme |
| `<voie>` (par exemple `W12`) | Fichier de mémorisation de la voie | exactement une donnée, de même voie | mesure/état |

**Adresse des données de l'historique** : `[<adresse du bloc>][<voie>]`, par exemple `[W1/20][W12]`. Voies utilisables :

-   P400XI, P200XM, P200V4 : `B<n>`, `W<n>`, `D<n>` ; `B$` et `W$` (plages 1600-1BDB et 3000-3BB6 pour P400XI, 1400-158F et 1800-1B1F pour P200XM).
-   P16XT : voies bit et mot du tableau P16XT (y compris `W<n>_MIN<z>`, `W<n>_MAX<z>`, `W<n>_AVG<z>`), `D<n>`, `DW<n>`, `B$` et `W$` en lecture seule ; pas de consignes.

**Lecture.** L'interface sélectionne le journal ou le fichier dans l'équipement, lit son en-tête puis les lignes non encore lues (120 mots au plus par trame), et acquitte la lecture (sauf P200V4). Le rang de la dernière ligne lue est conservé dans le contexte de l'historique (`LAST_LINE_READED = <n>`) : la lecture suivante reprend à la ligne suivante. Un événement du journal dont la voie ne figure pas dans l'historique est ignoré.

**Horodatage.** La station ne fournit que l'année modulo 16 : l'année est complétée par `-YO` (année = 1990 + YO + valeur lue) ou, sans `-YO`, par rapport à l'année courante. L'heure est l'heure locale, à 2 secondes près.

**Statuts :** `DEVIO_OK` (0) si au moins un enregistrement est transmis, `DEVIO_NO_DATA` (9) sinon (« Historical : no new lines !!! », « Historical : the table is empty !!! »), `DEVIO_BAD_CONFIG` (13) pour une configuration invalide, `DEVIO_NO_OK` (1) pour une erreur d'échange.

### 5. Date et heure

La date et l'heure de l'équipement sont lues et écrites dans les registres `$0001` à `$0004` (fonctions 3 et 16). La lecture doit porter sur une entité de type Entrée ou Entrée/Sortie, l'écriture sur une entité de type Sortie ou Entrée/Sortie (sinon `DEVIO_ILLEGAL` (7)).

**Attention** : en 17.5, la lecture renvoie les champs jour à seconde de l'équipement, mais un horodatage égal à l'heure du PC ; l'écriture automatique par `-UT` place l'heure à la place des secondes et un jour de la semaine à 0.

## Détails techniques

### Séquence d'identification

La séquence `$93` est une trame hors protocole Modbus : 10 octets `$93` envoyés tels quels. La station répond par au moins 10 octets identiques, égaux à son adresse Modbus. Elle est envoyée à la connexion si l'adresse d'appel contient `-PSTN`, et à chaque appel entrant.

### Adresses Modbus des voies

| Voie | P400XI | P200XM | P200V4 | Fonction de lecture |
|---|---|---|---|---|
| `B<n>` | `$1000` + n − 1 | `$1000` + n − 1 | `$0500` + n − 1 | 1 |
| `W<n>` | `$1600` + n − 1 | `$1400` + n − 1 | `$0600` + n − 1 | 3 |
| `D<n>` | `$3000` + 2(n − 1) | `$1800` + 2(n − 1) | `$0700` + 2(n − 1) | 3 |
| `R<n>` | `$5000` + 2(n − 1) | `$5000` + 2(n − 1) | `$5000` + 2(n − 1) | 3 |
| `WSP<n>` | `$2000` + n − 1 | `$2000` + n − 1 | `$2000` + n − 1 | 3 |
| `RSP<n>` | `$2080` + 2(n − 1) | `$2100` + 2(n − 1) | `$2100` + 2(n − 1) | 3 |

Une trame lit au plus 2000 bits ou 125 mots, et écrit au plus 1968 bits ou 123 mots.

### Statuts renvoyés

| Statut | Cas |
|---|---|
| `DEVIO_OK` (0) | Opération réussie |
| `DEVIO_NO_OK` (1) | Exception Modbus, réponse d'heure invalide, erreur de lecture d'historique |
| `DEVIO_ERROR_LOAD` (4) | Couche Modbus absente ou non signée (arrêt de l'interface) |
| `DEVIO_NOT_SUPPORTED` (5) | Requête non traitée (arrêt de l'interface) |
| `DEVIO_ILLEGAL` (7) | Type d'accès incompatible pour la date et l'heure |
| `DEVIO_NO_DATA` (9) | Pas de nouvelle ligne d'historique |
| `DEVIO_BAD_CONFIG` (13) | Adresse, type ou type d'accès invalide ; requête sans équipement ou sans donnée |
| `DEVIO_EQUIPMENT_DISCONNECTION` (41) / `DEVIO_EQUIPMENT_CONNECTION` (42) | Résultat d'une connexion, équipement non connecté |

## FAQ et dépannage

### Problèmes courants

**Le message « Bad Equipment type. No authorize for : … » s'affiche.**
`-TYPE` est absent ou n'est pas l'une des valeurs `P400XI`, `P200XM`, `P200V4`, `P16XT` (en majuscules). Dans ce cas, `-MOD` n'est pas lu non plus.

**La connexion échoue avec « … Station Name … does not match config ».**
L'adresse de l'équipement doit être exactement le nom de station de la P400XI ou de la P200XM, casse et espaces compris.

**La connexion échoue avec « Device type (…) does not match config ».**
Le modèle lu dans la station diffère de `-TYPE`.

**La station ne répond pas.**
Vérifier `-MOD` (adresse esclave), `-DLL` (couche adaptée à l'interface canal) et, en liaison série, les temporisations `-TFLOW` et `-WAIT`.

**Une donnée est en `DEVIO_BAD_CONFIG`.**
Vérifier l'adresse (majuscules, plage de la voie pour le modèle), le type DevI/O (tableau « Types de données ») et le type d'accès.

**L'interface s'arrête.**
Une requête non traitée (requête de fichier, autodécouverte), une requête sans équipement ou sans donnée arrête l'interface en 17.5.

### Diagnostic

Les messages de trace sont affichés lorsque la case « Trace (Écran) » de l'interface est cochée. L'argument `-LOG` les enregistre en outre dans un fichier `<nom de l'interface>_<horodatage>_log<NNNN>.txt` du répertoire `log` de DevI/O.

| Message | Signification |
|---|---|
| `Bad Equipment type. No authorize for : <...>` | `-TYPE` absent ou invalide |
| `Sending Perax identification signal (10 times $93)` | Envoi de la séquence d'identification |
| `Modbus address read from station : <n>` | Adresse Modbus apprise |
| `Sending request for 8 words, beginning at $8000` | Lecture du type de station |
| `Unknown device type <c>` | Type de station non reconnu |
| `Device type (<c>) does not match config` | Type lu différent de `-TYPE` |
| `P400XI Station Name match` / `... does not match config (<...>)` | Résultat du contrôle du nom de station |
| `Equipment already connected` / `Equipment already disconnected` | Demande redondante |
| `Equipment not connected` | Requête pour un équipement non connecté |
| `Equipment can't end the communication smoothly.` | Fin de communication refusée par la station |
| `Modbus error (<code>): <libellé>` | Exception Modbus renvoyée par la station |
| `Bad IO Type for input` | Type d'accès incompatible |
| `Historical : no new lines !!!` / `Historical : the table is empty !!!` | Aucune ligne d'historique à lire |
| `Error Reading historical ...` / `ERROR in historical record : ...` | Configuration ou en-tête d'historique invalide |
| `==== LogBook is successful ====` / `Acknoledge successful` | Lecture d'historique terminée et acquittée |
| `Modbus layer not found !!` / `Modbus layer <...> not signed or invalid certificate !!` | Couche Modbus absente ou non signée |
| `Error: no DLL found for <...>` | Aucune couche `-DLL` pour l'interface canal |
| `Error initializing scadaCall server: <...>` | Serveur XML-RPC non démarré |
| `scadaCall: incoming request from <...> (<...>)` | Demande d'appel XML-RPC reçue |
| `scadaCall: <...> connected` / `scadaCall: <...> not in DevIO project` | Résultat de la demande d'appel |
| `IncomingCall Identification is successful!!!!!!!!!!!` / `Error IncomingCall on Identification Sequence` | Résultat de l'identification d'un appel entrant |

## Annexes et références utiles

**Options sans effet en 17.5** : `-NOSIG` (proposé par DevI/O Studio), `-FS`.

**Modèle d'import.** Les sources de l'interface contiennent une feuille de transformation XSL qui convertit l'export de configuration d'une station P400XI en fichier d'import DevI/O (voies `B`, `W`, `D`, consignes `WSP` et `RSP`, historique `Journal` d'adresse `LB`, historiques de mémorisation) ; elle n'est pas livrée par le kit.

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Interface d'échanges DevIOIEModbus](DEVIOIEModbus.md)
-   [Interface canal DevIOICSocket](../IC/DEVIOICSocket.md)
