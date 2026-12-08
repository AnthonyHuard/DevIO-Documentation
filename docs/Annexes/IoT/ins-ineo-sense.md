---
module: Données IoT - INS (INEO SENSE)
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: "Réécriture à partir du décodeur IoT 17.5 : modèles pris en charge, données UPLINK et DOWNLINK"
    version: '17.5'
---

# INS (INEO SENSE)

Cette page décrit les données créées par DevI/O lorsqu'un capteur INEO SENSE est autodécouvert par une interface d'échanges IoT. Le préfixe `XXXX`, le choix du mnémonique français ou anglais et le bloc `DOWNLINK` sont expliqués dans l'[introduction des données IoT](index.md).

Modèles pris en charge : `INS-ACS-SWITCH`.

## INS-ACS-SWITCH

Données créées pour le modèle `INS-ACS-SWITCH`. Le décodeur traite les messages d'alarme (0x60) et de présence (0x62).

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du dernier message reçu : 96 (0x60) alarme, 98 (0x62) présence. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HUM` | DOUBLE | Humidité. |
| `XXXX_CompteurEtatActif` / `XXXX_ActiveStateCounter` | `XXXX_ACTIVE-STATE-COUNTER` | UINT | Compteur d'états actifs. |
| `XXXX_CompteurEtatInactif` / `XXXX_InactiveStateCounter` | `XXXX_INACTIVE-STATE-COUNTER` | UINT | Compteur d'états inactifs. |
| `XXXX_TemperatureHaute` / `XXXX_HighTemperature` | `XXXX_HIGH-TEMP` | BOOL | Seuil haut de température atteint (message d'alarme dont la source est la température). |
| `XXXX_TemperatureBasse` / `XXXX_LowTemperature` | `XXXX_LOW-TEMP` | BOOL | Seuil bas de température atteint (message d'alarme dont la source est la température). |
| `XXXX_HumiditeHaute` / `XXXX_HighHumidity` | `XXXX_HIGH-HUM` | BOOL | Seuil haut d'humidité atteint (message d'alarme dont la source est l'humidité). |
| `XXXX_HumiditeBasse` / `XXXX_LowHumidity` | `XXXX_LOW-HUM` | BOOL | Seuil bas d'humidité atteint (message d'alarme dont la source est l'humidité). |
| `XXXX_EtatSwitch` / `XXXX_SwitchState` | `XXXX_SWITCH-STATE` | BOOL | État du contact : 1 lorsque l'état remonté par le capteur est non nul. |
| `XXXX_ErreurMems` / `XXXX_MemsError` | `XXXX_MEMS-ERROR` | BOOL | Erreur MEMS (message d'alarme dont la source est le MEMS). |
| `XXXX_ReferenceMems` / `XXXX_MemsReference` | `XXXX_MEMS-REFERENCE` | BOOL | Référence MEMS (message d'alarme dont la source est le MEMS). |
| `XXXX_SourceManaged` | `XXXX_SRC-MANAGED` | BYTE | Source gérée (message de présence). |
| `XXXX_SourceConf` | `XXXX_SRC-CONF` | BYTE | Configuration de la source (message de présence). |
| `XXXX_EventSource` | `XXXX_EVT-SRC` | BYTE | Source de l'événement (message d'alarme) : 3 MEMS, 254 humidité, 255 température ; pour une autre valeur, l'état est remonté dans `XXXX_SWITCH-STATE`. |
| `XXXX_EventSrcConf` | `XXXX_EVT-SRC-CONF` | BYTE | Configuration de la source d'événement (message d'alarme). |
| `XXXX_NiveauBatterie` / `XXXX_BATTERY` | `XXXX_BATTERY` | BYTE | Niveau de batterie. |

### DOWNLINK

Aucune donnée en écriture.
