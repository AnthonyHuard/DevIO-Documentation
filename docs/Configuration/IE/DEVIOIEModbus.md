# DEVIOIEModbus

## Introduction

Ce guide présente la configuration de l'interface **DEVIOIEModbus** dans DevIO.

Elle permet de raccorder des équipements compatibles **Modbus TCP/IP** à DevIO pour des échanges en lecture et en écriture sur bits et registres.

## Objectif

Configurer rapidement une interface Modbus, son canal de communication, son modèle d'équipement et ses blocs de données.

---

## Compatibilité

| Transport | Support |
|-----------|:-------:|
| Modbus TCP/IP | x |

> Cette page est orientée **Modbus TCP/IP** via `DevIOICSocket.exe`, qui correspond au cas d'usage le plus courant dans DevIO.

### Prérequis

- DevIO installé sur un environnement Windows compatible.
- Équipement disposant d'une interface Ethernet et supportant Modbus TCP/IP.
- Accès réseau entre le serveur DevIO et l'équipement cible.
- Connaissance de la base d'adressage de l'équipement : `0` ou `1`.

### Cas d'usage typiques

- Supervision d'automates industriels.
- Collecte de données sur capteurs ou modules d'E/S distants.
- Lecture et écriture de registres sur variateurs, compteurs ou actionneurs.
- Intégration rapide d'équipements tiers exposant une cartographie Modbus.

---

## Fonctions supportées

| Type | Lecture | Écriture | Accès par bloc | Accès unitaire |
|------|:-------:|:--------:|:--------------:|:--------------:|
| Coils (`C`) | x | x | x | x |
| Discrete Inputs (`D`) | x | | x | x |
| Input Registers (`I`) | x | | x | x |
| Holding Registers (`H`) | x | x | x | x |

---

## Paramètres et configuration

### Exemple de configuration XML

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

> Pour un import XML, déposer le fichier dans le répertoire d'échange XML du projet :
> `..\Data\Base\<projet>_DB_BIN_XML\Update\Request`

---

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
| Mnémonique | `EI_Modbus` |
| Description | `Interface Modbus` |
| Exécutable | `DevIOIEModbus.exe` |
| Services empilés | `3` |
| Temps attente réponse | `5000` |
| Réessais | `3` |

#### Arguments

| Argument | Commentaire |
|----------|-------------|
| `-DLL TCPIP` | active le transport Modbus TCP/IP |
| `-ONE` | utilise une base d'adressage à `1` |
| `-USEADR` | force l'utilisation explicite des adresses |
| `-CB` | active le mode callback |
| `-HASFTP` | active les fonctions FTP si utilisées par l'équipement |
| `-NDE` | évite la déconnexion sur erreur |
| `-ALARMS` | active la récupération d'alarmes |
| `-LOG` | active les traces |

> Dans la plupart des configurations Modbus TCP, les arguments minimum sont `-DLL TCPIP` et, si nécessaire selon l'équipement, `-ONE`.

#### Arguments complémentaires

| Argument | Commentaire |
|----------|-------------|
| `-1` | force un mode connexion unique |
| `-FFR` | interdit la réutilisation de connexion FTP |
| `-FUFA` | force le mode FTP fresh always |
| `-FUFF` | force le mode FTP fresh on first |
| `-FMC <n>` | limite le nombre maximum de connexions FTP |
| `-NET` | précise le réseau FTP |
| `-ADDR` | précise l'adresse FTP |
| `-DEL` | supprime le fichier après transfert |
| `-SEP <car>` | définit le séparateur CSV |
| `-DEC <car>` | définit le séparateur décimal |
| `-HEAD` | indique qu'un fichier CSV contient un en-tête |
| `-RNT <nom>` | renomme le fichier transféré |

---

### Déclaration d'un modèle d'équipement

> **Comment déclarer un modèle d'équipement ?**
>
> 1. Ouvrir votre projet avec **Dev I/O Studio**
> 2. Réaliser l'**import base binaire** si nécessaire
> 3. Basculer le projet en **lecture/écriture**
> 4. Cliquer-droit sur l'interface d'échanges **DEVIOIEModbus** puis sélectionner **Nouvel équipement**
>
> **Assurez-vous que le service Dev I/O soit arrêté.**

#### Propriétés

| Propriété | Valeur |
|-----------|--------|
| Mnémonique | `Test` |
| Description | `Équipement Modbus` |
| Adresse | `Test` |
| Numéro téléphone | `localhost:502` |
| Temps attente réponse | `5000` |
| Réessais | `3` |

#### Arguments

| Argument | Commentaire |
|----------|-------------|
| `-AUTOCNX` | active la connexion automatique |
| `-MOD <1..255>` | définit l'adresse Modbus de l'esclave |
| `-LOG` | active les traces |

#### Appels sortants

Associer un canal TCP/IP disponible puis renseigner l'appel équipement, par exemple :

```text
-TCP S localhost 502
```

Ce paramètre correspond à l'hôte et au port du serveur Modbus TCP à joindre.

---

### Déclaration de l'interface canal (IC)

#### Propriétés

| Propriété | Valeur |
|-----------|--------|
| Mnémonique | `CI_Socket` |
| Exécutable | `DevIOICSocket.exe` |
| Liaison | `TCPIP` |
| Arguments | (vide) ou `-LOG` |

---

### Déclaration du canal

#### Propriétés

| Propriété | Valeur |
|-----------|--------|
| Mnémonique | `Socket1_channel` |
| Adresse | `Socket1_channel` |
| Arguments | `-LOG` |
| Paramètres entrants | `_CParam_NULL` |
| Famille d'événements | `4` |

#### Appels entrants

