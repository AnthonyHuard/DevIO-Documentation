---
module: EVVOS
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Vérification et mise à jour sur le décodeur IoT DevI/O 17.5 (modèles, adresses, formats, sens)
    version: '17.5'
---

# EVVOS

Cette page décrit les données créées par DevI/O pour les capteurs EVVOS OneSense Pulse (tension ou courant, avec ou sans GNSS).

Les données sont créées par l'autodécouverte des interfaces d'échanges IoT de DevI/O qui utilisent le décodeur IoT commun : LoRaWAN, Orange, Sigfox et Objenious. Elles sont décrites ci-dessous modèle par modèle ; le modèle est le type de capteur indiqué dans la configuration (fichier des capteurs ou type de l'équipement DevI/O).

**Remarque** : saisissez le nom du modèle en respectant la casse indiquée dans les titres ci-dessous. Le choix du décodeur ne tient pas compte de la casse, mais la création des données compare le nom exact du modèle : avec une casse différente, une partie des données n'est pas créée.

Conventions des tableaux :

- « XXXX » représente l'identifiant du capteur : l'adresse du capteur (par exemple le DevEUI en LoRaWAN) est placée devant l'adresse de chaque donnée, séparée par « _ ». Dans le mnémonique, ce préfixe est omis lorsque l'équipement DevI/O ne gère qu'un seul capteur. Avec l'interface Objenious, ni l'adresse ni le mnémonique ne sont préfixés.
- Le mnémonique est créé en français lorsque le paramètre `-FR` est positionné sur l'équipement DevI/O, en anglais sinon. Lorsque les deux libellés diffèrent, ils sont donnés sous la forme « français / anglais ».
- Les données UPLINK sont des données en lecture, alimentées par les trames reçues du capteur. Les données DOWNLINK sont des données en lecture/écriture, regroupées dans le bloc DOWNLINK du capteur ; ce bloc n'est créé que si la liaison descendante est activée pour le capteur (ou pour l'interface d'échanges, selon l'interface).
- « Unité déclarée » et « libellé état 0 / état 1 » reprennent les valeurs renseignées par DevI/O dans les paramètres de la donnée.
- Les données de qualité de liaison (rapport signal/bruit, puissance du signal, compteur de trames, etc.) ajoutées par l'interface d'échanges elle-même ne sont pas reprises dans cette page : elles dépendent de l'interface et non du modèle de capteur.

## EVVOS-ONESENSE-P-VOLT

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_TensionCanalA` / `XXXX_VoltageChannelA` | `XXXX_VALUE-A` | UINT | Tension, canal A. |
| `XXXX_TensionCanalB` / `XXXX_VoltageChannelB` | `XXXX_VALUE-B` | UINT | Tension, canal B. |
| `XXXX_CompteurImpulsions` / `XXXX_PulseCounter` | `XXXX_VALUE-C` | USHORT | Compteur d'impulsions. |
| `XXXX_TempsEtablissement` / `XXXX_SettlingTime` | `XXXX_SETTLING-TIME` | BYTE | Temps d'établissement. |
| `XXXX_VersionFirmware` / `XXXX_FirmwareVersion` | `XXXX_FIRMWARE-VERSION` | BYTE | Version du micrologiciel. |
| `XXXX_TensionBatterie` / `XXXX_BatteryVoltage` | `XXXX_BATTERY-VOLTAGE` | BYTE | Tension de la batterie. |
| `XXXX_VitesseTransmission` / `XXXX_TransmitRate` | `XXXX_TRANSMIT-RATE` | BYTE | Vitesse de transmission. |
| `XXXX_TypeCapteur` / `XXXX_DeviceType` | `XXXX_DEVICE-TYPE` | BYTE | Type de capteur. |
| `XXXX_Resolution` | `XXXX_RESOLUTION` | BOOL | Résolution. |
| `XXXX_ModeComptage` / `XXXX_CountingMode` | `XXXX_COUNTING-MODE` | BOOL | Mode de comptage. |

**DOWNLINK**

Aucune donnée en écriture.

## EVVOS-ONESENSE-P-CURR

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_CourantCanalA` / `XXXX_CurrentChannelA` | `XXXX_VALUE-A` | UINT | Courant, canal A. |
| `XXXX_CourantCanalB` / `XXXX_CurrentChannelB` | `XXXX_VALUE-B` | UINT | Courant, canal B. |
| `XXXX_CompteurImpulsions` / `XXXX_PulseCounter` | `XXXX_VALUE-C` | USHORT | Compteur d'impulsions. |
| `XXXX_TempsEtablissement` / `XXXX_SettlingTime` | `XXXX_SETTLING-TIME` | BYTE | Temps d'établissement. |
| `XXXX_VersionFirmware` / `XXXX_FirmwareVersion` | `XXXX_FIRMWARE-VERSION` | BYTE | Version du micrologiciel. |
| `XXXX_TensionBatterie` / `XXXX_BatteryVoltage` | `XXXX_BATTERY-VOLTAGE` | BYTE | Tension de la batterie. |
| `XXXX_VitesseTransmission` / `XXXX_TransmitRate` | `XXXX_TRANSMIT-RATE` | BYTE | Vitesse de transmission. |
| `XXXX_TypeCapteur` / `XXXX_DeviceType` | `XXXX_DEVICE-TYPE` | BYTE | Type de capteur. |
| `XXXX_Resolution` | `XXXX_RESOLUTION` | BOOL | Résolution. |
| `XXXX_ModeComptage` / `XXXX_CountingMode` | `XXXX_COUNTING-MODE` | BOOL | Mode de comptage. |

