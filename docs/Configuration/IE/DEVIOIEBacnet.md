# DevIOIEBacnet

## Introduction

L'interface **DevIOIEBACnet** implémente le protocole **BACnet** (Building Automation and Control networks), standard international ISO 16484-5 dédié à l'automatisation des bâtiments. Elle permet l'interopérabilité avec des équipements de gestion technique (CVC, éclairage, sécurité, etc.) de différents fabricants.

Cette interface permet :

- la découverte des stations du réseau (par diffusion `Who-Is` / `I-Am`) ;
- l'autoconfiguration d'une station, identifiée par son nom, son numéro d'instance ou son numéro d'objet (avec ou sans adresse IP connue) ;
- la lecture et l'écriture des données temps réel configurées ;
- la lecture des historiques (`Trend Log`) ;
- la lecture et l'écriture des programmes horaires (`Calendar`, `Schedule`) ;
- la réception d'alarmes et d'événements non sollicités.

**Compatibilité et fonctions supportées :**

| Fonction | Support |
|---|:---:|
| BACnet/IP | x |
| Découverte réseau | x |
| Auto-configuration | x |
| Historiques `Trend Log` | x |
| Programmes horaires | x |
| Alarmes/événements non sollicités | x |
| NAT / multi-NAT | x |
| BBMD intégré | x |
| Redondance via serveur de redirection de port | x |
| BACnet/SC | x — *voir note en fin de document* |

**Prérequis :**

- Dev I/O installé sur un environnement Windows compatible.
- Équipements compatibles BACnet/IP.
- Accès réseau entre le serveur Dev I/O et les équipements.
- Autorisation réseau sur le port UDP BACnet `0xBAC0` (`47808`), ou le port configuré.

**Cas d'usage typiques :** supervision GTB/CVC/éclairage/sûreté, lecture/écriture de propriétés BACnet, collecte d'historiques `Trend Log`, import/export de plannings, réception d'alarmes non sollicitées.

### Principe de fonctionnement

