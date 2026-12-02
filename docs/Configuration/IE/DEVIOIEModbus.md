# DevIOIEModbus

## Introduction

Le protocole **Modbus** est une messagerie industrielle (créée en 1979 par Modicon) permettant des communications maître-esclave / client-serveur entre équipements. C'est le standard le plus répandu dans l'industrie.

L'interface **DevIOIEModbus** implémente ce protocole dans l'environnement **DevI/O**, via TCP/IP. Elle permet :

- la lecture/écriture unitaire de bits ou de mots,
- la lecture/écriture de blocs de bits ou de mots,
- l'éclatement des données vers des structures plus complexes,
- la gestion de l'ordre des octets/mots (nombres réels, doubles mots).

Elle s'appuie sur l'interface canal **DevIOICSocket** pour gérer les connexions/déconnexions.

---

## Configuration

### 1. Déclaration de l'interface d'échanges (`IE_MODBUS`)

**Étapes :**

1. Ouvrir le projet avec **Dev I/O Studio**.
2. Réaliser l'**import base binaire** si nécessaire.
3. Basculer le projet en **lecture/écriture**.
4. Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échange**.

> **Attention :** le service Dev I/O doit être **arrêté** avant toute modification.

**Propriétés :**

| Champ | Valeur |
|---|---|
| Mnémonique | libre, ex. `IE_MODBUS` |
| Description | libre (optionnel) |
| Exécutable | `DevIOIEModbus.exe` |
| Services empilés | `3` |
| Temps attente réponse | `5000` |
| Réessais | `3` |
| Serveur OPC | accès OPC aux données temps réel (optionnel) |
| Archives | journalisation des données reçues (optionnel) |
| Dernière valeur | conservation de la dernière valeur reçue (optionnel) |

**Arguments :**

| Argument | Commentaire |
|---|---|
| `-DLL TCPIP` | **obligatoire**, active le protocole Modbus/TCP |
| `-LOG` | activer les traces de fonctionnement |
| `-IHDC` | créer des points dédiés aux historiques |
| `-NOP` | désactiver le polling des données et des historiques |
| `-TFLOW` | délai maximum entre deux caractères d'une trame Modbus |
| `-ONE` | démarrer l'adressage à `1` pour tous les équipements |

### 2. Déclaration du modèle d'équipement (`modele_modbus`)

**Étapes :**

