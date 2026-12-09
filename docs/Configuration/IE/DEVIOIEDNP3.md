---
module: DNP3
version: '1.0'
executable: DevIOIEDNP3.exe
kit: setup_DevIOIEDNP3
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options et comportement vérifiés sur DevI/O 17.5
    version: '1.0'
---

# DevIOIEDNP3

## Introduction

L'interface d'échanges **DevIOIEDNP3** est un **maître DNP3** : elle interroge et commande des stations esclaves (outstations) DNP3 sur **TCP/IP**, **UDP** ou **TCP avec TLS**. Elle s'appuie sur la pile DNP3 de Triangle MicroWorks, livrée avec le kit, et ouvre elle-même ses connexions réseau, sans interface canal DevI/O.

**Fonctions supportées :**

| Fonction | Disponibilité |
|---|---|
| Lecture des entrées et sorties (binaires, doubles, compteurs, analogiques, chaînes) | oui |
| Commandes binaires (CROB) et analogiques, chaînes | oui |
| Interrogation périodique d'intégrité | avec `-PR` |
| Enregistrement des événements DNP3 en historique | oui |
| Autodécouverte des points | oui |
| Réception de messages non sollicités | option du fichier de configuration (indiquée « not available » dans le modèle) |
| Secure Authentication v5 | option du fichier de configuration |
| TLS | adresse d'appel `-TLS` |
| Liaison série | non |
| Indicateurs de qualité DNP3 | non (non transmis à DevI/O) |

**Prérequis :**

-   Le kit `setup_DevIOIEDNP3` installe `DevIOIEDNP3.exe`, la bibliothèque `winiotarg.dll` et le modèle de fichier de configuration `Model_DNP3.ini` dans le répertoire Bin de DevI/O.
-   Un **fichier de configuration** DNP3 (voir « Fichier de configuration ») : sans lui, l'interface ne démarre pas.

### Principe de fonctionnement

**Sessions.** Chaque équipement correspond à une session DNP3 maître, ouverte sur son propre canal réseau. La session est ouverte à la connexion de l'équipement (ou au démarrage avec `-OS`) et, sans `-CS`, reste ouverte après la déconnexion.

**Remontée des valeurs.** Une requête de lecture DevI/O ne renvoie pas directement les valeurs : elle déclenche une interrogation de l'équipement (ou, avec `-PR`, inscrit les données pour l'interrogation périodique). Les valeurs reçues de l'équipement sont ensuite transmises à DevI/O lorsqu'elles changent, toutes les `-PP` millisecondes.

