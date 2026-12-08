---
module: Connit
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Vérification et mise à jour sur le décodeur IoT DevI/O 17.5 (modèles, adresses, formats, sens)
    version: '17.5'
---

# Connit

Cette page décrit les données créées par DevI/O pour les capteurs Connit. Pour les données DOWNLINK, le mnémonique est identique à l'adresse (préfixé par l'identifiant du capteur).

Les données sont créées par l'autodécouverte des interfaces d'échanges IoT de DevI/O qui utilisent le décodeur IoT commun : LoRaWAN, Orange, Sigfox et Objenious. Elles sont décrites ci-dessous modèle par modèle ; le modèle est le type de capteur indiqué dans la configuration (fichier des capteurs ou type de l'équipement DevI/O).

**Remarque** : saisissez le nom du modèle en respectant la casse indiquée dans les titres ci-dessous. Le choix du décodeur ne tient pas compte de la casse, mais la création des données compare le nom exact du modèle : avec une casse différente, une partie des données n'est pas créée.

Conventions des tableaux :

- « XXXX » représente l'identifiant du capteur : l'adresse du capteur (par exemple le DevEUI en LoRaWAN) est placée devant l'adresse de chaque donnée, séparée par « _ ». Dans le mnémonique, ce préfixe est omis lorsque l'équipement DevI/O ne gère qu'un seul capteur. Avec l'interface Objenious, ni l'adresse ni le mnémonique ne sont préfixés.
- Le mnémonique est créé en français lorsque le paramètre `-FR` est positionné sur l'équipement DevI/O, en anglais sinon. Lorsque les deux libellés diffèrent, ils sont donnés sous la forme « français / anglais ».
- Les données UPLINK sont des données en lecture, alimentées par les trames reçues du capteur. Les données DOWNLINK sont des données en lecture/écriture, regroupées dans le bloc DOWNLINK du capteur ; ce bloc n'est créé que si la liaison descendante est activée pour le capteur (ou pour l'interface d'échanges, selon l'interface).
- « Unité déclarée » et « libellé état 0 / état 1 » reprennent les valeurs renseignées par DevI/O dans les paramètres de la donnée.
- Les données de qualité de liaison (rapport signal/bruit, puissance du signal, compteur de trames, etc.) ajoutées par l'interface d'échanges elle-même ne sont pas reprises dans cette page : elles dépendent de l'interface et non du modèle de capteur.

## Connit-TH

