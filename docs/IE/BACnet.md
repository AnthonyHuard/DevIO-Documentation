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
    modification: Mise au gabarit commun ; paramètres extraits du code DevI/O 17.5
    version: '2.0'
---

# Documentation DevIO — Interface d'échanges BACnet

*Interface d'échanges BACnet — DevI/O 17.5.*

## 1. Présentation

L'interface d'échanges DevIOIEBACnet (`DevIOIEBACnet.exe`) permet à DevI/O de dialoguer avec les équipements BACnet, protocole de gestion technique de bâtiment défini par l'ASHRAE et normalisé sous la référence ISO 16484-5.

Deux couches liaison sont prises en charge :

- BACnet/IP, sur UDP (port 0xBAC0 = 47808 par défaut) ;
- BACnet/SC (Secure Connect), sur WebSocket sécurisé par TLS : connexion à un Hub BACnet/SC (primaire et de secours) ou connexion directe d'un nœud à l'autre.

Services rendus par l'interface :

- connexion des équipements, identifiés par le numéro d'instance, l'Object_Identifier ou le nom (Object_Name) de leur objet Device ;
- lecture et écriture des propriétés des objets BACnet (données unitaires), lecture par bloc ;
- lecture des historiques des objets Trend Log ;
- réception des notifications d'alarmes et d'événements (historiques non sollicités) ;
- lecture et écriture des programmes horaires (objets Schedule et Calendar) ;
- lecture de la topologie du réseau BACnet ;
- autodécouverte de la configuration d'un équipement.

Limites relevées dans le code DevI/O 17.5 :

- l'écriture par bloc n'est pas prise en charge : une requête d'écriture ne porte que sur une donnée (ActionWriteData.cpp:57-63) ;
- un historique sollicité comporte au plus deux liens, un lien valeur (`-HV`) et un lien alarme (`-HA`) (ActionReadHistorical.cpp:88-95) ;
- avec `-AT ObjectName`, les notifications d'événements reçues sont ignorées (ServerDeviceObject.cpp:584-586) ;
- l'autodécouverte ignore les objets dont le type ne figure pas dans la liste du paragraphe 4.4 (ActionDiscovery.cpp:1727-1738, 1983-2000).

### 1.1 Architectures BACnet/SC

Connexion Hub : chaque nœud BACnet/SC, dont l'interface d'échanges, ouvre une connexion WebSocket vers le Hub, par lequel transitent les échanges.

![](<Images/BACnet/connexion-hub.png>){width=634px}

Hub de secours : un équipement peut déclarer deux Hubs. À chaque tentative de connexion, l'interface essaie le Hub primaire puis, en cas d'échec, le Hub de secours (ChannelSC.cpp:157-190).

![](<Images/BACnet/redondance.png>){width=565px}

Connexions directes : un équipement déclaré avec `-SC D` ou `-SC R` est joint par une connexion directe de nœud à nœud, sans passer par le Hub. L'interface peut aussi accepter des connexions directes entrantes (`-DC`).

![](<Images/BACnet/connexions-directes.png>){width=530px}

## 2. Prérequis

Le kit `setup_DevIOIEBACnet` installe l'exécutable `DevIOIEBACnet.exe` et la documentation PDF ; il ne livre aucune DLL propre à l'interface (setup_DevIOIEBACnet.iss).

Réseau :

- BACnet/IP : port UDP local `-UDP` (0xBAC0 = 47808 par défaut), ouvert sur l'interface réseau `-BIND` ou sur toutes les interfaces ; la recherche des équipements par Who-Is et Who-Has utilise la diffusion (ActionConnect.cpp:606-627 et 696-718) ;
- BACnet/SC : connexion WebSocket sortante vers le Hub ou l'équipement, port 443 par défaut (Equipment.cpp:629 et 663) ; TLS 1.3 imposé sauf `-DSP` (ChannelSC.cpp:466-480) ;
- connexions directes entrantes (`-DC`) : écoute sur l'URI `-DURI` (WebSocketDirectConnect.cpp:158-168).

Certificats BACnet/SC : le certificat client est recherché dans le magasin « MY » de l'ordinateur local, ou de l'utilisateur courant avec `-CU`, par la chaîne `-CN` (ChannelSC.cpp:558-580).

Licence : aucun contrôle de licence n'est effectué par le code de l'interface d'échanges.

## 3. Principe de fonctionnement

### 3.1 Connexion d'un équipement

À la demande de connexion, l'interface :

- lit les paramètres de l'équipement (les paramètres invalides refusent la connexion) ;
- détermine la couche liaison : BACnet/SC si `-SC` est présent, BACnet/IP sinon ;
- localise l'objet Device de l'équipement :
    - avec `-AT ObjectName`, par un Who-Has diffusé sur le nom ;
    - sinon, avec l'adresse IP de la première adresse d'appel de l'équipement si elle est renseignée, ou par un Who-Is diffusé sur le numéro d'instance ;
- lit les propriétés Protocol_Version, Protocol_Revision, Vendor_Identifier (s'il n'a pas été obtenu par I-Am), Max_APDU_Length_Accepted, Segmentation_Supported et, si la segmentation est prise en charge, Max_Segments_Accepted de l'objet Device ;
- si `-MCD` est différent de 0, lit l'heure de l'équipement et lui envoie un TimeSynchronization si l'écart dépasse `-MCD` secondes.

Sources : EventConnect.cpp:49-118, ActionConnect.cpp:50-560.

Le délai d'attente des réponses (APDU timeout) et le nombre de reprises sont ceux des champs « Attente réponse par défaut » et « Nb Reprises » de l'interface d'échanges (minimum appliqué au délai : 10000) ; le délai de segmentation est `-DST` (interface.cpp:678, ServerDeviceObject.cpp:50-51 et 127-140).

Un équipement est déconnecté de manière non sollicitée après `-IT` secondes sans réponse (Equipment.cpp:959-971). L'adresse `?GET_TOPOLOGY` désigne un équipement virtuel, connecté sans échange, réservé à la lecture de la topologie (ActionConnect.cpp:99-102).

### 3.2 Objet Device de l'interface

L'interface d'échanges est elle-même un nœud BACnet : elle expose un objet Device de numéro `-DOI` et de nom `-DON`, qui répond aux requêtes Who-Is, Who-Has, ReadProperty et ReadPropertyMultiple et reçoit les notifications d'événements confirmées et non confirmées (ServerDeviceObject.cpp:147-190).

