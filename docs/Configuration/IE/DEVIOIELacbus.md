# DEVIOIELacbus

L'interface d'échange **DEVIOIELacbus** supporte les services propres au dialogue entre les postes locaux de la marque **LACROIX Sofrel** et **Dev I/O**.

---

## Compatibilité

|           | Série | RTC | TCPIP | TCPIP/TLS |
|-----------|:-----:|:---:|:-----:|:---------:|
| S10       | x     | x   |       |           |
| S50       | x     | x   |       |           |
| S500      | x     | x   | x     |           |
| S4 W/TH   | x     | x   | x     | x         |
| LS / LT   |       |     | x     |           |

> **Note :** L'interface DEVIOIELacbus offre une compatibilité **SOFBUS** pour les équipements ne supportant pas le protocole **LACBUS** (S10, S50 et S500 en mode compatibilité SOFBUS).

---

## Fonctions supportées

|           | Temps-Réel | Historique | Bilan | Mise à l'heure | Planning |
|-----------|:----------:|:----------:|:-----:|:--------------:|:--------:|
| S10       | x          | x          | x     | x              | x        |
| S50       | x          | x          | x     | x              | x        |
| S500      | x          | x          | x     | x              | x        |
| S4 W/TH   | x          | x          | x     | x              | x        |
| LS / LT   | x          | x          | x     | x              |          |

---

## Paramètres et configuration

### Exemples de configuration XML

=== "Lacbus TCP/IP"

    ```xml
    <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
    <DevioDbUpdate DevIO="17.5.15287" DLL="1.0" DateTime="2026/04/13 15:00:00" ResultatDecouverte="0">
      <IE Mnemonic="IE_LACBUS" Description="" Program="DevIOIELacbus.exe" Arguments="-LOG -IHDC -IAA 17 -DLL TCPIP -PC 1" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
      <IC Mnemonic="IC_TCPIP" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
        <Channel Mnemonic="Canal_TCP" Description="" Address="Canal_TCP" Parameters="" Arguments="" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
          <In Interface="IE_LACBUS" Parameters="-TCP 502" ResultatDecouverte="0"/>
        </Channel>
      </IC>
      <Device Mnemonic="S500_LACBUS_IP" Address="??" Modele="S500_LACBUS_IP" Interface="DEVIOSRVIE_LACBUS" NumeroTelephone="??:502" ResultatDecouverte="0">
        <DeviceParameters Description="" Parameters="-UPDTIME -FULLHISTO -ACQALARM -EQPT S500" Timeout="5000" Retries="3" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0"/>
        <Parameters>
          <Connection Channel="Canal_TCP" Parameters="Param_TCPIP" DeviceCall="-TCP S ?? 502" ResultatDecouverte="0"/>
        </Parameters>
        <NoBlocks/>
      </Device>
    </DevioDbUpdate>
    ```

