---
module: ELSYS
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Vérification et mise à jour sur le décodeur IoT DevI/O 17.5 (modèles, adresses, formats, sens)
    version: '17.5'
---

# ELSYS

Cette page décrit les données créées par DevI/O pour les capteurs ELSYS. Les cinq premières données de chaque tableau (températures, humidité, niveau de batterie) sont créées pour tous les modèles ELSYS.

Les données sont créées par l'autodécouverte des interfaces d'échanges IoT de DevI/O qui utilisent le décodeur IoT commun : LoRaWAN, Orange, Sigfox et Objenious. Elles sont décrites ci-dessous modèle par modèle ; le modèle est le type de capteur indiqué dans la configuration (fichier des capteurs ou type de l'équipement DevI/O).

**Remarque** : saisissez le nom du modèle en respectant la casse indiquée dans les titres ci-dessous. Le choix du décodeur ne tient pas compte de la casse, mais la création des données compare le nom exact du modèle : avec une casse différente, une partie des données n'est pas créée.

Conventions des tableaux :

- « XXXX » représente l'identifiant du capteur : l'adresse du capteur (par exemple le DevEUI en LoRaWAN) est placée devant l'adresse de chaque donnée, séparée par « _ ». Dans le mnémonique, ce préfixe est omis lorsque l'équipement DevI/O ne gère qu'un seul capteur. Avec l'interface Objenious, ni l'adresse ni le mnémonique ne sont préfixés.
- Le mnémonique est créé en français lorsque le paramètre `-FR` est positionné sur l'équipement DevI/O, en anglais sinon. Lorsque les deux libellés diffèrent, ils sont donnés sous la forme « français / anglais ».
- Les données UPLINK sont des données en lecture, alimentées par les trames reçues du capteur. Les données DOWNLINK sont des données en lecture/écriture, regroupées dans le bloc DOWNLINK du capteur ; ce bloc n'est créé que si la liaison descendante est activée pour le capteur (ou pour l'interface d'échanges, selon l'interface).
- « Unité déclarée » et « libellé état 0 / état 1 » reprennent les valeurs renseignées par DevI/O dans les paramètres de la donnée.
- Les données de qualité de liaison (rapport signal/bruit, puissance du signal, compteur de trames, etc.) ajoutées par l'interface d'échanges elle-même ne sont pas reprises dans cette page : elles dépendent de l'interface et non du modèle de capteur.

## ELSYS-ERS et ELSYS-ERS-LITE

Ces deux modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_Temperature IR externe` / `XXXX_IR External temperature` | `XXXX_IR-EXT-TEMP` | DOUBLE | Température infrarouge externe. Unité déclarée : « Temperature ». |
| `XXXX_Temperature IR interne` / `XXXX_IR Intternal temperature` | `XXXX_IR-INT-TEMP` | DOUBLE | Température infrarouge interne. Unité déclarée : « Temperature ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HR` | USHORT | Humidité. Unité déclarée : « Humidite ». |
| `XXXX_Niveau de batterie` / `XXXX_Battery Level` | `XXXX_VDD` | USHORT | Niveau de batterie. Unité déclarée : « mV ». |
| `XXXX_Luminosite` / `XXXX_luminosity` | `XXXX_LUM` | USHORT | Luminosité. Unité déclarée : « lux ». |
| `XXXX_Nbr mouvement` / `XXXX_Nbr motion` | `XXXX_MOTION` | USHORT | Nombre de mouvements détectés. |
| `XXXX_Co2` | `XXXX_CO2` | USHORT | CO2. Unité déclarée : « ppm ». |

**DOWNLINK**

Aucune donnée en écriture.

## ELSYS-ERS-DESK et ELSYS-ERS-EYE

Ces deux modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_Temperature IR externe` / `XXXX_IR External temperature` | `XXXX_IR-EXT-TEMP` | DOUBLE | Température infrarouge externe. Unité déclarée : « Temperature ». |
| `XXXX_Temperature IR interne` / `XXXX_IR Intternal temperature` | `XXXX_IR-INT-TEMP` | DOUBLE | Température infrarouge interne. Unité déclarée : « Temperature ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HR` | USHORT | Humidité. Unité déclarée : « Humidite ». |
| `XXXX_Niveau de batterie` / `XXXX_Battery Level` | `XXXX_VDD` | USHORT | Niveau de batterie. Unité déclarée : « mV ». |
| `XXXX_Luminosite` / `XXXX_luminosity` | `XXXX_LUM` | USHORT | Luminosité. Unité déclarée : « lux ». |
| `XXXX_Nbr mouvement` / `XXXX_Nbr motion` | `XXXX_MOTION` | USHORT | Nombre de mouvements détectés. |
| `XXXX_Occupation` / `XXXX_Occupancy` | `XXXX_OCCUPANCY` | BYTE | Occupation. |

**DOWNLINK**

Aucune donnée en écriture.

