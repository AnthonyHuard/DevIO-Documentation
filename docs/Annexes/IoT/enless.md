---
module: ENLESS
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Vérification et mise à jour sur le décodeur IoT DevI/O 17.5 (modèles, adresses, formats, sens)
    version: '17.5'
---

# ENLESS

Cette page décrit les données créées par DevI/O pour les capteurs ENLESS. Deux familles de modèles sont prises en charge, chacune par son propre décodeur :

- les modèles TX-TEMP, TX-TEMP-HUM, TX-PULSE, TX-CONTACT, ENLESS-CO2, ENLESS-4-20mA, ENLESS-0-5V, ENLESS-0-10V et ENLESS-ENERGY (de « TX-TEMP-AMB-200-001 » à « ENLESS-ENERGY » ci-dessous) : la donnée de type de message (`KIND`) est créée pour tous ces modèles ;
- les modèles dont le nom se termine par « -600-0xx » ou « -600-2xx » (de « TX-TH-AMB-600-021 » à « TX-CO2-TH-AMB-600-053 » ci-dessous) : les sept premières données de chaque tableau UPLINK (identifiant de l'émetteur, type de message, compteur séquentiel, micrologiciel, réglages, statut, niveau de batterie) sont créées pour tous ces modèles.

Les données sont créées par l'autodécouverte des interfaces d'échanges IoT de DevI/O qui utilisent le décodeur IoT commun : LoRaWAN, Orange, Sigfox et Objenious. Elles sont décrites ci-dessous modèle par modèle ; le modèle est le type de capteur indiqué dans la configuration (fichier des capteurs ou type de l'équipement DevI/O).

**Remarque** : saisissez le nom du modèle en respectant la casse indiquée dans les titres ci-dessous. Le choix du décodeur ne tient pas compte de la casse, mais la création des données compare le nom exact du modèle : avec une casse différente, une partie des données n'est pas créée.

Conventions des tableaux :

- « XXXX » représente l'identifiant du capteur : l'adresse du capteur (par exemple le DevEUI en LoRaWAN) est placée devant l'adresse de chaque donnée, séparée par « _ ». Dans le mnémonique, ce préfixe est omis lorsque l'équipement DevI/O ne gère qu'un seul capteur. Avec l'interface Objenious, ni l'adresse ni le mnémonique ne sont préfixés.
- Le mnémonique est créé en français lorsque le paramètre `-FR` est positionné sur l'équipement DevI/O, en anglais sinon. Lorsque les deux libellés diffèrent, ils sont donnés sous la forme « français / anglais ».
- Les données UPLINK sont des données en lecture, alimentées par les trames reçues du capteur. Les données DOWNLINK sont des données en lecture/écriture, regroupées dans le bloc DOWNLINK du capteur ; ce bloc n'est créé que si la liaison descendante est activée pour le capteur (ou pour l'interface d'échanges, selon l'interface).
- « Unité déclarée » et « libellé état 0 / état 1 » reprennent les valeurs renseignées par DevI/O dans les paramètres de la donnée.
- Les données de qualité de liaison (rapport signal/bruit, puissance du signal, compteur de trames, etc.) ajoutées par l'interface d'échanges elle-même ne sont pas reprises dans cette page : elles dépendent de l'interface et non du modèle de capteur.

## TX-TEMP-AMB-200-001, TX-TEMP-AMB-HP-100-001, TX-TEMP-CONT-300-002 et TX-TEMP-CONT-HP-100-000

Ces modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |

## TX-TEMP-AMB-V2-100-001 et TX-TEMP-CONT-V2-100-000

Ces modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_LOW_TEMP` | BOOL | Alarme température basse. Libellé état 1 : « Temperature ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_HIGH_TEMP` | BOOL | Alarme température haute. Libellé état 1 : « Temperature ». |
| `XXXX_SEUIL_TEMP_BASSE` / `XXXX_LOWER_TEMP_THRESHOLD` | `XXXX_LOW_TEMP_THRESHOLD` | FLOAT | Seuil de température basse. |
| `XXXX_SEUIL_TEMP_HAUTE` / `XXXX_HIGH_TEMP_THRESHOLD` | `XXXX_HIGH_TEMP_THRESHOLD` | FLOAT | Seuil de température haute. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |
| `XXXX_TwuUpdatePeriod` | `XXXX_TwuUpdatePeriod` | USHORT | Période de mise à jour TWU. |
| `XXXX_TimeWindow` | `XXXX_TimeWindow` | BOOL | Fenêtre de temps. |
| `XXXX_TemperatureSamplingPeriod` | `XXXX_TemperatureSamplingPeriod` | USHORT | Période d'échantillonnage de la température. |
| `XXXX_DeclencheurHauteTemperature` / `XXXX_HighTemperatureTrigger` | `XXXX_HighTemperatureTrigger` | SHORT | Seuil de déclenchement température haute. |
| `XXXX_DeclencheurBasseTemperature` / `XXXX_LowTemperatureTrigger` | `XXXX_LowTemperatureTrigger` | SHORT | Seuil de déclenchement température basse. |
| `XXXX_GestionSeuilsAlarme` / `XXXX_ReportByException` | `XXXX_ReportByException` | BOOL | Gestion des seuils d'alarme (Report By Exception). |

## TX-TEMP-HUM-AMB-200-002 et TX-TEMP-HUM-AMB-HP-100-002

Ces modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HR` | DOUBLE | Humidité. Unité déclarée : « Humidite ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |

## TX-TEMP-HUM-AMB-V2-100-002

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HR` | DOUBLE | Humidité. Unité déclarée : « Humidite ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_LOW_TEMP` | BOOL | Alarme température basse. Libellé état 1 : « Temperature ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_HIGH_TEMP` | BOOL | Alarme température haute. Libellé état 1 : « Temperature ». |
| `XXXX_HumiditeBasse` / `XXXX_LowHumidity` | `XXXX_LOW_HUM` | BOOL | Alarme humidité basse. Libellé état 1 : « Humidite ». |
| `XXXX_HumiditeHaute` / `XXXX_HighHumidity` | `XXXX_HIGH_HUM` | BOOL | Alarme humidité haute. Libellé état 1 : « Humidite ». |
| `XXXX_SEUIL_TEMP_BASSE` / `XXXX_LOW_TEMP_THRESHOLD` | `XXXX_LOW_TEMP_THRESHOLD` | FLOAT | Seuil de température basse. |
| `XXXX_SEUIL_TEMP_HAUTE` / `XXXX_HIGH_TEMP_THRESHOLD` | `XXXX_HIGH_TEMP_THRESHOLD` | FLOAT | Seuil de température haute. |
| `XXXX_SEUIL_HUM_BASSE` / `XXXX_LOW_HUM_THRESHOLD` | `XXXX_LOW_HUM_THRESHOLD` | FLOAT | Seuil d'humidité basse. |
| `XXXX_SEUIL_HUM_HAUTE` / `XXXX_HIGH_HUM_THRESHOLD` | `XXXX_HIGH_HUM_THRESHOLD` | FLOAT | Seuil d'humidité haute. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |
| `XXXX_TwuUpdatePeriod` | `XXXX_TwuUpdatePeriod` | USHORT | Période de mise à jour TWU. |
| `XXXX_TimeWindow` | `XXXX_TimeWindow` | BOOL | Fenêtre de temps. |
| `XXXX_TemperatureSamplingPeriod` | `XXXX_TemperatureSamplingPeriod` | USHORT | Période d'échantillonnage de la température. |
| `XXXX_DeclencheurHauteTemperature` / `XXXX_HighTemperatureTrigger` | `XXXX_HighTemperatureTrigger` | SHORT | Seuil de déclenchement température haute. |
| `XXXX_DeclencheurBasseTemperature` / `XXXX_LowTemperatureTrigger` | `XXXX_LowTemperatureTrigger` | SHORT | Seuil de déclenchement température basse. |
| `XXXX_GestionSeuilsAlarme` / `XXXX_ReportByException` | `XXXX_ReportByException` | BOOL | Gestion des seuils d'alarme (Report By Exception). |
| `XXXX_DeclencheurHautehumidite` / `XXXX_HighHumidityTrigger` | `XXXX_HighHumidityTrigger` | USHORT | Seuil de déclenchement humidité haute. |
| `XXXX_DeclencheurBassehumidite` / `XXXX_LowHumidityTrigger` | `XXXX_LowHumidityTrigger` | USHORT | Seuil de déclenchement humidité basse. |

## TX-PULSE-ATEX-300-010, TX-PULSE-ATEX-HP-100-010, TX-PULSE-300-009 et TX-PULSE-HP-100-009

Ces modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index (compteur) de l'entrée 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index (compteur) de l'entrée 2. |
| `XXXX_Index1Calcul` | `XXXX_CIDX1` | DOUBLE | Index 1 calculé. Valeur calculée : index × coeffA + coeffB, avec les coefficients coeffA et coeffB déclarés pour le capteur (reportés dans les paramètres de la donnée) ; sans coefficients, la valeur est celle de l'index. Créée uniquement par les interfaces Sigfox. |
| `XXXX_Index2Calcul` | `XXXX_CIDX2` | DOUBLE | Index 2 calculé. Valeur calculée : index × coeffA + coeffB, avec les coefficients coeffA et coeffB déclarés pour le capteur (reportés dans les paramètres de la donnée) ; sans coefficients, la valeur est celle de l'index. Créée uniquement par les interfaces Sigfox. |
| `XXXX_Index1Direction` | `XXXX_IDX1_DIRECTION` | BOOL | Indicateur « direction » de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Direction` | `XXXX_IDX2_DIRECTION` | BOOL | Indicateur « direction » de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index1Tamper` | `XXXX_IDX1_TAMPER` | BOOL | Indicateur de fraude (tamper) de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Tamper` | `XXXX_IDX2_TAMPER` | BOOL | Indicateur de fraude (tamper) de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index1Spare` | `XXXX_IDX1_SPARE` | BOOL | Indicateur « spare » de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Spare` | `XXXX_IDX2_SPARE` | BOOL | Indicateur « spare » de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |
| `XXXX_InitCompteur1` / `XXXX_InitCounter1` | `XXXX_InitCount1` | USHORT | Initialisation du compteur 1. |
| `XXXX_InitCompteur2` / `XXXX_InitCounter2` | `XXXX_InitCount2` | USHORT | Initialisation du compteur 2. |

## TX-PULSE-ATEX-V2-100-010

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index (compteur) de l'entrée 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index (compteur) de l'entrée 2. |
| `XXXX_Index1Calcul` | `XXXX_CIDX1` | DOUBLE | Index 1 calculé. Valeur calculée : index × coeffA + coeffB, avec les coefficients coeffA et coeffB déclarés pour le capteur (reportés dans les paramètres de la donnée) ; sans coefficients, la valeur est celle de l'index. Créée uniquement par les interfaces Sigfox. |
| `XXXX_Index2Calcul` | `XXXX_CIDX2` | DOUBLE | Index 2 calculé. Valeur calculée : index × coeffA + coeffB, avec les coefficients coeffA et coeffB déclarés pour le capteur (reportés dans les paramètres de la donnée) ; sans coefficients, la valeur est celle de l'index. Créée uniquement par les interfaces Sigfox. |
| `XXXX_Index1Direction` | `XXXX_IDX1_DIRECTION` | BOOL | Indicateur « direction » de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Direction` | `XXXX_IDX2_DIRECTION` | BOOL | Indicateur « direction » de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index1Tamper` | `XXXX_IDX1_TAMPER` | BOOL | Indicateur de fraude (tamper) de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Tamper` | `XXXX_IDX2_TAMPER` | BOOL | Indicateur de fraude (tamper) de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index1Spare` | `XXXX_IDX1_SPARE` | BOOL | Indicateur « spare » de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Spare` | `XXXX_IDX2_SPARE` | BOOL | Indicateur « spare » de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_LowCnt` | `XXXX_LOW_CNT` | BOOL | Alarme comptage bas. |
| `XXXX_HighCnt` | `XXXX_HIGH_CNT` | BOOL | Alarme comptage haut. |
| `XXXX_SEUIL_PULSE_BASSE` / `XXXX_LOWER_PULSE_THRESHOLD` | `XXXX_LOW_COUNT_THRESHOLD` | USHORT | Seuil bas du comptage d'impulsions. |
| `XXXX_SEUIL_PULSE_HAUTE` / `XXXX_HIGH_PULSE_THRESHOLD` | `XXXX_HIGH_COUNT_THRESHOLD` | USHORT | Seuil haut du comptage d'impulsions. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |
| `XXXX_TwuUpdatePeriod` | `XXXX_TwuUpdatePeriod` | USHORT | Période de mise à jour TWU. |
| `XXXX_TimeWindow` | `XXXX_TimeWindow` | BOOL | Fenêtre de temps. |
| `XXXX_DeclencheurfaibleNbrImpulsions` / `XXXX_LowPulseCountTrigger` | `XXXX_LowPulseCountTrigger` | UINT | Seuil de déclenchement nombre d'impulsions faible. |
| `XXXX_DeclencheurNbrImpulsionsEleve` / `XXXX_HighPulseCountTrigger` | `XXXX_HighPulseCountTrigger` | UINT | Seuil de déclenchement nombre d'impulsions élevé. |
| `XXXX_PeriodeDeDeclenchement` / `XXXX_TriggerPeriod` | `XXXX_TriggerPeriod` | USHORT | Période de déclenchement. |
| `XXXX_GestionSeuilsAlarme` / `XXXX_ReportByException` | `XXXX_ReportByException` | BOOL | Gestion des seuils d'alarme (Report By Exception). |
| `XXXX_AlarmeComptageZeroPeriode` / `XXXX_PeriodZeroCountAlarm` | `XXXX_HighPeriodZeroCountAlarm` | USHORT | Alarme comptage nul sur une période. |

## TX-CONTACT-300-012

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index (compteur) de l'entrée 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index (compteur) de l'entrée 2. |
| `XXXX_Index1Calcul` | `XXXX_CIDX1` | DOUBLE | Index 1 calculé. Valeur calculée : index × coeffA + coeffB, avec les coefficients coeffA et coeffB déclarés pour le capteur (reportés dans les paramètres de la donnée) ; sans coefficients, la valeur est celle de l'index. Créée uniquement par les interfaces Sigfox. |
| `XXXX_Index2Calcul` | `XXXX_CIDX2` | DOUBLE | Index 2 calculé. Valeur calculée : index × coeffA + coeffB, avec les coefficients coeffA et coeffB déclarés pour le capteur (reportés dans les paramètres de la donnée) ; sans coefficients, la valeur est celle de l'index. Créée uniquement par les interfaces Sigfox. |
| `XXXX_Index1Direction` | `XXXX_IDX1_DIRECTION` | BOOL | Indicateur « direction » de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Direction` | `XXXX_IDX2_DIRECTION` | BOOL | Indicateur « direction » de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index1Tamper` | `XXXX_IDX1_TAMPER` | BOOL | Indicateur de fraude (tamper) de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Tamper` | `XXXX_IDX2_TAMPER` | BOOL | Indicateur de fraude (tamper) de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index1Spare` | `XXXX_IDX1_SPARE` | BOOL | Indicateur « spare » de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Spare` | `XXXX_IDX2_SPARE` | BOOL | Indicateur « spare » de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index1Contact` | `XXXX_IDX1_CONTACT` | BOOL | État du contact de l'entrée 1. Libellé état 1 : « 0=Fermer 1=Ouvert ». |
| `XXXX_Index2Contact` | `XXXX_IDX2_CONTACT` | BOOL | État du contact de l'entrée 2. Libellé état 1 : « 0=Fermer 1=Ouvert ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |
| `XXXX_InitCompteur1` / `XXXX_InitCounter1` | `XXXX_InitCount1` | USHORT | Initialisation du compteur 1. |
| `XXXX_InitCompteur2` / `XXXX_InitCounter2` | `XXXX_InitCount2` | USHORT | Initialisation du compteur 2. |

## TX-CONTACT-V2-100-012

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index (compteur) de l'entrée 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index (compteur) de l'entrée 2. |
| `XXXX_Index1Calcul` | `XXXX_CIDX1` | DOUBLE | Index 1 calculé. Valeur calculée : index × coeffA + coeffB, avec les coefficients coeffA et coeffB déclarés pour le capteur (reportés dans les paramètres de la donnée) ; sans coefficients, la valeur est celle de l'index. Créée uniquement par les interfaces Sigfox. |
| `XXXX_Index2Calcul` | `XXXX_CIDX2` | DOUBLE | Index 2 calculé. Valeur calculée : index × coeffA + coeffB, avec les coefficients coeffA et coeffB déclarés pour le capteur (reportés dans les paramètres de la donnée) ; sans coefficients, la valeur est celle de l'index. Créée uniquement par les interfaces Sigfox. |
| `XXXX_Index1Direction` | `XXXX_IDX1_DIRECTION` | BOOL | Indicateur « direction » de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Direction` | `XXXX_IDX2_DIRECTION` | BOOL | Indicateur « direction » de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index1Tamper` | `XXXX_IDX1_TAMPER` | BOOL | Indicateur de fraude (tamper) de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Tamper` | `XXXX_IDX2_TAMPER` | BOOL | Indicateur de fraude (tamper) de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index1Spare` | `XXXX_IDX1_SPARE` | BOOL | Indicateur « spare » de l'entrée 1. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index2Spare` | `XXXX_IDX2_SPARE` | BOOL | Indicateur « spare » de l'entrée 2. Libellé état 1 : « 0=bas 1=Haut ». |
| `XXXX_Index1Contact` | `XXXX_IDX1_CONTACT` | BOOL | État du contact de l'entrée 1. Libellé état 1 : « 0=Fermer 1=Ouvert ». |
| `XXXX_Index2Contact` | `XXXX_IDX2_CONTACT` | BOOL | État du contact de l'entrée 2. Libellé état 1 : « 0=Fermer 1=Ouvert ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |
| `XXXX_TwuUpdatePeriod` | `XXXX_TwuUpdatePeriod` | USHORT | Période de mise à jour TWU. |
| `XXXX_TimeWindow` | `XXXX_TimeWindow` | BOOL | Fenêtre de temps. |
| `XXXX_AlarmeComptageZeroPeriode` / `XXXX_PeriodZeroCountAlarm` | `XXXX_HighPeriodZeroCountAlarm` | USHORT | Alarme comptage nul sur une période. |

## ENLESS-CO2

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Co2` | `XXXX_CO2` | DOUBLE | CO2. Unité déclarée : « ppm ». |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HR` | DOUBLE | Humidité. Unité déclarée : « Humidite ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |

## ENLESS-4-20mA

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Courant` / `XXXX_Current` | `XXXX_CURR` | DOUBLE | Courant. Unité déclarée : « 0mA ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |
| `XXXX_DelaiStabilisation` / `XXXX_FETTime` | `XXXX_FETTime` | USHORT | Délai de stabilisation. |

## ENLESS-0-5V et ENLESS-0-10V

Ces modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 0=faible 1=OK ». |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Tension` / `XXXX_Voltage` | `XXXX_VOLT` | DOUBLE | Tension. Unité déclarée : « Volt ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TransmitInterval` | USHORT | Intervalle de transmission. |
| `XXXX_DelaiStabilisation` / `XXXX_FETTime` | `XXXX_FETTime` | USHORT | Délai de stabilisation. |

## ENLESS-ENERGY

Le nom du modèle décrit le contenu des trames du capteur. Il se compose, dans l'ordre et séparés par « - » :

- du préfixe `ENLESS-ENERGY` ;
- de la liste des esclaves (facultative) : numéros séparés par « , », une plage s'écrivant `premier:dernier` (par exemple `1,3:5`) ;
- de l'ordre des octets des valeurs : `LE`, `MLE`, `MBE` ou `BE` ;
- d'un ou plusieurs groupes de lettres de format, une lettre par champ : `s` pour un entier sur 2 octets (USHORT), `l` pour un entier sur 4 octets (UINT), `f` pour un réel (FLOAT). Une lettre majuscule (`S`, `L`, `F`) crée en plus une donnée calculée pour le champ.

Par exemple : `ENLESS-ENERGY-1:2-LE-sLf`.

Les champs sont numérotés à partir de 1 dans l'ordre des lettres, tous groupes confondus. Sans liste d'esclaves, un seul jeu de champs est créé ; avec une liste, un jeu de champs est créé pour chaque esclave, la numérotation des champs reprenant à 1 pour chaque esclave.

**Remarque** : pour ce modèle, le nom doit commencer exactement par `ENLESS-ENERGY` (en majuscules), sans quoi le décodeur ENLESS n'est pas retenu. Si la suite du nom ne respecte pas la syntaxe ci-dessus, aucun champ n'est créé : seules les données du second tableau UPLINK sont créées.

**UPLINK**

Données créées pour chaque champ (`<n>` : numéro du champ, `<s>` : numéro de l'esclave) :

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_Champ<n>` / `XXXX_Field<n>` | `XXXX_Field<n>` | USHORT, UINT ou FLOAT | Champ `<n>` de la trame, sans liste d'esclaves. Format selon la lettre de format du champ. |
| `XXXX_Champ<n>_Calcul` / `XXXX_Field<n>_Scaled` | `XXXX_Field<n>_Scaled` | USHORT, UINT ou FLOAT | Valeur calculée du champ `<n>` (lettre de format en majuscule) : valeur × coeffA + coeffB, avec les coefficients coeffA et coeffB déclarés pour le capteur (reportés dans les paramètres de la donnée). Alimentée uniquement lorsque les deux coefficients sont renseignés. |
| `XXXX_Champ<n>_Esclave<s>` / `XXXX_Field<n>_Slave<s>` | `XXXX_Field<n>_Slave<s>` | USHORT, UINT ou FLOAT | Champ `<n>` de l'esclave `<s>`, avec une liste d'esclaves. |
| `XXXX_Champ<n>_Esclave<s>_Calcul` / `XXXX_Field<n>_Slave<s>_Scaled` | `XXXX_Field<n>_Slave<s>_Scaled` | USHORT, UINT ou FLOAT | Valeur calculée du champ `<n>` de l'esclave `<s>` (lettre de format en majuscule), dans les mêmes conditions. |

Données créées en plus des champs :

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_Message` | `XXXX_MSG` | BYTE | Numéro du message. |
| `XXXX_Version` | `XXXX_FIRMWARE` | BYTE | Version du micrologiciel. |
| `XXXX_Index1` | `XXXX_IDX1` | UINT | Index (compteur) de l'entrée 1. |
| `XXXX_Index2` | `XXXX_IDX2` | UINT | Index (compteur) de l'entrée 2. |
| `XXXX_Index1Contact` | `XXXX_IDX1_CONTACT` | BOOL | État du contact de l'entrée 1. Libellé état 1 : « 0=Fermer 1=Ouvert ». |
| `XXXX_Index2Contact` | `XXXX_IDX2_CONTACT` | BOOL | État du contact de l'entrée 2. Libellé état 1 : « 0=Fermer 1=Ouvert ». |

**DOWNLINK**

Aucune donnée en écriture.

## TX-TH-AMB-600-021

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_Temperature` | `XXXX_Temperature` | FLOAT | Température. Unité déclarée : « degC ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_Humidity` | FLOAT | Humidité. Unité déclarée : « % ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_TEMP_HI` | BOOL | Alarme température haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_TEMP_LO` | BOOL | Alarme température basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeHaute` / `XXXX_HighHumidity` | `XXXX_HUM_HI` | BOOL | Alarme humidité haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeBasse` / `XXXX_LowHumidity` | `XXXX_HUM_LO` | BOOL | Alarme humidité basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |
| `XXXX_P_TemperatureHaute` / `XXXX_W_HighTemperature` | `XXXX_PARAM_TEMP_HI` | FLOAT | Seuil de température haute. |
| `XXXX_P_TemperatureBasse` / `XXXX_W_LowTemperature` | `XXXX_PARAM_TEMP_LO` | FLOAT | Seuil de température basse. |
| `XXXX_P_HumiditeHaute` / `XXXX_W_HighHumidity` | `XXXX_PARAM_HUM_HI` | FLOAT | Seuil d'humidité haute. |
| `XXXX_P_HumiditeBasse` / `XXXX_W_LowHumidite` | `XXXX_PARAM_HUM_LO` | FLOAT | Seuil d'humidité basse. |

## TX-VOC-TH-AMB-600-022

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_Temperature` | `XXXX_Temperature` | FLOAT | Température. Unité déclarée : « degC ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_Humidity` | FLOAT | Humidité. Unité déclarée : « % ». |
| `XXXX_VOC` | `XXXX_VOC` | USHORT | Composés organiques volatils (COV). Unité déclarée : « ppb ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_TEMP_HI` | BOOL | Alarme température haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_TEMP_LO` | BOOL | Alarme température basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeHaute` / `XXXX_HighHumidity` | `XXXX_HUM_HI` | BOOL | Alarme humidité haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeBasse` / `XXXX_LowHumidity` | `XXXX_HUM_LO` | BOOL | Alarme humidité basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_VOCHaut` / `XXXX_HighVOC` | `XXXX_VOC_HI` | BOOL | Alarme COV haut. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_VOCBas` / `XXXX_LowVOC` | `XXXX_VOC_LO` | BOOL | Alarme COV bas. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |
| `XXXX_P_TemperatureHaute` / `XXXX_W_HighTemperature` | `XXXX_PARAM_TEMP_HI` | FLOAT | Seuil de température haute. |
| `XXXX_P_TemperatureBasse` / `XXXX_W_LowTemperature` | `XXXX_PARAM_TEMP_LO` | FLOAT | Seuil de température basse. |
| `XXXX_P_HumiditeHaute` / `XXXX_W_HighHumidity` | `XXXX_PARAM_HUM_HI` | FLOAT | Seuil d'humidité haute. |
| `XXXX_P_HumiditeBasse` / `XXXX_W_LowHumidite` | `XXXX_PARAM_HUM_LO` | FLOAT | Seuil d'humidité basse. |
| `XXXX_P_VOCHaut` / `XXXX_W_HighVOC` | `XXXX_PARAM_VOC_HI` | USHORT | Seuil de COV haut. |
| `XXXX_P_VOCBas` / `XXXX_W_LowVOC` | `XXXX_PARAM_VOC_LO` | USHORT | Seuil de COV bas. |

## TX-CO2-VOC-TH-AMB-600-023

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_Temperature` | `XXXX_Temperature` | FLOAT | Température. Unité déclarée : « degC ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_Humidity` | FLOAT | Humidité. Unité déclarée : « % ». |
| `XXXX_VOC` | `XXXX_VOC` | USHORT | Composés organiques volatils (COV). Unité déclarée : « ppb ». |
| `XXXX_CO2` | `XXXX_CO2` | USHORT | CO2. Unité déclarée : « ppm ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_TEMP_HI` | BOOL | Alarme température haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_TEMP_LO` | BOOL | Alarme température basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeHaute` / `XXXX_HighHumidity` | `XXXX_HUM_HI` | BOOL | Alarme humidité haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeBasse` / `XXXX_LowHumidity` | `XXXX_HUM_LO` | BOOL | Alarme humidité basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_VOCHaut` / `XXXX_HighVOC` | `XXXX_VOC_HI` | BOOL | Alarme COV haut. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_VOCBas` / `XXXX_LowVOC` | `XXXX_VOC_LO` | BOOL | Alarme COV bas. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_CO2Haut` / `XXXX_HighCO2` | `XXXX_CO2_HI` | BOOL | Alarme CO2 haut. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_CO2Bas` / `XXXX_LowCO2` | `XXXX_CO2_LO` | BOOL | Alarme CO2 bas. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |
| `XXXX_P_TemperatureHaute` / `XXXX_W_HighTemperature` | `XXXX_PARAM_TEMP_HI` | FLOAT | Seuil de température haute. |
| `XXXX_P_TemperatureBasse` / `XXXX_W_LowTemperature` | `XXXX_PARAM_TEMP_LO` | FLOAT | Seuil de température basse. |
| `XXXX_P_HumiditeHaute` / `XXXX_W_HighHumidity` | `XXXX_PARAM_HUM_HI` | FLOAT | Seuil d'humidité haute. |
| `XXXX_P_HumiditeBasse` / `XXXX_W_LowHumidite` | `XXXX_PARAM_HUM_LO` | FLOAT | Seuil d'humidité basse. |
| `XXXX_P_VOCHaut` / `XXXX_W_HighVOC` | `XXXX_PARAM_VOC_HI` | USHORT | Seuil de COV haut. |
| `XXXX_P_VOCBas` / `XXXX_W_LowVOC` | `XXXX_PARAM_VOC_LO` | USHORT | Seuil de COV bas. |
| `XXXX_P_CO2Haut` / `XXXX_W_HighCO2` | `XXXX_PARAM_CO2_HI` | USHORT | Seuil de CO2 haut. |
| `XXXX_P_CO2Bas` / `XXXX_W_LowCO2` | `XXXX_PARAM_CO2_LO` | USHORT | Seuil de CO2 bas. |

## TX-TEMP-INS-600-031

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_Temperature` | `XXXX_Temperature` | FLOAT | Température. Unité déclarée : « degC ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_TEMP_HI` | BOOL | Alarme température haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_TEMP_LO` | BOOL | Alarme température basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |
| `XXXX_P_TemperatureHaute` / `XXXX_W_HighTemperature` | `XXXX_PARAM_TEMP_HI` | FLOAT | Seuil de température haute. |
| `XXXX_P_TemperatureBasse` / `XXXX_W_LowTemperature` | `XXXX_PARAM_TEMP_LO` | FLOAT | Seuil de température basse. |

## TX-TEMP-CONT1-600-032 et TX-TEMP-CONT1-MP-600-033

Ces modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_Temperature` | `XXXX_Temperature` | FLOAT | Température. Unité déclarée : « degC ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_TEMP_HI` | BOOL | Alarme température haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_TEMP_LO` | BOOL | Alarme température basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |
| `XXXX_P_TemperatureHaute` / `XXXX_W_HighTemperature` | `XXXX_PARAM_TEMP_HI` | FLOAT | Seuil de température haute. |
| `XXXX_P_TemperatureBasse` / `XXXX_W_LowTemperature` | `XXXX_PARAM_TEMP_LO` | FLOAT | Seuil de température basse. |

## TX-TH-600-034

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_Temperature` | `XXXX_Temperature` | FLOAT | Température. Unité déclarée : « degC ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_Humidity` | FLOAT | Humidité. Unité déclarée : « % ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_TEMP_HI` | BOOL | Alarme température haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_TEMP_LO` | BOOL | Alarme température basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeHaute` / `XXXX_HighHumidity` | `XXXX_HUM_HI` | BOOL | Alarme humidité haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeBasse` / `XXXX_LowHumidity` | `XXXX_HUM_LO` | BOOL | Alarme humidité basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |
| `XXXX_P_TemperatureHaute` / `XXXX_W_HighTemperature` | `XXXX_PARAM_TEMP_HI` | FLOAT | Seuil de température haute. |
| `XXXX_P_TemperatureBasse` / `XXXX_W_LowTemperature` | `XXXX_PARAM_TEMP_LO` | FLOAT | Seuil de température basse. |
| `XXXX_P_HumiditeHaute` / `XXXX_W_HighHumidity` | `XXXX_PARAM_HUM_HI` | FLOAT | Seuil d'humidité haute. |
| `XXXX_P_HumiditeBasse` / `XXXX_W_LowHumidite` | `XXXX_PARAM_HUM_LO` | FLOAT | Seuil d'humidité basse. |

## TX-4-20-mA-600-035

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_4_20_ma` | `XXXX_4_20_ma` | FLOAT | Mesure 4-20 mA. Unité déclarée : « mA ». |
| `XXXX_4_20_ma_Haut` / `XXXX_High_4_20_ma` | `XXXX_4_20_ma_HI` | BOOL | Alarme 4-20 mA haut. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_4_20_ma_Bas` / `XXXX_Low_4_20_ma` | `XXXX_4_20_ma_LO` | BOOL | Alarme 4-20 mA bas. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |
| `XXXX_P_4_20_ma_Haut` / `XXXX_W_High_4_20_ma` | `XXXX_PARAM_4_20_ma_HI` | FLOAT | Seuil 4-20 mA haut. |
| `XXXX_P_4_20_ma_Bas` / `XXXX_W_Low_4_20_ma` | `XXXX_PARAM_4_20_ma_LO` | FLOAT | Seuil 4-20 mA bas. |
| `XXXX_P_PuissanceDeBoucle` / `XXXX_W_LoopPower` | `XXXX_PARAM_Loop_Power` | USHORT | Puissance de boucle. |

## TX-PULSE-600-036 et TX-PULSE-ATEX-600-037

Ces modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_ImpulsionCH1` / `XXXX_PulseCH1` | `XXXX_Pulse_CH1` | UINT | Compteur d'impulsions, voie CH1. |
| `XXXX_ImpulsionCH2` / `XXXX_PulseCH2` | `XXXX_Pulse_CH2` | UINT | Compteur d'impulsions, voie CH2. |
| `XXXX_ImpulsionOC` / `XXXX_PulseOC` | `XXXX_Pulse_OC` | UINT | Compteur d'impulsions, voie OC. |
| `XXXX_Fuite_CH1` / `XXXX_CH1_Leak` | `XXXX_Pulse_CH1_Leak` | BOOL | Alarme fuite, voie CH1. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitBas_CH1` / `XXXX_CH1_LowFlow` | `XXXX_Pulse_CH1_LoFlow` | BOOL | Alarme débit bas, voie CH1. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitHaut_CH1` / `XXXX_CH1_HighFlow` | `XXXX_Pulse_CH1_HiFlow` | BOOL | Alarme débit haut, voie CH1. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Fuite_CH2` / `XXXX_CH2_Leak` | `XXXX_Pulse_CH2_Leak` | BOOL | Alarme fuite, voie CH2. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitBas_CH2` / `XXXX_CH2_LowFlow` | `XXXX_Pulse_CH2_LoFlow` | BOOL | Alarme débit bas, voie CH2. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitHaut_CH2` / `XXXX_CH2_HighFlow` | `XXXX_Pulse_CH2_HiFlow` | BOOL | Alarme débit haut, voie CH2. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Fuite_OC` / `XXXX_OC_Leak` | `XXXX_Pulse_OC_Leak` | BOOL | Alarme fuite, voie OC. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitBas_OC` / `XXXX_OC_LowFlow` | `XXXX_Pulse_OC_LoFlow` | BOOL | Alarme débit bas, voie OC. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitHaut_OC` / `XXXX_OC_HighFlow` | `XXXX_Pulse_OC_HiFlow` | BOOL | Alarme débit haut, voie OC. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Etat_CH1` / `XXXX_CH1_State` | `XXXX_CH1_State` | BOOL | État de la voie CH1. Libellé état 0 : « Open » ; état 1 : « Closed ». |
| `XXXX_Etat_CH2` / `XXXX_CH2_State` | `XXXX_CH2_State` | BOOL | État de la voie CH2. Libellé état 0 : « Open » ; état 1 : « Closed ». |
| `XXXX_Etat_OC` / `XXXX_OC_State` | `XXXX_OC_State` | BOOL | État de la voie OC. Libellé état 0 : « Open » ; état 1 : « Closed ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |
| `XXXX_P_DebitHaut_CH1` / `XXXX_W_CH1_HighFlow` | `XXXX_PARAM_Pulse_CH1_HiFlow` | USHORT | Seuil de débit haut, voie CH1. |
| `XXXX_P_DebitBas_CH1` / `XXXX_W_CH1_LowFlow` | `XXXX_PARAM_Pulse_CH1_LoFlow` | USHORT | Seuil de débit bas, voie CH1. |
| `XXXX_P_DureeDebit_CH1` / `XXXX_W_CH1_FlowTime` | `XXXX_PARAM_Pulse_CH1_FlowTime` | USHORT | Durée de débit, voie CH1. |
| `XXXX_P_SeuilFuite_CH1` / `XXXX_W_CH1_LeakThreshold` | `XXXX_PARAM_Pulse_CH1_LeakThreshold` | USHORT | Seuil de fuite, voie CH1. |
| `XXXX_P_DebitHaut_CH2` / `XXXX_W_CH2_HighFlow` | `XXXX_PARAM_Pulse_CH2_HiFlow` | USHORT | Seuil de débit haut, voie CH2. |
| `XXXX_P_DebitBas_CH2` / `XXXX_W_CH2_LowFlow` | `XXXX_PARAM_Pulse_CH2_LoFlow` | USHORT | Seuil de débit bas, voie CH2. |
| `XXXX_P_DureeDebit_CH2` / `XXXX_W_CH2_FlowTime` | `XXXX_PARAM_Pulse_CH2_FlowTime` | USHORT | Durée de débit, voie CH2. |
| `XXXX_P_SeuilFuite_CH2` / `XXXX_W_CH2_LeakThreshold` | `XXXX_PARAM_Pulse_CH2_LeakThreshold` | USHORT | Seuil de fuite, voie CH2. |
| `XXXX_P_DebitHaut_OC` / `XXXX_W_OC_HighFlow` | `XXXX_PARAM_Pulse_OC_HiFlow` | USHORT | Seuil de débit haut, voie OC. |
| `XXXX_P_DebitBas_OC` / `XXXX_W_OC_LowFlow` | `XXXX_PARAM_Pulse_OC_LoFlow` | USHORT | Seuil de débit bas, voie OC. |
| `XXXX_P_DureeDebit_OC` / `XXXX_W_OC_FlowTime` | `XXXX_PARAM_Pulse_OC_FlowTime` | USHORT | Durée de débit, voie OC. |
| `XXXX_P_SeuilFuite_OC` / `XXXX_W_OC_LeakThreshold` | `XXXX_PARAM_Pulse_OC_LeakThreshold` | USHORT | Seuil de fuite, voie OC. |

## TX-PULSE-LED-600-038

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_ImpulsionCH1` / `XXXX_PulseCH1` | `XXXX_Pulse_CH1` | UINT | Compteur d'impulsions, voie CH1. |
| `XXXX_ImpulsionCH2` / `XXXX_PulseCH2` | `XXXX_Pulse_CH2` | UINT | Compteur d'impulsions, voie CH2. |
| `XXXX_ImpulsionOC` / `XXXX_PulseOC` | `XXXX_Pulse_OC` | UINT | Compteur d'impulsions, voie OC. |
| `XXXX_Fuite_CH1` / `XXXX_CH1_Leak` | `XXXX_Pulse_CH1_Leak` | BOOL | Alarme fuite, voie CH1. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitBas_CH1` / `XXXX_CH1_LowFlow` | `XXXX_Pulse_CH1_LoFlow` | BOOL | Alarme débit bas, voie CH1. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitHaut_CH1` / `XXXX_CH1_HighFlow` | `XXXX_Pulse_CH1_HiFlow` | BOOL | Alarme débit haut, voie CH1. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Fuite_CH2` / `XXXX_CH2_Leak` | `XXXX_Pulse_CH2_Leak` | BOOL | Alarme fuite, voie CH2. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitBas_CH2` / `XXXX_CH2_LowFlow` | `XXXX_Pulse_CH2_LoFlow` | BOOL | Alarme débit bas, voie CH2. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitHaut_CH2` / `XXXX_CH2_HighFlow` | `XXXX_Pulse_CH2_HiFlow` | BOOL | Alarme débit haut, voie CH2. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Fuite_OC` / `XXXX_OC_Leak` | `XXXX_Pulse_OC_Leak` | BOOL | Alarme fuite, voie OC. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitBas_OC` / `XXXX_OC_LowFlow` | `XXXX_Pulse_OC_LoFlow` | BOOL | Alarme débit bas, voie OC. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_DebitHaut_OC` / `XXXX_OC_HighFlow` | `XXXX_Pulse_OC_HiFlow` | BOOL | Alarme débit haut, voie OC. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Etat_CH1` / `XXXX_CH1_State` | `XXXX_CH1_State` | BOOL | État de la voie CH1. Libellé état 0 : « Open » ; état 1 : « Closed ». |
| `XXXX_Etat_CH2` / `XXXX_CH2_State` | `XXXX_CH2_State` | BOOL | État de la voie CH2. Libellé état 0 : « Open » ; état 1 : « Closed ». |
| `XXXX_Etat_OC` / `XXXX_OC_State` | `XXXX_OC_State` | BOOL | État de la voie OC. Libellé état 0 : « Open » ; état 1 : « Closed ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |

## TX-CONTACT-600-039

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_ImpulsionCH1` / `XXXX_PulseCH1` | `XXXX_Pulse_CH1` | UINT | Compteur d'impulsions, voie CH1. |
| `XXXX_ImpulsionCH2` / `XXXX_PulseCH2` | `XXXX_Pulse_CH2` | UINT | Compteur d'impulsions, voie CH2. |
| `XXXX_ImpulsionOC` / `XXXX_PulseOC` | `XXXX_Pulse_OC` | UINT | Compteur d'impulsions, voie OC. |
| `XXXX_AlarmeAucunChangement_CH1` / `XXXX_CH1_AlarmNoChange` | `XXXX_CH1_AlarmNoChange` | BOOL | Alarme absence de changement, voie CH1. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_AlarmeAucunChangemen_CH2` / `XXXX_CH2_AlarmNoChange` | `XXXX_CH2_AlarmNoChange` | BOOL | Alarme absence de changement, voie CH2. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_AlarmeAucunChangemen_OC` / `XXXX_OC_AlarmNoChange` | `XXXX_OC_AlarmNoChange` | BOOL | Alarme absence de changement, voie OC. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Etat_CH1` / `XXXX_CH1_State` | `XXXX_CH1_State` | BOOL | État de la voie CH1. Libellé état 0 : « Open » ; état 1 : « Closed ». |
| `XXXX_Etat_CH2` / `XXXX_CH2_State` | `XXXX_CH2_State` | BOOL | État de la voie CH2. Libellé état 0 : « Open » ; état 1 : « Closed ». |
| `XXXX_Etat_OC` / `XXXX_OC_State` | `XXXX_OC_State` | BOOL | État de la voie OC. Libellé état 0 : « Open » ; état 1 : « Closed ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |
| `XXXX_P_CH1_Delai` / `XXXX_W_CH1_Delay` | `XXXX_PARAM_Input1_delay_before_Tx` | USHORT | Délai avant émission, voie CH1. |
| `XXXX_P_CH2_Delai` / `XXXX_W_CH2_Delay` | `XXXX_PARAM_Input2_delay_before_Tx` | USHORT | Délai avant émission, voie CH2. |

## TX-TEMP-CONT2-600-232 et TX-TEMP-CONT2-MP-600-233

Ces modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_Temperature` | `XXXX_Temperature` | FLOAT | Température. Unité déclarée : « degC ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_TEMP_HI` | BOOL | Alarme température haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_TEMP_LO` | BOOL | Alarme température basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Temperature2` | `XXXX_Temperature2` | FLOAT | Température 2. Unité déclarée : « degC ». |
| `XXXX_Temperature2Haute` / `XXXX_HighTemperature2` | `XXXX_TEMP2_HI` | BOOL | Alarme température 2 haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Temperature2Basse` / `XXXX_LowTemperature2` | `XXXX_TEMP2_LO` | BOOL | Alarme température 2 basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_tentatives` / `XXXX_W_retries` | `XXXX_PARAM_Re_Tx_retries` | BOOL | Tentatives de réémission. |
| `XXXX_P_TemperatureHaute` / `XXXX_W_HighTemperature` | `XXXX_PARAM_TEMP_HI` | FLOAT | Seuil de température haute. |
| `XXXX_P_TemperatureBasse` / `XXXX_W_LowTemperature` | `XXXX_PARAM_TEMP_LO` | FLOAT | Seuil de température basse. |
| `XXXX_P_Temperature2Haute` / `XXXX_W_HighTemperature2` | `XXXX_PARAM_TEMP2_HI` | FLOAT | Seuil de température 2 haute. |
| `XXXX_P_Temperature2Basse` / `XXXX_W_LowTemperature2` | `XXXX_PARAM_TEMP2_LO` | FLOAT | Seuil de température 2 basse. |

## TX-TH-MINI-600-050

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_Conf_Periodicite` / `XXXX_Periodicity_Conf` | `XXXX_CONF_PERIODICITY` | USHORT | Configuration remontée par le capteur : périodicité d'émission. |
| `XXXX_Conf_SamplingPeriod` / `XXXX_SamplingPeriod_Conf` | `XXXX_CONF_SAMP_PERIOD` | USHORT | Configuration remontée par le capteur : période d'échantillonnage. |
| `XXXX_Temperature` | `XXXX_Temperature` | FLOAT | Température. Unité déclarée : « degC ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_Humidity` | FLOAT | Humidité. Unité déclarée : « % ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_TEMP_HI` | BOOL | Alarme température haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_TEMP_LO` | BOOL | Alarme température basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeHaute` / `XXXX_HighHumidity` | `XXXX_HUM_HI` | BOOL | Alarme humidité haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeBasse` / `XXXX_LowHumidity` | `XXXX_HUM_LO` | BOOL | Alarme humidité basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Conf_TemperatureHaute` / `XXXX_HighTemperature_Conf` | `XXXX_CONF_TEMP_HI` | FLOAT | Configuration remontée par le capteur : seuil de température haute. |
| `XXXX_Conf_TemperatureBasse` / `XXXX_LowTemperature_Conf` | `XXXX_CONF_TEMP_LO` | FLOAT | Configuration remontée par le capteur : seuil de température basse. |
| `XXXX_Conf_HumiditeHaute` / `XXXX_HighHumidity_Conf` | `XXXX_CONF_HUM_HI` | FLOAT | Configuration remontée par le capteur : seuil d'humidité haute. |
| `XXXX_Conf_HumiditeBasse` / `XXXX_LowHumidity_Conf` | `XXXX_CONF_HUM_LO` | FLOAT | Configuration remontée par le capteur : seuil d'humidité basse. |
| `XXXX_Etat_RBE` / `XXXX_RBE_State` | `XXXX_RBE_STATE` | BOOL | État de la fonction RBE. Libellé état 0 : « Enabled » ; état 1 : « Disabled ». |
| `XXXX_Conf_RBE` / `XXXX_RBE_Conf` | `XXXX_CONF_RBE` | BOOL | Configuration remontée par le capteur : fonction RBE. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CMD_ObtenirConf` / `XXXX_CMD_GetConf` | `XXXX_CMD_GET_CONF` | BOOL | Commande de demande de la configuration du capteur. |
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_PeriodeEchantillonnage` / `XXXX_W_SamplingPeriod` | `XXXX_PARAM_SAMPLING_PERIOD` | USHORT | Période d'échantillonnage. |
| `XXXX_P_TemperatureHaute` / `XXXX_W_HighTemperature` | `XXXX_PARAM_TEMP_HI` | FLOAT | Seuil de température haute. |
| `XXXX_P_TemperatureBasse` / `XXXX_W_LowTemperature` | `XXXX_PARAM_TEMP_LO` | FLOAT | Seuil de température basse. |
| `XXXX_P_HumiditeHaute` / `XXXX_W_HighHumidity` | `XXXX_PARAM_HUM_HI` | FLOAT | Seuil d'humidité haute. |
| `XXXX_P_HumiditeBasse` / `XXXX_W_LowHumidite` | `XXXX_PARAM_HUM_LO` | FLOAT | Seuil d'humidité basse. |
| `XXXX_P_RBE` / `XXXX_W_RBE` | `XXXX_PARAM_RBE` | BOOL | Fonction RBE. |
| `XXXX_P_MotionGuard` / `XXXX_W_MotionGuard` | `XXXX_PARAM_MONTION_GUARD` | BOOL | Fonction MotionGuard. |

## TX-TH-AMB-600-051 et TX-TH-AMB-E-LINK-600-052

Ces modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_Conf_Periodicite` / `XXXX_Periodicity_Conf` | `XXXX_CONF_PERIODICITY` | USHORT | Configuration remontée par le capteur : périodicité d'émission. |
| `XXXX_Conf_SamplingPeriod` / `XXXX_SamplingPeriod_Conf` | `XXXX_CONF_SAMP_PERIOD` | USHORT | Configuration remontée par le capteur : période d'échantillonnage. |
| `XXXX_Temperature` | `XXXX_Temperature` | FLOAT | Température. Unité déclarée : « degC ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_Humidity` | FLOAT | Humidité. Unité déclarée : « % ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_TEMP_HI` | BOOL | Alarme température haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_TEMP_LO` | BOOL | Alarme température basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeHaute` / `XXXX_HighHumidity` | `XXXX_HUM_HI` | BOOL | Alarme humidité haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeBasse` / `XXXX_LowHumidity` | `XXXX_HUM_LO` | BOOL | Alarme humidité basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Conf_TemperatureHaute` / `XXXX_HighTemperature_Conf` | `XXXX_CONF_TEMP_HI` | FLOAT | Configuration remontée par le capteur : seuil de température haute. |
| `XXXX_Conf_TemperatureBasse` / `XXXX_LowTemperature_Conf` | `XXXX_CONF_TEMP_LO` | FLOAT | Configuration remontée par le capteur : seuil de température basse. |
| `XXXX_Conf_HumiditeHaute` / `XXXX_HighHumidity_Conf` | `XXXX_CONF_HUM_HI` | FLOAT | Configuration remontée par le capteur : seuil d'humidité haute. |
| `XXXX_Conf_HumiditeBasse` / `XXXX_LowHumidity_Conf` | `XXXX_CONF_HUM_LO` | FLOAT | Configuration remontée par le capteur : seuil d'humidité basse. |
| `XXXX_Etat_RBE` / `XXXX_RBE_State` | `XXXX_RBE_STATE` | BOOL | État de la fonction RBE. Libellé état 0 : « Enabled » ; état 1 : « Disabled ». |
| `XXXX_Conf_RBE` / `XXXX_RBE_Conf` | `XXXX_CONF_RBE` | BOOL | Configuration remontée par le capteur : fonction RBE. |
| `XXXX_Etat_MontionGuard` / `XXXX_MontionGuard_State` | `XXXX_MOTION_GUARD_STATE` | BOOL | État de la fonction MotionGuard. Libellé état 0 : « Alarm » ; état 1 : « Normal ». |
| `XXXX_Conf_MontionGuard` / `XXXX_MontionGuard_Conf` | `XXXX_CONF_MOTION_GUARD` | USHORT | Configuration remontée par le capteur : fonction MotionGuard. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CMD_ObtenirConf` / `XXXX_CMD_GetConf` | `XXXX_CMD_GET_CONF` | BOOL | Commande de demande de la configuration du capteur. |
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_PeriodeEchantillonnage` / `XXXX_W_SamplingPeriod` | `XXXX_PARAM_SAMPLING_PERIOD` | USHORT | Période d'échantillonnage. |
| `XXXX_P_TemperatureHaute` / `XXXX_W_HighTemperature` | `XXXX_PARAM_TEMP_HI` | FLOAT | Seuil de température haute. |
| `XXXX_P_TemperatureBasse` / `XXXX_W_LowTemperature` | `XXXX_PARAM_TEMP_LO` | FLOAT | Seuil de température basse. |
| `XXXX_P_HumiditeHaute` / `XXXX_W_HighHumidity` | `XXXX_PARAM_HUM_HI` | FLOAT | Seuil d'humidité haute. |
| `XXXX_P_HumiditeBasse` / `XXXX_W_LowHumidite` | `XXXX_PARAM_HUM_LO` | FLOAT | Seuil d'humidité basse. |
| `XXXX_P_RBE` / `XXXX_W_RBE` | `XXXX_PARAM_RBE` | BOOL | Fonction RBE. |
| `XXXX_P_MotionGuard` / `XXXX_W_MotionGuard` | `XXXX_PARAM_MONTION_GUARD` | BOOL | Fonction MotionGuard. |

## TX-CO2-TH-AMB-600-053

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ID_Emetteur` / `XXXX_TransmitterID` | `XXXX_TransmitterID` | UINT | Identifiant de l'émetteur. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CompteurSequentiel` / `XXXX_SequentialCounter` | `XXXX_SequentialCounter` | BYTE | Compteur séquentiel des messages. |
| `XXXX_MicroLogiciel` / `XXXX_FirmWare` | `XXXX_F_W` | BYTE | Version du micrologiciel. |
| `XXXX_Reglages` / `XXXX_Settings` | `XXXX_Settings` | BYTE | Réglages du capteur. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_Status` | BOOL | Statut du capteur. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BatteryLevel` | BYTE | Niveau de batterie. Unité déclarée : « 0 : 100%, 1 : 75%, 2 : 50%, 3 : 25% ». |
| `XXXX_Etat_LED` / `XXXX_LED_State` | `XXXX_LED_STATE` | BOOL | État de la LED. Libellé état 0 : « ON » ; état 1 : « OFF ». |
| `XXXX_Etat_CO2` / `XXXX_CO2_State` | `XXXX_CO2_STATE` | BOOL | État CO2. |
| `XXXX_Etat_MontionGuard` / `XXXX_MontionGuard_State` | `XXXX_MOTION_GUARD_STATE` | BOOL | État de la fonction MotionGuard. Libellé état 0 : « Alarm » ; état 1 : « Normal ». |
| `XXXX_Conf_Periodicite` / `XXXX_Periodicity_Conf` | `XXXX_CONF_PERIODICITY` | USHORT | Configuration remontée par le capteur : périodicité d'émission. |
| `XXXX_Conf_SamplingPeriod` / `XXXX_SamplingPeriod_Conf` | `XXXX_CONF_SAMP_PERIOD` | USHORT | Configuration remontée par le capteur : période d'échantillonnage. |
| `XXXX_Conf_LED` / `XXXX_LED_Conf` | `XXXX_CONF_LED` | BOOL | Configuration remontée par le capteur : LED. |
| `XXXX_Conf_MontionGuard` / `XXXX_MontionGuard_Conf` | `XXXX_CONF_MOTION_GUARD` | BOOL | Configuration remontée par le capteur : fonction MotionGuard. |
| `XXXX_Temperature` | `XXXX_Temperature` | FLOAT | Température. Unité déclarée : « degC ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_Humidity` | FLOAT | Humidité. Unité déclarée : « % ». |
| `XXXX_CO2` | `XXXX_CO2` | USHORT | CO2. Unité déclarée : « ppm ». |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_TEMP_HI` | BOOL | Alarme température haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_TEMP_LO` | BOOL | Alarme température basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeHaute` / `XXXX_HighHumidity` | `XXXX_HUM_HI` | BOOL | Alarme humidité haute. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_HumiditeBasse` / `XXXX_LowHumidity` | `XXXX_HUM_LO` | BOOL | Alarme humidité basse. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_CO2Haut` / `XXXX_HighCO2` | `XXXX_CO2_HI` | BOOL | Alarme CO2 haut. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_CO2Bas` / `XXXX_LowCO2` | `XXXX_CO2_LO` | BOOL | Alarme CO2 bas. Libellé état 0 : « Normal » ; état 1 : « Alarm ». |
| `XXXX_Conf_CO2Haut` / `XXXX_HighCO2_Conf` | `XXXX_CONF_CO2_HI` | USHORT | Configuration remontée par le capteur : seuil de CO2 haut. |
| `XXXX_Conf_CO2Bas` / `XXXX_LowCO2_Conf` | `XXXX_CONF_CO2_LO` | USHORT | Configuration remontée par le capteur : seuil de CO2 bas. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CMD_ObtenirConf` / `XXXX_CMD_GetConf` | `XXXX_CMD_GET_CONF` | BOOL | Commande de demande de la configuration du capteur. |
| `XXXX_P_Periodicite` / `XXXX_W_Periodicity` | `XXXX_PARAM_RE_Tx_Time` | USHORT | Périodicité d'émission. |
| `XXXX_P_PeriodeEchantillonnage` / `XXXX_W_SamplingPeriod` | `XXXX_PARAM_SAMPLING_PERIOD` | USHORT | Période d'échantillonnage. |
| `XXXX_P_CO2Haut` / `XXXX_W_HighCO2` | `XXXX_PARAM_CO2_HI` | USHORT | Seuil de CO2 haut. |
| `XXXX_P_CO2Bas` / `XXXX_W_LowCO2` | `XXXX_PARAM_CO2_LO` | USHORT | Seuil de CO2 bas. |
| `XXXX_P_LED` / `XXXX_W_LED` | `XXXX_PARAM_LED` | BOOL | LED. |
| `XXXX_P_MotionGuard` / `XXXX_W_MotionGuard` | `XXXX_PARAM_MONTION_GUARD` | BOOL | Fonction MotionGuard. |
