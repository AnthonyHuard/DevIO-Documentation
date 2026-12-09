---
module: TRSII
version: '1.0'
executable: DevIOIETRSII.exe
kit: setup_DevIOIETRSII
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options et comportement vérifiés sur DevI/O 17.5
    version: '1.0'
---

# DevIOIETRSII

## Introduction

L'interface d'échanges **DevIOIETRSII** met en œuvre le protocole **TRSII** des équipements de télégestion WIT des familles **DOMINNO**, **CLIP** (dont CLIP Nano), **EASY** (et REDY, déclaré comme EASY) et **FORCE**. Le protocole échange des trames ASCII de type question/réponse (`ETAT?` / `ETAT=`) et commande (`ETAT!`), le PC étant maître.

L'interface s'appuie sur une interface canal (par exemple DevIOICSocket pour une liaison TCP/IP) ; elle traite aussi les appels entrants des équipements.

**Fonctions supportées :**

| Fonction | DOMINNO | CLIP | EASY | FORCE |
|---|:---:|:---:|:---:|:---:|
| Lecture des ressources (`ETAT?`) | x | x | x | x |
| Écriture des ressources (`ETAT!`) | x | x | x | x |
| Blocs optimiseur, PID, courbe de chauffe | x | — | — | — |
| Journal des événements (historique `Journal`) | x (`EVEN?`) | x (`J?` ou `EVEN?`) | x (`J?`) | x (`EVEN?`) |
| Traces (historiques `Trace_<n>`) | — | x (`T?`) | x (`T?`) | x (`TRACE?`) |
| Mesures (historique `Mesure`) | x (`ACQUIS?`) | — | — | — |
| Plannings (fichier `PLANNING`) | x | x | x | — |
| Lecture et écriture de la date et de l'heure | x | x | x | x |
| Mise à l'heure à la connexion (`-STIME`) | x | x | x | x |
| Appels entrants | x | x | x | x |
| Autodécouverte | x | x | x | x |

**Prérequis :**

-   Le kit `setup_DevIOIETRSII` installe `DevIOIETRSII.exe` dans le répertoire Bin de DevI/O.
-   Une interface canal adaptée à la liaison avec les équipements (TCP/IP, série, modem).

### Principe de fonctionnement