La donnée DOWNLINK `XXXX_PAY_LOAD` est créée en mode trame brute (paramètre `-PL` de l'interface, toujours le cas avec l'interface LoRaWAN) ; les données `XXXX_W_…` le sont dans le cas contraire.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_RETRY` | `XXXX_RETRY` | BOOL | Indicateur RETRY. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_COUNTER_FRAMES` | `XXXX_COUNTER_FRAMES` | USHORT | Compteur de trames. |
| `XXXX_VERS` | `XXXX_VERS` | USHORT | Version. |
| `XXXX_COUNT_RESTART` | `XXXX_COUNT_RESTART` | USHORT | Compteur de redémarrages. |
| `XXXX_RESTART` | `XXXX_RESTART` | BOOL | Indicateur de redémarrage. |
| `XXXX_TEMPEXT` | `XXXX_TEMPEXT` | DOUBLE | Température externe. |
| `XXXX_HUM` | `XXXX_HUM` | DOUBLE | Humidité. |
| `XXXX_VDD0` | `XXXX_VDD0` | DOUBLE | Tension d'alimentation VDD0. |
| `XXXX_VDD` | `XXXX_VDD` | DOUBLE | Tension d'alimentation VDD. |
| `XXXX_TEMPINT` | `XXXX_TEMPINT` | DOUBLE | Température interne. |
| `XXXX_TEMPEXTH` | `XXXX_TEMPEXTH` | BOOL | Indicateur TEMPEXTH (température externe, seuil haut). |
| `XXXX_TEMPEXTL` | `XXXX_TEMPEXTL` | BOOL | Indicateur TEMPEXTL (température externe, seuil bas). |
| `XXXX_TEMPINTH` | `XXXX_TEMPINTH` | BOOL | Indicateur TEMPINTH (température interne, seuil haut). |
| `XXXX_TEMPINTL` | `XXXX_TEMPINTL` | BOOL | Indicateur TEMPINTL (température interne, seuil bas). |
| `XXXX_HUMH` | `XXXX_HUMH` | BOOL | Indicateur HUMH (humidité, seuil haut). |
| `XXXX_HUML` | `XXXX_HUML` | BOOL | Indicateur HUML (humidité, seuil bas). |
| `XXXX_EVENT` | `XXXX_EVENT` | USHORT | Événement. |
| `XXXX_USERACTION` | `XXXX_USERACTION` | BOOL | Indicateur USERACTION (action utilisateur). |
| `XXXX_ERROR` | `XXXX_ERROR` | USHORT | Erreur. |
| `XXXX_AES` | `XXXX_AES` | BOOL | Paramètre AES. |
| `XXXX_SPEED` | `XXXX_SPEED` | USHORT | Paramètre SPEED. |
| `XXXX_PERIODDL` | `XXXX_PERIODDL` | USHORT | Paramètre PERIODDL. |
| `XXXX_NETWORK` | `XXXX_NETWORK` | USHORT | Paramètre NETWORK. |
| `XXXX_ETOFFSET` | `XXXX_ETOFFSET` | USHORT | Paramètre ETOFFSET. |
| `XXXX_ETACC` | `XXXX_ETACC` | USHORT | Paramètre ETACC. |
| `XXXX_TEMPLOW` | `XXXX_TEMPLOW` | USHORT | Paramètre TEMPLOW. |
| `XXXX_TEMPHIGH` | `XXXX_TEMPHIGH` | USHORT | Paramètre TEMPHIGH. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PAY_LOAD` | `XXXX_PAY_LOAD` | ARRAY | Trame brute à émettre vers le capteur (tableau de caractères, 16 au plus). Créée lorsque l'interface fonctionne en mode trame brute (paramètre `-PL` de l'interface, toujours le cas avec l'interface LoRaWAN). |
| `XXXX_W_AES` | `XXXX_W_AES` | BOOL | Écriture du paramètre AES. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_SPEED` | `XXXX_W_SPEED` | USHORT | Écriture du paramètre SPEED. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_PERIODDL` | `XXXX_W_PERIODDL` | USHORT | Écriture du paramètre PERIODDL. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_NETWORK` | `XXXX_W_NETWORK` | USHORT | Écriture du paramètre NETWORK. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_INFOTIC` | `XXXX_W_INFOTIC` | BOOL | Écriture du paramètre INFOTIC. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_SCENARIO` | `XXXX_W_SCENARIO` | USHORT | Écriture du paramètre SCENARIO. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_ACCINDEX` | `XXXX_W_ACCINDEX` | USHORT | Écriture du paramètre ACCINDEX. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_ACCDELTA` | `XXXX_W_ACCDELTA` | USHORT | Écriture du paramètre ACCDELTA. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_TEMPLOW` | `XXXX_W_TEMPLOW` | USHORT | Écriture du paramètre TEMPLOW. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_TEMPHIGH` | `XXXX_W_TEMPHIGH` | USHORT | Écriture du paramètre TEMPHIGH. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |

## Connit-Pulse

