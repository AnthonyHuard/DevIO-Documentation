---
module: Données IoT - MClimate
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: "Réécriture à partir du décodeur IoT 17.5 : modèles pris en charge, données UPLINK et DOWNLINK"
    version: '17.5'
---

# MClimate

Cette page décrit les données créées par DevI/O lorsqu'un capteur MClimate est autodécouvert par une interface d'échanges IoT. Le préfixe `XXXX`, le choix du mnémonique français ou anglais et le bloc `DOWNLINK` sont expliqués dans l'[introduction des données IoT](index.md).

Modèles pris en charge : `MCLIMATE-TVALVE` et `MCLIMATE-FLOOD`.

## MCLIMATE-TVALVE

Données créées pour le modèle `MCLIMATE-TVALVE`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type de message (bits 5 à 7 du premier octet de la trame). |
| `XXXX_EtatVanne` / `XXXX_ValveState` | `XXXX_VS` | BOOL | État de la vanne. |
| `XXXX_EtatFilDetecteurInondation` / `XXXX_FloodDetectorWireStatus` | `XXXX_FDWS` | BOOL | État du fil du détecteur d'inondation. |
| `XXXX_EtatDetectionMagnetique` / `XXXX_MagnetDetectionStatus` | `XXXX_MDS` | BOOL | État de la détection magnétique. |
| `XXXX_IndicateurAlarmeValide` / `XXXX_AlarmValidatedIndicator` | `XXXX_AVI` | BOOL | Indicateur d'alarme validée. |
| `XXXX_IndicateurOuvertureManuelleVanne` / `XXXX_ManualValveOpenIndicator` | `XXXX_MVOI` | BOOL | Indicateur d'ouverture manuelle de la vanne. |
| `XXXX_IndicateurFermetureManuelleVanne` / `XXXX_ManualValveCloseIndicator` | `XXXX_MVCI` | BOOL | Indicateur de fermeture manuelle de la vanne. |
| `XXXX_TempsFermetureVanneMin` / `XXXX_ValveCloseTimeMin` | `XXXX_VCT` | USHORT | Temps de fermeture de la vanne (mode d'accès réduit). |
| `XXXX_TempsOuvertureVanneMin` / `XXXX_ValveOpenTimeMin` | `XXXX_VOT` | USHORT | Temps d'ouverture de la vanne (mode d'accès réduit). |
| `XXXX_TemperatureCapteur2C` / `XXXX_TemperatureSensor2ValueC` | `XXXX_TEMP2` | FLOAT | Température du capteur 2 (°C). |
| `XXXX_EtatEffraction` / `XXXX_BoxTamperStatus` | `XXXX_BTS` | BOOL | État d'effraction du boîtier. |
| `XXXX_EtatDetectionInondation` / `XXXX_FloodDetectionStatus` | `XXXX_FDS` | BOOL | État de détection d'inondation. |
| `XXXX_TemperatureCapteur1C` / `XXXX_TemperatureSensor1ValueC` | `XXXX_TEMP1` | FLOAT | Température du capteur 1 (°C). |
| `XXXX_TensionBatterie` / `XXXX_BatteryVoltage` | `XXXX_BATVOL` | USHORT | Tension de la batterie, calculée par le décodeur à partir de la trame. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_ValveOpenTime` | `XXXX_VALVE-OPEN-TIME` | BYTE | Temps d'ouverture de la vanne (commande d'ouverture/fermeture). |
| `XXXX_ValveCloseTime` | `XXXX_VALVE-CLOSE-TIME` | BYTE | Temps de fermeture de la vanne (commande d'ouverture/fermeture). |
| `XXXX_LEDId` | `XXXX_LED-ID` | BYTE | Identifiant de la LED (commande LED). |
| `XXXX_LEDBehavior` | `XXXX_LED-BEHAVIOR` | BYTE | Comportement de la LED (commande LED). |
| `XXXX_LEDDuration` | `XXXX_LED-DURATION` | BYTE | Durée d'activation de la LED (commande LED). |
| `XXXX_BuzzerVolume` | `XXXX_BUZZER-VOLUME` | BYTE | Volume du buzzer (commande buzzer). |
| `XXXX_BuzzerPitch` | `XXXX_BUZZER-PITCH` | BYTE | Tonalité du buzzer (commande buzzer). |
| `XXXX_BuzzerDuration` | `XXXX_BUZZER-DURATION` | BYTE | Durée du buzzer (commande buzzer). |
| `XXXX_BuzzerOnTime` | `XXXX_BUZZER-ONTIME` | BYTE | Durée d'activation du buzzer (commande buzzer). |
| `XXXX_BuzzerOffTime` | `XXXX_BUZZER-OFFTIME` | BYTE | Durée d'arrêt du buzzer (commande buzzer). |
| `XXXX_SendCommand` | `XXXX_SEND-COMMAND` | BOOL | Donnée de déclenchement (paramètre `-TRGR`), remise à 0 par DevI/O après écriture. Rôle exact [à confirmer]. |
| `XXXX_ReloadEmergencyOpenings` | `XXXX_RELOAD-EMERGENCY-OPENINGS` | BYTE | Rechargement des ouvertures d'urgence. |
| `XXXX_ManualValveControl` | `XXXX_MANUAL-VALVE-CONTROL` | BYTE | Contrôle manuel de la vanne. |
| `XXXX_RequestData` | `XXXX_REQUEST-DATA` | BOOL | Demande de données ; remise à 0 par DevI/O après envoi. |
| `XXXX_KeepAlivePeriod` | `XXXX_SET-KEEP-ALIVE` | BYTE | Période de la trame de vie. |
| `XXXX_SetWorkingVoltage` | `XXXX_WORKING-VOLTAGE` | USHORT | Tension de fonctionnement : valeur acceptée de 1600 à 3640 ; hors de cette plage, l'écriture est refusée. |
| `XXXX_EnableFloodSensor` | `XXXX_ENABLE-FLOOD-SENSOR` | BOOL | Activation du capteur d'inondation. |
| `XXXX_SetFloodAlarm` | `XXXX_SET-FLOOD-ALARM` | USHORT | Réglage de l'alarme d'inondation. |

**Remarque** : une commande LED n'est envoyée que lorsque `XXXX_LED-ID`, `XXXX_LED-BEHAVIOR` et `XXXX_LED-DURATION` sont écrites ensemble ; de même pour les cinq données `XXXX_BUZZER-…` (commande buzzer) et pour `XXXX_VALVE-OPEN-TIME` et `XXXX_VALVE-CLOSE-TIME` (commande d'ouverture/fermeture de la vanne).

## MCLIMATE-FLOOD

Données créées pour le modèle `MCLIMATE-FLOOD`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type de message (bits 5 à 7 du premier octet de la trame). |
| `XXXX_EtatEffraction` / `XXXX_BoxTamperStatus` | `XXXX_BTS` | BOOL | État d'effraction du boîtier. |
| `XXXX_EtatDetectionInondation` / `XXXX_FloodDetectionStatus` | `XXXX_FDS` | BOOL | État de détection d'inondation. |
| `XXXX_TemperatureCapteur1C` / `XXXX_TemperatureSensor1ValueC` | `XXXX_TEMP1` | FLOAT | Température du capteur 1 (°C). |
| `XXXX_TensionBatterie` / `XXXX_BatteryVoltage` | `XXXX_BATVOL` | USHORT | Tension de la batterie, calculée par le décodeur à partir de la trame. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_LEDId` | `XXXX_LED-ID` | BYTE | Identifiant de la LED (commande LED). |
| `XXXX_LEDBehavior` | `XXXX_LED-BEHAVIOR` | BYTE | Comportement de la LED (commande LED). |
| `XXXX_LEDDuration` | `XXXX_LED-DURATION` | BYTE | Durée d'activation de la LED (commande LED). |
| `XXXX_BuzzerVolume` | `XXXX_BUZZER-VOLUME` | BYTE | Volume du buzzer (commande buzzer). |
| `XXXX_BuzzerPitch` | `XXXX_BUZZER-PITCH` | BYTE | Tonalité du buzzer (commande buzzer). |
| `XXXX_BuzzerDuration` | `XXXX_BUZZER-DURATION` | BYTE | Durée du buzzer (commande buzzer). |
| `XXXX_BuzzerOnTime` | `XXXX_BUZZER-ONTIME` | BYTE | Durée d'activation du buzzer (commande buzzer). |
| `XXXX_BuzzerOffTime` | `XXXX_BUZZER-OFFTIME` | BYTE | Durée d'arrêt du buzzer (commande buzzer). |
| `XXXX_SendCommand` | `XXXX_SEND-COMMAND` | BOOL | Donnée de déclenchement (paramètre `-TRGR`), remise à 0 par DevI/O après écriture. Rôle exact [à confirmer]. |
| `XXXX_GetTemperature` | `XXXX_GET-FLOW-TEMP` | BOOL | Demande de la température ; remise à 0 par DevI/O après envoi. |
| `XXXX_KeepAlivePeriod` | `XXXX_SET-KEEP-ALIVE` | USHORT | Période de la trame de vie. |
| `XXXX_SetFloodAlarm` | `XXXX_SET-FLOOD-ALARM` | USHORT | Réglage de l'alarme d'inondation. |

**Remarque** : une commande LED n'est envoyée que lorsque `XXXX_LED-ID`, `XXXX_LED-BEHAVIOR` et `XXXX_LED-DURATION` sont écrites ensemble ; de même pour les cinq données `XXXX_BUZZER-…` (commande buzzer).
