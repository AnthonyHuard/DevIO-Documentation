---
module: BACnet
version: '2.0'
executable: DevIOIEBACnet.exe
kit: setup_DevIOIEBACnet
famille: à valider
revisions:
  - date: 2024-03
    auteur: TECHNILOG
    modification: Mise à jour majeure du document
    version: '1.0'
  - date: 2024-05
    auteur: TECHNILOG
    modification: Mise à jour paramétrage Bacnet/SC
    version: '1.1'
  - date: 2024-07
    auteur: TECHNILOG
    modification: Connexion Bacnet/SC au démarrage
    version: '1.2'
  - date: 2024-12
    auteur: TECHNILOG
    modification: Mise à jour paramétrage Bacnet/SC
    version: '1.3'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Ajout des arguments manquants et des options -BNM, -NOWSD, -PRIO et -RSDP
    version: '1.4'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Ajout de l'option -HFD (filtrage de l'enregistrement d'historique déjà remonté)
    version: '1.5'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options vérifiées sur DevI/O 17.5
    version: '2.0'
---

# DevIOIEBACnet

## Introduction

L'interface **DevIOIEBACnet** implémente le protocole **BACnet** (Building Automation and Control networks), standard ISO 16484-5 dédié à l'automatisation des bâtiments. Elle permet à DevI/O de dialoguer avec les équipements de gestion technique (CVC, éclairage, sécurité, etc.) de différents fabricants.

Deux couches liaison sont prises en charge :

-   **BACnet/IP**, sur UDP (port `0xBAC0` = 47808 par défaut) ;
-   **BACnet/SC** (Secure Connect), sur WebSocket sécurisé par TLS : connexion à un Hub BACnet/SC (primaire et de secours) ou connexion directe d'un nœud à l'autre.

Cette interface permet :

-   la connexion des équipements, identifiés par le numéro d'instance, l'Object_Identifier ou le nom (Object_Name) de leur objet Device ;
-   la lecture et l'écriture des propriétés des objets BACnet (données unitaires) et la lecture par bloc ;
-   la lecture des historiques des objets Trend Log ;
-   la réception des notifications d'alarmes et d'événements (historiques non sollicités) ;
-   la lecture et l'écriture des programmes horaires (objets Calendar et Schedule) ;
-   la lecture de la topologie du réseau BACnet ;
-   l'autodécouverte de la configuration d'un équipement.

**Compatibilité et fonctions supportées :**

| Fonction | Support |
|---|:---:|
| BACnet/IP | x |
| BACnet/SC (Hub primaire et de secours, connexions directes) | x |
| Lecture et écriture de données unitaires | x |
| Lecture par bloc | x |
| Écriture par bloc | |
| Historiques Trend Log | x |
| Alarmes et événements non sollicités | x |
| Programmes horaires | x |
| Lecture de la topologie | x |
| Autodécouverte | x |
| NAT et multi-NAT | x |
| BBMD intégré | x |
| Redondance du serveur DevI/O via le redirecteur de port | x |

**Prérequis :**

-   Le kit `setup_DevIOIEBACnet` installe l'exécutable `DevIOIEBACnet.exe` ; aucune bibliothèque supplémentaire n'est livrée.
-   BACnet/IP : le port UDP de l'interface (`-UDP`, 47808 par défaut) doit être autorisé sur le poste DevI/O. La recherche des équipements (Who-Is, Who-Has) utilise la diffusion.
-   BACnet/SC : connexions WebSocket sortantes vers le Hub ou l'équipement (port 443 par défaut) ; TLS 1.3 est imposé sauf avec `-DSP`. Le certificat client doit être installé dans le magasin de certificats Personnel de l'ordinateur local (ou de l'utilisateur courant avec `-CU`).
-   Connexions directes BACnet/SC entrantes (`-DC`) : l'adresse d'écoute `-DURI` doit pouvoir être ouverte sur le poste.

**Remarque** : l'écriture par bloc n'est pas prise en charge ; une écriture ne porte que sur une donnée. Un historique sollicité comporte au plus deux liens.

### Principe de fonctionnement

**Connexion d'un équipement.** À la demande de connexion, l'interface :

-   contrôle les paramètres de l'équipement (un paramètre invalide fait refuser la connexion) ;
-   choisit la couche liaison : BACnet/SC si l'équipement porte `-SC`, BACnet/IP sinon ;
-   localise l'objet Device de l'équipement :
    -   avec `-AT ObjectName`, par un Who-Has diffusé sur le nom ;
    -   sinon, à l'adresse IP de la première adresse d'appel de l'équipement si elle est renseignée, ou par un Who-Is diffusé sur le numéro d'instance ;
-   lit les propriétés Protocol_Version, Protocol_Revision, Vendor_Identifier (s'il n'a pas été obtenu par I-Am), Max_APDU_Length_Accepted, Segmentation_Supported et, si la segmentation est prise en charge, Max_Segments_Accepted de l'objet Device ;
-   si `-MCD` est différent de 0, lit l'heure de l'équipement et lui envoie un TimeSynchronization si l'écart dépasse `-MCD` secondes.

Le délai d'attente des réponses et le nombre de réémissions sont ceux des champs **Attente réponse par défaut** et **Nb Reprises** de l'interface d'échanges ; le délai de segmentation est réglé par `-DST`. Un équipement qui ne répond plus pendant `-IT` secondes fait l'objet d'une déconnexion non sollicitée.

**Données.** Une donnée est lue par ReadProperty de la propriété désignée par son adresse (avec `-RR`, la propriété Reliability est lue en même temps) ; un bloc est lu par requêtes ReadPropertyMultiple de `-BMS` données au plus. Une écriture est un WriteProperty d'une seule donnée, avec la priorité `-WP` si elle est renseignée. Une donnée d'entrée/sortie lue en mode périodique n'est pas écrite.

**Historiques.** L'interface lit la propriété Log_Buffer des objets Trend Log, à partir du dernier enregistrement déjà remonté (voir « Lecture des Trend Log » dans les détails techniques).

**Alarmes et événements.** L'interface est elle-même un nœud BACnet (voir « Objet Device de l'interface » dans les détails techniques) : elle reçoit les notifications d'événements des équipements et les écrit dans les historiques non sollicités (voir le paragraphe 4 de la configuration).