### 3.3 Lecture et écriture des données

- Lecture d'une donnée : ReadProperty de la propriété décrite par l'adresse de la donnée ; avec `-RR`, la propriété Reliability est lue en même temps.
- Lecture d'un bloc : requêtes ReadPropertyMultiple de `-BMS` données au plus.
- Écriture : WriteProperty d'une seule donnée, avec la priorité `-WP` si elle est renseignée. Une donnée d'entrée/sortie lue en mode périodique n'est pas écrite.

Sources : ActionReadData.cpp:39-93, ActionReadDataProperty.cpp:109-126, ActionWriteData.cpp:39-137.

### 3.4 Historiques sollicités (Trend Log)

L'interface lit la propriété Log_Buffer de l'objet Trend Log désigné par l'adresse de l'historique, à partir de l'horodatage du dernier enregistrement remonté, mémorisé dans le contexte de l'historique :

- équipement de révision de protocole 1.3 ou plus : premier enregistrement par date, puis lecture par numéro de séquence, par paquets de `-HCS` enregistrements ; sans contexte, la date de référence est le 01/01/1970 (jour de la semaine `-HWD`) ;
- révision antérieure : lecture par plage de dates à partir du dernier enregistrement ; les horodatages sont alors traités comme des heures UTC.

Avec `-HFD 1` (défaut), l'enregistrement déjà remonté à la lecture précédente est ignoré. Les enregistrements de type Log_Status et Time_Change sont ignorés.

Sources : ActionReadHistorical.cpp:62-580 et 661-711.

### 3.5 Alarmes et événements non sollicités

À la réception d'une notification d'événement (ConfirmedEventNotification ou UnconfirmedEventNotification), l'interface :

- émet une demande de connexion non sollicitée vers le serveur DevI/O pour l'équipement émetteur s'il est inconnu de l'interface (toujours avec `-FUAC`, jamais avec `-NOUAC`) ;
- écrit un enregistrement dans l'historique non sollicité `UnsolicitedAlarm` (notification de type Alarm) ou `UnsolicitedEvent` (type Event), sauf avec `-NOUAH`. L'enregistrement porte l'adresse de donnée `-OT <type> -ON <instance>` de l'objet émetteur, une valeur booléenne vraie si l'état cible n'est pas Normal, et un état en erreur si l'état cible est Fault.

Par défaut, ce traitement passe par la file d'actions de l'équipement (action de notification entrante) ; `-DINA` rétablit le traitement direct.

Sources : ServerDeviceObject.cpp:575-723, ActionIncomingNotification.cpp.

### 3.6 Fichiers : programmes horaires et topologie

- Programmes horaires (adresse de fichier `PLANNING`) : lecture ou écriture des propriétés Date_List des objets Calendar et Weekly_Schedule, Exception_Schedule et Schedule_Default des objets Schedule, échangées avec le fichier de programmes horaires DevI/O désigné par le champ Rep. Stock. Source (ActionReadFile.cpp:52-65, ActionWriteFile.cpp:52-56, ActionReadPlanning.cpp, ActionWritePlanning.cpp).
- Topologie (adresse de fichier `GET_TOPOLOGY`, sur un équipement d'adresse `?GET_TOPOLOGY`) : Who-Is puis Who-Has diffusés ; le fichier désigné par Rep. Stock. Source reçoit, pour chaque objet Device découvert, son numéro d'instance, son nom et son adresse (ActionGetTopology.cpp:81-110).

![](<Images/BACnet/parametres-fichiers.png>){width=430px}

### 3.7 NAT, BBMD et redirecteur de port

- Mode NAT (`-NAT`) : l'interface est derrière un routeur NAT ; l'adresse de chaque équipement BACnet/IP est préfixée par l'adresse IP publique du routeur de l'équipement suivie de `/`. Les diffusions sont envoyées sous forme de Forwarded-NPDU vers cette adresse. `-NATMAP` permet d'annoncer une adresse publique différente selon la plage d'adresses du routeur distant. `-BNM` traite les équipements qui sont eux-mêmes BBMD derrière un NAT.
- BBMD intégré (`-BBMD`, mode direct) : les diffusions sont aussi relayées vers les BBMD listés dans le fichier `<mnémonique de l'IE>.BBMD.ini` et vers les Foreign Devices enregistrés.
- Redirecteur de port (`-PFW`) : tout le trafic BACnet/IP transite par le service DevIOBACnetPortForward (voir Annexes).

Sources : interface.cpp:541-637, EventConnect.cpp:78-102, DataLinkLayerIP.cpp:42-131, ChannelIP.cpp, NatMap.cpp, Bbmd.cpp.

## 4. Configuration dans DevI/O Studio

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, `-SINGLEWRITE`, etc.)
sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 4.1 Interface d'échanges

![](<Images/BACnet/interface-echanges.png>){width=341px}

- Exécutable associé : `DevIOIEBACnet.exe`.
- Attente réponse par défaut : délai d'attente des réponses BACnet (APDU timeout), en millisecondes ; une valeur inférieure à 10000 est ramenée à 10000 (interface.cpp:678, ServerDeviceObject.cpp:50 et 127-132).
- Nb Reprises : nombre de réémissions d'une requête BACnet sans réponse (ServerDeviceObject.cpp:139-140, ApplicationLayerTsm.cpp:301-315).
- Trace (Écran) : affichage des traces à l'écran (interface.cpp:449).

