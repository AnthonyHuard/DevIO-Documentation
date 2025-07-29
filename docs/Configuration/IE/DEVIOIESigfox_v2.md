# DEVIOIESigfoxV2

## Présentation

L’interface d’échange **DevIOIESigfoxV2** permet d’intégrer des équipements Sigfox dans l’environnement DevI/O. Elle gère la communication avec l’API Sigfox, la collecte des messages, la gestion des acquittements, la configuration des équipements et le mapping des données vers DevI/O.

Cette version V2 apporte des options avancées pour la gestion multi-équipements, la personnalisation des URLs, la gestion des alarmes, la bidirectionnalité et l’optimisation des performances.

---

## Options principales

| Option           | Description                                                                 | Valeur par défaut / Exemple                |
|------------------|-----------------------------------------------------------------------------|--------------------------------------------|
| `-SERVER`        | Nom du serveur DevIO                                                        | Obligatoire                                |
| `-NAME`          | Nom de l’interface d’échange                                                | Obligatoire                                |
| `-LOG`           | Active la journalisation                                                    | (flag)                                     |
| `-IHDC`          | Points dédiés aux historiques                                               | (flag)                                     |
| `-BASEURL`       | URL de base de l’API Sigfox                                                 | `https://api.sigfox.com/v2/`               |
| `-BACKURL`       | URL de callback pour les acquittements                                      |                                            |
| `-LISTEN`        | URL d’écoute pour les messages entrants                                      |                                            |
| `-NUD`           | Désactive la réception de données non sollicitées                           | (flag)                                     |
| `-USER`          | Identifiant API Sigfox                                                      | Obligatoire                                |
| `-PWD`           | Mot de passe API Sigfox                                                     | Obligatoire                                |
| `-GRP`           | Groupe d’équipements                                                        |                                            |
| `-VERBOSE`       | Mode verbeux (logs détaillés)                                               | (flag)                                     |
| `-PL`            | Active le mode payload brut                                                 | (flag)                                     |
| `-ALM`           | Les données sont traitées comme des alarmes                                 | (flag)                                     |
| `-MISC`          | Timer ou paramètre additionnel                                              | `0`                                        |
| `-IT`            | Timeout d’inactivité équipements (secondes)                                 | `60`                                       |
| `-CBS`           | Callback service                                                            | `0`                                        |
| `-CBD`           | Callback data                                                               | `0`                                        |
| `-SIGFOX`        | Chemin du fichier d’import Sigfox                                           |                                            |
| `-FR`            | Description en français                                                     | (flag)                                     |
| `-MAXD`          | Nombre maximum de jours d’historique                                        | `0`                                        |
| `-MAXR`          | Nombre maximum d’enregistrements par jour                                   | `0`                                        |
| `-NG`            | Ignore les messages non conformes                                           | (flag)                                     |
| `-ONE`           | Un device par équipement                                                    | (flag)                                     |
| `-FORCEONE`      | Force un device par équipement même si fichier valide                       | (flag)                                     |
| `-BIDIR`         | Active la communication bidirectionnelle                                    | (flag)                                     |
| `-BID`           | Identifiant backend pour organisation avancée                               |                                            |
| `-ETYPE`         | Type d’équipement (voir annexe)                                             |                                            |
| `-M`             | Modèle de bloc                                                              |                                            |
| `-PROXY`         | Proxy HTTP                                                                  |                                            |

---

## Exemples de configuration

### Exemple minimal
```bash
DEVIOIESigfoxV2.exe -SERVER DevIOSRV -NAME SIGFOX1 -USER api_user -PWD api_pwd
```

### Exemple avancé (multi-équipements, logs, payload brut, bidirectionnel)
```bash
DEVIOIESigfoxV2.exe -SERVER DevIOSRV -NAME SIGFOX1 -USER api_user -PWD api_pwd -LOG -PL -BIDIR -BASEURL https://api.sigfox.com/v2/ -GRP Groupe1
```

---

## Conseils et bonnes pratiques

- Toujours sécuriser les identifiants API (`-USER` et `-PWD`)
- Utiliser `-LOG` et `-VERBOSE` pour le diagnostic lors de la mise en service
- Adapter `-IT`, `-MAXD`, `-MAXR` selon la volumétrie des messages attendus
- Utiliser `-BIDIR` uniquement si la communication descendante est requise
- Pour les architectures complexes, exploiter `-GRP`, `-BID`, `-PROXY` et les URLs personnalisées

