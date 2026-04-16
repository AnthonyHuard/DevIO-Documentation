# DEVIOIEBACnet

## Introduction

Ce guide présente la configuration de l'interface **DEVIOIEBACnet** dans DevIO.

Elle permet de raccorder des équipements **BACnet/IP** et **BACnet/SC** à DevIO pour des échanges en lecture/écriture sur les propriétés des objets, la lecture d'historiques et la gestion des plannings.

## Objectif

Configurer rapidement une interface BACnet, ses équipements et les entités associées dans DevIO Studio.

---

## Compatibilité

| Mode / fonction | Support |
|-----------------|:-------:|
| BACnet/IP | x |
| BACnet/SC | x |
| Découverte réseau | x |
| Auto-configuration | x |
| Historiques Trend Log | x |
| Programmes horaires | x |
| Alarmes/événements non sollicités | x |
| NAT / multi-NAT | x |
| BBMD intégré | x |
| Redondance via port forwarding | x |

### Prérequis

- DevIO installé sur un environnement Windows compatible.
- Équipements compatibles BACnet/IP et, si nécessaire, BACnet/SC.
- Accès réseau entre le serveur DevIO et les équipements.
- Autorisation réseau sur le port UDP BACnet `0xBAC0` (`47808`) ou le port configuré.
- Certificats adaptés si l'architecture utilise **BACnet/SC**.

### Cas d'usage typiques

- Supervision d'équipements GTB, CVC, éclairage ou sûreté.
- Lecture/écriture de propriétés BACnet standard.
- Collecte d'historiques `Trend Log`.
- Import et export de plannings `Calendar` et `Schedule`.
- Réception d'alarmes et d'événements BACnet non sollicités.

---

## Fonctions supportées

| Fonction | Lecture | Écriture | Remarques |
|----------|:-------:|:--------:|-----------|
| Propriétés d'objets BACnet | x | x | accès unitaire aux propriétés |
| Historiques `Trend Log` sollicités | x | | via `ReadRange` |
| Alarmes / événements non sollicités | x | | `Intrinsic Reporting` et `Algorithmic Change Reporting` |
| Programmes horaires | x | x | objets `Calendar` et `Schedule` |
| Topologie réseau | x | | export vers fichier |
| Auto-découverte | x | | découverte par diffusion ou IP connue |

> L'interface n'utilise pas d'interface canal DevIO classique : le nombre de canaux est `0`.

---

## Paramètres et configuration

### Exemples de configuration XML

```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<DevioDbUpdate DevIO="17.5.16008.3" DLL="1.0" DateTime="2026/04/14 16:53:57" ResultatDecouverte="0">
    <IE Mnemonic="IE_BACnet" Description="" Program="DevIOIEBACnet.exe" Arguments="-LOG -RBT 30000 -HCS 1000 -DOI 1060 -LOGLEVEL 1 -IT 0 -PWSZ 1 -DDP 1000 -DHP 1000 -DSS 128 -DESC -DB" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0" />
    <IC Mnemonic="IC_Socket" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
       <Channel Mnemonic="Canal_TCP" Description="" Address="Canal_TCP" Parameters="" Arguments="" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
           <In Interface="IE_BACnet" Parameters="" ResultatDecouverte="0" />
        </Channel>
    </IC>
    <Device Mnemonic="Modele_Bacnet" Address="??" Modele="Modele_Bacnet" Interface="DEVIOSRVIE_BACnet" NumeroTelephone="??:47808" ResultatDecouverte="0">
         <DeviceParameters Description="" Parameters="-AUTOCNX -OSET 17 -IT 0 -PWSZ 1 -DDP 1000 -DHP 1000 -DSS 128 -DESC" Timeout="0" Retries="0" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0" />
         <Parameters>
             <Connection Channel="Canal_TCP" Parameters="_CParam_NULL" DeviceCall="-TCP S ?? 47808" />
         </Parameters>
         <NoBlocks />
    </Device>
 </DevioDbUpdate>
```

### Principe de fonctionnement

Au démarrage, l'interface peut découvrir les équipements BACnet via les échanges `Who-Is` / `I-Am`, puis compléter l'identification via `Who-Has` / `I-Have`.

Après découverte de l'objet `Device`, les autres objets sont accédés en point-à-point par lecture ou écriture de propriétés.

### Déclaration de l'interface d'échange

