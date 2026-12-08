---
module: DIEHL
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Vérification et mise à jour sur le décodeur IoT DevI/O 17.5 (modèles, adresses, formats, sens)
    version: '17.5'
---

# DIEHL

Cette page décrit les données créées par DevI/O pour les compteurs DIEHL (compteurs d'énergie thermique M-Bus, compteurs d'eau HRLc G3 et IZAR RC IoT). Elle couvre aussi le compteur ITRON-CMI4130, traité par le même décodeur que les compteurs DIEHL SHARKY-775 et SCYLAR-INT8.

Les données sont créées par l'autodécouverte des interfaces d'échanges IoT de DevI/O qui utilisent le décodeur IoT commun : LoRaWAN, Orange, Sigfox et Objenious. Elles sont décrites ci-dessous modèle par modèle ; le modèle est le type de capteur indiqué dans la configuration (fichier des capteurs ou type de l'équipement DevI/O).

**Remarque** : saisissez le nom du modèle en respectant la casse indiquée dans les titres ci-dessous. Le choix du décodeur ne tient pas compte de la casse, mais la création des données compare le nom exact du modèle : avec une casse différente, une partie des données n'est pas créée.

Conventions des tableaux :

- « XXXX » représente l'identifiant du capteur : l'adresse du capteur (par exemple le DevEUI en LoRaWAN) est placée devant l'adresse de chaque donnée, séparée par « _ ». Dans le mnémonique, ce préfixe est omis lorsque l'équipement DevI/O ne gère qu'un seul capteur. Avec l'interface Objenious, ni l'adresse ni le mnémonique ne sont préfixés.
- Le mnémonique est créé en français lorsque le paramètre `-FR` est positionné sur l'équipement DevI/O, en anglais sinon. Lorsque les deux libellés diffèrent, ils sont donnés sous la forme « français / anglais ».
- Les données UPLINK sont des données en lecture, alimentées par les trames reçues du capteur. Les données DOWNLINK sont des données en lecture/écriture, regroupées dans le bloc DOWNLINK du capteur ; ce bloc n'est créé que si la liaison descendante est activée pour le capteur (ou pour l'interface d'échanges, selon l'interface).
- « Unité déclarée » et « libellé état 0 / état 1 » reprennent les valeurs renseignées par DevI/O dans les paramètres de la donnée.
- Les données de qualité de liaison (rapport signal/bruit, puissance du signal, compteur de trames, etc.) ajoutées par l'interface d'échanges elle-même ne sont pas reprises dans cette page : elles dépendent de l'interface et non du modèle de capteur.

## DIEHL-SHARKY-775 et DIEHL-SCYLAR-INT8

Ces deux compteurs d'énergie thermique créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. Unité déclarée : « 0x1E=Standard 0x23=Combined head/cooling ». |
| `XXXX_Energie` / `XXXX_Energy` | `XXXX_ENERGY` | DOUBLE | Énergie. Unité déclarée : « kW/h ». |
| `XXXX_EnergieFroid` / `XXXX_CoolingEnergy` | `XXXX_COOLING_ENERGY` | DOUBLE | Énergie froid. Unité déclarée : « kW/h ». |
| `XXXX_Volume` | `XXXX_VOLUME` | DOUBLE | Volume. Unité déclarée : « m3 ». |
| `XXXX_Puissance` / `XXXX_Power` | `XXXX_POWER` | DOUBLE | Puissance. Unité déclarée : « kW ». |
| `XXXX_Debit` / `XXXX_Flow` | `XXXX_FLOW` | DOUBLE | Débit. Unité déclarée : « m3/h ». |
| `XXXX_TemperatureAller` / `XXXX_ForwardTemperature` | `XXXX_FORWARD_TEMP` | DOUBLE | Température aller. Unité déclarée : « Celsius ». |
| `XXXX_TemperatureRetour` / `XXXX_ReturnTemperature` | `XXXX_RETURN_TEMP` | DOUBLE | Température retour. Unité déclarée : « Celsius ». |
| `XXXX_IdCompteur` / `XXXX_MeterId` | `XXXX_METER_ID` | UINT | Identifiant du compteur. |
| `XXXX_CodeFabricant` / `XXXX_MeterManuFacturer` | `XXXX_METER_MANUFACTURER` | USHORT | Code fabricant du compteur. |
| `XXXX_VersionCompteur` / `XXXX_MeterVersion` | `XXXX_METER_VERSION` | BYTE | Version du compteur. |
| `XXXX_TypeCompteur` / `XXXX_DeviceType` | `XXXX_DEVICE_TYPE` | BYTE | Type de compteur. |
| `XXXX_CodesErreurs` / `XXXX_ErrorFlags` | `XXXX_ERROR_FLAG` | BYTE | Codes d'erreur du compteur. |

**DOWNLINK**

Aucune donnée en écriture.

## ITRON-CMI4130

Compteur ITRON pris en charge par le même décodeur que les compteurs DIEHL SHARKY-775 et SCYLAR-INT8.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. Unité déclarée : « 0x1E=Standard 0x23=Combined head/cooling ». |
| `XXXX_Energie` / `XXXX_Energy` | `XXXX_ENERGY` | DOUBLE | Énergie. Unité déclarée : « kW/h ». |
| `XXXX_EnergieFroid` / `XXXX_CoolingEnergy` | `XXXX_COOLING_ENERGY` | DOUBLE | Énergie froid. Unité déclarée : « kW/h ». |
| `XXXX_Volume` | `XXXX_VOLUME` | DOUBLE | Volume. Unité déclarée : « m3 ». |
| `XXXX_Puissance` / `XXXX_Power` | `XXXX_POWER` | DOUBLE | Puissance. Unité déclarée : « kW ». |
| `XXXX_Debit` / `XXXX_Flow` | `XXXX_FLOW` | DOUBLE | Débit. Unité déclarée : « m3/h ». |
| `XXXX_TemperatureAller` / `XXXX_ForwardTemperature` | `XXXX_FORWARD_TEMP` | DOUBLE | Température aller. Unité déclarée : « Celsius ». |
| `XXXX_TemperatureRetour` / `XXXX_ReturnTemperature` | `XXXX_RETURN_TEMP` | DOUBLE | Température retour. Unité déclarée : « Celsius ». |
| `XXXX_NumeroSerie` / `XXXX_SerialNumber` | `XXXX_SERIAL_NUMBER` | UINT | Numéro de série du compteur. |
| `XXXX_CodesErreurs` / `XXXX_ErrorFlags` | `XXXX_ERROR_FLAG2` | USHORT | Codes d'erreur du compteur. |

