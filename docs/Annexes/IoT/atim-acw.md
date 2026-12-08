---
module: ATIM (ACW)
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Vérification et mise à jour sur le décodeur IoT DevI/O 17.5 (modèles, adresses, formats, sens)
    version: '17.5'
---

# ATIM (ACW)

Cette page décrit les données créées par DevI/O pour les capteurs ATIM de la gamme ACW : ACW-DA, ACW-TMi, ACW-RS, ACW-v2, ACW-v3 et passerelle ACW-DINRSM-V2. Pour les modèles ACW-v2 et ACW-v3, le bloc DOWNLINK contient des paramètres et commandes communs (date, trame de vie, redémarrage, etc.) complétés selon le modèle.

Les données sont créées par l'autodécouverte des interfaces d'échanges IoT de DevI/O qui utilisent le décodeur IoT commun : LoRaWAN, Orange, Sigfox et Objenious. Elles sont décrites ci-dessous modèle par modèle ; le modèle est le type de capteur indiqué dans la configuration (fichier des capteurs ou type de l'équipement DevI/O).

**Remarque** : saisissez le nom du modèle en respectant la casse indiquée dans les titres ci-dessous. Le choix du décodeur ne tient pas compte de la casse, mais la création des données compare le nom exact du modèle : avec une casse différente, une partie des données n'est pas créée.

Conventions des tableaux :

- « XXXX » représente l'identifiant du capteur : l'adresse du capteur (par exemple le DevEUI en LoRaWAN) est placée devant l'adresse de chaque donnée, séparée par « _ ». Dans le mnémonique, ce préfixe est omis lorsque l'équipement DevI/O ne gère qu'un seul capteur. Avec l'interface Objenious, ni l'adresse ni le mnémonique ne sont préfixés.
- Le mnémonique est créé en français lorsque le paramètre `-FR` est positionné sur l'équipement DevI/O, en anglais sinon. Lorsque les deux libellés diffèrent, ils sont donnés sous la forme « français / anglais ».
- Les données UPLINK sont des données en lecture, alimentées par les trames reçues du capteur. Les données DOWNLINK sont des données en lecture/écriture, regroupées dans le bloc DOWNLINK du capteur ; ce bloc n'est créé que si la liaison descendante est activée pour le capteur (ou pour l'interface d'échanges, selon l'interface).
- « Unité déclarée » et « libellé état 0 / état 1 » reprennent les valeurs renseignées par DevI/O dans les paramètres de la donnée.
- Les données de qualité de liaison (rapport signal/bruit, puissance du signal, compteur de trames, etc.) ajoutées par l'interface d'échanges elle-même ne sont pas reprises dans cette page : elles dépendent de l'interface et non du modèle de capteur.

## ACW-DAv

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_VALEUR` / `XXXX_VALUE` | `XXXX_VALUE` | DOUBLE | Valeur mesurée. Unité déclarée : « Volt ». |
| `XXXX_DI1` | `XXXX_DI1` | BOOL | Entrée numérique 1. |
| `XXXX_DI2` | `XXXX_DI2` | BOOL | Entrée numérique 2. |
| `XXXX_NIVEAU_DI1` / `XXXX_LEVEL_DI1` | `XXXX_LEVEL_DI1` | BOOL | Niveau de l'entrée numérique 1. |
| `XXXX_NIVEAU_DI2` / `XXXX_LEVEL_DI2` | `XXXX_LEVEL_DI2` | BOOL | Niveau de l'entrée numérique 2. |
| `XXXX_MESURE` / `XXXX_MEASURE` | `XXXX_MEASURE` | BOOL | Indicateur de mesure. |
| `XXXX_BATTERIE_FAIBLE` / `XXXX_LOW_BATTERY` | `XXXX_LOW_BATTERY` | BOOL | Batterie faible. |
| `XXXX_SEUIL_BAS` / `XXXX_LOWER_TRESHOLD` | `XXXX_LOWER_TRESHOLD` | BOOL | Alerte seuil bas. |
| `XXXX_SEUIL_HAUT` / `XXXX_HIGH_TRESHOLD` | `XXXX_HIGH_TRESHOLD` | BOOL | Alerte seuil haut. |
| `XXXX_CNT_TRAME` / `XXXX_FRAME_COUNT` | `XXXX_FRAME_COUNT` | USHORT | Compteur de trames. |

**DOWNLINK**

Aucune donnée en écriture.

## ACW-DAc

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_VALEUR` / `XXXX_VALUE` | `XXXX_VALUE` | DOUBLE | Valeur mesurée. Unité déclarée : « mA ». |
| `XXXX_DI1` | `XXXX_DI1` | BOOL | Entrée numérique 1. |
| `XXXX_DI2` | `XXXX_DI2` | BOOL | Entrée numérique 2. |
| `XXXX_NIVEAU_DI1` / `XXXX_LEVEL_DI1` | `XXXX_LEVEL_DI1` | BOOL | Niveau de l'entrée numérique 1. |
| `XXXX_NIVEAU_DI2` / `XXXX_LEVEL_DI2` | `XXXX_LEVEL_DI2` | BOOL | Niveau de l'entrée numérique 2. |
| `XXXX_MESURE` / `XXXX_MEASURE` | `XXXX_MEASURE` | BOOL | Indicateur de mesure. |
| `XXXX_BATTERIE_FAIBLE` / `XXXX_LOW_BATTERY` | `XXXX_LOW_BATTERY` | BOOL | Batterie faible. |
| `XXXX_SEUIL_BAS` / `XXXX_LOWER_TRESHOLD` | `XXXX_LOWER_TRESHOLD` | BOOL | Alerte seuil bas. |
| `XXXX_SEUIL_HAUT` / `XXXX_HIGH_TRESHOLD` | `XXXX_HIGH_TRESHOLD` | BOOL | Alerte seuil haut. |
| `XXXX_CNT_TRAME` / `XXXX_FRAME_COUNT` | `XXXX_FRAME_COUNT` | USHORT | Compteur de trames. |

**DOWNLINK**

Aucune donnée en écriture.