---

## Limitations et compatibilité

- L’interface nécessite un accès réseau sortant vers l’API Sigfox
- Les options peuvent évoluer selon les versions DevI/O et Sigfox
- Bien vérifier la compatibilité des modèles d’équipements et des blocs

---

## Voir aussi

- [Documentation Sigfox V2 PDF (ancienne version)](../../resources/old documentation/Documentation DevIO - Interface d'Echanges Sigfox V2.pdf)
- [Outils d’administration DevI/O](../../about.md)

---

## Annexe : Équipements Sigfox supportés et variables disponibles

### STREGA

#### Modèle : STREGA-VALVE
| Mnémonique      | Type   | Description                        |
|-----------------|--------|------------------------------------|
| CmdVanne        | BOOL   | Commande d’ouverture/fermeture     |
| StatutVanne     | BOOL   | Statut de la vanne                 |
| SNR             | DOUBLE | Rapport signal/bruit               |
| LinkQuality     | BYTE   | Qualité de lien radio              |
| SeqNumber       | ULONG  | Numéro de séquence                 |
| RSSI            | DOUBLE | Puissance du signal reçu           |
| SignalLevel     | BYTE   | Niveau du signal                   |
| fcnt            | UINT   | Compteur de trames                 |

---

### NKE

#### Modèle : NKE-PILOT
| Mnémonique      | Type   | Description                        |
|-----------------|--------|------------------------------------|
| CmdMode         | BYTE   | Commande de mode                   |
| RelayCMD        | BOOL   | Commande relais                    |
| RelayTOGGLE     | BOOL   | Basculement relais                 |
| RelayPULSE      | BOOL   | Impulsion relais                   |
| RelayPULSETIME  | BYTE   | Durée impulsion relais             |

---

### CONNIT

#### Modèles : Connit-TIC, Connit-TH, Connit-Pulse, Connit-LiveYellowTIC
| Mnémonique      | Type     | Description                        |
|-----------------|----------|------------------------------------|
| PAY_LOAD_W      | ARRAY    | Données brutes                     |
| AES_W           | BOOL     | Sécurité AES                       |
| SPEED_W         | USHORT   | Vitesse                            |
| PERIODDL_W      | USHORT   | Périodicité                        |
| NETWORK_W       | USHORT   | Réseau                             |
| INFOTIC_W       | BOOL     | Info TIC                           |
| SCENARIO_W      | USHORT   | Scénario                           |
| ACCINDEX_W      | USHORT   | Index accès                        |
| ACCDELTA_W      | USHORT   | Delta accès                        |
| TEMPLOW_W       | USHORT   | Température basse                  |
| TEMPHIGH_W      | USHORT   | Température haute                  |

---

### ATIM

#### Modèles : ACW-v3, ACW-v2, ACW-v2-TM2, ACW-v2-TH, ACW-v2-DA1, ACW-v2-TM1, ACW-v2-MIX, ACW-v2-BIN, ACW-v2-MR2, ACW-v2-PIR, ACW-v2-BTN, ACW-v3-MR4, ACW-v3-THAQ, ACW-v3-TMxP, etc.

| Mnémonique             | Type         | Description (si connue)                |
|------------------------|--------------|----------------------------------------|
| SNR                    | DOUBLE       | Rapport signal/bruit                   |
| RSSI                   | DOUBLE       | Puissance du signal reçu               |
| Kind                   | ENUM         | Type de trame/message                  |
| DownlinkAllowed        | BOOL         | Downlink autorisé                      |
| Battery                | DOUBLE       | Niveau de batterie                     |
| Temperature            | DOUBLE       | Température mesurée                    |
| Humidity               | DOUBLE       | Humidité mesurée                       |
| DI1, DI2, DI3, DI4     | BOOL         | Entrées digitales                      |
| AI1, AI2               | DOUBLE       | Entrées analogiques                    |
| Counter1, Counter2     | ULONG        | Compteurs d’impulsions                 |
| Pulse1, Pulse2         | ULONG        | Pulses comptés                         |
| State                  | BYTE/ENUM    | État général de l’équipement           |
| Alarm                  | BOOL         | Présence d’alarme                      |
| ...                    | ...          | ...                                    |

*Remarque : la liste exacte des variables dépend du modèle ACW utilisé et de sa configuration. Se référer à la documentation ATIM ou au code source pour le détail par modèle.*

---

### ELSYS

#### Modèles : ELSYS-ERS, ELSYS-ERS-LITE, ELSYS-ERS-DESK, ELSYS-ERS-EYE, ELSYS-ELT-1, ELSYS-ELT-2-HP, ELSYS-ESM-5K

| Mnémonique         | Type         | Description (si connue)                |
|--------------------|--------------|----------------------------------------|
| SNR                | DOUBLE       | Rapport signal/bruit                   |
| LinkQuality        | ENUM         | Qualité de lien radio                  |
| SeqNumber          | ULONG        | Numéro de séquence                     |
| RSSI               | DOUBLE       | Puissance du signal reçu               |
| SignalLevel        | BYTE         | Niveau de signal                       |
| fcnt               | UINT         | Compteur de trames                     |
| Temperature        | DOUBLE       | Température mesurée                    |
| ExtTemperature     | DOUBLE       | Température externe                    |
| IntTemperature     | DOUBLE       | Température interne                    |
| ExtTemp1           | DOUBLE       | Température externe 1                  |
| ExtTemp2           | DOUBLE       | Température externe 2                  |
| Sound              | DOUBLE       | Niveau sonore                          |
| Pressure           | DOUBLE       | Pression atmosphérique                 |
| Humidity           | USHORT       | Humidité mesurée                       |
| Motion             | USHORT       | Détection de mouvement                 |
| AccMotion          | USHORT       | Mouvement accéléré                     |
| ExtWaterLeak       | USHORT       | Détection de fuite d’eau               |
| CO2                | USHORT       | Taux de CO2                            |
| Luminosity         | USHORT       | Luminosité                             |
| Battery            | USHORT       | Niveau de batterie                     |
| Analog1            | USHORT       | Entrée analogique 1                    |
| Analog2            | USHORT       | Entrée analogique 2                    |
| Pulse1             | USHORT       | Compteur d’impulsions 1                |
| Pulse2             | USHORT       | Compteur d’impulsions 2                |
| ExtDistance        | USHORT       | Distance mesurée (capteur distance)    |
| Lat                | UINT         | Latitude GPS                           |
| Long               | UINT         | Longitude GPS                          |
| Pulse1ABS          | UINT         | Compteur d’impulsions 1 (absolu)       |
| Pulse2ABS          | UINT         | Compteur d’impulsions 2 (absolu)       |
| Occupancy          | BYTE         | Détection de présence                  |
| ExtDigital         | BOOL         | Entrée digitale externe                |
| AccelerationX      | SHORT        | Accélération axe X                     |
| AccelerationY      | SHORT        | Accélération axe Y                     |
| AccelerationZ      | SHORT        | Accélération axe Z                     |
| ...                | ...          | ...                                    |

*Remarque : la disponibilité des variables dépend du modèle ELSYS utilisé et de sa configuration. Se référer à la documentation ELSYS ou au code source pour le détail par modèle.*

---

## Tableau exhaustif des équipements Sigfox supportés (`-ETYPE`)

| Constructeur   | Modèles (`-ETYPE`)                                                                 |
|----------------|------------------------------------------------------------------------------------|
| **ATIM**       | ACW-DAv, ACW-DAc, ACW-TMi, ACW-RS, ACW-v2, ACW-v2-DI2, ACW-v2-DI4, ACW-v2-TM1, ACW-v2-TM1DV5, ACW-v2-DA1, ACW-v2-TH, ACW-v2-TM2, ACW-v2-KEY1, ACW-v2-PC, ACW-v2-WL, ACW-v2-MIX, ACW-v2-BIN, ACW-v2-MR2-EX, ACW-v2-MR2, ACW-v2-PIR, ACW-v2-BTN, ACW-v3, ACW-v3-MR4, ACW-v3-THAQ, ACW-v3-TMxP |
| **ELSYS**      | ELSYS-ERS, ELSYS-ERS-LITE, ELSYS-ERS-DESK, ELSYS-ERS-EYE, ELSYS-ELT-1, ELSYS-ELT-2-HP, ELSYS-ESM-5K |
| **ENLESS**     | ENLESS, TX-TEMP-AMB-200-001, TX-TEMP-AMB-HP-100-001, TX-TEMP-AMB-V2-100-001, TX-TEMP-HUM-AMB-200-002, TX-TEMP-HUM-AMB-HP-100-002, TX-TEMP-HUM-AMB-V2-100-002, TX-TEMP-CONT-300-002, TX-TEMP-CONT-HP-100-000, TX-TEMP-CONT-V2-100-000, TX-PULSE-ATEX-300-010, TX-PULSE-ATEX-HP-100-010, TX-PULSE-ATEX-V2-100-010, TX-PULSE-300-009, TX-PULSE-HP-100-009, TX-CONTACT-300-012, TX-CONTACT-V2-100-012, ENLESS-CO2, ENLESS-4-20mA, ENLESS-0-5V, ENLESS-0-10V, ENLESS-ENERGY |
| **SOFREL**     | SOFREL-TEMP, SOFREL-TEMP-S, SOFREL-TEMP-HR, SOFREL-TEMP-HR-S, SOFREL-TEMP-HR-CO2, SOFREL-TEMP-HR-CO2-S |
| **NKE**        | NKE-PILOT, NKE-INO, NKE-TIC-PMEPMI                                                |
| **STREGA**     | STREGA-VALVE                                                                       |
| **CONNIT**     | Connit-TH, Connit-TIC, Connit-Pulse, Connit-LiveYellowTIC                          |
| **DIEHL**      | DIEHL-SHARKY-775, DIEHL-SCYLAR-INT8, ITRON-CMI4130, DIEHL-HRLc-G3-Sigfox, DIEHL-HRLc-G3-LoRaWAN |
| **EVVOS**      | EVVOS-ONESENSE-P-VOLT, EVVOS-ONESENSE-P-CURR, EVVOS-ONESENSE-P-VOLT-GNSS, EVVOS-ONESENSE-P-CURR-GNSS |
| **EXEM**       | EXEM-OdO, EXEM-OdO-V2                                                              |
| **Nexelec**    | NEXELEC-INSAFE-CARBON, NEXELEC-INSAFE-CARBON-V2, NEXELEC-INSAFE-PILOT, NEXELEC-ATMO-LORA, NEXELEC-FEEL, NEXELEC-RISE, NEXELEC-MOVE, NEXELEC-SIGN |
| **SECBOX**     | SECBoxV1                                                                           |
| **SENSUS**     | SENSUS-POLLUTHERM                                                                  |
| **Skiply**     | SmilioAction_RC1, SmilioAction_RC2, SmilioAction_RC3                               |
| **GESOP**      | GESOP-CEGI-1, GESOP-CEGI-2                                                         |
| **UnaBell**    | UNABELL                                                                            |
| **MClimate**   | MCLIMATE-TVALVE, MCLIMATE-FLOOD, MCLIMATE-TVALVE-OLD, MCLIMATE-FLOOD-OLD           |
| **Kamstrup**   | KAMSTRUP-WM, KAMSTRUP-OMS-LW-WM, KAMSTRUP-CMI4140                                  |
| **EWATTCH**    | EWATTCH_AMB                                                                        |
| **MCF**        | MCF-LW12CO2                                                                        |
| **INEO SENSE** | INS-ACS-SWITCH                                                                     |
| **JSON**       | MODEL_GENERIQUE                                                                    |
| **ENLESS LoRaWAN** | TX-TH-AMB-600-021, TX-VOC-TH-AMB-600-022, TX-CO2-VOC-TH-AMB-600-023, TX-TEMP-INS-600-031, TX-PULSE-600-036, TX-PULSE-ATEX-600-037, TX-PULSE-LED-600-038, TX-CONTACT-600-039, TX-TEMP-CONT2-600-232, TX-4-20-mA-600-035, TX-TH-600-034, TX-TEMP-CONT1-600-032, TX-TEMP-CONT1-MP-600-033, TX-TEMP-CONT2-MP-600-233 |

*Remarque : ce tableau est exhaustif selon les définitions présentes dans IoTDecoderDLL. Pour la correspondance avec les firmwares ou variantes récentes, se référer à la documentation technique de chaque constructeur.*

---

> **Remarque :**
> - Les types sont DEVIO_DATA_BOOL, DEVIO_DATA_BYTE, etc. (voir code source pour correspondance exacte).
> - Les descriptions sont issues du code ou, à défaut, du nom de la variable.
> - Pour chaque modèle, la liste est exhaustive selon l’implémentation actuelle du décodeur.

--- 

## Equipements compatibles

| **Fournisseur**           | **Modèle(s) Sigfox**                                                                                                                                                                                                                                                                                                                                                                                                                                                   |
| ------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| ACW (Atim Cloud Wireless) | ACW-DAv, ACW-DAc, ACW-TMi, ACW-RS, ACW-v2, ACW-v2-DI2, ACW-v2-DI4, ACW-v2-TM1, ACW-v2-TM1DV5, ACW-v2-DA1, ACW-v2-TH, ACW-v2-TM2, ACW-v2-KEY1, ACW-v2-PC, ACW-v2-WL, ACW-v2-MIX, ACW-v2-BIN, ACW-v2-MR2-EX, ACW-v2-MR2, ACW-v2-PIR, ACW-v2-BTN, ACW-v3, ACW-v3-MR4, ACW-v3-THAQ, ACW-v3-TMxP                                                                                                                                                                            |
| Connit                    | Connit-TH, Connit-TIC, Connit-Pulse, Connit-LiveYellowTIC                                                                                                                                                                                                                                                                                                                                                                                                              |
| DIEHL                     | DIEHL-SHARKY-775, DIEHL-SCYLAR-INT8, DIEHL-HRLc-G3-Sigfox                                                                                                                                                                                                                                                                                                                                                                                                              |
| ELSYS                     | ELSYS-ERS, ELSYS-ERS-LITE, ELSYS-ERS-DESK, ELSYS-ERS-EYE, ELSYS-ELT-1, ELSYS-ELT-2-HP, ELSYS-ESM-5K                                                                                                                                                                                                                                                                                                                                                                    |
| ENLESS                    | ENLESS, TX-TEMP-AMB-200-001, TX-TEMP-AMB-HP-100-001, TX-TEMP-AMB-V2-100-001, TX-TEMP-HUM-AMB-200-002, TX-TEMP-HUM-AMB-HP-100-002, TX-TEMP-HUM-AMB-V2-100-002, TX-TEMP-CONT-300-002, TX-TEMP-CONT-HP-100-000, TX-TEMP-CONT-V2-100-000, TX-PULSE-ATEX-300-010, TX-PULSE-ATEX-HP-100-010, TX-PULSE-ATEX-V2-100-010, TX-PULSE-300-009, TX-PULSE-HP-100-009, TX-CONTACT-300-012, TX-CONTACT-V2-100-012, ENLESS-CO2, ENLESS-4-20mA, ENLESS-0-5V, ENLESS-0-10V, ENLESS-ENERGY |
| EVVOS                     | EVVOS-ONESENSE-P-VOLT, EVVOS-ONESENSE-P-CURR, EVVOS-ONESENSE-P-VOLT-GNSS, EVVOS-ONESENSE-P-CURR-GNSS                                                                                                                                                                                                                                                                                                                                                                   |
| EXEM                      | EXEM-OdO, EXEM-OdO-V2                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
| INS                       | INS-ACS-SWITCH                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
| Kamstrup                  | KAMSTRUP-WM, KAMSTRUP-OMS-LW-WM, KAMSTRUP-CMI4140                                                                                                                                                                                                                                                                                                                                                                                                                      |
| MCF                       | MCF-LW12CO2                                                                                                                                                                                                                                                                                                                                                                                                                                                            |
| MClimate                  | MCLIMATE-TVALVE, MCLIMATE-FLOOD, MCLIMATE-TVALVE-OLD, MCLIMATE-FLOOD-OLD                                                                                                                                                                                                                                                                                                                                                                                               |
| Modèle générique          | MODEL\_GENERIQUE                                                                                                                                                                                                                                                                                                                                                                                                                                                       |
| Nexelec                   | NEXELEC-INSAFE-CARBON, NEXELEC-INSAFE-CARBON-V2, NEXELEC-INSAFE-PILOT, NEXELEC-ATMO-LORA, NEXELEC-FEEL, NEXELEC-RISE, NEXELEC-MOVE, NEXELEC-SIGN                                                                                                                                                                                                                                                                                                                       |
| NKE                       | NKE-PILOT, NKE-INO, NKE-TIC-PMEPMI                                                                                                                                                                                                                                                                                                                                                                                                                                     |
| SECBOX                    | SECBoxV1                                                                                                                                                                                                                                                                                                                                                                                                                                                               |
| SENSUS                    | SENSUS-POLLUTHERM                                                                                                                                                                                                                                                                                                                                                                                                                                                      |
| Smilio / Skiply           | SmilioAction\_RC1, SmilioAction\_RC2, SmilioAction\_RC3                                                                                                                                                                                                                                                                                                                                                                                                                |
| SOFREL                    | SOFREL-TEMP, SOFREL-TEMP-S, SOFREL-TEMP-HR, SOFREL-TEMP-HR-S, SOFREL-TEMP-HR-CO2, SOFREL-TEMP-HR-CO2-S                                                                                                                                                                                                                                                                                                                                                                 |
| STREGA                    | STREGA-VALVE                                                                                                                                                                                                                                                                                                                                                                                                                                                           |

### ATIM

#### Modèle : ACW-v3-TMxP

| Variable (mnémonique)         | Type                | Description (si connue)                        | Provenance                |
|-------------------------------|---------------------|------------------------------------------------|--------------------------|
| SNR                           | DOUBLE              | Rapport signal/bruit                           | Backend                  |
| RSSI                          | DOUBLE              | Puissance du signal reçu                       | Backend                  |
| Kind                          | ENUM (MessageKind)  | Type de trame/message                          | Backend                  |
| DownlinkAllowed               | BOOL                | Downlink autorisé                              | Backend                  |
| LinkQuality                   | ENUM                | Qualité de lien radio                          | Backend                  |
| SignalLevel                   | BYTE                | Niveau de signal                               | Backend                  |
| SeqNumber                     | ULONG               | Numéro de séquence                             | Backend                  |
| fcnt                          | UINT                | Compteur de trames                             | Backend                  |
| samplesNbr                    | BYTE                | Nombre d’échantillons                          | Bloc                     |
| historyDepth                  | BYTE                | Profondeur historique                          | Bloc                     |
| transmissionPriod             | USHORT              | Période de transmission                        | Bloc                     |
| periodicTemp                  | DOUBLE (map temp.)  | Température capteur 1 (historique)             | Bloc/Backend             |
| periodicTemp2                 | DOUBLE (map temp.)  | Température capteur 2 (historique)             | Bloc/Backend             |
| periodicHR                    | DOUBLE (map temp.)  | Humidité relative (si capteur présent)         | Bloc/Backend (option)    |
| periodicTOR1 à 4              | BOOL (map temp.)    | Entrées digitales périodiques                  | Bloc/Backend (selon config) |
| alarmTOR1 à 4                 | BOOL                | Alarme sur entrée digitale                     | Bloc/Backend (selon config) |
| periodicCounter1 à 4          | UINT (map temp.)    | Compteurs d’impulsions périodiques             | Bloc/Backend (selon config) |
| periodicVOC                   | UINT (map temp.)    | COV (si capteur présent)                       | Bloc/Backend (option)    |
| periodicCO2                   | UINT (map temp.)    | CO2 (si capteur présent)                       | Bloc/Backend (option)    |
| messageLength                 | USHORT              | Longueur du message                            | Backend                  |
| messageIndex                  | USHORT              | Index du message                               | Backend                  |
| codeError                     | USHORT              | Code erreur                                    | Backend                  |
| high/lowThreshold*            | BOOL                | Dépassement de seuils (temp, HR, VOC, CO2)     | Bloc/Backend (selon capteur) |
| VoltageIdle, VoltageTx        | USHORT              | Tension batterie (repos/émission)              | Bloc/Backend             |
| ...                           | ...                 | ...                                            | ...                      |

*Remarque : la colonne « Provenance » indique si la variable est issue du backend (temps réel), du bloc (sonde/historique), ou des deux selon le contexte d’acquisition.*
