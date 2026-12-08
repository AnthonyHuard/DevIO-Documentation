---
module: Données IoT - Nexelec
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: "Réécriture à partir du décodeur IoT 17.5 : modèles pris en charge, données UPLINK et DOWNLINK"
    version: '17.5'
---

# Nexelec

Cette page décrit les données créées par DevI/O lorsqu'un capteur Nexelec est autodécouvert par une interface d'échanges IoT. Le préfixe `XXXX`, le choix du mnémonique français ou anglais et le bloc `DOWNLINK` sont expliqués dans l'[introduction des données IoT](index.md).

Modèles pris en charge : `NEXELEC-ATMO-LORA`, `NEXELEC-FEEL`, `NEXELEC-RISE`, `NEXELEC-MOVE`, `NEXELEC-SIGN`, `NEXELEC-INSAFE-PILOT`, `NEXELEC-INSAFE-CARBON` et `NEXELEC-INSAFE-CARBON-V2`.

## NEXELEC-ATMO-LORA

Données créées pour le modèle `NEXELEC-ATMO-LORA`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeProduit` / `XXXX_ProductKind` | `XXXX_PRODUCT_TYPE` | BYTE | Type de produit. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu. |
| `XXXX_PM1` | `XXXX_PM1` | USHORT | Concentration en particules PM1. Unité : µg/m³. |
| `XXXX_PM2_5` | `XXXX_PM2-5` | USHORT | Concentration en particules PM2,5. Unité : µg/m³. |
| `XXXX_PM10` | `XXXX_PM10` | USHORT | Concentration en particules PM10. Unité : µg/m³. |
| `XXXX_Temperature` | `XXXX_TEMPERATURE` | FLOAT | Température. Unité : °C. |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HUMIDITY` | FLOAT | Humidité. Unité : %. |
| `XXXX_CO2` | `XXXX_CO2` | USHORT | Concentration en CO2. Unité : ppm. |
| `XXXX_COV` | `XXXX_COV` | USHORT | Composés organiques volatils (COV). Unité : µg/m³. |
| `XXXX_Formaldehyde` | `XXXX_FORMALDEHYDE` | USHORT | Formaldéhyde. Unité : ppb. |
| `XXXX_Luminosite` / `XXXX_Luminosity` | `XXXX_LUMINOSITY` | USHORT | Luminosité. Unité : lux. |
| `XXXX_BruitMoyen` / `XXXX_AverageNoise` | `XXXX_AVERAGE-NOISE` | USHORT | Bruit moyen. Unité : dB. |
| `XXXX_PicDeBruit` / `XXXX_NoisePeak` | `XXXX_NOISE-PEAK` | USHORT | Pic de bruit. Unité : dB. |
| `XXXX_TauxOccupation` / `XXXX_OccupencyRate` | `XXXX_OCCUPANCY-RATE` | USHORT | Taux d'occupation. Unité : %. |
| `XXXX_Pression` / `XXXX_Pressure` | `XXXX_PRESSURE` | USHORT | Pression. Unité : hPa. |
| `XXXX_IndexTrame` / `XXXX_FrameIndex` | `XXXX_FRAME-INDEX` | BYTE | Index de trame. Plage : 0 à 7. |
| `XXXX_VersionMaterielle` / `XXXX_HardwareVersion` | `XXXX_HARDWARE-VERSION` | BYTE | Version matérielle. |
| `XXXX_VersionLogicielle` / `XXXX_SoftwareVersion` | `XXXX_SOFTWARE-VERSION` | BYTE | Version logicielle. |
| `XXXX_StatutMaterielle` / `XXXX_HardwareStatus` | `XXXX_HARDWARE-STATUS` | BOOL | Statut matériel. 0 = OK, 1 = Fault. |
| `XXXX_StatutPM` / `XXXX_PMStatus` | `XXXX_PM-STATUS` | BYTE | Statut du capteur de particules. |
| `XXXX_StatutTempHum` / `XXXX_TempHumStatus` | `XXXX_TEMP-HUM-STATUS` | BYTE | Statut du capteur de température et d'humidité. |
| `XXXX_StatutFormaldehyde` / `XXXX_FormaldehydeStatus` | `XXXX_FORMALDEHYDE-STATUS` | BYTE | Statut du capteur de formaldéhyde. |
| `XXXX_StatutCO2` / `XXXX_CO2Status` | `XXXX_CO2-STATUS` | BYTE | Statut du capteur de CO2. |
| `XXXX_StatutCOV` / `XXXX_COVStatus` | `XXXX_COV-STATUS` | BYTE | Statut du capteur de COV. |
| `XXXX_StatutPIR` / `XXXX_PIRStatus` | `XXXX_PIR-STATUS` | BYTE | Statut du détecteur de présence (PIR). |
| `XXXX_StatutMicrophone` / `XXXX_MicrophoneStatus` | `XXXX_MICROPHONE-STATUS` | BYTE | Statut du microphone. |
| `XXXX_StatutPression` / `XXXX_PressureStatus` | `XXXX_PRESSURE-STATUS` | BYTE | Statut du capteur de pression. |
| `XXXX_StatutAccelerometre` / `XXXX_AccelerometerStatus` | `XXXX_ACCELEROMETER-STATUS` | BYTE | Statut de l'accéléromètre. |
| `XXXX_StatutLuminosite` / `XXXX_LuminosityStatus` | `XXXX_LUMINOSITY-STATUS` | BYTE | Statut du capteur de luminosité. |
| `XXXX_DemandePlanifiee` / `XXXX_PendingJoin` | `XXXX_PENDING-JOIN` | BOOL | Demande de connexion (join) planifiée. 0 = No, 1 = yes. |
| `XXXX_DureeActivationCapteur` / `XXXX_SensorActivationTime` | `XXXX_ACTIVATION-TIME` | BYTE | Durée d'activation du capteur. Unité : mois. |
| `XXXX_Annee` / `XXXX_year` | `XXXX_YEAR-TIME` | BYTE | Horodatage du capteur : année. Plage : 0 à 63. |
| `XXXX_Mois` / `XXXX_Month` | `XXXX_MONTH-TIME` | BYTE | Horodatage du capteur : mois. Plage : 1 à 12. |
| `XXXX_Jour` / `XXXX_Day` | `XXXX_DAY-TIME` | BYTE | Horodatage du capteur : jour. Plage : 1 à 31. |
| `XXXX_Heure` / `XXXX_Hour` | `XXXX_HOUR-TIME` | BYTE | Horodatage du capteur : heure. Plage : 0 à 23. |
| `XXXX_Minute` | `XXXX_MINUTE-TIME` | BYTE | Horodatage du capteur : minute. Plage : 0 à 59. |
| `XXXX_SourceReconfiguration` / `XXXX_ReconfigurationSource` | `XXXX_RECONFIGURATION-SOURCE` | BYTE | Source de la dernière reconfiguration. |
| `XXXX_StatutReconfiguration` / `XXXX_ReconfigurationStatus` | `XXXX_RECONFIGURATION-STATUS` | BYTE | Statut de la dernière reconfiguration. |
| `XXXX_LEDActive` / `XXXX_LEDEnabled` | `XXXX_LED-ENABLE` | BOOL | Activation de la LED. 0 = Non-active, 1 = Active. |
| `XXXX_FonctionLED` / `XXXX_LEDFunction` | `XXXX_LED-FUNCTION` | BYTE | Fonction de la LED. |
| `XXXX_NiveauIAQ` / `XXXX_IAQLevel` | `XXXX_IAQ-LEVEL` | BOOL | Niveau de qualité d'air intérieur (IAQ). 0 = No, 1 = yes. |
| `XXXX_ButtonEnabled` | `XXXX_BUTTON-NOTIF` | BOOL | Activation du bouton. 0 = Non-active, 1 = Active. |
| `XXXX_KeepAliveEnabled` | `XXXX_KEEPALIVE-ENABLE` | BOOL | Activation de la trame de vie. 0 = Non-active, 1 = Active. |
| `XXXX_NFCStatus` | `XXXX_NFC-STATUS` | BYTE | Statut NFC. |
| `XXXX_LoraRegion` | `XXXX_LORA-REGION` | BYTE | Région LoRa. |
| `XXXX_MeasurePeriod` | `XXXX_MEASURING-PERIOD` | BYTE | Période de mesure. Plage : 5 à 60 minutes. |
| `XXXX_KeepAlivePeriod` | `XXXX_KEEPALIVE-PERIOD` | BYTE | Période de la trame de vie. Plage : 0 à 99 heures. |
| `XXXX_CO2Low` | `XXXX_CO2-LOW` | USHORT | Seuil CO2 bas. Unité : ppm. |
| `XXXX_CO2High` | `XXXX_CO2-HIGH` | USHORT | Seuil CO2 haut. Unité : ppm. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_C_LireConfiguration` / `XXXX_C_GetConfiguration` | `XXXX_CMD-GET-CONFIGURATION` | BOOL | Demande de remontée de la configuration. |
| `XXXX_C_ActiverLed` / `XXXX_C_EnableLED` | `XXXX_CMD-LED-ENABLE` | BOOL | Activation de la LED. |
| `XXXX_C_ActiverBouton` / `XXXX_C_EnableButton` | `XXXX_CMD-BUTTON` | BOOL | Activation du bouton. |
| `XXXX_C_ActiverTrameDeVie` / `XXXX_C_EnableKeepAlive` | `XXXX_CMD-KEEPALIVE-ENABLE` | BOOL | Activation de la trame de vie. |
| `XXXX_C_ActiverStatutNFC` / `XXXX_C_EnableNFCStatus` | `XXXX_CMD-NFC` | BOOL | Activation du statut NFC. |
| `XXXX_C_TrameDeViePeriode` / `XXXX_C_PeriodKeepAlive` | `XXXX_CMD-KEEPALIVE-PERIOD` | BYTE | Période de la trame de vie. |
| `XXXX_C_CO2_Seuil1` / `XXXX_C_CO2_THRESHOLD1` | `XXXX_CMD-CO2-THRESHOLD1` | USHORT | Seuil de CO2 1. |
| `XXXX_C_CO2_Seuil2` / `XXXX_C_CO2_THRESHOLD2` | `XXXX_CMD-CO2-THRESHOLD2` | USHORT | Seuil de CO2 2. |
| `XXXX_C_DemandePlanifiee` / `XXXX_C_JoinRequest` | `XXXX_CMD-SCHEDULE-JOIN-REQUEST` | USHORT | Demande de connexion (join) planifiée. |
| `XXXX_C_FonctionLED` / `XXXX_C_LEDFunction` | `XXXX_CMD-LED-FUNCTION` | BYTE | Fonction de la LED. |
| `XXXX_C_NiveauIAQ` / `XXXX_C_IAQLevel` | `XXXX_CMD-AVERAGE-LEVEL` | BOOL | Niveau de qualité d'air intérieur (IAQ). |
| `XXXX_C_PeriodeMesure` / `XXXX_C_JMeasurePeriod` | `XXXX_CMD-MEASURE-PERIOD` | BYTE | Période de mesure. |

## NEXELEC-FEEL, NEXELEC-RISE, NEXELEC-MOVE et NEXELEC-SIGN

Les modèles `NEXELEC-FEEL`, `NEXELEC-RISE`, `NEXELEC-MOVE` et `NEXELEC-SIGN` créent les mêmes données.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeProduit` / `XXXX_ProductKind` | `XXXX_PRODUCT_TYPE` | BYTE | Type de produit. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu. |
| `XXXX_NombreRepititions` / `XXXX_RepetitionNumber` | `XXXX_REPETITION-NUMBER` | BYTE | Nombre de répétitions. |
| `XXXX_NombreEchantillons` / `XXXX_RecordsNumber` | `XXXX_RECORDS-NUMBER` | BYTE | Nombre d'échantillons. |
| `XXXX_CO2` | `XXXX_CO2` | USHORT | Concentration en CO2. Unité : ppm. |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HUM` | DOUBLE | Humidité. Unité : %. |
| `XXXX_COV` | `XXXX_COV` | USHORT | Composés organiques volatils (COV). Unité : µg/m³. |
| `XXXX_Luminosite` / `XXXX_Luminosity` | `XXXX_LUMINOSITY` | USHORT | Luminosité. Unité : lux. |
| `XXXX_BruitMoyen` / `XXXX_AverageNoise` | `XXXX_AVERAGE-NOISE` | USHORT | Bruit moyen. Unité : dB. |
| `XXXX_PicDeBruit` / `XXXX_NoisePeak` | `XXXX_NOISE-PEAK` | USHORT | Pic de bruit. Unité : dB. |
| `XXXX_TauxOccupation` / `XXXX_OccupencyRate` | `XXXX_OCCUPANCY-RATE` | USHORT | Taux d'occupation. Unité : %. |
| `XXXX_SourceAlimentation` / `XXXX_PowerSource` | `XXXX_POWER-SOURCE` | BYTE | Source d'alimentation. |
| `XXXX_NiveauiZiAIR` / `XXXX_IZiAIRlevel` | `XXXX_IAQ-GLOBAL` | BYTE | Indice global de qualité d'air IZIAIR. |
| `XXXX_PolluantPrincipalIZiAIR` / `XXXX_MaiNpollutantIZiAIR` | `XXXX_IAQ-SRC` | BYTE | Polluant principal (source) de l'indice IZIAIR. |
| `XXXX_NiveauIZiAIRCO2` / `XXXX_IZiAIRCO2Level` | `XXXX_IAQ-CO2` | BYTE | Indice IZIAIR lié au CO2. |
| `XXXX_NiveauIZiAIRCOV` / `XXXX_IZiAIRVOClevel` | `XXXX_IAQ-COV` | BYTE | Indice IZIAIR lié aux COV. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité : °C. |
| `XXXX_BoutonActif` / `XXXX_ButtonEnabled` | `XXXX_BUTTON-NOTIF` | BOOL | Activation du bouton. 0 = Non-active, 1 = Active. |
| `XXXX_VersionMaterielle` / `XXXX_HardwareVersion` | `XXXX_HARDWARE-VERSION` | BYTE | Version matérielle. |
| `XXXX_VersionLogicielle` / `XXXX_SoftwareVersion` | `XXXX_SOFTWARE-VERSION` | BYTE | Version logicielle. |
| `XXXX_TensionBatterie` / `XXXX_BatteryVoltage` | `XXXX_BATTERY-VOLTAGE` | USHORT | Tension de la batterie. |
| `XXXX_NiveauBatterie` / `XXXX_BatteryLevel` | `XXXX_BATTERY` | BYTE | Niveau de batterie. |
| `XXXX_StatutMaterielle` / `XXXX_HardwareStatus` | `XXXX_HARDWARE-STATUS` | BOOL | Statut matériel. 0 = OK, 1 = Fault. |
| `XXXX_StatutTempHum` / `XXXX_TempHumStatus` | `XXXX_TEMP-HUM-STATUS` | BYTE | Statut du capteur de température et d'humidité. |
| `XXXX_StatutCO2` / `XXXX_CO2Status` | `XXXX_CO2-STATUS` | BYTE | Statut du capteur de CO2. |
| `XXXX_StatutCOV` / `XXXX_COVStatus` | `XXXX_COV-STATUS` | BYTE | Statut du capteur de COV. |
| `XXXX_StatutPIR` / `XXXX_PIRStatus` | `XXXX_PIR-STATUS` | BYTE | Statut du détecteur de présence (PIR). |
| `XXXX_StatutMicrophone` / `XXXX_MicrophoneStatus` | `XXXX_MICROPHONE-STATUS` | BYTE | Statut du microphone. |
| `XXXX_StatutLuminosite` / `XXXX_LuminosityStatus` | `XXXX_LUMINOSITY-STATUS` | BYTE | Statut du capteur de luminosité. |
| `XXXX_StatutCarteSD` / `XXXX_SDCarteStatus` | `XXXX_SD-STATUS` | BYTE | Statut de la carte SD. |
| `XXXX_DureeCumuleeActivationProduit` / `XXXX_CumulativeProductActivationTime` | `XXXX_CUMULATIVE-PRODUCT-ACTIVATION-TIME` | USHORT | Durée cumulée d'activation du produit. |
| `XXXX_DureeDepuisDerniereCalibration` / `XXXX_TimeSinceLastManualCalibration` | `XXXX_TIME-SINCE-LAST-CALIBRATION` | BYTE | Durée depuis la dernière calibration manuelle. |
| `XXXX_StatutAntiArrachement` / `XXXX_AntiTearSensorStatus` | `XXXX_ANTI-TEAR-SENSOR-STATUS` | BYTE | Statut du capteur anti-arrachement. |
| `XXXX_SourceReconfiguration` / `XXXX_ReconfigurationSource` | `XXXX_RECONFIGURATION-SOURCE` | BYTE | Source de la dernière reconfiguration. |
| `XXXX_StatutReconfiguration` / `XXXX_ReconfigurationStatus` | `XXXX_RECONFIGURATION-STATUS` | BYTE | Statut de la dernière reconfiguration. |
| `XXXX_PeriodeMesure` / `XXXX_MeasurePeriod` | `XXXX_MEASURING-PERIOD` | BYTE | Période de mesure. Plage : 5 à 30 minutes. |
| `XXXX_CO2Active` / `XXXX_CO2Enabled` | `XXXX_CO2-ENABLED` | BOOL | Mesure de CO2 activée. |
| `XXXX_COVActive` / `XXXX_COVEnabled` | `XXXX_COV-ENABLED` | BOOL | Mesure des COV activée. |
| `XXXX_PIRActive` / `XXXX_PIREnabled` | `XXXX_PIR-ENABLED` | BOOL | Détecteur de présence (PIR) activé. |
| `XXXX_MicrophoneActive` / `XXXX_MicrophoneEnabled` | `XXXX_MICROPHONE-ENABLED` | BOOL | Microphone activé. |
| `XXXX_StockageLocalActive` / `XXXX_LocalStorageEnabled` | `XXXX_LOCAL-STORAGE-ENABLED` | BOOL | Stockage local activé. |
| `XXXX_CalibrationAutomatiqueActif` / `XXXX_AutomaticCalibrationEnabled` | `XXXX_CALIBRATION-ENABLED` | BOOL | Calibration automatique activée. |
| `XXXX_CO2SeuilMoyen` / `XXXX_MediumCO2Threshold` | `XXXX_CO2-MEDIUM-THRESHOLD` | USHORT | Seuil CO2 moyen. Unité : ppm. |
| `XXXX_CO2SeuilEleve` / `XXXX_HighCO2Threshold` | `XXXX_CO2-HIGHT-THRESHOLD` | USHORT | Seuil CO2 élevé. Unité : ppm. |
| `XXXX_LEDActive` / `XXXX_LEDActivation` | `XXXX_LED-ENABLED` | BOOL | Activation de la LED. |
| `XXXX_LEDOrangeActive` / `XXXX_OrangeLEDEnabled` | `XXXX_ORANGE-LED-ENABLED` | BOOL | LED orange activée. |
| `XXXX_BuzzerActif` / `XXXX_BuzzerEnabled` | `XXXX_BUZZER-ENABLED` | BOOL | Buzzer activé. |
| `XXXX_ActiverConfirmationBuzzer` / `XXXX_BuzzerConfirmationEnabled` | `XXXX_BUZZER-CONFIRMATION-ENABLED` | BOOL | Confirmation sonore (buzzer) activée. |
| `XXXX_SourceLedBuzzer` / `XXXX_LedBuzzerSource` | `XXXX_LED-BUZZER-SOURCE` | BYTE | Source de déclenchement de la LED et du buzzer. |
| `XXXX_BoutonNotificationActive` / `XXXX_ButtonNotificationEnabled` | `XXXX_BUTTON-ENABLED` | BOOL | Notification par bouton activée. |
| `XXXX_RegionLora` / `XXXX_LoraRegion` | `XXXX_LORA-REGION` | BYTE | Région LoRa. |
| `XXXX_DonneesPeriodiquesActive` / `XXXX_PeriodicalDataEnabled` | `XXXX_PERIODIC-DATA-ENABLED` | BYTE | Données périodiques activées. |
| `XXXX_PeriodeEnvoiMesures` / `XXXX_DataTransmissionPeriod` | `XXXX_DATA-TRANSMISSION-PERIOD` | BYTE | Période d'envoi des mesures. |
| `XXXX_DeltaCO2` | `XXXX_DELTA-CO2` | USHORT | Écart de CO2 (delta). Unité : ppm. |
| `XXXX_DeltaTemperature` | `XXXX_DELTA-TEMP` | DOUBLE | Écart de température (delta). Unité : °C. |
| `XXXX_HistoriqueCO2Active` / `XXXX_HistoricalCO2Enabled` | `XXXX_HISTORICAL-CO2-ENABLED` | BYTE | Historique de CO2 activé. |
| `XXXX_HistoriqueTempActive` / `XXXX_HistoricalTempEnabled` | `XXXX_HISTORICAL-TEMP-ENABLED` | BYTE | Historique de température activé. |
| `XXXX_ConfNombreEchantillons` / `XXXX_ConfRecordsNumber` | `XXXX_CONF-RECORDS-NUMBER` | BYTE | Configuration : nombre d'échantillons. |
| `XXXX_ConfNombreRepititions` / `XXXX_ConfRepetitionNumber` | `XXXX_CONF_REPETITION-NUMBER` | BYTE | Configuration : nombre de répétitions. |
| `XXXX_ConfPeriodeMessageHistorique` / `XXXX_ConfPeriodHistoricalMessage` | `XXXX_CONF-PERIOD-HISTORICAL-MESSAGE` | USHORT | Configuration : période des messages d'historique. |
| `XXXX_StatutConnexionReseau` / `XXXX_NetworkJoinStatus` | `XXXX_NETWORK-JOINT-STATUS` | BYTE | Statut de connexion au réseau. |
| `XXXX_StatutNFC` / `XXXX_NFCStatus` | `XXXX_NFC-STATUS` | BYTE | Statut NFC. |
| `XXXX_Annee` / `XXXX_Year` | `XXXX_YEAR-TIME` | BYTE | Horodatage du capteur : année. Plage : 0 à 63. |
| `XXXX_Mois` / `XXXX_Month` | `XXXX_MONTH-TIME` | BYTE | Horodatage du capteur : mois. Plage : 1 à 12. |
| `XXXX_Jour` / `XXXX_Day` | `XXXX_DAY-TIME` | BYTE | Horodatage du capteur : jour. Plage : 1 à 31. |
| `XXXX_Heure` / `XXXX_Hour` | `XXXX_HOUR-TIME` | BYTE | Horodatage du capteur : heure. Plage : 0 à 23. |
| `XXXX_Minute` | `XXXX_MINUTE-TIME` | BYTE | Horodatage du capteur : minute. Plage : 0 à 59. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_C_LireConfiguration` / `XXXX_C_GetConfiguration` | `XXXX_CMD-GET-CONFIGURATION` | BOOL | Demande de remontée de la configuration. |
| `XXXX_C_ActiverLED` / `XXXX_C_EnableLED` | `XXXX_CMD-LED-ENABLE` | BOOL | Activation de la LED. |
| `XXXX_C_ActiverBouton` / `XXXX_C_EnableButton` | `XXXX_CMD-BUTTON` | BOOL | Activation du bouton. |
| `XXXX_C_ActiverDonneesPeriodiques` / `XXXX_C_EnablePeriodicData` | `XXXX_CMD-PERIODIC-DATA-ENABLE` | BOOL | Activation des données périodiques. |
| `XXXX_C_DeltaTemperature` | `XXXX_CMD-DELTA-TEMP` | FLOAT | Delta de température. |
| `XXXX_C_ActiverStatutNFC` / `XXXX_C_EnableNFCStatus` | `XXXX_CMD-NFC` | BOOL | Activation du statut NFC. |
| `XXXX_C_DeltaCO2` | `XXXX_CMD-DELTA-CO2` | USHORT | Delta de CO2. |
| `XXXX_C_CO2SeuilMoyen` / `XXXX_C_MediumCO2Threshold` | `XXXX_CMD-CO2-MEDIUM-THRESHOLD` | USHORT | Seuil CO2 moyen. |
| `XXXX_C_CO2SeuilEleve` / `XXXX_C_HighCO2Threshold` | `XXXX_CMD-CO2-HIGHT-THRESHOLD` | USHORT | Seuil CO2 élevé. |
| `XXXX_C_ActiverCO2` / `XXXX_C_EnableCO2` | `XXXX_CMD-CO2-ENABLE` | BOOL | Activation de la mesure de CO2. |
| `XXXX_C_TempsConnexionReseau` / `XXXX_C_NetworkJoinTime` | `XXXX_CMD-NETWORK-JOINT-TIME` | USHORT | Temps de connexion au réseau. |
| `XXXX_C_CalibrationAutomatique` / `XXXX_C_AutomaticCalibration` | `XXXX_CMD-CO2-CALIBRATION` | USHORT | Calibration automatique du CO2. |
| `XXXX_C_ActiverHistoriqueTemp` / `XXXX_C_EnableHistoricalTemp` | `XXXX_CMD-HISTORICAL-TEMP-ENABLE` | BOOL | Activation de l'historique de température. |
| `XXXX_C_ActiverHistoriqueHum` / `XXXX_C_EnableHistoricalHum` | `XXXX_CMD-HISTORICAL-HUM-ENABLE` | BOOL | Activation de l'historique d'humidité. |
| `XXXX_C_SourceSonorVisual` / `XXXX_C_SourceSoundVisual` | `XXXX_CMD-SOUND-VISUAL-SOURCE` | BYTE | Source des signalisations sonore et visuelle. |
| `XXXX_C_ActiverLEDOrange` / `XXXX_C_EnableOrangeLED` | `XXXX_CMD-ORANGE-LED-ENABLE` | BOOL | Activation de la LED orange. |
| `XXXX_C_PeriodeMesure` / `XXXX_C_MeasurePeriod` | `XXXX_CMD-MEASURE-PERIOD` | BYTE | Période de mesure. |
| `XXXX_C_PeriodeDonnees` / `XXXX_C_DataPeriod` | `XXXX_CMD-DATA-PERIOD` | BYTE | Période d'envoi des données. |
| `XXXX_C_Redemarrage` / `XXXX_C_Reboot` | `XXXX_CMD-REBOOT` | BOOL | Redémarrage. |
| `XXXX_C_ConfUsine` / `XXXX_C_FactoryConf` | `XXXX_CMD-FACTORY-CONF` | BOOL | Retour à la configuration usine. |
| `XXXX_C_ActiverPIR` / `XXXX_C_EnablePIR` | `XXXX_CMD-PIR-ENABLE` | BOOL | Activation du détecteur de présence (PIR). |
| `XXXX_C_ActiverLuminosite` / `XXXX_C_EnableLuminosity` | `XXXX_CMD-LUMINOSITY-ENABLE` | BOOL | Activation de la mesure de luminosité. |
| `XXXX_C_ActiverMicrophone` / `XXXX_C_EnableMicrophone` | `XXXX_CMD-MICROPHONE-ENABLE` | BOOL | Activation du microphone. |
| `XXXX_C_ActiverCOV` / `XXXX_C_EnableCOV` | `XXXX_CMD-COV-ENABLE` | BOOL | Activation de la mesure des COV. |
| `XXXX_C_ActiverStockageLocal` / `XXXX_C_EnableLocalStorage` | `XXXX_CMD-LOCAL-STORAGE-ENABLE` | BOOL | Activation du stockage local. |
| `XXXX_C_ActiverCalibrationAutomatique` / `XXXX_C_EnableAutomaticCalibration` | `XXXX_CMD-CO2-CALIBRATION-ENABLE` | BOOL | Activation de la calibration automatique. |
| `XXXX_C_ActiverNotificationBuzzer` / `XXXX_C_EnableBuzzer` | `XXXX_CMD-BUZZER-ENABLE` | BOOL | Activation de la notification par buzzer. |
| `XXXX_C_ActiverConfirmationBuzzer` / `XXXX_C_EnableBuzzerConfirmation` | `XXXX_CMD-BUZZER-CONFIRMATION-ENABLE` | BOOL | Activation de la confirmation sonore (buzzer). |
| `XXXX_C_ActiverHistoriqueCO2` / `XXXX_C_EnableHistoricalCO2` | `XXXX_CMD-HISTORICAL-CO2-ENABLE` | BOOL | Activation de l'historique de CO2. |
| `XXXX_C_NumeroNouvelleMesure` / `XXXX_C_NumberNewMeasure` | `XXXX_CMD-DATALOG-RECORDS-NUMBER` | BYTE | Nombre de nouvelles mesures par message de datalog. |
| `XXXX_C_PeriodeTransmission` / `XXXX_C_NumberOfRecordsInADatalogMessage` | `XXXX_CMD-PERIOD-HISTORICAL-MESSAGE` | USHORT | Période de transmission des messages d'historique. |
| `XXXX_C_NumRpetitionMesures` / `XXXX_C_MeasurementRepetitionNbr` | `XXXX_CMD-MEASUREMENT-REPETITION-NUMBER` | BYTE | Nombre de répétitions des mesures. |
| `XXXX_SendCommand` | `XXXX_SEND-COMMAND` | BOOL | Donnée de déclenchement (paramètre `-TRGR`). Rôle exact [à confirmer]. |