Au démarrage, un équipement BACnet émet un message `Who-Is` en diffusion. Les équipements déjà connectés répondent par `I-Am`, ce qui permet de reconstituer la topologie réseau (adresse IP + numéro d'instance de chaque `Device`). Une requête `Who-Has` / réponses `I-Have` permet ensuite de collecter les noms publics des équipements.

Après découverte de l'objet `Device` d'un équipement, l'accès aux autres objets s'effectue en point-à-point, par lecture ou écriture de propriétés.

> L'interface BACnet n'utilise pas d'interface canal Dev I/O classique : le nombre de canaux est `0`.

---

## Configuration

### 1. Déclaration de l'interface d'échanges (`IE_BACNET`)

**Étapes :**

1. Ouvrir le projet avec **Dev I/O Studio**.
2. Réaliser l'**import base binaire** si nécessaire.
3. Basculer le projet en **lecture/écriture**.
4. Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échange**.

> **Attention :** le service Dev I/O doit être **arrêté** avant toute modification.

**Propriétés :**

| Champ | Valeur |
|---|---|
| Mnémonique | libre, ex. `IE_BACNET` |
| Carte | `CARTE_UC` |
| Description | libre (optionnel) |
| Exécutable | `DevIOIEBACnet.exe` |
| Services empilés | `3` (par défaut) |
| Version, Adresse esclave, Attente réponse, Réessais | non utilisés |

**Arguments principaux :**

| Argument | Commentaire |
|---|---|
| `-LOG` | Active les traces de fonctionnement |
| `-LOGLEVEL <0..4>` | Niveau de détail des traces (voir tableau ci-dessous) |
| `-UDP <port>` | Port UDP BACnet, par défaut `0xBAC0` |
| `-RBT <ms>` | Temps pendant lequel un routeur BACnet est considéré occupé (par défaut : `30000`) |
| `-HCS <nombre>` | Nombre d'enregistrements lus par requête `ReadRange` (par défaut : `1000`) |
| `-IT <ms>` | Inactivité maximum avant déconnexion non sollicitée ; `0` = infini |
| `-PWSZ <nombre>` | `Proposed Window Size` (nombre de trames envoyées avant acquittement) |
| `-DDP <ms>` | Périodicité des données auto-découvertes (par défaut : `1000`) |
| `-DHP <ms>` | Périodicité des historiques d'alarme auto-découverts (par défaut : `1000`) |
| `-DSS <nombre>` | Taille des chaînes auto-découvertes (par défaut : `128`) |
| `-AT <type>` | Définit comment interpréter le champ `Adresse` des équipements (voir plus bas) |
| `-DOI <nombre>` | Numéro d'instance du `Device Object` de l'interface (par défaut : `0xDEF10`) |
| `-DON <texte>` | Nom du `Device Object` de l'interface (par défaut : `DevIO`) |
| `-DB` | Auto-découverte des données BACnet dans un bloc `BLOC_DATA` |
| `-BMS <nombre>` | Nombre de propriétés lues simultanément dans le bloc temps réel (par défaut : `40`) |
| `-DMS <nombre>` | Nombre de propriétés lues simultanément lors de l'auto-découverte (par défaut : `20`) |
| `-BIND <ip>` | Force l'interface réseau locale à utiliser |

> Les arguments liés au NAT, au BBMD, à la redondance et à BACnet/SC sont détaillés dans les sections « Détails techniques » et « BACnet/SC » plus bas.

**Niveaux de trace (`-LOGLEVEL`) :**

| Valeur | Niveau de détail |
|:---:|---|
| `0` | Requêtes Dev I/O |
| `1` | Requêtes BACnet |
| `2` | Couche BACnet Application |
| `3` | Couche BACnet Network |
| `4` | Couche BACnet DataLink |

**Types d'adresse d'équipement (`-AT`) :**

| Valeur `-AT` | Champ BACnet correspondant |
|---|---|
| non renseigné | Numéro d'instance de `Object_Identifier`, en décimal |
| `ObjectName` | `Object_Name` |
| `InstanceNumberHex` | Numéro d'instance de `Object_Identifier`, en hexadécimal |
| `InstanceNumberDec` | Numéro d'instance de `Object_Identifier`, en décimal |
| `ObjectIdentifierHex` | `Object_Identifier` complet, en hexadécimal |
| `ObjectIdentifierDec` | `Object_Identifier` complet, en décimal |

### 2. Déclaration d'un modèle d'équipement

**Étapes :**

1. Ouvrir le projet avec **Dev I/O Studio** (si ce n'est pas déjà fait).
2. Réaliser l'**import base binaire** si nécessaire.
3. Basculer le projet en **lecture/écriture**.
4. Clic droit sur l'interface d'échanges **`IE_BACNET`** créée précédemment → **Nouvel équipement**.

> **Attention :** le service Dev I/O doit être **arrêté** avant toute modification.

**Propriétés :**

| Champ | Valeur |
|---|---|
| Mnémonique | libre, nom logique de l'équipement |
| Description | libre (optionnel) |
| Adresse | identifiant BACnet, selon `-AT` (voir ci-dessus) |
| Paramètres | paramètres BACnet de l'équipement (voir ci-dessous) |
| Canaux | non utilisés pour BACnet |
| Délai d'inactivité, délai max de session, attente réponse, réessais | non utilisés |

**Adresse d'équipement — exemples :**

- `12345` (numéro d'instance en décimal, cas par défaut)
- `CTA_BAT_A` (avec `-AT ObjectName`)
- `?GET_TOPOLOGY` (équipement virtuel utilisé pour lire la topologie réseau)

**Arguments principaux :**

| Argument | Commentaire |
|---|---|
| `-AUTOCNX` | Connexion automatique de l'équipement |
| `-IT <ms>` | Surcharge locale du délai d'inactivité |
| `-PWSZ <nombre>` | Surcharge locale du `Proposed Window Size` |
| `-DDP <ms>` / `-DHP <ms>` / `-DSS <nombre>` | Surcharges locales des périodicités et tailles d'auto-découverte |
| `-DB` | Auto-découverte dans un bloc `BLOC_DATA` |
| `-BMS <nombre>` / `-DMS <nombre>` | Surcharges locales du nombre de propriétés lues simultanément |

---

## Détails techniques

### Données unitaires (propriétés d'objets)

Les données unitaires permettent d'accéder en lecture ou en écriture aux propriétés des objets BACnet.

**Adresse d'une donnée :**

| Argument | Commentaire |
|---|---|
| `-OT <BACnetObjectType>` | Type de l'objet |
| `-ON <nombre>` | Numéro d'instance de l'objet |
| `-PI <BACnetPropertyIdentifier>` | Identifiant de la propriété |
| `-PAI <nombre>` | Indice de tableau (optionnel, pour les propriétés de type tableau/liste) |

Exemple — `Present_Value` d'un `Analog Input` d'instance `1` :

```
-OT 0 -ON 1 -PI 85
```

**Paramètres d'une donnée :**

| Argument | Commentaire |
|---|---|
| `-PT <texte>` | Type de la propriété |
| `-WP <nombre>` | Priorité d'écriture (par défaut : `16`) |
| `-RR` | Tient compte de la propriété `Reliability` du même objet |

**Formats disponibles :** numériques (`BOOL`, `BYTE`, `UCHAR`, `CHAR`, `USHORT`, `SHORT`, `UINT`, `INT`, `ULONG`, `LONG`, `FLOAT`, `DOUBLE`) et chaînes (tableau de `BYTE`, `UCHAR` ou `CHAR`), selon le type de propriété (`-PT`).

**Objets et propriétés courants :**

| Objet BACnet | `-OT` | Propriétés courantes (`-PI`) |
|---|:---:|---|
| Analog Input / Output / Value | `0` / `1` / `2` | `Present_Value (85)`, `Event_State (36)` |
| Binary Input / Output / Value | `3` / `4` / `5` | `Present_Value (85)`, `Event_State (36)` |
| Calendar | `6` | `Present_Value (85)` |
| Command | `7` | `Present_Value (85)`, `In_Process (47)`, `All_Writes_Successful (9)` |
| Event Enrollment | `9` | `Event_State (36)` |
| Loop | `12` | `Present_Value (85)`, `Controlled_Variable_Value (21)`, `SetPoint (108)` |
| Multi-State Input / Output / Value | `13` / `14` / `19` | `Present_Value (85)`, `Event_State (36)` |
| Program | `16` | `Program_State (92)`, `Program_Change (90)`, `Reason_For_Halt (100)` |
| Averaging | `18` | `Minimum_Value (136)`, `Average_Value (125)`, `Variance_Value (151)`, `Maximum_Value (135)` |
| Trend Log | `20` | `Event_State (36)` |
| Life Safety Point / Zone | `21` / `22` | `Present_Value (85)`, `Event_State (36)`, `Tracking_Value (164)`, `Mode (160)` |
| Accumulator | `23` | `Present_Value (85)`, `Event_State (36)` |
| Pulse Converter | `24` | `Present_Value (85)`, `Event_State (36)`, `Adjust_Value (176)`, `Count (177)` |

> `-RR` permet, pour de nombreux objets, de refléter la fiabilité de mesure via la propriété `Reliability` si elle est disponible.

### Historiques

**Historiques sollicités** — lecture de la propriété `Log_Buffer` des objets `Trend Log` :

| Champ | Contenu |
|---|---|
| Adresse | `-ON <nombre>` (instance de l'objet `Trend Log`) |
| Paramètres | `-ALARMS` (optionnel, indique un historique d'alarmes) |

Lien d'historique (valeur) :

| Argument | Commentaire |
|---|---|
| `-HV` | Valeur de l'enregistrement |
| `-PT <texte>` | Type de la propriété enregistrée |
| `-RR` | Fiabilité de mesure si disponible |
| `-HVA` | La valeur enregistrée est une alarme |

Lien d'historique (état d'alarme) : `-HA` (champ alarme du statut de l'enregistrement).

**Historiques non sollicités** — réception d'alarmes/événements via `Intrinsic Reporting` et `Algorithmic Change Reporting` :

| Champ Adresse | Contenu |
|---|---|
| `UnsolicitedAlarm` | Réception des alarmes non sollicitées |
| `UnsolicitedEvent` | Réception des événements non sollicités |

Lien d'historique associé : `-OT <BACnetObjectType>` et `-ON <nombre>` (objet émetteur). Le format de la donnée référencée doit être `BOOL`.

### Fichiers

**Programmes horaires** — accès en lecture/écriture aux objets `Schedule` et `Calendar` :

| Champ | Valeur |
|---|---|
| Adresse | `PLANNING` |
| Rep. Stock. Source | chemin du fichier à lire ou écrire |

**Topologie réseau** — export de la topologie BACnet découverte :

| Champ | Valeur |
|---|---|
| Adresse | `GET_TOPOLOGY` |
| Rep. Stock. Source | chemin du fichier contenant la topologie lue |

### NAT, BBMD et redondance

| Argument | Commentaire |
|---|---|
| `-NAT <ip[:port]>` | Communication avec des équipements derrière un routeur NAT (préfixer l'adresse d'équipement par l'IP publique du routeur, suivie de `/`) |
| `-NATMAP` | Gestion multi-NAT via un fichier `<Mnémonique_IE>_NatMap.dvo` (association plage IP → adresse NAT) |
| `-BBMD <ip[:port]>` | Active le BBMD intégré (nécessite un fichier `<Mnémonique_IE>.BBMD.ini` listant les BBMD distants) |
| `-PFW <ip[:port]>` | Utilise un serveur de redirection de port (architecture Dev I/O redondée) |

> `-NAT` et `-BBMD` sont mutuellement exclusifs.

**Redondance du serveur Dev I/O :** dans une architecture redondée (serveur principal + serveur de secours), un serveur de redirection de port (`DevIOBACnetPortForward.exe`) sert d'intermédiaire entre les équipements et le serveur Dev I/O actif, via une adresse IP unique. Ce serveur doit être installé sur un poste dédié (aucune autre application BACnet ne doit occuper les ports redirigés `0xBAC0` / `0xBAC1`), et autorisé à travers les pare-feu. Les serveurs Dev I/O référencent ensuite ce serveur via l'argument `-PFW`.

---

## BACnet/SC (en cours) 

**BACnet/SC** est un complément à la norme BACnet qui s'appuie sur le protocole **TLS** (*Transport Layer Security*) pour authentifier les équipements et chiffrer leurs communications. Cette couche liaison sécurisée a été ajoutée en annexe du standard BACnet (en complément des couches BACnet/IP, Ethernet, MS/TP, etc.) ; l'interface DevIOIEBACnet supporte à la fois **BACnet/IP** et **BACnet/SC**.
 
### Principe d'architecture
 
Chaque nœud BACnet/SC (dont Dev I/O) initie et maintient une connexion sortante de type **WebSocket** vers un **Hub** de routage. En complément de cette connexion au Hub — requise pour recevoir ou diffuser des messages — un nœud peut également initier des **connexions directes** vers d'autres nœuds pour échanger des messages en unicast, sans transiter par le Hub.
 
**Connexion Hub**
 
Le Hub BACnet/SC agit comme routeur central : tous les échanges entre nœuds transitent par lui, sauf lorsqu'une connexion directe a été établie. Dev I/O se comporte comme un nœud parmi d'autres et établit sa connexion WebSocket vers ce Hub.
 
**Redondance du Hub**
 
Chaque nœud peut être configuré avec deux adresses de Hub : un Hub **primaire** et un Hub de **secours**. En fonctionnement normal, tous les nœuds se connectent au Hub primaire. En cas de défaillance de celui-ci, les nœuds basculent automatiquement vers le Hub de secours, ce qui garantit la continuité du réseau BACnet/SC sans intervention manuelle.
 
**Connexions directes**
 
En complément des connexions via le Hub, certains nœuds peuvent établir entre eux des connexions directes de pair à pair. Cela réduit la latence et décharge le Hub du trafic pour les nœuds qui communiquent fréquemment entre eux (échanges directs, sans routage intermédiaire).
 
> L'abonnement aux alarmes n'est pas nécessairement disponible sur tous les types d'équipement, y compris en BACnet/SC.
 
### Configuration de l'interface d'échanges
 
Les arguments suivants, à ajouter à ceux de la section « Déclaration de l'interface d'échanges », activent et paramètrent le fonctionnement BACnet/SC au niveau de l'interface :
 
| Argument | Commentaire |
|---|---|
| `-CN <texte>` | Nom commun (*Common Name*) du certificat utilisé pour les communications BACnet/SC |
| `-AU` | Accepte les certificats auto-signés (*AcceptUntrusted*) |
| `-CU` | Recherche les certificats dans le magasin de certificats de l'utilisateur courant (par défaut : magasin de l'ordinateur local) |
| `-DC` | Active les connexions directes entrantes |
| `-DURI <texte>` | URI utilisée pour les connexions directes entrantes (par défaut : `wss://+:443/api/devio/bacnet/sc/direct`) |
| `-UUID <texte>` | UUID du périphérique représentant le nœud Dev I/O (une valeur par défaut est fournie, à personnaliser en cas de nœuds multiples) |
| `-CSC` | Ferme les connexions sécurisées à la déconnexion du dernier équipement utilisant le même point de terminaison (*URL Endpoint*) |
| `-RD <ms>` | Délai avant une nouvelle tentative de reconnexion sécurisée (par défaut : `3000`) |
| `-EQS` | Autorise l'envoi de la liste des équipements à l'interface d'échanges, nécessaire pour activer les connexions BACnet/SC dès le démarrage de l'interface |
 
> Pour que les connexions BACnet/SC s'établissent automatiquement au lancement de l'interface d'échanges, l'argument `-EQS` doit être positionné.
 
### Configuration d'un équipement (station BACnet/SC)
 
Les arguments suivants, ajoutés au champ **Paramètres** d'un équipement, permettent d'ajuster le comportement BACnet/SC propre à cette station (ils sont prioritaires sur les valeurs équivalentes définies au niveau de l'interface) :
 
| Argument | Commentaire |
|---|---|
| `-CN <texte>` | Nom commun du certificat utilisé pour les communications BACnet/SC de cet équipement |
| `-AU` | Accepte les certificats auto-signés pour cet équipement |
| `-CU` | Recherche les certificats dans le magasin de certificats de l'utilisateur courant |
| `-SC <H\|D>` | Type de connexion à utiliser : `H` = connexion via le Hub (*Node-Hub*), `D` = connexion directe (*Node-Node*) |
| `-PATH <texte>` | Partie *path* de l'URL de connexion |
| `-CSC` | Ferme les connexions sécurisées à la déconnexion du dernier équipement utilisant le même point de terminaison |
| `-NCS` | Ne connecte pas l'équipement au démarrage de l'interface d'échanges, y compris en présence de l'argument `-EQS` |
 
**Valeurs de `-SC` :**
 
| Valeur | Type de connexion |
|:---:|---|
| `H` | Connexion Node-Hub (routée via le Hub BACnet/SC) |
| `D` | Connexion directe (Node-Node) |
 
### Certificats
 
L'authentification TLS de BACnet/SC repose sur des certificats. Le nom commun du certificat à utiliser se configure via `-CN` (au niveau de l'interface ou, en surcharge, au niveau de l'équipement). Par défaut, la recherche du certificat s'effectue dans le magasin de certificats de l'ordinateur local ; l'argument `-CU` permet de rechercher plutôt dans le magasin de l'utilisateur courant exécutant le service Dev I/O. L'argument `-AU` permet, si nécessaire, d'accepter des certificats auto-signés (à réserver aux phases de test ou aux environnements maîtrisés, un certificat auto-signé n'offrant pas les mêmes garanties de confiance qu'un certificat émis par une autorité reconnue).
---

## FAQ et dépannage

### Problèmes courants

**Q : Aucun équipement BACnet découvert**

- Vérifier la configuration réseau (IP, masque, routage)

- Contrôler que le port UDP 47808 n'est pas bloqué

- Tester avec des outils BACnet tiers (VTS, YABE)

**Q : Erreurs de lecture/écriture**

- Vérifier les Device ID des équipements

- Contrôler les références d'objets (type:instance)

- Vérifier les priorités d'écriture BACnet

**Q : Timeouts fréquents**

- Augmenter le timeout de l'interface

- Vérifier la charge réseau

- Contrôler la configuration des équipements BACnet

### Diagnostic

- Consulter les logs DevIO pour les erreurs de communication
- Analyser les trames BACnet avec Wireshark
- Tester la connectivité avec des outils BACnet standard

---

## Annexes et références utiles

- [BACnet International](https://www.bacnet.org/)
- [Standard ISO 16484-5](https://www.iso.org/standard/71935.html)
- [Outils de test BACnet (VTS, YABE)](https://sourceforge.net/projects/yetanotherbacnetexplorer/)
- Documentation technique DevIO BACnet (support Technilog)
- Support technique Technilog pour configuration avancée