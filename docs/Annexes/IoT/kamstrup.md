---
module: Données IoT - Kamstrup
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: "Réécriture à partir du décodeur IoT 17.5 : modèles pris en charge, données UPLINK et DOWNLINK"
    version: '17.5'
---

# Kamstrup

Cette page décrit les données créées par DevI/O lorsqu'un compteur ou module Kamstrup est autodécouvert par une interface d'échanges IoT. Le préfixe `XXXX`, le choix du mnémonique français ou anglais et le bloc `DOWNLINK` sont expliqués dans l'[introduction des données IoT](index.md).

Modèles pris en charge : `KAMSTRUP-WM`, `KAMSTRUP-OMS-LW-WM` et `KAMSTRUP-CMI4140`.

## KAMSTRUP-WM

Données créées pour le modèle `KAMSTRUP-WM` (compteur d'eau). Les trames sont chiffrées : la clé AES de 32 caractères hexadécimaux doit être fournie par l'option `-KEY` (voir l'[introduction des données IoT](index.md)) ; sans clé valide, aucune trame n'est décodée.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu. |
| `XXXX_Unites` / `XXXX_Units` | `XXXX_UNITS` | BYTE | Code d'unité transmis dans la trame (0 à 3). Correspondance [à confirmer]. |
| `XXXX_Intervalle transmission` / `XXXX_Transmission interval` | `XXXX_TRANSMISSION-INTERVAL` | BOOL | Indicateur d'intervalle de transmission (bit « log » de la trame). |
| `XXXX_Duree batterie` / `XXXX_Battery lifetime` | `XXXX_BATTERY-LIFETIME` | USHORT | Durée de vie de la batterie. Unité : mois. |
| `XXXX_Temperature ambiante min` / `XXXX_Min ambient temperature` | `XXXX_MIN-A-TEMP` | USHORT | Température ambiante minimale. |
| `XXXX_Temperature ambiante max` / `XXXX_Max ambient temperature` | `XXXX_MAX-A-TEMP` | USHORT | Température ambiante maximale. |
| `XXXX_Temperature eau min` / `XXXX_Min water temperature` | `XXXX_MIN-W-TEMP` | USHORT | Température d'eau minimale. |
| `XXXX_Volume` / `XXXX_Target volume` | `XXXX_TARGET-VOLUME` | DOUBLE | Volume (index cible). |
| `XXXX_Debit min` / `XXXX_Min flow` | `XXXX_MIN-FLOW` | DOUBLE | Débit minimal. |
| `XXXX_Debit max` / `XXXX_Max flow` | `XXXX_MAX-FLOW` | DOUBLE | Débit maximal. |
| `XXXX_Rafale` / `XXXX_Burst` | `XXXX_BURST` | BOOL | Alarme rafale (1 = active). |
| `XXXX_Fuite` / `XXXX_Leak` | `XXXX_LEAK` | BOOL | Alarme fuite (1 = active). |
| `XXXX_Sens inverse` / `XXXX_Reverse` | `XXXX_REVERSE` | BOOL | Alarme écoulement inverse (1 = active). |
| `XXXX_Sec` / `XXXX_Dry` | `XXXX_DRY` | BOOL | Alarme compteur sec (1 = active). |

### DOWNLINK

Aucune donnée en écriture.

## KAMSTRUP-OMS-LW-WM

Données créées pour le modèle `KAMSTRUP-OMS-LW-WM` (compteur d'eau OMS LoRaWAN). La clé de déchiffrement (DEK, 32 caractères hexadécimaux) est fournie par l'option `-KEY`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu. |
| `XXXX_IdCompteur` / `XXXX_MeterID` | `XXXX_METER-ID` | UINT | Identifiant du compteur. |
| `XXXX_IdFabricant` / `XXXX_ManufacturerID` | `XXXX_MANUFACTURER-ID` | USHORT | Identifiant du fabricant. |
| `XXXX_Version` / `XXXX_version` | `XXXX_VERSION` | BYTE | Version. |
| `XXXX_TypeDevice` / `XXXX_DeviceType` | `XXXX_DEVICE-TYPE` | BYTE | Type d'appareil. |
| `XXXX_NumAcces` / `XXXX_AcessNO` | `XXXX_ACESS-NO` | BYTE | Numéro d'accès. |
| `XXXX_Statut` / `XXXX_Status` | `XXXX_STATUS` | BYTE | Statut. |
| `XXXX_VersionCle` / `XXXX_KeyVersion` | `XXXX_KEY-VERSION` | BYTE | Version de la clé. |
| `XXXX_CompteurMessages` / `XXXX_MessageCounter` | `XXXX_MESSAGE-COUNTER` | UINT | Compteur de messages. |
| `XXXX_TypeModuleNumConfig` / `XXXX_ModuleTypeConfigNumber` | `XXXX_MODULE-CONFIG` | UINT | Type de module et numéro de configuration. |
| `XXXX_Volume` | `XXXX_VOLUME` | DOUBLE | Volume. Unité : m³. |
| `XXXX_HeureCompteur` / `XXXX_MeterTime` | `XXXX_METER-TIME` | ULONG | Heure du compteur. |
| `XXXX_Intervalle transmission` / `XXXX_Transmission interval` | `XXXX_TRANSMISSION-INTERVAL` | BOOL | Indicateur d'intervalle de transmission. |
| `XXXX_InfoCompteurEeau` / `XXXX_InfoWaterMeterFull` | `XXXX_INFO-WM-FULL` | USHORT | Informations du compteur d'eau (trame complète). |
| `XXXX_InfoCompteurEauFroide` / `XXXX_InfoColdWaterMeter` | `XXXX_INFO-COLD-WM` | USHORT | Informations du compteur d'eau froide. |
| `XXXX_InfoCompteurEauAgrege` / `XXXX_InfoWaterMeterFullAggregated` | `XXXX_INFO-WM-FULL-AGGRE` | USHORT | Informations agrégées du compteur d'eau. |
| `XXXX_BruitAcoustique` / `XXXX_AcousticNoise` | `XXXX_NOISE` | ULONG | Bruit acoustique. |
| `XXXX_BruitAcoustiqueDernierJ` / `XXXX_AcousticNoiseLastDay` | `XXXX_NOISE-LAST-DAY` | USHORT | Bruit acoustique du dernier jour. |
| `XXXX_DebitVolumiqueMax` / `XXXX_VolumeFlowMaximum` | `XXXX_VOLUME-FLOW-MAX` | DOUBLE | Débit volumique maximal. |
| `XXXX_DebitVolumiqueMin` / `XXXX_VolumeFlowMinimum` | `XXXX_VOLUME-FLOW-MIN` | DOUBLE | Débit volumique minimal. |
| `XXXX_TempMinDebit` / `XXXX_FlowTempMin` | `XXXX_FLOW-TEMP-MIN` | DOUBLE | Température minimale du fluide. |
| `XXXX_TempMaxDebit` / `XXXX_FlowTempMax` | `XXXX_FLOW-TEMP-MAX` | DOUBLE | Température maximale du fluide. |
| `XXXX_Rafale` / `XXXX_Burst` | `XXXX_BURST` | BOOL | Alarme rafale (1 = active). |
| `XXXX_Fuite` / `XXXX_Leak` | `XXXX_LEAK` | BOOL | Alarme fuite (1 = active). |
| `XXXX_Sens inverse` / `XXXX_Reverse` | `XXXX_REVERSE` | BOOL | Alarme écoulement inverse (1 = active). |
| `XXXX_Sec` / `XXXX_Dry` | `XXXX_DRY` | BOOL | Alarme compteur sec (1 = active). |
| `XXXX_Alterer` / `XXXX_Tamper` | `XXXX_TAMPER` | BOOL | Alarme de fraude (1 = active). |
| `XXXX_BatterieFaible` / `XXXX_LowBattery` | `XXXX_LOW-BATTERY` | BOOL | Alarme batterie faible (1 = active). |
| `XXXX_BasseTemperature` / `XXXX_LowTemp` | `XXXX_LOW-TEMP` | BOOL | Alarme température basse (1 = active). |
| `XXXX_HauteTemperature` / `XXXX_HighTemp` | `XXXX_HIGH-TEMP` | BOOL | Alarme température haute (1 = active). |
| `XXXX_FluxAuDessusQ4` / `XXXX_flowAboveQ4` | `XXXX_FLOW-ABOVEQ4` | BOOL | Alarme débit supérieur à Q4 (1 = active). |
| `XXXX_Ultrasonique` / `XXXX_Ultrasonic` | `XXXX_ULTRASONIC` | BOOL | Alarme ultrasons (1 = active). |
| `XXXX_AucuneConsommation` / `XXXX_NoConsumption` | `XXXX_NO-CONSUMPTION` | BOOL | Alarme absence de consommation (1 = active). |
| `XXXX_PanneMaterielle` / `XXXX_HardwareFailure` | `XXXX_HARDWARE-FAILURE` | BOOL | Alarme panne matérielle (1 = active). |
| `XXXX_DureeBatterie` / `XXXX_Batterylifetime` | `XXXX_BATTERY-LIFETIME` | USHORT | Durée de vie de la batterie. Unité : mois. |
| `XXXX_CapaciteBatterie` / `XXXX_BatteryCapacity` | `XXXX_BATTERY-CAPACITY` | USHORT | Capacité de la batterie. |

### DOWNLINK

Aucune donnée en écriture.

## KAMSTRUP-CMI4140

Données créées pour le modèle `KAMSTRUP-CMI4140`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu. |
| `XXXX_Unites` / `XXXX_Units` | `XXXX_UNITS` | BYTE | Code de l'unité d'énergie : 0 Wh, 1 kWh, 2 MWh, 3 GWh, 4 J, 5 kJ, 6 MJ, 7 GJ, 8 Cal, 9 kCal, 10 MCal, 11 GCal. |
| `XXXX_DescriptionUnites` / `XXXX_UnitsDescription` | `XXXX_UNITS-DESCRIPTION` | STRING | Unité d'énergie transmise par le compteur (texte). |
| `XXXX_IdCompteur` / `XXXX_MeterID` | `XXXX_METER-ID` | UINT | Identifiant du compteur. |
| `XXXX_IdCompteur HEX` / `XXXX_MeterID-HEX` | `XXXX_METER-ID-HEX` | STRING | Identifiant du compteur en hexadécimal. |
| `XXXX_HeureCompteur` / `XXXX_MeterTime` | `XXXX_METER-TIME` | ULONG | Heure du compteur. |
| `XXXX_HeureCompteurActuelle` / `XXXX_CurrentMeterTime` | `XXXX_CURRENT-METER-TIME` | ULONG | Heure actuelle du compteur. |
| `XXXX_Energie` / `XXXX_Energy` | `XXXX_ENERGY` | DOUBLE | Énergie. Unité déclarée : `kW/h`. |
| `XXXX_EnergieE8` / `XXXX_EnergyE8` | `XXXX_ENERGY-E8` | DOUBLE | Registre E8. Unité déclarée : `m3*degC`. |
| `XXXX_EnergieE9` / `XXXX_EnergyE9` | `XXXX_ENERGY-E9` | DOUBLE | Registre E9. Unité déclarée : `m3*degC`. |
| `XXXX_EnergieFroid` / `XXXX_CoolingEnergy` | `XXXX_COOLING-ENERGY` | DOUBLE | Énergie froid. Unité déclarée : `kW/h`. |
| `XXXX_EnergieThermique` / `XXXX_HeatEnergy` | `XXXX_HEAT-ENERGY` | DOUBLE | Énergie thermique. Unité déclarée : `kW/h`. |
| `XXXX_TemperatureAller` / `XXXX_ForwardTemperature` | `XXXX_TW-TEMP` | DOUBLE | Température aller. Unité : °C. |
| `XXXX_TemperatureRetour` / `XXXX_ReturnTemperature` | `XXXX_RT-TEMP` | DOUBLE | Température retour. Unité : °C. |
| `XXXX_Debit` / `XXXX_Flow` | `XXXX_FLOW` | DOUBLE | Débit. Unité : m³/h. |
| `XXXX_Puissance` / `XXXX_Power` | `XXXX_POWER` | DOUBLE | Puissance. Unité : W. |
| `XXXX_Volume` | `XXXX_VOLUME` | DOUBLE | Volume. Unité : m³. |
| `XXXX_CodesErreurs` / `XXXX_ErrorFlags` | `XXXX_ERROR-FLAGS` | UINT | Codes d'erreur. |
| `XXXX_CodeErreur1` / `XXXX_ErrorFlag1` | `XXXX_ERROR-FLAG1` | BYTE | Code d'erreur 1. |
| `XXXX_CodeErreur2` / `XXXX_ErrorFlag2` | `XXXX_ERROR-FLAG2` | BYTE | Code d'erreur 2. |
| `XXXX_CodeErreur3` / `XXXX_ErrorFlag3` | `XXXX_ERROR-FLAG3` | BYTE | Code d'erreur 3. |
| `XXXX_CodeErreur4` / `XXXX_ErrorFlag4` | `XXXX_ERROR-FLAG4` | BYTE | Code d'erreur 4. |
| `XXXX_CodeErreur5` / `XXXX_ErrorFlag5` | `XXXX_ERROR-FLAG5` | BYTE | Code d'erreur 5. |
| `XXXX_CodeErreur6` / `XXXX_ErrorFlag6` | `XXXX_ERROR-FLAG6` | BYTE | Code d'erreur 6. |
| `XXXX_CodeErreur7` / `XXXX_ErrorFlag7` | `XXXX_ERROR-FLAG7` | BYTE | Code d'erreur 7. |
| `XXXX_CodeErreur8` / `XXXX_ErrorFlag8` | `XXXX_ERROR-FLAG8` | BYTE | Code d'erreur 8. |

### DOWNLINK

Aucune donnée en écriture.