**Remarque** : la donnée `XXXX_SEND-COMMAND` n'est pas créée lorsque l'interface d'échanges est une interface Sigfox.

## NEXELEC-INSAFE-PILOT

Données créées pour le modèle `NEXELEC-INSAFE-PILOT`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu. |
| `XXXX_Periode` / `XXXX_Period` | `XXXX_PERIOD` | USHORT | Période. |
| `XXXX_Conf Periode mesure` / `XXXX_Conf Measurement period` | `XXXX_CONF-MEAS-PERIOD` | USHORT | Configuration : période de mesure. |
| `XXXX_Conf Periode trame de vie` / `XXXX_Conf Keepalive period` | `XXXX_CONF-KEEPALIVE-PERIOD` | USHORT | Configuration : période de la trame de vie. |
| `XXXX_Conf Datalog decimation` | `XXXX_CONF-DATALOG-DECIMATION` | USHORT | Configuration : décimation du datalog. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité : °C. |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HUM` | DOUBLE | Humidité. Unité : %. |
| `XXXX_Delta temperature` / `XXXX_Temperature delta` | `XXXX_CONF-DELTA-TEMP` | DOUBLE | Configuration : delta de température. Unité : °C. |
| `XXXX_Delta humidite` / `XXXX_Humidity delta` | `XXXX_CONF-DELTA-HUM` | DOUBLE | Configuration : delta d'humidité. Unité : %. |
| `XXXX_Conf_T_TH1` | `XXXX_CONF-T-TH1` | DOUBLE | Configuration : seuil de température 1. Unité : °C. |
| `XXXX_Conf_T_TH2` | `XXXX_CONF-T-TH2` | DOUBLE | Configuration : seuil de température 2. Unité : %. |
| `XXXX_Indice IZIAIR` / `XXXX_IZIAIR index` | `XXXX_IAQ-GLOBAL` | BYTE | Indice global de qualité d'air IZIAIR. |
| `XXXX_Source IZIAIR` / `XXXX_IZIAIR source` | `XXXX_IAQ-SRC` | BYTE | Polluant principal (source) de l'indice IZIAIR. |
| `XXXX_IAQ DRY` | `XXXX_IAQ-DRY` | BYTE | Indicateur IAQ « DRY ». |
| `XXXX_IAQ MOULD` | `XXXX_IAQ-MOULD` | BYTE | Indicateur IAQ « MOULD ». |
| `XXXX_IAQ DM` | `XXXX_IAQ-DM` | BYTE | Indicateur IAQ « DM ». |
| `XXXX_HCI` | `XXXX_HCI` | BYTE | Indicateur HCI. |
| `XXXX_Indice de trame` / `XXXX_Frame index` | `XXXX_FRAME-INDEX` | BYTE | Index de trame. |
| `XXXX_Appui bouton` / `XXXX_Button` | `XXXX_BUTTON` | BYTE | Appui sur le bouton. |
| `XXXX_Niveau de batterie` / `XXXX_Battery level` | `XXXX_BATTERY` | BYTE | Niveau de batterie. |
| `XXXX_Temperature seuil_1` / `XXXX_Temperature threshold_1` | `XXXX_T-TH1` | BOOL | Dépassement du seuil de température 1. |
| `XXXX_Temperature seuil_2` / `XXXX_Temperature threshold_2` | `XXXX_T-TH2` | BOOL | Dépassement du seuil de température 2. |
| `XXXX_HW` | `XXXX_HW` | BOOL | Indicateur matériel (HW). |
| `XXXX_Bouton activer` / `XXXX_Button activate` | `XXXX_BUTTON-ACTIVATE` | BOOL | Bouton activé. |
| `XXXX_Datalog activer` / `XXXX_Datalog activate` | `XXXX_DATALOG-ACTIVATE` | BOOL | Datalog activé. |
| `XXXX_TempsReel activer` / `XXXX_RealTime activate` | `XXXX_REALTIME-ACTIVATE` | BOOL | Mode temps réel activé. |
| `XXXX_AlertesTemp activer` / `XXXX_TempAlerts activate` | `XXXX_TEMPALERTS-ACTIVATE` | BOOL | Alertes de température activées. |
| `XXXX_Trame de vie activer` / `XXXX_KeepAlive activate` | `XXXX_KEEPALIVE-ACTIVATE` | BOOL | Trame de vie activée. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_C_Led_activer` / `XXXX_SV_Led_activate` | `XXXX_3` | BOOL | Activation de la LED. |
| `XXXX_C_Bouton_activer` / `XXXX_SV_Button_activate` | `XXXX_4` | BOOL | Activation du bouton. |
| `XXXX_C_TempsReel_activer` / `XXXX_SV_RealTime_activate` | `XXXX_5` | BOOL | Activation du mode temps réel. |
| `XXXX_C_Datalog_activer` / `XXXX_SV_Datalog_activate` | `XXXX_6` | BOOL | Activation du datalog. |
| `XXXX_C_AlertesTemp_activer` / `XXXX_SV_TempAlerts_activate` | `XXXX_7` | BOOL | Activation des alertes de température. |
| `XXXX_C_Trame_de_vie_activer` / `XXXX_SV_KeepAlive_activate` | `XXXX_9` | BOOL | Activation de la trame de vie. |
| `XXXX_C_Conf_datalog_decimation` / `XXXX_SV_Conf_datalog_decimation` | `XXXX_11` | BYTE | Décimation du datalog. |
| `XXXX_C_Conf_T_TH1` / `XXXX_SV_Conf_T_TH1` | `XXXX_12` | FLOAT | Seuil de température 1. |
| `XXXX_C_Conf_T_TH2` / `XXXX_SV_Conf_T_TH2` | `XXXX_13` | FLOAT | Seuil de température 2. |
| `XXXX_C_Delta_temperature` / `XXXX_SV_Temperature_delta` | `XXXX_14` | FLOAT | Delta de température. |
| `XXXX_C_Delta_humidite` / `XXXX_SV_Humidity_delta` | `XXXX_15` | FLOAT | Delta d'humidité. |
| `XXXX_C_Conf_periode_trame_de_vie` / `XXXX_SV_Conf_keepAlive_period` | `XXXX_17` | BYTE | Période de la trame de vie. |
| `XXXX_C_Periode1_active` / `XXXX_SV_Period1_activate` | `XXXX_20/0` | BYTE | Activation de la période 1. |
| `XXXX_C_Heure_debut_periode1` / `XXXX_SV_Start_time_period1` | `XXXX_20/1` | BYTE | Heure de début de la période 1. |
| `XXXX_C_Duree_periode1` / `XXXX_SV_Duration_period1` | `XXXX_20/2` | BYTE | Durée de la période 1. |
| `XXXX_C_Periode2_active` / `XXXX_SV_Period2_activate` | `XXXX_21/0` | BYTE | Activation de la période 2. |
| `XXXX_C_Heure_debut_periode2` / `XXXX_SV_Start_time_period2` | `XXXX_21/1` | BYTE | Heure de début de la période 2. |
| `XXXX_C_Duree_periode2` / `XXXX_SV_Duration_period2` | `XXXX_21/2` | BYTE | Durée de la période 2. |
| `XXXX_C_Conf_RTC_annee` / `XXXX_SV_RTC_conf_year` | `XXXX_23/0` | BYTE | Réglage de l'horloge : année. |
| `XXXX_C_Conf_RTC_mois` / `XXXX_SV_RTC_conf_month` | `XXXX_23/1` | BYTE | Réglage de l'horloge : mois. |
| `XXXX_C_Conf_RTC_jours` / `XXXX_SV_RTC_conf_day` | `XXXX_23/2` | BYTE | Réglage de l'horloge : jour. |
| `XXXX_C_Conf_RTC_heure` / `XXXX_SV_RTC_conf_hours` | `XXXX_23/3` | BYTE | Réglage de l'horloge : heure. |
| `XXXX_C_Conf_RTC_minutes` / `XXXX_SV_RTC_conf_minutes` | `XXXX_23/4` | BYTE | Réglage de l'horloge : minutes. |
| `XXXX_C_Conf_RTC_secondes` / `XXXX_SV_RTC_conf_seconds` | `XXXX_23/5` | BYTE | Réglage de l'horloge : secondes. |
| `XXXX_SendCommand` | `XXXX_SEND-COMMAND` | BOOL | Donnée de déclenchement (paramètre `-TRGR`). Rôle exact [à confirmer]. |

