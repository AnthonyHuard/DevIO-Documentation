# DevIOIELacbus

## Introduction

Le protocole **LACBUS-RTU** (et son prédécesseur **SOFBUS-PL**) supporte les services propres au dialogue entre les postes locaux **LACROIX Sofrel** et les postes centraux de télégestion. Il permet de paramétrer, contrôler et agir sur les produits de la gamme SOFREL.

L'interface d'échange **DevIOIELacbus** implémente ces protocoles dans l'environnement **Dev I/O**. Elle se définit comme une couche applicative au-dessus d'une couche transport constituée de trames Modbus (lecture/écriture de mots) : LACBUS-RTU est qualifié d'« extension SOFREL de Modbus ».

**Compatibilité par gamme d'équipement :**

| Équipement | Série | RTC | TCP/IP | TCP/IP + TLS |
|---|:---:|:---:|:---:|:---:|
| S10 | x | x | | |
| S50 | x | x | | |
| S500 | x | x | x | |
| S4 W/TH | x | x | x | x |
| LS / LT | | | x | |

> Les équipements S10, S50 et S500 ne supportant pas LACBUS peuvent être exploités en mode de compatibilité **SOFBUS**.

**Fonctions supportées par gamme :**

| Équipement | Temps réel | Historique | Bilan | Mise à l'heure | Planning |
|---|:---:|:---:|:---:|:---:|:---:|
| S10 | x | x | x | x | x |
| S50 | x | x | x | x | x |
| S500 | x | x | x | x | x |
| S4 W/TH | x | x | x | x | x |
| LS / LT | x | x | x | x | |

L'interface peut lire/écrire des données unitaires ou en blocs (Unités d'Informations, UI), réaliser des bilans et historiques, gérer des programmes horaires et des fichiers de badges de contrôle d'accès. Elle joue le rôle de **maître** (initiative des échanges) mais accepte les appels entrants des postes locaux.

---

## Configuration

### 1. Déclaration de l'interface d'échanges (`IE_LACBUS`)

**Étapes :**

1. Ouvrir le projet avec **Dev I/O Studio**.
2. Réaliser l'**import base binaire** si nécessaire.
3. Basculer le projet en **lecture/écriture**.
4. Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échange**.

> **Attention :** le service Dev I/O doit être **arrêté** avant toute modification.

**Propriétés :**

| Champ | Valeur |
|---|---|
| Mnémonique | libre, ex. `IE_LACBUS` |
| Description | libre (optionnel) |
| Exécutable | `DevioIELacbus.exe` |
| Services empilés | `3` |
| Temps attente réponse | `5000` |
| Réessais | `3` |

**Arguments principaux :**

| Argument | Commentaire |
|---|---|
| `-DLL <filtre>:<RTUMaster\|TCPIP>` | Variante Modbus utilisée par canal ou groupe de canaux (expression régulière possible). Exemple : `-DLL Modem*:RTUMaster,Tcp*:TCPIP` |
| `-PC <numéro poste central>` | Numéro de poste central `[1-4]`, définit la zone mémoire d'historiques lue par défaut |
| `-SOFBUS` | Force la communication en protocole SOFBUS-PL uniquement (tous les équipements doivent alors être SOFBUS) |
| `-IHDC` | Génère des items séparés pour les données temps réel et historiques (double le nombre de points OPC) |
| `-LOG` | Active les traces de fonctionnement |
| `-CTO <secondes>` | Temps maximum d'attente de validation de connexion en appel entrant |
| `-TFLOW <ms>` | Délai minimum avant de considérer une trame Modbus comme terminée |

### 2. Déclaration du modèle d'équipement

**Étapes :**

