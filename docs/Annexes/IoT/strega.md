---
module: Données IoT - STREGA
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: "Réécriture à partir du décodeur IoT 17.5 : modèles pris en charge, données UPLINK et DOWNLINK"
    version: '17.5'
---

# STREGA

Cette page décrit les données créées par DevI/O lorsqu'un capteur STREGA est autodécouvert par une interface d'échanges IoT. Le préfixe `XXXX`, le choix du mnémonique français ou anglais et le bloc `DOWNLINK` sont expliqués dans l'[introduction des données IoT](index.md).

Modèles pris en charge : `STREGA-VALVE`.

## STREGA-VALVE

Données créées pour le modèle `STREGA-VALVE`.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_StatutVanne` / `XXXX_ValveStatus` | `XXXX_ValveStatus` | BOOL | Statut de la vanne. |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_CmdVanne` / `XXXX_ValveCMD` | `XXXX_ValveCMD` | BOOL | Commande de la vanne. |