**Remarque** : la donnée `XXXX_SEND-COMMAND` n'est pas créée lorsque l'interface d'échanges est une interface Sigfox.

## NEXELEC-INSAFE-CARBON

Données créées pour le modèle `NEXELEC-INSAFE-CARBON`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu. |
| `XXXX_Periode` / `XXXX_Period` | `XXXX_PERIOD` | USHORT | Période. |
| `XXXX_Conf Periode mesure` / `XXXX_Conf Measurement period` | `XXXX_CONF-MEAS-PERIOD` | USHORT | Configuration : période de mesure. |
| `XXXX_Conf Periode trame de vie` / `XXXX_Conf Keepalive period` | `XXXX_CONF-KEEPALIVE-PERIOD` | USHORT | Configuration : période de la trame de vie. |
| `XXXX_Conf Datalog decimation` | `XXXX_CONF-DATALOG-DECIMATION` | USHORT | Configuration : décimation du datalog. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité : °C. |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HUM` | DOUBLE | Humidité. Unité : %. |
| `XXXX_Delta temperature` / `XXXX_Temperature delta` | `XXXX_CONF-DELTA-TEMP` | DOUBLE | Configuration : delta de température. Unité : °C. |
| `XXXX_Delta humidite` / `XXXX_Humidity delta` | `XXXX_CONF-DELTA-HUM` | DOUBLE | Configuration : delta d'humidité. Unité : %. |
| `XXXX_Conf_T_TH1` | `XXXX_CONF-T-TH1` | DOUBLE | Configuration : seuil de température 1. Unité : °C. |
| `XXXX_Conf_T_TH2` | `XXXX_CONF-T-TH2` | DOUBLE | Configuration : seuil de température 2. Unité : %. |
| `XXXX_Indice IZIAIR` / `XXXX_IZIAIR index` | `XXXX_IAQ-GLOBAL` | BYTE | Indice global de qualité d'air IZIAIR. |
| `XXXX_Source IZIAIR` / `XXXX_IZIAIR source` | `XXXX_IAQ-SRC` | BYTE | Polluant principal (source) de l'indice IZIAIR. |
| `XXXX_IAQ DRY` | `XXXX_IAQ-DRY` | BYTE | Indicateur IAQ « DRY ». |
| `XXXX_IAQ MOULD` | `XXXX_IAQ-MOULD` | BYTE | Indicateur IAQ « MOULD ». |
| `XXXX_IAQ DM` | `XXXX_IAQ-DM` | BYTE | Indicateur IAQ « DM ». |
| `XXXX_HCI` | `XXXX_HCI` | BYTE | Indicateur HCI. |
| `XXXX_Indice de trame` / `XXXX_Frame index` | `XXXX_FRAME-INDEX` | BYTE | Index de trame. |
| `XXXX_Appui bouton` / `XXXX_Button` | `XXXX_BUTTON` | BYTE | Appui sur le bouton. |
| `XXXX_Niveau de batterie` / `XXXX_Battery level` | `XXXX_BATTERY` | BYTE | Niveau de batterie. |
| `XXXX_Temperature seuil_1` / `XXXX_Temperature threshold_1` | `XXXX_T-TH1` | BOOL | Dépassement du seuil de température 1. |
| `XXXX_Temperature seuil_2` / `XXXX_Temperature threshold_2` | `XXXX_T-TH2` | BOOL | Dépassement du seuil de température 2. |
| `XXXX_HW` | `XXXX_HW` | BOOL | Indicateur matériel (HW). |
| `XXXX_Bouton activer` / `XXXX_Button activate` | `XXXX_BUTTON-ACTIVATE` | BOOL | Bouton activé. |
| `XXXX_Datalog activer` / `XXXX_Datalog activate` | `XXXX_DATALOG-ACTIVATE` | BOOL | Datalog activé. |
| `XXXX_TempsReel activer` / `XXXX_RealTime activate` | `XXXX_REALTIME-ACTIVATE` | BOOL | Mode temps réel activé. |
| `XXXX_AlertesTemp activer` / `XXXX_TempAlerts activate` | `XXXX_TEMPALERTS-ACTIVATE` | BOOL | Alertes de température activées. |
| `XXXX_Trame de vie activer` / `XXXX_KeepAlive activate` | `XXXX_KEEPALIVE-ACTIVATE` | BOOL | Trame de vie activée. |
| `XXXX_Co2` | `XXXX_CO2` | USHORT | Concentration en CO2. Unité : ppm. |
| `XXXX_Delta Co2` | `XXXX_CONF-DELTA-CO2` | USHORT | Configuration : delta de CO2. Unité : ppm. |
| `XXXX_Compteur activation produit` / `XXXX_Product activation counter` | `XXXX_PRODUCT-ACTIV-COUNTER` | USHORT | Compteur d'activation du produit. Unité : mois. |
| `XXXX_Auto-calibration CO2` / `XXXX_CO2 self-calibration` | `XXXX_AUTOCALIBRATION-CO2` | USHORT | Auto-calibration du CO2. Unité : ppm. |
| `XXXX_Conf_T_CO2_1` | `XXXX_CONF-T-CO2-1` | USHORT | Configuration : seuil de CO2 1. Unité : ppm. |
| `XXXX_Conf_T_CO2_2` | `XXXX_CONF-T-CO2-2` | USHORT | Configuration : seuil de CO2 2. Unité : ppm. |
| `XXXX_Heure debut periode1` / `XXXX_Start time period1` | `XXXX_START-TIME-PERIOD1` | USHORT | Heure de début de la période 1. |
| `XXXX_Heure debut periode2` / `XXXX_Start time period2` | `XXXX_START-TIME-PERIOD2` | USHORT | Heure de début de la période 2. |
| `XXXX_Duree periode1` / `XXXX_Duration period1` | `XXXX_DURATION-PERIOD1` | USHORT | Durée de la période 1. |
| `XXXX_Duree periode2` / `XXXX_Duration period2` | `XXXX_DURATION-PERIOD2` | USHORT | Durée de la période 2. |
| `XXXX_Conf altitude` | `XXXX_CONF-ALTITUDE` | USHORT | Configuration : altitude. |
| `XXXX_IAQ Co2` | `XXXX_IAQ-CO2` | BYTE | Indice IZIAIR lié au CO2. |
| `XXXX_ANNEE statut` / `XXXX_Status year` | `XXXX_STATUS-YEAR` | BYTE | Date du statut : année. |
| `XXXX_Mois statut` / `XXXX_Status month` | `XXXX_STATUS-MONTH` | BYTE | Date du statut : mois. |
| `XXXX_Jour statut` / `XXXX_Status day` | `XXXX_STATUS-DAY` | BYTE | Date du statut : jour. |
| `XXXX_Heure statut` / `XXXX_Status hour` | `XXXX_STATUS-HOUR` | BYTE | Date du statut : heure. |
| `XXXX_Minute statut` / `XXXX_Status minute` | `XXXX_STATUS-MINUTE` | BYTE | Date du statut : minute. |
| `XXXX_Periode1 activer` / `XXXX_Period1 activate` | `XXXX_PERIOD1-ACTIVATE` | BYTE | Activation de la période 1. |
| `XXXX_Periode2 activer` / `XXXX_Period2 activate` | `XXXX_PERIOD2-ACTIVATE` | BYTE | Activation de la période 2. |
| `XXXX_Co2 seuil_1` / `XXXX_Co2 threshold_1` | `XXXX_T-CO2-1` | BOOL | Dépassement du seuil de CO2 1. |
| `XXXX_Co2 seuil_2` / `XXXX_Co2 threshold_2` | `XXXX_T-CO2-2` | BOOL | Dépassement du seuil de CO2 2. |
| `XXXX_Co2 activer` / `XXXX_Co2 activate` | `XXXX_CO2-ACTIVATE` | BOOL | Mesure de CO2 activée. |
| `XXXX_LED activer` / `XXXX_LED activate` | `XXXX_LED-ACTIVATE` | BOOL | LED activée. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_C_AlertesCO2_activer` / `XXXX_SV_CO2Alerts_activate` | `XXXX_8` | BOOL | Activation des alertes CO2. |
| `XXXX_C_Delta_Co2` / `XXXX_SV_Delta_Co2` | `XXXX_16` | FLOAT | Delta de CO2. |
| `XXXX_C_Altitude` / `XXXX_SV_Altitude` | `XXXX_22` | FLOAT | Altitude. |
| `XXXX_C_Led_activer` / `XXXX_SV_Led_activate` | `XXXX_3` | BOOL | Activation de la LED. |
| `XXXX_C_Bouton_activer` / `XXXX_SV_Button_activate` | `XXXX_4` | BOOL | Activation du bouton. |
| `XXXX_C_TempsReel_activer` / `XXXX_SV_RealTime_activate` | `XXXX_5` | BOOL | Activation du mode temps réel. |
| `XXXX_C_Datalog_activer` / `XXXX_SV_Datalog_activate` | `XXXX_6` | BOOL | Activation du datalog. |
| `XXXX_C_AlertesTemp_activer` / `XXXX_SV_TempAlerts_activate` | `XXXX_7` | BOOL | Activation des alertes de température. |
| `XXXX_C_Trame_de_vie_activer` / `XXXX_SV_KeepAlive_activate` | `XXXX_9` | BOOL | Activation de la trame de vie. |
| `XXXX_C_Conf_datalog_decimation` / `XXXX_SV_Conf_datalog_decimation` | `XXXX_11` | BYTE | Décimation du datalog. |
| `XXXX_C_Conf_T_TH1` / `XXXX_SV_Conf_T_TH1` | `XXXX_12` | FLOAT | Seuil de température 1. |
| `XXXX_C_Conf_T_TH2` / `XXXX_SV_Conf_T_TH2` | `XXXX_13` | FLOAT | Seuil de température 2. |
| `XXXX_C_Delta_temperature` / `XXXX_SV_Temperature_delta` | `XXXX_14` | FLOAT | Delta de température. |
| `XXXX_C_Delta_humidite` / `XXXX_SV_Humidity_delta` | `XXXX_15` | FLOAT | Delta d'humidité. |
| `XXXX_C_Conf_periode_trame_de_vie` / `XXXX_SV_Conf_keepAlive_period` | `XXXX_17` | BYTE | Période de la trame de vie. |
| `XXXX_C_Periode1_active` / `XXXX_SV_Period1_activate` | `XXXX_20/0` | BYTE | Activation de la période 1. |
| `XXXX_C_Heure_debut_periode1` / `XXXX_SV_Start_time_period1` | `XXXX_20/1` | BYTE | Heure de début de la période 1. |
| `XXXX_C_Duree_periode1` / `XXXX_SV_Duration_period1` | `XXXX_20/2` | BYTE | Durée de la période 1. |
| `XXXX_C_Periode2_active` / `XXXX_SV_Period2_activate` | `XXXX_21/0` | BYTE | Activation de la période 2. |
| `XXXX_C_Heure_debut_periode2` / `XXXX_SV_Start_time_period2` | `XXXX_21/1` | BYTE | Heure de début de la période 2. |
| `XXXX_C_Duree_periode2` / `XXXX_SV_Duration_period2` | `XXXX_21/2` | BYTE | Durée de la période 2. |
| `XXXX_C_Conf_RTC_annee` / `XXXX_SV_RTC_conf_year` | `XXXX_23/0` | BYTE | Réglage de l'horloge : année. |
| `XXXX_C_Conf_RTC_mois` / `XXXX_SV_RTC_conf_month` | `XXXX_23/1` | BYTE | Réglage de l'horloge : mois. |
| `XXXX_C_Conf_RTC_jours` / `XXXX_SV_RTC_conf_day` | `XXXX_23/2` | BYTE | Réglage de l'horloge : jour. |
| `XXXX_C_Conf_RTC_heure` / `XXXX_SV_RTC_conf_hours` | `XXXX_23/3` | BYTE | Réglage de l'horloge : heure. |
| `XXXX_C_Conf_RTC_minutes` / `XXXX_SV_RTC_conf_minutes` | `XXXX_23/4` | BYTE | Réglage de l'horloge : minutes. |
| `XXXX_C_Conf_RTC_secondes` / `XXXX_SV_RTC_conf_seconds` | `XXXX_23/5` | BYTE | Réglage de l'horloge : secondes. |
| `XXXX_SendCommand` | `XXXX_SEND-COMMAND` | BOOL | Donnée de déclenchement (paramètre `-TRGR`). Rôle exact [à confirmer]. |

