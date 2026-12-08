---
module: Données IoT - SENSUS
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: "Réécriture à partir du décodeur IoT 17.5 : modèles pris en charge, données UPLINK et DOWNLINK"
    version: '17.5'
---

# SENSUS

Cette page décrit les données créées par DevI/O lorsqu'un module SENSUS est autodécouvert par une interface d'échanges IoT. Le préfixe `XXXX`, le choix du mnémonique français ou anglais et le bloc `DOWNLINK` sont expliqués dans l'[introduction des données IoT](index.md).

Modèles pris en charge : `SENSUS-POLLUTHERM`.

## SENSUS-POLLUTHERM

Données créées pour le modèle `SENSUS-POLLUTHERM`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_Energie presente` / `XXXX_Energy is present` | `XXXX_IS-ENERGY` | BOOL | Énergie présente dans la trame : 1 = présent, 0 = absent. |
| `XXXX_Volume present` / `XXXX_Volume is present` | `XXXX_IS-VOLUME` | BOOL | Volume présent dans la trame : 1 = présent, 0 = absent. |
| `XXXX_Puissance presente` / `XXXX_Power is present` | `XXXX_IS-POWER` | BOOL | Puissance présente dans la trame : 1 = présent, 0 = absent. |
| `XXXX_Debit present` / `XXXX_Flow is present` | `XXXX_IS-FLOW` | BOOL | Débit présent dans la trame : 1 = présent, 0 = absent. |
| `XXXX_Temp direct presente` / `XXXX_Forward temp is present` | `XXXX_IS-FORWARD-TEMP` | BOOL | Température aller présente dans la trame : 1 = présent, 0 = absent. |
| `XXXX_Temp de retour presente` / `XXXX_Return temp is present` | `XXXX_IS-RETURN-TEMP` | BOOL | Température retour présente dans la trame : 1 = présent, 0 = absent. |
| `XXXX_Difference de temp presente` / `XXXX_Different temp is present` | `XXXX_IS-DIFFERENT-TEMP` | BOOL | Différence de température présente dans la trame : 1 = présent, 0 = absent. |
| `XXXX_Num serie compteur present` / `XXXX_Meter serial number is present` | `XXXX_IS-METER-SERIAL-NBR` | BOOL | Numéro de série du compteur présent dans la trame : 1 = présent, 0 = absent. |
| `XXXX_Code erreur present` / `XXXX_Error code is present` | `XXXX_IS-ERROR-CODE` | BOOL | Code d'erreur présent dans la trame : 1 = présent, 0 = absent. |
| `XXXX_Energie de refroidissement presente` / `XXXX_Energy Cooling is present` | `XXXX_IS-ENERGY-COOLING` | BOOL | Énergie de refroidissement présente dans la trame : 1 = présent, 0 = absent. |
| `XXXX_Energie` / `XXXX_Energy` | `XXXX_ENERGY` | INT | Énergie. |
| `XXXX_Volume` | `XXXX_VOLUME` | INT | Volume. |
| `XXXX_Puissance` / `XXXX_Power` | `XXXX_POWER` | FLOAT | Puissance. |
| `XXXX_Debit` / `XXXX_Flow` | `XXXX_FLOW` | FLOAT | Débit. |
| `XXXX_Temp direct` / `XXXX_Forward temp` | `XXXX_FORWARD-TEMP` | FLOAT | Température aller. |
| `XXXX_Temp de retour` / `XXXX_Return temp` | `XXXX_RETURN-TEMP` | FLOAT | Température retour. |
| `XXXX_Difference de temp` / `XXXX_Different temp` | `XXXX_DIFFERENT-TEMP` | FLOAT | Différence de température. |
| `XXXX_Num serie compteur` / `XXXX_Meter serial nbr` | `XXXX_METER-SERIAL-NBR` | UINT | Numéro de série du compteur. |
| `XXXX_Code erreur` / `XXXX_Error code` | `XXXX_ERROR-CODE` | USHORT | Code d'erreur. |
| `XXXX_Energie de refroidissement` / `XXXX_Energy Cooling` | `XXXX_ENERGY-COOLING` | INT | Énergie de refroidissement. |
| `XXXX_Num serie du module` / `XXXX_Module serial nbr` | `XXXX_MODULE-SERIAL-NBR` | UINT | Numéro de série du module (trame de vie). |
| `XXXX_Num modele du module` / `XXXX_Module model nbr` | `XXXX_MODULE-MODEL-NBR` | UINT | Numéro de modèle du module (trame de vie). |
| `XXXX_Version firmware` / `XXXX_Firmware version` | `XXXX_FIRMWARE-VERSION` | STRING | Version du firmware (trame de vie). |
| `XXXX_Revision firmware` / `XXXX_Firmware revision` | `XXXX_FIRMWARE-REVISION` | STRING | Révision du firmware (trame de vie). |
| `XXXX_Reinitialiser la cause` / `XXXX_Reset cause` | `XXXX_RESET-CAUSE` | BYTE | Cause de la dernière réinitialisation (trame de vie). |
| `XXXX_Etat batterie` / `XXXX_Battery status` | `XXXX_BATTERY` | BYTE | État de la batterie (trame de vie). |
| `XXXX_Commande inconnue` / `XXXX_Unknown command` | `XXXX_UNKNOWN-COMMAND` | BOOL | Commande inconnue signalée par le module. |
| `XXXX_Minuterie intervalle` / `XXXX_Interval timer` | `XXXX_INTERVAL-TIMER` | USHORT | Intervalle de lecture (réponse à une demande de configuration). |
| `XXXX_Etat conf` / `XXXX_Conf status` | `XXXX_CONF-STATUS` | BYTE | État de la mise à jour de configuration. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_C_m_intervalle_lecture` / `XXXX_SV_READ_INTERVAL_TIMER` | `XXXX_READ-INTERVAL-TIMER` | USHORT | Intervalle de lecture (envoyé sur le port 99). |
| `XXXX_C_demande_configuration` / `XXXX_SV_CONFIG_REQUEST` | `XXXX_CONFIG-REQUEST` | BOOL | Demande de configuration (envoyée sur le port 98). |

**Remarque** : une seule des deux commandes est envoyée par trame descendante ; `XXXX_READ-INTERVAL-TIMER` est prioritaire.