**Commandes.** Les écritures sont envoyées sous forme de commandes DNP3 (CROB, sortie analogique, chaîne). L'interface répond à DevI/O dès l'envoi, sans attendre la réponse de l'équipement.

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (connexion automatique, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Déclaration de l'interface d'échanges

**Étapes :**

1.  Préparer le fichier de configuration à partir de `Model_DNP3.ini` (voir ci-dessous).
2.  Ouvrir le projet avec **DevI/O Studio** et le basculer en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIEDNP3.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIEDNP3.exe`.
-   **Argument(s)** : arguments du tableau ci-dessous (par exemple `-PR -IPI 10000 -CF C:\DevIO\dnp3.ini`). Aucun n'est obligatoire.
-   **Trace (Écran)** : affiche les messages de trace de l'interface.

**Remarque** : DevI/O Studio propose aussi `-EQS` et `-SINGLEWRITE` ; ce sont des paramètres communs, traités par le serveur DevI/O. `-EQS` est nécessaire à `-OS`.

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-CF` | Chemin du fichier de configuration DNP3 (voir « Fichier de configuration »). Par défaut, fichier `<nom interne de l'interface>.ini` du répertoire de la base DevI/O. En paramètre d'équipement, fichier propre à l'équipement, relu à chaque connexion. Également accepté au niveau : Équipement. | `<base>\<nom interne>.ini` |
| `-CS` | À la déconnexion d'un équipement, ferme sa session et son canal DNP3. Sans `-CS`, ils restent ouverts et sont réutilisés à la connexion suivante. | sans valeur |
| `-DBQ` | Taille maximale de la file des valeurs reçues en attente de traitement. | 10000 |
| `-EP` | Période, en millisecondes, de la boucle qui déclenche l'interrogation d'intégrité (`-PR`) et le changement de clé de Secure Authentication. | 1000 |
| `-FD` | Autodécouverte : crée un bloc par type d'objet (`BI`, `DBI`, `BO`, `BC`, `FC`, `AI`, `FAI`, `AO`, `STR`) au lieu du bloc `STATIC`, sans historique. | sans valeur |
| `-FDO` | Autodécouverte : crée en plus les blocs de commande `CROB` et `AOB` ; les sorties `BO` et `AO` sont alors créées en Entrée. | sans valeur |
| `-IHDC` | Les valeurs reçues comme événements DNP3 sont rattachées au bloc `EVENT` au lieu du bloc `STATIC` ; l'autodécouverte crée ce bloc `EVENT` et y fait pointer l'historique `HISTO`. | sans valeur |
| `-IPI` | Avec `-PR` : intervalle, en millisecondes, entre deux interrogations d'intégrité (classes 0, 1, 2 et 3) de chaque équipement connecté. Il est testé toutes les `-EP` millisecondes. | 2000 |
| `-LM` | Masque des couleurs de messages affichées et journalisées : bit 0 rouge, bit 1 bleu, bit 2 vert, bit 3 jaune, bit 4 magenta, bit 5 cyan, bit 6 noir, bit 7 blanc (255 : tous les messages). Les erreurs sont en rouge. | 255 |
| `-LOG` | Enregistre les messages de trace de l'interface (et les traces DNP3 de `-VERBOSE`) dans un fichier journal `<nom de l'interface>_<horodatage>_log<NNNN>.txt` du répertoire `log` de DevI/O ; un nouveau fichier est ouvert tous les 65 535 messages. | sans valeur |
| `-LSP` | Période, en millisecondes, d'envoi d'une demande d'état de la liaison DNP3 lorsqu'aucune trame n'est reçue ; la connexion TCP est coupée puis rétablie si l'équipement ne répond pas (0 : désactivé). | 30000 |
| `-NF` | Autodécouverte : les données sont créées sans famille d'événements (par défaut : famille « toujours »). | sans valeur |
| `-OS` | Au démarrage de l'interface, ouvre la session DNP3 de chaque équipement, avec la configuration de l'interface. Nécessite l'argument d'interface `-EQS` (paramètre commun), qui transmet la liste des équipements. | sans valeur |
| `-PP` | Période, en millisecondes, de transmission à DevI/O des valeurs reçues de l'équipement. | 45 |
| `-PR` | Interrogation périodique d'intégrité (toutes les `-IPI` millisecondes) : les lectures DevI/O inscrivent les données, qui sont ensuite mises à jour lorsqu'elles changent. Voir « Lecture ». | sans valeur |
| `-QUAL16BIT` | Les commandes (CROB et sorties analogiques) désignent le point par un index sur 16 bits (qualificatif 0x28) au lieu de 8 bits (0x17). En paramètre de bloc, ne s'applique qu'aux écritures de ce bloc. Également accepté au niveau : Bloc. | sans valeur |
| `-RT` | Délai d'attente, en millisecondes, de la réponse de l'équipement à une requête DNP3. | 9000 |
| `-TM` | Niveau des traces DNP3 de `-VERBOSE` : 1 = erreurs seulement ; 2 = erreurs et messages de la couche de communication ; 3 et plus = toutes les traces. | 1 |
| `-VERBOSE` | Affiche les traces de la pile DNP3, filtrées par `-TM`. | sans valeur |

#### Fichier de configuration

Le fichier de configuration est lu à chaque démarrage de l'interface. Par défaut, il s'agit du fichier `<nom interne>.ini` du répertoire de la base DevI/O, le nom interne étant le nom du serveur DevI/O suivi du nom de l'interface ; `-CF` désigne un autre fichier. S'il ne peut pas être ouvert (« readConfigurationFile: Cannot open DNP3 configuration file … »), l'interface s'arrête.

**Format** : une clé par ligne, sous la forme `CLE:valeur`, sans section ; une ligne commençant par `;` est un commentaire. Le fichier doit se terminer par un saut de ligne, faute de quoi la dernière ligne est ignorée.

| Clé | Effet |
|---|---|
| `TCP_DUAL_END_POINT_ENABLED` | 1 : mode « Dual End Point » (l'interface écoute et se connecte) |
| `TCP_IP_PORT_LISTNER` | Port d'écoute en mode Dual End Point |
| `TCP_LOCAL_UDP_PORT` | Port UDP local (liaison UDP) |
| `TCP_ENABLED_UNSOL` | 1 : active les messages non sollicités des classes 1, 2 et 3 sur chaque session |
| `SA_ENABLED` | 1 : active Secure Authentication v5 |
| `SA_USER_NAME`, `SA_USER_ROLE`, `SA_USER_NUMBER` | Utilisateur SA ; rôle `SINGLEUSER`, `RBACMNT`, `SECAUD`, `SECADM`, `INSTALLER`, `ENGINEER`, `OPERATOR` ou `VIEWER` |
| `SA_NO_USER_AT_STARTUP` | 1 : session SA ouverte sans utilisateur |
| `SA_UPDATE_KEY_INTERVAL` | Période, en millisecondes, du changement de clé d'utilisateur (à renseigner : pas de valeur par défaut) |
| `SA_UPDATE_KEY_CHANGE_SYM` | 1 (par défaut) : changement de clé symétrique ; 0 : asymétrique |
| `SA_USER_UPDATE_KEY` | Clé d'utilisateur, en hexadécimal |
| `SA_KEY_CHANGE_METHOD` | Méthode : `SYMAES128_SHA1`, `SYMAES256_SHA256`, `SYMAES256_GMAC` (symétriques) ; `RSA1024_SHA1`, `RSA2048_SHA256`, `RSA3072_SHA256`, `RSA1024_RSA_SHA1`, `RSA2048_RSA_SHA256`, `RSA3072_RSA_SHA256` (asymétriques) |
| `SA_AUTH_CERT` | Clé d'autorité (changement symétrique), en hexadécimal |
| `SA_OUT_PUB_KEY`, `SA_AUTH_PRIVATE_KEY`, `SA_PUB_CERT`, `SA_PRIVATE_KEY` | Chemins des clés et certificats (changement asymétrique) |
| `SA_AUTH_PASSWORD`, `SA_PASSWORD` | Mots de passe des clés privées, chiffrés |
| `TLS_AUTH_CERT`, `TLS_CRL`, `TLS_COMMON_NAME`, `TLS_PUB_CERT`, `TLS_PRIVATE_KEY` | Certificat d'autorité, liste de révocation, nom commun, certificat et clé privée TLS |
| `TLS_PASSWORD` | Mot de passe de la clé privée TLS, chiffré |
| `TLS_CERT_TYPE` | `RSA` (par défaut) ou `DSA` |
| `TLS_RENEGOTIATION` | Période de renégociation TLS, en secondes |
| `TLS_HANDSHAKE_TIMOUT` | Délai de la négociation TLS, en millisecondes (2000 par défaut) |
| `TLS_DEPHT` | Profondeur de vérification des certificats (1 par défaut) |

Les clés sont recherchées telles qu'écrites ci-dessus (y compris `LISTNER`, `TIMOUT` et `DEPHT`).

**Attention** : en 17.5, les clés `TLS_RENEGOTIATION_COUNT` et `TLS_RENEGOTIATION_TIMOUT` ne sont pas prises en compte et remettent `TLS_RENEGOTIATION` à 0 : ne pas les utiliser. Les ports `TCP_IP_PORT_LISTNER` et `TCP_LOCAL_UDP_PORT` doivent être renseignés.

### 2. Déclaration des équipements

**Propriétés de l'équipement :**

-   **Adresse** : `<adresse maître>/<adresse esclave>[/<suffixe>]`, par exemple `3/4`. La première valeur est l'adresse DNP3 de DevI/O (maître), la seconde celle de la station. Le suffixe facultatif (lettres et chiffres) distingue deux équipements de mêmes adresses DNP3.
-   **Adresse d'appel** : `-<protocole> S <adresse IP> <port>`, par exemple `-TCP S 192.168.1.10 20000`. Protocole `TCP`, `UDP` ou `TLS` (TCP avec TLS) ; toute autre valeur donne TCP. En mode Dual End Point, le port est celui de la station.
-   **Attente réponse** : délai d'attente du passage en ligne de la session à la connexion, en millisecondes.
-   **Paramètres** : `-CF <fichier>` pour un fichier de configuration propre à l'équipement (voir ci-dessous).

**Connexion d'un équipement :**

1.  avec `-CF`, lecture du fichier de configuration de l'équipement (« Equipment(…): Loading configuration from file … ») ; s'il est introuvable, la connexion échoue (« Equipment Parameters Error for Equipment(…) ») ;
2.  ouverture du canal et de la session DNP3 ; si une session est déjà ouverte pour cette adresse (`-OS`, ou déconnexion sans `-CS`), elle est réutilisée telle quelle ;
3.  attente du passage en ligne de la session pendant le délai **Attente réponse** ; à défaut, la session et le canal sont fermés et la connexion échoue.

En mode Dual End Point, la connexion est acceptée dès l'ouverture de la session.

**Déconnexion.** L'équipement est déclaré déconnecté ; sa session n'est fermée qu'avec `-CS`. Si la session passe hors ligne (perte de la liaison), l'interface signale la déconnexion au serveur DevI/O.

**Messages non sollicités.** Avec `TCP_ENABLED_UNSOL:1`, la réception d'un message non sollicité d'une station connue mais non connectée provoque une demande de connexion de l'équipement au serveur DevI/O.

**Remarque** : la session est identifiée par l'adresse de l'équipement seule ; deux équipements de mêmes adresses DNP3 sur des stations différentes doivent avoir des suffixes différents.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-CF` | Chemin du fichier de configuration DNP3 (voir « Fichier de configuration »). Par défaut, fichier `<nom interne de l'interface>.ini` du répertoire de la base DevI/O. En paramètre d'équipement, fichier propre à l'équipement, relu à chaque connexion. Également accepté au niveau : Interface. | `<base>\<nom interne>.ini` |

### 3. Blocs et données

#### Adresses des données

**Adresse de la donnée** : `<préfixe>[<index>]`, par exemple `AI[0]` ou `BO[12]`, l'index étant le numéro du point DNP3 (0 à 65535). Le préfixe est en majuscules. L'adresse du bloc est libre.

| Préfixe | Objet DNP3 (groupe) | Type DevI/O transmis | Écriture |
|---|---|---|---|
| `BI` | Binary Input (1) | BOOL | — |
| `DBI` | Double Bit Input (3) | BYTE (0 intermédiaire, 1 OFF, 2 ON, 3 indéterminé) | — |
| `BO` | Binary Output Status (10) | BOOL | commande CROB (groupe 12) |
| `BOS` | Binary Output Status (10), même point que `BO` | BOOL | commande CROB |
| `CROB` | Control Relay Output Block (12) | — (écriture seule) | commande CROB |
| `BC` | Binary Counter (20) | ULONG | — |
| `FC` | Frozen Counter (21) | ULONG | — |
| `AI` | Analog Input (30) | DOUBLE | — |
| `FAI` | Frozen Analog Input (31) | DOUBLE | — |
| `AO` | Analog Output Status (40) | FLOAT | sortie analogique (groupe 41) |
| `AOB` | Analog Output Block (41) | — (écriture seule) | sortie analogique |
| `STR` | Octet String (110) | STRING | chaîne |
| `ESTR` | Extended Octet String (114) | STRING | — |

Un point DNP3 ne peut être associé qu'à une seule donnée par équipement (« registerData … already registered ») : `BO[n]` et `BOS[n]` désignent le même point.

#### Lecture

**Sans `-PR`.** Une lecture envoie une interrogation de classe 0 à l'équipement, attend une seconde et répond à DevI/O avec le statut `DEVIO_NO_BD_REFRESH` (22). Les valeurs reçues qui ont changé sont transmises à DevI/O séparément, avec le bloc `STATIC`, l'adresse `<préfixe>[<index>]` et le type du tableau ci-dessus. L'autodécouverte crée les blocs et données correspondants.

**Avec `-PR`.** Une lecture inscrit les données du bloc et répond `DEVIO_NO_BD_REFRESH` (22). L'interface interroge ensuite chaque équipement connecté toutes les `-IPI` millisecondes (classes 0, 1, 2 et 3) et transmet, par bloc, les données inscrites dont la valeur a changé, converties dans le type de la donnée DevI/O.

**Horodatage.** Les valeurs sont horodatées par l'heure fournie par l'équipement, interprétée comme heure locale ; à défaut, par l'heure du PC.

**Qualité.** Les indicateurs de qualité DNP3 (en ligne, forcé, etc.) ne sont pas transmis : l'état d'une donnée est `DEVIO_OK` si la valeur a pu être convertie, `DEVIO_BAD_CONFIG` (13) sinon.

#### Écriture et commandes

**Commande binaire** (`BO`, `BOS`, `CROB`, donnée BOOL) : le code de commande CROB est composé à partir des paramètres de la donnée.

| Élément | Paramètre | Code |
|---|---|---|
| Type d'opération | `-LON`, sinon `-LOFF`, sinon `-PON`, sinon `-POFF` | 0x03, 0x04, 0x01, 0x02 ; sans paramètre : 0x00 |
| Clear | `-CLR` | + 0x20 |
| Trip / Close | `-TRIP`, sinon `-CLOSE`, sinon `-NULL` | + 0x80, + 0x40, + 0 ; sans paramètre : 0 écrit donne + 0x80 (Trip), 1 donne + 0x40 (Close) |

Exemples : sans paramètre, l'écriture de 1 envoie 0x40 ; `-LON -CLOSE` envoie 0x43. Les durées d'impulsion valent 0.

**Sortie analogique** (`AO`, `AOB`) : la variation envoyée dépend du type de la donnée.

| Type DevI/O | Variation |
|---|---|
| CHAR, UCHAR, SHORT, USHORT | 2 (16 bits) |
| LONG, ULONG | 1 (32 bits) |
| DOUBLE | 4 (double précision) |

**Attention** : en 17.5, une donnée FLOAT est envoyée en variation 4 avec une valeur erronée, et un type non listé envoie une valeur indéterminée : utiliser DOUBLE ou un type entier.

**Mode d'envoi** (paramètre de la donnée) : `-OP` (OPERATE), sinon `-DOP` (DIRECT OPERATE, par défaut), sinon `-DON` (DIRECT OPERATE NO ACK), sinon `-SL` (SELECT puis OPERATE). L'index du point est codé sur 8 bits, ou sur 16 bits avec `-QUAL16BIT`.

**Chaîne** (`STR`, donnée STRING) : écrite telle quelle.

L'écriture est déclarée réussie (`DEVIO_OK`) dès l'envoi de la commande, sans contrôle de la réponse de l'équipement. Une adresse non inscriptible, un type incompatible ou une session hors ligne donnent `DEVIO_NO_BD_REFRESH` (22) et le message « Failed to write data ».

#### Règles de type d'accès et statuts

-   Une lecture d'une donnée de type Sortie, ou une écriture d'une donnée de type Entrée, est refusée (« Bad IO Type for input » ou « Bad IO Type for output »), avec le statut `DEVIO_ILLEGAL` (7).
-   Une écriture périodique d'une donnée Entrée/Sortie n'envoie rien (`DEVIO_NO_BD_REFRESH` (22)).
-   Une requête sur un équipement non connecté, ou dont la session est hors ligne, donne `DEVIO_EQUIPMENT_DISCONNECTION` (41).

#### Arguments des blocs

| Option | Description | Valeur par défaut |
|---|---|---|
| `-QUAL16BIT` | Les commandes (CROB et sorties analogiques) désignent le point par un index sur 16 bits (qualificatif 0x28) au lieu de 8 bits (0x17). En paramètre de bloc, ne s'applique qu'aux écritures de ce bloc. Également accepté au niveau : Interface. | sans valeur |

#### Paramètres des données

| Option | Description | Valeur par défaut |
|---|---|---|
| `-CLOSE` | Commande CROB : « Close » (0x40), quelle que soit la valeur écrite. | sans valeur |
| `-CLR` | Commande CROB : ajoute l'indicateur « Clear » (0x20). | sans valeur |
| `-DON` | Commande envoyée par la fonction DIRECT OPERATE NO ACK (0x06). | sans valeur |
| `-DOP` | Commande envoyée par la fonction DIRECT OPERATE (0x05). C'est le mode par défaut. | sans valeur |
| `-LOFF` | Commande CROB : type d'opération « Latch Off » (0x04). | sans valeur |
| `-LON` | Commande CROB : type d'opération « Latch On » (0x03). | sans valeur |
| `-NULL` | Commande CROB : ni « Trip » ni « Close », quelle que soit la valeur écrite. | sans valeur |
| `-OP` | Commande (CROB ou sortie analogique) envoyée par la fonction OPERATE (0x04). | sans valeur |
| `-POFF` | Commande CROB : type d'opération « Pulse Off » (0x02). | sans valeur |
| `-PON` | Commande CROB : type d'opération « Pulse On » (0x01). | sans valeur |
| `-SL` | Commande en deux temps : SELECT (0x03) puis, si la sélection réussit, OPERATE. | sans valeur |
| `-TRIP` | Commande CROB : « Trip » (0x80), quelle que soit la valeur écrite. | sans valeur |

### 4. Historiques

Les valeurs reçues comme **événements** DNP3 (classes 1, 2 et 3) sont enregistrées dans l'historique d'adresse **`HISTO`**, rattachées au bloc `STATIC` (ou `EVENT` avec `-IHDC`) et à l'adresse `<préfixe>[<index>]`, avec l'heure de l'événement. L'autodécouverte crée cet historique avec un lien par donnée.

Une requête de lecture d'historique DevI/O envoie une interrogation des classes 1, 2 et 3 (sauf avec `-PR`, où l'interrogation est périodique) et répond `DEVIO_NO_DATA` (9) : les enregistrements arrivent séparément, au fil des événements reçus.