**Fichiers.** Les programmes horaires et la topologie du réseau s'échangent par des fichiers d'équipement (voir « Programmes horaires et topologie » dans les détails techniques).

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Déclaration de l'interface d'échanges (`IE_BACNET`)

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIEBACnet.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIEBACnet.exe`.
-   **Mnémonique** : libre, par exemple `IE_BACNET`. Il sert aussi à nommer les fichiers de configuration NAT (`<mnémonique>_NatMap.dvo`) et BBMD (`<mnémonique>.BBMD.ini`), placés dans le répertoire de la base.
-   **Attente réponse par défaut** : délai d'attente des réponses BACnet (APDU timeout), en millisecondes ; une valeur inférieure à 10000 est ramenée à 10000.
-   **Nb Reprises** : nombre de réémissions d'une requête BACnet restée sans réponse.
-   **Trace (Écran)** : affichage des traces à l'écran.

L'argument commun `-EQS` fait transmettre la liste des équipements à l'interface à son démarrage. L'interface BACnet l'utilise pour ouvrir dès son lancement les connexions BACnet/SC des équipements déclarés avec `-SC`, sauf ceux qui portent `-NCS`.

**Signification du champ Adresse des équipements (`-AT`) :**

| Valeur de `-AT` | Contenu du champ Adresse de l'équipement |
|---|---|
| non renseigné ou `InstanceNumberDec` | numéro d'instance de l'objet Device, en décimal |
| `InstanceNumberHex` | numéro d'instance de l'objet Device, en hexadécimal |
| `ObjectIdentifierDec` | Object_Identifier complet de l'objet Device, en décimal |
| `ObjectIdentifierHex` | Object_Identifier complet de l'objet Device, en hexadécimal |
| `ObjectName` | Object_Name de l'objet Device |

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-AT` | Signification du champ Adresse des équipements : ObjectName (Object_Name de l'objet Device), InstanceNumberHex ou InstanceNumberDec (numéro d'instance en hexadécimal ou en décimal), ObjectIdentifierHex ou ObjectIdentifierDec (Object_Identifier complet, qui doit être de type Device). Toute autre valeur fait échouer l'initialisation de l'interface. | `InstanceNumberDec` |
| `-BBMD` | Active le BBMD intégré, en mode direct uniquement (incompatible avec `-NAT`). La valeur est l'adresse IP (et port, par défaut celui de `-UDP`) de l'interface d'échanges, utilisée comme adresse d'origine des Forwarded-NPDU. La table de diffusion est lue dans le fichier `<mnémonique de l'IE>.BBMD.ini` du répertoire de la base : une adresse `x.x.x.x[:port]` par ligne. Fichier absent : avertissement et table vide. Ligne invalide (ligne vide comprise) : échec de l'initialisation. | chaîne vide |
| `-BIND` | Adresse IPv4 de l'interface réseau locale sur laquelle l'interface d'échanges ouvre son port UDP BACnet/IP. Absent : toutes les interfaces (choix du système). Seule la partie adresse IP est utilisée. | chaîne vide |
| `-BMS` | Nombre maximal de données lues par requête ReadPropertyMultiple lors de la lecture d'un bloc. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Équipement. | 40 |
| `-BNM` | Dans les Forwarded-NPDU reçus, ignore l'adresse BACnet encapsulée et utilise l'adresse du paquet UDP reçu. Destiné aux équipements qui font eux-mêmes office de BBMD derrière un NAT et encapsulent leur adresse privée. | sans valeur |
| `-BSB` | Taille initiale, en octets, du tampon de réception WebSocket BACnet/SC. Valeur ramenée entre 2000 et 10485760 ; le tampon est agrandi si nécessaire, sans dépasser 10485760 octets. | 65536 |
| `-BVLC` | Taille maximale d'un message BVLC annoncée dans les requêtes de connexion BACnet/SC ; sert aussi de taille de tampon de réception des connexions directes entrantes. | 2000 |
| `-CN` | Chaîne recherchée dans le sujet du certificat client BACnet/SC (magasin Personnel). La valeur de l'interface, si elle est renseignée, prévaut sur celle de l'équipement. Également accepté au niveau : Équipement. | chaîne vide |
| `-CSC` | Ferme la connexion BACnet/SC (Hub primaire et Hub de secours) à la déconnexion du dernier équipement qui l'utilise. Placé dans les arguments de l'interface, s'applique à tous les équipements ; placé dans les paramètres d'un équipement, l'active pour cet équipement. Également accepté au niveau : Équipement. | sans valeur |
| `-CU` | Recherche le certificat client BACnet/SC dans le magasin Personnel de l'utilisateur courant au lieu de celui de l'ordinateur local. Placé dans les arguments de l'interface, s'applique à tous les équipements et active aussi l'acceptation des certificats non fiables (même effet que `-AU`) ; placé dans les paramètres d'un équipement, ne s'applique qu'à lui. Également accepté au niveau : Équipement. | sans valeur |
| `-DB` | Lors de l'autodécouverte, regroupe les données créées dans le bloc BLOC_DATA (entrée/sortie, paramètre `-SINGLEWRITE`, périodicité `-DDP`) et les données dédiées aux historiques (`-IHDC`) dans le bloc BLOC_HISTO. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Équipement. | sans valeur |
| `-DC` | Accepte les connexions directes BACnet/SC entrantes sur l'URI `-DURI`. Si l'écoute ne peut pas être ouverte, l'initialisation de l'interface échoue. | sans valeur |
| `-DDP` | Périodicité affectée aux données et au bloc BLOC_DATA créés par l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Équipement. | 1000 |
| `-DESC` | Lors de l'autodécouverte, la description des entités créées est construite à partir de la propriété Description de l'objet BACnet (si elle n'est pas vide) au lieu de son Object_Name. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Équipement. | sans valeur |
| `-DHP` | Périodicité affectée aux historiques créés par l'autodécouverte lorsqu'ils contiennent une alarme (ils reçoivent alors aussi le paramètre `-ALARMS`). La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Équipement. | 1000 |
| `-DINA` | Traite chaque notification d'événement dès sa réception (comportement des versions antérieures), au lieu de la placer dans la file des requêtes de l'équipement concerné. | sans valeur |
| `-DMS` | Nombre maximal de propriétés lues par requête ReadPropertyMultiple pendant l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Équipement. | 20 |
| `-DOI` | Numéro d'instance de l'objet Device propre à l'interface d'échanges (0xDEF10 = 913168 par défaut). Cet objet répond aux requêtes Who-Is, Who-Has, ReadProperty et ReadPropertyMultiple et reçoit les notifications d'événements. | 0xDEF10 (913168) |
| `-DON` | Nom (Object_Name) de l'objet Device propre à l'interface d'échanges. | `DevIO` |
| `-DSP` | Utilise les protocoles TLS par défaut du système pour les connexions BACnet/SC. Sans cet argument, TLS 1.3 est imposé. | sans valeur |
| `-DSS` | Longueur maximale des données chaînes de caractères (tableaux de CHAR) créées par l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Équipement. | 128 |
| `-DST` | Délai en millisecondes de segmentation APDU (APDU_Segment_Timeout) ; une valeur inférieure à 2000 est ramenée à 2000. | 5000 |
| `-DURI` | URI d'écoute des connexions directes BACnet/SC entrantes (utilisée si `-DC` est présent). | `wss://+:443/api/devio/bacnet/sc/direct` |
| `-FUAC` | Émet la demande de connexion non sollicitée même pour un équipement déjà connu de l'interface d'échanges (sinon seule une notification venant d'un équipement inconnu la déclenche). | sans valeur |
| `-HB` | Période en millisecondes d'envoi des messages Heartbeat sur une connexion BACnet/SC ; la valeur 0 désactive le heartbeat. Après deux échecs d'envoi consécutifs, la connexion est fermée. Le délai de réception WebSocket est fixé à cette période plus 30 secondes. | 300000 |
| `-HCS` | Nombre d'enregistrements demandés par requête ReadRange par numéro de séquence lors de la lecture d'un Trend Log (équipements de révision de protocole 1.3 et plus). | 1000 |
| `-HFD` | 1 = à la relecture d'un historique, ignore l'enregistrement dont l'horodatage (et le numéro de séquence, s'il est connu) est égal à celui du dernier enregistrement déjà remonté ; 0 = le remonter. Une valeur supérieure à 1 est refusée. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Équipement. | 1 |
| `-HWD` | Jour de la semaine (1 = lundi à 7 = dimanche) placé dans la date de référence 01/01/1970 de la première lecture ReadRange par date d'un Trend Log, lorsqu'aucune lecture précédente n'est mémorisée (équipements de révision de protocole 1.3 et plus). 0 = jour non spécifié. Une valeur supérieure à 7 est refusée. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Équipement. | 0 |
| `-IHDC` | Lors de l'autodécouverte, crée pour chaque objet émettant des notifications (Event_Enable et Notify_Type renseignés) une donnée dédiée aux historiques (adresse `-OT`/`-ON`, indicateurs alarme et historique, dans BLOC_HISTO si `-DB`) et y rattache les liens d'historique. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Équipement. | sans valeur |
| `-IT` | Délai d'inactivité en secondes : sans réponse de l'équipement pendant ce délai, l'interface envoie une déconnexion non sollicitée. 0 = pas de délai. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Équipement. | 0 |
| `-LOG` | Active la journalisation de l'interface d'échanges dans un fichier journal. | sans valeur |
| `-LOGLEVEL` | Niveau de détail des traces : 0 = requêtes DevI/O, 1 = requêtes BACnet, 2 = couche Application, 3 = couche Network, 4 = couche DataLink. Une trace de niveau supérieur n'est pas affichée, sauf les messages d'erreur (rouges), toujours affichés. Une valeur non numérique fait échouer le lancement de l'interface. | 1 |
| `-MCD` | Écart maximal en secondes toléré entre l'horloge de l'équipement (Local_Date, Local_Time) et celle du poste DevI/O, vérifié à la connexion ; au-delà, un TimeSynchronization est envoyé à l'équipement. La valeur 0 désactive le contrôle. | 0 |
| `-NAT` | Adresse IP publique (et port, par défaut celui de `-UDP`) sous laquelle l'interface d'échanges est vue derrière un routeur NAT, au format `x.x.x.x[:port]` (port décimal ou hexadécimal préfixé par 0x). Sa présence active le mode NAT : l'adresse de chaque équipement BACnet/IP doit alors être préfixée par l'adresse IP publique du routeur NAT de l'équipement suivie de `/`. Incompatible avec `-BBMD`. | chaîne vide |
| `-NATMAP` | En mode NAT uniquement : charge le fichier `<mnémonique de l'IE>_NatMap.dvo` du répertoire de la base. Chaque ligne `x.x.x.x/n=adresse[:port]` associe une plage d'adresses (filtre et nombre de bits du masque) à l'adresse publique annoncée dans les Forwarded-NPDU envoyés vers les équipements dont l'adresse NAT appartient à la plage ; à défaut, l'adresse de `-NAT` est utilisée. Fichier absent : avertissement et table vide. Ligne invalide : échec de l'initialisation. | sans valeur |
| `-NIP` | Désactive BACnet/IP : le port UDP n'est pas ouvert ; seules les communications BACnet/SC sont possibles. | sans valeur |
| `-NOEVS` | Lors de l'autodécouverte, ne crée pas de donnée Event_State pour les objets Trend Log. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Équipement. | sans valeur |
| `-NOUAC` | N'émet aucune demande de connexion non sollicitée vers le serveur DevI/O à la réception d'une notification d'événement. | sans valeur |
| `-NOUAH` | N'écrit pas les historiques non sollicités (UnsolicitedAlarm, UnsolicitedEvent) à la réception d'une notification d'événement ; la demande de connexion non sollicitée reste émise (sauf `-NOUAC`). | sans valeur |
| `-NOWSD` | À l'écriture d'un programme horaire, n'écrit pas la propriété Schedule_Default (équipements où elle est en lecture seule). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Équipement. | sans valeur |
| `-NPDU` | Taille maximale d'un message NPDU annoncée dans les requêtes de connexion BACnet/SC. | 2000 |
| `-PC` | Nombre de messages WebSocket consécutifs de moins de 4 octets (non BACnet/SC) au-delà duquel la réception d'un message vide est traitée comme une fermeture de la connexion BACnet/SC (déconnexion non sollicitée des équipements concernés). | 10 |
| `-PFW` | Adresse IP (et port, par défaut celui de `-UDP`) du redirecteur de port DevIOBACnetPortForward. Si présent, tout le trafic BACnet/IP (unicast et diffusion) transite par ce redirecteur, auprès duquel l'interface s'enregistre toutes les 25 secondes (voir Détails techniques). | chaîne vide |
| `-PRIO` | Traite les actions en attente sur un équipement (lectures, écritures, historiques) selon la priorité de la requête DevI/O, au lieu de l'ordre d'arrivée. | sans valeur |
| `-PWSZ` | Proposed Window Size (nombre de segments envoyés avant acquittement) des requêtes confirmées, ramené entre 1 et 127. La valeur de l'équipement remplace celle de l'interface pour les requêtes vers cet équipement ; celle de l'interface sert aussi aux réponses de l'objet Device de l'interface. Également accepté au niveau : Équipement. | 1 |
| `-R` | Rend illimité le nombre de tentatives de reconnexion BACnet/SC : `-RC` est alors ignoré. | sans valeur |
| `-RBT` | Durée en millisecondes pendant laquelle un réseau BACnet distant est considéré occupé après un message Router-Busy-To-Network ou un rejet « routeur occupé ». | 30000 |
| `-RC` | Nombre maximal de tentatives de reconnexion BACnet/SC (compteur remis à zéro après une connexion réussie). Ignoré si `-R` est présent ; la valeur 0 rend le nombre de tentatives illimité. | 1 |
| `-RD` | Délai en millisecondes avant une nouvelle tentative de connexion à un Hub BACnet/SC après un échec ou une coupure. La valeur 0 désactive la reconnexion automatique. | 30000 |
| `-RSDP` | À la relecture d'un programme horaire, une valeur égale à Schedule_Default ouvre une période comme les autres valeurs ; sans cet argument, elle termine la période précédente (seule la valeur NULL ramène à Schedule_Default). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Équipement. | sans valeur |
| `-UDP` | Port UDP local de BACnet/IP (0xBAC0 = 47808 par défaut). Sert aussi de port par défaut des adresses `-NAT`, `-BBMD`, `-PFW`, des lignes des fichiers NAT et BBMD et de l'adresse IP d'un équipement. | 0xBAC0 (47808) |
| `-UUID` | UUID (Device UUID) du nœud BACnet/SC de l'interface d'échanges, transmis dans les requêtes de connexion BACnet/SC. La chaîne est convertie par paires de caractères hexadécimaux. | `b7a15e4b-aa18-4a40-938e-cb6a22a079bd` |
| `-VCMD` | Lors de l'autodécouverte, crée la Present_Value des objets Value (Analog Value, Binary Value, Multi-State Value) en entrée/sortie (écriture avec `-WP 16`) même sans propriété Relinquish_Default. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Équipement. | sans valeur |
| `-VWD` | Comme `-VCMD`, mais la Present_Value créée est écrite sans priorité (pas de `-WP`). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Équipement. | sans valeur |

### 2. Déclaration du modèle d'équipement

**Propriétés de l'équipement :**

-   **Adresse** : identifiant de l'objet Device de l'équipement, selon `-AT` (voir ci-dessus), par exemple `12345` (numéro d'instance en décimal) ou `CTA_BAT_A` (avec `-AT ObjectName`).
    -   En mode NAT (`-NAT`), l'adresse d'un équipement BACnet/IP est obligatoirement précédée de l'adresse IP publique du routeur NAT de l'équipement et de `/`, par exemple `203.0.113.10/12345` ; ce préfixe est refusé hors mode NAT.
    -   L'adresse `?GET_TOPOLOGY` désigne un équipement virtuel, connecté sans échange, réservé à la lecture de la topologie.
-   **Adresses d'appel** : formats acceptés `-TCP S <adresse> [<port>]`, `<adresse>:<port>` ou `<adresse>`.
    -   Équipement BACnet/IP : la première adresse d'appel donne l'adresse IP et le port (par défaut celui de `-UDP`) de l'équipement, utilisés à la place d'un Who-Is lorsque `-AT` ne vaut pas `ObjectName`.
    -   Équipement BACnet/SC (`-SC`) : la première adresse d'appel désigne le Hub primaire (ou le point de terminaison de l'équipement en connexion directe), la deuxième le Hub de secours ; le port par défaut est 443 et `-PATH` est ajouté à l'adresse.
-   **Paramètres** : arguments ci-dessous.

Les champs **Délai Max de session**, **Délai inactivité**, **Attente réponse par défaut** et **Nb Reprises** de l'équipement ne sont pas utilisés par l'interface : le délai d'inactivité se règle par `-IT`.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-AOBO` | Lit la propriété Object_List de l'objet Device élément par élément (taille puis chaque indice) au lieu d'une seule requête, pour l'autodécouverte et la lecture des programmes horaires. | sans valeur |
| `-AU` | Accepte un certificat de serveur BACnet/SC émis par une autorité inconnue ou dont le nom commun ne correspond pas. Pris en compte uniquement dans les paramètres de l'équipement : placé dans les arguments de l'interface, il est sans effet (c'est alors `-CU` qui active cette acceptation). | sans valeur |
| `-BMS` | Nombre maximal de données lues par requête ReadPropertyMultiple lors de la lecture d'un bloc. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Interface. | 40 |
| `-CN` | Chaîne recherchée dans le sujet du certificat client BACnet/SC (magasin Personnel). La valeur de l'interface, si elle est renseignée, prévaut sur celle de l'équipement. Également accepté au niveau : Interface. | chaîne vide |
| `-CSC` | Ferme la connexion BACnet/SC (Hub primaire et Hub de secours) à la déconnexion du dernier équipement qui l'utilise. Placé dans les arguments de l'interface, s'applique à tous les équipements ; placé dans les paramètres d'un équipement, l'active pour cet équipement. Également accepté au niveau : Interface. | sans valeur |
| `-CU` | Recherche le certificat client BACnet/SC dans le magasin Personnel de l'utilisateur courant au lieu de celui de l'ordinateur local. Placé dans les arguments de l'interface, s'applique à tous les équipements et active aussi l'acceptation des certificats non fiables (même effet que `-AU`) ; placé dans les paramètres d'un équipement, ne s'applique qu'à lui. Également accepté au niveau : Interface. | sans valeur |
| `-DB` | Lors de l'autodécouverte, regroupe les données créées dans le bloc BLOC_DATA (entrée/sortie, paramètre `-SINGLEWRITE`, périodicité `-DDP`) et les données dédiées aux historiques (`-IHDC`) dans le bloc BLOC_HISTO. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Interface. | sans valeur |
| `-DDP` | Périodicité affectée aux données et au bloc BLOC_DATA créés par l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Interface. | 1000 |
| `-DESC` | Lors de l'autodécouverte, la description des entités créées est construite à partir de la propriété Description de l'objet BACnet (si elle n'est pas vide) au lieu de son Object_Name. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Interface. | sans valeur |
| `-DHP` | Périodicité affectée aux historiques créés par l'autodécouverte lorsqu'ils contiennent une alarme (ils reçoivent alors aussi le paramètre `-ALARMS`). La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Interface. | 1000 |
| `-DMS` | Nombre maximal de propriétés lues par requête ReadPropertyMultiple pendant l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Interface. | 20 |
| `-DSS` | Longueur maximale des données chaînes de caractères (tableaux de CHAR) créées par l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Interface. | 128 |
| `-HFD` | 1 = à la relecture d'un historique, ignore l'enregistrement dont l'horodatage (et le numéro de séquence, s'il est connu) est égal à celui du dernier enregistrement déjà remonté ; 0 = le remonter. Une valeur supérieure à 1 est refusée. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Interface. | 1 |
| `-HWD` | Jour de la semaine (1 = lundi à 7 = dimanche) placé dans la date de référence 01/01/1970 de la première lecture ReadRange par date d'un Trend Log, lorsqu'aucune lecture précédente n'est mémorisée (équipements de révision de protocole 1.3 et plus). 0 = jour non spécifié. Une valeur supérieure à 7 est refusée. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Interface. | 0 |
| `-IHDC` | Lors de l'autodécouverte, crée pour chaque objet émettant des notifications (Event_Enable et Notify_Type renseignés) une donnée dédiée aux historiques (adresse `-OT`/`-ON`, indicateurs alarme et historique, dans BLOC_HISTO si `-DB`) et y rattache les liens d'historique. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Interface. | sans valeur |
| `-IT` | Délai d'inactivité en secondes : sans réponse de l'équipement pendant ce délai, l'interface envoie une déconnexion non sollicitée. 0 = pas de délai. La valeur de l'équipement remplace celle de l'interface. Également accepté au niveau : Interface. | 0 |
| `-NCS` | Avec `-EQS`, ne pas ouvrir la connexion BACnet/SC de cet équipement au démarrage de l'interface d'échanges. | sans valeur |
| `-NOEVS` | Lors de l'autodécouverte, ne crée pas de donnée Event_State pour les objets Trend Log. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Interface. | sans valeur |
| `-NOWSD` | À l'écriture d'un programme horaire, n'écrit pas la propriété Schedule_Default (équipements où elle est en lecture seule). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Interface. | sans valeur |
| `-PATH` | Chemin ajouté après `adresse:port` pour former l'URL BACnet/SC du Hub (ou du point de terminaison direct). | chaîne vide |
| `-PWSZ` | Proposed Window Size (nombre de segments envoyés avant acquittement) des requêtes confirmées, ramené entre 1 et 127. La valeur de l'équipement remplace celle de l'interface pour les requêtes vers cet équipement ; celle de l'interface sert aussi aux réponses de l'objet Device de l'interface. Également accepté au niveau : Interface. | 1 |
| `-RSDP` | À la relecture d'un programme horaire, une valeur égale à Schedule_Default ouvre une période comme les autres valeurs ; sans cet argument, elle termine la période précédente (seule la valeur NULL ramène à Schedule_Default). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Interface. | sans valeur |
| `-SC` | Rend l'équipement BACnet/SC : l'adresse d'appel 1 de l'équipement donne le Hub primaire et l'adresse d'appel 2 le Hub de secours (port 443 par défaut, suivi de `-PATH`). Valeurs : D = connexion directe au point de terminaison de l'adresse d'appel, R = recherche via le Hub des URI de connexion directe de l'équipement puis connexion directe, toute autre valeur = connexion via le Hub. | chaîne vide |
| `-VCMD` | Lors de l'autodécouverte, crée la Present_Value des objets Value (Analog Value, Binary Value, Multi-State Value) en entrée/sortie (écriture avec `-WP 16`) même sans propriété Relinquish_Default. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Interface. | sans valeur |
| `-VWD` | Comme `-VCMD`, mais la Present_Value créée est écrite sans priorité (pas de `-WP`). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Également accepté au niveau : Interface. | sans valeur |

### 3. Blocs et données

L'adresse d'une donnée désigne une propriété d'un objet BACnet : `-OT <type d'objet> -ON <numéro d'instance> -PI <propriété> [-PAI <indice>]`. Les paramètres de la donnée portent le type de la propriété et les options de lecture et d'écriture : `-PT <type> [-WP <priorité>] [-RR]`.

Exemple, Present_Value de l'Analog Input 1 : adresse `-OT 0 -ON 1 -PI 85`, paramètres `-PT Real -RR`.

Exemple, Present_Value du Binary Output 2 commandée en priorité 8 : adresse `-OT 4 -ON 2 -PI 85`, paramètres `-PT BACnetBinaryPV -WP 8`.

Un bloc est lu par requêtes ReadPropertyMultiple, chaque donnée du bloc étant décrite par sa propre adresse. L'écriture par bloc n'est pas prise en charge.

**Types de propriété (`-PT`) et format de la donnée DevI/O :**

| `-PT` | Format de la donnée |
|---|---|
| `Boolean`, `UnsignedInteger`, `SignedInteger`, `Real`, `Double` | numérique |
| `CharacterString` | chaîne (tableau), codée en ISO-8859-1 |
| `BACnetBinaryPV`, `BACnetEventState`, `BACnetLifeSafetyState`, `BACnetLifeSafetyMode`, `BACnetProgramState`, `BACnetProgramRequest`, `BACnetProgramError` | numérique (valeur de l'énumération) ou chaîne (libellé) |

**Objets et propriétés pris en charge par l'autodécouverte :**

| Objet BACnet | `-OT` | Propriétés (`-PI`) |
|---|:---:|---|
| Analog Input, Analog Output, Analog Value | 0, 1, 2 | Present_Value (85), Event_State (36) |
| Binary Input, Binary Output, Binary Value | 3, 4, 5 | Present_Value (85), Event_State (36) |
| Calendar | 6 | Present_Value (85) |
| Command | 7 | Present_Value (85), In_Process (47), All_Writes_Successful (9) |
| Event Enrollment | 9 | Event_State (36) |
| Loop | 12 | Present_Value (85), Event_State (36), Controlled_Variable_Value (21), Setpoint (108) |
| Multi-State Input, Multi-State Output, Multi-State Value | 13, 14, 19 | Present_Value (85), Event_State (36) |
| Program | 16 | Program_State (92), Program_Change (90), Reason_For_Halt (100), Description_Of_Halt (29), Program_Location (91) |
| Averaging | 18 | Minimum_Value (136), Average_Value (125), Variance_Value (151), Maximum_Value (135) |
| Trend Log | 20 | Event_State (36), sauf avec `-NOEVS` |
| Life Safety Point, Life Safety Zone | 21, 22 | Present_Value (85), Event_State (36), Tracking_Value (164), Mode (160) |
| Accumulator | 23 | Present_Value (85), Event_State (36) |
| Pulse Converter | 24 | Present_Value (85), Event_State (36), Adjust_Value (176), Count (177) |

#### Paramètres des données

| Option | Description | Valeur par défaut |
|---|---|---|
| `-PT` | Type BACnet de la propriété : Boolean, UnsignedInteger, SignedInteger, Real, Double, CharacterString, BACnetBinaryPV, BACnetEventState, BACnetLifeSafetyState, BACnetLifeSafetyMode, BACnetProgramState, BACnetProgramRequest, BACnetProgramError. Obligatoire dans les paramètres d'une donnée ; dans l'adresse donnée(s) d'un lien d'historique `-HV`, type de la valeur enregistrée. Également accepté au niveau : Adresse de donnée. | aucune |
| `-RR` | Lit aussi la propriété Reliability de l'objet : la donnée passe en erreur si elle ne vaut pas NoFaultDetected. Dans l'adresse donnée(s) d'un lien d'historique `-HV`, met en erreur les enregistrements dont l'indicateur Fault est positionné. Également accepté au niveau : Adresse de donnée. | sans valeur |
| `-WP` | Priorité d'écriture (1 à 16) transmise dans la requête WriteProperty. Absent : la requête est émise sans priorité. L'autodécouverte positionne `-WP 16` sur les données inscriptibles. | aucune |

#### Mots-clés de l'adresse des données

| Option | Description | Valeur par défaut |
|---|---|---|
| `-HA` | Dans l'adresse donnée(s) d'un lien d'historique sollicité : la donnée liée reçoit l'indicateur InAlarm (en alarme) du statut de chaque enregistrement. | sans valeur |
| `-HV` | Dans l'adresse donnée(s) d'un lien d'historique sollicité : la donnée liée reçoit la valeur des enregistrements du Trend Log (type donné par `-PT`). | sans valeur |
| `-HVA` | Avec `-HV` : les enregistrements de valeur sont remontés comme des alarmes (type d'enregistrement alarme au lieu de mesure). | sans valeur |
| `-ON` | Numéro d'instance de l'objet BACnet. Obligatoire dans l'adresse d'une donnée ; dans le champ Adresse d'un historique sollicité, numéro d'instance du Trend Log à lire. Également accepté au niveau : Historique. | aucune |
| `-OT` | Type de l'objet BACnet (BACnetObjectType, valeur numérique). Obligatoire dans l'adresse d'une donnée. | aucune |
| `-PAI` | Indice de tableau de la propriété (facultatif). | aucune |
| `-PI` | Identifiant de la propriété BACnet (BACnetPropertyIdentifier, valeur numérique). Obligatoire dans l'adresse d'une donnée. | aucune |
| `-PT` | Type BACnet de la propriété : Boolean, UnsignedInteger, SignedInteger, Real, Double, CharacterString, BACnetBinaryPV, BACnetEventState, BACnetLifeSafetyState, BACnetLifeSafetyMode, BACnetProgramState, BACnetProgramRequest, BACnetProgramError. Obligatoire dans les paramètres d'une donnée ; dans l'adresse donnée(s) d'un lien d'historique `-HV`, type de la valeur enregistrée. Également accepté au niveau : Donnée. | aucune |
| `-RR` | Lit aussi la propriété Reliability de l'objet : la donnée passe en erreur si elle ne vaut pas NoFaultDetected. Dans l'adresse donnée(s) d'un lien d'historique `-HV`, met en erreur les enregistrements dont l'indicateur Fault est positionné. Également accepté au niveau : Donnée. | sans valeur |

### 4. Historiques et alarmes

**Historiques sollicités (Trend Log)** : le champ **Adresse** de l'historique contient `-ON <numéro d'instance du Trend Log>`. Les liens d'historique, au plus deux, portent dans leur adresse donnée(s) :

-   lien valeur : `-HV -PT <type> [-RR] [-HVA]` ;
-   lien alarme : `-HA`.

**Historiques non sollicités** : le champ **Adresse** de l'historique vaut `UnsolicitedAlarm` (notifications de type alarme) ou `UnsolicitedEvent` (notifications de type événement). L'adresse donnée(s) de chaque lien est `-OT <type d'objet> -ON <numéro d'instance>` de l'objet émetteur. À la réception d'une notification d'événement, l'interface :

-   émet une demande de connexion non sollicitée vers le serveur DevI/O pour l'équipement émetteur s'il n'est pas connu de l'interface (toujours avec `-FUAC`, jamais avec `-NOUAC`) ;
-   écrit un enregistrement dans l'historique non sollicité correspondant, sauf avec `-NOUAH` : la donnée liée reçoit une valeur booléenne vraie si l'état cible n'est pas Normal, et passe en erreur si l'état cible est Fault.

Une lecture sollicitée de ces historiques ne renvoie aucune donnée.

**Attention** : avec `-AT ObjectName`, les notifications d'événements reçues sont ignorées.

Le paramètre commun `-ALARMS` d'un historique est traité par le serveur DevI/O (voir [Paramètres communs des interfaces d'échanges](parametres-communs.md)) ; l'autodécouverte le place sur les historiques qui contiennent une alarme.

#### Paramètres des historiques

| Option | Description | Valeur par défaut |
|---|---|---|
| `-ON` | Numéro d'instance de l'objet BACnet. Obligatoire dans l'adresse d'une donnée ; dans le champ Adresse d'un historique sollicité, numéro d'instance du Trend Log à lire. Également accepté au niveau : Adresse de donnée. | aucune |

### 5. Autodécouverte et fichier d'import XML

L'autodécouverte d'un équipement connecté :

-   lit Model_Name, Firmware_Revision et Object_List de l'objet Device (Object_List élément par élément avec `-AOBO`), puis les propriétés des objets pris en charge, par requêtes ReadPropertyMultiple de `-DMS` propriétés au plus ;
-   renseigne la version logicielle de l'équipement avec le modèle, la révision du micrologiciel et la version de protocole ;
-   crée les données des objets pris en charge (voir le tableau du paragraphe 3) : périodicité `-DDP`, chaînes de longueur `-DSS`, `-WP 16` sur les données inscriptibles, `-RR` si l'objet possède la propriété Reliability, description issue de Object_Name ou, avec `-DESC`, de Description ;
-   crée un historique par Trend Log dont l'objet enregistré a été découvert, avec ses liens valeur et alarme (périodicité `-DHP` et paramètre `-ALARMS` s'il contient une alarme) ;
-   crée les historiques non sollicités `UnsolicitedAlarm` et `UnsolicitedEvent` pour les objets qui émettent des notifications ;
-   crée les blocs `BLOC_DATA` et `BLOC_HISTO` avec `-DB`, et le fichier d'équipement `PLANNING` nommé « Planning ».

Les objets dont le type ne figure pas dans le tableau du paragraphe 3 sont ignorés. Les arguments qui pilotent l'autodécouverte (`-AOBO`, `-DB`, `-DDP`, `-DESC`, `-DHP`, `-DMS`, `-DSS`, `-IHDC`, `-NOEVS`, `-VCMD`, `-VWD`) figurent dans les tableaux des paragraphes 1 et 2.

## Détails techniques

### BACnet/SC

**BACnet/SC** est une couche liaison du standard BACnet qui s'appuie sur TLS pour authentifier les équipements et chiffrer leurs communications. Chaque nœud BACnet/SC, dont l'interface d'échanges, ouvre une connexion WebSocket sortante :

-   **Connexion Hub** : le Hub BACnet/SC route les échanges entre les nœuds qui s'y connectent.
-   **Hub de secours** : un équipement peut déclarer deux Hubs (première et deuxième adresses d'appel). À chaque tentative de connexion, l'interface essaie le Hub primaire puis, en cas d'échec, le Hub de secours.
-   **Connexions directes** : un équipement déclaré avec `-SC D` ou `-SC R` est joint par une connexion directe de nœud à nœud, sans passer par le Hub. L'interface peut aussi accepter des connexions directes entrantes (`-DC`, adresse d'écoute `-DURI`).

**Valeurs de `-SC` (paramètres de l'équipement) :**

| Valeur | Type de connexion |
|:---:|---|
| `D` | connexion directe au point de terminaison indiqué par l'adresse d'appel |
| `R` | recherche, via le Hub, des adresses de connexion directe de l'équipement, puis connexion directe |
| toute autre valeur (par exemple `H`) | connexion via le Hub |

Exemple : équipement joint par un Hub, paramètres `-SC H -PATH /hub`, première adresse d'appel `hub1.example:443`, deuxième adresse d'appel `hub2.example` (port 443 par défaut).

**Certificats :**

-   Le certificat client est recherché dans le magasin Personnel de l'ordinateur local, ou de l'utilisateur courant avec `-CU`, par la chaîne `-CN`.
-   `-CN` renseigné dans les arguments de l'interface prévaut sur la valeur de l'équipement.
-   `-AU` (accepter un certificat de serveur non approuvé) n'est pris en compte que dans les paramètres d'un équipement.
-   TLS 1.3 est imposé ; `-DSP` laisse le système choisir les protocoles TLS.

**Attention** : dans les arguments de l'interface, `-CU` s'applique à tous les équipements et active aussi l'acceptation des certificats de serveur non approuvés (même effet que `-AU`).

**Connexion au démarrage et reconnexion :**

-   Avec l'argument commun `-EQS`, les connexions BACnet/SC des équipements déclarés avec `-SC` sont ouvertes dès le démarrage de l'interface, sauf pour les équipements portant `-NCS`.
-   Après un échec ou une coupure, une nouvelle tentative a lieu après `-RD` millisecondes (30000 par défaut ; 0 désactive la reconnexion), dans la limite de `-RC` tentatives (`-R` ou `-RC 0` : illimité).
-   Un Heartbeat est envoyé toutes les `-HB` millisecondes (0 le désactive).
-   Avec `-CSC`, la connexion au Hub est fermée à la déconnexion du dernier équipement qui l'utilise.
-   `-NIP` désactive BACnet/IP lorsque seul BACnet/SC est utilisé.

### NAT et multi-NAT

Le mode NAT (`-NAT <adresse IP publique>[:<port>]`) s'utilise lorsque l'interface d'échanges est derrière un routeur NAT. L'adresse de chaque équipement BACnet/IP est alors préfixée par l'adresse IP publique du routeur de l'équipement suivie de `/`, et les diffusions sont envoyées sous forme de Forwarded-NPDU vers cette adresse.

Avec `-NATMAP`, l'adresse publique annoncée dépend de la plage d'adresses du routeur distant. Le fichier `<mnémonique>_NatMap.dvo` du répertoire de la base contient une ligne par plage, de la forme `<plage>/<bits du masque>=<adresse publique>[:<port>]`. Exemple : la ligne `10.12.0.0/16=10.15.148.25` annonce l'adresse 10.15.148.25 aux équipements dont l'adresse NAT appartient à 10.12.0.0/16. Pour une adresse hors de toute plage, l'adresse de `-NAT` est utilisée.

Exemple d'arguments de l'interface : `-LOG -LOGLEVEL 1 -NAT 198.51.100.20 -NATMAP`.

`-BNM` est destiné aux équipements qui font eux-mêmes office de BBMD derrière un NAT : l'adresse source du paquet reçu remplace alors l'adresse encapsulée dans le Forwarded-NPDU.

**Remarque** : `-NAT` et `-BBMD` sont incompatibles.

### BBMD intégré

`-BBMD <adresse IP de l'interface>[:<port>]` active le BBMD intégré, en mode direct uniquement : les diffusions de l'interface sont aussi relayées vers les BBMD listés dans le fichier `<mnémonique>.BBMD.ini` du répertoire de la base (une adresse `<adresse IP>[:<port>]` par ligne) et vers les Foreign Devices enregistrés.

### Redondance du serveur DevI/O : redirecteur de port

Dans une architecture redondée (serveur DevI/O principal et serveur de secours), le redirecteur de port **DevIOBACnetPortForward** permet aux deux serveurs de joindre les équipements BACnet/IP par une adresse IP unique : seul le serveur enregistré auprès du redirecteur reçoit et émet le trafic BACnet/IP.

**Installation** : le kit `setup_DevIOBACnetPortForward` installe `DevIOBACnetPortForward.exe` et crée un service Windows par port choisi parmi `0xBAC0` (47808, coché par défaut), `0xBAC1` (47809) et `0xBAC2` (47810), nommés DevIOBACnetPortForward0, 1 et 2. Le kit demande ensuite l'adresse IPv4 de l'interface réseau à utiliser ; laissée vide, le système choisit l'interface.

**Arguments du service :**

| Option | Description | Valeur par défaut |
|---|---|---|
| `-UDP` | port UDP BACnet/IP redirigé | `0xBAC0` (47808) |
| `-BIND` | adresse IPv4 de l'interface réseau locale ; vide : toutes les interfaces | chaîne vide |

**Fonctionnement :**

-   chaque serveur DevI/O configuré avec `-PFW <adresse du redirecteur>[:<port>]` s'enregistre auprès du redirecteur toutes les 25 secondes ;
-   le redirecteur n'accepte qu'un serveur enregistré à la fois et refuse les autres tant que l'enregistrement n'a pas expiré ;
-   les paquets BACnet/IP reçus des équipements sont relayés au serveur enregistré ; les paquets unicast et les diffusions du serveur sont émis vers les équipements.

**Attention** : les ports redirigés ne doivent pas être ouverts par une autre application sur le poste du redirecteur.

### Objet Device de l'interface

L'interface d'échanges expose son propre objet Device, de numéro d'instance `-DOI` et de nom `-DON`. Cet objet répond aux requêtes Who-Is, Who-Has, ReadProperty et ReadPropertyMultiple et reçoit les notifications d'événements confirmées et non confirmées.

### Lecture des Trend Log

L'interface lit la propriété Log_Buffer de l'objet Trend Log à partir de l'horodatage du dernier enregistrement remonté, mémorisé pour chaque historique :

-   équipement de révision de protocole 1.3 ou plus : premier enregistrement par date, puis lecture par numéro de séquence, par paquets de `-HCS` enregistrements ; à la première lecture, la date de référence est le 01/01/1970 (jour de la semaine `-HWD`) ;
-   révision antérieure : lecture par plage de dates à partir du dernier enregistrement ; les horodatages sont alors traités comme des heures UTC.

Avec `-HFD 1` (défaut), l'enregistrement déjà remonté à la lecture précédente est ignoré. Les enregistrements d'état du journal (Log_Status) et de changement d'heure (Time_Change) sont ignorés.

### Programmes horaires et topologie

Ces échanges se configurent comme des fichiers de l'équipement :

| Fichier | Adresse | Rep. Stock. Source |
|---|---|---|
| Programmes horaires | `PLANNING` | fichier de programmes horaires DevI/O lu ou écrit |
| Topologie | `GET_TOPOLOGY` (sur un équipement d'adresse `?GET_TOPOLOGY`) | fichier qui reçoit la topologie lue |

-   Programmes horaires : lecture ou écriture de la propriété Date_List des objets Calendar et des propriétés Weekly_Schedule, Exception_Schedule et Schedule_Default des objets Schedule. Voir aussi `-NOWSD` et `-RSDP`.
-   Topologie : Who-Is puis Who-Has diffusés ; le fichier reçoit, pour chaque objet Device découvert, son numéro d'instance, son nom et son adresse.

## FAQ et dépannage

### Problèmes courants

| Message ou situation | Cause | Correction |
|---|---|---|
| `Bad parameter` au démarrage de l'interface | argument de l'interface invalide : l'interface ne démarre pas | corriger l'argument signalé |
| `Bad parameter: -NAT and -BBMD are mutually exclusive` | `-NAT` et `-BBMD` renseignés ensemble | n'en garder qu'un |
| `Warning: Can't read file ... Creating an empty nat map instead.` | fichier `<mnémonique>_NatMap.dvo` absent : la table NAT est vide | créer le fichier dans le répertoire de la base |
| `Warning: Can't read file ... Creating an empty broadcast distribution table instead.` | fichier `<mnémonique>.BBMD.ini` absent : la table de diffusion est vide | créer le fichier dans le répertoire de la base |
| l'interface ne démarre pas avec `-NATMAP` ou `-BBMD` | ligne invalide dans le fichier NAT ou BBMD (une ligne vide est invalide dans le fichier BBMD) | corriger ou supprimer la ligne |
| `HTTP Listener failed (Code ...)` | l'écoute des connexions directes entrantes (`-DC`) n'a pas pu être ouverte | vérifier l'adresse `-DURI` |
| `Equipment(...) must provide a NAT IP when in NAT mode` | adresse d'équipement sans préfixe NAT en mode NAT | préfixer l'adresse par l'adresse IP publique du routeur suivie de `/` |
| `Equipment(...) must not provide a NAT IP when not in NAT mode` | préfixe NAT hors mode NAT | retirer le préfixe ou activer `-NAT` |
| `Equipment(...): Bad parameters` | paramètre d'équipement invalide : la connexion est refusée | corriger les paramètres de l'équipement |
| `No answer from device object` | aucune réponse au Who-Is ou au Who-Has de connexion | vérifier l'adresse de l'équipement, `-AT` et la première adresse d'appel |
| `Historical with more than two items is not supported` | historique sollicité avec plus de deux liens | limiter l'historique à un lien valeur et un lien alarme |
| `Bloc writing is not supported` | écriture portant sur plusieurs données | écrire les données une par une |
| `ChannelIP: no answer from port forwarder` | le redirecteur de port `-PFW` ne répond pas | vérifier le service DevIOBACnetPortForward et l'adresse `-PFW` |
| `another server ... is already registered to port forwarder` | le redirecteur est déjà utilisé par un autre serveur DevI/O | attendre l'expiration de l'enregistrement de l'autre serveur |
| les historiques non sollicités ne sont pas alimentés | `-AT ObjectName` (notifications ignorées) ou `-NOUAH` | utiliser un autre type d'adresse ou retirer `-NOUAH` |

### Diagnostic

-   `-LOG` : journalisation de l'interface dans un fichier journal.
-   `-LOGLEVEL` : niveau de détail des traces ; les messages d'erreur (en rouge) sont toujours affichés.
-   **Trace (Écran)** de l'interface : affichage des traces à l'écran.

| `-LOGLEVEL` | Traces affichées |
|:---:|---|
| 0 | requêtes DevI/O |
| 1 (défaut) | requêtes BACnet |
| 2 | couche Application BACnet |
| 3 | couche Network BACnet |
| 4 | couche DataLink BACnet |

## Annexes et références utiles

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Variables internes](../../Exploitation/Variables%20internes.md)
-   [BACnet International](https://www.bacnet.org/)
-   [Standard ISO 16484-5](https://www.iso.org/standard/71935.html)