**Remarque** : la donnée `XXXX_SEND-COMMAND` n'est pas créée lorsque l'interface d'échanges est une interface Sigfox.

## NEXELEC-INSAFE-CARBON-V2

Données créées pour le modèle `NEXELEC-INSAFE-CARBON-V2`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu. |
| `XXXX_Periode` / `XXXX_Period` | `XXXX_PERIOD` | USHORT | Période. |
| `XXXX_Conf Periode mesure` / `XXXX_Conf Measurement period` | `XXXX_CONF-MEAS-PERIOD` | USHORT | Configuration : période de mesure. |
| `XXXX_Conf Periode trame de vie` / `XXXX_Conf Keepalive period` | `XXXX_CONF-KEEPALIVE-PERIOD` | USHORT | Configuration : période de la trame de vie. |
| `XXXX_Conf Datalog decimation` | `XXXX_CONF-DATALOG-DECIMATION` | USHORT | Configuration : décimation du datalog. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité : °C. |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HUM` | DOUBLE | Humidité. Unité : %. |
| `XXXX_Delta temperature` / `XXXX_Temperature delta` | `XXXX_CONF-DELTA-TEMP` | DOUBLE | Configuration : delta de température. Unité : °C. |
| `XXXX_Delta humidite` / `XXXX_Humidity delta` | `XXXX_CONF-DELTA-HUM` | DOUBLE | Configuration : delta d'humidité. Unité : %. |
| `XXXX_Conf_T_TH1` | `XXXX_CONF-T-TH1` | DOUBLE | Configuration : seuil de température 1. Unité : °C. |
| `XXXX_Conf_T_TH2` | `XXXX_CONF-T-TH2` | DOUBLE | Configuration : seuil de température 2. Unité : %. |
| `XXXX_Indice IZIAIR` / `XXXX_IZIAIR index` | `XXXX_IAQ-GLOBAL` | BYTE | Indice global de qualité d'air IZIAIR. |
| `XXXX_Source IZIAIR` / `XXXX_IZIAIR source` | `XXXX_IAQ-SRC` | BYTE | Polluant principal (source) de l'indice IZIAIR. |
| `XXXX_IAQ DRY` | `XXXX_IAQ-DRY` | BYTE | Indicateur IAQ « DRY ». |
| `XXXX_IAQ MOULD` | `XXXX_IAQ-MOULD` | BYTE | Indicateur IAQ « MOULD ». |
| `XXXX_IAQ DM` | `XXXX_IAQ-DM` | BYTE | Indicateur IAQ « DM ». |
| `XXXX_HCI` | `XXXX_HCI` | BYTE | Indicateur HCI. |
| `XXXX_Indice de trame` / `XXXX_Frame index` | `XXXX_FRAME-INDEX` | BYTE | Index de trame. |
| `XXXX_Appui bouton` / `XXXX_Button` | `XXXX_BUTTON` | BYTE | Appui sur le bouton. |
| `XXXX_Niveau de batterie` / `XXXX_Battery level` | `XXXX_BATTERY` | BYTE | Niveau de batterie. |
| `XXXX_Temperature seuil_1` / `XXXX_Temperature threshold_1` | `XXXX_T-TH1` | BOOL | Dépassement du seuil de température 1. |
| `XXXX_Temperature seuil_2` / `XXXX_Temperature threshold_2` | `XXXX_T-TH2` | BOOL | Dépassement du seuil de température 2. |
| `XXXX_HW` | `XXXX_HW` | BOOL | Indicateur matériel (HW). |
| `XXXX_Bouton activer` / `XXXX_Button activate` | `XXXX_BUTTON-ACTIVATE` | BOOL | Bouton activé. |
| `XXXX_Datalog activer` / `XXXX_Datalog activate` | `XXXX_DATALOG-ACTIVATE` | BOOL | Datalog activé. |
| `XXXX_TempsReel activer` / `XXXX_RealTime activate` | `XXXX_REALTIME-ACTIVATE` | BOOL | Mode temps réel activé. |
| `XXXX_AlertesTemp activer` / `XXXX_TempAlerts activate` | `XXXX_TEMPALERTS-ACTIVATE` | BOOL | Alertes de température activées. |
| `XXXX_Trame de vie activer` / `XXXX_KeepAlive activate` | `XXXX_KEEPALIVE-ACTIVATE` | BOOL | Trame de vie activée. |
| `XXXX_Co2` | `XXXX_CO2` | USHORT | Concentration en CO2. Unité : ppm. |
| `XXXX_Delta Co2` | `XXXX_CONF-DELTA-CO2` | USHORT | Configuration : delta de CO2. Unité : ppm. |
| `XXXX_Compteur activation produit` / `XXXX_Product activation counter` | `XXXX_PRODUCT-ACTIV-COUNTER` | USHORT | Compteur d'activation du produit. Unité : mois. |
| `XXXX_Auto-calibration CO2` / `XXXX_CO2 self-calibration` | `XXXX_AUTOCALIBRATION-CO2` | USHORT | Auto-calibration du CO2. Unité : ppm. |
| `XXXX_Conf_T_CO2_1` | `XXXX_CONF-T-CO2-1` | USHORT | Configuration : seuil de CO2 1. Unité : ppm. |
| `XXXX_Conf_T_CO2_2` | `XXXX_CONF-T-CO2-2` | USHORT | Configuration : seuil de CO2 2. Unité : ppm. |
| `XXXX_Heure debut periode1` / `XXXX_Start time period1` | `XXXX_START-TIME-PERIOD1` | USHORT | Heure de début de la période 1. |
| `XXXX_Heure debut periode2` / `XXXX_Start time period2` | `XXXX_START-TIME-PERIOD2` | USHORT | Heure de début de la période 2. |
| `XXXX_Duree periode1` / `XXXX_Duration period1` | `XXXX_DURATION-PERIOD1` | USHORT | Durée de la période 1. |
| `XXXX_Duree periode2` / `XXXX_Duration period2` | `XXXX_DURATION-PERIOD2` | USHORT | Durée de la période 2. |
| `XXXX_Conf altitude` | `XXXX_CONF-ALTITUDE` | USHORT | Configuration : altitude. |
| `XXXX_IAQ Co2` | `XXXX_IAQ-CO2` | BYTE | Indice IZIAIR lié au CO2. |
| `XXXX_ANNEE statut` / `XXXX_Status year` | `XXXX_STATUS-YEAR` | BYTE | Date du statut : année. |
| `XXXX_Mois statut` / `XXXX_Status month` | `XXXX_STATUS-MONTH` | BYTE | Date du statut : mois. |
| `XXXX_Jour statut` / `XXXX_Status day` | `XXXX_STATUS-DAY` | BYTE | Date du statut : jour. |
| `XXXX_Heure statut` / `XXXX_Status hour` | `XXXX_STATUS-HOUR` | BYTE | Date du statut : heure. |
| `XXXX_Minute statut` / `XXXX_Status minute` | `XXXX_STATUS-MINUTE` | BYTE | Date du statut : minute. |
| `XXXX_Periode1 activer` / `XXXX_Period1 activate` | `XXXX_PERIOD1-ACTIVATE` | BYTE | Activation de la période 1. |
| `XXXX_Periode2 activer` / `XXXX_Period2 activate` | `XXXX_PERIOD2-ACTIVATE` | BYTE | Activation de la période 2. |
| `XXXX_Co2 seuil_1` / `XXXX_Co2 threshold_1` | `XXXX_T-CO2-1` | BOOL | Dépassement du seuil de CO2 1. |
| `XXXX_Co2 seuil_2` / `XXXX_Co2 threshold_2` | `XXXX_T-CO2-2` | BOOL | Dépassement du seuil de CO2 2. |
| `XXXX_Co2 activer` / `XXXX_Co2 activate` | `XXXX_CO2-ACTIVATE` | BOOL | Mesure de CO2 activée. |
| `XXXX_LED activer` / `XXXX_LED activate` | `XXXX_LED-ACTIVATE` | BOOL | LED activée. |
| `XXXX_Conf statut NFC` / `XXXX_Conf NFC status` | `XXXX_CONF-NFC-STATUS` | BYTE | Configuration : statut NFC. |
| `XXXX_Conf version SW` / `XXXX_Conf SW version` | `XXXX_CONF-SW-VERSION` | USHORT | Configuration : version logicielle. |
| `XXXX_LED orange activer` / `XXXX_Orange LED activate` | `XXXX_ORANGE-LED-ACTIVATE` | BOOL | LED orange activée. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_C_AlertesCO2_activer` / `XXXX_SV_CO2Alerts_activate` | `XXXX_8` | BOOL | Activation des alertes CO2. |
| `XXXX_C_Delta_Co2` / `XXXX_SV_Delta_Co2` | `XXXX_16` | FLOAT | Delta de CO2. |
| `XXXX_C_Altitude` / `XXXX_SV_Altitude` | `XXXX_22` | FLOAT | Altitude. |
| `XXXX_C_Led_activer` / `XXXX_SV_Led_activate` | `XXXX_3` | BOOL | Activation de la LED. |
| `XXXX_C_Bouton_activer` / `XXXX_SV_Button_activate` | `XXXX_4` | BOOL | Activation du bouton. |
| `XXXX_C_TempsReel_activer` / `XXXX_SV_RealTime_activate` | `XXXX_5` | BOOL | Activation du mode temps réel. |
| `XXXX_C_Datalog_activer` / `XXXX_SV_Datalog_activate` | `XXXX_6` | BOOL | Activation du datalog. |
| `XXXX_C_AlertesTemp_activer` / `XXXX_SV_TempAlerts_activate` | `XXXX_7` | BOOL | Activation des alertes de température. |
| `XXXX_C_Trame_de_vie_activer` / `XXXX_SV_KeepAlive_activate` | `XXXX_9` | BOOL | Activation de la trame de vie. |
| `XXXX_C_Conf_datalog_decimation` / `XXXX_SV_Conf_datalog_decimation` | `XXXX_11` | BYTE | Décimation du datalog. |
| `XXXX_C_Conf_T_TH1` / `XXXX_SV_Conf_T_TH1` | `XXXX_12` | FLOAT | Seuil de température 1. |
| `XXXX_C_Conf_T_TH2` / `XXXX_SV_Conf_T_TH2` | `XXXX_13` | FLOAT | Seuil de température 2. |
| `XXXX_C_Delta_temperature` / `XXXX_SV_Temperature_delta` | `XXXX_14` | FLOAT | Delta de température. |
| `XXXX_C_Delta_humidite` / `XXXX_SV_Humidity_delta` | `XXXX_15` | FLOAT | Delta d'humidité. |
| `XXXX_C_Conf_periode_trame_de_vie` / `XXXX_SV_Conf_keepAlive_period` | `XXXX_17` | BYTE | Période de la trame de vie. |
| `XXXX_C_Periode1_active` / `XXXX_SV_Period1_activate` | `XXXX_20/0` | BYTE | Activation de la période 1. |
| `XXXX_C_Heure_debut_periode1` / `XXXX_SV_Start_time_period1` | `XXXX_20/1` | BYTE | Heure de début de la période 1. |
| `XXXX_C_Duree_periode1` / `XXXX_SV_Duration_period1` | `XXXX_20/2` | BYTE | Durée de la période 1. |
| `XXXX_C_Periode2_active` / `XXXX_SV_Period2_activate` | `XXXX_21/0` | BYTE | Activation de la période 2. |
| `XXXX_C_Heure_debut_periode2` / `XXXX_SV_Start_time_period2` | `XXXX_21/1` | BYTE | Heure de début de la période 2. |
| `XXXX_C_Duree_periode2` / `XXXX_SV_Duration_period2` | `XXXX_21/2` | BYTE | Durée de la période 2. |
| `XXXX_C_Conf_RTC_annee` / `XXXX_SV_RTC_conf_year` | `XXXX_23/0` | BYTE | Réglage de l'horloge : année. |
| `XXXX_C_Conf_RTC_mois` / `XXXX_SV_RTC_conf_month` | `XXXX_23/1` | BYTE | Réglage de l'horloge : mois. |
| `XXXX_C_Conf_RTC_jours` / `XXXX_SV_RTC_conf_day` | `XXXX_23/2` | BYTE | Réglage de l'horloge : jour. |
| `XXXX_C_Conf_RTC_heure` / `XXXX_SV_RTC_conf_hours` | `XXXX_23/3` | BYTE | Réglage de l'horloge : heure. |
| `XXXX_C_Conf_RTC_minutes` / `XXXX_SV_RTC_conf_minutes` | `XXXX_23/4` | BYTE | Réglage de l'horloge : minutes. |
| `XXXX_C_Conf_RTC_secondes` / `XXXX_SV_RTC_conf_seconds` | `XXXX_23/5` | BYTE | Réglage de l'horloge : secondes. |
| `XXXX_SendCommand` | `XXXX_SEND-COMMAND` | BOOL | Donnée de déclenchement (paramètre `-TRGR`). Rôle exact [à confirmer]. |

**Remarque** : la donnée `XXXX_SEND-COMMAND` n'est pas créée lorsque l'interface d'échanges est une interface Sigfox.