**DOWNLINK**

Aucune donnée en écriture.

## DIEHL-HRLc-G3-Sigfox

Compteur d'eau DIEHL HRLc G3, encodage Sigfox.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_NumeroSequenceTrame` | `XXXX_FrameSequenceNumber` | BYTE | Numéro de séquence de la trame. |
| `XXXX_NumeroSequenceAlarme` / `XXXX_AlarmSequenceNumber` | `XXXX_AlarmSequenceNumber` | BYTE | Numéro de séquence d'alarme. |
| `XXXX_TypeCompteur` / `XXXX_MeterKey` | `XXXX_MeterKey` | BYTE | Type (clé) du compteur. |
| `XXXX_MAAL_EnCours` / `XXXX_MAAL_Inprogress` | `XXXX_MAAL_Inprogress` | BOOL | Alarme compteur (MAAL) : alarme en cours. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MAAL_Metrologie` / `XXXX_MAAL_Metrology` | `XXXX_MAAL_Metrology` | BOOL | Alarme compteur (MAAL) : métrologie. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MAAL_Systeme` / `XXXX_MAAL_System` | `XXXX_MAAL_System` | BOOL | Alarme compteur (MAAL) : système. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MAAL_Alterer` / `XXXX_MAAL_Tamper` | `XXXX_MAAL_Tamper` | BOOL | Alarme compteur (MAAL) : fraude. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MAAL_QualiteEau` / `XXXX_MAAL_WaterQuality` | `XXXX_MAAL_WaterQuality` | BOOL | Alarme compteur (MAAL) : qualité de l'eau. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MAAL_PersistanceFlux` / `XXXX_MAAL_FlowPersistence` | `XXXX_MAAL_FlowPersistence` | BYTE | Alarme compteur (MAAL) : persistance de débit. Unité déclarée : « 0=Nothing 1=Pastpersistence 2=Inprogress 3=Impacting ». |
| `XXXX_MAAL_ArretFuites` / `XXXX_MAAL_StopsLeaks` | `XXXX_MAAL_StopsLeaks` | BOOL | Alarme compteur (MAAL) : arrêts / fuites. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_ModuleAltere` / `XXXX_MIAL_ModuleTampered` | `XXXX_MIAL_ModuleTampered` | BOOL | Alarme module (MIAL) : module altéré. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_EchecEtapeAcquisition` / `XXXX_MIAL_AcquisitionStageFailure` | `XXXX_MIAL_AcquisitionStageFailure` | BOOL | Alarme module (MIAL) : échec de l'étage d'acquisition. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_CompteurBloque` / `XXXX_MIAL_BlockedMeter` | `XXXX_MIAL_BlockedMeter` | BOOL | Alarme module (MIAL) : compteur bloqué. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_DebordementPetitFormat` / `XXXX_MIAL_OverflowSmallSize` | `XXXX_MIAL_OverflowSmallSize` | BOOL | Alarme module (MIAL) : dépassement petit calibre. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_DebordementGrandFormat` / `XXXX_MIAL_OverflowLargeSize` | `XXXX_MIAL_OverflowLargeSize` | BOOL | Alarme module (MIAL) : dépassement gros calibre. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_Batterie` / `XXXX_MIAL_Battery` | `XXXX_MIAL_Battery` | BOOL | Alarme module (MIAL) : batterie. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_HorlogeMAJ` / `XXXX_MIAL_ClockUpdated` | `XXXX_MIAL_ClockUpdated` | BOOL | Alarme module (MIAL) : horloge mise à jour. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_ModuleReconfigure` / `XXXX_MIAL_ModuleReconfigured` | `XXXX_MIAL_ModuleReconfigured` | BOOL | Alarme module (MIAL) : module reconfiguré. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_ReceptionBruit` / `XXXX_MIAL_NoiseReception` | `XXXX_MIAL_NoiseReception` | BOOL | Alarme module (MIAL) : réception de bruit. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_BasseTemperature` / `XXXX_MIAL_LowTemperature` | `XXXX_MIAL_LowTemperature` | BOOL | Alarme module (MIAL) : basse température. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_CompteurInverse` / `XXXX_MIAL_ReversedMeter` | `XXXX_MIAL_ReversedMeter` | BOOL | Alarme module (MIAL) : compteur inversé. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_IndiceCompteur` / `XXXX_Index` | `XXXX_Index` | UINT | Index du compteur. Unité déclarée : « Pulse ». |
| `XXXX_PersistanceZeroDebitJour` / `XXXX_PersistenceZeroFlowDay` | `XXXX_PersistenceZeroFlowDay` | BYTE | Persistance de débit nul sur la journée. |
| `XXXX_DebitMinJour` / `XXXX_MinFlowDay` | `XXXX_MinFlowDay` | INT | Débit minimal de la journée. Unité déclarée : « Pulse/h ». |
| `XXXX_DebitMaxJour` / `XXXX_MaxFlowDay` | `XXXX_MaxFlowDay` | INT | Débit maximal de la journée. Unité déclarée : « Pulse/h ». |
| `XXXX_DebitMinSemaine` / `XXXX_MinFlowWeek` | `XXXX_MinFlowWeek` | INT | Débit minimal de la semaine. Unité déclarée : « Pulse/h ». |
| `XXXX_DebitMaxSemaine` / `XXXX_MaxFlowWeek` | `XXXX_MaxFlowWeek` | INT | Débit maximal de la semaine. Unité déclarée : « Pulse/h ». |
| `XXXX_PersistanceDebitJour` / `XXXX_PersistenceFlowDay` | `XXXX_PersistenceFlowDay` | BYTE | Persistance de débit sur la journée. |
| `XXXX_DebitMaxMois` / `XXXX_MaxFlowMonth` | `XXXX_MaxFlowMonth` | INT | Débit maximal du mois. Unité déclarée : « Pulse/h ». |
| `XXXX_AlternaceRefluxSemaine` / `XXXX_BackFlowAlternationWeek` | `XXXX_BackFlowAlternationWeek` | INT | Alternances de reflux sur la semaine. Unité déclarée : « Pulse ». |
| `XXXX_VolumeRefluxSemaine` / `XXXX_BackFlowVolumeWeek` | `XXXX_BackFlowVolumeWeek` | INT | Volume de reflux sur la semaine. Unité déclarée : « Pulse ». |
| `XXXX_DateHeure` / `XXXX_DateTime` | `XXXX_DateTime` | ULONG | Date et heure. Unité déclarée : « Seconds since 1 01 1970 ». |
| `XXXX_CFG_DS12C_Actif` / `XXXX_CFG_DS12C_Enable` | `XXXX_CFG_DS12C_Enable` | BOOL | Configuration : DS12C actif. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG_DS12S_Actif` / `XXXX_CFG_DS12S_Enable` | `XXXX_CFG_DS12S_Enable` | BOOL | Configuration : DS12S actif. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG_DS12C_Transmission` / `XXXX_CFG_DS12C_Transmit` | `XXXX_CFG_DS12C_Transmit` | BOOL | Configuration : transmission DS12C. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG_DS12S_Transmission` / `XXXX_CFG_DS12S_Transmit` | `XXXX_CFG_DS12S_Transmit` | BOOL | Configuration : transmission DS12S. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG_DS12C_Redondance` / `XXXX_CFG_DS12C_Redondancy` | `XXXX_CFG_DS12C_Redondancy` | BOOL | Configuration : redondance DS12C. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG_DS12S_Redondance` / `XXXX_CFG_DS12S_Redondancy` | `XXXX_CFG_DS12S_Redondancy` | BOOL | Configuration : redondance DS12S. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG_DS15_Sauvegarde` / `XXXX_CFG_DS15_Backup` | `XXXX_CFG_DS15_Backup` | BOOL | Configuration : sauvegarde DS15. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG2_Duree` / `XXXX_CFG2_Duration` | `XXXX_CFG2_Duration` | USHORT | Configuration : durée. Unité déclarée : « ms ». |
| `XXXX_CFG2_OutilMobile` / `XXXX_CFG2_MobileTool` | `XXXX_CFG2_MobileTool` | BOOL | Configuration : outil mobile. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_EnergieConsommee` / `XXXX_EnergyConsumed` | `XXXX_EnergyConsumed` | FLOAT | Énergie consommée. Unité déclarée : « percent ». |
| `XXXX_ALC_ModuleAltere` / `XXXX_ALC_ModuleTampered` | `XXXX_ALC_ModuleTampered` | BOOL | Alarme (ALC) : module altéré. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_ALC_Reflux` / `XXXX_ALC_BackFlow` | `XXXX_ALC_BackFlow` | BOOL | Alarme (ALC) : reflux. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_ALC_PersistanceDebit` / `XXXX_ALC_FlowPersistence` | `XXXX_ALC_FlowPersistence` | BOOL | Alarme (ALC) : persistance de débit. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_ALC_ArretPersistance` / `XXXX_ALC_StopPersistence` | `XXXX_ALC_StopPersistence` | BOOL | Alarme (ALC) : persistance d'arrêt. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG1_MatriceAlarme` / `XXXX_CFG1_AlarmMatrix` | `XXXX_CFG1_AlarmMatrix` | BOOL | Configuration : matrice d'alarmes. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_VolumeRefluxAlarme` / `XXXX_BackFlowVolumeAlarm` | `XXXX_BackFlowVolumeAlarm` | INT | Volume de reflux (alarme). Unité déclarée : « Pulse ». |
| `XXXX_PersistanceDebitAlarm` / `XXXX_PersistenceFlowAlarm` | `XXXX_PersistenceFlowAlarm` | BYTE | Persistance de débit (alarme). |