L'argument commun `-EQS` fait transmettre la liste des équipements à l'interface lors de son initialisation (InterfaceEquipement.c:322, dans l'API DevI/O). L'interface BACnet l'utilise pour ouvrir dès son démarrage les connexions BACnet/SC des équipements déclarés avec `-SC`, sauf ceux qui portent `-NCS` (interface.cpp:871-1027).

Les arguments lus sur la ligne de commande (`-LOG`, `-LOGLEVEL`, `-CSC`, `-R`, `-RD`, `-RC`, `-PC`, `-BSB`, `-HB`) se saisissent dans le champ Argument(s) comme les autres : le serveur DevI/O ajoute ce champ à la ligne de commande de l'interface (InterfaceEquipement.c:268-275).

#### Arguments de l'interface d'échanges

| Option | Valeur par défaut | Description |
|---|---|---|
| `-AT` | `InstanceNumberDec` | Signification du champ Adresse des équipements : ObjectName (Object_Name de l'objet Device), InstanceNumberHex ou InstanceNumberDec (numéro d'instance en hexadécimal ou en décimal), ObjectIdentifierHex ou ObjectIdentifierDec (Object_Identifier complet, qui doit être de type Device). Toute autre valeur fait échouer l'initialisation de l'interface. |
| `-BBMD` | chaîne vide | Active le BBMD intégré, en mode direct uniquement (incompatible avec `-NAT`). La valeur est l'adresse IP (et port, par défaut celui de `-UDP`) de l'interface d'échanges, utilisée comme adresse d'origine des Forwarded-NPDU. La table de diffusion est lue dans le fichier `<mnémonique de l'IE>.BBMD.ini` du répertoire de la base : une adresse `a.b.c.d[:port]` par ligne. Fichier absent : avertissement et table vide. Ligne invalide (ligne vide comprise) : échec de l'initialisation. |
| `-BIND` | chaîne vide | Adresse IPv4 de l'interface réseau locale sur laquelle l'interface d'échanges ouvre son port UDP BACnet/IP. Absent : toutes les interfaces (choix du système). Seule la partie adresse IP est utilisée. |
| `-BMS` | 40 | Nombre maximal de données lues par requête ReadPropertyMultiple lors de la lecture d'un bloc. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Équipement. |
| `-BNM` | sans valeur | Dans les Forwarded-NPDU reçus, ignore l'adresse BACnet encapsulée et utilise l'adresse du paquet UDP reçu. Destiné aux équipements qui font eux-mêmes office de BBMD derrière un NAT et encapsulent leur adresse privée. |
| `-BSB` | 65536 | Taille initiale, en octets, du tampon de réception WebSocket BACnet/SC. Valeur ramenée entre 2000 et 10485760 ; le tampon est agrandi si nécessaire, sans dépasser 10485760 octets. |
| `-BVLC` | 2000 | Taille maximale d'un message BVLC annoncée dans les requêtes de connexion BACnet/SC ; sert aussi de taille de tampon de réception des connexions directes entrantes. |
| `-CN` | chaîne vide | Chaîne recherchée dans le sujet du certificat client BACnet/SC (magasin « MY »). La valeur de l'interface, si elle est renseignée, prévaut sur celle de l'équipement. Lu aussi au niveau : Équipement. |
| `-CSC` | sans valeur | Ferme la connexion BACnet/SC (Hub primaire et Hub de secours) à la déconnexion du dernier équipement qui l'utilise. Placé dans les arguments de l'interface, s'applique à tous les équipements ; placé dans les paramètres d'un équipement, l'active pour cet équipement. Lu aussi au niveau : Équipement. |
| `-CU` | sans valeur | Recherche le certificat client BACnet/SC dans le magasin « MY » de l'utilisateur courant au lieu de celui de l'ordinateur local. Placé dans les arguments de l'interface, s'applique à tous les équipements et active aussi l'acceptation des certificats non fiables (même effet que `-AU`) ; placé dans les paramètres d'un équipement, ne s'applique qu'à lui. Lu aussi au niveau : Équipement. |
| `-DB` | sans valeur | Lors de l'autodécouverte, regroupe les données créées dans le bloc BLOC_DATA (entrée/sortie, paramètre `-SINGLEWRITE`, périodicité `-DDP`) et les données dédiées aux historiques (`-IHDC`) dans le bloc BLOC_HISTO. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Équipement. |
| `-DC` | sans valeur | Accepte les connexions directes BACnet/SC entrantes sur l'URI `-DURI`. Si l'écoute ne peut pas être ouverte, l'initialisation de l'interface échoue. |
| `-DDP` | 1000 | Périodicité affectée aux données et au bloc BLOC_DATA créés par l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Équipement. |
| `-DESC` | sans valeur | Lors de l'autodécouverte, la description des entités créées est construite à partir de la propriété Description de l'objet BACnet (si elle n'est pas vide) au lieu de son Object_Name. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Équipement. |
| `-DHP` | 1000 | Périodicité affectée aux historiques créés par l'autodécouverte lorsqu'ils contiennent une alarme (ils reçoivent alors aussi le paramètre `-ALARMS`). La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Équipement. |
| `-DINA` | sans valeur | Désactive l'action de notification entrante, qui traite la notification dans la file de l'équipement : la demande de connexion non sollicitée est alors émise directement à la réception (comportement antérieur). |
| `-DMS` | 20 | Nombre maximal de propriétés lues par requête ReadPropertyMultiple pendant l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Équipement. |
| `-DOI` | 0xDEF10 (913168) | Numéro d'instance de l'objet Device propre à l'interface d'échanges (0xDEF10 = 913168 par défaut). Cet objet répond aux requêtes Who-Is, Who-Has, ReadProperty et ReadPropertyMultiple et reçoit les notifications d'événements. |
| `-DON` | `DevIO` | Nom (Object_Name) de l'objet Device propre à l'interface d'échanges. |
| `-DSP` | sans valeur | Utilise les protocoles TLS par défaut du système pour les connexions BACnet/SC. Sans cet argument, TLS 1.3 est imposé. |
| `-DSS` | 128 | Longueur maximale des données chaînes de caractères (tableaux de CHAR) créées par l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Équipement. |
| `-DST` | 5000 | Délai en millisecondes de segmentation APDU (APDU_Segment_Timeout) ; une valeur inférieure à 2000 est ramenée à 2000. |
| `-DURI` | `wss://+:443/api/devio/bacnet/sc/direct` | URI d'écoute des connexions directes BACnet/SC entrantes (utilisée si `-DC` est présent). |
| `-FUAC` | sans valeur | Émet la demande de connexion non sollicitée même pour un équipement déjà connu de l'interface d'échanges (sinon seule une notification venant d'un équipement inconnu la déclenche). |
| `-HB` | 300000 | Période en millisecondes d'envoi des messages Heartbeat sur une connexion BACnet/SC ; la valeur 0 désactive le heartbeat. Après deux échecs d'envoi consécutifs, la connexion est fermée. Le délai de réception WebSocket est fixé à cette période plus 30 secondes. |
| `-HCS` | 1000 | Nombre d'enregistrements demandés par requête ReadRange par numéro de séquence lors de la lecture d'un Trend Log (équipements de révision de protocole 1.3 et plus). |
| `-HFD` | 1 | 1 = à la relecture d'un historique, ignore l'enregistrement dont l'horodatage (et le numéro de séquence, s'il est connu) est égal à celui du dernier enregistrement déjà remonté ; 0 = le remonter. Une valeur supérieure à 1 est refusée. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Équipement. |
| `-HWD` | 0 | Jour de la semaine (1 = lundi à 7 = dimanche) placé dans la date de référence 01/01/1970 de la première lecture ReadRange par date d'un Trend Log, faite sans contexte de dernière lecture (équipements de révision de protocole 1.3 et plus). 0 = jour non spécifié. Une valeur supérieure à 7 est refusée. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Équipement. |
| `-IHDC` | sans valeur | Lors de l'autodécouverte, crée pour chaque objet émettant des notifications (Event_Enable et Notify_Type renseignés) une donnée dédiée aux historiques (adresse `-OT`/`-ON`, indicateurs alarme et historique, dans BLOC_HISTO si `-DB`) et y rattache les liens d'historique. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Équipement. |
| `-IT` | 0 | Délai d'inactivité en secondes : sans réponse de l'équipement pendant ce délai, l'interface envoie une déconnexion non sollicitée. 0 = pas de délai. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Équipement. |
| `-LOG` | sans valeur | Active la journalisation de l'interface d'échanges dans un fichier journal (DevIOScreenMsgLog). |
| `-LOGLEVEL` | 1 | Niveau de détail des traces : 0 = requêtes DevI/O, 1 = requêtes BACnet, 2 = couche Application, 3 = couche Network, 4 = couche DataLink. Une trace de niveau supérieur n'est pas affichée, sauf les messages d'erreur (rouges), toujours affichés. Une valeur non numérique fait échouer le lancement de l'interface. |
| `-MCD` | 0 | Écart maximal en secondes toléré entre l'horloge de l'équipement (Local_Date, Local_Time) et celle du poste DevI/O, vérifié à la connexion ; au-delà, un TimeSynchronization est envoyé à l'équipement. La valeur 0 désactive le contrôle. |
| `-NAT` | chaîne vide | Adresse IP publique (et port, par défaut celui de `-UDP`) sous laquelle l'interface d'échanges est vue derrière un routeur NAT, au format `a.b.c.d[:port]` (port décimal ou hexadécimal préfixé par 0x). Sa présence active le mode NAT : l'adresse de chaque équipement BACnet/IP doit alors être préfixée par l'adresse IP publique du routeur NAT de l'équipement suivie de `/`. Incompatible avec `-BBMD`. |
| `-NATMAP` | sans valeur | En mode NAT uniquement : charge le fichier `<mnémonique de l'IE>_NatMap.dvo` du répertoire de la base. Chaque ligne `a.b.c.d/n=adresse[:port]` associe une plage d'adresses (filtre et nombre de bits du masque) à l'adresse publique annoncée dans les Forwarded-NPDU envoyés vers les équipements dont l'adresse NAT appartient à la plage ; à défaut, l'adresse de `-NAT` est utilisée. Fichier absent : avertissement et table vide. Ligne invalide : échec de l'initialisation. |
| `-NIP` | sans valeur | Désactive BACnet/IP : le port UDP n'est pas ouvert ; seules les communications BACnet/SC sont possibles. |
| `-NOEVS` | sans valeur | Lors de l'autodécouverte, ne crée pas de donnée Event_State pour les objets Trend Log. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Équipement. |
| `-NOUAC` | sans valeur | N'émet aucune demande de connexion non sollicitée vers le serveur DevI/O à la réception d'une notification d'événement. |
| `-NOUAH` | sans valeur | N'écrit pas les historiques non sollicités (UnsolicitedAlarm, UnsolicitedEvent) à la réception d'une notification d'événement ; la demande de connexion non sollicitée reste émise (sauf `-NOUAC`). |
| `-NOWSD` | sans valeur | À l'écriture d'un programme horaire, n'écrit pas la propriété Schedule_Default (équipements où elle est en lecture seule). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Équipement. |
| `-NPDU` | 2000 | Taille maximale d'un message NPDU annoncée dans les requêtes de connexion BACnet/SC. |
| `-PC` | 10 | Nombre de messages WebSocket consécutifs de moins de 4 octets (non BACnet/SC) au-delà duquel la réception d'un message vide est traitée comme une fermeture de la connexion BACnet/SC (déconnexion non sollicitée des équipements concernés). |
| `-PFW` | chaîne vide | Adresse IP (et port, par défaut celui de `-UDP`) du redirecteur de port DevIOBACnetPortForward. Si présent, tout le trafic BACnet/IP (unicast et diffusion) transite par ce redirecteur, auprès duquel l'interface s'enregistre toutes les 25 secondes (voir Annexes). |
| `-PRIO` | sans valeur | Traite les actions en attente sur un équipement (lectures, écritures, historiques) selon la priorité de la requête DevI/O, au lieu de l'ordre d'arrivée. |
| `-PWSZ` | 1 | Proposed Window Size (nombre de segments envoyés avant acquittement) des requêtes confirmées, ramené entre 1 et 127. La valeur de l'équipement remplace celle de l'interface pour les requêtes vers cet équipement ; celle de l'interface sert aussi aux réponses de l'objet Device de l'interface. Lu aussi au niveau : Équipement. |
| `-R` | sans valeur | Rend illimité le nombre de tentatives de reconnexion BACnet/SC : `-RC` est alors ignoré. |
| `-RBT` | 30000 | Durée en millisecondes pendant laquelle un réseau BACnet distant est considéré occupé après un message Router-Busy-To-Network ou un rejet « routeur occupé ». |
| `-RC` | 1 | Nombre maximal de tentatives de reconnexion BACnet/SC (compteur remis à zéro après une connexion réussie). Ignoré si `-R` est présent ; la valeur 0 rend le nombre de tentatives illimité. |
| `-RD` | 30000 | Délai en millisecondes avant une nouvelle tentative de connexion à un Hub BACnet/SC après un échec ou une coupure. La valeur 0 désactive la reconnexion automatique. |
| `-RSDP` | sans valeur | À la relecture d'un programme horaire, une valeur égale à Schedule_Default ouvre une période comme les autres valeurs ; sans cet argument, elle termine la période précédente (seule la valeur NULL ramène à Schedule_Default). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Équipement. |
| `-UDP` | 0xBAC0 (47808) | Port UDP local de BACnet/IP (0xBAC0 = 47808 par défaut). Sert aussi de port par défaut des adresses `-NAT`, `-BBMD`, `-PFW`, des lignes des fichiers NAT et BBMD et de l'adresse IP d'un équipement. |
| `-UUID` | `b7a15e4b-aa18-4a40-938e-cb6a22a079bd` | UUID (Device UUID) du nœud BACnet/SC de l'interface d'échanges, transmis dans les requêtes de connexion BACnet/SC. La chaîne est convertie par paires de caractères hexadécimaux. |
| `-VCMD` | sans valeur | Lors de l'autodécouverte, crée la Present_Value des objets Value (Analog Value, Binary Value, Multi-State Value) en entrée/sortie (écriture avec `-WP 16`) même sans propriété Relinquish_Default. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Équipement. |
| `-VWD` | sans valeur | Comme `-VCMD`, mais la Present_Value créée est écrite sans priorité (pas de `-WP`). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Équipement. |

### 4.2 Équipements

![](<Images/BACnet/equipement.png>){width=401px}

Adresse de l'équipement, selon l'argument `-AT` de l'interface (interface.cpp:504-539, ActionConnect.cpp:182-209) :

| Valeur de `-AT` | Contenu du champ Adresse |
|---|---|
| InstanceNumberDec (défaut) | numéro d'instance de l'objet Device, en décimal |
| InstanceNumberHex | numéro d'instance de l'objet Device, en hexadécimal |
| ObjectIdentifierDec | Object_Identifier de l'objet Device, en décimal |
| ObjectIdentifierHex | Object_Identifier de l'objet Device, en hexadécimal |
| ObjectName | Object_Name de l'objet Device |

En mode NAT (`-NAT`), l'adresse d'un équipement BACnet/IP est obligatoirement précédée de l'adresse IP publique du routeur NAT de l'équipement et de `/`, par exemple `203.0.113.10/12345` ; ce préfixe est refusé hors mode NAT (EquipmentId.cpp, EventConnect.cpp:78-102).

L'adresse `?GET_TOPOLOGY` désigne l'équipement virtuel de lecture de la topologie (ActionConnect.cpp:99-102).

Adresses d'appel de l'équipement (appels sortants), formats acceptés : `-TCP S <adresse> [<port>]`, `<adresse>:<port>` ou `<adresse>` (Equipment.cpp:582-681) :

- équipement BACnet/IP : la première adresse d'appel donne l'adresse IP et le port (par défaut celui de `-UDP`) de l'équipement, utilisés à la place d'un Who-Is lorsque `-AT` ne vaut pas ObjectName ;
- équipement BACnet/SC (`-SC`) : la première adresse d'appel désigne le Hub primaire (ou le point de terminaison direct avec `-SC D`), la deuxième le Hub de secours ; le port par défaut est 443 et `-PATH` est ajouté à l'adresse.

Les champs Délai Max de session, Délai inactivité, Attente réponse par défaut et Nb Reprises de l'équipement ne sont pas lus par l'interface d'échanges : le délai d'inactivité se règle par `-IT`.

#### Arguments de l'équipement

| Option | Valeur par défaut | Description |
|---|---|---|
| `-AOBO` | sans valeur | Lit la propriété Object_List de l'objet Device élément par élément (taille puis chaque indice) au lieu d'une seule requête, pour l'autodécouverte et la lecture des programmes horaires. |
| `-AU` | sans valeur | Accepte un certificat de serveur BACnet/SC émis par une autorité inconnue ou dont le nom commun ne correspond pas. Lu uniquement dans les paramètres de l'équipement (dans les arguments de l'interface, c'est `-CU` qui produit cet effet). |
| `-BMS` | 40 | Nombre maximal de données lues par requête ReadPropertyMultiple lors de la lecture d'un bloc. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Interface. |
| `-CN` | chaîne vide | Chaîne recherchée dans le sujet du certificat client BACnet/SC (magasin « MY »). La valeur de l'interface, si elle est renseignée, prévaut sur celle de l'équipement. Lu aussi au niveau : Interface. |
| `-CSC` | sans valeur | Ferme la connexion BACnet/SC (Hub primaire et Hub de secours) à la déconnexion du dernier équipement qui l'utilise. Placé dans les arguments de l'interface, s'applique à tous les équipements ; placé dans les paramètres d'un équipement, l'active pour cet équipement. Lu aussi au niveau : Interface. |
| `-CU` | sans valeur | Recherche le certificat client BACnet/SC dans le magasin « MY » de l'utilisateur courant au lieu de celui de l'ordinateur local. Placé dans les arguments de l'interface, s'applique à tous les équipements et active aussi l'acceptation des certificats non fiables (même effet que `-AU`) ; placé dans les paramètres d'un équipement, ne s'applique qu'à lui. Lu aussi au niveau : Interface. |
| `-DB` | sans valeur | Lors de l'autodécouverte, regroupe les données créées dans le bloc BLOC_DATA (entrée/sortie, paramètre `-SINGLEWRITE`, périodicité `-DDP`) et les données dédiées aux historiques (`-IHDC`) dans le bloc BLOC_HISTO. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Interface. |
| `-DDP` | 1000 | Périodicité affectée aux données et au bloc BLOC_DATA créés par l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Interface. |
| `-DESC` | sans valeur | Lors de l'autodécouverte, la description des entités créées est construite à partir de la propriété Description de l'objet BACnet (si elle n'est pas vide) au lieu de son Object_Name. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Interface. |
| `-DHP` | 1000 | Périodicité affectée aux historiques créés par l'autodécouverte lorsqu'ils contiennent une alarme (ils reçoivent alors aussi le paramètre `-ALARMS`). La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Interface. |
| `-DMS` | 20 | Nombre maximal de propriétés lues par requête ReadPropertyMultiple pendant l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Interface. |
| `-DSS` | 128 | Longueur maximale des données chaînes de caractères (tableaux de CHAR) créées par l'autodécouverte. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Interface. |
| `-HFD` | 1 | 1 = à la relecture d'un historique, ignore l'enregistrement dont l'horodatage (et le numéro de séquence, s'il est connu) est égal à celui du dernier enregistrement déjà remonté ; 0 = le remonter. Une valeur supérieure à 1 est refusée. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Interface. |
| `-HWD` | 0 | Jour de la semaine (1 = lundi à 7 = dimanche) placé dans la date de référence 01/01/1970 de la première lecture ReadRange par date d'un Trend Log, faite sans contexte de dernière lecture (équipements de révision de protocole 1.3 et plus). 0 = jour non spécifié. Une valeur supérieure à 7 est refusée. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Interface. |
| `-IHDC` | sans valeur | Lors de l'autodécouverte, crée pour chaque objet émettant des notifications (Event_Enable et Notify_Type renseignés) une donnée dédiée aux historiques (adresse `-OT`/`-ON`, indicateurs alarme et historique, dans BLOC_HISTO si `-DB`) et y rattache les liens d'historique. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Interface. |
| `-IT` | 0 | Délai d'inactivité en secondes : sans réponse de l'équipement pendant ce délai, l'interface envoie une déconnexion non sollicitée. 0 = pas de délai. La valeur de l'équipement remplace celle de l'interface. Lu aussi au niveau : Interface. |
| `-NCS` | sans valeur | Avec `-EQS`, ne pas ouvrir la connexion BACnet/SC de cet équipement au démarrage de l'interface d'échanges. |
| `-NOEVS` | sans valeur | Lors de l'autodécouverte, ne crée pas de donnée Event_State pour les objets Trend Log. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Interface. |
| `-NOWSD` | sans valeur | À l'écriture d'un programme horaire, n'écrit pas la propriété Schedule_Default (équipements où elle est en lecture seule). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Interface. |
| `-PATH` | chaîne vide | Chemin ajouté après `adresse:port` pour former l'URL BACnet/SC du Hub (ou du point de terminaison direct). |
| `-PWSZ` | 1 | Proposed Window Size (nombre de segments envoyés avant acquittement) des requêtes confirmées, ramené entre 1 et 127. La valeur de l'équipement remplace celle de l'interface pour les requêtes vers cet équipement ; celle de l'interface sert aussi aux réponses de l'objet Device de l'interface. Lu aussi au niveau : Interface. |
| `-RSDP` | sans valeur | À la relecture d'un programme horaire, une valeur égale à Schedule_Default ouvre une période comme les autres valeurs ; sans cet argument, elle termine la période précédente (seule la valeur NULL ramène à Schedule_Default). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Interface. |
| `-SC` | chaîne vide | Rend l'équipement BACnet/SC : l'adresse d'appel 1 de l'équipement donne le Hub primaire et l'adresse d'appel 2 le Hub de secours (port 443 par défaut, suivi de `-PATH`). Valeurs : D = connexion directe au point de terminaison de l'adresse d'appel, R = recherche via le Hub des URI de connexion directe de l'équipement puis connexion directe, toute autre valeur = connexion via le Hub. |
| `-VCMD` | sans valeur | Lors de l'autodécouverte, crée la Present_Value des objets Value (Analog Value, Binary Value, Multi-State Value) en entrée/sortie (écriture avec `-WP 16`) même sans propriété Relinquish_Default. Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Interface. |
| `-VWD` | sans valeur | Comme `-VCMD`, mais la Present_Value créée est écrite sans priorité (pas de `-WP`). Actif s'il est présent dans les arguments de l'interface ou dans les paramètres de l'équipement. Lu aussi au niveau : Interface. |

#### Mots-clés de l'adresse de l'équipement

Sans objet.

### 4.3 Blocs

Un bloc est lu par requêtes ReadPropertyMultiple, chaque donnée étant décrite par sa propre adresse ; l'écriture par bloc n'est pas prise en charge (ActionReadData.cpp:83-88, ActionWriteData.cpp:57-63). L'autodécouverte crée le bloc BLOC_DATA avec le paramètre commun `-SINGLEWRITE` (ActionDiscovery.cpp:1951-1958).

#### Arguments des blocs

Sans objet.

#### Mots-clés de l'adresse des blocs

Sans objet.

### 4.4 Données

![](<Images/BACnet/entrees-sorties.png>){width=390px}

L'adresse d'une donnée désigne une propriété d'un objet BACnet : `-OT <type d'objet> -ON <numéro d'instance> -PI <propriété> [-PAI <indice>]`. Les paramètres portent le type de la propriété et les options de lecture et d'écriture : `-PT <type> [-WP <priorité>] [-RR]`. Exemple, Present_Value de l'Analog Input 3 : adresse `-OT 0 -ON 3 -PI 85`, paramètres `-PT Real -RR` (ActionReadWriteData.cpp:47-101, ActionDiscovery.cpp:136-148 et 260-282).

Types de propriété (`-PT`) et format de la donnée DevI/O (DataDevIO.h:66-83, DataDevIO.cpp:160-358) :

| `-PT` | Format de la donnée |
|---|---|
| Boolean, UnsignedInteger, SignedInteger, Real, Double | numérique |
| CharacterString | chaîne (tableau), codée en ISO-8859-1 |
| BACnetBinaryPV, BACnetEventState, BACnetLifeSafetyState, BACnetLifeSafetyMode, BACnetProgramState, BACnetProgramRequest, BACnetProgramError | numérique (valeur de l'énumération) ou chaîne (libellé) |

Objets et propriétés créés par l'autodécouverte (valeurs numériques de `-OT` et `-PI` : DataTypes.h:666-995 ; propriétés : ActionDiscovery.cpp) :

| Objet | `-OT` | Propriétés (`-PI`) |
|---|---|---|
| Analog Input, Analog Output, Analog Value | 0, 1, 2 | Present_Value (85), Event_State (36) |
| Binary Input, Binary Output, Binary Value | 3, 4, 5 | Present_Value (85), Event_State (36) |
| Calendar | 6 | Present_Value (85) |
| Command | 7 | Present_Value (85), In_Process (47), All_Writes_Successful (9) |
| Event Enrollment | 9 | Event_State (36) |
| Loop | 12 | Present_Value (85), Event_State (36), Controlled_Variable_Value (21), Setpoint (108) |
| Multi-State Input, Multi-State Output, Multi-State Value | 13, 14, 19 | Present_Value (85), Event_State (36) |
| Program | 16 | Program_State (92), Program_Change (90), Reason_For_Halt (100), Description_Of_Halt (29), Program_Location (91) |
| Averaging | 18 | Minimum_Value (136), Average_Value (125), Variance_Value (151), Maximum_Value (135) |
| Trend Log | 20 | Event_State (36), sauf `-NOEVS` |
| Life Safety Point, Life Safety Zone | 21, 22 | Present_Value (85), Event_State (36), Tracking_Value (164), Mode (160) |
| Accumulator | 23 | Present_Value (85), Event_State (36) |
| Pulse Converter | 24 | Present_Value (85), Event_State (36), Adjust_Value (176), Count (177) |

#### Paramètres des données

| Option | Valeur par défaut | Description |
|---|---|---|
| `-PT` | aucune | Type BACnet de la propriété : Boolean, UnsignedInteger, SignedInteger, Real, Double, CharacterString, BACnetBinaryPV, BACnetEventState, BACnetLifeSafetyState, BACnetLifeSafetyMode, BACnetProgramState, BACnetProgramRequest, BACnetProgramError. Obligatoire dans les paramètres d'une donnée ; dans l'adresse donnée(s) d'un lien d'historique `-HV`, type de la valeur enregistrée. Lu aussi au niveau : Adresse de donnée. |
| `-RR` | sans valeur | Lit aussi la propriété Reliability de l'objet : la donnée passe en erreur si elle ne vaut pas NoFaultDetected. Dans l'adresse donnée(s) d'un lien d'historique `-HV`, met en erreur les enregistrements dont l'indicateur Fault est positionné. Lu aussi au niveau : Adresse de donnée. |
| `-WP` | aucune | Priorité d'écriture (1 à 16) transmise dans la requête WriteProperty. Absent : la requête est émise sans priorité. L'autodécouverte positionne `-WP 16` sur les données inscriptibles. |

#### Mots-clés de l'adresse des données

| Option | Valeur par défaut | Description |
|---|---|---|
| `-HA` | sans valeur | Dans l'adresse donnée(s) d'un lien d'historique sollicité : l'item reçoit l'indicateur InAlarm du statut de chaque enregistrement. |
| `-HV` | sans valeur | Dans l'adresse donnée(s) d'un lien d'historique sollicité : l'item reçoit la valeur des enregistrements du Trend Log (type donné par `-PT`). |
| `-HVA` | sans valeur | Avec `-HV` : les enregistrements de valeur sont remontés comme des alarmes (type d'enregistrement alarme au lieu de mesure). |
| `-ON` | aucune | Numéro d'instance de l'objet BACnet. Obligatoire dans l'adresse d'une donnée ; dans le champ Adresse d'un historique sollicité, numéro d'instance du Trend Log à lire. Lu aussi au niveau : Historique. |
| `-OT` | aucune | Type de l'objet BACnet (BACnetObjectType, valeur numérique). Obligatoire dans l'adresse d'une donnée. |
| `-PAI` | aucune | Indice de tableau de la propriété (facultatif). |
| `-PI` | aucune | Identifiant de la propriété BACnet (BACnetPropertyIdentifier, valeur numérique). Obligatoire dans l'adresse d'une donnée. |
| `-PT` | aucune | Type BACnet de la propriété : Boolean, UnsignedInteger, SignedInteger, Real, Double, CharacterString, BACnetBinaryPV, BACnetEventState, BACnetLifeSafetyState, BACnetLifeSafetyMode, BACnetProgramState, BACnetProgramRequest, BACnetProgramError. Obligatoire dans les paramètres d'une donnée ; dans l'adresse donnée(s) d'un lien d'historique `-HV`, type de la valeur enregistrée. Lu aussi au niveau : Donnée. |
| `-RR` | sans valeur | Lit aussi la propriété Reliability de l'objet : la donnée passe en erreur si elle ne vaut pas NoFaultDetected. Dans l'adresse donnée(s) d'un lien d'historique `-HV`, met en erreur les enregistrements dont l'indicateur Fault est positionné. Lu aussi au niveau : Donnée. |

### 4.5 Historiques et alarmes

![](<Images/BACnet/historique.png>){width=360px}

Historique sollicité (Trend Log) : le champ Adresse de l'historique contient `-ON <numéro d'instance du Trend Log>`. Les liens d'historique (au plus deux) portent dans leur adresse donnée(s) :

- lien valeur : `-HV -PT <type> [-RR] [-HVA]` ;
- lien alarme : `-HA`.

![](<Images/BACnet/historique-2.png>){width=340px}

Historiques non sollicités : le champ Adresse de l'historique vaut `UnsolicitedAlarm` (notifications de type Alarm) ou `UnsolicitedEvent` (notifications de type Event). L'adresse donnée(s) de chaque lien est `-OT <type d'objet> -ON <numéro d'instance>` de l'objet émetteur, adresse portée par les enregistrements écrits par l'interface (ServerDeviceObject.cpp:692-697) et par les liens créés par l'autodécouverte (ActionDiscovery.cpp:136-141 et 435-457). La donnée liée reçoit une valeur booléenne. Une lecture sollicitée de ces historiques ne renvoie aucune donnée (ActionReadHistorical.cpp:70-86).

Le paramètre `-ALARMS` d'un historique est un paramètre commun interprété par le serveur DevI/O (DevIoKit.h:144, readwriteHisto.c:2049) ; l'autodécouverte le place sur les historiques qui contiennent une alarme (ActionDiscovery.cpp:1430-1435).

#### Paramètres des historiques

| Option | Valeur par défaut | Description |
|---|---|---|
| `-ON` | aucune | Numéro d'instance de l'objet BACnet. Obligatoire dans l'adresse d'une donnée ; dans le champ Adresse d'un historique sollicité, numéro d'instance du Trend Log à lire. Lu aussi au niveau : Adresse de donnée. |

### 4.6 Arguments à classer

#### Arguments dont le niveau n'est pas établi par le code

Sans objet.

## 5. Autodécouverte et autoconfiguration

L'autodécouverte d'un équipement connecté (ActionDiscovery.cpp:1622-1977) :

- lit Model_Name, Firmware_Revision et Object_List de l'objet Device (Object_List élément par élément avec `-AOBO`), puis les propriétés des objets pris en charge, par requêtes ReadPropertyMultiple de `-DMS` propriétés au plus ;
- renseigne la version logicielle de l'équipement avec le modèle, la révision du micrologiciel et la version de protocole ;
- crée les données des objets (paragraphe 4.4) : périodicité `-DDP`, chaînes de longueur `-DSS`, `-WP 16` sur les données inscriptibles, `-RR` si l'objet possède la propriété Reliability, description issue de Object_Name ou, avec `-DESC`, de Description ;
- crée un historique par Trend Log dont l'objet enregistré a été découvert, avec ses liens valeur et alarme (périodicité `-DHP` et paramètre `-ALARMS` s'il contient une alarme) ;
- crée les historiques non sollicités `UnsolicitedAlarm` et `UnsolicitedEvent` pour les objets qui émettent des notifications ;
- crée les blocs BLOC_DATA et BLOC_HISTO avec `-DB`, et le fichier `PLANNING` nommé « Planning ».

Les arguments qui pilotent l'autodécouverte (`-AOBO`, `-DB`, `-DDP`, `-DESC`, `-DHP`, `-DMS`, `-DSS`, `-IHDC`, `-NOEVS`, `-VCMD`, `-VWD`) figurent dans les tableaux des paragraphes 4.1 et 4.2.

#### Arguments d'autodécouverte

Sans objet.

## 6. Statistiques et variables internes

Sans objet.

## 7. Diagnostic

Traces :

- `-LOG` : journalisation dans un fichier journal ;
- `-LOGLEVEL` : niveau de détail ; les messages d'erreur sont toujours affichés (Logger.cpp:29).

| `-LOGLEVEL` | Traces affichées |
|---|---|
| 0 | requêtes DevI/O |
| 1 | requêtes BACnet |
| 2 | couche Application BACnet |
| 3 | couche Network BACnet |
| 4 | couche DataLink BACnet |

Messages d'erreur émis par le code (extraits) :

| Message | Cause |
|---|---|
| `Bad parameter` | argument de l'interface invalide : l'initialisation échoue (interface.cpp:453-774) |
| `Bad parameter: -NAT and -BBMD are mutually exclusive` | `-NAT` et `-BBMD` renseignés ensemble (interface.cpp:611-617) |
| `Warning: Can't read file ... Creating an empty nat map instead.` | fichier `_NatMap.dvo` absent (NatMap.cpp:40-42) |
| `Warning: Can't read file ... Creating an empty broadcast distribution table instead.` | fichier `.BBMD.ini` absent (Bbmd.cpp:42-46) |
| `HTTP Listener failed (Code ...)` | écoute des connexions directes `-DC` impossible (interface.cpp:836-842) |
| `Equipment(...) must provide a NAT IP when in NAT mode` | adresse d'équipement sans préfixe NAT en mode NAT (EventConnect.cpp:78-87) |
| `Equipment(...) must not provide a NAT IP when not in NAT mode` | préfixe NAT hors mode NAT (EventConnect.cpp:89-98) |
| `Equipment(...): Bad parameters` | paramètre d'équipement invalide (Equipment.cpp:261-429) |
| `No answer from device object` | aucune réponse au Who-Is ou au Who-Has de connexion (ActionConnect.cpp:578-588) |
| `Historical with more than two items is not supported` | historique sollicité avec plus de deux liens (ActionReadHistorical.cpp:88-95) |
| `Bloc writing is not supported` | écriture portant sur plusieurs données (ActionWriteData.cpp:57-63) |
| `ChannelIP: no answer from port forwarder` | pas de réponse du redirecteur `-PFW` (ChannelIP.cpp:91-92) |
| `another server ... is already registered to port forwarder` | redirecteur déjà utilisé par un autre serveur DevI/O (ChannelIP.cpp:259-265) |

## 8. Exemples

Arguments d'une interface en mode NAT avec fichier de correspondance et traces BACnet : `-LOG -LOGLEVEL 1 -NAT 198.51.100.20 -NATMAP`.

Ligne du fichier `<mnémonique de l'IE>_NatMap.dvo` : `10.12.0.0/16=10.15.148.25` annonce l'adresse publique 10.15.148.25 aux équipements dont l'adresse NAT appartient à 10.12.0.0/16 (NatMap.cpp:50-73).

Équipement BACnet/SC joint par un Hub : paramètres `-SC H -PATH /hub`, première adresse d'appel `hub1.example:443`, deuxième adresse d'appel `hub2.example` (port 443 par défaut).

Donnée Present_Value d'un Binary Output 2 commandée en priorité 8 : adresse `-OT 4 -ON 2 -PI 85`, paramètres `-PT BACnetBinaryPV -WP 8`.

## 9. Annexes

### 9.1 Redirecteur de port BACnetPortForward

Le redirecteur de port permet à deux serveurs DevI/O redondés de joindre les équipements BACnet/IP par une adresse IP unique : seul le serveur enregistré auprès du redirecteur reçoit et émet le trafic BACnet/IP.

![](<Images/BACnet/redondace-serveur-dev-i.png>){width=318px}

Installation : le kit `setup_DevIOBACnetPortForward` installe `DevIOBACnetPortForward.exe` et crée un service Windows par port choisi parmi 0xBAC0 (47808, coché par défaut), 0xBAC1 (47809) et 0xBAC2 (47810), nommés DevIOBACnetPortForward0, 1 et 2 (setup_DevIOBACnetPortForward.iss).

![](<Images/BACnet/serveur-redirection-port.png>){width=374px}

**Remarque** : cette capture est antérieure au kit DevI/O 17.5, qui propose aussi le port 0xBAC2.

Le kit demande ensuite l'adresse IPv4 de l'interface réseau à utiliser ; laissée vide, le système choisit l'interface.

![](<Images/BACnet/serveur-redirection-port-2.png>){width=374px}

Arguments du service (PortForward.cpp:36-37 et 51-75) :

| Option | Valeur par défaut | Description |
|---|---|---|
| `-UDP` | 0xBAC0 (47808) | port UDP BACnet/IP redirigé |
| `-BIND` | chaîne vide | adresse IPv4 de l'interface réseau locale ; vide : toutes les interfaces |

Fonctionnement (PortForward.cpp:126-215, ChannelIP.cpp:376-385) :

- chaque serveur DevI/O configuré avec `-PFW <adresse du redirecteur>[:port]` s'enregistre auprès du redirecteur toutes les 25 secondes ;
- le redirecteur n'accepte qu'un serveur enregistré à la fois et refuse les autres tant que l'enregistrement n'a pas expiré ;
- les paquets BACnet/IP reçus des équipements sont relayés au serveur enregistré ; les paquets unicast et les diffusions du serveur sont émis vers les équipements.

**Attention** : les ports redirigés ne doivent pas être ouverts par une autre application sur le poste du redirecteur.