### 5. Autodécouverte et configuration XML

L'autodécouverte d'un équipement connecté est lancée par le serveur DevI/O à la demande de l'outil de configuration XML : voir [AutoConfiguration](../../Exploitation/Autoconfiguration.md). L'interface envoie une interrogation d'intégrité, attend les réponses (une seconde par essai, au plus le **Nombre d'essais** de l'interface) et crée, pour chaque point reçu, une donnée `<préfixe>[<index>]` de description `<préfixe>_<index>` :

| Option | Blocs créés |
|---|---|
| sans option | `STATIC` (Entrée/Sortie, période 1000 ms, paramètre `-SINGLEWRITE`) contenant tous les points ; historique `HISTO` |
| `-IHDC` | en plus, bloc `EVENT` (Entrée) pour les données d'historique, cible de l'historique `HISTO` |
| `-FD` | un bloc par préfixe (`BI`, `DBI`, `BO`, `BC`, `FC`, `AI`, `FAI`, `AO`, `STR`), période 1000 ms, sans historique |
| `-FDO` | en plus, blocs de commande `CROB` et `AOB` (Entrée/Sortie, `-SINGLEWRITE`) ; `BO` et `AO` sont alors en Entrée |

Les entrées sont créées en Entrée, les sorties `BO`, `AO` et les chaînes `STR` en Entrée/Sortie.