1. Ouvrir le projet avec **Dev I/O Studio** (si ce n'est pas déjà fait).
2. Réaliser l'**import base binaire** si nécessaire.
3. Basculer le projet en **lecture/écriture**.
4. Clic droit sur l'interface d'échanges **`IE_MODBUS`** créée précédemment → **Nouvel équipement**.

> **Attention :** le service Dev I/O doit être **arrêté** avant toute modification.

**Propriétés :**

| Champ | Valeur |
|---|---|
| Mnémonique | libre, ex. `modele_modbus` |
| Description | libre (optionnel) |
| Adresse | chaîne unique (peut reprendre le mnémonique) |
| Temps attente réponse | `5000` |
| Réessais | `3` |
| Famille d'événement | `6` |
| Serveur OPC | accès OPC aux données temps réel (optionnel) |
| Archives | historique des valeurs reçues (optionnel) |
| Dernière valeur | conservation de la dernière valeur reçue (optionnel) |

**Paramètres :**

| Paramètre | Commentaire |
|---|---|
| `-MOD n` | adresse Modbus de l'équipement |
| `-AUTOCNX` | connexion automatique de l'équipement |
| `-ONE` | démarrage de l'adressage à `1` |
| `-PWD` | mot de passe pour sécuriser la connexion |

> **Adresse Modbus (`-MOD n`)** : pour un équipement connecté directement en TCP/IP, l'adresse Modbus habituelle est **255** (c'est l'adresse IP qui différencie les équipements). Les valeurs 1 à 253 sont utilisées uniquement si l'équipement Modbus est sur un bus série derrière une passerelle TCP/IP.

**Appels sortants :** associer un ou plusieurs canaux (créés à l'étape 2), en renseignant pour chacun l'**adresse IP** et le **port Modbus (502)** de l'équipement.

---
### 3. Fichier d'import XML

Pour importer la configuration, créer un fichier xml et importer le dans le repertoire d'échange XML de votre projet **``..\Data\Base\<projet>_DB_BIN_XML\Update\Request``**

???- example "DevIOIEModbus"

    <a href="downloads/DevIOIEModbus.xml" download="DevIOIEModbus.xml" style="display: inline-block; padding: 8px 16px; background-color: #17a2b8; color: white; border-radius: 4px; text-decoration: none; font-weight: bold; margin-bottom: 15px;">Télécharger</a>

    ```xml
    <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
    <DevioDbUpdate DevIO="17.5.16008" DLL="1.0" DateTime="2026/04/13 14:16:11" ResultatDecouverte="11">
      <IE Mnemonic="IE_Modbus" Description="" Program="DevIOIEModbus.exe" Arguments="-LOG -DLL TCPIP -ONE" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
      <IC Mnemonic="IC_Socket" Description="" Program="DevIOICSocket.exe" Arguments="" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
        <Channel Mnemonic="Canal_TCP" Description="" Address="Canal_TCP" Parameters="" Arguments="-LOG" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
          <In Interface="IE_Modbus" Parameters="" ResultatDecouverte="0"/>
        </Channel>
      </IC>
      <Device Mnemonic="Test" Address="Test" Modele="Test" NumeroTelephone="localhost:502" ResultatDecouverte="11">
        <DeviceParameters Description="" Parameters="-AUTOCNX -MOD 255" Timeout="5000" Retries="3" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0"/>
        <Parameters>
          <Connection Channel="Canal_TCP" Parameters="_CParam_NULL" DeviceCall="-TCP S localhost 502" ResultatDecouverte="0"/>
        </Parameters>
        <NoBlocks/>
        <AllBlocks>
          <Blocks Mnemonic="REGISTRES" Description="" Event="7" OPC="1" Archive="0" LastValue="0" Address="H1/50" Parameters="-SINGLEWRITE" Periodicity="2000" IOType="2" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0">
            <IO Mnemonic="REGISTRE4" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W3]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE5" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W4]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE6" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W5]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE7" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W6]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE8" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W7]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGSITER9" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W8]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE1" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W0]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE2" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W1]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE3" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W2]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE10" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W9]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
          </Blocks>
          <Blocks Mnemonic="BOOLEEN" Description="" Event="7" OPC="1" Archive="0" LastValue="0" Address="C1/50" Parameters="-SINGLEWRITE" Periodicity="2000" IOType="2" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0">
            <IO Mnemonic="BOOLEEN4" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/3]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN5" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/4]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN6" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/5]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN7" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/6]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN8" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/7]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN9" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[1/0]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN10" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[1/1]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN1" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/0]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN2" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/1]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN3" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/2]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
          </Blocks>
        </AllBlocks>
      </Device>
    </DevioDbUpdate>
    ```
---

## Détails techniques avancés

### Option `-ONE`

Ajoutée aux arguments de l'interface d'échanges ou de l'équipement, active la numérotation des objets à partir de **1** pour tous les équipements. Par défaut, DevI/O utilise directement les numéros configurés dans le protocole.

### Notion de « Bloc »

Un **bloc** correspond à un message échangé avec l'équipement : lire/écrire une variable du bloc lit/écrit **toutes** les variables du bloc en une seule fois. Pour accéder à une variable sans déclencher d'échange réseau, il faut lire/écrire sa valeur en mémoire.

**Format d'adresse d'un bloc :**

```
<mnémonique objet><adresse modbus>/<quantité>
```

| Mnémonique | Type d'objet |
|---|---|
| `C` | Bits de sortie (*Coils*) |
| `D` | Bits d'entrée (*Discrete inputs*) |
| `I` | Mots d'entrée (*Input registers*) |
| `H` | Mots de sortie (*Holding registers*) |

Exemples :
- `C1000/45` → bloc de 45 bits (Coils) à partir du bit 1000
- `H0/16` → bloc de 16 mots à partir du mot 0

Le nombre d'objets doit rester compatible avec la taille maximale d'un message Modbus.

**Adressage d'une variable dans un bloc de mots :**

```
[W<adresse du mot>]
[W<adresse du mot>/<numéro de bit>]
[W<adresse du mot>/<numéro de bit>/<nombre de bits>]
```

Le champ **Format** de la variable détermine combien de mots/bits sont occupés (ex. un `FLOAT` ou un `ULONG` sur 2 mots avec l'adresse `[W2]` occupe les mots 2 et 3, indexation à partir de 0).

**Adressage d'une variable dans un bloc de bits (formes simplifiées) :**

```
[<adresse de l'octet>]
[<adresse de l'octet>/<numéro de bit>]
[<adresse de l'octet>/<numéro de bit>/<nombre de bits>]
```

Les bits contigus sont assemblés en octets, permettant d'en extraire des variables de tout format.

### Ordre des mots (endianness)

Modbus est **Big-endian** au niveau des octets (poids fort en premier), mais ne précise **pas** l'ordre des mots entre eux pour les données sur plusieurs mots (flottants, doubles mots).

- Par défaut, DevI/O utilise la convention **INTEL** (*little-endian* entre mots).
- Ajouter `MOTO` dans le champ **Paramètres** pour utiliser la convention **MOTOROLA** (premier mot = poids fort).

### Accès unitaire (Entrée/Sortie)

Une donnée peut être lue/écrite unitairement (sans passer par un bloc). Seuls les types **BOOL** et **USHORT** sont éligibles à cet accès. Le mécanisme de conversion des blocs est alors inactif.

**Format d'adresse unitaire :**

```
<mnémonique objet><adresse modbus>
```

Exemples :
- `C1000` → bit (Coil) 1000
- `H0` → mot (Registre) 0

---

---

## Mise en service et supervision

- Vérifier que l'interface canal `DevIOICTCPIP` est configurée et connectée.
- Contrôler les trames échangées avec l'équipement.
- Activer les traces `-LOG` pour diagnostiquer les échanges Modbus.

---

## FAQ / Dépannage rapide

**L'équipement n'établit pas de connexion.**
Vérifier que l'adresse IP et le port (502 par défaut) sont corrects, que l'équipement est accessible sur le réseau (ping) et que le service Dev I/O a bien été redémarré après la configuration.

**Les valeurs remontées sont incohérentes (nombres flottants, doubles mots).**
Vérifier l'ordre des mots : par défaut Dev I/O utilise la convention INTEL. Ajouter `MOTO` dans le champ Paramètres si l'équipement utilise l'ordre MOTOROLA.

**Une variable BOOL extraite d'un mot renvoie une valeur inattendue.**
Vérifier l'adresse interne utilisée (`[W<mot>/<bit>]`) : l'indexation des mots et des bits commence toujours à 0, indépendamment de l'adresse Modbus du bloc.

**Le bloc ne remonte aucune donnée alors que la configuration semble correcte.**
Vérifier que la quantité demandée (`/<quantité>`) reste compatible avec la taille maximale d'un message Modbus, et que le type d'objet (`C`, `D`, `I`, `H`) correspond bien à la fonction supportée par l'équipement.

**Comment diagnostiquer un échange qui ne fonctionne pas ?**
Ajouter l'argument `-LOG` sur l'interface d'échanges pour activer les traces de fonctionnement, puis consulter les journaux générés pour identifier les trames envoyées/reçues.

**Modification de la configuration sans effet.**
Vérifier que le service Dev I/O a bien été arrêté avant modification, puis redémarré après validation des changements.

---

## FAQ et dépannage

### Problèmes courants

**Q : L'équipement Modbus ne répond pas**
- Vérifier l'adresse IP et le port (généralement 502)
- Contrôler l'adresse Modbus de l'esclave (-MOD)
- Tester la connectivité réseau (ping)

**Q : Erreurs de lecture/écriture**
- Vérifier les adresses des registres/bobines
- Contrôler les droits d'accès sur l'équipement
- Vérifier la base d'adressage (0 ou 1)

**Q : Problèmes de types de données**
- Vérifier l'ordre des octets (Big/Little endian)
- Contrôler la taille des registres (16/32 bits)
- Adapter le type de données DevIO

### Diagnostic

- Utiliser `-LOG` pour activer les traces détaillées
- Consulter les logs Modbus pour les codes d'erreur
- Utiliser un simulateur Modbus pour les tests

---

## Annexes et références utiles

- [Spécification Modbus TCP](https://modbus.org/docs/Modbus_Application_Protocol_V1_1b3.pdf)
- Documentation technique des équipements Modbus 