> **Comment déclarer l'interface d'échange ?**
>
> 1. Ouvrir votre projet avec **Dev I/O Studio**
> 2. Réaliser l'**import base binaire** si nécessaire
> 3. Basculer le projet en **lecture/écriture**
> 4. Cliquer-droit sur **Interfaces d'échanges** puis sélectionner **Nouvelle interface d'échange**
>
> **Assurez-vous que le service Dev I/O soit arrêté.**

#### Propriétés

| Propriété | Valeur |
|-----------|--------|
| Mnémonique | `IE_BACNET` |
| Description | `Interface BACnet` |
| Exécutable | `DevIOIEBACnet.exe` |
| Carte | `CARTE_UC` |
| Services empilés | `3` |
| Version | non utilisée |
| Adresse esclave | non utilisée |
| Attente réponse | non utilisée |
| Réessais | non utilisés |

#### Arguments

| Argument | Commentaire |
|----------|-------------|
| `-LOG` | active les traces |
| `-LOGLEVEL <0..4>` | niveau de détail des traces |
| `-UDP <port>` | port UDP BACnet, par défaut `0xBAC0` |
| `-RBT <ms>` | temps pendant lequel un routeur BACnet est considéré occupé |
| `-HCS <nombre>` | nombre d'enregistrements lus par requête `ReadRange` |
| `-IT <ms>` | inactivité maximum avant déconnexion non sollicitée, `0` = infini |
| `-PWSZ <nombre>` | `Proposed Window Size` BACnet |
| `-DDP <ms>` | périodicité des données auto-découvertes |
| `-DHP <ms>` | périodicité des historiques d'alarme auto-découverts |
| `-DSS <nombre>` | taille des chaînes auto-découvertes |
| `-AT <type>` | définit comment interpréter le champ `Adresse` des équipements |
| `-DOI <nombre>` | numéro d'instance du `Device Object` de l'interface |
| `-DON <texte>` | nom du `Device Object` de l'interface |
| `-DB` | auto-découverte des données BACnet dans un bloc `BLOC_DATA` |
| `-BMS <nombre>` | nombre de propriétés lues simultanément dans le bloc temps réel |
| `-DMS <nombre>` | nombre de propriétés lues simultanément lors de l'auto-découverte |
| `-BIND <ip>` | force l'interface réseau locale à utiliser |
| `-NAT <ip[:port]>` | active le mode NAT |
| `-NATMAP` | active le multi-NAT via fichier `*_NatMap.dvo` |
| `-BBMD <ip[:port]>` | active le BBMD intégré |
| `-PFW <ip[:port]>` | utilise un serveur de redirection de port |
| `-CN <texte>` | nom commun du certificat BACnet/SC |
| `-AU` | accepte les certificats auto-signés |
| `-CU` | cherche les certificats dans le magasin utilisateur courant |
| `-DC` | active les connexions directes entrantes BACnet/SC |
| `-DURI <texte>` | URI de connexion directe BACnet/SC |
| `-UUID <texte>` | UUID du nœud BACnet/SC |
| `-CSC` | ferme les connexions sécurisées au départ du dernier équipement |
| `-RD <ms>` | délai avant reconnexion sécurisée |
| `-EQS` | envoie la liste des équipements à l'interface au démarrage |

#### Types d'adresse d'équipement (`-AT`)

Type du champ Adresse des équipements. La valeur <texte> doit être une de celles décrites dans la table 
des types d’adresse des équipements ci-après. 

| Valeur `-AT` | Champ BACnet correspondant |
|--------------|----------------------------|
| non renseigné | numéro d'instance de `Object_Identifier` en décimal |
| `ObjectName` | `Object_Name` |
| `InstanceNumberHex` | numéro d'instance de `Object_Identifier` en hexadécimal |
| `InstanceNumberDec` | numéro d'instance de `Object_Identifier` en décimal |
| `ObjectIdentifierHex` | `Object_Identifier` en hexadécimal |
| `ObjectIdentifierDec` | `Object_Identifier` en décimal |

#### Niveaux de trace

| `-LOGLEVEL` | Niveau |
|-------------|--------|
| `0` | requêtes DevIO |
| `1` | requêtes BACnet |
| `2` | couche BACnet Application |
| `3` | couche BACnet Network |
| `4` | couche BACnet DataLink |

> `-NAT` et `-BBMD` sont exclusifs.

---

### Déclaration d'un modèle d'équipement