## ACW-TMi

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_VALEUR` / `XXXX_VALUE` | `XXXX_VALUE` | DOUBLE | Valeur mesurée. Unité déclarée : « Temperature ». |
| `XXXX_MESURE` / `XXXX_MEASURE` | `XXXX_MEASURE` | BOOL | Indicateur de mesure. |
| `XXXX_BATTERIE_FAIBLE` / `XXXX_LOW_BATTERY` | `XXXX_LOW_BATTERY` | BOOL | Batterie faible. |
| `XXXX_SEUIL_BAS` / `XXXX_LOWER_TRESHOLD` | `XXXX_LOWER_TRESHOLD` | BOOL | Alerte seuil bas. |
| `XXXX_SEUIL_HAUT` / `XXXX_HIGH_TRESHOLD` | `XXXX_HIGH_TRESHOLD` | BOOL | Alerte seuil haut. |
| `XXXX_CNT_TRAME` / `XXXX_FRAME_COUNT` | `XXXX_FRAME_COUNT` | USHORT | Compteur de trames. |

**DOWNLINK**

Aucune donnée en écriture.

## ACW-RS

**UPLINK**

L'autodécouverte ne crée aucune donnée propre à ce modèle. Les données sont à créer manuellement dans le bloc du capteur ; leur adresse (après le préfixe `XXXX_`) désigne la position de la valeur dans les octets reçus :

- `SLAVE` : premier octet reçu (numéro d'esclave) ;
- `REGISTER` : octet suivant (registre) ;
- `[S<esclave>-][R<registre>-]O<position>[:<bit>]` : valeur commençant à l'octet de rang `<position>` (0 = premier octet). Les préfixes facultatifs `S<esclave>` et `R<registre>` limitent la mise à jour aux trames de cet esclave ou de ce registre ; `:<bit>` (0 à 7) extrait un bit pour une donnée BOOL.

Le format de la donnée détermine le nombre d'octets lus : 1 octet (BYTE, BOOL), 2 octets (SHORT, USHORT), 4 octets (LONG, ULONG, INT, UINT, FLOAT, DOUBLE). L'ordre des octets est big-endian par défaut ; les paramètres de donnée `-LE`, `-MLE` et `-MBE` sélectionnent un autre ordre.

**DOWNLINK**

Aucune donnée en écriture.

## ACW-v2-DI2

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_DI1` | `XXXX_DI1` | BOOL | Entrée numérique 1. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_DI2` | `XXXX_DI2` | BOOL | Entrée numérique 2. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_Coupure` / `XXXX_Cut` | `XXXX_CUT` | BOOL | Coupure. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index 2. |
| `XXXX_Index1Calcul` | `XXXX_CIDX1` | DOUBLE | Index 1 calculé. Créée uniquement par l'interface Sigfox. Les coefficients A et B déclarés pour le capteur sont reportés dans les paramètres de la donnée (`-coeffA`, `-coeffB`). |
| `XXXX_Index2Calcul` | `XXXX_CIDX2` | DOUBLE | Index 2 calculé. Créée uniquement par l'interface Sigfox. Les coefficients A et B déclarés pour le capteur sont reportés dans les paramètres de la donnée (`-coeffA`, `-coeffB`). |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-DI4

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_DI1` | `XXXX_DI1` | BOOL | Entrée numérique 1. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_DI2` | `XXXX_DI2` | BOOL | Entrée numérique 2. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_DI3` | `XXXX_DI3` | BOOL | Entrée numérique 3. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_DI4` | `XXXX_DI4` | BOOL | Entrée numérique 4. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_Alarme3` / `XXXX_Alarm3` | `XXXX_ALARME3` | BOOL | Alarme 3. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_Alarme4` / `XXXX_Alarm4` | `XXXX_ALARME4` | BOOL | Alarme 4. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_Coupure` / `XXXX_Cut` | `XXXX_CUT` | BOOL | Coupure. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index 2. |
| `XXXX_Index1Calcul` | `XXXX_CIDX1` | DOUBLE | Index 1 calculé. Créée uniquement par l'interface Sigfox. Les coefficients A et B déclarés pour le capteur sont reportés dans les paramètres de la donnée (`-coeffA`, `-coeffB`). |
| `XXXX_Index2Calcul` | `XXXX_CIDX2` | DOUBLE | Index 2 calculé. Créée uniquement par l'interface Sigfox. Les coefficients A et B déclarés pour le capteur sont reportés dans les paramètres de la donnée (`-coeffA`, `-coeffB`). |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-TM1

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_LOW` | BOOL | Alerte température basse. |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_HIGH` | BOOL | Alerte température haute. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. Unité déclarée : « 0=aucune, 4=10min, ..., 8=1mois ». |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |
| `XXXX_PARAM Mode Fonctionnement` / `XXXX_PARAM Operating mode` | `XXXX_MODE` | BOOL | Paramètre mode de fonctionnement. État 0 : « Périodique » ; état 1 : « Economie d'énergie ». |
| `XXXX_PARAM Niveau Seuil Bas` / `XXXX_PARAM Low Threshold Level` | `XXXX_LOW_THRESHOLD` | FLOAT | Paramètre seuil bas. Unité déclarée : « entre -55.0°C et +125.0°C ». |
| `XXXX_PARAM Niveau Seuil Haut` / `XXXX_PARAM High Threshold Level` | `XXXX_HIGH_THRESHOLD` | FLOAT | Paramètre seuil haut. Unité déclarée : « entre -55.0°C et +125.0°C ». |
| `XXXX_PARAM Période Mesure` / `XXXX_PARAM Measure Period` | `XXXX_MEASURE_PERIOD` | USHORT | Paramètre période de mesure. Unité déclarée : « 10 - 1439 minutes (10 min - 23h59) ». |
| `XXXX_PARAM Offset de Température` / `XXXX_PARAM Temperature Offset` | `XXXX_TEMP_OFFSET` | FLOAT | Paramètre décalage (offset) de température. Unité déclarée : « entre -10.0°C et +10.0°C ». |
| `XXXX_PARAM LoRaWAN` | `XXXX_LoRaWAN` | BOOL | Paramètre mode d'activation LoRaWAN. État 0 : « ABP » ; état 1 : « OTAA ». |
| `XXXX_PARAM Delta` | `XXXX_DELTA` | FLOAT | Paramètre delta. Unité déclarée : « entre +0.3°C et +10.0°C ». |
| `XXXX_PARAM Période Emission` / `XXXX_PARAM Issue Period` | `XXXX_ISSUE_PERIOD` | USHORT | Paramètre période d'émission. Unité déclarée : « 10 - 1439 minutes (10 min - 23h59) ». |

## ACW-v2-TM1DV5

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_LOW` | BOOL | Alerte température basse. |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_HIGH` | BOOL | Alerte température haute. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. Unité déclarée : « 0=aucune, 4=10min, ..., 8=1mois ». |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |
| `XXXX_PARAM Mode Fonctionnement` / `XXXX_PARAM Operating mode` | `XXXX_MODE` | BOOL | Paramètre mode de fonctionnement. État 0 : « Périodique » ; état 1 : « Economie d'énergie ». |
| `XXXX_PARAM Niveau Seuil Bas` / `XXXX_PARAM Low Threshold Level` | `XXXX_LOW_THRESHOLD` | FLOAT | Paramètre seuil bas. Unité déclarée : « entre -55.0°C et +125.0°C ». |
| `XXXX_PARAM Niveau Seuil Haut` / `XXXX_PARAM High Threshold Level` | `XXXX_HIGH_THRESHOLD` | FLOAT | Paramètre seuil haut. Unité déclarée : « entre -55.0°C et +125.0°C ». |
| `XXXX_PARAM Période Mesure` / `XXXX_PARAM Measure Period` | `XXXX_MEASURE_PERIOD` | USHORT | Paramètre période de mesure. Unité déclarée : « 10 - 1439 minutes (10 min - 23h59) ». |
| `XXXX_PARAM Offset de Température` / `XXXX_PARAM Temperature Offset` | `XXXX_TEMP_OFFSET` | FLOAT | Paramètre décalage (offset) de température. Unité déclarée : « entre -10.0°C et +10.0°C ». |
| `XXXX_PARAM LoRaWAN` | `XXXX_LoRaWAN` | BOOL | Paramètre mode d'activation LoRaWAN. État 0 : « ABP » ; état 1 : « OTAA ». |
| `XXXX_PARAM Delta` | `XXXX_DELTA` | FLOAT | Paramètre delta. Unité déclarée : « entre +0.3°C et +10.0°C ». |
| `XXXX_PARAM Période Emission` / `XXXX_PARAM Issue Period` | `XXXX_ISSUE_PERIOD` | USHORT | Paramètre période d'émission. Unité déclarée : « 10 - 1439 minutes (10 min - 23h59) ». |

## ACW-v2-DA1

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_DI1` | `XXXX_DI1` | BOOL | Entrée numérique 1. |
| `XXXX_DI2` | `XXXX_DI2` | BOOL | Entrée numérique 2. |
| `XXXX_DI3` | `XXXX_DI3` | BOOL | Entrée numérique 3. |
| `XXXX_DI4` | `XXXX_DI4` | BOOL | Entrée numérique 4. |
| `XXXX_Tension` / `XXXX_Voltage` | `XXXX_VOLT` | DOUBLE | Tension. |
| `XXXX_TensionBasse` / `XXXX_LowVoltage` | `XXXX_LOWV` | BOOL | Alerte tension basse. |
| `XXXX_TensionHaute` / `XXXX_Highvoltage` | `XXXX_HIGHV` | BOOL | Alerte tension haute. |
| `XXXX_Courant` / `XXXX_Current` | `XXXX_CURR` | DOUBLE | Courant. |
| `XXXX_CourantBas` / `XXXX_LowCurrent` | `XXXX_LOWC` | BOOL | Alerte courant bas. |
| `XXXX_CourantHaut` / `XXXX_HighCurrent` | `XXXX_HIGHC` | BOOL | Alerte courant haut. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-TH

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HR` | DOUBLE | Humidité. |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_LOW` | BOOL | Alerte température basse. |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_HIGH` | BOOL | Alerte température haute. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. Unité déclarée : « 0=1 jour, 1=4 jours, 2=8 jours ». |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |
| `XXXX_PARAM Delta` | `XXXX_DELTA` | FLOAT | Paramètre delta. Unité déclarée : « entre +0.3°C et +10.0°C ». |
| `XXXX_PARAM Mode Fonctionnement` / `XXXX_PARAM Operating mode` | `XXXX_MODE` | BOOL | Paramètre mode de fonctionnement. État 0 : « Périodique » ; état 1 : « Economie d'énergie ». |
| `XXXX_PARAM Niveau Seuil Bas` / `XXXX_PARAM Low Threshold Level` | `XXXX_LOW_THRESHOLD` | FLOAT | Paramètre seuil bas. Unité déclarée : « entre -20.0°C et +50.0°C ». |
| `XXXX_PARAM Niveau Seuil Haut` / `XXXX_PARAM High Threshold Level` | `XXXX_HIGH_THRESHOLD` | FLOAT | Paramètre seuil haut. Unité déclarée : « entre -20.0°C et +50.0°C ». |
| `XXXX_PARAM Minutes Période Emission` / `XXXX_PARAM Issue Period Minutes` | `XXXX_MINUTE_ISSUE_PERIOD` | BYTE | Paramètre période d'émission (minutes). Unité déclarée : « 0-59 minutes ». |
| `XXXX_PARAM Heures Période Emission` / `XXXX_PARAM Issue Period Hours` | `XXXX_HOUR_ISSUE_PERIOD` | BYTE | Paramètre période d'émission (heures). Unité déclarée : « 0-24 heures ». |
| `XXXX_PARAM Minutes Période Mesure` / `XXXX_PARAM Measure Period Minutes` | `XXXX_MINUTE_MEASURE_PERIOD` | BYTE | Paramètre période de mesure (minutes). Unité déclarée : « 0-59 minutes ». |
| `XXXX_PARAM Heures Période Mesure` / `XXXX_PARAM Measure Period Hours` | `XXXX_HOUR_MEASURE_PERIOD` | BYTE | Paramètre période de mesure (heures). Unité déclarée : « 0-24 heures ». |
| `XXXX_PARAM Offset de Température` / `XXXX_PARAM Temperature Offset` | `XXXX_TEMP_OFFSET` | FLOAT | Paramètre décalage (offset) de température. Unité déclarée : « entre -3.0°C et +3.0°C ». |
| `XXXX_PARAM LoRaWAN` | `XXXX_LoRaWAN` | BOOL | Paramètre mode d'activation LoRaWAN. État 0 : « ABP » ; état 1 : « OTAA ». |

## ACW-v2-TM2

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_Temperature1` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_Temperature2` | `XXXX_TEMP2` | DOUBLE | Température 2. Unité déclarée : « Temperature ». |
| `XXXX_Temperature1Basse` / `XXXX_LowTemperature1` | `XXXX_LOW` | BOOL | Alerte température basse. |
| `XXXX_Temperature1Haute` / `XXXX_HighTemperature1` | `XXXX_HIGH` | BOOL | Alerte température haute. |
| `XXXX_Temperature2Basse` / `XXXX_LowTemperature2` | `XXXX_LOW2` | BOOL | Alerte température 2 basse. |
| `XXXX_Temperature2Haute` / `XXXX_HighTemperature2` | `XXXX_HIGH2` | BOOL | Alerte température 2 haute. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. Unité déclarée : « 0=aucune, 4=10min, ..., 8=1mois ». |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |
| `XXXX_PARAM Mode Fonctionnement` / `XXXX_PARAM Operating mode` | `XXXX_MODE` | BOOL | Paramètre mode de fonctionnement. État 0 : « Périodique » ; état 1 : « Economie d'énergie ». |
| `XXXX_PARAM Seuil Bas Sonde1` / `XXXX_PARAM Low Threshold Sensor1` | `XXXX_LOW_THRESHOLD` | FLOAT | Paramètre seuil bas. Unité déclarée : « entre -55.0°C et +125.0°C ». |
| `XXXX_PARAM Seuil Haut Sonde1` / `XXXX_PARAM High Threshold Sensor1` | `XXXX_HIGH_THRESHOLD` | FLOAT | Paramètre seuil haut. Unité déclarée : « entre -55.0°C et +125.0°C ». |
| `XXXX_PARAM Période Mesure` / `XXXX_PARAM Measure Period` | `XXXX_MEASURE_PERIOD` | USHORT | Paramètre période de mesure. Unité déclarée : « 10 - 1439 minutes (10 min - 23h59) ». |
| `XXXX_PARAM Offset Temp Sonde1` / `XXXX_PARAM Temp Offset Sensor1` | `XXXX_TEMP_OFFSET` | FLOAT | Paramètre décalage (offset) de température. Unité déclarée : « entre -10.0°C et +10.0°C ». |
| `XXXX_PARAM LoRaWAN` | `XXXX_LoRaWAN` | BOOL | Paramètre mode d'activation LoRaWAN. État 0 : « ABP » ; état 1 : « OTAA ». |
| `XXXX_PARAM Delta Sonde1` / `XXXX_PARAM Delta Sensor1` | `XXXX_DELTA` | FLOAT | Paramètre delta. Unité déclarée : « entre +0.3°C et +10.0°C ». |
| `XXXX_PARAM Période Emission` / `XXXX_PARAM Issue Period` | `XXXX_ISSUE_PERIOD` | USHORT | Paramètre période d'émission. Unité déclarée : « 10 - 1439 minutes (10 min - 23h59) ». |
| `XXXX_PARAM Seuil Bas Sonde2` / `XXXX_PARAM Low Threshold Sensor2` | `XXXX_LOW_THRESHOLD_2` | FLOAT | Paramètre seuil bas, sonde 2. Unité déclarée : « entre -55.0°C et +125.0°C ». |
| `XXXX_PARAM Seuil Haut Sonde2` / `XXXX_PARAM High Threshold Sensor2` | `XXXX_HIGH_THRESHOLD_2` | FLOAT | Paramètre seuil haut, sonde 2. Unité déclarée : « entre -55.0°C et +125.0°C ». |
| `XXXX_PARAM Offset Temp Sonde2` / `XXXX_PARAM Temp Offset Sensor2` | `XXXX_TEMP_OFFSET_2` | FLOAT | Paramètre décalage de température, sonde 2. Unité déclarée : « entre -10.0°C et +10.0°C ». |
| `XXXX_PARAM Delta Sonde2` / `XXXX_PARAM Delta Sensor2` | `XXXX_DELTA_2` | FLOAT | Paramètre delta, sonde 2. Unité déclarée : « entre +0.3°C et +10.0°C ». |

## ACW-v2-KEY1

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-MIX

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-BIN

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-PC

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_DI1` | `XXXX_DI1` | BOOL | Entrée numérique 1. |
| `XXXX_DI2` | `XXXX_DI2` | BOOL | Entrée numérique 2. |
| `XXXX_DI3` | `XXXX_DI3` | BOOL | Entrée numérique 3. |
| `XXXX_DI4` | `XXXX_DI4` | BOOL | Entrée numérique 4. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_Coupure` / `XXXX_Cut` | `XXXX_CUT` | BOOL | Coupure. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index 2. |
| `XXXX_Index1Calcul` | `XXXX_CIDX1` | DOUBLE | Index 1 calculé. Créée uniquement par l'interface Sigfox. Les coefficients A et B déclarés pour le capteur sont reportés dans les paramètres de la donnée (`-coeffA`, `-coeffB`). |
| `XXXX_Index2Calcul` | `XXXX_CIDX2` | DOUBLE | Index 2 calculé. Créée uniquement par l'interface Sigfox. Les coefficients A et B déclarés pour le capteur sont reportés dans les paramètres de la donnée (`-coeffA`, `-coeffB`). |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-WL

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_FuiteCompteur` / `XXXX_LeakMeter` | `XXXX_COUNTEUR` | USHORT | Compteur de fuite. |
| `XXXX_FuiteNiveau` / `XXXX_LeakLevel` | `XXXX_WLEVEL` | USHORT | Niveau de fuite. |
| `XXXX_Alarme` / `XXXX_Alarm` | `XXXX_ALARME` | BOOL | Alarme présence d'eau. Libellé état 0 : « Absence d'eau » ; état 1 : « Présence d'eau ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-MR2

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_Coupure` / `XXXX_Cut` | `XXXX_CUT` | BOOL | Coupure. |
| `XXXX_DI1` | `XXXX_DI1` | BOOL | Entrée numérique 1. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_DI2` | `XXXX_DI2` | BOOL | Entrée numérique 2. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_Alarme1` / `XXXX_Alarm2` | `XXXX_ALARME1` | BOOL | Alarme 1. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_Alarme2` / `XXXX_Alarm2` | `XXXX_ALARME2` | BOOL | Alarme 2. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index 2. |
| `XXXX_Index1Calcul` | `XXXX_CIDX1` | DOUBLE | Index 1 calculé. Créée uniquement par l'interface Sigfox. Les coefficients A et B déclarés pour le capteur sont reportés dans les paramètres de la donnée (`-coeffA`, `-coeffB`). |
| `XXXX_Index2Calcul` | `XXXX_CIDX2` | DOUBLE | Index 2 calculé. Créée uniquement par l'interface Sigfox. Les coefficients A et B déclarés pour le capteur sont reportés dans les paramètres de la donnée (`-coeffA`, `-coeffB`). |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-MR2-EX

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_NumeroMessage` / `XXXX_MessageNumber` | `XXXX_TEST` | USHORT | Numéro de message. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_Coupure` / `XXXX_Cut` | `XXXX_CUT` | BOOL | Coupure. |
| `XXXX_DI1` | `XXXX_DI1` | BOOL | Entrée numérique 1. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_DI2` | `XXXX_DI2` | BOOL | Entrée numérique 2. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_Alarme1` / `XXXX_Alarm2` | `XXXX_ALARME1` | BOOL | Alarme 1. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_Alarme2` / `XXXX_Alarm2` | `XXXX_ALARME2` | BOOL | Alarme 2. Libellé état 0 : « close » ; état 1 : « open ». |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index 2. |
| `XXXX_Index1Calcul` | `XXXX_CIDX1` | DOUBLE | Index 1 calculé. Créée uniquement par l'interface Sigfox. Les coefficients A et B déclarés pour le capteur sont reportés dans les paramètres de la donnée (`-coeffA`, `-coeffB`). |
| `XXXX_Index2Calcul` | `XXXX_CIDX2` | DOUBLE | Index 2 calculé. Créée uniquement par l'interface Sigfox. Les coefficients A et B déclarés pour le capteur sont reportés dans les paramètres de la donnée (`-coeffA`, `-coeffB`). |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-PIR

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_DetectionPresence` / `XXXX_PresenceDetection` | `XXXX_PRESENCE` | BOOL | Détection de présence. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v2-BTN

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_EtatBouton` / `XXXX_ButtonState` | `XXXX_ON` | BOOL | État du bouton. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |

## ACW-v3-MR4

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_IsTmp` | `XXXX_IS_TMP` | BOOL | Indicateur IsTmp. |
| `XXXX_TrameMesure` / `XXXX_MeasureFrame` | `XXXX_IS_MEASURE` | BOOL | Trame de mesure. |
| `XXXX_NouvelleGeneration` / `XXXX_NewGeneration` | `XXXX_IS_NEW_GENERATION` | BOOL | Nouvelle génération. |
| `XXXX_NombreEchantillons` / `XXXX_SamplesNbr` | `XXXX_SAMPLES_NBR` | BYTE | Nombre d'échantillons. |
| `XXXX_ProfondeurHistorique` / `XXXX_HistoryDepth` | `XXXX_HISTORY_DEPTH` | BYTE | Profondeur d'historique. |
| `XXXX_PeriodeEmission` / `XXXX_TransmissionPeriod` | `XXXX_TRANSMISSION_PERIOD` | USHORT | Période d'émission. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_IndexMessageErreur` / `XXXX_ErrorMessageIndex` | `XXXX_MESSAGE_INDEX` | USHORT | Index du message d'erreur. |
| `XXXX_LongueurMessageErreur` / `XXXX_ErrorMessageLength` | `XXXX_MESSAGE_LENGTH` | USHORT | Longueur du message d'erreur. |
| `XXXX_CodeErreur` / `XXXX_ErrorCode` | `XXXX_CODE_ERROR` | USHORT | Code d'erreur. |
| `XXXX_EntreeWIRECUT` / `XXXX_WIRECUTInput` | `XXXX_WIRECUT` | BYTE | Entrée WIRECUT. |
| `XXXX_EtatActuelWIRECUT` / `XXXX_WIRECUTCurrentState` | `XXXX_WIRECUT_CURRENT_STATE` | BYTE | État actuel de WIRECUT. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index 2. |
| `XXXX_Index3` | `XXXX_IDX3` | UINT | Index 3. |
| `XXXX_Index4` | `XXXX_IDX4` | UINT | Index 4. |
| `XXXX_HighThresholdIndex1` / `XXXX_SeuilHautIndex1` | `XXXX_IDX1_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 1. |
| `XXXX_LowThresholdIndex1` / `XXXX_SeuilBasIndex1` | `XXXX_IDX1_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 1. |
| `XXXX_HighThresholdIndex2` / `XXXX_SeuilHautIndex2` | `XXXX_IDX2_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 2. |
| `XXXX_LowThresholdIndex2` / `XXXX_SeuilBasIndex2` | `XXXX_IDX2_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 2. |
| `XXXX_HighThresholdIndex3` / `XXXX_SeuilHautIndex3` | `XXXX_IDX3_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 3. |
| `XXXX_LowThresholdIndex3` / `XXXX_SeuilBasIndex3` | `XXXX_IDX3_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 3. |
| `XXXX_HighThresholdIndex4` / `XXXX_SeuilHautIndex4` | `XXXX_IDX4_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 4. |
| `XXXX_LowThresholdIndex4` / `XXXX_SeuilBasIndex4` | `XXXX_IDX4_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 4. |
| `XXXX_TOR1` | `XXXX_TOR1` | BOOL | Entrée TOR 1. |
| `XXXX_TOR2` | `XXXX_TOR2` | BOOL | Entrée TOR 2. |
| `XXXX_TOR3` | `XXXX_TOR3` | BOOL | Entrée TOR 3. |
| `XXXX_TOR4` | `XXXX_TOR4` | BOOL | Entrée TOR 4. |
| `XXXX_ALARM_TOR1` | `XXXX_ALARM_TOR1` | BOOL | Alarme entrée TOR 1. |
| `XXXX_ALARM_TOR2` | `XXXX_ALARM_TOR2` | BOOL | Alarme entrée TOR 2. |
| `XXXX_ALARM_TOR3` | `XXXX_ALARM_TOR3` | BOOL | Alarme entrée TOR 3. |
| `XXXX_ALARM_TOR4` | `XXXX_ALARM_TOR4` | BOOL | Alarme entrée TOR 4. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |
| `XXXX_PARAM NombreEchantillons` / `XXXX_PARAM SamplesNbr` | `XXXX_PARAM_SAMPLES_NBR` | BYTE | Paramètre nombre d'échantillons. |
| `XXXX_PARAM ProfondeurHistorique` / `XXXX_PARAM HistoryDepth` | `XXXX_PARAM_HISTORY_DEPTH` | BYTE | Paramètre profondeur d'historique. |
| `XXXX_PARAM PeriodeEmission` / `XXXX_PARAM TransmissionPeriod` | `XXXX_PARAM_TRANSMISSION_PERIOD` | USHORT | Paramètre période d'émission. |
| `XXXX_PARAM anti_rebond` / `XXXX_PARAM anti_rebound` | `XXXX_ANTI_REBOUND` | USHORT | Paramètre anti-rebond. |
| `XXXX_PARAM Front declenchement TOR1` / `XXXX_PARAM TRIGGER EDGE TOR1` | `XXXX_CONF_TRIGGER_EDGE_TOR1` | BYTE | Paramètre front de déclenchement, entrée TOR 1. |
| `XXXX_PARAM Resistance tirage TOR1` / `XXXX_PARAM DRAW RESISTANCE TOR1` | `XXXX_CONF_DRAW_RESISTANCE_TOR1` | BYTE | Paramètre résistance de tirage, entrée TOR 1. |
| `XXXX_PARAM Mode entree TOR1` / `XXXX_PARAM INPUT MODE TOR1` | `XXXX_CONF_INPUT_MODE_TOR1` | BYTE | Paramètre mode de l'entrée TOR 1. |
| `XXXX_PARAM Front declenchement TOR2` / `XXXX_PARAM TRIGGER EDGE TOR2` | `XXXX_CONF_TRIGGER_EDGE_TOR2` | BYTE | Paramètre front de déclenchement, entrée TOR 2. |
| `XXXX_PARAM Resistance tirage TOR2` / `XXXX_PARAM DRAW RESISTANCE TOR2` | `XXXX_CONF_DRAW_RESISTANCE_TOR2` | BYTE | Paramètre résistance de tirage, entrée TOR 2. |
| `XXXX_PARAM Mode entree TOR2` / `XXXX_PARAM INPUT MODE TOR2` | `XXXX_CONF_INPUT_MODE_TOR2` | BYTE | Paramètre mode de l'entrée TOR 2. |
| `XXXX_PARAM Front declenchement TOR3` / `XXXX_PARAM TRIGGER EDGE TOR3` | `XXXX_CONF_TRIGGER_EDGE_TOR3` | BYTE | Paramètre front de déclenchement, entrée TOR 3. |
| `XXXX_PARAM Resistance tirage TOR3` / `XXXX_PARAM DRAW RESISTANCE TOR3` | `XXXX_CONF_DRAW_RESISTANCE_TOR3` | BYTE | Paramètre résistance de tirage, entrée TOR 3. |
| `XXXX_PARAM Mode entree TOR3` / `XXXX_PARAM INPUT MODE TOR3` | `XXXX_CONF_INPUT_MODE_TOR3` | BYTE | Paramètre mode de l'entrée TOR 3. |
| `XXXX_PARAM Front declenchement TOR4` / `XXXX_PARAM TRIGGER EDGE TOR4` | `XXXX_CONF_TRIGGER_EDGE_TOR4` | BYTE | Paramètre front de déclenchement, entrée TOR 4. |
| `XXXX_PARAM Resistance tirage TOR4` / `XXXX_PARAM DRAW RESISTANCE TOR4` | `XXXX_CONF_DRAW_RESISTANCE_TOR4` | BYTE | Paramètre résistance de tirage, entrée TOR 4. |
| `XXXX_PARAM Mode entree TOR4` / `XXXX_PARAM INPUT MODE TOR4` | `XXXX_CONF_INPUT_MODE_TOR4` | BYTE | Paramètre mode de l'entrée TOR 4. |
| `XXXX_PARAM Conf_seuil_IDX1` / `XXXX_PARAM Conf_threshold_IDX1` | `XXXX_THRESHOLD_IDX1` | UINT | Paramètre seuil du compteur 1. |
| `XXXX_PARAM Conf_seuil_IDX2` / `XXXX_PARAM Conf_threshold_IDX2` | `XXXX_THRESHOLD_IDX2` | UINT | Paramètre seuil du compteur 2. |
| `XXXX_PARAM Conf_seuil_IDX3` / `XXXX_PARAM Conf_threshold_IDX3` | `XXXX_THRESHOLD_IDX3` | UINT | Paramètre seuil du compteur 3. |
| `XXXX_PARAM Conf_seuil_IDX4` / `XXXX_PARAM Conf_threshold_IDX4` | `XXXX_THRESHOLD_IDX4` | UINT | Paramètre seuil du compteur 4. |
| `XXXX_PARAM Activer_seuil_IDX1` / `XXXX_PARAM Activate_threshold_IDX1` | `XXXX_ACTIVATE_THRESHOLD_IDX1` | BOOL | Paramètre activation du seuil du compteur 1. |
| `XXXX_PARAM Activer_seuil_IDX2` / `XXXX_PARAM Activate_threshold_IDX2` | `XXXX_ACTIVATE_THRESHOLD_IDX2` | BOOL | Paramètre activation du seuil du compteur 2. |
| `XXXX_PARAM Activer_seuil_IDX3` / `XXXX_PARAM Activate_threshold_IDX3` | `XXXX_ACTIVATE_THRESHOLD_IDX3` | BOOL | Paramètre activation du seuil du compteur 3. |
| `XXXX_PARAM Activer_seuil_IDX4` / `XXXX_PARAM Activate_threshold_IDX4` | `XXXX_ACTIVATE_THRESHOLD_IDX4` | BOOL | Paramètre activation du seuil du compteur 4. |

