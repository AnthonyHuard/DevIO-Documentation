---
module: EXEM
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Vérification et mise à jour sur le décodeur IoT DevI/O 17.5 (modèles, adresses, formats, sens)
    version: '17.5'
---

# EXEM

Cette page décrit les données créées par DevI/O pour les capteurs EXEM.

Les données sont créées par l'autodécouverte des interfaces d'échanges IoT de DevI/O qui utilisent le décodeur IoT commun : LoRaWAN, Orange, Sigfox et Objenious. Elles sont décrites ci-dessous modèle par modèle ; le modèle est le type de capteur indiqué dans la configuration (fichier des capteurs ou type de l'équipement DevI/O).

**Remarque** : saisissez le nom du modèle en respectant la casse indiquée dans les titres ci-dessous. Le choix du décodeur ne tient pas compte de la casse, mais la création des données compare le nom exact du modèle : avec une casse différente, une partie des données n'est pas créée.

Conventions des tableaux :

- « XXXX » représente l'identifiant du capteur : l'adresse du capteur (par exemple le DevEUI en LoRaWAN) est placée devant l'adresse de chaque donnée, séparée par « _ ». Dans le mnémonique, ce préfixe est omis lorsque l'équipement DevI/O ne gère qu'un seul capteur. Avec l'interface Objenious, ni l'adresse ni le mnémonique ne sont préfixés.
- Le mnémonique est créé en français lorsque le paramètre `-FR` est positionné sur l'équipement DevI/O, en anglais sinon. Lorsque les deux libellés diffèrent, ils sont donnés sous la forme « français / anglais ».
- Les données UPLINK sont des données en lecture, alimentées par les trames reçues du capteur. Les données DOWNLINK sont des données en lecture/écriture, regroupées dans le bloc DOWNLINK du capteur ; ce bloc n'est créé que si la liaison descendante est activée pour le capteur (ou pour l'interface d'échanges, selon l'interface).
- « Unité déclarée » et « libellé état 0 / état 1 » reprennent les valeurs renseignées par DevI/O dans les paramètres de la donnée.
- Les données de qualité de liaison (rapport signal/bruit, puissance du signal, compteur de trames, etc.) ajoutées par l'interface d'échanges elle-même ne sont pas reprises dans cette page : elles dépendent de l'interface et non du modèle de capteur.

## EXEM-OdO

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_Champ Electrique` / `XXXX_Electric Field` | `XXXX_ELECTRIC-FIELD` | DOUBLE | Champ électrique. |
| `XXXX_Vx` | `XXXX_Vx` | INT | Tension Vx. |
| `XXXX_Vy` | `XXXX_Vy` | INT | Tension Vy. |
| `XXXX_Vz` | `XXXX_Vz` | INT | Tension Vz. |
| `XXXX_Temperature` | `XXXX_TEMP` | SHORT | Température. |
| `XXXX_Voltage de Batterie` / `XXXX_Battery Voltage` | `XXXX_BATTERY-VOLTAGE` | USHORT | Tension de la batterie. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 1=faible 0=OK ». |
| `XXXX_Pile de Secours` / `XXXX_Backup Battery` | `XXXX_BACKUP-BATTERY` | BOOL | Pile de secours. |

**DOWNLINK**

Aucune donnée en écriture.

## EXEM-OdO-V2

**UPLINK**

| Mnémonique | Adresse | Format | Description |
|---|---|---|---|
| `XXXX_Champ Electrique1` / `XXXX_Electric Field1` | `XXXX_ELECTRIC-FIELD1` | DOUBLE | Champ électrique 1. |
| `XXXX_Champ Electrique2` / `XXXX_Electric Field2` | `XXXX_ELECTRIC-FIELD2` | DOUBLE | Champ électrique 2. |
| `XXXX_Vx` | `XXXX_Vx` | INT | Tension Vx. |
| `XXXX_Vy` | `XXXX_Vy` | INT | Tension Vy. |
| `XXXX_Vz` | `XXXX_Vz` | INT | Tension Vz. |
| `XXXX_Temperature` | `XXXX_TEMP` | DOUBLE | Température. |
| `XXXX_Humidite` / `XXXX_Humidity` | `XXXX_HUM` | SHORT | Humidité. |
| `XXXX_Batterie` / `XXXX_Battery` | `XXXX_BATTERY` | BOOL | État de la batterie. Libellé état 1 : « 1=faible 0=OK ». |
| `XXXX_Pile de Secours` / `XXXX_Backup Battery` | `XXXX_BACKUP-BATTERY` | BOOL | Pile de secours. |

**DOWNLINK**

Aucune donnée en écriture.