## ELSYS-ESM-5K

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_Temperature IR externe` / `XXXX_IR External temperature` | `XXXX_IR-EXT-TEMP` | DOUBLE | Température infrarouge externe. Unité déclarée : « Temperature ». |
| `XXXX_Temperature IR interne` / `XXXX_IR Intternal temperature` | `XXXX_IR-INT-TEMP` | DOUBLE | Température infrarouge interne. Unité déclarée : « Temperature ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HR` | USHORT | Humidité. Unité déclarée : « Humidite ». |
| `XXXX_Niveau de batterie` / `XXXX_Battery Level` | `XXXX_VDD` | USHORT | Niveau de batterie. Unité déclarée : « mV ». |
| `XXXX_Luminosite` / `XXXX_luminosity` | `XXXX_LUM` | USHORT | Luminosité. Unité déclarée : « lux ». |
| `XXXX_Nbr mouvement` / `XXXX_Nbr motion` | `XXXX_MOTION` | USHORT | Nombre de mouvements détectés. |
| `XXXX_Acceleration X` | `XXXX_ACC-X` | SHORT | Accélération sur l'axe X. |
| `XXXX_Acceleration Y` | `XXXX_ACC-Y` | SHORT | Accélération sur l'axe Y. |
| `XXXX_Acceleration Z` | `XXXX_ACC-Z` | SHORT | Accélération sur l'axe Z. |

**DOWNLINK**

Aucune donnée en écriture.

## ELSYS-ELT-1 et ELSYS-ELT-2-HP

Ces deux modèles créent les mêmes données.

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. Unité déclarée : « Temperature ». |
| `XXXX_Temperature IR externe` / `XXXX_IR External temperature` | `XXXX_IR-EXT-TEMP` | DOUBLE | Température infrarouge externe. Unité déclarée : « Temperature ». |
| `XXXX_Temperature IR interne` / `XXXX_IR Intternal temperature` | `XXXX_IR-INT-TEMP` | DOUBLE | Température infrarouge interne. Unité déclarée : « Temperature ». |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HR` | USHORT | Humidité. Unité déclarée : « Humidite ». |
| `XXXX_Niveau de batterie` / `XXXX_Battery Level` | `XXXX_VDD` | USHORT | Niveau de batterie. Unité déclarée : « mV ». |
| `XXXX_Temp1 externe` / `XXXX_External temp1` | `XXXX_EXT-TEMP1` | DOUBLE | Température externe 1. Unité déclarée : « Temperature ». |
| `XXXX_Temp2 externe` / `XXXX_External temp2` | `XXXX_EXT-TEMP2` | DOUBLE | Température externe 2. Unité déclarée : « Temperature ». |
| `XXXX_Pression` / `XXXX_Pressure` | `XXXX_PRESSURE` | DOUBLE | Pression. Unité déclarée : « hPa ». |
| `XXXX_Niveau de bruit` / `XXXX_Noise Level` | `XXXX_SOUND` | DOUBLE | Niveau de bruit. Unité déclarée : « dB ». |
| `XXXX_Analog1` | `XXXX_ANALOG1` | USHORT | Entrée analogique 1. Unité déclarée : « mV ». |
| `XXXX_Analog2` | `XXXX_ANALOG2` | USHORT | Entrée analogique 2. Unité déclarée : « mV ». |
| `XXXX_Nbr d'impulsion 1` / `XXXX_Pulse count 1` | `XXXX_PULSE1` | USHORT | Nombre d'impulsions, entrée 1. |
| `XXXX_Nbr d'impulsion 2` / `XXXX_Pulse count 2` | `XXXX_PULSE2` | USHORT | Nombre d'impulsions, entrée 2. |
| `XXXX_Fuite d'eau externe` / `XXXX_External water leak` | `XXXX_WATERLEAK` | USHORT | Fuite d'eau externe. |
| `XXXX_Distence externe` / `XXXX_External distance` | `XXXX_EXT-DISTANCE` | USHORT | Distance externe. Unité déclarée : « mm ». |
| `XXXX_Valeur ABS d'impulsion 1` / `XXXX_Absolute value Pulse 1` | `XXXX_PULSE1-ABS` | UINT | Valeur absolue du compteur d'impulsions 1. |
| `XXXX_Valeur ABS d'impulsion 2` / `XXXX_Absolute value Pulse 2` | `XXXX_PULSE2-ABS` | UINT | Valeur absolue du compteur d'impulsions 2. |
| `XXXX_Latitude` | `XXXX_LAT` | UINT | Latitude. |
| `XXXX_Longitude` | `XXXX_LONG` | UINT | Longitude. |
| `XXXX_Acceleration X` | `XXXX_ACC-X` | SHORT | Accélération sur l'axe X. |
| `XXXX_Acceleration Y` | `XXXX_ACC-Y` | SHORT | Accélération sur l'axe Y. |
| `XXXX_Acceleration Z` | `XXXX_ACC-Z` | SHORT | Accélération sur l'axe Z. |
| `XXXX_Bouton externe` / `XXXX_External Button` | `XXXX_EXT-DIGITAL` | BOOL | Bouton externe. Libellé état 1 : « on/off ». Le libellé de l'état 1 est « down/upp » lorsque le mnémonique est créé en anglais. |

**DOWNLINK**

Aucune donnée en écriture.