## ACW-v3-THAQ

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_IsTmp` | `XXXX_IS_TMP` | BOOL | Indicateur IsTmp. |
| `XXXX_TrameMesure` / `XXXX_MeasureFrame` | `XXXX_IS_MEASURE` | BOOL | Trame de mesure. |
| `XXXX_NouvelleGeneration` / `XXXX_NewGeneration` | `XXXX_IS_NEW_GENERATION` | BOOL | Nouvelle génération. |
| `XXXX_NombreEchantillons` / `XXXX_SamplesNbr` | `XXXX_SAMPLES_NBR` | BYTE | Nombre d'échantillons. |
| `XXXX_ProfondeurHistorique` / `XXXX_HistoryDepth` | `XXXX_HISTORY_DEPTH` | BYTE | Profondeur d'historique. |
| `XXXX_PeriodeEmission` / `XXXX_TransmissionPeriod` | `XXXX_TRANSMISSION_PERIOD` | USHORT | Période d'émission. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_IndexMessageErreur` / `XXXX_ErrorMessageIndex` | `XXXX_MESSAGE_INDEX` | USHORT | Index du message d'erreur. |
| `XXXX_LongueurMessageErreur` / `XXXX_ErrorMessageLength` | `XXXX_MESSAGE_LENGTH` | USHORT | Longueur du message d'erreur. |
| `XXXX_CodeErreur` / `XXXX_ErrorCode` | `XXXX_CODE_ERROR` | USHORT | Code d'erreur. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index 2. |
| `XXXX_Index3` | `XXXX_IDX3` | UINT | Index 3. |
| `XXXX_Index4` | `XXXX_IDX4` | UINT | Index 4. |
| `XXXX_HighThresholdIndex1` / `XXXX_SeuilHautIndex1` | `XXXX_IDX1_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 1. |
| `XXXX_LowThresholdIndex1` / `XXXX_SeuilBasIndex1` | `XXXX_IDX1_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 1. |
| `XXXX_HighThresholdIndex2` / `XXXX_SeuilHautIndex2` | `XXXX_IDX2_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 2. |
| `XXXX_LowThresholdIndex2` / `XXXX_SeuilBasIndex2` | `XXXX_IDX2_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 2. |
| `XXXX_HighThresholdIndex3` / `XXXX_SeuilHautIndex3` | `XXXX_IDX3_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 3. |
| `XXXX_LowThresholdIndex3` / `XXXX_SeuilBasIndex3` | `XXXX_IDX3_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 3. |
| `XXXX_HighThresholdIndex4` / `XXXX_SeuilHautIndex4` | `XXXX_IDX4_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 4. |
| `XXXX_LowThresholdIndex4` / `XXXX_SeuilBasIndex4` | `XXXX_IDX4_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 4. |
| `XXXX_TOR1` | `XXXX_TOR1` | BOOL | Entrée TOR 1. |
| `XXXX_TOR2` | `XXXX_TOR2` | BOOL | Entrée TOR 2. |
| `XXXX_TOR3` | `XXXX_TOR3` | BOOL | Entrée TOR 3. |
| `XXXX_TOR4` | `XXXX_TOR4` | BOOL | Entrée TOR 4. |
| `XXXX_ALARM_TOR1` | `XXXX_ALARM_TOR1` | BOOL | Alarme entrée TOR 1. |
| `XXXX_ALARM_TOR2` | `XXXX_ALARM_TOR2` | BOOL | Alarme entrée TOR 2. |
| `XXXX_ALARM_TOR3` | `XXXX_ALARM_TOR3` | BOOL | Alarme entrée TOR 3. |
| `XXXX_ALARM_TOR4` | `XXXX_ALARM_TOR4` | BOOL | Alarme entrée TOR 4. |
| `XXXX_TEMP` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_HR` | `XXXX_HR` | DOUBLE | Humidité. Unité déclarée : « Humidite ». |
| `XXXX_VOC` | `XXXX_VOC` | UINT | COV. Unité déclarée : « ppb ». |
| `XXXX_CO2` | `XXXX_CO2` | UINT | CO2. Unité déclarée : « ppm ». |
| `XXXX_HighThresholdTemp` / `XXXX_SeuilHautTemp` | `XXXX_TEMP_HIGHTHRESHOLD` | BOOL | Alerte seuil haut de température. |
| `XXXX_LowThresholdTemp` / `XXXX_SeuilBasTemp` | `XXXX_TEMP_LOWTHRESHOLD` | BOOL | Alerte seuil bas de température. |
| `XXXX_HighThresholdHR` / `XXXX_SeuilHautRH` | `XXXX_HR_HIGHTHRESHOLD` | BOOL | Alerte seuil haut d'humidité. |
| `XXXX_LowThresholdHR` / `XXXX_SeuilBasRH` | `XXXX_HR_LOWTHRESHOLD` | BOOL | Alerte seuil bas d'humidité. |
| `XXXX_HighThresholdVOC` / `XXXX_SeuilHautCOV` | `XXXX_VOC_HIGHTHRESHOLD` | BOOL | Alerte seuil haut de COV. |
| `XXXX_LowThresholdVOC` / `XXXX_SeuilBasCOV` | `XXXX_VOC_LOWTHRESHOLD` | BOOL | Alerte seuil bas de COV. |
| `XXXX_HighThresholdCO2` / `XXXX_SeuilHautCO2` | `XXXX_CO2_HIGHTHRESHOLD` | BOOL | Alerte seuil haut de CO2. |
| `XXXX_LowThresholdCO2` / `XXXX_SeuilBasCO2` | `XXXX_CO2_LOWTHRESHOLD` | BOOL | Alerte seuil bas de CO2. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |
| `XXXX_PARAM NombreEchantillons` / `XXXX_PARAM SamplesNbr` | `XXXX_PARAM_SAMPLES_NBR` | BYTE | Paramètre nombre d'échantillons. |
| `XXXX_PARAM ProfondeurHistorique` / `XXXX_PARAM HistoryDepth` | `XXXX_PARAM_HISTORY_DEPTH` | BYTE | Paramètre profondeur d'historique. |
| `XXXX_PARAM PeriodeEmission` / `XXXX_PARAM TransmissionPeriod` | `XXXX_PARAM_TRANSMISSION_PERIOD` | USHORT | Paramètre période d'émission. |
| `XXXX_PARAM Activer TEMP_HR` / `XXXX_PARAM Enable TEMP_HR` | `XXXX_ENABLE_TEMP_HR` | BOOL | Paramètre activation température / humidité. |
| `XXXX_PARAM Activer COV` / `XXXX_PARAM Enable VOC` | `XXXX_ENABLE_VOC` | BOOL | Paramètre activation COV. |
| `XXXX_PARAM Activer CO2` / `XXXX_PARAM Enable CO2` | `XXXX_ENABLE_CO2` | BOOL | Paramètre activation CO2. |
| `XXXX_PARAM Seuil TEMP bas` / `XXXX_PARAM TEMP LOWTHRESHOLD` | `XXXX_CONF_TEMP_LOWTHRESHOLD` | FLOAT | Paramètre seuil bas, température. |
| `XXXX_PARAM Seuil RH bas` / `XXXX_PARAM HR LOWTHRESHOLD` | `XXXX_CONF_HR_LOWTHRESHOLD` | FLOAT | Paramètre seuil bas, humidité. |
| `XXXX_PARAM Seuil COV bas` / `XXXX_PARAM VOC LOWTHRESHOLD` | `XXXX_CONF_VOC_LOWTHRESHOLD` | FLOAT | Paramètre seuil bas, COV. |
| `XXXX_PARAM Seuil CO2 bas` / `XXXX_PARAM CO2 LOWTHRESHOLD` | `XXXX_CONF_CO2_LOWTHRESHOLD` | FLOAT | Paramètre seuil bas, CO2. |
| `XXXX_PARAM Seuil TEMP haut` / `XXXX_PARAM TEMP HIGHTHRESHOLD` | `XXXX_CONF_TEMP_HIGHTHRESHOLD` | FLOAT | Paramètre seuil haut, température. |
| `XXXX_PARAM Seuil RH haut` / `XXXX_PARAM HR HIGHTHRESHOLD` | `XXXX_CONF_HR_HIGHTHRESHOLD` | FLOAT | Paramètre seuil haut, humidité. |
| `XXXX_PARAM Seuil COV haut` / `XXXX_PARAM VOC HIGHTHRESHOLD` | `XXXX_CONF_VOC_HIGHTHRESHOLD` | FLOAT | Paramètre seuil haut, COV. |
| `XXXX_PARAM Seuil CO2 haut` / `XXXX_PARAM CO2 HIGHTHRESHOLD` | `XXXX_CONF_CO2_HIGHTHRESHOLD` | FLOAT | Paramètre seuil haut, CO2. |
| `XXXX_PARAM Hysteresis TEMP` / `XXXX_PARAM TEMP HYSTERESIS` | `XXXX_CONF_TEMP_HYSTERESIS` | FLOAT | Paramètre hystérésis, température. |
| `XXXX_PARAM Hysteresis RH` / `XXXX_PARAM HR HYSTERESIS` | `XXXX_CONF_HR_HYSTERESIS` | FLOAT | Paramètre hystérésis, humidité. |
| `XXXX_PARAM Hysteresis COV` / `XXXX_PARAM VOC HYSTERESIS` | `XXXX_CONF_VOC_HYSTERESIS` | FLOAT | Paramètre hystérésis, COV. |
| `XXXX_PARAM Hysteresis CO2` / `XXXX_PARAM CO2 HYSTERESIS` | `XXXX_CONF_CO2_HYSTERESIS` | FLOAT | Paramètre hystérésis, CO2. |
| `XXXX_PARAM Duree decl alert TEMP` / `XXXX_PARAM TEMP ALERT TRIGGER_DURATION` | `XXXX_CONF_TEMP_TRIGGER_DURATION` | BYTE | Paramètre durée de déclenchement d'alerte, température. |
| `XXXX_PARAM Duree decl alert RH` / `XXXX_PARAM HR TRIGGER_DATE` | `XXXX_CONF_HR_TRIGGER_DURATION` | BYTE | Paramètre durée de déclenchement d'alerte, humidité. |
| `XXXX_PARAM Duree decl alert COV` / `XXXX_PARAM VOC ALERT TRIGGER_DURATION` | `XXXX_CONF_VOC_TRIGGER_DURATION` | BYTE | Paramètre durée de déclenchement d'alerte, COV. |
| `XXXX_PARAM Duree decl alert CO2` / `XXXX_PARAM CO2 ALERT TRIGGER_DURATION` | `XXXX_CONF_CO2_TRIGGER_DURATION` | BYTE | Paramètre durée de déclenchement d'alerte, CO2. |
| `XXXX_PARAM TX seuil TEMP` / `XXXX_PARAM TEMP TXTHRESHOLD` | `XXXX_CONF_TEMP_TXTHRESHOLD` | BYTE | Paramètre seuil d'émission, température. |
| `XXXX_PARAM TX seuil RH` / `XXXX_PARAM HR TXTHRESHOLD` | `XXXX_CONF_HR_TXTHRESHOLD` | BYTE | Paramètre seuil d'émission, humidité. |
| `XXXX_PARAM TX seuil COV` / `XXXX_PARAM VOC TXTHRESHOLD` | `XXXX_CONF_VOC_TXTHRESHOLD` | BYTE | Paramètre seuil d'émission, COV. |
| `XXXX_PARAM TX seuil CO2` / `XXXX_PARAM CO2 TXTHRESHOLD` | `XXXX_CONF_CO2_TXTHRESHOLD` | BYTE | Paramètre seuil d'émission, CO2. |
| `XXXX_PARAM Offset temp` / `XXXX_PARAM TEMP_OFFSET` | `XXXX_TEMP_OFFSET` | FLOAT | Paramètre décalage (offset) de température. |
| `XXXX_PARAM Coeff temp` / `XXXX_PARAM TEMP_COEFF` | `XXXX_TEMP_COEFF` | FLOAT | Paramètre coefficient de température. |
| `XXXX_PARAM Altitude CO2` / `XXXX_PARAM CO2_ALTITUDE` | `XXXX_CO2_ALTITUDE` | USHORT | Paramètre altitude (compensation CO2). |
| `XXXX_PARAM Qualite air` / `XXXX_PARAM AIR_QUALITY` | `XXXX_AIR_QUALITY` | BOOL | Paramètre indicateur de qualité d'air. |
| `XXXX_PARAM Seuil VJ` / `XXXX_PARAM GY_THRESHOLD` | `XXXX_LED_GY_THRESHOLD` | USHORT | Paramètre seuil voyant vert / jaune. |
| `XXXX_PARAM Seuil JO` / `XXXX_PARAM YO_THRESHOLD` | `XXXX_LED_YO_THRESHOLD` | USHORT | Paramètre seuil voyant jaune / orange. |
| `XXXX_PARAM Seuil OR` / `XXXX_PARAM OR_THRESHOLD` | `XXXX_LED_OR_THRESHOLD` | USHORT | Paramètre seuil voyant orange / rouge. |
| `XXXX_PARAM Depart mode nuit` / `XXXX_PARAM START_NIGHT_MODE` | `XXXX_START_NIGHT_MODE` | USHORT | Paramètre début du mode nuit. |
| `XXXX_PARAM Fin mode nuit` / `XXXX_PARAM END_NIGHT_MODE` | `XXXX_END_NIGHT_MODE` | USHORT | Paramètre fin du mode nuit. |
| `XXXX_PARAM Activer mode nuit` / `XXXX_PARAM ENABLE_NIGHT_MODE` | `XXXX_ENABLE_NIGHT_MODE` | BOOL | Paramètre activation du mode nuit. |

**Remarque** : en 17.5, les données d'index (`IDX1` à `IDX4`), d'alertes de seuil d'index et d'entrées TOR sont créées pour tous les modèles ACW-v3, y compris ACW-v3-THAQ.

## ACW-v3-TMxP

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_IsTmp` | `XXXX_IS_TMP` | BOOL | Indicateur IsTmp. |
| `XXXX_TrameMesure` / `XXXX_MeasureFrame` | `XXXX_IS_MEASURE` | BOOL | Trame de mesure. |
| `XXXX_NouvelleGeneration` / `XXXX_NewGeneration` | `XXXX_IS_NEW_GENERATION` | BOOL | Nouvelle génération. |
| `XXXX_NombreEchantillons` / `XXXX_SamplesNbr` | `XXXX_SAMPLES_NBR` | BYTE | Nombre d'échantillons. |
| `XXXX_ProfondeurHistorique` / `XXXX_HistoryDepth` | `XXXX_HISTORY_DEPTH` | BYTE | Profondeur d'historique. |
| `XXXX_PeriodeEmission` / `XXXX_TransmissionPeriod` | `XXXX_TRANSMISSION_PERIOD` | USHORT | Période d'émission. |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_IndexMessageErreur` / `XXXX_ErrorMessageIndex` | `XXXX_MESSAGE_INDEX` | USHORT | Index du message d'erreur. |
| `XXXX_LongueurMessageErreur` / `XXXX_ErrorMessageLength` | `XXXX_MESSAGE_LENGTH` | USHORT | Longueur du message d'erreur. |
| `XXXX_CodeErreur` / `XXXX_ErrorCode` | `XXXX_CODE_ERROR` | USHORT | Code d'erreur. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index 2. |
| `XXXX_Index3` | `XXXX_IDX3` | UINT | Index 3. |
| `XXXX_Index4` | `XXXX_IDX4` | UINT | Index 4. |
| `XXXX_HighThresholdIndex1` / `XXXX_SeuilHautIndex1` | `XXXX_IDX1_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 1. |
| `XXXX_LowThresholdIndex1` / `XXXX_SeuilBasIndex1` | `XXXX_IDX1_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 1. |
| `XXXX_HighThresholdIndex2` / `XXXX_SeuilHautIndex2` | `XXXX_IDX2_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 2. |
| `XXXX_LowThresholdIndex2` / `XXXX_SeuilBasIndex2` | `XXXX_IDX2_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 2. |
| `XXXX_HighThresholdIndex3` / `XXXX_SeuilHautIndex3` | `XXXX_IDX3_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 3. |
| `XXXX_LowThresholdIndex3` / `XXXX_SeuilBasIndex3` | `XXXX_IDX3_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 3. |
| `XXXX_HighThresholdIndex4` / `XXXX_SeuilHautIndex4` | `XXXX_IDX4_HIGHTHRESHOLD` | BOOL | Alerte seuil haut, index 4. |
| `XXXX_LowThresholdIndex4` / `XXXX_SeuilBasIndex4` | `XXXX_IDX4_LOWTHRESHOLD` | BOOL | Alerte seuil bas, index 4. |
| `XXXX_TOR1` | `XXXX_TOR1` | BOOL | Entrée TOR 1. |
| `XXXX_TOR2` | `XXXX_TOR2` | BOOL | Entrée TOR 2. |
| `XXXX_TOR3` | `XXXX_TOR3` | BOOL | Entrée TOR 3. |
| `XXXX_TOR4` | `XXXX_TOR4` | BOOL | Entrée TOR 4. |
| `XXXX_ALARM_TOR1` | `XXXX_ALARM_TOR1` | BOOL | Alarme entrée TOR 1. |
| `XXXX_ALARM_TOR2` | `XXXX_ALARM_TOR2` | BOOL | Alarme entrée TOR 2. |
| `XXXX_ALARM_TOR3` | `XXXX_ALARM_TOR3` | BOOL | Alarme entrée TOR 3. |
| `XXXX_ALARM_TOR4` | `XXXX_ALARM_TOR4` | BOOL | Alarme entrée TOR 4. |
| `XXXX_TEMP` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_TEMP2` | `XXXX_TEMP2` | DOUBLE | Température 2. Unité déclarée : « Temperature ». |
| `XXXX_HighThresholdTemp` / `XXXX_SeuilHautTemp` | `XXXX_TEMP_HIGHTHRESHOLD` | BOOL | Alerte seuil haut de température. |
| `XXXX_LowThresholdTemp` / `XXXX_SeuilBasTemp` | `XXXX_TEMP_LOWTHRESHOLD` | BOOL | Alerte seuil bas de température. |
| `XXXX_HighThresholdTemp2` / `XXXX_SeuilHautTemp2` | `XXXX_TEMP2_HIGHTHRESHOLD` | BOOL | Alerte seuil haut de température 2. |
| `XXXX_LowThresholdTemp2` / `XXXX_SeuilBasTemp2` | `XXXX_TEMP2_LOWTHRESHOLD` | BOOL | Alerte seuil bas de température 2. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PARAM DateHeure` / `XXXX_PARAM DateTime` | `XXXX_DATE` | ULONG | Paramètre date et heure. Unité déclarée : « Timestamp UNIX ». |
| `XXXX_PARAM Trame De Vie` / `XXXX_PARAM Keep Alive` | `XXXX_KEEPALIVE` | BYTE | Paramètre trame de vie. |
| `XXXX_CMD Redémarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Paramètres Par Défaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir date` / `XXXX_CMD Get date` | `XXXX_GET_DATE` | BOOL | Commande de lecture de la date. |
| `XXXX_REP Dernier Paramétrage` / `XXXX_RESP Last Setting` | `XXXX_RESP_PARAM` | INT | Réponse : dernier paramétrage. |
| `XXXX_REP Paramétrage Defaut` / `XXXX_RESP Default Setting` | `XXXX_RESP_DEFAULT_SETTING` | INT | Réponse : paramétrage par défaut. |
| `XXXX_REP Erreur Trame Descend` / `XXXX_RESP Error DownLink` | `XXXX_WRONG_FRAME` | INT | Réponse : erreur de trame descendante. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ACW_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ACW_REVISION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type ARM` / `XXXX_RESP ARM Type` | `XXXX_ARM_TYPE` | BYTE | Réponse : type ARM. |
| `XXXX_REP Version ARM` / `XXXX_RESP ARM Version` | `XXXX_ARM_REVISION` | USHORT | Réponse : version ARM. |
| `XXXX_REP Id ARM` / `XXXX_RESP ARM Id` | `XXXX_ARM_ID` | ULONG | Réponse : identifiant ARM. |
| `XXXX_PARAM NombreEchantillons` / `XXXX_PARAM SamplesNbr` | `XXXX_PARAM_SAMPLES_NBR` | BYTE | Paramètre nombre d'échantillons. |
| `XXXX_PARAM ProfondeurHistorique` / `XXXX_PARAM HistoryDepth` | `XXXX_PARAM_HISTORY_DEPTH` | BYTE | Paramètre profondeur d'historique. |
| `XXXX_PARAM PeriodeEmission` / `XXXX_PARAM TransmissionPeriod` | `XXXX_PARAM_TRANSMISSION_PERIOD` | USHORT | Paramètre période d'émission. |
| `XXXX_PARAM anti_rebond` / `XXXX_PARAM anti_rebound` | `XXXX_ANTI_REBOUND` | USHORT | Paramètre anti-rebond. |
| `XXXX_PARAM Nombre sondes actives` / `XXXX_PARAM Active Probes number` | `XXXX_CONF_ENABLED_PROBES` | BYTE | Paramètre nombre de sondes actives. |
| `XXXX_PARAM Type sonde1` / `XXXX_PARAM Probe1 type` | `XXXX_CONF_PROBE_TYPE` | BYTE | Paramètre type de la sonde 1. |
| `XXXX_PARAM Type sonde2` / `XXXX_PARAM Probe2 type` | `XXXX_CONF_PROBE2_TYPE` | BYTE | Paramètre type de la sonde 2. |
| `XXXX_PARAM Seuil bas TEMP` / `XXXX_PARAM TEMP LOWTHRESHOLD` | `XXXX_CONF_TEMP_LOWTHRESHOLD` | FLOAT | Paramètre seuil bas, température. |
| `XXXX_PARAM Seuil bas TEMP2` / `XXXX_PARAM TEMP2 LOWTHRESHOLD` | `XXXX_CONF_TEMP2_LOWTHRESHOLD` | FLOAT | Paramètre seuil bas, température 2. |
| `XXXX_PARAM Seuil haut TEMP` / `XXXX_PARAM TEMP HIGHTHRESHOLD` | `XXXX_CONF_TEMP_HIGHTHRESHOLD` | FLOAT | Paramètre seuil haut, température. |
| `XXXX_PARAM Seuil haut TEMP2` / `XXXX_PARAM TEMP2 HIGHTHRESHOLD` | `XXXX_CONF_TEMP2_HIGHTHRESHOLD` | FLOAT | Paramètre seuil haut, température 2. |
| `XXXX_PARAM Hysteresis TEMP` / `XXXX_PARAM TEMP HYSTERESIS` | `XXXX_CONF_TEMP_HYSTERESIS` | FLOAT | Paramètre hystérésis, température. |
| `XXXX_PARAM Hysteresis TEMP2` / `XXXX_PARAM TEMP2 HYSTERESIS` | `XXXX_CONF_TEMP2_HYSTERESIS` | FLOAT | Paramètre hystérésis, température 2. |
| `XXXX_PARAM Duree decl alert TEMP` / `XXXX_PARAM TEMP ALERT TRIGGER_DURATION` | `XXXX_CONF_TEMP_TRIGGER_DURATION` | BYTE | Paramètre durée de déclenchement d'alerte, température. |
| `XXXX_PARAM Duree decl alert TEMP2` / `XXXX_PARAM TEMP2 ALERT TRIGGER_DURATION` | `XXXX_CONF_TEMP2_TRIGGER_DURATION` | BYTE | Paramètre durée de déclenchement d'alerte, température 2. |
| `XXXX_PARAM Front declenchement TOR1` / `XXXX_PARAM TRIGGER EDGE TOR1` | `XXXX_CONF_TRIGGER_EDGE_TOR1` | BYTE | Paramètre front de déclenchement, entrée TOR 1. |
| `XXXX_PARAM Resistance tirage TOR1` / `XXXX_PARAM DRAW RESISTANCE TOR1` | `XXXX_CONF_DRAW_RESISTANCE_TOR1` | BYTE | Paramètre résistance de tirage, entrée TOR 1. |
| `XXXX_PARAM Mode entree TOR1` / `XXXX_PARAM INPUT MODE TOR1` | `XXXX_CONF_INPUT_MODE_TOR1` | BYTE | Paramètre mode de l'entrée TOR 1. |

## ACW-DINRSM-V2-MSC-N1-2

Compteur raccordé à la passerelle Modbus RS485 / LoRaWAN ATIM ACW-DINRSM-V2.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PuissanceActiveTotale` / `XXXX_TotalActivePower` | `XXXX_P_TOTAL` | FLOAT | Puissance active totale. Unité déclarée : « kW ». |
| `XXXX_PuissanceReactiveTotale` / `XXXX_TotalReactivePower` | `XXXX_Q_TOTAL` | FLOAT | Puissance réactive totale. Unité déclarée : « kvar ». |
| `XXXX_PuissanceApparenteTotale` / `XXXX_TotalApparentPower` | `XXXX_S_TOTAL` | FLOAT | Puissance apparente totale. Unité déclarée : « kVA ». |
| `XXXX_EnergieApparente` / `XXXX_ApparentEnergy` | `XXXX_ES_TOTAL` | FLOAT | Énergie apparente. Unité déclarée : « kVA ». |
| `XXXX_EnergieActiveImporteeEPplus` / `XXXX_ImportedActiveEnergy` | `XXXX_EPP_TOTAL` | FLOAT | Énergie active importée (EP+). Unité déclarée : « kWh ». |
| `XXXX_EnergieActiveExporteeEPmoins` / `XXXX_ExportedActiveEnergy` | `XXXX_EPM_TOTAL` | FLOAT | Énergie active exportée (EP-). Unité déclarée : « kWh ». |
| `XXXX_EnergieReactiveImporteeEQplus` / `XXXX_ImportedReactiveEnergy` | `XXXX_EQP_TOTAL` | FLOAT | Énergie réactive importée (EQ+). Unité déclarée : « kvarh ». |
| `XXXX_EnergieReactiveExporteeEQmoins` / `XXXX_ExportedReactiveEnergy` | `XXXX_EQM_TOTAL` | FLOAT | Énergie réactive exportée (EQ-). Unité déclarée : « kvarh ». |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_ErreurHeader` / `XXXX_ErrorHeader` | `XXXX_ERR_HEADER` | BYTE | Trame d'erreur Modbus : en-tête. |
| `XXXX_ErreurCode` / `XXXX_ErrorCode` | `XXXX_ERR_CODE` | BYTE | Trame d'erreur Modbus : code d'erreur. Unité déclarée : « 0xFA=Timeout 0xFB=CRC 0xFC=Trame 0xFD=BufferModbus 0xFE=BufferRadio ». |
| `XXXX_ErreurEsclave` / `XXXX_ErrorSlave` | `XXXX_ERR_SLAVE` | BYTE | Trame d'erreur Modbus : esclave. |
| `XXXX_ErreurCodeFonction` / `XXXX_ErrorFunction` | `XXXX_ERR_FUNCTION` | BYTE | Trame d'erreur Modbus : code fonction. |
| `XXXX_ErreurRegistre` / `XXXX_ErrorRegister` | `XXXX_ERR_REGISTER` | USHORT | Trame d'erreur Modbus : registre. |
| `XXXX_ErreurNombreRegistres` / `XXXX_ErrorNbRegisters` | `XXXX_ERR_NB_REGISTERS` | BYTE | Trame d'erreur Modbus : nombre de registres. |
| `XXXX_TypeAlerte` / `XXXX_AlarmType` | `XXXX_ALARM_TYPE` | BYTE | Trame d'alerte : type d'alerte. Unité déclarée : « 0=retour normal 1=seuil haut 2=seuil bas ». |
| `XXXX_AlerteNumeroRequeteModbus` / `XXXX_AlarmModbusRequestNumber` | `XXXX_ALARM_REQUEST` | BYTE | Trame d'alerte : numéro de la requête Modbus configurée. |
| `XXXX_AlerteValeur` / `XXXX_AlarmValue` | `XXXX_ALARM_VALUE` | USHORT | Trame d'alerte : valeur. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CMD Redemarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Parametres Par Defaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir Version Protocole` / `XXXX_CMD Get Protocol Version` | `XXXX_GET_PROTOCOL_VERSION` | BOOL | Commande de lecture de la version du protocole. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ABOUT_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ABOUT_VERSION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type Radio` / `XXXX_RESP Radio Type` | `XXXX_ABOUT_RADIO_TYPE` | BYTE | Réponse : type radio. |
| `XXXX_REP Version Radio` / `XXXX_RESP Radio Version` | `XXXX_ABOUT_RADIO_VERSION` | USHORT | Réponse : version radio. |
| `XXXX_REP Numero De Serie` / `XXXX_RESP Serial Number` | `XXXX_ABOUT_SERIAL` | ULONG | Réponse : numéro de série. |
| `XXXX_REP Resultat Reset` / `XXXX_RESP Reset Result` | `XXXX_RESET_RESULT` | BYTE | Réponse : résultat du retour à la configuration par défaut. |
| `XXXX_REP Version Protocole` / `XXXX_RESP Protocol Version` | `XXXX_PROTOCOL_VERSION` | USHORT | Réponse : version du protocole. |
| `XXXX_CMD Modbus Esclave` / `XXXX_CMD Modbus Slave` | `XXXX_MODBUS_CMD_SLAVE` | BYTE | Commande Modbus : numéro d'esclave. |
| `XXXX_CMD Modbus Code Fonction` / `XXXX_CMD Modbus Function Code` | `XXXX_MODBUS_CMD_FUNCTION` | BYTE | Commande Modbus : code fonction. |
| `XXXX_CMD Modbus Registre` / `XXXX_CMD Modbus Register` | `XXXX_MODBUS_CMD_REGISTER` | USHORT | Commande Modbus : registre. |
| `XXXX_CMD Modbus Nombre Registres/Bits` / `XXXX_CMD Modbus Register/Bit Count` | `XXXX_MODBUS_CMD_NB` | BYTE | Commande Modbus : nombre de registres ou de bits. |
| `XXXX_CMD Modbus Valeur A Forcer` / `XXXX_CMD Modbus Value To Force` | `XXXX_MODBUS_CMD_VALUE` | USHORT | Commande Modbus : valeur à forcer. |

## ACW-DINRSM-V2-MAP4-34RJ

Compteur raccordé à la passerelle Modbus RS485 / LoRaWAN ATIM ACW-DINRSM-V2. Les valeurs sont fournies pour chacun des quatre circuits L1 à L4.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_L1_PuissanceActiveTotale` / `XXXX_L1_TotalActivePower` | `XXXX_L1_P` | FLOAT | Puissance active totale, circuit L1. Unité déclarée : « kW ». |
| `XXXX_L1_PuissanceReactiveTotale` / `XXXX_L1_TotalReactivePower` | `XXXX_L1_Q` | FLOAT | Puissance réactive totale, circuit L1. Unité déclarée : « kvar ». |
| `XXXX_L1_PuissanceApparenteTotale` / `XXXX_L1_TotalApparentPower` | `XXXX_L1_S` | FLOAT | Puissance apparente totale, circuit L1. Unité déclarée : « kVA ». |
| `XXXX_L1_EnergieActiveImporteeTotale` / `XXXX_L1_ImportedActiveEnergy` | `XXXX_L1_EPP` | FLOAT | Énergie active importée totale, circuit L1. Unité déclarée : « kWh ». |
| `XXXX_L1_EnergieActiveExporteeTotale` / `XXXX_L1_ExportedActiveEnergy` | `XXXX_L1_EPM` | FLOAT | Énergie active exportée totale, circuit L1. Unité déclarée : « kWh ». |
| `XXXX_L1_EnergieReactiveImporteeTotale` / `XXXX_L1_ImportedReactiveEnergy` | `XXXX_L1_EQP` | FLOAT | Énergie réactive importée totale, circuit L1. Unité déclarée : « kvarh ». |
| `XXXX_L1_EnergieReactiveExporteeTotale` / `XXXX_L1_ExportedReactiveEnergy` | `XXXX_L1_EQM` | FLOAT | Énergie réactive exportée totale, circuit L1. Unité déclarée : « kvarh ». |
| `XXXX_L2_PuissanceActiveTotale` / `XXXX_L2_TotalActivePower` | `XXXX_L2_P` | FLOAT | Puissance active totale, circuit L2. Unité déclarée : « kW ». |
| `XXXX_L2_PuissanceReactiveTotale` / `XXXX_L2_TotalReactivePower` | `XXXX_L2_Q` | FLOAT | Puissance réactive totale, circuit L2. Unité déclarée : « kvar ». |
| `XXXX_L2_PuissanceApparenteTotale` / `XXXX_L2_TotalApparentPower` | `XXXX_L2_S` | FLOAT | Puissance apparente totale, circuit L2. Unité déclarée : « kVA ». |
| `XXXX_L2_EnergieActiveImporteeTotale` / `XXXX_L2_ImportedActiveEnergy` | `XXXX_L2_EPP` | FLOAT | Énergie active importée totale, circuit L2. Unité déclarée : « kWh ». |
| `XXXX_L2_EnergieActiveExporteeTotale` / `XXXX_L2_ExportedActiveEnergy` | `XXXX_L2_EPM` | FLOAT | Énergie active exportée totale, circuit L2. Unité déclarée : « kWh ». |
| `XXXX_L2_EnergieReactiveImporteeTotale` / `XXXX_L2_ImportedReactiveEnergy` | `XXXX_L2_EQP` | FLOAT | Énergie réactive importée totale, circuit L2. Unité déclarée : « kvarh ». |
| `XXXX_L2_EnergieReactiveExporteeTotale` / `XXXX_L2_ExportedReactiveEnergy` | `XXXX_L2_EQM` | FLOAT | Énergie réactive exportée totale, circuit L2. Unité déclarée : « kvarh ». |
| `XXXX_L3_PuissanceActiveTotale` / `XXXX_L3_TotalActivePower` | `XXXX_L3_P` | FLOAT | Puissance active totale, circuit L3. Unité déclarée : « kW ». |
| `XXXX_L3_PuissanceReactiveTotale` / `XXXX_L3_TotalReactivePower` | `XXXX_L3_Q` | FLOAT | Puissance réactive totale, circuit L3. Unité déclarée : « kvar ». |
| `XXXX_L3_PuissanceApparenteTotale` / `XXXX_L3_TotalApparentPower` | `XXXX_L3_S` | FLOAT | Puissance apparente totale, circuit L3. Unité déclarée : « kVA ». |
| `XXXX_L3_EnergieActiveImporteeTotale` / `XXXX_L3_ImportedActiveEnergy` | `XXXX_L3_EPP` | FLOAT | Énergie active importée totale, circuit L3. Unité déclarée : « kWh ». |
| `XXXX_L3_EnergieActiveExporteeTotale` / `XXXX_L3_ExportedActiveEnergy` | `XXXX_L3_EPM` | FLOAT | Énergie active exportée totale, circuit L3. Unité déclarée : « kWh ». |
| `XXXX_L3_EnergieReactiveImporteeTotale` / `XXXX_L3_ImportedReactiveEnergy` | `XXXX_L3_EQP` | FLOAT | Énergie réactive importée totale, circuit L3. Unité déclarée : « kvarh ». |
| `XXXX_L3_EnergieReactiveExporteeTotale` / `XXXX_L3_ExportedReactiveEnergy` | `XXXX_L3_EQM` | FLOAT | Énergie réactive exportée totale, circuit L3. Unité déclarée : « kvarh ». |
| `XXXX_L4_PuissanceActiveTotale` / `XXXX_L4_TotalActivePower` | `XXXX_L4_P` | FLOAT | Puissance active totale, circuit L4. Unité déclarée : « kW ». |
| `XXXX_L4_PuissanceReactiveTotale` / `XXXX_L4_TotalReactivePower` | `XXXX_L4_Q` | FLOAT | Puissance réactive totale, circuit L4. Unité déclarée : « kvar ». |
| `XXXX_L4_PuissanceApparenteTotale` / `XXXX_L4_TotalApparentPower` | `XXXX_L4_S` | FLOAT | Puissance apparente totale, circuit L4. Unité déclarée : « kVA ». |
| `XXXX_L4_EnergieActiveImporteeTotale` / `XXXX_L4_ImportedActiveEnergy` | `XXXX_L4_EPP` | FLOAT | Énergie active importée totale, circuit L4. Unité déclarée : « kWh ». |
| `XXXX_L4_EnergieActiveExporteeTotale` / `XXXX_L4_ExportedActiveEnergy` | `XXXX_L4_EPM` | FLOAT | Énergie active exportée totale, circuit L4. Unité déclarée : « kWh ». |
| `XXXX_L4_EnergieReactiveImporteeTotale` / `XXXX_L4_ImportedReactiveEnergy` | `XXXX_L4_EQP` | FLOAT | Énergie réactive importée totale, circuit L4. Unité déclarée : « kvarh ». |
| `XXXX_L4_EnergieReactiveExporteeTotale` / `XXXX_L4_ExportedReactiveEnergy` | `XXXX_L4_EQM` | FLOAT | Énergie réactive exportée totale, circuit L4. Unité déclarée : « kvarh ». |
| `XXXX_TensionAlimRepos` / `XXXX_IdleSupplyVoltage` | `XXXX_VIDLE` | USHORT | Tension d'alimentation au repos. Unité déclarée : « mV ». |
| `XXXX_TensionAlimEmis` / `XXXX_TxSupplyVoltage` | `XXXX_VTX` | USHORT | Tension d'alimentation à l'émission. Unité déclarée : « mV ». |
| `XXXX_ErreurHeader` / `XXXX_ErrorHeader` | `XXXX_ERR_HEADER` | BYTE | Trame d'erreur Modbus : en-tête. |
| `XXXX_ErreurCode` / `XXXX_ErrorCode` | `XXXX_ERR_CODE` | BYTE | Trame d'erreur Modbus : code d'erreur. Unité déclarée : « 0xFA=Timeout 0xFB=CRC 0xFC=Trame 0xFD=BufferModbus 0xFE=BufferRadio ». |
| `XXXX_ErreurEsclave` / `XXXX_ErrorSlave` | `XXXX_ERR_SLAVE` | BYTE | Trame d'erreur Modbus : esclave. |
| `XXXX_ErreurCodeFonction` / `XXXX_ErrorFunction` | `XXXX_ERR_FUNCTION` | BYTE | Trame d'erreur Modbus : code fonction. |
| `XXXX_ErreurRegistre` / `XXXX_ErrorRegister` | `XXXX_ERR_REGISTER` | USHORT | Trame d'erreur Modbus : registre. |
| `XXXX_ErreurNombreRegistres` / `XXXX_ErrorNbRegisters` | `XXXX_ERR_NB_REGISTERS` | BYTE | Trame d'erreur Modbus : nombre de registres. |
| `XXXX_TypeAlerte` / `XXXX_AlarmType` | `XXXX_ALARM_TYPE` | BYTE | Trame d'alerte : type d'alerte. Unité déclarée : « 0=retour normal 1=seuil haut 2=seuil bas ». |
| `XXXX_AlerteNumeroRequeteModbus` / `XXXX_AlarmModbusRequestNumber` | `XXXX_ALARM_REQUEST` | BYTE | Trame d'alerte : numéro de la requête Modbus configurée. |
| `XXXX_AlerteValeur` / `XXXX_AlarmValue` | `XXXX_ALARM_VALUE` | USHORT | Trame d'alerte : valeur. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CMD Redemarrage` / `XXXX_CMD Reboot` | `XXXX_REBOOT` | BOOL | Commande de redémarrage. |
| `XXXX_CMD A Propos` / `XXXX_CMD About` | `XXXX_ABOUT` | BOOL | Commande « À propos ». |
| `XXXX_CMD Parametres Par Defaut` / `XXXX_CMD Default Settings` | `XXXX_DEFAULT_SETTING` | BOOL | Commande de retour aux paramètres par défaut. |
| `XXXX_CMD Obtenir Configuration` / `XXXX_CMD Get configuration` | `XXXX_GET_CONF` | BOOL | Commande de lecture de la configuration. |
| `XXXX_CMD Obtenir Version Protocole` / `XXXX_CMD Get Protocol Version` | `XXXX_GET_PROTOCOL_VERSION` | BOOL | Commande de lecture de la version du protocole. |
| `XXXX_REP Type ACW` / `XXXX_RESP ACW Type` | `XXXX_ABOUT_TYPE` | BYTE | Réponse : type ACW. |
| `XXXX_REP Version ACW` / `XXXX_RESP ACW Version` | `XXXX_ABOUT_VERSION` | USHORT | Réponse : version ACW. |
| `XXXX_REP Type Radio` / `XXXX_RESP Radio Type` | `XXXX_ABOUT_RADIO_TYPE` | BYTE | Réponse : type radio. |
| `XXXX_REP Version Radio` / `XXXX_RESP Radio Version` | `XXXX_ABOUT_RADIO_VERSION` | USHORT | Réponse : version radio. |
| `XXXX_REP Numero De Serie` / `XXXX_RESP Serial Number` | `XXXX_ABOUT_SERIAL` | ULONG | Réponse : numéro de série. |
| `XXXX_REP Resultat Reset` / `XXXX_RESP Reset Result` | `XXXX_RESET_RESULT` | BYTE | Réponse : résultat du retour à la configuration par défaut. |
| `XXXX_REP Version Protocole` / `XXXX_RESP Protocol Version` | `XXXX_PROTOCOL_VERSION` | USHORT | Réponse : version du protocole. |
| `XXXX_CMD Modbus Esclave` / `XXXX_CMD Modbus Slave` | `XXXX_MODBUS_CMD_SLAVE` | BYTE | Commande Modbus : numéro d'esclave. |
| `XXXX_CMD Modbus Code Fonction` / `XXXX_CMD Modbus Function Code` | `XXXX_MODBUS_CMD_FUNCTION` | BYTE | Commande Modbus : code fonction. |
| `XXXX_CMD Modbus Registre` / `XXXX_CMD Modbus Register` | `XXXX_MODBUS_CMD_REGISTER` | USHORT | Commande Modbus : registre. |
| `XXXX_CMD Modbus Nombre Registres/Bits` / `XXXX_CMD Modbus Register/Bit Count` | `XXXX_MODBUS_CMD_NB` | BYTE | Commande Modbus : nombre de registres ou de bits. |
| `XXXX_CMD Modbus Valeur A Forcer` / `XXXX_CMD Modbus Value To Force` | `XXXX_MODBUS_CMD_VALUE` | USHORT | Commande Modbus : valeur à forcer. |
