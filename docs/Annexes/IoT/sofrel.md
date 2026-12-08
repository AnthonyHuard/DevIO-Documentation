---
module: Données IoT - SOFREL
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: "Réécriture à partir du décodeur IoT 17.5 : modèles pris en charge, données UPLINK et DOWNLINK"
    version: '17.5'
---

# SOFREL

Cette page décrit les données créées par DevI/O lorsqu'une sonde SOFREL est autodécouverte par une interface d'échanges IoT. Le préfixe `XXXX`, le choix du mnémonique français ou anglais et le bloc `DOWNLINK` sont expliqués dans l'[introduction des données IoT](index.md).

Modèles pris en charge : `SOFREL-TEMP`, `SOFREL-TEMP-S`, `SOFREL-TEMP-HR`, `SOFREL-TEMP-HR-S`, `SOFREL-TEMP-HR-CO2` et `SOFREL-TEMP-HR-CO2-S`.

**Remarque** : les commandes écrites dans le bloc `DOWNLINK` sont regroupées dans une même trame descendante, prise en compte par la sonde lors de sa prochaine communication.

## SOFREL-TEMP et SOFREL-TEMP-S

Les modèles `SOFREL-TEMP` et `SOFREL-TEMP-S` créent les mêmes données, à l'exception de `XXXX_HASH-ALARM`, créée pour le modèle `SOFREL-TEMP-S` uniquement. Pour le modèle `SOFREL-TEMP-S`, chaque trame est authentifiée avec la clé `-KEY` (voir l'[introduction des données IoT](index.md)).

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu : 1 (0x01) trame de vie, 16 (0x10) alarme, 32 (0x20) données, 48 (0x30) configuration. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. |
| `XXXX_VersionMajeureSoftware` / `XXXX_MajorSoftwareVersion` | `XXXX_MAJOR-SOFTWARE-VERSION` | BYTE | Version logicielle : numéro majeur. |
| `XXXX_VersionMineureSoftware` / `XXXX_MinorSoftwareVersion` | `XXXX_MINOR-SOFTWARE-VERSION` | BYTE | Version logicielle : numéro mineur. |
| `XXXX_RevisionVersionSoftware` / `XXXX_RevisionSoftwareVersion` | `XXXX_REVISION-SOFTWARE-VERSION` | BYTE | Version logicielle : révision. |
| `XXXX_VersionMajeureSBSFU` / `XXXX_MajorSBSFUVersion` | `XXXX_MAJOR-SBSFU-VERSION` | BYTE | Version SBSFU : numéro majeur. |
| `XXXX_VersionMineureSBSFU` / `XXXX_MinorSBSFUVersion` | `XXXX_MINOR-SBSFU-VERSION` | BYTE | Version SBSFU : numéro mineur. |
| `XXXX_RevisionVersionSBSFU` / `XXXX_RevisionSBSFUVersion` | `XXXX_REVISION-SBSFU-VERSION` | BYTE | Version SBSFU : révision. |
| `XXXX_VersionMajeureStackBluetooth` / `XXXX_BluetoothStackMajorVersion` | `XXXX_MAJOR-STACK-BLUETOOTH-VERSION` | BYTE | Version de la pile Bluetooth : numéro majeur. |
| `XXXX_VersionMineureStackBluetooth` / `XXXX_BluetoothStackMinorVersion` | `XXXX_MINOR-STACK-BLUETOOTH-VERSION` | BYTE | Version de la pile Bluetooth : numéro mineur. |
| `XXXX_RevisionVersionStackBluetooth` / `XXXX_BluetoothStackRevisionVersion` | `XXXX_REVISION-STACK-BLUETOOTH-VERSION` | BYTE | Version de la pile Bluetooth : révision. |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BATTERY-LEVEL` | BYTE | Niveau de la batterie (trame de vie). |
| `XXXX_ErrorRAM` / `XXXX_RAMError` | `XXXX_RAM-ERROR` | BOOL | Autotest : erreur RAM. |
| `XXXX_ErrorBatterie` / `XXXX_BatteryError` | `XXXX_BATTERY-ERROR` | BOOL | Autotest : erreur batterie. |
| `XXXX_ErreurCommBluetooth` / `XXXX_BluetoothCommError` | `XXXX_BLUETOOTH-COMM-ERROR` | BOOL | Autotest : erreur de communication Bluetooth. |
| `XXXX_ErreurCommLoRaWAN` / `XXXX_LoRaWANCommError` | `XXXX_LORAWAN-COMM-ERROR` | BOOL | Autotest : erreur de communication LoRaWAN. |
| `XXXX_Temp_ErreurCapteur` / `XXXX_Temp_SensorError` | `XXXX_TEMP-SENSOR-ERROR` | BOOL | Autotest : erreur du capteur de température. |
| `XXXX_ErreurAccelerometre` / `XXXX_AccelerometerError` | `XXXX_ACCELEROMETER-ERROR` | BOOL | Autotest : erreur de l'accéléromètre. |
| `XXXX_ErrorWatchdog` / `XXXX_WatchdogError` | `XXXX_WATCHDOG-ERROR` | BOOL | Autotest : erreur watchdog. |
| `XXXX_ErreurMemoireFlashExterne` / `XXXX_ExternalFlashMemoryError` | `XXXX_EX-FLASH-MEMORY-ERROR` | BOOL | Autotest : erreur de la mémoire flash externe. |
| `XXXX_ErreurMemoireFlashInterne` / `XXXX_InternalFlashMemoryError` | `XXXX_IN-FLASH-MEMORY-ERROR` | BOOL | Autotest : erreur de la mémoire flash interne. |
| `XXXX_ModeVeille` / `XXXX_SleepMode` | `XXXX_SLEEP-MODE` | BOOL | Mise en veille. |
| `XXXX_Temp_Reference` | `XXXX_TEMP-REFERENCE` | DOUBLE | Température de référence. |
| `XXXX_VersionProtocoleTrame` / `XXXX_FrameProtocolVersion` | `XXXX_FRAME-PROTOCOL-VERSION` | DOUBLE | Version du protocole des trames LoRaWAN. |
| `XXXX_BatterieFaible` / `XXXX_LowBattery` | `XXXX_LOW-BATTERY` | BOOL | Alarme batterie faible. |
| `XXXX_Temp_SeuilHaut` / `XXXX_Temp_HighThreshold` | `XXXX_TEMP-HIGHTHRESHOLD` | BOOL | Alarme de seuil haut de température. |
| `XXXX_Temp_SeuilBas` / `XXXX_Temp_LowThreshold` | `XXXX_TEMP-LOWTHRESHOLD` | BOOL | Alarme de seuil bas de température. |
| `XXXX_MOT_Detection` | `XXXX_MOTION-DETECTION` | BOOL | Alarme de détection de mouvement (accéléromètre). |
| `XXXX_SeuilAlarmBatterie` / `XXXX_BatteryThreshold` | `XXXX_BATTERY-THRESHOLD` | BYTE | Configuration : seuil d'alarme batterie faible. |
| `XXXX_Temp_ValeurSeuilBas` / `XXXX_Temp_LowThresholdValue` | `XXXX_TEMP-LOWTHRESHOLD-VALUE` | DOUBLE | Configuration : valeur du seuil bas de température. |
| `XXXX_Temp_ValeurSeuilHaut` / `XXXX_Temp_HighThresholdValue` | `XXXX_TEMP-HIGHTHRESHOLD-VALUE` | DOUBLE | Configuration : valeur du seuil haut de température. |
| `XXXX_Temp_Hysteresis` | `XXXX_TEMP-HYSTERESIS` | FLOAT | Configuration : hystérésis de température. |
| `XXXX_Temp_Activation` / `XXXX_Temp_Enabling` | `XXXX_TEMP-ENABLE` | BOOL | Configuration : mesure de température activée. |
| `XXXX_Temp_ActivationAlarme` / `XXXX_Temp_EnablingAlarm` | `XXXX_TEMP-ENABLE-ALARM` | BOOL | Configuration : alarmes de température activées. |
| `XXXX_MOT_Activation` / `XXXX_MOT_Enabling` | `XXXX_MOTION-ENABLE` | BOOL | Configuration : détection de mouvement activée. |
| `XXXX_MOT_ActivationAlarme` / `XXXX_MOT_EnablingAlarm` | `XXXX_MOTION-ENABLE-ALARM` | BOOL | Configuration : alarme de détection de mouvement activée. |
| `XXXX_VersionMajeureHardware` / `XXXX_MajorHardwareVersion` | `XXXX_MAJOR-HARDWARE-VERSION` | BYTE | Version matérielle : numéro majeur. |
| `XXXX_VersionMineureHardware` / `XXXX_MinorHardwareVersion` | `XXXX_MINOR-HARDWARE-VERSION` | BYTE | Version matérielle : numéro mineur. |
| `XXXX_RevisionVersionHardware` / `XXXX_RevisionHardwareVersion` | `XXXX_REVISION-HARDWARE-VERSION` | BYTE | Version matérielle : révision. |
| `XXXX_VersionProtocoleBluetooth` / `XXXX_BluetoothProtocolVersion` | `XXXX_BLUETOOTH-PROTOCOL-VERSION` | DOUBLE | Version du protocole Bluetooth. |
| `XXXX_PeriodeMesure` / `XXXX_MeasurePeriod` | `XXXX_MEASURE-PERIOD` | BYTE | Configuration : période de mesure. |
| `XXXX_AquittementAlarmes` / `XXXX_AlarmsAcknowlegment` | `XXXX_ALARMS-ACKNOWLEDGMENT` | BOOL | Configuration : acquittement des alarmes activé. |
| `XXXX_ActivationChangementHeure` / `XXXX_EnablingTimeChange` | `XXXX_ENABLE-TIME-CHANGE` | BOOL | Configuration : changement d'heure été/hiver activé. |
| `XXXX_HeureDefaut` / `XXXX_DefaultTime` | `XXXX_DEFAULT-TIME` | BOOL | Configuration : heure par défaut (changement d'heure). |
| `XXXX_LoraAppnonce` | `XXXX_LORA-APPNONCE` | BOOL | Configuration : AppNonce LoRa. |
| `XXXX_PeriodeCommunication` / `XXXX_CommunicationPeriod` | `XXXX_COMMUNICATION-PERIOD` | USHORT | Configuration : période de communication. |
| `XXXX_FrequenceAppairage` / `XXXX_PairingFrequency` | `XXXX_PAIRING-FREQUENCY` | UINT | Configuration : fréquence d'appairage. |
| `XXXX_FacteurPonderation` / `XXXX_WeghthingFactor` | `XXXX_WEIGHTHING-FACTOR` | USHORT | Configuration : facteur de pondération. |
| `XXXX_AlarmeHash` / `XXXX_HashAlarm` | `XXXX_HASH-ALARM` | BOOL | Modèle `SOFREL-TEMP-S` uniquement. Alarme de hachage : passe à 1 lorsque la clé `-KEY` est invalide ou que le hachage de la trame ne correspond pas ; la trame n'est alors pas décodée. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CMD Obtenir AquittementAlarms` / `XXXX_CMD Get AlarmsAcknowlegment` | `XXXX_CMD-GET-ALARMS-ACKNOWLEDGMENT` | BOOL | Demande de remontée de la configuration d'acquittement des alarmes. |
| `XXXX_CMD Obtenir PeriodeCommunication` / `XXXX_CMD Get CommunicationPeriod` | `XXXX_CMD-GET-COMMUNICATION-PERIOD` | BOOL | Demande de remontée de la période de communication. |
| `XXXX_CMD Obtenir ParametresLorawan` / `XXXX_CMD Get LorawanParameters` | `XXXX_CMD-GET-LORAWAN-PARAMETERS` | BOOL | Demande de remontée des paramètres LoRaWAN. |
| `XXXX_CMD Obtenir LoraAppnonce` / `XXXX_CMD Get LoraAppnonce` | `XXXX_CMD-GET-LORA-APPNONCE` | BOOL | Demande de remontée de l'AppNonce LoRa. |
| `XXXX_CMD Obtenir ConfigurationBatterie` / `XXXX_CMD Get BatteryConfiguration` | `XXXX_CMD-GET-BAT-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la batterie. |
| `XXXX_CMD Obtenir ConfigurationTemp` / `XXXX_CMD Get TempConfiguration` | `XXXX_CMD-GET-TEMP-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la mesure de température. |
| `XXXX_CMD Obtenir ConfigurationMouvement` / `XXXX_CMD Get MotionConfiguration` | `XXXX_CMD-GET-MOTION-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la détection de mouvement. |
| `XXXX_CMD Obtenir PeriodeMesure` / `XXXX_CMD Get MeasurePeriod` | `XXXX_CMD-GET-MEASURE-PERIOD` | BOOL | Demande de remontée de la période de mesure. |
| `XXXX_CMD Obtenir VersionSoftware` / `XXXX_CMD Get SoftwareVersion` | `XXXX_CMD-GET-SOFTWARE-VERSION` | BOOL | Demande de remontée de la version logicielle. |
| `XXXX_CMD Obtenir VersionSBSFU` / `XXXX_CMD Get SBSFUVersion` | `XXXX_CMD-GET-SBSFU-VERSION` | BOOL | Demande de remontée de la version SBSFU. |
| `XXXX_CMD Obtenir VesrionStackBluetooth` / `XXXX_CMD Get StackBluetoothVersion` | `XXXX_CMD-GET-STACK-BLEU-VERSION` | BOOL | Demande de remontée de la version de la pile Bluetooth. |
| `XXXX_CMD Obtenir VersionProtocoleTrame` / `XXXX_CMD Get FrameProtocolVersion` | `XXXX_CMD-GET-FRAME-PROTOCOL-VERSION` | BOOL | Demande de remontée de la version du protocole des trames. |
| `XXXX_CMD Obtenir VersionProtocoleBluetooth` / `XXXX_CMD Get BluetoothProtocolVersion` | `XXXX_CMD-GET-BLEU-PROTOCOL-VERSION` | BOOL | Demande de remontée de la version du protocole Bluetooth. |
| `XXXX_CMD Obtenir VersionHardware` / `XXXX_CMD Get HardwareVersion` | `XXXX_CMD-GET-HARDWARE-VERSION` | BOOL | Demande de remontée de la version matérielle. |
| `XXXX_PARAM MOT_Activation` / `XXXX_PARAM MOT_Enabling` | `XXXX_CONF-MOT-ENABLE` | BOOL | Activation de la détection de mouvement. |
| `XXXX_CMD Obtenir ChangementHeure` / `XXXX_CMD Get TimeChange` | `XXXX_CMD-GET-TIME_CHANGE` | BOOL | Demande de remontée du calendrier (changement d'heure). |
| `XXXX_PARAM Temp_ValeurSeuilBas` / `XXXX_PARAM Temp_LowThresholdValue` | `XXXX_CONF-TEMP-LOWTHRESHOLD-VALUE` | DOUBLE | Seuil bas d'alarme de température. |
| `XXXX_PARAM Temp_ValeurSeuilHaut` / `XXXX_PARAM Temp_HighThresholdValue` | `XXXX_CONF-TEMP-HIGHTHRESHOLD-VALUE` | DOUBLE | Seuil haut d'alarme de température. |
| `XXXX_PARAM Temp_Hysteresis` | `XXXX_CONF-TEMP-HYSTERESIS` | FLOAT | Hystérésis de température. |
| `XXXX_PARAM Temp_PeriodeMesure` / `XXXX_PARAM Temp_MeasurePeriod` | `XXXX_CONF-TEMP-MEASURE-PERIOD` | USHORT | Période de mesure de la température. |
| `XXXX_PARAM Temp_Activation` / `XXXX_PARAM Temp_Enabling` | `XXXX_CONF-TEMP-ENABLE` | BOOL | Activation de la mesure de température. |
| `XXXX_PARAM Temp_ActivationAlarme` / `XXXX_PARAM Temp_EnablingAlarm` | `XXXX_CONF-TEMP-ENABLE-ALARM` | BOOL | Activation des alarmes de température. |
| `XXXX_PARAM PeriodMessage H` / `XXXX_PARAM MessagePeriod H` | `XXXX_CONF-MESSAGE-PERIOD-H` | BYTE | Période d'envoi des messages LoRaWAN (H). |
| `XXXX_PARAM PeriodMessage M` / `XXXX_PARAM MessagePeriod M` | `XXXX_CONF-MESSAGE-PERIOD-M` | USHORT | Période d'envoi des messages LoRaWAN (M). |
| `XXXX_PARAM PeriodMessage M_4` / `XXXX_PARAM MessagePeriod M_4` | `XXXX_CONF-MESSAGE-PERIOD-M-4` | USHORT | Période d'envoi des messages LoRaWAN (M_4). |
| `XXXX_PARAM AquittementAlarmes` / `XXXX_PARAM AlarmsAcknowlegment` | `XXXX_CONF-ALARMS-ACKNOWLEDGMENT` | BOOL | Activation de l'acquittement des alarmes. |
| `XXXX_PARAM FrequenceAppairage` / `XXXX_PARAM PairingFrequency` | `XXXX_CONF-PAIRING-FREQUENCY` | UINT | Fréquence d'appairage. |
| `XXXX_PARAM FacteurPonderation` / `XXXX_PARAM WeghthingFactor` | `XXXX_CONF-WEIGHTHING-FACTOR` | USHORT | Facteur de pondération. |
| `XXXX_PARAM ActivationMesure` / `XXXX_PARAM MeasurementActivation` | `XXXX_CONF-ENABLE-MEASUREMENT` | BOOL | Activation de la prise de mesure. |
| `XXXX_PARAM PeriodeMesure` / `XXXX_PARAM MeasurePeriod` | `XXXX_CONF-MEASURE-PERIOD` | USHORT | Période de mesure. |
| `XXXX_PARAM SeuilAlarmBatterie` / `XXXX_PARAM BatteryThreshold` | `XXXX_CONF-BATTERY-THRESHOLD` | BYTE | Seuil d'alarme batterie faible. |
| `XXXX_PARAM ActivationChangementHeure` / `XXXX_PARAM EnablingTimeChange` | `XXXX_CONF-ENABLE-TIME-CHANGE` | BOOL | Activation du changement d'heure été/hiver. |
| `XXXX_PARAM HeureDefaut` / `XXXX_PARAM DefaultTime` | `XXXX_CONF-DEFAULT-TIME` | BOOL | Heure par défaut (changement d'heure). |

## SOFREL-TEMP-HR et SOFREL-TEMP-HR-S

Les modèles `SOFREL-TEMP-HR` et `SOFREL-TEMP-HR-S` créent les mêmes données, à l'exception de `XXXX_HASH-ALARM`, créée pour le modèle `SOFREL-TEMP-HR-S` uniquement. Pour le modèle `SOFREL-TEMP-HR-S`, chaque trame est authentifiée avec la clé `-KEY` (voir l'[introduction des données IoT](index.md)).

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu : 1 (0x01) trame de vie, 16 (0x10) alarme, 32 (0x20) données, 48 (0x30) configuration. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. |
| `XXXX_VersionMajeureSoftware` / `XXXX_MajorSoftwareVersion` | `XXXX_MAJOR-SOFTWARE-VERSION` | BYTE | Version logicielle : numéro majeur. |
| `XXXX_VersionMineureSoftware` / `XXXX_MinorSoftwareVersion` | `XXXX_MINOR-SOFTWARE-VERSION` | BYTE | Version logicielle : numéro mineur. |
| `XXXX_RevisionVersionSoftware` / `XXXX_RevisionSoftwareVersion` | `XXXX_REVISION-SOFTWARE-VERSION` | BYTE | Version logicielle : révision. |
| `XXXX_VersionMajeureSBSFU` / `XXXX_MajorSBSFUVersion` | `XXXX_MAJOR-SBSFU-VERSION` | BYTE | Version SBSFU : numéro majeur. |
| `XXXX_VersionMineureSBSFU` / `XXXX_MinorSBSFUVersion` | `XXXX_MINOR-SBSFU-VERSION` | BYTE | Version SBSFU : numéro mineur. |
| `XXXX_RevisionVersionSBSFU` / `XXXX_RevisionSBSFUVersion` | `XXXX_REVISION-SBSFU-VERSION` | BYTE | Version SBSFU : révision. |
| `XXXX_VersionMajeureStackBluetooth` / `XXXX_BluetoothStackMajorVersion` | `XXXX_MAJOR-STACK-BLUETOOTH-VERSION` | BYTE | Version de la pile Bluetooth : numéro majeur. |
| `XXXX_VersionMineureStackBluetooth` / `XXXX_BluetoothStackMinorVersion` | `XXXX_MINOR-STACK-BLUETOOTH-VERSION` | BYTE | Version de la pile Bluetooth : numéro mineur. |
| `XXXX_RevisionVersionStackBluetooth` / `XXXX_BluetoothStackRevisionVersion` | `XXXX_REVISION-STACK-BLUETOOTH-VERSION` | BYTE | Version de la pile Bluetooth : révision. |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BATTERY-LEVEL` | BYTE | Niveau de la batterie (trame de vie). |
| `XXXX_ErrorRAM` / `XXXX_RAMError` | `XXXX_RAM-ERROR` | BOOL | Autotest : erreur RAM. |
| `XXXX_ErrorBatterie` / `XXXX_BatteryError` | `XXXX_BATTERY-ERROR` | BOOL | Autotest : erreur batterie. |
| `XXXX_ErreurCommBluetooth` / `XXXX_BluetoothCommError` | `XXXX_BLUETOOTH-COMM-ERROR` | BOOL | Autotest : erreur de communication Bluetooth. |
| `XXXX_ErreurCommLoRaWAN` / `XXXX_LoRaWANCommError` | `XXXX_LORAWAN-COMM-ERROR` | BOOL | Autotest : erreur de communication LoRaWAN. |
| `XXXX_Temp_ErreurCapteur` / `XXXX_Temp_SensorError` | `XXXX_TEMP-SENSOR-ERROR` | BOOL | Autotest : erreur du capteur de température. |
| `XXXX_ErreurAccelerometre` / `XXXX_AccelerometerError` | `XXXX_ACCELEROMETER-ERROR` | BOOL | Autotest : erreur de l'accéléromètre. |
| `XXXX_ErrorWatchdog` / `XXXX_WatchdogError` | `XXXX_WATCHDOG-ERROR` | BOOL | Autotest : erreur watchdog. |
| `XXXX_ErreurMemoireFlashExterne` / `XXXX_ExternalFlashMemoryError` | `XXXX_EX-FLASH-MEMORY-ERROR` | BOOL | Autotest : erreur de la mémoire flash externe. |
| `XXXX_ErreurMemoireFlashInterne` / `XXXX_InternalFlashMemoryError` | `XXXX_IN-FLASH-MEMORY-ERROR` | BOOL | Autotest : erreur de la mémoire flash interne. |
| `XXXX_ModeVeille` / `XXXX_SleepMode` | `XXXX_SLEEP-MODE` | BOOL | Mise en veille. |
| `XXXX_Temp_Reference` | `XXXX_TEMP-REFERENCE` | DOUBLE | Température de référence. |
| `XXXX_VersionProtocoleTrame` / `XXXX_FrameProtocolVersion` | `XXXX_FRAME-PROTOCOL-VERSION` | DOUBLE | Version du protocole des trames LoRaWAN. |
| `XXXX_BatterieFaible` / `XXXX_LowBattery` | `XXXX_LOW-BATTERY` | BOOL | Alarme batterie faible. |
| `XXXX_Temp_SeuilHaut` / `XXXX_Temp_HighThreshold` | `XXXX_TEMP-HIGHTHRESHOLD` | BOOL | Alarme de seuil haut de température. |
| `XXXX_Temp_SeuilBas` / `XXXX_Temp_LowThreshold` | `XXXX_TEMP-LOWTHRESHOLD` | BOOL | Alarme de seuil bas de température. |
| `XXXX_MOT_Detection` | `XXXX_MOTION-DETECTION` | BOOL | Alarme de détection de mouvement (accéléromètre). |
| `XXXX_SeuilAlarmBatterie` / `XXXX_BatteryThreshold` | `XXXX_BATTERY-THRESHOLD` | BYTE | Configuration : seuil d'alarme batterie faible. |
| `XXXX_Temp_ValeurSeuilBas` / `XXXX_Temp_LowThresholdValue` | `XXXX_TEMP-LOWTHRESHOLD-VALUE` | DOUBLE | Configuration : valeur du seuil bas de température. |
| `XXXX_Temp_ValeurSeuilHaut` / `XXXX_Temp_HighThresholdValue` | `XXXX_TEMP-HIGHTHRESHOLD-VALUE` | DOUBLE | Configuration : valeur du seuil haut de température. |
| `XXXX_Temp_Hysteresis` | `XXXX_TEMP-HYSTERESIS` | FLOAT | Configuration : hystérésis de température. |
| `XXXX_Temp_Activation` / `XXXX_Temp_Enabling` | `XXXX_TEMP-ENABLE` | BOOL | Configuration : mesure de température activée. |
| `XXXX_Temp_ActivationAlarme` / `XXXX_Temp_EnablingAlarm` | `XXXX_TEMP-ENABLE-ALARM` | BOOL | Configuration : alarmes de température activées. |
| `XXXX_MOT_Activation` / `XXXX_MOT_Enabling` | `XXXX_MOTION-ENABLE` | BOOL | Configuration : détection de mouvement activée. |
| `XXXX_MOT_ActivationAlarme` / `XXXX_MOT_EnablingAlarm` | `XXXX_MOTION-ENABLE-ALARM` | BOOL | Configuration : alarme de détection de mouvement activée. |
| `XXXX_VersionMajeureHardware` / `XXXX_MajorHardwareVersion` | `XXXX_MAJOR-HARDWARE-VERSION` | BYTE | Version matérielle : numéro majeur. |
| `XXXX_VersionMineureHardware` / `XXXX_MinorHardwareVersion` | `XXXX_MINOR-HARDWARE-VERSION` | BYTE | Version matérielle : numéro mineur. |
| `XXXX_RevisionVersionHardware` / `XXXX_RevisionHardwareVersion` | `XXXX_REVISION-HARDWARE-VERSION` | BYTE | Version matérielle : révision. |
| `XXXX_VersionProtocoleBluetooth` / `XXXX_BluetoothProtocolVersion` | `XXXX_BLUETOOTH-PROTOCOL-VERSION` | DOUBLE | Version du protocole Bluetooth. |
| `XXXX_PeriodeMesure` / `XXXX_MeasurePeriod` | `XXXX_MEASURE-PERIOD` | BYTE | Configuration : période de mesure. |
| `XXXX_AquittementAlarmes` / `XXXX_AlarmsAcknowlegment` | `XXXX_ALARMS-ACKNOWLEDGMENT` | BOOL | Configuration : acquittement des alarmes activé. |
| `XXXX_ActivationChangementHeure` / `XXXX_EnablingTimeChange` | `XXXX_ENABLE-TIME-CHANGE` | BOOL | Configuration : changement d'heure été/hiver activé. |
| `XXXX_HeureDefaut` / `XXXX_DefaultTime` | `XXXX_DEFAULT-TIME` | BOOL | Configuration : heure par défaut (changement d'heure). |
| `XXXX_LoraAppnonce` | `XXXX_LORA-APPNONCE` | BOOL | Configuration : AppNonce LoRa. |
| `XXXX_PeriodeCommunication` / `XXXX_CommunicationPeriod` | `XXXX_COMMUNICATION-PERIOD` | USHORT | Configuration : période de communication. |
| `XXXX_FrequenceAppairage` / `XXXX_PairingFrequency` | `XXXX_PAIRING-FREQUENCY` | UINT | Configuration : fréquence d'appairage. |
| `XXXX_FacteurPonderation` / `XXXX_WeghthingFactor` | `XXXX_WEIGHTHING-FACTOR` | USHORT | Configuration : facteur de pondération. |
| `XXXX_AlarmeHash` / `XXXX_HashAlarm` | `XXXX_HASH-ALARM` | BOOL | Modèle `SOFREL-TEMP-HR-S` uniquement. Alarme de hachage : passe à 1 lorsque la clé `-KEY` est invalide ou que le hachage de la trame ne correspond pas ; la trame n'est alors pas décodée. |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HUM` | USHORT | Humidité. |
| `XXXX_HR_ErreurCapteur` / `XXXX_HR_SensorError` | `XXXX_HR-SENSOR-ERROR` | BOOL | Autotest : erreur du capteur d'humidité. |
| `XXXX_HR_SeuilHaut` / `XXXX_HR_HighThreshold` | `XXXX_HR-HIGHTHRESHOLD` | BOOL | Alarme de seuil haut d'humidité. |
| `XXXX_HR_SeuilBas` / `XXXX_HR_LowThreshold` | `XXXX_HR-LOWTHRESHOLD` | BOOL | Alarme de seuil bas d'humidité. |
| `XXXX_HR_ValeurSeuilBas` / `XXXX_HR_LowThresholdValue` | `XXXX_HR-LOWTHRESHOLD-VALUE` | USHORT | Configuration : valeur du seuil bas d'humidité. |
| `XXXX_HR_ValeurSeuilHaut` / `XXXX_HR_HighThresholdValue` | `XXXX_HR-HIGHTHRESHOLD-VALUE` | USHORT | Configuration : valeur du seuil haut d'humidité. |
| `XXXX_HR_Hysteresis` | `XXXX_HR-HYSTERESIS` | USHORT | Configuration : hystérésis d'humidité. |
| `XXXX_HR_Activation` / `XXXX_HR_Enabling` | `XXXX_HR-ENABLE` | BOOL | Configuration : mesure d'humidité activée. |
| `XXXX_HR_ActivationAlarme` / `XXXX_HR_EnablingAlarm` | `XXXX_HR-ENABLE-ALARM` | BOOL | Configuration : alarmes d'humidité activées. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CMD Obtenir AquittementAlarms` / `XXXX_CMD Get AlarmsAcknowlegment` | `XXXX_CMD-GET-ALARMS-ACKNOWLEDGMENT` | BOOL | Demande de remontée de la configuration d'acquittement des alarmes. |
| `XXXX_CMD Obtenir PeriodeCommunication` / `XXXX_CMD Get CommunicationPeriod` | `XXXX_CMD-GET-COMMUNICATION-PERIOD` | BOOL | Demande de remontée de la période de communication. |
| `XXXX_CMD Obtenir ParametresLorawan` / `XXXX_CMD Get LorawanParameters` | `XXXX_CMD-GET-LORAWAN-PARAMETERS` | BOOL | Demande de remontée des paramètres LoRaWAN. |
| `XXXX_CMD Obtenir LoraAppnonce` / `XXXX_CMD Get LoraAppnonce` | `XXXX_CMD-GET-LORA-APPNONCE` | BOOL | Demande de remontée de l'AppNonce LoRa. |
| `XXXX_CMD Obtenir ConfigurationBatterie` / `XXXX_CMD Get BatteryConfiguration` | `XXXX_CMD-GET-BAT-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la batterie. |
| `XXXX_CMD Obtenir ConfigurationTemp` / `XXXX_CMD Get TempConfiguration` | `XXXX_CMD-GET-TEMP-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la mesure de température. |
| `XXXX_CMD Obtenir ConfigurationMouvement` / `XXXX_CMD Get MotionConfiguration` | `XXXX_CMD-GET-MOTION-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la détection de mouvement. |
| `XXXX_CMD Obtenir PeriodeMesure` / `XXXX_CMD Get MeasurePeriod` | `XXXX_CMD-GET-MEASURE-PERIOD` | BOOL | Demande de remontée de la période de mesure. |
| `XXXX_CMD Obtenir VersionSoftware` / `XXXX_CMD Get SoftwareVersion` | `XXXX_CMD-GET-SOFTWARE-VERSION` | BOOL | Demande de remontée de la version logicielle. |
| `XXXX_CMD Obtenir VersionSBSFU` / `XXXX_CMD Get SBSFUVersion` | `XXXX_CMD-GET-SBSFU-VERSION` | BOOL | Demande de remontée de la version SBSFU. |
| `XXXX_CMD Obtenir VesrionStackBluetooth` / `XXXX_CMD Get StackBluetoothVersion` | `XXXX_CMD-GET-STACK-BLEU-VERSION` | BOOL | Demande de remontée de la version de la pile Bluetooth. |
| `XXXX_CMD Obtenir VersionProtocoleTrame` / `XXXX_CMD Get FrameProtocolVersion` | `XXXX_CMD-GET-FRAME-PROTOCOL-VERSION` | BOOL | Demande de remontée de la version du protocole des trames. |
| `XXXX_CMD Obtenir VersionProtocoleBluetooth` / `XXXX_CMD Get BluetoothProtocolVersion` | `XXXX_CMD-GET-BLEU-PROTOCOL-VERSION` | BOOL | Demande de remontée de la version du protocole Bluetooth. |
| `XXXX_CMD Obtenir VersionHardware` / `XXXX_CMD Get HardwareVersion` | `XXXX_CMD-GET-HARDWARE-VERSION` | BOOL | Demande de remontée de la version matérielle. |
| `XXXX_PARAM MOT_Activation` / `XXXX_PARAM MOT_Enabling` | `XXXX_CONF-MOT-ENABLE` | BOOL | Activation de la détection de mouvement. |
| `XXXX_CMD Obtenir ChangementHeure` / `XXXX_CMD Get TimeChange` | `XXXX_CMD-GET-TIME_CHANGE` | BOOL | Demande de remontée du calendrier (changement d'heure). |
| `XXXX_PARAM Temp_ValeurSeuilBas` / `XXXX_PARAM Temp_LowThresholdValue` | `XXXX_CONF-TEMP-LOWTHRESHOLD-VALUE` | DOUBLE | Seuil bas d'alarme de température. |
| `XXXX_PARAM Temp_ValeurSeuilHaut` / `XXXX_PARAM Temp_HighThresholdValue` | `XXXX_CONF-TEMP-HIGHTHRESHOLD-VALUE` | DOUBLE | Seuil haut d'alarme de température. |
| `XXXX_PARAM Temp_Hysteresis` | `XXXX_CONF-TEMP-HYSTERESIS` | FLOAT | Hystérésis de température. |
| `XXXX_PARAM Temp_PeriodeMesure` / `XXXX_PARAM Temp_MeasurePeriod` | `XXXX_CONF-TEMP-MEASURE-PERIOD` | USHORT | Période de mesure de la température. |
| `XXXX_PARAM Temp_Activation` / `XXXX_PARAM Temp_Enabling` | `XXXX_CONF-TEMP-ENABLE` | BOOL | Activation de la mesure de température. |
| `XXXX_PARAM Temp_ActivationAlarme` / `XXXX_PARAM Temp_EnablingAlarm` | `XXXX_CONF-TEMP-ENABLE-ALARM` | BOOL | Activation des alarmes de température. |
| `XXXX_PARAM PeriodMessage H` / `XXXX_PARAM MessagePeriod H` | `XXXX_CONF-MESSAGE-PERIOD-H` | BYTE | Période d'envoi des messages LoRaWAN (H). |
| `XXXX_PARAM PeriodMessage M` / `XXXX_PARAM MessagePeriod M` | `XXXX_CONF-MESSAGE-PERIOD-M` | USHORT | Période d'envoi des messages LoRaWAN (M). |
| `XXXX_PARAM PeriodMessage M_4` / `XXXX_PARAM MessagePeriod M_4` | `XXXX_CONF-MESSAGE-PERIOD-M-4` | USHORT | Période d'envoi des messages LoRaWAN (M_4). |
| `XXXX_PARAM AquittementAlarmes` / `XXXX_PARAM AlarmsAcknowlegment` | `XXXX_CONF-ALARMS-ACKNOWLEDGMENT` | BOOL | Activation de l'acquittement des alarmes. |
| `XXXX_PARAM FrequenceAppairage` / `XXXX_PARAM PairingFrequency` | `XXXX_CONF-PAIRING-FREQUENCY` | UINT | Fréquence d'appairage. |
| `XXXX_PARAM FacteurPonderation` / `XXXX_PARAM WeghthingFactor` | `XXXX_CONF-WEIGHTHING-FACTOR` | USHORT | Facteur de pondération. |
| `XXXX_PARAM ActivationMesure` / `XXXX_PARAM MeasurementActivation` | `XXXX_CONF-ENABLE-MEASUREMENT` | BOOL | Activation de la prise de mesure. |
| `XXXX_PARAM PeriodeMesure` / `XXXX_PARAM MeasurePeriod` | `XXXX_CONF-MEASURE-PERIOD` | USHORT | Période de mesure. |
| `XXXX_PARAM SeuilAlarmBatterie` / `XXXX_PARAM BatteryThreshold` | `XXXX_CONF-BATTERY-THRESHOLD` | BYTE | Seuil d'alarme batterie faible. |
| `XXXX_PARAM ActivationChangementHeure` / `XXXX_PARAM EnablingTimeChange` | `XXXX_CONF-ENABLE-TIME-CHANGE` | BOOL | Activation du changement d'heure été/hiver. |
| `XXXX_PARAM HeureDefaut` / `XXXX_PARAM DefaultTime` | `XXXX_CONF-DEFAULT-TIME` | BOOL | Heure par défaut (changement d'heure). |
| `XXXX_CMD Obtenir ConfigurationHum` / `XXXX_CMD Get HumConfiguration` | `XXXX_CMD-GET-HR-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la mesure d'humidité. |
| `XXXX_PARAM HR_ValeurSeuilBas` / `XXXX_PARAM HR_LowThresholdValue` | `XXXX_CONF-HR-LOWTHRESHOLD-VALUE` | USHORT | Seuil bas d'alarme d'humidité. |
| `XXXX_PARAM HR_ValeurSeuilHaut` / `XXXX_PARAM HR_HighThresholdValue` | `XXXX_CONF-HR-HIGHTHRESHOLD-VALUE` | USHORT | Seuil haut d'alarme d'humidité. |
| `XXXX_PARAM HR_Hysteresis` | `XXXX_CONF-HR-HYSTERESIS` | USHORT | Hystérésis d'humidité. |
| `XXXX_PARAM HR_Activation` / `XXXX_PARAM HR_Enabling` | `XXXX_CONF-HR-ENABLE` | BOOL | Activation de la mesure d'humidité. |
| `XXXX_PARAM HR_ActivationAlarme` / `XXXX_PARAM HR_EnablingAlarm` | `XXXX_CONF-HR-ENABLE-ALARM` | BOOL | Activation des alarmes d'humidité. |

## SOFREL-TEMP-HR-CO2 et SOFREL-TEMP-HR-CO2-S

Les modèles `SOFREL-TEMP-HR-CO2` et `SOFREL-TEMP-HR-CO2-S` créent les mêmes données, à l'exception de `XXXX_HASH-ALARM`, créée pour le modèle `SOFREL-TEMP-HR-CO2-S` uniquement. Pour le modèle `SOFREL-TEMP-HR-CO2-S`, chaque trame est authentifiée avec la clé `-KEY` (voir l'[introduction des données IoT](index.md)).

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu : 1 (0x01) trame de vie, 16 (0x10) alarme, 32 (0x20) données, 48 (0x30) configuration. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. |
| `XXXX_VersionMajeureSoftware` / `XXXX_MajorSoftwareVersion` | `XXXX_MAJOR-SOFTWARE-VERSION` | BYTE | Version logicielle : numéro majeur. |
| `XXXX_VersionMineureSoftware` / `XXXX_MinorSoftwareVersion` | `XXXX_MINOR-SOFTWARE-VERSION` | BYTE | Version logicielle : numéro mineur. |
| `XXXX_RevisionVersionSoftware` / `XXXX_RevisionSoftwareVersion` | `XXXX_REVISION-SOFTWARE-VERSION` | BYTE | Version logicielle : révision. |
| `XXXX_VersionMajeureSBSFU` / `XXXX_MajorSBSFUVersion` | `XXXX_MAJOR-SBSFU-VERSION` | BYTE | Version SBSFU : numéro majeur. |
| `XXXX_VersionMineureSBSFU` / `XXXX_MinorSBSFUVersion` | `XXXX_MINOR-SBSFU-VERSION` | BYTE | Version SBSFU : numéro mineur. |
| `XXXX_RevisionVersionSBSFU` / `XXXX_RevisionSBSFUVersion` | `XXXX_REVISION-SBSFU-VERSION` | BYTE | Version SBSFU : révision. |
| `XXXX_VersionMajeureStackBluetooth` / `XXXX_BluetoothStackMajorVersion` | `XXXX_MAJOR-STACK-BLUETOOTH-VERSION` | BYTE | Version de la pile Bluetooth : numéro majeur. |
| `XXXX_VersionMineureStackBluetooth` / `XXXX_BluetoothStackMinorVersion` | `XXXX_MINOR-STACK-BLUETOOTH-VERSION` | BYTE | Version de la pile Bluetooth : numéro mineur. |
| `XXXX_RevisionVersionStackBluetooth` / `XXXX_BluetoothStackRevisionVersion` | `XXXX_REVISION-STACK-BLUETOOTH-VERSION` | BYTE | Version de la pile Bluetooth : révision. |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BATTERY-LEVEL` | BYTE | Niveau de la batterie (trame de vie). |
| `XXXX_ErrorRAM` / `XXXX_RAMError` | `XXXX_RAM-ERROR` | BOOL | Autotest : erreur RAM. |
| `XXXX_ErrorBatterie` / `XXXX_BatteryError` | `XXXX_BATTERY-ERROR` | BOOL | Autotest : erreur batterie. |
| `XXXX_ErreurCommBluetooth` / `XXXX_BluetoothCommError` | `XXXX_BLUETOOTH-COMM-ERROR` | BOOL | Autotest : erreur de communication Bluetooth. |
| `XXXX_ErreurCommLoRaWAN` / `XXXX_LoRaWANCommError` | `XXXX_LORAWAN-COMM-ERROR` | BOOL | Autotest : erreur de communication LoRaWAN. |
| `XXXX_Temp_ErreurCapteur` / `XXXX_Temp_SensorError` | `XXXX_TEMP-SENSOR-ERROR` | BOOL | Autotest : erreur du capteur de température. |
| `XXXX_ErreurAccelerometre` / `XXXX_AccelerometerError` | `XXXX_ACCELEROMETER-ERROR` | BOOL | Autotest : erreur de l'accéléromètre. |
| `XXXX_ErrorWatchdog` / `XXXX_WatchdogError` | `XXXX_WATCHDOG-ERROR` | BOOL | Autotest : erreur watchdog. |
| `XXXX_ErreurMemoireFlashExterne` / `XXXX_ExternalFlashMemoryError` | `XXXX_EX-FLASH-MEMORY-ERROR` | BOOL | Autotest : erreur de la mémoire flash externe. |
| `XXXX_ErreurMemoireFlashInterne` / `XXXX_InternalFlashMemoryError` | `XXXX_IN-FLASH-MEMORY-ERROR` | BOOL | Autotest : erreur de la mémoire flash interne. |
| `XXXX_ModeVeille` / `XXXX_SleepMode` | `XXXX_SLEEP-MODE` | BOOL | Mise en veille. |
| `XXXX_Temp_Reference` | `XXXX_TEMP-REFERENCE` | DOUBLE | Température de référence. |
| `XXXX_VersionProtocoleTrame` / `XXXX_FrameProtocolVersion` | `XXXX_FRAME-PROTOCOL-VERSION` | DOUBLE | Version du protocole des trames LoRaWAN. |
| `XXXX_BatterieFaible` / `XXXX_LowBattery` | `XXXX_LOW-BATTERY` | BOOL | Alarme batterie faible. |
| `XXXX_Temp_SeuilHaut` / `XXXX_Temp_HighThreshold` | `XXXX_TEMP-HIGHTHRESHOLD` | BOOL | Alarme de seuil haut de température. |
| `XXXX_Temp_SeuilBas` / `XXXX_Temp_LowThreshold` | `XXXX_TEMP-LOWTHRESHOLD` | BOOL | Alarme de seuil bas de température. |
| `XXXX_MOT_Detection` | `XXXX_MOTION-DETECTION` | BOOL | Alarme de détection de mouvement (accéléromètre). |
| `XXXX_SeuilAlarmBatterie` / `XXXX_BatteryThreshold` | `XXXX_BATTERY-THRESHOLD` | BYTE | Configuration : seuil d'alarme batterie faible. |
| `XXXX_Temp_ValeurSeuilBas` / `XXXX_Temp_LowThresholdValue` | `XXXX_TEMP-LOWTHRESHOLD-VALUE` | DOUBLE | Configuration : valeur du seuil bas de température. |
| `XXXX_Temp_ValeurSeuilHaut` / `XXXX_Temp_HighThresholdValue` | `XXXX_TEMP-HIGHTHRESHOLD-VALUE` | DOUBLE | Configuration : valeur du seuil haut de température. |
| `XXXX_Temp_Hysteresis` | `XXXX_TEMP-HYSTERESIS` | FLOAT | Configuration : hystérésis de température. |
| `XXXX_Temp_Activation` / `XXXX_Temp_Enabling` | `XXXX_TEMP-ENABLE` | BOOL | Configuration : mesure de température activée. |
| `XXXX_Temp_ActivationAlarme` / `XXXX_Temp_EnablingAlarm` | `XXXX_TEMP-ENABLE-ALARM` | BOOL | Configuration : alarmes de température activées. |
| `XXXX_MOT_Activation` / `XXXX_MOT_Enabling` | `XXXX_MOTION-ENABLE` | BOOL | Configuration : détection de mouvement activée. |
| `XXXX_MOT_ActivationAlarme` / `XXXX_MOT_EnablingAlarm` | `XXXX_MOTION-ENABLE-ALARM` | BOOL | Configuration : alarme de détection de mouvement activée. |
| `XXXX_VersionMajeureHardware` / `XXXX_MajorHardwareVersion` | `XXXX_MAJOR-HARDWARE-VERSION` | BYTE | Version matérielle : numéro majeur. |
| `XXXX_VersionMineureHardware` / `XXXX_MinorHardwareVersion` | `XXXX_MINOR-HARDWARE-VERSION` | BYTE | Version matérielle : numéro mineur. |
| `XXXX_RevisionVersionHardware` / `XXXX_RevisionHardwareVersion` | `XXXX_REVISION-HARDWARE-VERSION` | BYTE | Version matérielle : révision. |
| `XXXX_VersionProtocoleBluetooth` / `XXXX_BluetoothProtocolVersion` | `XXXX_BLUETOOTH-PROTOCOL-VERSION` | DOUBLE | Version du protocole Bluetooth. |
| `XXXX_PeriodeMesure` / `XXXX_MeasurePeriod` | `XXXX_MEASURE-PERIOD` | BYTE | Configuration : période de mesure. |
| `XXXX_AquittementAlarmes` / `XXXX_AlarmsAcknowlegment` | `XXXX_ALARMS-ACKNOWLEDGMENT` | BOOL | Configuration : acquittement des alarmes activé. |
| `XXXX_ActivationChangementHeure` / `XXXX_EnablingTimeChange` | `XXXX_ENABLE-TIME-CHANGE` | BOOL | Configuration : changement d'heure été/hiver activé. |
| `XXXX_HeureDefaut` / `XXXX_DefaultTime` | `XXXX_DEFAULT-TIME` | BOOL | Configuration : heure par défaut (changement d'heure). |
| `XXXX_LoraAppnonce` | `XXXX_LORA-APPNONCE` | BOOL | Configuration : AppNonce LoRa. |
| `XXXX_PeriodeCommunication` / `XXXX_CommunicationPeriod` | `XXXX_COMMUNICATION-PERIOD` | USHORT | Configuration : période de communication. |
| `XXXX_FrequenceAppairage` / `XXXX_PairingFrequency` | `XXXX_PAIRING-FREQUENCY` | UINT | Configuration : fréquence d'appairage. |
| `XXXX_FacteurPonderation` / `XXXX_WeghthingFactor` | `XXXX_WEIGHTHING-FACTOR` | USHORT | Configuration : facteur de pondération. |
| `XXXX_AlarmeHash` / `XXXX_HashAlarm` | `XXXX_HASH-ALARM` | BOOL | Modèle `SOFREL-TEMP-HR-CO2-S` uniquement. Alarme de hachage : passe à 1 lorsque la clé `-KEY` est invalide ou que le hachage de la trame ne correspond pas ; la trame n'est alors pas décodée. |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HUM` | USHORT | Humidité. |
| `XXXX_HR_ErreurCapteur` / `XXXX_HR_SensorError` | `XXXX_HR-SENSOR-ERROR` | BOOL | Autotest : erreur du capteur d'humidité. |
| `XXXX_HR_SeuilHaut` / `XXXX_HR_HighThreshold` | `XXXX_HR-HIGHTHRESHOLD` | BOOL | Alarme de seuil haut d'humidité. |
| `XXXX_HR_SeuilBas` / `XXXX_HR_LowThreshold` | `XXXX_HR-LOWTHRESHOLD` | BOOL | Alarme de seuil bas d'humidité. |
| `XXXX_HR_ValeurSeuilBas` / `XXXX_HR_LowThresholdValue` | `XXXX_HR-LOWTHRESHOLD-VALUE` | USHORT | Configuration : valeur du seuil bas d'humidité. |
| `XXXX_HR_ValeurSeuilHaut` / `XXXX_HR_HighThresholdValue` | `XXXX_HR-HIGHTHRESHOLD-VALUE` | USHORT | Configuration : valeur du seuil haut d'humidité. |
| `XXXX_HR_Hysteresis` | `XXXX_HR-HYSTERESIS` | USHORT | Configuration : hystérésis d'humidité. |
| `XXXX_HR_Activation` / `XXXX_HR_Enabling` | `XXXX_HR-ENABLE` | BOOL | Configuration : mesure d'humidité activée. |
| `XXXX_HR_ActivationAlarme` / `XXXX_HR_EnablingAlarm` | `XXXX_HR-ENABLE-ALARM` | BOOL | Configuration : alarmes d'humidité activées. |
| `XXXX_Co2` | `XXXX_CO2` | USHORT | Concentration en CO2. Unité : ppm. |
| `XXXX_Co2_ErreurCapteur` / `XXXX_Co2_SensorError` | `XXXX_CO2-SENSOR-ERROR` | BOOL | Autotest : erreur du capteur de CO2. |
| `XXXX_Co2_SeuilHaut` / `XXXX_Co2_HighThreshold` | `XXXX_CO2-HIGHTHRESHOLD` | BOOL | Alarme de seuil haut de CO2. |
| `XXXX_Co2_SeuilBas` / `XXXX_Co2_LowThreshold` | `XXXX_CO2-LOWTHRESHOLD` | BOOL | Alarme de seuil bas de CO2. |
| `XXXX_Co2_ValeurSeuilMoyen` / `XXXX_Co2_AverageThresholdValue` | `XXXX_CO2-AVERAGETHRESHOLD-VALUE` | USHORT | Configuration : valeur du seuil moyen de CO2. |
| `XXXX_Co2_ValeurSeuilHaut` / `XXXX_Co2_HighThresholdValue` | `XXXX_CO2-HIGHTHRESHOLD-VALUE` | USHORT | Configuration : valeur du seuil haut de CO2. |
| `XXXX_Co2_Hysteresis` | `XXXX_CO2-HYSTERESIS` | USHORT | Configuration : hystérésis de CO2. |
| `XXXX_Co2_Activation` / `XXXX_Co2_Enabling` | `XXXX_CO2-ENABLE` | BOOL | Configuration : mesure de CO2 activée. |
| `XXXX_Co2_ActivationAlarme` / `XXXX_Co2_EnablingAlarm` | `XXXX_CO2-ENABLE-ALARM` | BOOL | Configuration : alarmes de CO2 activées. |
| `XXXX_Co2_ActivationLed` / `XXXX_Co2_EnablingLed` | `XXXX_CO2-ENABLE-LED` | BOOL | Configuration : LED CO2 activée. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CMD Obtenir AquittementAlarms` / `XXXX_CMD Get AlarmsAcknowlegment` | `XXXX_CMD-GET-ALARMS-ACKNOWLEDGMENT` | BOOL | Demande de remontée de la configuration d'acquittement des alarmes. |
| `XXXX_CMD Obtenir PeriodeCommunication` / `XXXX_CMD Get CommunicationPeriod` | `XXXX_CMD-GET-COMMUNICATION-PERIOD` | BOOL | Demande de remontée de la période de communication. |
| `XXXX_CMD Obtenir ParametresLorawan` / `XXXX_CMD Get LorawanParameters` | `XXXX_CMD-GET-LORAWAN-PARAMETERS` | BOOL | Demande de remontée des paramètres LoRaWAN. |
| `XXXX_CMD Obtenir LoraAppnonce` / `XXXX_CMD Get LoraAppnonce` | `XXXX_CMD-GET-LORA-APPNONCE` | BOOL | Demande de remontée de l'AppNonce LoRa. |
| `XXXX_CMD Obtenir ConfigurationBatterie` / `XXXX_CMD Get BatteryConfiguration` | `XXXX_CMD-GET-BAT-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la batterie. |
| `XXXX_CMD Obtenir ConfigurationTemp` / `XXXX_CMD Get TempConfiguration` | `XXXX_CMD-GET-TEMP-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la mesure de température. |
| `XXXX_CMD Obtenir ConfigurationMouvement` / `XXXX_CMD Get MotionConfiguration` | `XXXX_CMD-GET-MOTION-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la détection de mouvement. |
| `XXXX_CMD Obtenir PeriodeMesure` / `XXXX_CMD Get MeasurePeriod` | `XXXX_CMD-GET-MEASURE-PERIOD` | BOOL | Demande de remontée de la période de mesure. |
| `XXXX_CMD Obtenir VersionSoftware` / `XXXX_CMD Get SoftwareVersion` | `XXXX_CMD-GET-SOFTWARE-VERSION` | BOOL | Demande de remontée de la version logicielle. |
| `XXXX_CMD Obtenir VersionSBSFU` / `XXXX_CMD Get SBSFUVersion` | `XXXX_CMD-GET-SBSFU-VERSION` | BOOL | Demande de remontée de la version SBSFU. |
| `XXXX_CMD Obtenir VesrionStackBluetooth` / `XXXX_CMD Get StackBluetoothVersion` | `XXXX_CMD-GET-STACK-BLEU-VERSION` | BOOL | Demande de remontée de la version de la pile Bluetooth. |
| `XXXX_CMD Obtenir VersionProtocoleTrame` / `XXXX_CMD Get FrameProtocolVersion` | `XXXX_CMD-GET-FRAME-PROTOCOL-VERSION` | BOOL | Demande de remontée de la version du protocole des trames. |
| `XXXX_CMD Obtenir VersionProtocoleBluetooth` / `XXXX_CMD Get BluetoothProtocolVersion` | `XXXX_CMD-GET-BLEU-PROTOCOL-VERSION` | BOOL | Demande de remontée de la version du protocole Bluetooth. |
| `XXXX_CMD Obtenir VersionHardware` / `XXXX_CMD Get HardwareVersion` | `XXXX_CMD-GET-HARDWARE-VERSION` | BOOL | Demande de remontée de la version matérielle. |
| `XXXX_PARAM MOT_Activation` / `XXXX_PARAM MOT_Enabling` | `XXXX_CONF-MOT-ENABLE` | BOOL | Activation de la détection de mouvement. |
| `XXXX_CMD Obtenir ChangementHeure` / `XXXX_CMD Get TimeChange` | `XXXX_CMD-GET-TIME_CHANGE` | BOOL | Demande de remontée du calendrier (changement d'heure). |
| `XXXX_PARAM Temp_ValeurSeuilBas` / `XXXX_PARAM Temp_LowThresholdValue` | `XXXX_CONF-TEMP-LOWTHRESHOLD-VALUE` | DOUBLE | Seuil bas d'alarme de température. |
| `XXXX_PARAM Temp_ValeurSeuilHaut` / `XXXX_PARAM Temp_HighThresholdValue` | `XXXX_CONF-TEMP-HIGHTHRESHOLD-VALUE` | DOUBLE | Seuil haut d'alarme de température. |
| `XXXX_PARAM Temp_Hysteresis` | `XXXX_CONF-TEMP-HYSTERESIS` | FLOAT | Hystérésis de température. |
| `XXXX_PARAM Temp_PeriodeMesure` / `XXXX_PARAM Temp_MeasurePeriod` | `XXXX_CONF-TEMP-MEASURE-PERIOD` | USHORT | Période de mesure de la température. |
| `XXXX_PARAM Temp_Activation` / `XXXX_PARAM Temp_Enabling` | `XXXX_CONF-TEMP-ENABLE` | BOOL | Activation de la mesure de température. |
| `XXXX_PARAM Temp_ActivationAlarme` / `XXXX_PARAM Temp_EnablingAlarm` | `XXXX_CONF-TEMP-ENABLE-ALARM` | BOOL | Activation des alarmes de température. |
| `XXXX_PARAM PeriodMessage H` / `XXXX_PARAM MessagePeriod H` | `XXXX_CONF-MESSAGE-PERIOD-H` | BYTE | Période d'envoi des messages LoRaWAN (H). |
| `XXXX_PARAM PeriodMessage M` / `XXXX_PARAM MessagePeriod M` | `XXXX_CONF-MESSAGE-PERIOD-M` | USHORT | Période d'envoi des messages LoRaWAN (M). |
| `XXXX_PARAM PeriodMessage M_4` / `XXXX_PARAM MessagePeriod M_4` | `XXXX_CONF-MESSAGE-PERIOD-M-4` | USHORT | Période d'envoi des messages LoRaWAN (M_4). |
| `XXXX_PARAM AquittementAlarmes` / `XXXX_PARAM AlarmsAcknowlegment` | `XXXX_CONF-ALARMS-ACKNOWLEDGMENT` | BOOL | Activation de l'acquittement des alarmes. |
| `XXXX_PARAM FrequenceAppairage` / `XXXX_PARAM PairingFrequency` | `XXXX_CONF-PAIRING-FREQUENCY` | UINT | Fréquence d'appairage. |
| `XXXX_PARAM FacteurPonderation` / `XXXX_PARAM WeghthingFactor` | `XXXX_CONF-WEIGHTHING-FACTOR` | USHORT | Facteur de pondération. |
| `XXXX_PARAM ActivationMesure` / `XXXX_PARAM MeasurementActivation` | `XXXX_CONF-ENABLE-MEASUREMENT` | BOOL | Activation de la prise de mesure. |
| `XXXX_PARAM PeriodeMesure` / `XXXX_PARAM MeasurePeriod` | `XXXX_CONF-MEASURE-PERIOD` | USHORT | Période de mesure. |
| `XXXX_PARAM SeuilAlarmBatterie` / `XXXX_PARAM BatteryThreshold` | `XXXX_CONF-BATTERY-THRESHOLD` | BYTE | Seuil d'alarme batterie faible. |
| `XXXX_PARAM ActivationChangementHeure` / `XXXX_PARAM EnablingTimeChange` | `XXXX_CONF-ENABLE-TIME-CHANGE` | BOOL | Activation du changement d'heure été/hiver. |
| `XXXX_PARAM HeureDefaut` / `XXXX_PARAM DefaultTime` | `XXXX_CONF-DEFAULT-TIME` | BOOL | Heure par défaut (changement d'heure). |
| `XXXX_CMD Obtenir ConfigurationHum` / `XXXX_CMD Get HumConfiguration` | `XXXX_CMD-GET-HR-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la mesure d'humidité. |
| `XXXX_PARAM HR_ValeurSeuilBas` / `XXXX_PARAM HR_LowThresholdValue` | `XXXX_CONF-HR-LOWTHRESHOLD-VALUE` | USHORT | Seuil bas d'alarme d'humidité. |
| `XXXX_PARAM HR_ValeurSeuilHaut` / `XXXX_PARAM HR_HighThresholdValue` | `XXXX_CONF-HR-HIGHTHRESHOLD-VALUE` | USHORT | Seuil haut d'alarme d'humidité. |
| `XXXX_PARAM HR_Hysteresis` | `XXXX_CONF-HR-HYSTERESIS` | USHORT | Hystérésis d'humidité. |
| `XXXX_PARAM HR_Activation` / `XXXX_PARAM HR_Enabling` | `XXXX_CONF-HR-ENABLE` | BOOL | Activation de la mesure d'humidité. |
| `XXXX_PARAM HR_ActivationAlarme` / `XXXX_PARAM HR_EnablingAlarm` | `XXXX_CONF-HR-ENABLE-ALARM` | BOOL | Activation des alarmes d'humidité. |
| `XXXX_CMD Obtenir ConfigurationCO2` / `XXXX_CMD Get CO2Configuration` | `XXXX_CMD-GET-CO2-CONFIGURATION` | BOOL | Demande de remontée de la configuration de la mesure de CO2. |
| `XXXX_PARAM Co2_ValeurSeuilMoyen` / `XXXX_PARAM Co2_AverageThresholdValue` | `XXXX_CONF-CO2-AVERAGETHRESHOLD-VALUE` | USHORT | Seuil moyen de CO2. |
| `XXXX_PARAM Co2_ValeurSeuilHaut` / `XXXX_PARAM Co2_HighThresholdValue` | `XXXX_CONF-CO2-HIGHTHRESHOLD-VALUE` | USHORT | Seuil haut de CO2. |
| `XXXX_PARAM Co2_Hysteresis` | `XXXX_CONF-CO2-HYSTERESIS` | USHORT | Hystérésis de CO2. |
| `XXXX_PARAM Co2_Activation` / `XXXX_PARAM Co2_Enabling` | `XXXX_CONF-CO2-ENABLE` | BOOL | Activation de la mesure de CO2. |
| `XXXX_PARAM Co2_ActivationAlarme` / `XXXX_PARAM Co2_EnablingAlarm` | `XXXX_CONF-CO2-ENABLE-ALARM` | BOOL | Activation des alarmes de CO2. |
| `XXXX_PARAM Co2_ActivationLed` / `XXXX_PARAM Co2_EnablingLed` | `XXXX_CONF-CO2-ENABLE-LED` | BOOL | Activation de la LED CO2. |