1. Ouvrir le projet avec **Dev I/O Studio** (si ce n'est pas déjà fait).
2. Réaliser l'**import base binaire** si nécessaire.
3. Basculer le projet en **lecture/écriture**.
4. Clic droit sur l'interface d'échanges **`IE_LACBUS`** créée précédemment → **Nouvel équipement**.

> **Attention :** le service Dev I/O doit être **arrêté** avant toute modification.

**Convention de nommage (obligatoire pour l'autoconfiguration) :**

Le mnémonique du modèle doit commencer par l'une des chaînes suivantes : `S10`, `S15`, `TELBOX`, `CELLBOX`, `S50`, `S500`, `S550`, `LS`.

Exemples : `S500_SOFBUS`, `S500_LACBUS_RTC`, `S50_R3`.

> Pour un S500 en mode LACBUS-RTU, ajouter le mot `LACBUS` au nom du modèle (ex. `S500_LACBUS_MODEL`) afin de le distinguer du format SOFBUS-PL lors des imports depuis l'outil constructeur SOFTOOLS. Par défaut (absence de la mention), le fichier est considéré au format SOFBUS-PL.

**Propriétés :**

| Champ | Valeur |
|---|---|
| Adresse | `??` — sera renseigné manuellement lors de l'autoconfiguration (triplet MOD, ID1, ID2) |
| Temps attente réponse | `5000` |
| Réessais | `3` |
| Canal sortant (IP, Port) | `??` — sera renseigné manuellement lors de l'autoconfiguration |

**Paramètres principaux :**

| Paramètre | Commentaire |
|---|---|
| `-EQPT <n>` | Type d'équipement (`BOX`, `S10`, `S15`, `S50`, `S500`, `S550`, `LS`) |
| `-LACBUS` / `-SOFBUS` | Protocole utilisé pour l'échange de données |
| `-PC <n>` | Numéro mémoire du poste central (1 à 4) |
| `-UPDTIME` | Mise à l'heure automatique de l'équipement |
| `-ACQALARM` | Acquittement automatique des alarmes (activé par défaut) |
| `-AUTOCNX` | connexion automatique de l'équipement |
| `-FULLHISTO` | Remonte l'historique complet (sinon, uniquement l'historique d'alarmes) |
| `-USER` / `-PWD` | Identifiant et mot de passe de connexion au poste local |

> **Adresse (`-MOD n`)** : correspond au numéro du poste local, également utilisé comme adresse Modbus. Les adresses `254` et `255` ne sont pas autorisées.
>
> Chaque équipement doit posséder une identité unique, constituée du triplet **(MOD, ID1, ID2)**, pour être identifié lors d'un appel entrant.

---
### 3. Fichier d'import XML

Pour importer la configuration, créer un fichier xml et importer le dans le repertoire d'échange XML de votre projet **``..\Data\Base\<projet>_DB_BIN_XML\Update\Request``**

Choisissez la version à afficher :

=== "Lacbus TCP/IP"

    <a href="downloads/Lacbus_TCPIP.xml" download="Lacbus_TCPIP.xml" style="display: inline-block; padding: 8px 16px; background-color: #17a2b8; color: white; border-radius: 4px; text-decoration: none; font-weight: bold; margin-bottom: 15px;">Télécharger</a>

    ```xml

    <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
    <DevioDbUpdate DevIO="17.5.16008" DLL="1.0" DateTime="2026/04/16 10:49:07" ResultatDecouverte="0">
      <IE Mnemonic="IE_LACBUS" Description="" Program="DevIOIELacbus.exe" Arguments="-LOG -IHDC -IAA 17 -DLL TCPIP -PC 1" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
      <IC Mnemonic="IC_TCPIP" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
        <Channel Mnemonic="Canal_TCP" Description="" Address="Canal_TCP" Parameters="" Arguments="" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
          <In Interface="IE_LACBUS" Parameters="-TCP 502" ResultatDecouverte="0"/>
        </Channel>
      </IC>
    <Device Mnemonic="S500_LACBUS_IP" Address="??" Modele="S500_LACBUS_IP" NumeroTelephone="??:502" ResultatDecouverte="0">
        <DeviceParameters Description="" Parameters="-UPDTIME -FULLHISTO -ACQALARM -EQPT S500 -TFLOW 1000 -PC 1" Timeout="5000" Retries="3" Event="6" OPC="0" Archive="0" LastValue="0" SNMP="0"/>
        <Parameters>
          <Connection Channel="Canal_TCP" Parameters="_CParam_NULL" DeviceCall="-TCP S ?? 502"/>
        </Parameters>
        <NoBlocks/>
      </Device>
    </DevioDbUpdate>
    ```

=== "Lacbus TLS"

    <a href="downloads/Lacbus_TLS.xml" download="Lacbus_TLS.xml" style="display: inline-block; padding: 8px 16px; background-color: #17a2b8; color: white; border-radius: 4px; text-decoration: none; font-weight: bold; margin-bottom: 15px;">Télécharger</a>

    ```xml

    <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
    <DevioDbUpdate DevIO="17.5.15287" DLL="1.0" DateTime="2026/04/13 15:00:00" ResultatDecouverte="0">
      <IE Mnemonic="IE_LACBUS_TLS" Description="" Program="DevIOIELacbus.exe" Arguments="-LOG -IHDC -IAA 17 -DLL Canal_TCP_Secure*:TCPIP,Canal_TCP_Secure_2*:TCPIP -PC 1" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
      <IC Mnemonic="IC_TCPIP" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
        <Channel Mnemonic="Canal_TCP_Secure" Description="" Address="Canal_TCP_Secure" Parameters="" Arguments="-LOG -CERT scada.devIO -MODE sofrel -LM -NOCRL" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
          <In Interface="IE_LACBUS_TLS" Parameters="-TLS 802" ResultatDecouverte="0"/>
        </Channel>
        <Channel Mnemonic="Canal_TCP_Secure_2" Description="" Address="Canal_TCP_Secure_2" Parameters="" Arguments="-LOG -CERT scada.devIO2 -MODE sofrel -LM -NOCRL" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" ResultatDecouverte="0">
          <In Interface="IE_LACBUS_TLS" Parameters="-TLS 802" ResultatDecouverte="0"/>
        </Channel>
      </IC>
      <Device Mnemonic="S500_LACBUS_Model_Secure_1" Address="??" Modele="S500_LACBUS_Model_Secure_1" Interface="DEVIOSRVIE_LACBUS" NumeroTelephone="" ResultatDecouverte="0">
        <DeviceParameters Description="" Parameters="-OSEC 17 -UPDTIME -FULLHISTO -ACQALARM -EQPT S500" Timeout="5000" Retries="3" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0"/>
        <Parameters>
          <Connection Channel="Canal_TCP_Secure" Parameters="Param_TCPIP" DeviceCall="-TLS S ?? 802" ResultatDecouverte="0"/>
        </Parameters>
        <NoBlocks/>
      </Device>
    </DevioDbUpdate>
    ```

---

## Détails techniques

### Modes de fonctionnement

**Mode LACBUS-RTU** — blocs disponibles (S500, LS) :

| Bloc | Adresse | Type E/S |
|---|---|---|
| UI des états et valeurs instantanés | `UI_I` | E/S |
| UI des valeurs historiques | `UI_H` | E |
| Table de contrôle | `TC` | E |
| Informations Poste Local | `Infos_PL` | E |

**Mode SOFBUS-PL** — blocs disponibles selon la gamme (S10/S15, S50, S500, BOX) :

| Bloc | Adresse | Type E/S |
|---|---|---|
| UI de consignes | `UI_C` | E/S |
| UI des états instantanés | `UI_I` | E |
| UI de réglages | `UI_R` | E/S |
| UI des valeurs de bilans | `UI_B` | E |
| UI des valeurs historiques | `UI_H` | E |
| Table de contrôle | `TC` | E |

> Au niveau de Dev I/O Studio, les **Unités d'Informations (UI)** correspondent aux **blocs**. Chaque équipement dispose d'une **table de contrôle** décrivant les adresses et longueurs des informations disponibles.

### Règles d'adressage

**Norme LACBUS** — une adresse de donnée est unique parmi tous les types possibles (si `DI1` existe, ni `AI1` ni `DO1` ne peuvent exister à la même adresse).

| Donnée | Mnémonique | Format |
|---|---|---|
| Entrée logique | `DIx` (I) | BOOL |
| Entrée analogique | `AIx` (I) | DOUBLE |
| Sortie logique | `DOx` (I) | BOOL |
| Sortie analogique | `AOx` (I) | DOUBLE |
| Compteur | `AIx` (I) | DOUBLE |
| Apparition/disparition alarme | `DIAlarmx` (H) | BOOL |
| Numéro du PL | `NPL` (TC) | USHORT |
| Codes d'identification | `ID1` / `ID2` (TC) | USHORT |

**Norme SOFBUS** — une adresse est réutilisable par type de donnée (`TC1`, `TR1`, `TL1` peuvent coexister à la même adresse numérique).

| Donnée | Mnémonique | Format |
|---|---|---|
| Consigne TOR | `TCx` (C) | BOOL |
| TéléSignalisation | `TSx` (I) | BOOL |
| TéléMesure | `TMx` (I) | (U)SHORT |
| TéléComptage | `TLx` (I) | UINT |
| TéléRéglage | `TRx` (R) | (U)SHORT |
| Moyenne / Min / Max (bilan) | `TMMoyx` / `TMMinx` / `TMMaxx` (B) | (U)SHORT |
| Apparition/disparition alarme | `TSAlarmx` (H) | BOOL |
| Numéro du PL | `NPL` (TC) | USHORT |

### Historique

L'historique s'appuie sur le bloc du même nom que celui contenant les variables temps réel correspondantes (`UI_H` par défaut pour S50, S500, LS ou BOX). L'adresse du bloc et des données d'historique reprend celle du bloc et de la donnée correspondants.

| Paramètre | Commentaire |
|---|---|
| `-ALARMS` | Inclut les historiques d'alarmes |
| Répertoire de stockage | dossier de destination des fichiers d'archives |

### Fichier (plannings et badges)

Cette entité gère en lecture/écriture les **programmes horaires**, et, uniquement en LACBUS-RTU, les **fichiers de badges** de contrôle d'accès.

| Champ | Valeur |
|---|---|
| Mnémonique | doit être strictement `Planning` |
| Adresse | doit être strictement `Planning` |

**Format des fichiers de badges (CSV) :**

```
N° d'information 1;Code hexadécimal du badge 1
...
N° d'information n;Code hexadécimal du badge n
```

### Liaison sécurisée TLS

L'interface DEVIOIELacbus peut communiquer en **LACBUS TLS**, avec une infrastructure PKI neutre (CA au choix : Microsoft CA, OpenSSL, EJBCA, Vault, etc.).

**Étapes principales :**

1. Installer ou réutiliser une autorité de certification (CA).
2. Exporter la chaîne de confiance (CA racine et intermédiaire) au format `.CER`, `.CRT` ou `.PEM`.
3. Générer les CSR pour l'équipement et pour Dev I/O.
4. Signer les CSR avec la CA (récupérer certificats signés, CRL/OCSP si nécessaire).
5. Importer sur l'équipement et sur Dev I/O : CA, certificat signé, CRL/OCSP.
6. Configurer le canal en mode TLS (port, certificat lié).
7. Tester la connexion (en cas d'échec : vérifier la chaîne de certificats, l'horodatage, la CRL/OCSP, le nom commun).

> Le certificat Dev I/O doit commencer par le préfixe `scada.` (ex. `scada.devIO`).

**Configuration du canal TLS — arguments clés :**

| Argument | Description |
|---|---|
| `-CERT <nom>` | Nom du certificat Dev I/O à utiliser (doit commencer par `scada`) |
| `-MODE sofrel` | Active le mode LACBUS TLS (obligatoire) |
| `-NOCRL` | Désactive la vérification de la liste de révocation (par défaut) |
| `-DCRL` | Active la vérification dynamique de la liste de révocation |
| `-LM` | Recherche les certificats dans le magasin de l'ordinateur local (par défaut : utilisateur actuel) |
| `-KAP <ms>` | Keep-alive period |
| `-KAI <ms>` | Keep-alive idle |

**Gestion multi-certificat :** Dev I/O peut gérer plusieurs CA simultanément. Il faut alors répéter le cycle complet (CA → certificat équipement → certificat Dev I/O) pour chaque autorité, créer un canal par certificat, et nommer chaque certificat Dev I/O avec le préfixe `scada.` (ex. `scada.devIO1`, `scada.devIO2`).

### Modules de configuration XML (autoconfiguration)

Le serveur Dev I/O doit être actif pour ces opérations.

**Par autodécouverte** (nécessite une connexion physique à l'équipement) : renseigner Poste local, ID1, ID2, adresse IP, port et mnémonique, puis cliquer sur **Découvrir**.

**Par import de fichier** (pour les équipements ne supportant pas l'autodécouverte) : importer le fichier d'export constructeur (SOFTOOLS, format `.txt`), renseigner les mêmes champs, puis cliquer sur **Découvrir** pour une configuration hors connexion.

### Paramétrage des modems (liaison RTC)

Chaque gamme SOFREL impose une modulation et une vitesse spécifiques :

| Poste Local | Protocole | Modulation | Vitesse (bits/s) |
|---|---|---|---|
| S10 | SOFBUS-PL | V21 | 300 |
| S15 | SOFBUS-PL | V22 | 1200 |
| S50 modem 1200 | SOFBUS-PL | V22 | 1200 |
| S50 modem 33,6k | SOFBUS-PL | V32 à V34 | 9600 à 33600 |
| TelBox | SOFBUS-PL | V23 | 75 / 1200 |
| CellBox (GSM) | SOFBUS-PL | V32 | 9600 |
| S500 | SOFBUS-PL et LACBUS-RTU | V32 à V34, TCP/IP | 9600 à 33600 |
| LS10 / LS42 | LACBUS-RTU | TCP/IP via GPRS uniquement | — |

En communication sortante, le modem piloté par Dev I/O doit être calé sur la modulation imposée par le poste local, via des commandes HAYES spécifiques (paramétrage du canal).

## FAQ et dépannage
 
### Problèmes courants
 
**Q : L'équipement LACBUS/SOFBUS ne répond pas**
- Vérifier l'adresse IP et le port (802 en TLS, 502 en Modbus TCP classique)
- Contrôler le triplet d'identité de l'équipement (MOD, ID1, ID2)
- Vérifier que le mnémonique du modèle commence bien par le préfixe attendu (`S10`, `S50`, `S500`, `S4`, `LS`, etc.)
- Tester la connectivité réseau (ping)

**Q : L'équipement ne communique qu'en SOFBUS-PL alors qu'il devrait utiliser LACBUS-RTU (ou l'inverse)**
- Vérifier l'argument `-SOFBUS` sur l'interface d'échanges (force tous les équipements en SOFBUS-PL)
- Pour panacher les deux modes, ne pas positionner `-SOFBUS` au niveau de l'interface, mais uniquement sur les équipements concernés
- Vérifier que le protocole (`-LACBUS` / `-SOFBUS`) est bien renseigné dans les paramètres de l'équipement

**Q : Les historiques ou bilans ne remontent pas**
- Vérifier le numéro de poste central (`-PC`, de 1 à 4)
- Ajouter `-FULLHISTO` si l'historique complet est attendu (sinon, seul l'historique d'alarmes est remonté)
- Contrôler que le type d'équipement supporte les bilans (non disponibles sur toutes les gammes)

**Q : La connexion TLS échoue**
- Vérifier que le certificat Dev I/O commence bien par le préfixe `scada.`
- Contrôler la validité et la chaîne de confiance du certificat (CA approuvée, non expiré, non révoqué)
- Vérifier la synchronisation horaire entre l'équipement et le serveur
- Consulter le code d'erreur retourné par DevIOICSocket (voir Annexes) pour identifier la cause exacte

**Q : Les alarmes ne s'acquittent pas automatiquement**
- Vérifier l'argument `-ACQALARM` sur l'équipement (activé par défaut)
- Noter qu'en cas de perte de connexion, l'acquittement n'a pas lieu et le transmetteur poursuit son cycle de report
### Diagnostic
 
- Utiliser `-LOG` sur l'interface d'échanges pour activer les traces détaillées (nécessite également de cocher « Traces écran »)
- Vérifier le rôle de l'argument `-CTO` en cas de coupure anormale sur appel entrant (transmetteur non configuré)
- Utiliser le module de configuration XML (autodécouverte) pour valider la configuration réseau d'un équipement avant intégration définitive
---
 
## Annexes et références utiles
 
- Codes d'erreur de connexion sécurisée (DevIOICSocket) : certificat non approuvé, expiré, révoqué, chaîne de révocation inaccessible, etc.
- Documentation technique des équipements LACROIX Sofrel (SOFTOOLS)