La donnée DOWNLINK `XXXX_PAY_LOAD` est créée en mode trame brute (paramètre `-PL` de l'interface, toujours le cas avec l'interface LoRaWAN) ; les données `XXXX_W_…` le sont dans le cas contraire.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_RETRY` | `XXXX_RETRY` | BOOL | Indicateur RETRY. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_COUNTER_FRAMES` | `XXXX_COUNTER_FRAMES` | USHORT | Compteur de trames. |
| `XXXX_VERS` | `XXXX_VERS` | USHORT | Version. |
| `XXXX_COUNT_RESTART` | `XXXX_COUNT_RESTART` | USHORT | Compteur de redémarrages. |
| `XXXX_RESTART` | `XXXX_RESTART` | BOOL | Indicateur de redémarrage. |
| `XXXX_TMAX` | `XXXX_TMAX` | DOUBLE | Température maximale. |
| `XXXX_TMIN` | `XXXX_TMIN` | DOUBLE | Température minimale. |
| `XXXX_VDD0` | `XXXX_VDD0` | DOUBLE | Tension d'alimentation VDD0. |
| `XXXX_VDD` | `XXXX_VDD` | DOUBLE | Tension d'alimentation VDD. |
| `XXXX_INDEX` | `XXXX_INDEX` | DOUBLE | Index. |
| `XXXX_FLOWMAX` | `XXXX_FLOWMAX` | DOUBLE | Débit maximal. |
| `XXXX_FLOWMIN` | `XXXX_FLOWMIN` | DOUBLE | Débit minimal. |
| `XXXX_TEMPINTH` | `XXXX_TEMPINTH` | BOOL | Indicateur TEMPINTH (température interne, seuil haut). |
| `XXXX_TEMPINTL` | `XXXX_TEMPINTL` | BOOL | Indicateur TEMPINTL (température interne, seuil bas). |
| `XXXX_EVENT` | `XXXX_EVENT` | USHORT | Événement. |
| `XXXX_USERACTION` | `XXXX_USERACTION` | BOOL | Indicateur USERACTION (action utilisateur). |
| `XXXX_LEAKLEVEL` | `XXXX_LEAKLEVEL` | USHORT | Niveau de fuite. |
| `XXXX_LEAK` | `XXXX_LEAK` | BOOL | Indicateur de fuite. |
| `XXXX_ERROR` | `XXXX_ERROR` | USHORT | Erreur. |
| `XXXX_AES` | `XXXX_AES` | BOOL | Paramètre AES. |
| `XXXX_SPEED` | `XXXX_SPEED` | USHORT | Paramètre SPEED. |
| `XXXX_PERIODDL` | `XXXX_PERIODDL` | USHORT | Paramètre PERIODDL. |
| `XXXX_NETWORK` | `XXXX_NETWORK` | USHORT | Paramètre NETWORK. |
| `XXXX_ACCINDEX` | `XXXX_ACCINDEX` | USHORT | Paramètre ACCINDEX. |
| `XXXX_ACCDELTA` | `XXXX_ACCDELTA` | USHORT | Paramètre ACCDELTA. |
| `XXXX_TEMPLOW` | `XXXX_TEMPLOW` | USHORT | Paramètre TEMPLOW. |
| `XXXX_TEMPHIGH` | `XXXX_TEMPHIGH` | USHORT | Paramètre TEMPHIGH. |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PAY_LOAD` | `XXXX_PAY_LOAD` | ARRAY | Trame brute à émettre vers le capteur (tableau de caractères, 16 au plus). Créée lorsque l'interface fonctionne en mode trame brute (paramètre `-PL` de l'interface, toujours le cas avec l'interface LoRaWAN). |
| `XXXX_W_AES` | `XXXX_W_AES` | BOOL | Écriture du paramètre AES. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_SPEED` | `XXXX_W_SPEED` | USHORT | Écriture du paramètre SPEED. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_PERIODDL` | `XXXX_W_PERIODDL` | USHORT | Écriture du paramètre PERIODDL. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_NETWORK` | `XXXX_W_NETWORK` | USHORT | Écriture du paramètre NETWORK. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_INFOTIC` | `XXXX_W_INFOTIC` | BOOL | Écriture du paramètre INFOTIC. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_SCENARIO` | `XXXX_W_SCENARIO` | USHORT | Écriture du paramètre SCENARIO. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_ACCINDEX` | `XXXX_W_ACCINDEX` | USHORT | Écriture du paramètre ACCINDEX. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_ACCDELTA` | `XXXX_W_ACCDELTA` | USHORT | Écriture du paramètre ACCDELTA. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_TEMPLOW` | `XXXX_W_TEMPLOW` | USHORT | Écriture du paramètre TEMPLOW. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_TEMPHIGH` | `XXXX_W_TEMPHIGH` | USHORT | Écriture du paramètre TEMPHIGH. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |

## Connit-TIC