=== "Lacbus TLS"

    ```xml
    <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
    <DevioDbUpdate DevIO="17.5.15287" DLL="1.0" DateTime="2026/04/13 15:00:00" ResultatDecouverte="0">
      <IE Mnemonic="IE_LACBUS_TLS" Description="" Program="DevIOIELacbus.exe" Arguments="-LOG -IHDC -IAA 17 -DLL Canal_TCP_Secure*:TCPIP,Canal_TCP_Secure_2*:TCPIP -PC 1" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
      <IC Mnemonic="IC_TCPIP" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
        <Channel Mnemonic="Canal_TCP_Secure" Description="" Address="Canal_TCP_Secure" Parameters="" Arguments="-LOG -CERT scada.devIO -MODE sofrel -LM -NOCRL" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
          <In Interface="IE_LACBUS_TLS" Parameters="-TLS 802" ResultatDecouverte="0"/>
        </Channel>
        <Channel Mnemonic="Canal_TCP_Secure_2" Description="" Address="Canal_TCP_Secure_2" Parameters="" Arguments="-LOG -CERT scada.devIO2 -MODE sofrel -LM -NOCRL" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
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

> Pour un import XML, déposer le fichier dans le répertoire d'échange XML du projet :
> `..\Data\Base\<projet>_DB_BIN_XML\Update\Request`

---

### Déclaration de l'interface d'échange

> **Comment déclarer l'interface d'échange ?**
>
> 1. Ouvrir votre projet avec **Dev I/O Studio**
> 2. Réaliser l'**import base binaire** si nécessaire
> 3. Basculer le projet en **lecture/écriture**
> 4. Cliquer-droit sur **Interfaces d'échanges** et sélectionner **Nouvelle interface d'échange**
>
> **Assurez-vous que le service Dev I/O soit arrêté.**

#### Propriétés

| Propriété              | Valeur            |
|------------------------|-------------------|
| Mnémonique             | Nom logique de l'interface d'échanges |
| Description            | Description logique de l'interface d'échanges |
| Exécutable             | `DevioIELacbus.exe` |
| Services empilés       | `3` |
| Temps attente réponse  | `5000` |
| Réessais               | `3` |

#### Arguments

La liste des arguments est décrite ci-dessous. Chaque paramètre peut être déclaré directement par son acronyme ou via le formulaire accessible par le bouton `[...]`.

| Argument | Commentaire |
|----------|-------------|
| `-DLL <RTUMaster> \| <TCPIP>` | Variante Modbus (`RTUMaster` ou `TCPIP`). Une expression régulière permet de spécifier une variante en fonction du canal utilisé. Exemple : `-DLL Modem*:RTUMaster,Tcp*:TCPIP` |
| `-PC <numéro poste central>` | Numéro de poste central `[1-4]` — spécifie la zone mémoire de l'équipement à interroger par défaut |
| `-SOFBUS` | Indique à l'interface d'échange de ne communiquer qu'en protocole SOFBUS. Tous les équipements configurés doivent alors être des équipements SOFBUS |
| `-IHDC` | Indique que les demandes d'autodécouverte ou d'importation de configuration génèrent des items séparés pour les données temps réelles et historiques |
| `-LOG` | Active les traces |

---

### Déclaration d'un modèle d'équipement

> **Comment déclarer un modèle d'équipement ?**
>
> 1. Ouvrir votre projet avec **Dev I/O Studio**
> 2. Réaliser l'**import base binaire** si nécessaire
> 3. Basculer le projet en **lecture/écriture**
> 4. Cliquer-droit sur l'interface d'échanges **DEVIOIELacbus** préalablement déclarée et sélectionner **Nouvel équipement**
>
> **Assurez-vous que le service Dev I/O soit arrêté.**

#### Propriétés

| Propriété             | Valeur |
|-----------------------|--------|
| Mnémonique            | Nom logique de l'équipement modèle |
| Description           | Description logique de l'équipement modèle |
| Adresse               | `??` |
| Temps attente réponse | `5000` |
| Réessais              | `3` |
| Utilisateur           | *(selon configuration)* |
| Mot de passe          | *(selon configuration)* |

> Le **mnémonique** du modèle doit commencer par l'une des chaînes suivantes : `S10`, `S50`, `S500`, `S4`, `LS`.
>
> Il est recommandé d'adopter un mnémonique permettant d'identifier facilement le type d'équipement, son protocole et sa couche de communication. Exemples :
> - `S500_LACBUS_IP`
> - `S500_SOFBUS_IP`
> - `S4_LACBUS_TLS`

#### Arguments

| Argument | Commentaire |
|----------|-------------|
| `-DLL <RTUMaster> \| <TCPIP>` | Variante Modbus (`RTUMaster` ou `TCPIP`) |
| `-PC <numéro poste central>` | Numéro de poste central `[1-4]` |
| `-SOFBUS` | Indique à l'interface d'échange de ne communiquer qu'en protocole SOFBUS |
| `-IHDC` | Génère des items séparés pour les données temps réelles et historiques |
| `-LOG` | Active les traces |

#### Appels sortants

Associer un ou plusieurs canaux disponibles. Se référer à la documentation **Interface canal** pour en ajouter.

---

## Liaison sécurisée TLS

L'interface **DEVIOIELacbus** communique en **LACBUS TLS**. Suivez ces grandes étapes pour une mise en œuvre PKI neutre.

1. Installer ou réutiliser votre CA (Microsoft CA, OpenSSL, EJBCA, Vault, etc.).
2. Exporter la chaîne de confiance (CA racine et intermédiaire) dans un format compatible (`.CER`, `.CRT`, `.PEM`).
3. Générer les CSR pour l'équipement et pour Dev I/O (soit depuis l'équipement, soit depuis le serveur SCADA).
4. Signer les CSR avec la CA et récupérer les certificats signés (+ CRL/OCSP si besoin).
5. Importer sur l'équipement et Dev I/O : CA, certif signé, CRL/OCSP.
6. Configurer le canal TLS en mode sécurisé (port TLS, certif lié, connexion TLS sur le canal).
7. Tester la connexion : réussite TLS ou erreur (en cas d’échec, vérifier chaîne, horodatage, CRL/OCSP, nom commun).

> Note : l’interface appelle le certificat Dev I/O `scada.*`, mais le nom exact peut dépendre de votre politique d'entreprise.

### Étapes de configuration minimales

- Créer la CA (ou utiliser l'existante).
- Générer CSR sur équipement et sur Dev I/O.
- Produire certif signés avec CA.
- Importer tous les certificats nécessaires et valider la chaîne.
- Activer TLS sur le canal et tester la liaison.

---

### Points clés

- Utilisez votre propre PKI. Les outils mentionnés (S4-Keys, XCA, CertLM, etc.) sont des exemples uniquement.
- Assurez la synchronisation horaire entre équipement et serveur pour éviter des erreurs de validité.
- Gardez une procédure d’expiration/renouvellement en place (certificats, CRL).

---

### Exemple simplifié de commande de certificat Dev I/O

1. Générer la CSR depuis le serveur Dev I/O (OpenSSL, certreq ou équivalent).
2. Signer avec la CA.
3. Importer dans Dev I/O (format accepté: `.PFX` recommandé si clé privée incluse).
4. Lier le certificat dans la définition du canal TLS.

---

### Vérification

- connexion TLS établie
- certificat non expiré
- certificat émis par CA de confiance
- CRL/OCSP correct

---

### Rappel interface Dev I/O

- `-DLL ...` et options de canal restent applicables.
- `-CERT` doit pointer sur le certificat Dev I/O configuré.

---

### Configurer le projet dans Dev I/O Studio

#### Paramètres canal

Configurer les paramètres TCP avec une durée de session et un délai d'inactivité adaptés à l'environnement réseau.

| Propriété              | Valeur exemple |
|------------------------|----------------|
| Mnémonique             | `Param_TCP` |
| Durée session maximum  | `900` s |
| Délai d'inactivité     | `60` s |

#### Interface canal

| Propriété    | Valeur |
|--------------|--------|
| Mnémonique   | `IC_Socket` |
| Exécutable   | `DevIOICSocket.exe` |
| Liaison      | `TCPIP` |

#### Canal

Dans les **Arguments** du canal, préciser le certificat à utiliser :

```
-LOG -KAP 5000 -KAI 15000 -MODE sofrel -CERT scada.devIO
```

| Argument | Description |
|----------|-------------|
| `-LOG` | Active les traces |
| `-KAP <ms>` | Keep-alive period en millisecondes |
| `-KAI <ms>` | Keep-alive idle en millisecondes |
| `-MODE sofrel` | Active le mode LACBUS TLS |
| `-CERT <nom>` | Nom du certificat Dev I/O à utiliser (doit commencer par `scada`) |

Associer l'interface d'échanges **IE_LACBUS** en appels entrants.

| Propriété             | Valeur exemple |
|-----------------------|----------------|
| Mnémonique            | `Canal_TCP_Secure` |
| Paramètres entrants   | `Param_TCP` |
| Port                  | `802` |
| Protocole             | `TLS` |

#### Interface d'échanges

| Propriété              | Valeur |
|------------------------|--------|
| Mnémonique             | `IE_LACBUS` |
| Exécutable             | `DevIOIELacbus.exe` |
| Arguments              | `-LOG -DLL Canal_TCP*:TCPIP -CTO 5` |
| Temps attente réponse  | `5000` ms |
| Réessais               | `3` |
| Services empilés       | `3` |

#### Équipement

| Propriété             | Valeur exemple |
|-----------------------|----------------|
| Mnémonique            | `S500_LACBUS_SECURE` |
| Arguments             | `-UPDTIME -FULLHISTO -ACQALARM -EQPT S500 -PC 1` |
| Canal sortant         | `Canal_TCP_Secure`, port `802`, protocole `TLS` |
| Temps attente réponse | `10000` ms |
| Réessais              | `3` |

> Le mnémonique de l'équipement doit commencer par l'une des chaînes reconnues : `S10`, `S50`, `S500`, `S4`, `LS`.

---

### Gestion multi-certificat

Dev I/O peut gérer simultanément plusieurs autorités de certification distinctes. Pour cela :

- Répéter le cycle complet (création CA → certificat équipement → certificat Dev I/O) pour chaque autorité
- Les certificats Dev I/O doivent commencer par `scada.` (ex. : `scada.devIO1`, `scada.devIO2`)
- Installer l'ensemble des CA et certificats Dev I/O sur le poste Dev I/O (un certificat par CA)
- Créer **un canal par certificat** dans Dev I/O Studio et associer les modèles d'équipement aux canaux correspondants
- Modifier la configuration des équipements existants si la gestion multi-CA n'avait pas été anticipée initialement

---

### Démarrage et auto-configuration

1. Lancer le serveur Dev I/O en **mode console** ou en **service Windows**
2. Ouvrir le **module de configuration XML** de Dev I/O
3. Lancer une **auto-découverte** de l'équipement Sofrel S4, suivie d'une **auto-configuration**