**DOWNLINK**

Aucune donnée en écriture.

## DIEHL-HRLc-G3-LoRaWAN

Compteur d'eau DIEHL HRLc G3, encodage LoRaWAN.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_NumeroSequenceTrame` / `XXXX_FrameSequenceNumber` | `XXXX_FrameSequenceNumber` | BYTE | Numéro de séquence de la trame. |
| `XXXX_NumeroSequenceConfig` / `XXXX_ConfigSequenceNumber` | `XXXX_ConfigSequenceNumber` | BYTE | Numéro de séquence de configuration. |
| `XXXX_NumeroSequenceAlarme` / `XXXX_AlarmSequenceNumber` | `XXXX_AlarmSequenceNumber` | BYTE | Numéro de séquence d'alarme. |
| `XXXX_TypeCompteur` / `XXXX_MeterKey` | `XXXX_MeterKey` | BYTE | Type (clé) du compteur. |
| `XXXX_MAAL_EnCours` / `XXXX_MAAL_Inprogress` | `XXXX_MAAL_Inprogress` | BOOL | Alarme compteur (MAAL) : alarme en cours. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MAAL_Metrologie` / `XXXX_MAAL_Metrology` | `XXXX_MAAL_Metrology` | BOOL | Alarme compteur (MAAL) : métrologie. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MAAL_Systeme` / `XXXX_MAAL_System` | `XXXX_MAAL_System` | BOOL | Alarme compteur (MAAL) : système. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MAAL_Alterer` / `XXXX_MAAL_Tamper` | `XXXX_MAAL_Tamper` | BOOL | Alarme compteur (MAAL) : fraude. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MAAL_QualiteEau` / `XXXX_MAAL_WaterQuality` | `XXXX_MAAL_WaterQuality` | BOOL | Alarme compteur (MAAL) : qualité de l'eau. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MAAL_PersistanceFlux` / `XXXX_MAAL_FlowPersistence` | `XXXX_MAAL_FlowPersistence` | BYTE | Alarme compteur (MAAL) : persistance de débit. Unité déclarée : « 0=Nothing 1=Pastpersistence 2=Inprogress 3=Impacting ». |
| `XXXX_MAAL_ArretFuites` / `XXXX_MAAL_StopsLeaks` | `XXXX_MAAL_StopsLeaks` | BOOL | Alarme compteur (MAAL) : arrêts / fuites. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_ModuleAltere` / `XXXX_MIAL_ModuleTampered` | `XXXX_MIAL_ModuleTampered` | BOOL | Alarme module (MIAL) : module altéré. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_EchecEtapeAcquisition` / `XXXX_MIAL_AcquisitionStageFailure` | `XXXX_MIAL_AcquisitionStageFailure` | BOOL | Alarme module (MIAL) : échec de l'étage d'acquisition. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_CompteurBloque` / `XXXX_MIAL_BlockedMeter` | `XXXX_MIAL_BlockedMeter` | BOOL | Alarme module (MIAL) : compteur bloqué. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_DebordementPetitFormat` / `XXXX_MIAL_OverflowSmallSize` | `XXXX_MIAL_OverflowSmallSize` | BOOL | Alarme module (MIAL) : dépassement petit calibre. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_DebordementGrandFormat` / `XXXX_MIAL_OverflowLargeSize` | `XXXX_MIAL_OverflowLargeSize` | BOOL | Alarme module (MIAL) : dépassement gros calibre. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_Batterie` / `XXXX_MIAL_Battery` | `XXXX_MIAL_Battery` | BOOL | Alarme module (MIAL) : batterie. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_HorlogeMAJ` / `XXXX_MIAL_ClockUpdated` | `XXXX_MIAL_ClockUpdated` | BOOL | Alarme module (MIAL) : horloge mise à jour. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_ModuleReconfigure` / `XXXX_MIAL_ModuleReconfigured` | `XXXX_MIAL_ModuleReconfigured` | BOOL | Alarme module (MIAL) : module reconfiguré. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_ReceptionBruit` / `XXXX_MIAL_NoiseReception` | `XXXX_MIAL_NoiseReception` | BOOL | Alarme module (MIAL) : réception de bruit. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_BasseTemperature` / `XXXX_MIAL_LowTemperature` | `XXXX_MIAL_LowTemperature` | BOOL | Alarme module (MIAL) : basse température. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_CompteurInverse` / `XXXX_MIAL_ReversedMeter` | `XXXX_MIAL_ReversedMeter` | BOOL | Alarme module (MIAL) : compteur inversé. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_NombreAlarmeMaximum` / `XXXX_MIAL_MaxAlarmNumber` | `XXXX_MIAL_MaxAlarmNumber` | BOOL | Alarme module (MIAL) : nombre maximal d'alarmes. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_MIAL_Reflux` / `XXXX_MIAL_BackFlow` | `XXXX_MIAL_BackFlow` | BOOL | Alarme module (MIAL) : reflux. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_IndiceCompteur` / `XXXX_Index` | `XXXX_Index` | UINT | Index du compteur. Unité déclarée : « Pulse ». |
| `XXXX_Somme_Flux_Dernieres24Heures` / `XXXX_ForwardFlow_Last24Hours_Sum` | `XXXX_ForwardFlow_Last24Hours_Sum` | UINT | Somme du débit direct sur les dernières 24 heures. Unité déclarée : « Pulse/24H ». |
| `XXXX_Somme_Reflux_Dernieres24Heures` / `XXXX_BackFlow_Last24Hours_Sum` | `XXXX_BackFlow_Last24Hours_Sum` | UINT | Somme du reflux sur les dernières 24 heures. Unité déclarée : « Pulse/24H ». |
| `XXXX_ConsommationHoraire` / `XXXX_HourlyConsumption` | `XXXX_HourlyConsumption` | INT | Consommation horaire. Unité déclarée : « Pulse/h ». |
| `XXXX_DebitMinPeriodique` / `XXXX_MinFlowPeriodic` | `XXXX_MinFlowPeriodic` | INT | Débit minimal (trame périodique). Unité déclarée : « Pulse/h ». |
| `XXXX_DebitMaxPeriodique` / `XXXX_MaxFlowPeriodic` | `XXXX_MaxFlowPeriodic` | INT | Débit maximal (trame périodique). Unité déclarée : « Pulse/h ». |
| `XXXX_AlternaceRefluxPeriodique` / `XXXX_BackFlowAlternationPeriodic` | `XXXX_BackFlowAlternationPeriodic` | INT | Alternances de reflux (trame périodique). Unité déclarée : « AlternationNumber ». |
| `XXXX_VolumeRefluxPeriodique` / `XXXX_BackFlowVolumePeriodic` | `XXXX_BackFlowVolumePeriodic` | INT | Volume de reflux (trame périodique). Unité déclarée : « Pulse ». |
| `XXXX_PersistanceZeroDebit` / `XXXX_PersistenceZeroFlow` | `XXXX_PersistenceZeroFlow` | BYTE | Persistance de débit nul. |
| `XXXX_PersistanceDebit` / `XXXX_PersistenceFlow` | `XXXX_PersistenceFlow` | BYTE | Persistance de débit. |
| `XXXX_ALC_ModuleAltere` / `XXXX_ALC_ModuleTampered` | `XXXX_ALC_ModuleTampered` | BOOL | Alarme (ALC) : module altéré. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_ALC_Reflux` / `XXXX_ALC_BackFlow` | `XXXX_ALC_BackFlow` | BOOL | Alarme (ALC) : reflux. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_ALC_PersistanceDebit` / `XXXX_ALC_FlowPersistence` | `XXXX_ALC_FlowPersistence` | BOOL | Alarme (ALC) : persistance de débit. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_ALC_ArretPersistance` / `XXXX_ALC_StopPersistence` | `XXXX_ALC_StopPersistence` | BOOL | Alarme (ALC) : persistance d'arrêt. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_DebitMinEvenementiel` / `XXXX_MinFlowEvent` | `XXXX_MinFlowEvent` | INT | Débit minimal (trame événementielle). Unité déclarée : « Pulse/h ». |
| `XXXX_DebitMaxEvenementiel` / `XXXX_MaxFlowEvent` | `XXXX_MaxFlowEvent` | INT | Débit maximal (trame événementielle). Unité déclarée : « Pulse/h ». |
| `XXXX_AlternaceRefluxEvenementiel` / `XXXX_BackFlowAlternationEvent` | `XXXX_BackFlowAlternationEvent` | INT | Alternances de reflux (trame événementielle). Unité déclarée : « AlternationNumber ». |
| `XXXX_VolumeRefluxEvenementiel` / `XXXX_BackFlowVolumeEvent` | `XXXX_BackFlowVolumeEvent` | INT | Volume de reflux (trame événementielle). Unité déclarée : « Pulse ». |
| `XXXX_CompteurRepetitionEvenementiel` / `XXXX_RepetitionCounterEvent` | `XXXX_RepetitionCounterEvent` | BYTE | Compteur de répétitions (trame événementielle). Unité déclarée : « 0-3 ». |
| `XXXX_DateHeure` / `XXXX_DateTime` | `XXXX_DateTime` | ULONG | Date et heure. Unité déclarée : « Seconds since 1 01 1970 ». |
| `XXXX_CFG1_DecalageIndiceCompteurConfigure` / `XXXX_CFG1_IndexOffsetConfigured` | `XXXX_CFG1_IndexOffsetConfigured` | BOOL | Configuration : décalage d'index configuré. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG2_GestionEteHiver` / `XXXX_CFG2_SummerWinterTimeEnabled` | `XXXX_CFG2_SummerWinterTimeEnabled` | BOOL | Configuration : gestion heure été / hiver. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG3_DS51_1x_DS51_OE_Actif` / `XXXX_CFG3_DS51_1x_DS51_OE_Enabled` | `XXXX_CFG3_DS51_1x_DS51_OE_Enabled` | BOOL | Configuration : DS51_1x / DS51_OE actif. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG3_DS51_5_Actif` / `XXXX_CFG3_DS51_5_Enabled` | `XXXX_CFG3_DS51_5_Enabled` | BOOL | Configuration : DS51_5 actif. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG3_WD_DB_SauvegardeActive` / `XXXX_CFG3_WD_DB_BackupActived` | `XXXX_CFG3_WD_DB_BackupActived` | BOOL | Configuration : sauvegarde WD_DB active. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG3_LoraWANActif` / `XXXX_CFG3_LoraWANActived` | `XXXX_CFG3_LoraWANActived` | BOOL | Configuration : LoRaWAN actif. Libellé état 0 : « No » ; état 1 : « Yes ». |
| `XXXX_CFG3_MethodeReseau` / `XXXX_CFG3_NetworkMethod` | `XXXX_CFG3_NetworkMethod` | BOOL | Configuration : méthode d'accès au réseau. Libellé état 0 : « OTAA » ; état 1 : « ABP ». |
| `XXXX_CFG3_TypeReseau` / `XXXX_CFG3_TypeOfNetwork` | `XXXX_CFG3_TypeOfNetwork` | BYTE | Configuration : type de réseau. Unité déclarée : « 0=Public 1=Private 2=Hybrid ». |
| `XXXX_CFG4_DebitAutoAdaptatif` / `XXXX_CFG4_AutoAdaptativeDataRate` | `XXXX_CFG4_AutoAdaptativeDataRate` | BOOL | Configuration : débit de données auto-adaptatif. Libellé état 0 : « Disabled » ; état 1 : « Enabled ». |
| `XXXX_CFG4_GestionPerteSession` / `XXXX_CFG4_LostOfSessionManagment` | `XXXX_CFG4_LostOfSessionManagment` | BOOL | Configuration : gestion de la perte de session. Libellé état 0 : « Disabled » ; état 1 : « Enabled ». |
| `XXXX_EnergieConsommee` / `XXXX_EnergyConsumed` | `XXXX_EnergyConsumed` | FLOAT | Énergie consommée. Unité déclarée : « percent ». |
| `XXXX_DebitMaxMois` / `XXXX_MaxFlowMonth` | `XXXX_MaxFlowMonth` | INT | Débit maximal du mois. Unité déclarée : « Pulse/h ». |
| `XXXX_LRW_PuissanceEmission` / `XXXX_LRW_TransmissionPower` | `XXXX_LRW_P` | BYTE | LoRaWAN : puissance d'émission. Unité déclarée : « enum dbm ». |
| `XXXX_LRW_ReglageDebitDonnees` / `XXXX_LRW_DataRateSetting` | `XXXX_LRW_DR` | BYTE | LoRaWAN : réglage du débit de données. Unité déclarée : « enum kHz ». |
| `XXXX_LRW_CompteurTrameEmise` / `XXXX_LRW_FrameSentCounter` | `XXXX_LRW_TX` | UINT | LoRaWAN : compteur de trames émises. Unité déclarée : « Counter TX ». |
| `XXXX_LRW_CompteurTrameRecue` / `XXXX_LRW_FrameReceivedCounter` | `XXXX_LRW_RX` | UINT | LoRaWAN : compteur de trames reçues. Unité déclarée : « Counter RX ». |
| `XXXX_LRW_CompteurChangementsConfig` / `XXXX_LRW_ConfigurationChangesCounter` | `XXXX_LRW_CFG` | BYTE | LoRaWAN : compteur de changements de configuration. Unité déclarée : « Counter CFG Change ». |
| `XXXX_LRW_BandePassante` / `XXXX_LRW_Bandwidth` | `XXXX_LRW_DC` | BYTE | LoRaWAN : bande passante. Unité déclarée : « 0-15 ». |
| `XXXX_LRW_NombreRepetition` / `XXXX_LRW_RepetitionNumber` | `XXXX_LRW_RP` | BYTE | LoRaWAN : nombre de répétitions. Unité déclarée : « 0-15 ». |
| `XXXX_LRW_NET` | `XXXX_LRW_NET` | FLOAT | LoRaWAN : NET. Unité déclarée : « percent ». |
| `XXXX_LRW_NombreCanaux` / `XXXX_LRW_ChannelsNumber` | `XXXX_LRW_CH_Number` | BYTE | LoRaWAN : nombre de canaux. Unité déclarée : « 0-15 ». |
| `XXXX_LRW_Status_Canal1` / `XXXX_LRW_Channel1_State` | `XXXX_LRW_CH_Channel1` | BOOL | LoRaWAN : état du canal 1. Libellé état 0 : « Default » ; état 1 : « Active ». |
| `XXXX_LRW_Status_Canal2` / `XXXX_LRW_Channel2_State` | `XXXX_LRW_CH_Channel2` | BOOL | LoRaWAN : état du canal 2. Libellé état 0 : « Default » ; état 1 : « Active ». |
| `XXXX_LRW_Status_Canal3` / `XXXX_LRW_Channel3_State` | `XXXX_LRW_CH_Channel3` | BOOL | LoRaWAN : état du canal 3. Libellé état 0 : « Default » ; état 1 : « Active ». |
| `XXXX_LRW_TempsPasseTotalRadio` / `XXXX_LRW_RadioTotalTimespent` | `XXXX_LRW_DN` | USHORT | LoRaWAN : temps radio total. Unité déclarée : « seconds ». |