**Une requête à la fois.** Les requêtes destinées à un même équipement sont placées dans une file et traitées une par une : la requête suivante n'est envoyée qu'après la réponse (ou l'échec) de la précédente.

**Identité.** L'adresse de l'équipement est son **identité TRSII**. À la connexion, l'interface lit l'identité de l'équipement (`IDENT?`) et refuse la connexion si elle diffère de l'adresse configurée.

**Code d'accès.** Après l'identification, l'interface envoie le code d'accès (`ACCES`), pris dans le champ **mot de passe** de l'équipement. La connexion échoue si l'équipement le refuse.

**Lecture et écriture.** Les ressources de l'équipement sont lues par `ETAT?` et écrites par `ETAT!`, par plages de numéros de ressource correspondant aux blocs.

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (connexion automatique, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Déclaration de l'interface d'échanges

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIETRSII.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIETRSII.exe`.
-   **Argument(s)** : arguments du tableau ci-dessous (par exemple `-LOG -IHDC`). Aucun n'est obligatoire.
-   **Attente réponse par défaut** et **Nombre d'essais** : utilisés pour l'identification des équipements lors d'un appel entrant.
-   **Trace (Écran)** : affiche les messages de trace de l'interface, dont les trames émises et reçues (voir « Diagnostic »).

**Remarque** : DevI/O Studio présente `-SC`, `-CB`, `-KAP` et `-KAM` parmi les paramètres de l'équipement ; l'interface ne les lit que dans les arguments de l'interface, où ils s'appliquent à tous les équipements.

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-ACKJ` | Texte placé dans la requête d'acquittement du journal `J?/<dernier index>/<ACKJ>/0/`, envoyée à la fin de la lecture du journal. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Équipement. | `D12345` |
| `-AHB` | Autodécouverte avec `-IHDC` : les données du bloc `Block_J` sont créées en BOOL, le journal enregistrant alors un état d'alarme. Sans `-IHDC`, sans effet. Également accepté au niveau : Équipement. | sans valeur |
| `-CB` | Appel entrant sur une adresse d'appel TCP (`-TCP …`) : l'interface demande au serveur DevI/O de rappeler l'équipement et ferme la liaison entrante, au lieu de connecter l'équipement sur cette liaison. | sans valeur |
| `-DESC` | Autodécouverte : la description des données et des liens d'historique reprend la description de la ressource au lieu de son mnémonique ; les doublons sont nommés `<description>_<n°>`. | sans valeur |
| `-DIR` | Direction téléphonique placée dans les requêtes `EVEN?` et `EVEN!` de lecture du journal (0 : `X` est envoyé). Obligatoire (différent de 0) pour le journal DOMINNO. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Équipement. | 0 |
| `-IHDC` | Autodécouverte : crée des blocs séparés pour les données d'historique (`Block_J` pour le journal, `Block_T` pour les traces, `Block_M` pour les mesures DOMINNO) et y fait pointer les liens des historiques, au lieu des blocs temps réel. | sans valeur |
| `-KAM` | Nombre maximal de maintiens de liaison consécutifs sans autre requête ; au-delà, le maintien s'arrête jusqu'à la requête suivante (0 : illimité). | 12 |
| `-KAP` | Période, en secondes, du maintien de la liaison : lorsqu'aucune requête n'est en attente pour un équipement connecté, l'interface lui envoie `IDENT?` à cette période (0 : pas de maintien). | 5 |
| `-LOG` | Enregistre les messages de trace de l'interface dans un fichier journal `<nom de l'interface>_<horodatage>_log<NNNN>.txt` du répertoire `log` de DevI/O. | sans valeur |
| `-SC` | Simule la connexion : toute demande de connexion d'un équipement est acceptée immédiatement, sans échange avec l'équipement ni lecture de ses paramètres. | sans valeur |
| `-WIT` | Ancien adressage Witnet : adresses de données `CODE_ETAT/<n>`, `ETAT_RESSOURCE/<n>`, `ALARM_MIN_RESSOURCE/<n>`, `ALARM_MAX_RESSOURCE/<n>` et historiques `J`, `T/<n>`, `TRACE/<n>`. Activé aussi automatiquement lorsque l'exécutable est renommé `DevioIEWitNet.exe`. | sans valeur |

### 2. Déclaration des équipements

**Propriétés de l'équipement :**

-   **Adresse** : identité TRSII de l'équipement, telle que renvoyée par `IDENT?`. Les espaces en fin d'identité ne sont pas pris en compte ; il n'est pas nécessaire de compléter l'adresse par des espaces. Chaque équipement doit avoir une identité unique pour être reconnu lors d'un appel entrant.
-   **Mot de passe** : code d'accès envoyé par `ACCES` (pour EASY, précédé de l'utilisateur `-USER`).
-   **Attente réponse** : délai d'attente de chaque réponse, en millisecondes ; il est réarmé à chaque fragment reçu.
-   **Nombre d'essais** : nombre total d'envois d'une requête (au moins 1) ; les absences de réponse et les erreurs de somme de contrôle d'une même requête sont comptées ensemble.
-   **Canal** et **adresse d'appel** : ceux de l'interface canal (par exemple `-TCP S <hôte> <port>` avec DevIOICSocket).
-   **Paramètres** : paramètres du tableau ci-dessous ; **`-TEQUI` est obligatoire** (par exemple `-TEQUI EASY -CHECKSUM -STIME`).

**Remarque** : DevI/O Studio propose aussi un paramètre `-PWD` (« Mot de passe ») qui n'est pas lu par l'interface : renseigner le champ **Mot de passe** de l'équipement.

**Connexion d'un équipement** (demandée par le serveur DevI/O) :

1.  commande de commutation (`ESC W06`) puis attente d'une seconde ;
2.  lecture de l'identité (`IDENT?`) : l'identité doit être égale à l'adresse (sinon « Incorrect Address … ») ; les données du bloc `IDENT` sont mises à jour ;
3.  envoi du code d'accès (`ACCES`) : la réponse `STATUT 000 OK` est attendue ; les données du bloc `STATUT` sont mises à jour ;
4.  avec `-STIME`, mise à l'heure de l'équipement ; un échec fait échouer la connexion.

**Déconnexion.** Aucune trame n'est envoyée : l'équipement est déclaré déconnecté après les requêtes en cours. La perte du canal (déconnexion, ligne occupée, absence de porteuse…) est signalée au serveur DevI/O.

**Maintien de la liaison.** Lorsqu'aucune requête n'est en attente, l'interface envoie `IDENT?` toutes les `-KAP` secondes (5 par défaut), au plus `-KAM` fois de suite (12 par défaut). Un échec du maintien ne déconnecte pas l'équipement.

**Appel entrant.** Lorsqu'un équipement appelle :

1.  l'interface envoie la commutation et `IDENT?` (avec somme de contrôle, tabulation et ETX) pour l'identifier, avec l'attente réponse et le nombre d'essais de l'interface ;
2.  avec `-CB` et une adresse d'appel TCP, elle demande au serveur de rappeler l'équipement et ferme la liaison entrante ;
3.  sinon, elle demande au serveur la connexion de l'équipement de même identité, qui bascule sur la liaison entrante ; la connexion déroule alors l'identification et le code d'accès, sans mise à l'heure.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-ACKJ` | Texte placé dans la requête d'acquittement du journal `J?/<dernier index>/<ACKJ>/0/`, envoyée à la fin de la lecture du journal. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Interface. | `D12345` |
| `-AHB` | Autodécouverte avec `-IHDC` : les données du bloc `Block_J` sont créées en BOOL, le journal enregistrant alors un état d'alarme. Sans `-IHDC`, sans effet. Également accepté au niveau : Interface. | sans valeur |
| `-CHECKSUM` | Ajoute la somme de contrôle aux trames envoyées. Sans effet avec `-SEPAR ESP` (un espace est alors envoyé à la place). Le contrôle de la somme dans les réponses est toujours fait. | sans valeur |
| `-DIR` | Direction téléphonique placée dans les requêtes `EVEN?` et `EVEN!` de lecture du journal (0 : `X` est envoyé). Obligatoire (différent de 0) pour le journal DOMINNO. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Interface. | 0 |
| `-FASTC` | Sans effet en 17.5. | sans valeur |
| `-FINTRAME` | Fin de trame : `ETX` (0x03) en émission et en réception ; toute autre valeur (par exemple `CR`) envoie CR (0x0D) et attend des réponses terminées par CR LF (0x0D 0x0A). | `ETX` |
| `-FS` | À la perte de la liaison (déconnexion du canal), vide la file des requêtes en attente et déclare l'équipement déconnecté. Sans ce paramètre, la perte est transmise à la requête en cours. | sans valeur |
| `-MAXR` | Équipements EASY : nombre de ressources parcourues par l'autodécouverte (numéros 0 à MAXR−1). | 1000 |
| `-MAXT` | Équipements EASY : nombre de traces parcourues par l'autodécouverte. | 1000 |
| `-NBTR` | Nombre de traces demandées par requête `TP?` pendant l'autodécouverte (0 : valeur de la famille, 10 pour CLIP, 1 pour les autres). | 0 |
| `-SEPAR` | Séparateur des champs des trames : `ESP` pour l'espace (0x20) ; toute autre valeur, ou l'absence du paramètre, donne la tabulation (0x09). | TAB (0x09) |
| `-STIME` | À la connexion (hors appel entrant), met l'équipement à l'heure du PC : `DATE!` et `TIME!` pour DOMINNO ; pour les autres familles, lecture de l'heure (`D?`) puis écriture (`D!`) si l'écart dépasse 60 secondes. Un échec de la mise à l'heure fait échouer la connexion. | sans valeur |
| `-TEQUI` | Obligatoire. Famille de l'équipement : `DOMINNO`, `CLIP`, `EASY` ou `FORCE`, en majuscules. Un équipement REDY se déclare `EASY`. Toute autre valeur, ou l'absence du paramètre, refuse la connexion (« EventConnect::Bad Parameters for Equipment »). | aucune |
| `-USER` | Équipements EASY : nom d'utilisateur ; le code d'accès envoyé devient `<utilisateur>:<mot de passe>`. | chaîne vide |

### 3. Blocs et données

#### Blocs de ressources

**Adresse du bloc** : plage de numéros de ressource `<premier>-<dernier>`, éventuellement précédée d'un préfixe terminé par `_` (par exemple `1-10` ou `Block_1-10`).

**Adresse de la donnée** : numéro de ressource, sans zéro initial (`7` et non `07`). Les suffixes `_min` et `_max` (par exemple `12_min`) donnent l'alarme de seuil bas ou haut de la ressource (BOOL).

**Lecture.**

-   CLIP, EASY, FORCE : une seule requête `ETAT? <premier> <nombre>` pour tout le bloc.
-   DOMINNO : une requête `ETAT? <n>` par ressource du bloc.

Le type de la valeur dépend du code d'état renvoyé par l'équipement :

| Code d'état | Valeur |
|---|---|
| `.` | BOOL 0 |
| `A`, `!`, `P`, `p` | BOOL 1 |
| `-`, `=`, `+` | FLOAT (valeur après `:`, la virgule étant lue comme un point) ; `-` et `+` signalent aussi le dépassement des seuils `_min` et `_max` |
| `c`, `C` | DOUBLE |

Le type de la donnée DevI/O doit correspondre à celui de la ressource : l'interface ne convertit pas la valeur.

**Écriture.** Une écriture sur un bloc de ressources nécessite le paramètre de bloc **`-SINGLEWRITE`** : l'interface envoie alors `ETAT! <n> <valeur>` pour la **première** donnée de type BOOL, LONG, FLOAT ou DOUBLE de l'écriture (un BOOL est écrit `1` ou `0`). L'équipement doit répondre `STATUT 000`.

**Attention** : sans `-SINGLEWRITE`, une écriture sur un bloc de ressources CLIP, EASY ou FORCE n'envoie rien et bloque la file des requêtes de l'équipement jusqu'à la trame suivante. L'autodécouverte place `-SINGLEWRITE` sur les blocs de ressources.

#### Blocs DOMINNO : optimiseur, PID et courbe de chauffe

**Adresse du bloc** : `O_<n>` (optimiseur), `P_<n>` (PID) ou `C_<n>` (courbe de chauffe), où `<n>` est le numéro de la ressource. **Adresse de la donnée** : indice du paramètre.

| Indice | Optimiseur (`O_`) | PID (`P_`) | Courbe de chauffe (`C_`) |
|---|---|---|---|
| 0 | valeur | valeur | valeur |
| 1 | verrou (BOOL) | Kp (FLOAT) | Td1 (FLOAT) |
| 2 | coefficient (FLOAT) | Ki | Td2 |
| 3 | numéro de phase (FLOAT) | Kd | Td3 |
| 4 | temps calculé (FLOAT) | CorP | TdMax |
| 5 | — | CorI | Te1 |
| 6 | — | CorD | Te2 |
| 7 | — | Limi | Te3 |
| 8 | — | Tbou | TdMin |
| 9 | — | wxyz (SHORT) | cassure (BOOL) |

Une adresse de donnée contenant `min` ou `max` donne l'alarme de seuil correspondante.

**Écriture** (sans `-SINGLEWRITE`) : un bloc `P_<n>` ou `C_<n>` est écrit en une seule trame `ETAT!` avec tous ses paramètres, dans l'ordre des données de l'écriture. L'optimiseur ne s'écrit que par les plannings (« Please Use XML Module to Write on OPTMISEUR »).

#### Blocs `IDENT` et `STATUT`

Ces blocs sont mis à jour par l'interface à la connexion (et au maintien de la liaison pour `IDENT`) ; ils ne sont pas lus à la demande.

| Bloc | Adresse de donnée | Type | Contenu |
|---|---|---|---|
| `IDENT` | `IDENTITE_IDENT` | ARRAY | identité de l'équipement |
| `IDENT` | `VERSION_SOFT_IDENT` | ARRAY | version du logiciel |
| `IDENT` | `TYPE_EQT_IDENT` | USHORT | code du type d'équipement |
| `IDENT` | `LIBELLE_EQT_IDENT` | ARRAY | libellé du type d'équipement |
| `STATUT` | `CODE_STATUT` | USHORT | code de la réponse au code d'accès |
| `STATUT` | `CODE_STR_STATUT` | ARRAY | texte de la réponse |
| `STATUT` | `NIVEAU_STATUT` | USHORT | niveau d'accès accordé |
| `STATUT` | `ZONES_STATUT` | ARRAY | zones accessibles |

Le niveau d'accès est seulement publié : l'interface ne limite pas les requêtes en fonction de ce niveau.

#### Règles de type d'accès et statuts

-   Une lecture d'un bloc ou d'une donnée de type Sortie (ou d'un bloc sans adresse) est refusée (« Bad IO Type for input ») ; une écriture d'un bloc ou d'une donnée de type Entrée aussi (« Bad IO Type for output »), avec le statut `DEVIO_ILLEGAL` (7).
-   Une écriture périodique sur une donnée de type Entrée/Sortie n'envoie rien (`DEVIO_NO_BD_REFRESH` (22)).
-   Une plage invalide (dernier numéro inférieur au premier, ou bloc `O_`/`P_`/`C_` hors DOMINNO) donne `DEVIO_BAD_CONFIG` (13).
-   Un échec d'échange (absence de réponse ou erreur de somme de contrôle après tous les essais) termine la lecture avec `DEVIO_MAX_ECHANGES` (16).
-   Une requête sur un équipement non connecté donne `DEVIO_EQUIPMENT_DISCONNECTION` (41).

**Mode Witnet (`-WIT`).** Avec l'ancien adressage Witnet, l'adresse du bloc est libre et les données sont adressées `CODE_ETAT/<n>` ou `ETAT_RESSOURCE/<n>` (valeur), `ALARM_MIN_RESSOURCE/<n>` et `ALARM_MAX_RESSOURCE/<n>` (alarmes) ; le bloc est lu par une seule requête `ETAT?` couvrant la plage des numéros, y compris pour DOMINNO.

#### Arguments des blocs

| Option | Description | Valeur par défaut |
|---|---|---|
| `-SINGLEWRITE` | Écriture des ressources d'un bloc par `ETAT!` : seule la première donnée de type BOOL, LONG, FLOAT ou DOUBLE de la requête est écrite. Nécessaire pour écrire des ressources hors blocs PID et courbe de chauffe DOMINNO (voir « Écriture »). Placé par l'autodécouverte sur les blocs de ressources. Également paramètre commun du serveur (écriture unitaire). | — |

### 4. Historiques

L'interface reconnaît l'historique par son **adresse** :

| Adresse | Contenu | Requêtes |
|---|---|---|
| `Journal` | Journal des événements (enregistrements de type alarme) | `J?` si l'équipement le permet (EASY, CLIP version 30 et plus, CLIP Nano version supérieure à 40), sinon `EVEN?` / `EVEN!` (CLIP, FORCE, DOMINNO avec `-DIR`) |
| `Trace_<n>` | Trace `<n>` (enregistrements de mesures/états) | `T?` (CLIP, EASY), `TRACE?` (FORCE) |
| `Mesure` | Acquisitions DOMINNO | `ACQUIS?` / `ACQUIS!` |
| `J`, `T/<n>`, `TRACE/<n>` | Mêmes historiques en mode `-WIT` | — |

Une autre adresse donne `DEVIO_BAD_CONFIG` (13) (« Bad Historical TRSII Adress ») ; un historique sans lien donne `DEVIO_BAD_PARAMETERS` (11).

**Journal par `J?`.** L'interface lit les événements à partir de la date du dernier événement déjà lu (ou depuis le début), par paquets de 10, jusqu'à la fin du journal, puis envoie l'acquittement `J?/<dernier index>/<-ACKJ>/0/`. Chaque événement est enregistré sur le lien dont l'adresse de donnée est le numéro de la ressource, horodaté par la date de l'événement :

-   donnée BOOL : `A` donne 1, `D` ou `.` donne 0 ;
-   autre type : valeur numérique de l'événement (une durée `HH:MM` ou `HH:MM:SS` est convertie en secondes) ;
-   liens `<n>_min` et `<n>_max` : état de dépassement de seuil.

Un événement dont la ressource n'a pas de lien est ignoré (« Data (…) not found ») mais acquitté.

**Journal par `EVEN?`.** L'interface lit le plus ancien événement non acquitté (`EVEN? <direction>`), l'enregistre, l'acquitte (`EVEN! <direction>`) et recommence jusqu'à la fin. La direction est `-DIR` (ou `X` si `-DIR` vaut 0) ; pour DOMINNO, `-DIR` est obligatoire (« Bad Phone Number for DOMINNO JOURNAL »). Un événement sans lien est acquitté et donc perdu pour DevI/O.

**Attention** : en 17.5, le journal d'un équipement EASY dont le type ou la version ne permettent pas `J?` échoue sans statut.

**Traces.** Seul le **premier lien** de l'historique est utilisé. Les échantillons postérieurs à la dernière lecture sont enregistrés, avec l'état « en marche » de la trace. Pour FORCE, l'année des échantillons est celle du PC.

### 5. Date et heure

La lecture et l'écriture de la date et de l'heure de l'équipement par le serveur DevI/O utilisent `DATE?` / `TIME?` et `DATE!` / `TIME!` ; l'écriture doit recevoir `STATUT 000`. L'entité de datation créée par l'autodécouverte (adresse `Datation`, champs `JOUR`, `MOIS`, `ANNEE`, `HEURE`, `MINUTE`, `SECONDE`) suffit : l'interface n'utilise pas les adresses des champs.

**Attention** : en 17.5, la lecture de la date et de l'heure ne renvoie pas l'heure de l'équipement (heure, minutes et secondes ne sont jamais renseignées), et l'écriture ne tient compte que du résultat de `TIME!`. Pour mettre un équipement à l'heure, utiliser `-STIME`.

### 6. Plannings

Les plannings (programmes horaires) sont lus et écrits par les commandes de fichier du serveur DevI/O (chargement et déchargement) sur un fichier d'**adresse `PLANNING`** ; le **répertoire source** du fichier est le chemin du fichier XML des plannings. Une autre adresse donne `DEVIO_BAD_CONFIG` (« Bad file address »). FORCE ne gère pas les plannings.

**Format du fichier XML** : élément `Plannings` (attribut `Type` = `DOMINNO`, `CLIP` ou `EASY`), contenant des éléments `Planning` (`IDPlanning`, `Name`, `Address`, `OffPeriodValue`, `InPeriodValue`), eux-mêmes composés de `Day` (`IDDay` = jour ou `EveryDay`), `TimePeriod` (`StartHour`, `StartMinute`, `StopHour`, `StopMinute`, `InPeriodValue`) et `ExceptionPeriod` (`StartMonth`, `StartDay`, `StopMonth`, `StopDay`, `Active`).

| Famille | Lecture | Contenu | Écriture |
|---|---|---|---|
| DOMINNO | `ETAT?` et `RESS?` pour chaque ressource listée dans les **paramètres du fichier** : `H<n>` (hebdomadaire), `A<n>` (annuel), `O<n>` (optimiseur), séparés par des espaces (obligatoires, sinon `DEVIO_BAD_PARAMETERS`) | `Address` = `H_<n>`, `A_<n>` ou `O_<n>` ; trois plages par jour ; plage non configurée : 99 ; verrou de l'optimiseur dans `OffPeriodValue` | type et numéro de ressource tirés de `Address` |
| CLIP | `PB?` 1 à 4 (boucles), `PE?` 1 et 2 (exceptions) | `IDPlanning` = numéro de boucle ; exceptions `List1_Except<nn>` et `List2_Except<nn>` ; code 9999 lu comme 99 | `PB!` par boucle, `PE!` 1 et 2 |
| EASY | `eRESSL?` (plannings quotidiens et hebdomadaires) puis `eRESS?` par planning | `IDPlanning` = `Address` = numéro ; `Name` = `Boucle Wit Net <n>` ; `InPeriodValue` = labels `Index.P<k>=<label>` | `eRESS!` par planning (numéro tiré de `Address`, sinon de `Name`) |

**Attention** : en 17.5, l'écriture des plannings CLIP ne conserve qu'une plage par jour et construit les exceptions à partir du premier planning seulement ; en cas d'échec d'un échange, la commande de fichier peut se terminer avec le statut `DEVIO_OK`.

### 7. Autodécouverte et configuration XML

L'autodécouverte d'un équipement connecté est lancée par le serveur DevI/O à la demande de l'outil de configuration XML : voir [AutoConfiguration](../../Exploitation/Autoconfiguration.md). Elle interroge l'équipement (`REF?` pour CLIP et FORCE, `RESS?` et `ETAT?` sur toutes les ressources, `TP?` pour les traces CLIP et EASY) et crée :

-   le paramètre de version de l'équipement ;
-   des blocs de ressources `Block_<premier>-<dernier>` de 10 ressources au plus (entrée/sortie, période 1000 ms, paramètre `-SINGLEWRITE`), et les blocs `O_<n>`, `P_<n>`, `C_<n>` des optimiseurs, PID et courbes DOMINNO ;
-   l'historique `Journal` (paramètre `-ALARMS`) avec un lien par ressource, plus les liens `<n>_min` et `<n>_max` des valeurs numériques ;
-   les historiques `Trace_<n>` (CLIP, EASY : traces renvoyées par l'équipement ; FORCE : `Trace_1` à `Trace_26`), et `Mesure` pour DOMINNO ;
-   le fichier `Planning` (adresse `PLANNING`) pour CLIP et EASY, et pour DOMINNO s'il possède des ressources de planning ;
-   l'entité de datation `Datation`.

Ressources parcourues : DOMINNO 0 à 255, CLIP 0 à 254 (0 à 39 pour CLIP Nano), FORCE 0 à 127, EASY 0 à `-MAXR` − 1 (999 par défaut). Avec `-IHDC`, les données d'historique sont placées dans des blocs `Block_J`, `Block_T` et `Block_M` ; avec `-DESC`, les descriptions reprennent celles des ressources.

**Attention** : en 17.5, la dernière ressource de la plage et la dernière trace ne sont pas découvertes, et les liens d'historique des optimiseurs, PID et courbes désignent une donnée qui n'existe pas dans leur bloc.

## Détails techniques

### Format des trames

Trame émise : `<requête><séparateur><champs…><somme de contrôle ou espace><fin de trame>`.

| Élément | Valeur |
|---|---|
| Séparateur | tabulation (0x09), ou espace (0x20) avec `-SEPAR ESP` |
| Fin de trame émise | ETX (0x03), ou CR (0x0D) avec `-FINTRAME` différent de `ETX` |
| Fin de trame attendue | ETX, ou CR LF (0x0D 0x0A) avec `-FINTRAME` différent de `ETX` |
| Somme de contrôle | avec `-CHECKSUM` et le séparateur tabulation |

**Calcul de la somme de contrôle** : somme des codes des caractères de la trame (hors fin de trame), puis `64 − (somme modulo 64) + 64` ; une valeur de 128 devient 64. Le résultat est un caractère de 0x40 à 0x7F.

**Réception.** La réponse est recadrée sur `<requête>=` (ou sur `STATUT`) et sa somme de contrôle est **toujours** vérifiée. Une erreur (« Erreur CheckSum ») ou une réponse inattendue provoque un nouvel essai. Une réponse `STATUT` 000, 001 ou 133 termine une lecture avec succès ; une écriture n'aboutit qu'avec `STATUT 000`.

### Statuts renvoyés

| Statut | Cas |
|---|---|
| `DEVIO_OK` (0) | Opération réussie |
| `DEVIO_NO_OK` (1) | Échec d'échange lors d'une lecture d'historique |
| `DEVIO_NOT_SUPPORTED` (5) | Requête non traitée par l'interface |
| `DEVIO_ILLEGAL` (7) | Type d'accès incompatible |
| `DEVIO_BAD_PARAMETERS` (11) | Historique sans lien, fichier DOMINNO sans paramètres |
| `DEVIO_BAD_CONFIG` (13) | Adresse de bloc, d'historique ou de fichier invalide |
| `DEVIO_MAX_ECHANGES` (16) | Échec d'échange (lecture, autodécouverte) |
| `DEVIO_NO_BD_REFRESH` (22) | Écriture périodique d'une donnée Entrée/Sortie |
| `DEVIO_EQUIPMENT_DISCONNECTION` (41) / `DEVIO_EQUIPMENT_CONNECTION` (42) | Résultat d'une connexion, équipement non connecté |

## FAQ et dépannage

### Problèmes courants

**La connexion échoue avec le message `Incorrect Address <adresse>, Should be <identité>`.**
L'adresse de l'équipement doit être exactement son identité TRSII (affichée dans le message).

**La connexion échoue avec « EventConnect::Bad Parameters for Equipment ».**
`-TEQUI` est absent ou n'est pas l'une des valeurs `DOMINNO`, `CLIP`, `EASY`, `FORCE` (en majuscules).

**La connexion échoue après l'envoi du code d'accès (« Ending sending Acces Code with error »).**
Le code d'accès est refusé : vérifier le champ mot de passe de l'équipement (et `-USER` pour EASY).

**Les réponses sont rejetées (« Erreur CheckSum »).**
La somme de contrôle est vérifiée sur toutes les réponses : vérifier que l'équipement envoie une somme de contrôle et la fin de trame attendue (`-FINTRAME`).

**La connexion échoue avec `-STIME`.**
La mise à l'heure a échoué (réponse différente de `STATUT 000`) : vérifier les droits du code d'accès, ou retirer `-STIME`.

**Une écriture ne fait rien et les lectures suivantes de l'équipement sont bloquées.**
Ajouter `-SINGLEWRITE` aux paramètres du bloc de ressources.

**L'interface s'arrête pendant le fonctionnement.**
Une requête non supportée, ou une demande de connexion portant sur plusieurs équipements, arrête l'interface en 17.5.

### Diagnostic

Les messages de trace sont affichés lorsque la case « Trace (Écran) » de l'interface est cochée. L'argument `-LOG` les enregistre en outre dans un fichier `<nom de l'interface>_<horodatage>_log<NNNN>.txt` du répertoire `log` de DevI/O.

| Message | Signification |
|---|---|
| `sendTrame (usError = <n>): <trame>` | Trame envoyée (caractères de contrôle affichés `<xx>` en hexadécimal) |
| `Channel Data for Equipment(<...>): <trame>` | Trame reçue |
| `EventChannel::process: Erreur CheckSum` | Réponse rejetée : somme de contrôle fausse ou réponse inattendue |
| `processEvent - TimerEquipment-Retry` / `processEvent - Retry` | Absence de réponse / nouvel essai |
| `EventConnect::Bad Parameters for Equipment(<...>)` | `-TEQUI` absent ou invalide |
| `Incorrect Address <...>, Should be <...>` | Identité différente de l'adresse |
| `Incorrect Password` | Échec d'envoi du code d'accès |
| `password Error` | Mot de passe de l'équipement illisible |
| `<...> is onclock` | Heure de l'équipement déjà correcte (`-STIME`) |
| `already connected` / `already disconnected` | Demande redondante |
| `Equipment(<...>) not connected` | Requête pour un équipement non connecté |
| `Bad IO Type for input` / `Bad IO Type for output` | Type d'accès incompatible |
| `ReadData::Bad Config` | Ressource de planning dans un bloc de ressources |
| `WriteData::Bad Config BlocAdress…` | Adresse de bloc non écrivable sans `-SINGLEWRITE` |
| `Please Use XML Module to Write on OPTMISEUR` | Écriture d'un optimiseur refusée |
| `Bad Historical TRSII Adress` / `Bad Historical WIT Adress` | Adresse d'historique non reconnue |
| `Bad Phone Number for DOMINNO JOURNAL` | `-DIR` à 0 pour le journal DOMINNO |
| `Data (<...>) not found` | Événement sans lien dans l'historique |
| `Bad file address` | Fichier d'adresse différente de `PLANNING` |
| `Can't read file <...>` / `Can't write file <...>` | Fichier de plannings inaccessible |
| `Unexpected event for Equipment` | Affiché à chaque échéance du maintien de liaison ; sans conséquence |
| `Equipment(<...>) : Beginning / Ending <action> with success / with error` | Suivi des actions |

## Annexes et références utiles

**Options sans effet en 17.5** : `-FASTC` (connexion rapide), `-PWD` (proposé par DevI/O Studio, non lu).

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Interface canal DevIOICSocket](../IC/DEVIOICSocket.md)
-   [AutoConfiguration](../../Exploitation/Autoconfiguration.md)
