---
module: Données IoT - NKE
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: "Réécriture à partir du décodeur IoT 17.5 : modèles pris en charge, données UPLINK et DOWNLINK"
    version: '17.5'
---

# NKE

Cette page décrit les données créées par DevI/O lorsqu'un capteur NKE est autodécouvert par une interface d'échanges IoT. Le préfixe `XXXX`, le choix du mnémonique français ou anglais et le bloc `DOWNLINK` sont expliqués dans l'[introduction des données IoT](index.md).

Modèles pris en charge : `NKE-PILOT`, `NKE-INO` et `NKE-TIC-PMEPMI`.

## NKE-PILOT

Données créées pour le modèle `NKE-PILOT`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_StatutMode` / `XXXX_ModeStatus` | `XXXX_ModeStatus` | BYTE | Mode en cours. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CmdMode` / `XXXX_ModeCMD` | `XXXX_ModeCMD` | BYTE | Commande de mode : valeur de 0 à 5 ; une valeur supérieure à 5 n'est pas envoyée. |

## NKE-INO

Données créées pour le modèle `NKE-INO` : 4 relais et 10 entrées TOR.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_Relay1Status` | `XXXX_Relay1Status` | BYTE | État du relais 1 (0 ou 1). |
| `XXXX_Relay2Status` | `XXXX_Relay2Status` | BYTE | État du relais 2 (0 ou 1). |
| `XXXX_Relay3Status` | `XXXX_Relay3Status` | BYTE | État du relais 3 (0 ou 1). |
| `XXXX_Relay4Status` | `XXXX_Relay4Status` | BYTE | État du relais 4 (0 ou 1). |
| `XXXX_DI1` | `XXXX_DI1` | BOOL | État de l'entrée TOR 1. |
| `XXXX_DI2` | `XXXX_DI2` | BOOL | État de l'entrée TOR 2. |
| `XXXX_DI3` | `XXXX_DI3` | BOOL | État de l'entrée TOR 3. |
| `XXXX_DI4` | `XXXX_DI4` | BOOL | État de l'entrée TOR 4. |
| `XXXX_DI5` | `XXXX_DI5` | BOOL | État de l'entrée TOR 5. |
| `XXXX_DI6` | `XXXX_DI6` | BOOL | État de l'entrée TOR 6. |
| `XXXX_DI7` | `XXXX_DI7` | BOOL | État de l'entrée TOR 7. |
| `XXXX_DI8` | `XXXX_DI8` | BOOL | État de l'entrée TOR 8. |
| `XXXX_DI9` | `XXXX_DI9` | BOOL | État de l'entrée TOR 9. |
| `XXXX_DI10` | `XXXX_DI10` | BOOL | État de l'entrée TOR 10. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_Relay1CMD` | `XXXX_Relay1CMD` | BOOL | Commande du relais 1 (valeur 0 ou 1). |
| `XXXX_Relay1Toggle` | `XXXX_Relay1Toggle` | BOOL | Inversion de l'état du relais 1 (écrire 1). |
| `XXXX_Relay1Pulse` | `XXXX_Relay1Pulse` | BOOL | Impulsion sur le relais 1 (écrire 1), de durée `XXXX_Relay1PulseTime`. |
| `XXXX_Relay1PulseTime` | `XXXX_Relay1PulseTime` | BYTE | Durée de l'impulsion du relais 1, envoyée avec `XXXX_Relay1Pulse`. |
| `XXXX_Relay2CMD` | `XXXX_Relay2CMD` | BOOL | Commande du relais 2 (valeur 0 ou 1). |
| `XXXX_Relay2Toggle` | `XXXX_Relay2Toggle` | BOOL | Inversion de l'état du relais 2 (écrire 1). |
| `XXXX_Relay2Pulse` | `XXXX_Relay2Pulse` | BOOL | Impulsion sur le relais 2 (écrire 1), de durée `XXXX_Relay2PulseTime`. |
| `XXXX_Relay2PulseTime` | `XXXX_Relay2PulseTime` | BYTE | Durée de l'impulsion du relais 2, envoyée avec `XXXX_Relay2Pulse`. |
| `XXXX_Relay3CMD` | `XXXX_Relay3CMD` | BOOL | Commande du relais 3 (valeur 0 ou 1). |
| `XXXX_Relay3Toggle` | `XXXX_Relay3Toggle` | BOOL | Inversion de l'état du relais 3 (écrire 1). |
| `XXXX_Relay3Pulse` | `XXXX_Relay3Pulse` | BOOL | Impulsion sur le relais 3 (écrire 1), de durée `XXXX_Relay3PulseTime`. |
| `XXXX_Relay3PulseTime` | `XXXX_Relay3PulseTime` | BYTE | Durée de l'impulsion du relais 3, envoyée avec `XXXX_Relay3Pulse`. |
| `XXXX_Relay4CMD` | `XXXX_Relay4CMD` | BOOL | Commande du relais 4 (valeur 0 ou 1). |
| `XXXX_Relay4Toggle` | `XXXX_Relay4Toggle` | BOOL | Inversion de l'état du relais 4 (écrire 1). |
| `XXXX_Relay4Pulse` | `XXXX_Relay4Pulse` | BOOL | Impulsion sur le relais 4 (écrire 1), de durée `XXXX_Relay4PulseTime`. |
| `XXXX_Relay4PulseTime` | `XXXX_Relay4PulseTime` | BYTE | Durée de l'impulsion du relais 4, envoyée avec `XXXX_Relay4Pulse`. |

**Remarque** : la commande de relais est envoyée lorsque la donnée est écrite ; une seule commande de relais est envoyée par trame descendante.

## NKE-TIC-PMEPMI

Données créées pour le modèle `NKE-TIC-PMEPMI` (téléinformation client des compteurs PME-PMI).

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_AdresseCompteur` / `XXXX_CounterAddress` | `XXXX_ADS` | STRING | Adresse du compteur (6 octets en hexadécimal). |
| `XXXX_FinPeriodTarifaire` / `XXXX_EndTarrifPeriod` | `XXXX_DATE` | STRING | Fin de la période tarifaire : chaîne de six champs numériques au format `NN/NN/NN NN:NN:NN`. |
| `XXXX_TypeContrat` / `XXXX_ContractType` | `XXXX_MESURE1` | BYTE | Type de contrat. |
| `XXXX_IdPeriodeTarifaire` / `XXXX_TarrifPeriodId` | `XXXX_PATCOUR1` | BYTE | Identifiant de la période tarifaire en cours. |
| `XXXX_idxEnergieActiveSoutire` / `XXXX_ActiveEnergyIdxDrawnOff` | `XXXX_EAP-S` | UINT | Index d'énergie active soutirée. Unité : kWh. |
| `XXXX_IdxEnergieActiveInjecte` / `XXXX_ActiveEnergyIdxInjected` | `XXXX_EAP-I` | UINT | Index d'énergie active injectée. Unité : kWh. |
| `XXXX_PuissanceSouscrite` / `XXXX_SubscribedPower` | `XXXX_PS` | UINT | Puissance souscrite. Unité : kVA. |
| `XXXX_DebutPeriodeContractuelle` / `XXXX_BeginningContractualPeriod` | `XXXX_Debp` | ULONG | Début de la période contractuelle (horodatage). |

### DOWNLINK

Aucune donnée en écriture.