> **Comment déclarer un modèle d'équipement ?**
>
> 1. Ouvrir votre projet avec **Dev I/O Studio**
> 2. Réaliser l'**import base binaire** si nécessaire
> 3. Basculer le projet en **lecture/écriture**
> 4. Cliquer-droit sur l'interface d'échanges **DEVIOIEBACnet** puis sélectionner **Nouvel équipement**
>
> **Assurez-vous que le service Dev I/O soit arrêté.**

#### Propriétés

| Propriété | Valeur |
|-----------|--------|
| Mnémonique | nom logique de l'équipement |
| Description | description logique de l'équipement |
| Adresse | identifiant BACnet selon `-AT` |
| Paramètres | paramètres BACnet de l'équipement |
| Canaux | non utilisés pour BACnet |
| Délai d'inactivité | non utilisé |
| Délai maximum de session | non utilisé |
| Attente réponse | non utilisée |
| Réessais | non utilisés |

#### Adresse d'équipement

Le champ `Adresse` correspond à une propriété de l'objet `Device` de l'équipement :

- par défaut, le numéro d'instance BACnet en décimal
- avec `-AT ObjectName`, le nom BACnet de l'équipement
- avec `-AT ObjectIdentifierHex` ou `ObjectIdentifierDec`, l'identifiant d'objet complet

Cas particulier :

- `?GET_TOPOLOGY` crée un équipement virtuel utilisé pour lire la topologie réseau.

En mode NAT, l'adresse doit être préfixée par l'adresse IP publique du routeur NAT, suivie de `/`.

Exemples :

- `12345`
- `CTA_BAT_A`
- `203.0.113.10/12345`

#### Arguments

| Argument | Commentaire |
|----------|-------------|
| `-IT <ms>` | surcharge locale du délai d'inactivité |
| `-PWSZ <nombre>` | surcharge locale du `Proposed Window Size` |
| `-DDP <ms>` | surcharge locale de la périodicité des données auto-découvertes |
| `-DHP <ms>` | surcharge locale de la périodicité des historiques d'alarme auto-découverts |
| `-DSS <nombre>` | surcharge locale de la taille des chaînes auto-découvertes |
| `-IP <ip[:port]>` | adresse IP de l'équipement, paramètre obsolète |
| `-DB` | auto-découverte dans un bloc `BLOC_DATA` |
| `-BMS <nombre>` | nombre de propriétés lues simultanément dans le bloc temps réel |
| `-DMS <nombre>` | nombre de propriétés lues simultanément lors de l'auto-découverte |
| `-CN <texte>` | nom commun du certificat BACnet/SC |
| `-AU` | accepte les certificats auto-signés |
| `-CU` | utilise le magasin de certificats utilisateur courant |
| `-SC <H|D>` | mode BACnet/SC, hub (`H`) ou connexion directe (`D`) |
| `-PATH <texte>` | partie `path` de l'URL de connexion BACnet/SC |
| `-CSC` | ferme les connexions sécurisées au départ du dernier équipement |
| `-NCS` | n'ouvre pas la connexion au démarrage avec `-EQS` |

---

## Déclaration des données BACnet

Les données unitaires permettent d'accéder aux propriétés des objets BACnet.

### Adresse d'une donnée

Le champ `Adresse` doit contenir les arguments suivants :

| Argument | Commentaire |
|----------|-------------|
| `-OT <BACnetObjectType>` | type de l'objet |
| `-ON <nombre>` | numéro d'instance de l'objet |
| `-PI <BACnetPropertyIdentifier>` | identifiant de la propriété |
| `-PAI <nombre>` | indice de tableau, optionnel |

Exemple :

```text
-OT 0 -ON 1 -PI 85
```

Cet exemple vise `Present_Value` d'un objet `Analog Input` d'instance `1`.

### Paramètres d'une donnée

| Argument | Commentaire |
|----------|-------------|
| `-PT <texte>` | type de la propriété |
| `-WP <nombre>` | priorité d'écriture, par défaut `16` |
| `-RR` | tient compte de la propriété `Reliability` du même objet |

### Formats et types de propriétés

Formats numériques possibles :

- `BOOL`
- `BYTE`
- `UCHAR`
- `CHAR`
- `USHORT`
- `SHORT`
- `UINT`
- `INT`
- `ULONG`
- `LONG`
- `FLOAT`
- `DOUBLE`

Formats chaîne possibles :

- tableau de `BYTE`
- tableau de `UCHAR`
- tableau de `CHAR`

Types de propriétés supportés :