**DOWNLINK**

Aucune donnée en écriture.

## EVVOS-ONESENSE-P-VOLT-GNSS

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_TensionCanalA` / `XXXX_VoltageChannelA` | `XXXX_VALUE-A` | UINT | Tension, canal A. |
| `XXXX_TensionCanalB` / `XXXX_VoltageChannelB` | `XXXX_VALUE-B` | UINT | Tension, canal B. |
| `XXXX_CompteurImpulsions` / `XXXX_PulseCounter` | `XXXX_VALUE-C` | USHORT | Compteur d'impulsions. |
| `XXXX_TempsEtablissement` / `XXXX_SettlingTime` | `XXXX_SETTLING-TIME` | BYTE | Temps d'établissement. |
| `XXXX_VersionFirmware` / `XXXX_FirmwareVersion` | `XXXX_FIRMWARE-VERSION` | BYTE | Version du micrologiciel. |
| `XXXX_TensionBatterie` / `XXXX_BatteryVoltage` | `XXXX_BATTERY-VOLTAGE` | BYTE | Tension de la batterie. |
| `XXXX_VitesseTransmission` / `XXXX_TransmitRate` | `XXXX_TRANSMIT-RATE` | BYTE | Vitesse de transmission. |
| `XXXX_TypeCapteur` / `XXXX_DeviceType` | `XXXX_DEVICE-TYPE` | BYTE | Type de capteur. |
| `XXXX_Resolution` | `XXXX_RESOLUTION` | BOOL | Résolution. |
| `XXXX_ModeComptage` / `XXXX_CountingMode` | `XXXX_COUNTING-MODE` | BOOL | Mode de comptage. |
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TRANSMIT-INTERVAL` | BYTE | Intervalle de transmission. |
| `XXXX_IndicateurBatterie` / `XXXX_BatteryIndicator` | `XXXX_BATTERY-INDICATOR` | BYTE | Indicateur de batterie. |
| `XXXX_Altitude` | `XXXX_ALTITUDE` | USHORT | Altitude (GNSS). |
| `XXXX_SatelliteNr` | `XXXX_SATELLITE-NR` | BYTE | Nombre de satellites (GNSS). |
| `XXXX_Vpod` | `XXXX_VDOP` | FLOAT | Dilution verticale de la précision (VDOP). |
| `XXXX_Hpod` | `XXXX_HDOP` | FLOAT | Dilution horizontale de la précision (HDOP). |
| `XXXX_Longitude` | `XXXX_LONGITUDE` | DOUBLE | Longitude (GNSS). |
| `XXXX_Latitude` | `XXXX_LATITUDE` | DOUBLE | Latitude (GNSS). |

**DOWNLINK**

Aucune donnée en écriture.

## EVVOS-ONESENSE-P-CURR-GNSS

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_CourantCanalA` / `XXXX_CurrentChannelA` | `XXXX_VALUE-A` | UINT | Courant, canal A. |
| `XXXX_CourantCanalB` / `XXXX_CurrentChannelB` | `XXXX_VALUE-B` | UINT | Courant, canal B. |
| `XXXX_CompteurImpulsions` / `XXXX_PulseCounter` | `XXXX_VALUE-C` | USHORT | Compteur d'impulsions. |
| `XXXX_TempsEtablissement` / `XXXX_SettlingTime` | `XXXX_SETTLING-TIME` | BYTE | Temps d'établissement. |
| `XXXX_VersionFirmware` / `XXXX_FirmwareVersion` | `XXXX_FIRMWARE-VERSION` | BYTE | Version du micrologiciel. |
| `XXXX_TensionBatterie` / `XXXX_BatteryVoltage` | `XXXX_BATTERY-VOLTAGE` | BYTE | Tension de la batterie. |
| `XXXX_VitesseTransmission` / `XXXX_TransmitRate` | `XXXX_TRANSMIT-RATE` | BYTE | Vitesse de transmission. |
| `XXXX_TypeCapteur` / `XXXX_DeviceType` | `XXXX_DEVICE-TYPE` | BYTE | Type de capteur. |
| `XXXX_Resolution` | `XXXX_RESOLUTION` | BOOL | Résolution. |
| `XXXX_ModeComptage` / `XXXX_CountingMode` | `XXXX_COUNTING-MODE` | BOOL | Mode de comptage. |
| `XXXX_IntervalTransmission` / `XXXX_TransmitInterval` | `XXXX_TRANSMIT-INTERVAL` | BYTE | Intervalle de transmission. |
| `XXXX_IndicateurBatterie` / `XXXX_BatteryIndicator` | `XXXX_BATTERY-INDICATOR` | BYTE | Indicateur de batterie. |
| `XXXX_Altitude` | `XXXX_ALTITUDE` | USHORT | Altitude (GNSS). |
| `XXXX_SatelliteNr` | `XXXX_SATELLITE-NR` | BYTE | Nombre de satellites (GNSS). |
| `XXXX_Vpod` | `XXXX_VDOP` | FLOAT | Dilution verticale de la précision (VDOP). |
| `XXXX_Hpod` | `XXXX_HDOP` | FLOAT | Dilution horizontale de la précision (HDOP). |
| `XXXX_Longitude` | `XXXX_LONGITUDE` | DOUBLE | Longitude (GNSS). |
| `XXXX_Latitude` | `XXXX_LATITUDE` | DOUBLE | Latitude (GNSS). |

**DOWNLINK**

Aucune donnée en écriture.