**Attention** : en 17.5, les sorties analogiques `AO` découvertes portent les numéros des entrées analogiques, et une station qui n'a que des entrées binaires n'est pas découverte (`DEVIO_NO_DATA`). Vérifier les données créées.

## Détails techniques

### Statuts renvoyés

| Statut | Cas |
|---|---|
| `DEVIO_OK` (0) | Écriture envoyée, autodécouverte réussie, valeur transmise |
| `DEVIO_NO_OK` (1) | Échec de l'interrogation d'historique |
| `DEVIO_NOT_SUPPORTED` (5) | Requête non traitée (arrêt de l'interface) |
| `DEVIO_ILLEGAL` (7) | Type d'accès incompatible, écriture sans donnée |
| `DEVIO_NO_DATA` (9) | Lecture d'historique ; autodécouverte sans point |
| `DEVIO_BAD_CONFIG` (13) | Valeur non convertible ; requête sans donnée ou sans équipement (arrêt de l'interface) |
| `DEVIO_NO_BD_REFRESH` (22) | Réponse à une lecture ; écriture refusée |
| `DEVIO_EQUIPMENT_DISCONNECTION` (41) / `DEVIO_EQUIPMENT_CONNECTION` (42) | Résultat d'une connexion, session hors ligne |

### Temporisations

| Temporisation | Valeur |
|---|---|
| Réponse à une requête DNP3 | `-RT` (9000 ms) |
| État de la liaison | `-LSP` (30 000 ms) |
| Interrogation d'intégrité | `-IPI` (2000 ms), testée toutes les `-EP` (1000 ms), avec `-PR` |
| Transmission des valeurs reçues | `-PP` (45 ms) |
| Attente après une interrogation à la demande | 1000 ms |
| Passage en ligne à la connexion | **Attente réponse** de l'équipement |

## FAQ et dépannage

### Problèmes courants

**L'interface s'arrête au démarrage (« Cannot open DNP3 configuration file … »).**
Créer le fichier de configuration à partir de `Model_DNP3.ini`, sous le nom indiqué dans le message, ou le désigner par `-CF`.

**La connexion échoue (« Error in equipment address format »).**
L'adresse doit être `<adresse maître>/<adresse esclave>` (par exemple `3/4`) et l'adresse d'appel `-TCP S <IP> <port>`.

**Les données restent sans valeur.**
Une lecture ne renvoie pas de valeur : les valeurs arrivent lorsqu'elles changent. Sans `-PR`, elles sont transmises au bloc `STATIC` (ou `EVENT`), à l'adresse `<préfixe>[<index>]` : utiliser les blocs et adresses créés par l'autodécouverte, ou ajouter `-PR`.

**Une commande est « réussie » mais la sortie ne change pas.**
L'interface n'attend pas la réponse de la station : vérifier le code de commande (`-LON`, `-PON`…), le mode (`-SL`, `-OP`…) et, avec `-VERBOSE -TM 3`, la réponse de l'équipement.

**Deux équipements partagent la même session.**
Ajouter un suffixe différent à leurs adresses (`3/4/A`, `3/4/B`).

**L'interface s'arrête pendant le fonctionnement.**
Une requête non traitée, ou une demande de connexion sans équipement, arrête l'interface en 17.5.

### Diagnostic

Les messages de trace sont affichés lorsque la case « Trace (Écran) » de l'interface est cochée ; `-VERBOSE` y ajoute les traces de la pile DNP3 (niveau `-TM`), `-LM` filtre les messages par couleur et `-LOG` les enregistre dans un fichier `<nom de l'interface>_<horodatage>_log<NNNN>.txt` du répertoire `log` de DevI/O.

| Message | Signification |
|---|---|
| `Loading configuration from file <...>` | Lecture du fichier de configuration |
| `readConfigurationFile: Cannot open DNP3 configuration file <...>` | Fichier de configuration introuvable |
| `Error in equipment address format` | Adresse d'équipement invalide |
| `Open DNP3 channel ...` / `Failed to open DNP3 channel` / `Failed to open DNP3 session` | Ouverture du canal et de la session |
| `DNP3 session, successfully listening on port <n>` | Mode Dual End Point à l'écoute |
| `DNP3 Session already opened` / `DNP3 Session OFFLINE/ERROR` | Session existante réutilisée, ou hors ligne |
| `DNP3 session statCallback ONLINE` / `... OFFLINE` | Passage en ligne ou hors ligne de la session |
| `Equipment Parameters Error for Equipment(<...>)` | Fichier `-CF` de l'équipement introuvable |
| `Equipment(<...>) not connected` / `Equipment(<...>) disconnected` | Requête pour un équipement non connecté |
| `Equipment(<...>): Bad IO Type for input` / `... for output` | Type d'accès incompatible |
| `registerData Equipment(<...>): [<...>][<...>] already registered` | Point déjà associé à une autre donnée |
| `Equipment(<...>): Failed to write data(<...>)` | Écriture refusée |
| `Equipment(<...>): discovery Processing ........` | Autodécouverte en cours |
| `Equipment(<...>): no binaryInputs(BI) data found in data base` | Aucun point de ce type découvert |
| `Unexpected event for Equipment(<...>)` | Retour en ligne d'une session sans action en cours |
| `Equipment(<...>) : Beginning / Ending <action> with success / with error` | Suivi des actions |

## Annexes et références utiles

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [AutoConfiguration](../../Exploitation/Autoconfiguration.md)