| `-PT` | Type |
|-------|------|
| `Boolean` | numérique |
| `UnsignedInteger` | numérique |
| `SignedInteger` | numérique |
| `Real` | numérique |
| `Double` | numérique |
| `CharacterString` | chaîne |
| `BACnetBinaryPV` | numérique ou chaîne |
| `BACnetEventState` | numérique ou chaîne |
| `BACnetLifeSafetyState` | numérique ou chaîne |
| `BACnetLifeSafetyMode` | numérique ou chaîne |
| `BACnetProgramState` | numérique ou chaîne |
| `BACnetProgramRequest` | numérique ou chaîne |
| `BACnetProgramError` | numérique ou chaîne |

### Objets et propriétés courants

| Objet BACnet | `-OT` | Propriétés courantes |
|--------------|:-----:|----------------------|
| `Analog Input` | `0` | `Present_Value (85)`, `Event_State (36)` |
| `Analog Output` | `1` | `Present_Value (85)`, `Event_State (36)` |
| `Analog Value` | `2` | `Present_Value (85)`, `Event_State (36)` |
| `Binary Input` | `3` | `Present_Value (85)`, `Event_State (36)` |
| `Binary Output` | `4` | `Present_Value (85)`, `Event_State (36)` |
| `Binary Value` | `5` | `Present_Value (85)`, `Event_State (36)` |
| `Calendar` | `6` | `Present_Value (85)` |
| `Command` | `7` | `Present_Value (85)`, `In_Process (47)`, `All_Writes_Successful (9)` |
| `Event Enrollment` | `9` | `Event_State (36)` |
| `Loop` | `12` | `Present_Value (85)`, `Controlled_Variable_Value (21)`, `SetPoint (108)` |
| `Multi-State Input` | `13` | `Present_Value (85)`, `Event_State (36)` |
| `Multi-State Output` | `14` | `Present_Value (85)`, `Event_State (36)` |
| `Program` | `16` | `Program_State (92)`, `Program_Change (90)`, `Reason_For_Halt (100)` |
| `Averaging` | `18` | `Minimum_Value (136)`, `Average_Value (125)`, `Variance_Value (151)`, `Maximum_Value (135)` |
| `Multi-State Value` | `19` | `Present_Value (85)`, `Event_State (36)` |
| `Trend Log` | `20` | `Event_State (36)` |
| `Life Safety Point` | `21` | `Present_Value (85)`, `Event_State (36)`, `Tracking_Value (164)`, `Mode (160)` |
| `Life Safety Zone` | `22` | `Present_Value (85)`, `Event_State (36)`, `Tracking_Value (164)`, `Mode (160)` |
| `Accumulator` | `23` | `Present_Value (85)`, `Event_State (36)` |
| `Pulse Converter` | `24` | `Present_Value (85)`, `Event_State (36)`, `Adjust_Value (176)`, `Count (177)` |

> Pour plusieurs de ces objets, `-RR` permet de refléter la fiabilité de mesure si la propriété `Reliability` est disponible.

---

## Historiques BACnet

### Historiques sollicités

Les historiques sollicités lisent la propriété `Log_Buffer` des objets `Trend Log`.

#### Adresse de l'historique

| Argument | Commentaire |
|----------|-------------|
| `-ON <nombre>` | numéro d'instance de l'objet `Trend Log` |

#### Paramètres de l'historique

| Argument | Commentaire |
|----------|-------------|
| `-ALARMS` | indique que l'historique contient des alarmes |

#### Liens d'historique

Pour récupérer la valeur enregistrée, l'adresse donnée du lien doit contenir :

| Argument | Commentaire |
|----------|-------------|
| `-HV` | valeur de l'enregistrement |
| `-PT <texte>` | type de la propriété enregistrée |
| `-RR` | tient compte de la fiabilité si disponible |
| `-HVA` | indique que la valeur enregistrée est une alarme |

Pour récupérer le champ alarme du statut enregistré :

| Argument | Commentaire |
|----------|-------------|
| `-HA` | état d'alarme de l'enregistrement |

### Historiques non sollicités

Les historiques non sollicités reçoivent les alarmes et événements BACnet via `Intrinsic Reporting` et `Algorithmic Change Reporting`.

Le champ `Adresse` doit contenir l'une des valeurs suivantes :

- `UnsolicitedAlarm`
- `UnsolicitedEvent`

Pour les liens d'historique associés, l'adresse donnée doit contenir :

