---
module: Données IoT - Skiply
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: "Réécriture à partir du décodeur IoT 17.5 : modèles pris en charge, données UPLINK et DOWNLINK"
    version: '17.5'
---

# Skiply

Cette page décrit les données créées par DevI/O lorsqu'un capteur Skiply (gamme Smilio Action) est autodécouvert par une interface d'échanges IoT. Le préfixe `XXXX`, le choix du mnémonique français ou anglais et le bloc `DOWNLINK` sont expliqués dans l'[introduction des données IoT](index.md).

Modèles pris en charge : `SmilioAction_RC1`, `SmilioAction_RC2` et `SmilioAction_RC3`.

## SmilioAction_RC1, SmilioAction_RC2 et SmilioAction_RC3

Les modèles `SmilioAction_RC1`, `SmilioAction_RC2` et `SmilioAction_RC3` créent les mêmes données.

### UPLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du dernier message reçu. |
| `XXXX_Batterie_Idle` / `XXXX_Battery_Idle` | `XXXX_Battery_Idle` | USHORT | Tension de la batterie au repos. Unité : mV. |
| `XXXX_Batterie_Tx` / `XXXX_Battery_Tx` | `XXXX_Battery_Tx` | USHORT | Tension de la batterie en émission. Unité : mV. |
| `XXXX_Compteur1` / `XXXX_Counter1` | `XXXX_Counter1` | USHORT | Nombre d'appuis sur le bouton 1. Unité : `nb Push`. |
| `XXXX_Compteur2` / `XXXX_Counter2` | `XXXX_Counter2` | USHORT | Nombre d'appuis sur le bouton 2. Unité : `nb Push`. |
| `XXXX_Compteur3` / `XXXX_Counter3` | `XXXX_Counter3` | USHORT | Nombre d'appuis sur le bouton 3. Unité : `nb Push`. |
| `XXXX_Compteur4` / `XXXX_Counter4` | `XXXX_Counter4` | USHORT | Nombre d'appuis sur le bouton 4. Unité : `nb Push`. |
| `XXXX_Compteur5` / `XXXX_Counter5` | `XXXX_Counter5` | USHORT | Nombre d'appuis sur le bouton 5. Unité : `nb Push`. |
| `XXXX_Bouton1` / `XXXX_Button1` | `XXXX_Button1` | BOOL | Bouton 1 : 0 = Not Pushed, 1 = Pushed. |
| `XXXX_Bouton2` / `XXXX_Button2` | `XXXX_Button2` | BOOL | Bouton 2 : 0 = Not Pushed, 1 = Pushed. |
| `XXXX_Bouton3` / `XXXX_Button3` | `XXXX_Button3` | BOOL | Bouton 3 : 0 = Not Pushed, 1 = Pushed. |
| `XXXX_Bouton4` / `XXXX_Button4` | `XXXX_Button4` | BOOL | Bouton 4 : 0 = Not Pushed, 1 = Pushed. |
| `XXXX_Bouton5` / `XXXX_Button5` | `XXXX_Button5` | BOOL | Bouton 5 : 0 = Not Pushed, 1 = Pushed. |
| `XXXX_BadgeMagnetique` / `XXXX_MagneticBadge` | `XXXX_MagneticBadge` | BOOL | Badge magnétique. |
| `XXXX_CodeSaisi` / `XXXX_EnteredCode` | `XXXX_EnteredCode` | INT | Code saisi : valeur négative = non acquitté, positive = acquitté, 16777215 = aucun code saisi. |
| `XXXX_R_CFG_dtx` | `XXXX_R_CFG_dtx` | USHORT | Configuration lue : paramètre dtx (de 1 à 1440 minutes). |
| `XXXX_R_CFG_tpb` | `XXXX_R_CFG_tpb` | BYTE | Configuration lue : paramètre tpb (de 1 à 60 secondes). |
| `XXXX_R_CFG_tpbq` | `XXXX_R_CFG_tpbq` | BYTE | Configuration lue : paramètre tpbq (de 3 à 60 secondes). |
| `XXXX_R_CFG_csc` | `XXXX_R_CFG_csc` | BOOL | Configuration lue : 0 = Send periodic, 1 = Send periodic+counters change. |
| `XXXX_R_CFG_eat` | `XXXX_R_CFG_eat` | BYTE | Configuration lue : 0 = périodique, 1 = immédiat, 2 = double. |
| `XXXX_R_CFG_rnm` | `XXXX_R_CFG_rnm` | BYTE | Configuration lue : mode de fonctionnement (1, 2, 3, 4, 6, 7, 8 ou 9). |
| `XXXX_R_CFG_Lwf` | `XXXX_R_CFG_Lwf` | BYTE | Configuration lue : paramètre Lwf (octet `0xYZ`). |
| `XXXX_R_CFG_a` | `XXXX_R_CFG_a` | BOOL | Configuration lue : paramètre a (0 = disabled, 1 = enabled). |
| `XXXX_R_CFG_b` | `XXXX_R_CFG_b` | BOOL | Configuration lue : paramètre b (0 = disabled, 1 = enabled). |
| `XXXX_R_CFG_c` | `XXXX_R_CFG_c` | BOOL | Configuration lue : paramètre c (0 = disabled, 1 = enabled). |
| `XXXX_R_CFG_d` | `XXXX_R_CFG_d` | BOOL | Configuration lue : paramètre d (0 = disabled, 1 = enabled). |
| `XXXX_R_CFG_e` | `XXXX_R_CFG_e` | BOOL | Configuration lue : paramètre e (0 = disabled, 1 = enabled). |

### DOWNLINK

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_W_CFG_dtx` | `XXXX_W_CFG_dtx` | USHORT | Paramètre dtx à écrire : limité à 2047 ; 0 est remplacé par 15. |
| `XXXX_W_CFG_tpb` | `XXXX_W_CFG_tpb` | BYTE | Paramètre tpb à écrire : limité à 60 ; 0 est remplacé par 10. |
| `XXXX_W_CFG_tpbq` | `XXXX_W_CFG_tpbq` | BYTE | Paramètre tpbq à écrire. |
| `XXXX_W_CFG_csc` | `XXXX_W_CFG_csc` | BOOL | Paramètre csc à écrire. |
| `XXXX_W_CFG_eat` | `XXXX_W_CFG_eat` | BYTE | Paramètre eat à écrire : limité à 2. |
| `XXXX_W_CFG_rnm` | `XXXX_W_CFG_rnm` | BYTE | Mode de fonctionnement à écrire. Son écriture déclenche l'envoi de la trame de configuration. |
| `XXXX_W_CFG_Lwf` | `XXXX_W_CFG_Lwf` | BYTE | Paramètre Lwf à écrire. |
| `XXXX_W_CFG_a` | `XXXX_W_CFG_a` | BOOL | Paramètre a à écrire. |
| `XXXX_W_CFG_b` | `XXXX_W_CFG_b` | BOOL | Paramètre b à écrire. |
| `XXXX_W_CFG_c` | `XXXX_W_CFG_c` | BOOL | Paramètre c à écrire. |
| `XXXX_W_CFG_d` | `XXXX_W_CFG_d` | BOOL | Paramètre d à écrire. |
| `XXXX_W_CFG_e` | `XXXX_W_CFG_e` | BOOL | Paramètre e à écrire. |

**Remarque** : la trame de configuration n'est envoyée que lorsque `XXXX_W_CFG_rnm` est écrite ; elle reprend alors la valeur de toutes les données `XXXX_W_CFG_…`.