La donnée DOWNLINK `XXXX_PAY_LOAD` est créée en mode trame brute (paramètre `-PL` de l'interface, toujours le cas avec l'interface LoRaWAN) ; les données `XXXX_W_…` le sont dans le cas contraire.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_RETRY` | `XXXX_RETRY` | BOOL | Indicateur RETRY. |
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | USHORT | Type du message reçu. |
| `XXXX_COUNTER_FRAMES` | `XXXX_COUNTER_FRAMES` | USHORT | Compteur de trames. |
| `XXXX_VERS` | `XXXX_VERS` | USHORT | Version. |
| `XXXX_COUNT_RESTART` | `XXXX_COUNT_RESTART` | USHORT | Compteur de redémarrages. |
| `XXXX_RESTART` | `XXXX_RESTART` | BOOL | Indicateur de redémarrage. |
| `XXXX_TMAX` | `XXXX_TMAX` | DOUBLE | Température maximale. |
| `XXXX_TMIN` | `XXXX_TMIN` | DOUBLE | Température minimale. |
| `XXXX_VDD0` | `XXXX_VDD0` | DOUBLE | Tension d'alimentation VDD0. |
| `XXXX_VDD` | `XXXX_VDD` | DOUBLE | Tension d'alimentation VDD. |
| `XXXX_INDEX` | `XXXX_INDEX` | DOUBLE | Index. |
| `XXXX_USERACTION` | `XXXX_USERACTION` | BOOL | Indicateur USERACTION (action utilisateur). |
| `XXXX_TEMPINTH` | `XXXX_TEMPINTH` | BOOL | Indicateur TEMPINTH (température interne, seuil haut). |
| `XXXX_TEMPINTL` | `XXXX_TEMPINTL` | BOOL | Indicateur TEMPINTL (température interne, seuil bas). |
| `XXXX_NEWTARIF` | `XXXX_NEWTARIF` | BOOL | Indicateur NEWTARIF (changement de tarif). |
| `XXXX_EVENT` | `XXXX_EVENT` | USHORT | Événement. |
| `XXXX_ERROR` | `XXXX_ERROR` | USHORT | Erreur. |
| `XXXX_SPEED` | `XXXX_SPEED` | USHORT | Paramètre SPEED. |
| `XXXX_PERIODDL` | `XXXX_PERIODDL` | USHORT | Paramètre PERIODDL. |
| `XXXX_NETWORK` | `XXXX_NETWORK` | USHORT | Paramètre NETWORK. |
| `XXXX_INFOTIC` | `XXXX_INFOTIC` | BOOL | Paramètre INFOTIC. |
| `XXXX_SCENARIO` | `XXXX_SCENARIO` | USHORT | Paramètre SCENARIO. |
| `XXXX_ACCINDEX` | `XXXX_ACCINDEX` | USHORT | Paramètre ACCINDEX. |
| `XXXX_ACCDELTA` | `XXXX_ACCDELTA` | USHORT | Paramètre ACCDELTA. |
| `XXXX_TEMPLOW` | `XXXX_TEMPLOW` | USHORT | Paramètre TEMPLOW. |
| `XXXX_TEMPHIGH` | `XXXX_TEMPHIGH` | USHORT | Paramètre TEMPHIGH. |
| `XXXX_MESURES1` | `XXXX_MESURES1` | STRING | Information TIC « MESURES1 ». |
| `XXXX_PTCOUR1` | `XXXX_PTCOUR1` | STRING | Information TIC « PTCOUR1 ». |
| `XXXX_TARIFDYN` | `XXXX_TARIFDYN` | STRING | Information TIC « TARIFDYN ». |
| `XXXX_ETATDYN1` | `XXXX_ETATDYN1` | STRING | Information TIC « ETATDYN1 ». |
| `XXXX_CONFIG` | `XXXX_CONFIG` | STRING | Information TIC « CONFIG ». |
| `XXXX_MESURES2` | `XXXX_MESURES2` | STRING | Information TIC « MESURES2 ». |
| `XXXX_PTCOUR2` | `XXXX_PTCOUR2` | STRING | Information TIC « PTCOUR2 ». |
| `XXXX_ETATDYN2` | `XXXX_ETATDYN2` | STRING | Information TIC « ETATDYN2 ». |
| `XXXX_OPTARIF` | `XXXX_OPTARIF` | STRING | Information TIC « OPTARIF ». |
| `XXXX_PTEC` | `XXXX_PTEC` | STRING | Information TIC « PTEC ». |
| `XXXX_DebP` | `XXXX_DebP` | STRING | Information TIC « DebP ». |
| `XXXX_DebP_1` | `XXXX_DebP-1` | STRING | Information TIC « DebP_1 ». |
| `XXXX_FinP_1` | `XXXX_FinP-1` | STRING | Information TIC « FinP_1 ». |
| `XXXX_DebP_2` | `XXXX_DebP_2` | STRING | Information TIC « DebP_2 ». |
| `XXXX_DebP_1_2` | `XXXX_DebP-1_2` | STRING | Information TIC « DebP_1_2 ». |
| `XXXX_FinP_1_2` | `XXXX_FinP-1_2` | STRING | Information TIC « FinP_1_2 ». |
| `XXXX_EA_s` | `XXXX_EA_s` | DOUBLE | Information TIC « EA_s ». |
| `XXXX_ER_POS_s` | `XXXX_ER+_s` | DOUBLE | Information TIC « ER_POS_s ». |
| `XXXX_ER_NEG_s` | `XXXX_ER-_s` | DOUBLE | Information TIC « ER_NEG_s ». |
| `XXXX_EAPP_s` | `XXXX_EAPP_s` | DOUBLE | Information TIC « EAPP_s ». |
| `XXXX_PA1_s` | `XXXX_PA1_s` | DOUBLE | Information TIC « PA1_s ». |
| `XXXX_PA2_s` | `XXXX_PA2_s` | DOUBLE | Information TIC « PA2_s ». |
| `XXXX_PA3_s` | `XXXX_PA3_s` | DOUBLE | Information TIC « PA3_s ». |
| `XXXX_PA4_s` | `XXXX_PA4_s` | DOUBLE | Information TIC « PA4_s ». |
| `XXXX_PA5_s` | `XXXX_PA5_s` | DOUBLE | Information TIC « PA5_s ». |
| `XXXX_PA6_s` | `XXXX_PA6_s` | DOUBLE | Information TIC « PA6_s ». |
| `XXXX_ADS` | `XXXX_ADS` | DOUBLE | Information TIC « ADS ». |
| `XXXX_PS` | `XXXX_PS` | DOUBLE | Information TIC « PS ». |
| `XXXX_PMAX_s` | `XXXX_PMAX_s` | DOUBLE | Information TIC « PMAX_s ». |
| `XXXX_TGPHI_s` | `XXXX_TGPHI_s` | DOUBLE | Information TIC « TGPHI_s ». |
| `XXXX_EAP_s` | `XXXX_EAP_s` | DOUBLE | Information TIC « EAP_s ». |
| `XXXX_ER_POS_P_s` | `XXXX_ER+P_s` | DOUBLE | Information TIC « ER_POS_P_s ». |
| `XXXX_ER_NEG_P_s` | `XXXX_ER-P_s` | DOUBLE | Information TIC « ER_NEG_P_s ». |
| `XXXX_EaP_1_s` | `XXXX_EaP-1_s` | DOUBLE | Information TIC « EaP_1_s ». |
| `XXXX_ER_POS_P_1_s` | `XXXX_ER+P-1_s` | DOUBLE | Information TIC « ER_POS_P_1_s ». |
| `XXXX_ER_NEG_P_1_s` | `XXXX_ER-P-1_s` | DOUBLE | Information TIC « ER_NEG_P_1_s ». |
| `XXXX_PA1MN` | `XXXX_PA1MN` | DOUBLE | Information TIC « PA1MN ». |
| `XXXX_EaP_s2` | `XXXX_EaP_s2` | DOUBLE | Information TIC « EaP_s2 ». |
| `XXXX_ISOUSC` | `XXXX_ISOUSC` | DOUBLE | Information TIC « ISOUSC ». |
| `XXXX_INST1` | `XXXX_INST1` | DOUBLE | Information TIC « INST1 ». |
| `XXXX_INST2` | `XXXX_INST2` | DOUBLE | Information TIC « INST2 ». |
| `XXXX_INST3` | `XXXX_INST3` | DOUBLE | Information TIC « INST3 ». |
| `XXXX_INST` | `XXXX_INST` | DOUBLE | Information TIC « INST ». |
| `XXXX_IMAX1` | `XXXX_IMAX1` | DOUBLE | Information TIC « IMAX1 ». |
| `XXXX_IMAX2` | `XXXX_IMAX2` | DOUBLE | Information TIC « IMAX2 ». |
| `XXXX_IMAX3` | `XXXX_IMAX3` | DOUBLE | Information TIC « IMAX3 ». |
| `XXXX_IMAX` | `XXXX_IMAX` | DOUBLE | Information TIC « IMAX ». |
| `XXXX_PAPP` | `XXXX_PAPP` | DOUBLE | Information TIC « PAPP ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PAY_LOAD` | `XXXX_PAY_LOAD` | ARRAY | Trame brute à émettre vers le capteur (tableau de caractères, 16 au plus). Créée lorsque l'interface fonctionne en mode trame brute (paramètre `-PL` de l'interface, toujours le cas avec l'interface LoRaWAN). |
| `XXXX_W_AES` | `XXXX_W_AES` | BOOL | Écriture du paramètre AES. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_SPEED` | `XXXX_W_SPEED` | USHORT | Écriture du paramètre SPEED. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_PERIODDL` | `XXXX_W_PERIODDL` | USHORT | Écriture du paramètre PERIODDL. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_NETWORK` | `XXXX_W_NETWORK` | USHORT | Écriture du paramètre NETWORK. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_INFOTIC` | `XXXX_W_INFOTIC` | BOOL | Écriture du paramètre INFOTIC. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_SCENARIO` | `XXXX_W_SCENARIO` | USHORT | Écriture du paramètre SCENARIO. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_ACCINDEX` | `XXXX_W_ACCINDEX` | USHORT | Écriture du paramètre ACCINDEX. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_ACCDELTA` | `XXXX_W_ACCDELTA` | USHORT | Écriture du paramètre ACCDELTA. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_TEMPLOW` | `XXXX_W_TEMPLOW` | USHORT | Écriture du paramètre TEMPLOW. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |
| `XXXX_W_TEMPHIGH` | `XXXX_W_TEMPHIGH` | USHORT | Écriture du paramètre TEMPHIGH. Créée lorsque l'interface ne fonctionne pas en mode trame brute (paramètre `-PL` absent). |