| Argument | Commentaire |
|----------|-------------|
| `-OT <BACnetObjectType>` | type de l'objet émetteur |
| `-ON <nombre>` | numéro d'instance de l'objet émetteur |

> Le format de la donnée référencée doit être `BOOL`.

---

## Fichiers BACnet

### Programmes horaires

Les fichiers de programmes horaires donnent accès en lecture ou en écriture aux propriétés des objets `Schedule` et `Calendar`.

| Champ | Valeur |
|-------|--------|
| Adresse | `PLANNING` |
| Rep. Stock. Source | chemin du fichier à lire ou écrire |

### Topologie réseau

Il est possible de récupérer la topologie BACnet dans un fichier dédié.

| Champ | Valeur |
|-------|--------|
| Adresse | `GET_TOPOLOGY` |
| Rep. Stock. Source | chemin du fichier contenant la topologie lue |

---

## BACnet/SC et architectures réseau

### BACnet/SC

BACnet/SC ajoute une couche sécurisée TLS au protocole BACnet. Chaque nœud doit maintenir une connexion sortante vers un hub et peut, si nécessaire, établir des connexions directes avec d'autres nœuds.

Points de configuration importants :

- certificat défini par `-CN`
- acceptation éventuelle des certificats auto-signés avec `-AU`
- magasin utilisateur courant avec `-CU`
- connexion directe entrante avec `-DC`
- URI de connexion avec `-DURI`
- UUID de nœud avec `-UUID`
- reconnexion avec `-RD`
- activation au démarrage avec `-EQS`

### NAT, BBMD et redondance

- `-NAT` permet de communiquer avec des équipements derrière un routeur NAT.
- `-NATMAP` permet de gérer plusieurs NAT via un fichier `*_NatMap.dvo`.
- `-BBMD` active le BBMD intégré avec un fichier `<MnemoniqueIE>.BBMD.ini` dans la base DevIO.
- `-PFW` permet d'utiliser un serveur de redirection de port, notamment en architecture DevIO redondée.

---

## Mise en service et supervision

- Démarrer DevIO puis vérifier la découverte ou la connexion des équipements.
- Activer `-LOG` et ajuster `-LOGLEVEL` pendant la mise au point.
- Vérifier en priorité le port UDP BACnet, les paramètres d'adresse d'équipement et les arguments BACnet/SC si utilisés.
- Pour la découverte réseau, s'assurer que la diffusion BACnet n'est pas filtrée.
- Pour la redondance, vérifier que le serveur `DevIOBACnetPortForward.exe` est autorisé dans les pare-feu.

### Bonnes pratiques

- Choisir une convention claire pour `-AT` et la conserver sur tout le projet.
- Utiliser des mnémoniques explicites pour interfaces, équipements, données et historiques.
- Limiter le niveau de trace en exploitation.
- Documenter les couples `-OT`, `-PI` et `-PT` utilisés pour chaque donnée.
- Vérifier les certificats et l'horodatage des postes en BACnet/SC.

---

## FAQ dépannage rapide

- Aucun équipement découvert : vérifier la diffusion BACnet, le port UDP, le réseau local et l'absence de filtrage broadcast.
- Équipement trouvé mais données non lues : contrôler `-AT`, l'adresse d'équipement, `-OT`, `-ON`, `-PI` et `-PT`.
- Écriture refusée : vérifier la priorité `-WP`, le droit d'écriture de la propriété et le type exact de la propriété.
- Historique vide : contrôler le numéro d'instance du `Trend Log`, la présence de données dans `Log_Buffer` et le type `-PT`.
- BACnet/SC en échec : vérifier `-CN`, le magasin de certificats, l'URI, l'UUID, le hub et la validité des certificats.
- Redondance non fonctionnelle : vérifier la configuration `-PFW` et l'accessibilité du serveur `DevIOBACnetPortForward`.

### Diagnostic

- Utiliser `-LOG` et `-LOGLEVEL 1..4` pour localiser le niveau de panne.
- Contrôler les équipements avec un outil tiers
- Vérifier les propriétés réellement exposées par l'équipement BACnet cible.
- En environnement BACnet/SC, confirmer la bonne chaîne de certificats côté hub et côté nœud.

---

## Annexes utiles

- [Configuration des canaux](../IC/IC.md)
- [BACnet International](https://www.bacnet.org/)
- [Standard ISO 16484-5](https://www.iso.org/standard/71935.html)