| Interface d'échanges | Paramètres |
|----------------------|------------|
| `EI_Modbus` | (vide) |

---

## Blocs Modbus

Un bloc représente une plage d'adresses Modbus lue ou écrite en une seule transaction.

| Type de bloc | Préfixe | Exemple | Usage |
|--------------|:-------:|---------|-------|
| Coils | `C` | `C1/50` | bits lecture/écriture |
| Discrete Inputs | `D` | `D1/50` | bits lecture seule |
| Input Registers | `I` | `I1/50` | registres lecture seule |
| Holding Registers | `H` | `H1/50` | registres lecture/écriture |

### Propriétés principales d'un bloc

| Propriété | Exemple |
|-----------|---------|
| Mnémonique | `REGISTRES` |
| Adresse | `H1/50` |
| Périodicité | `2000` |
| Paramètres | `-SINGLEWRITE` |

> Avec un bloc `H1/50`, DevIO adresse 50 registres à partir du registre `1`.

### Exemples d'adressage de blocs

- `C50/100` : 100 coils à partir de l'adresse 50.
- `D10/10` : 10 entrées discrètes à partir de l'adresse 10.
- `I100/70` : 70 registres d'entrée à partir de l'adresse 100.
- `H0/16` : 16 holding registers à partir de l'adresse 0.

---

## Déclaration des données dans un bloc

Les données sont adressées relativement au début du bloc.

### Adressage des registres

| Adresse interne | Signification |
|-----------------|---------------|
| `[W0]` | premier mot du bloc |
| `[W1]` | deuxième mot du bloc |
| `[W1/3]` | bit `3` du mot `1` |
| `[W4/0/8]` | champ de `8` bits à partir du bit `0` du mot `4` |

### Adressage des booléens

| Adresse interne | Signification |
|-----------------|---------------|
| `[0/0]` | premier bit du bloc |
| `[0/3]` | quatrième bit du premier octet |
| `[1/0]` | premier bit du deuxième octet |

### Types de données supportés

| Format | Taille | Usage courant |
|--------|:------:|---------------|
| `byte` | 1 octet | octet non signé |
| `char` | 1 octet | octet signé |
| `unsigned char` | 1 octet | octet non signé |
| `short` | 2 octets | entier signé 16 bits |
| `unsigned short` | 2 octets | entier non signé 16 bits |
| `int` | 4 octets | entier signé 32 bits |
| `unsigned int` | 4 octets | entier non signé 32 bits |
| `float` | 4 octets | réel simple précision |
| `double` | 8 octets | réel double précision |

> Le choix du type doit rester cohérent avec la taille réelle des registres lus et l'ordre des mots attendu par l'équipement.

### Exemples issus du module XML

| Bloc | Adresse bloc | Variable | Adresse interne |
|------|--------------|----------|-----------------|
| `REGISTRES` | `H1/50` | `REGISTRE1` | `[W0]` |
| `REGISTRES` | `H1/50` | `REGISTRE10` | `[W9]` |
| `BOOLEEN` | `C1/50` | `BOOLEEN1` | `[0/0]` |
| `BOOLEEN` | `C1/50` | `BOOLEEN10` | `[1/1]` |

---

## Accès unitaires

En complément des blocs, certaines données peuvent être déclarées en accès direct.

| Type | Exemple |
|------|---------|
| Coil | `C1000` |
| Discrete Input | `D200` |
| Input Register | `I100` |
| Holding Register | `H0` |

> Les accès unitaires sont surtout utiles pour des variables isolées. Pour un grand nombre de données, privilégier les blocs pour limiter les transactions.

---

## Mise en service et supervision

- Démarrer DevIO puis vérifier que l'interface, le canal et l'équipement passent en état connecté.
- Activer `-LOG` sur l'interface ou le canal pour diagnostiquer les échanges.
- Vérifier en priorité l'adresse IP, le port `502`, l'adresse esclave `-MOD` et la base d'adressage `0` ou `1`.

### Démarrage manuel

L'interface peut être lancée automatiquement par DevIO ou, pour diagnostic, manuellement avec une commande de type :

```bash
DevIOIEModbus.exe -SERVER MonServeurDevIO -NAME Modbus_Interface1 -DLL TCPIP -MOD 1 -ONE
```

### Bonnes pratiques

- Utiliser des mnémoniques explicites pour les interfaces, équipements, blocs et variables.
- Documenter la correspondance entre les adresses Modbus terrain et les variables DevIO.
- Privilégier les blocs pour limiter le nombre de transactions réseau.
- Vérifier avant mise en service la cohérence entre base d'adressage, type de bloc et format de donnée.
- Utiliser `-LOG` lors de la mise au point puis réduire la verbosité en exploitation si nécessaire.

---

## FAQ dépannage rapide

- Équipement non joignable : vérifier l'adresse IP, le port TCP et la connectivité réseau.
- Lecture incohérente : contrôler la base d'adressage et le type de bloc utilisé (`C`, `D`, `I`, `H`).
- Valeurs décalées : vérifier l'adresse du bloc et les adresses internes des variables (`[W0]`, `[W1]`, etc.).
- Écriture refusée : vérifier que la zone ciblée est bien inscriptible et que le bloc n'est pas de type lecture seule.

### Diagnostic

- Utiliser `-LOG` pour obtenir les traces détaillées de communication.
- Contrôler les timeouts et le nombre de réessais configurés.
- Vérifier la cartographie Modbus fournie par le constructeur de l'équipement.
- En cas de doute, valider les échanges avec un simulateur ou un client Modbus tiers.

---

## Annexes utiles

- [Configuration des canaux](../IC/IC.md)
- [Spécification Modbus TCP](https://www.modbus.org/file/secure/modbusprotocolspecification.pdf)