## Connit-LiveYellowTIC

Pour ce modèle, la donnée DOWNLINK n'est créée qu'en mode trame brute (paramètre `-PL` de l'interface, toujours le cas avec l'interface LoRaWAN).

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_TypeMessage` / `XXXX_MessageKind` | `XXXX_KIND` | BYTE | Type du message reçu. |
| `XXXX_CONNECT` | `XXXX_CONNECT` | BOOL | Interface TIC raccordée. |
| `XXXX_COUNTER_TYPE` | `XXXX_COUNTER_TYPE` | BYTE | Type de compteur. |
| `XXXX_VERSION` | `XXXX_VERSION` | BYTE | Version. |
| `XXXX_TARIF_OPTION` | `XXXX_TARIF_OPTION` | BYTE | Option tarifaire. |
| `XXXX_SPEED` | `XXXX_SPEED` | BYTE | Paramètre SPEED. |
| `XXXX_NB_DL` | `XXXX_NB_DL` | USHORT | Nombre de transmissions DOWNLINK. |
| `XXXX_NB_UL` | `XXXX_NB_UL` | USHORT | Nombre de transmissions UPLINK. |
| `XXXX_REFRESH_PERIOD` | `XXXX_REFRESH_PERIOD` | USHORT | Période de rafraîchissement. |
| `XXXX_SIGFOX_ENABLE` | `XXXX_SIGFOX_ENABLE` | BOOL | Communication Sigfox active. |
| `XXXX_LORA_ENABLE` | `XXXX_LORA_ENABLE` | BOOL | Communication LoRa active. |
| `XXXX_ACCURACY` | `XXXX_ACCURACY` | USHORT | Précision. |
| `XXXX_NB_ACK_LORA` | `XXXX_NB_ACK_LORA` | USHORT | Nombre de trames LoRa acquittées. |
| `XXXX_TEMP_LOW` | `XXXX_TEMP_LOW` | DOUBLE | Seuil bas de température. |
| `XXXX_TEMP_HIGH` | `XXXX_TEMP_HIGH` | DOUBLE | Seuil haut de température. |
| `XXXX_RESET` | `XXXX_RESET` | BOOL | Indicateur de redémarrage. |
| `XXXX_RESET_CAUSE` | `XXXX_RESET_CAUSE` | BYTE | Cause du redémarrage. |
| `XXXX_EVENT` | `XXXX_EVENT` | BYTE | Événement. |
| `XXXX_VDD0` | `XXXX_VDD0` | DOUBLE | Tension d'alimentation VDD0. |
| `XXXX_BASE` | `XXXX_BASE` | DOUBLE | Index de la période tarifaire « BASE ». |
| `XXXX_HCHC` | `XXXX_HCHC` | DOUBLE | Index de la période tarifaire « HCHC ». |
| `XXXX_HCHP` | `XXXX_HCHP` | DOUBLE | Index de la période tarifaire « HCHP ». |
| `XXXX_EJPHN` | `XXXX_EJPHN` | DOUBLE | Index de la période tarifaire « EJPHN ». |
| `XXXX_EJPHPM` | `XXXX_EJPHPM` | DOUBLE | Index de la période tarifaire « EJPHPM ». |
| `XXXX_BBRHCJB` | `XXXX_BBRHCJB` | DOUBLE | Index de la période tarifaire « BBRHCJB ». |
| `XXXX_BBRHPJB` | `XXXX_BBRHPJB` | DOUBLE | Index de la période tarifaire « BBRHPJB ». |
| `XXXX_BBRHCJW` | `XXXX_BBRHCJW` | DOUBLE | Index de la période tarifaire « BBRHCJW ». |
| `XXXX_BBRHPJW` | `XXXX_BBRHPJW` | DOUBLE | Index de la période tarifaire « BBRHPJW ». |
| `XXXX_BBRHCJR` | `XXXX_BBRHCJR` | DOUBLE | Index de la période tarifaire « BBRHCJR ». |
| `XXXX_BBRHPJR` | `XXXX_BBRHPJR` | DOUBLE | Index de la période tarifaire « BBRHPJR ». |
| `XXXX_HPH` | `XXXX_HPH` | DOUBLE | Index de la période tarifaire « HPH ». |
| `XXXX_HCH` | `XXXX_HCH` | DOUBLE | Index de la période tarifaire « HCH ». |
| `XXXX_HPE` | `XXXX_HPE` | DOUBLE | Index de la période tarifaire « HPE ». |
| `XXXX_HCE` | `XXXX_HCE` | DOUBLE | Index de la période tarifaire « HCE ». |
| `XXXX_P` | `XXXX_P` | DOUBLE | Index de la période tarifaire « P ». |
| `XXXX_PM` | `XXXX_PM` | DOUBLE | Index de la période tarifaire « PM ». |
| `XXXX_HH` | `XXXX_HH` | DOUBLE | Index de la période tarifaire « HH ». |
| `XXXX_HPD` | `XXXX_HPD` | DOUBLE | Index de la période tarifaire « HPD ». |
| `XXXX_HCD` | `XXXX_HCD` | DOUBLE | Index de la période tarifaire « HCD ». |
| `XXXX_JA` | `XXXX_JA` | DOUBLE | Index de la période tarifaire « JA ». |
| `XXXX_HD` | `XXXX_HD` | DOUBLE | Index de la période tarifaire « HD ». |
| `XXXX_HM` | `XXXX_HM` | DOUBLE | Index de la période tarifaire « HM ». |
| `XXXX_DSM` | `XXXX_DSM` | DOUBLE | Index de la période tarifaire « DSM ». |
| `XXXX_SCM` | `XXXX_SCM` | DOUBLE | Index de la période tarifaire « SCM ». |
| `XXXX_HPH_and_P` | `XXXX_HPH_and_P` | DOUBLE | Cumul des index des périodes tarifaires « HPH » et « P ». |

**DOWNLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_PAY_LOAD` | `XXXX_PAY_LOAD` | ARRAY | Trame brute à émettre vers le capteur (tableau de caractères, 16 au plus). Créée lorsque l'interface fonctionne en mode trame brute (paramètre `-PL` de l'interface, toujours le cas avec l'interface LoRaWAN). |