**DOWNLINK**

Aucune donnée en écriture.

## DIEHL-IZAR-RC-IOT-LRW

Compteur d'eau DIEHL IZAR RC IoT, LoRaWAN.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CleCompteur` / `XXXX_MeterKey` | `XXXX_METER_KEY` | BYTE | Clé (type) du compteur. |
| `XXXX_VersionFW_Maj` / `XXXX_FW_VersionMajor` | `XXXX_FW_VERSION_MAJOR` | BYTE | Version du micrologiciel (majeure). |
| `XXXX_VersionFW_Min` / `XXXX_FW_VersionMinor` | `XXXX_FW_VERSION_MINOR` | BYTE | Version du micrologiciel (mineure). |
| `XXXX_TypeTrame` / `XXXX_FrameType` | `XXXX_FRAME_TYPE` | BYTE | Type de la trame reçue. |
| `XXXX_PortLoRaWAN` / `XXXX_LoRaWANPort` | `XXXX_PORT` | UINT | Port LoRaWAN de la trame. |
| `XXXX_Horodatage` / `XXXX_DateTime` | `XXXX_DATETIME` | ULONG | Horodatage. |
| `XXXX_TemperatureMax` / `XXXX_TempMax` | `XXXX_TEMP_MAX` | BYTE | Température maximale. Unité déclarée : « degC ». |
| `XXXX_TemperatureMin` / `XXXX_TempMin` | `XXXX_TEMP_MIN` | BYTE | Température minimale. Unité déclarée : « degC ». |
| `XXXX_OQ_MicroAlarmes` / `XXXX_OQ_MicroAlarms` | `XXXX_OQ_MICRO_ALARMS` | UINT | Trame index de minuit : micro-alarmes (mot complet). |
| `XXXX_OQ_PersistanceDebit` / `XXXX_OQ_FlowPersistence` | `XXXX_OQ_FLOW_PERSISTENCE` | BYTE | Trame index de minuit : persistance de débit. |
| `XXXX_OQ_IndexMinuit` / `XXXX_OQ_MidnightIndex` | `XXXX_OQ_MIDNIGHT_INDEX` | ULONG | Trame index de minuit : index à minuit. |
| `XXXX_OQ_VolumeMinuit` / `XXXX_OQ_MidnightVolume` | `XXXX_OQ_MIDNIGHT_VOLUME` | DOUBLE | Trame index de minuit : volume à minuit. |
| `XXXX_OQ_DeltaConso` / `XXXX_OQ_ConsumptionDelta` | `XXXX_OQ_CONSUMPTION_DELTA` | LONG | Trame index de minuit : écart de consommation. |
| `XXXX_OQ_PersistanceDebitEnCours` / `XXXX_OQ_OngoingFlowPersistence` | `XXXX_OQ_ONGOING_FLOW_PERSISTENCE` | BYTE | Trame index de minuit : persistance de débit en cours. |
| `XXXX_OQ_TypeIndex` / `XXXX_OQ_CfgIdx` | `XXXX_OQ_CFG_IDX` | BYTE | Trame index de minuit : type d'index. |
| `XXXX_OQ_DebutPeriodeQH` / `XXXX_OQ_QuarterHourStart` | `XXXX_OQ_QH_START` | DOUBLE | Trame index de minuit : début de la période quart-horaire. |
| `XXXX_OQ_VolumeQuartHoraire` / `XXXX_OQ_VolumeQH` | `XXXX_OQ_VOLUME_QH` | DOUBLE | Trame index de minuit : volume quart-horaire. Unité déclarée : « L ». |
| `XXXX_OQ_DebitMinJourEnCours` / `XXXX_OQ_QminCurrentDay` | `XXXX_OQ_QMIN_CURRENT_DAY` | LONG | Trame index de minuit : débit minimal du jour en cours. Unité déclarée : « L/h ». |
| `XXXX_OQ_DebitMinJourEcoule` / `XXXX_OQ_QminExpired` | `XXXX_OQ_QMIN_EXPIRED` | LONG | Trame index de minuit : débit minimal du jour écoulé. Unité déclarée : « L/h ». |
| `XXXX_OQ_DebitMaxJourEcoule` / `XXXX_OQ_QmaxExpired` | `XXXX_OQ_QMAX_EXPIRED` | LONG | Trame index de minuit : débit maximal du jour écoulé. Unité déclarée : « L/h ». |
| `XXXX_OQ_VolumeRefoulement` / `XXXX_OQ_BackflowVolume` | `XXXX_OQ_BACKFLOW_VOLUME` | LONG | Trame index de minuit : volume de refoulement. Unité déclarée : « L ». |
| `XXXX_OQ_NbRefoulements` / `XXXX_OQ_BackflowOccurrences` | `XXXX_OQ_BACKFLOW_OCCURRENCES` | BYTE | Trame index de minuit : nombre de refoulements. |
| `XXXX_I_VolumeHoraire` / `XXXX_I_VolumeHourly` | `XXXX_I_VOLUME_HORAIRE` | DOUBLE | Trame de consommations horaires : volume horaire. Unité déclarée : « L ». |
| `XXXX_Stat_EnergieConsommee` / `XXXX_Stat_EnergyConsumed` | `XXXX_S_ENERGY_CONSUMED_PCT` | BYTE | Trame de statistiques : énergie consommée. |
| `XXXX_Stat_LRW_DR` / `XXXX_Stat_LRW_DataRate` | `XXXX_S_LRW_DR` | BYTE | Trame de statistiques : débit de données LoRaWAN. |
| `XXXX_Stat_LRW_CompteurTx` / `XXXX_Stat_LRW_TxCounter` | `XXXX_S_LRW_TX_COUNTER` | UINT | Trame de statistiques : compteur de trames émises. |
| `XXXX_Stat_LRW_CompteurRx` / `XXXX_Stat_LRW_RxCounter` | `XXXX_S_LRW_RX_COUNTER` | BYTE | Trame de statistiques : compteur de trames reçues. Unité déclarée : « EC1 scale ». |
| `XXXX_Stat_LRW_ChangementsConfig` / `XXXX_Stat_LRW_ConfigChanges` | `XXXX_S_LRW_CFG_CHANGES` | BYTE | Trame de statistiques : changements de configuration. |
| `XXXX_Stat_LRW_OccupationBande` / `XXXX_Stat_LRW_DutyCycle` | `XXXX_S_LRW_DUTY_CYCLE` | BYTE | Trame de statistiques : occupation de la bande. |
| `XXXX_Stat_LRW_NbRetransmissions` / `XXXX_Stat_LRW_Retries` | `XXXX_S_LRW_RETRIES` | BYTE | Trame de statistiques : nombre de retransmissions. |
| `XXXX_Stat_LRW_RatioNonApplicatif` / `XXXX_Stat_LRW_NonAppRatio` | `XXXX_S_LRW_NET_RATIO_PCT` | BYTE | Trame de statistiques : ratio non applicatif. |
| `XXXX_Stat_LRW_Canaux` / `XXXX_Stat_LRW_Channels` | `XXXX_S_LRW_CHANNELS` | BYTE | Trame de statistiques : canaux. |
| `XXXX_Stat_LRW_DureeReception` / `XXXX_Stat_LRW_RxDuration` | `XXXX_S_LRW_RX_DURATION` | UINT | Trame de statistiques : durée de réception. |
| `XXXX_Stat_PerteSession` / `XXXX_Stat_SessionLoss` | `XXXX_S_SESSION_LOSS` | BYTE | Trame de statistiques : perte de session. |
| `XXXX_Stat_ForceJoin` / `XXXX_Stat_ForceJoinDays` | `XXXX_S_FORCE_JOIN_DAYS` | BYTE | Trame de statistiques : jonction forcée (jours). |
| `XXXX_Evt_CauseAlarme` / `XXXX_Evt_AlarmCause` | `XXXX_E_ALARM_CAUSE` | BYTE | Trame d'alarme : cause de l'alarme (mot complet). |
| `XXXX_Evt_MIALS_Low` | `XXXX_E_MIALS_LOW` | ULONG | Trame d'alarme : MIALS (partie basse). |
| `XXXX_Evt_MIALS_High` | `XXXX_E_MIALS_HIGH` | BYTE | Trame d'alarme : MIALS (partie haute). |
| `XXXX_Evt_DebitMinEnCours` / `XXXX_Evt_QminInProgress` | `XXXX_E_QMIN_IN_PROGRESS` | BYTE | Trame d'alarme : débit minimal en cours. Unité déclarée : « L/h ». |
| `XXXX_Evt_DebitMaxEnCours` / `XXXX_Evt_QmaxInProgress` | `XXXX_E_QMAX_IN_PROGRESS` | BYTE | Trame d'alarme : débit maximal en cours. Unité déclarée : « L/h ». |
| `XXXX_Evt_NbRefoulements` / `XXXX_Evt_BackflowNumber` | `XXXX_E_BACKFLOW_NUMBER` | BYTE | Trame d'alarme : nombre de refoulements. |
| `XXXX_Evt_VolRefoulement` / `XXXX_Evt_BackflowVolume` | `XXXX_E_BACKFLOW_VOLUME` | BYTE | Trame d'alarme : volume de refoulement. Unité déclarée : « L ». |
| `XXXX_Evt_PersistDebitNul` / `XXXX_Evt_FlowPersistenceZero` | `XXXX_E_FLOW_PERSISTENCE_ZERO` | BYTE | Trame d'alarme : persistance de débit nul. Unité déclarée : « see FlowPersistence scale ». |
| `XXXX_Evt_PersistDebitNonNul` / `XXXX_Evt_FlowPersistenceNonZero` | `XXXX_E_FLOW_PERSISTENCE_NONZERO` | BYTE | Trame d'alarme : persistance de débit non nul. |
| `XXXX_Evt_Repetition` / `XXXX_Evt_RepetitionCounter` | `XXXX_E_REPETITION_COUNTER` | BYTE | Trame d'alarme : compteur de répétitions. |
| `XXXX_Evt_IndexEnCours` / `XXXX_Evt_CurrentIndex` | `XXXX_E_CURRENT_INDEX` | ULONG | Trame d'alarme : index en cours. |
| `XXXX_Inst_IndexActuel` / `XXXX_Inst_CurrentIndex` | `XXXX_INST_CURRENT_INDEX` | LONG | Trame d'installation : index actuel. |
| `XXXX_Inst_Alarmes` / `XXXX_Inst_Alarms` | `XXXX_INST_ALARMS` | BYTE | Trame d'installation : alarmes (mot complet). |
| `XXXX_OQ_Alm_Refoulement` / `XXXX_OQ_Alm_BackflowImpact` | `XXXX_OQ_ALM_BACKFLOW_IMPACT` | BOOL | Micro-alarme : refoulement. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_OQ_Alm_PersistDebit` / `XXXX_OQ_Alm_FlowPersist` | `XXXX_OQ_ALM_FLOW_PERSIST` | BOOL | Micro-alarme : persistance de débit. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_OQ_Alm_Depassement` / `XXXX_OQ_Alm_Overflow` | `XXXX_OQ_ALM_OVERFLOW` | BOOL | Micro-alarme : dépassement. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_OQ_Alm_FraudeMag` / `XXXX_OQ_Alm_MagFraud` | `XXXX_OQ_ALM_MAG_FRAUD` | BOOL | Micro-alarme : fraude magnétique. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_OQ_Alm_ModuleRetire` / `XXXX_OQ_Alm_ModuleRemoved` | `XXXX_OQ_ALM_MODULE_REMOVED` | BOOL | Micro-alarme : module retiré. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_OQ_Alm_BatFaible` / `XXXX_OQ_Alm_LowBat` | `XXXX_OQ_ALM_LOW_BAT` | BOOL | Micro-alarme : batterie faible. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_OQ_Alm_HorlogeMAJ` / `XXXX_OQ_Alm_ClkUpdated` | `XXXX_OQ_ALM_CLK_UPDATED` | BOOL | Micro-alarme : horloge mise à jour. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_OQ_Alm_Reconfig` | `XXXX_OQ_ALM_RECONFIG` | BOOL | Micro-alarme : reconfiguration. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_OQ_Alm_DutyCycle` | `XXXX_OQ_ALM_DUTY_CYCLE` | BOOL | Micro-alarme : duty cycle. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_OQ_Alm_EchecAcquisition` / `XXXX_OQ_Alm_AcqFailure` | `XXXX_OQ_ALM_ACQ_FAILURE` | BOOL | Micro-alarme : échec d'acquisition. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_Evt_Cause_FraudeMag` / `XXXX_Evt_Cause_MagFraud` | `XXXX_E_CAUSE_MAG_FRAUD` | BOOL | Cause d'alarme : fraude magnétique. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_Evt_Cause_ModuleRetire` / `XXXX_Evt_Cause_ModuleRemoved` | `XXXX_E_CAUSE_MODULE_REMOVED` | BOOL | Cause d'alarme : module retiré. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_Evt_Cause_RefoulN2` / `XXXX_Evt_Cause_BackflowN2` | `XXXX_E_CAUSE_BACKFLOW_N2` | BOOL | Cause d'alarme : refoulement N2. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_Inst_Alm_Depassement` / `XXXX_Inst_Alm_Overflow` | `XXXX_INST_ALM_OVERFLOW` | BOOL | Alarme installation : dépassement. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_Inst_Alm_FraudeMag` / `XXXX_Inst_Alm_MagFraud` | `XXXX_INST_ALM_MAG_FRAUD` | BOOL | Alarme installation : fraude magnétique. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_Inst_Alm_ModuleRetire` / `XXXX_Inst_Alm_ModuleRemoved` | `XXXX_INST_ALM_MODULE_REMOVED` | BOOL | Alarme installation : module retiré. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |
| `XXXX_Inst_Alm_RefoulN2` / `XXXX_Inst_Alm_BackflowN2` | `XXXX_INST_ALM_BACKFLOW_N2` | BOOL | Alarme installation : refoulement N2. Libellé état 1 : « 0=inactive alarm 1=active alarm ». |

**DOWNLINK**

Aucune donnée en écriture.
