---
module: Données IoT
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: "Réécriture à partir du décodeur IoT 17.5 : création des données, préfixe XXXX, langue des mnémoniques, options -KEY et -FILE, liste des fabricants"
    version: '17.5'
---

# Données IoT

Lorsqu'une interface d'échanges IoT autodécouvre un capteur, DevI/O crée les blocs et les données du capteur à l'aide du décodeur IoT commun. Le décodeur utilisé dépend du modèle du capteur. Les pages de cette section listent, par fabricant puis par modèle, les données créées : mnémonique, adresse, format et description, en distinguant les données remontées par le capteur (UPLINK) et les données à écrire vers le capteur (DOWNLINK).

## Interfaces d'échanges concernées

Les interfaces d'échanges suivantes utilisent le décodeur IoT commun :

| Interface d'échanges | Fiche |
|---|---|
| DevIOIELoRaWan | [DevIOIELoRaWan](../../Configuration/IE/DevIOIELoRaWan.md) |
| DevIOIESigfoxV2 | [DevIOIESigFoxV2](../../Configuration/IE/DEVIOIESigfox.md) |
| DevIOIESigFox | Pas de fiche dédiée. |
| DevIOIEOrange | Pas de fiche dédiée. |
| DevIOIEObjenious | Pas de fiche dédiée. |

Les données propres à l'interface d'échanges (qualité de la liaison radio, compteur de trames, statut de la liaison descendante, etc.) sont créées par l'interface elle-même et ne figurent pas dans les tableaux des fabricants : voir la fiche de l'interface.

## Modèle du capteur

Le modèle du capteur est indiqué à l'interface d'échanges (argument `-ETYPE` ou fichier de découverte, voir la fiche de l'interface). Les noms de modèle à utiliser sont ceux indiqués dans les pages des fabricants. Si le modèle n'est pas pris en charge par le décodeur, aucune donnée n'est créée pour le capteur et l'interface affiche le message « Decoder Not Found ».

**Remarque** : saisissez le nom du modèle en respectant la casse indiquée. Le décodeur est trouvé sans tenir compte de la casse, mais la création de certaines données, notamment les données DOWNLINK, compare le nom du modèle en tenant compte de la casse.

## Adresse et mnémonique des données

Dans les tableaux, `XXXX` représente le préfixe du capteur :

- Adresse : `XXXX_<adresse>`, où `XXXX` est l'adresse complète du capteur dans l'interface d'échanges (identifiant du capteur, par exemple le DevEUI LoRaWAN ou l'identifiant Sigfox).
- Mnémonique : `XXXX_<mnémonique>`, où `XXXX` est l'identifiant du capteur. En mode un capteur par équipement, le mnémonique n'a pas de préfixe.

Avec l'interface DevIOIEObjenious, les adresses et les mnémoniques sont créés sans préfixe.

Le mnémonique dépend de la langue choisie pour l'équipement : avec l'argument d'équipement `-FR`, les mnémoniques français sont utilisés ; sinon, les mnémoniques anglais. Dans les tableaux, la colonne Mnémonique indique `français / anglais` lorsque les deux diffèrent, et une seule valeur lorsqu'ils sont identiques.

Pour une donnée booléenne, la description indique, lorsqu'ils sont définis, les libellés des états 0 et 1. Pour les autres données, elle indique l'unité lorsque le décodeur la définit.

## Sens UPLINK et DOWNLINK

- UPLINK : données en lecture, créées dans le bloc du capteur et mises à jour à la réception des trames. Chaque donnée UPLINK est rattachée à l'historique du capteur.
- DOWNLINK : données en lecture et écriture, créées dans le bloc `XXXX_DOWNLINK` lorsque la liaison descendante est activée pour le capteur (voir la fiche de l'interface). L'écriture de données DOWNLINK déclenche l'encodage d'une trame descendante vers le capteur, selon les règles propres à chaque modèle (voir les remarques des pages fabricants).

Lorsqu'un modèle n'a pas de donnée DOWNLINK, la page du fabricant l'indique par « Aucune donnée en écriture. ».

## Paramètres du décodeur

Certains modèles nécessitent des paramètres de déchiffrement, transmis au décodeur par l'interface d'échanges :

- DevIOIELoRaWan, DevIOIEOrange et DevIOIESigfoxV2 : colonne `parameters` du fichier de découverte, mémorisée pour chaque capteur.
- DevIOIESigFox : argument d'équipement `-KEY`.
- DevIOIEObjenious : aucun paramètre n'est transmis au décodeur.

| Option | Modèles | Rôle |
|---|---|---|
| `-KEY` | `KAMSTRUP-WM` | Clé AES de déchiffrement des trames, 32 caractères hexadécimaux. Sans clé valide, les trames ne sont pas décodées. |
| `-KEY` | `KAMSTRUP-OMS-LW-WM` | Clé de déchiffrement (DEK), 32 caractères hexadécimaux. |
| `-KEY` | `SOFREL-TEMP-S`, `SOFREL-TEMP-HR-S`, `SOFREL-TEMP-HR-CO2-S` | Clé d'authentification des trames (hachage AES-CMAC de 4 octets ajouté à chaque trame), 32 caractères hexadécimaux ; une clé de 64 caractères est acceptée, seuls ses 32 derniers caractères sont alors utilisés. Si la clé est invalide ou si le hachage ne correspond pas, la trame n'est pas décodée et la donnée `XXXX_HASH-ALARM` passe à 1. |
| `-KEY` | `DIEHL-IZAR-RC-IOT-LRW` | Sans `-FILE` : clés de déchiffrement saisies directement. Avec `-FILE` : nom de la section du fichier de clés à utiliser. Voir la page [DIEHL](diehl.md). |
| `-FILE` | `DIEHL-IZAR-RC-IOT-LRW` | Chemin du fichier de clés (format `.ini`). |

## Fabricants

Fabricants disposant d'une page :

- [ATIM (ACW)](atim-acw.md)
- [Connit](connit.md)
- [DIEHL](diehl.md)
- [ELSYS](elsys.md)
- [ENLESS](enless.md)
- [EVVOS](evvos.md)
- [EXEM](exem.md)
- [INS (INEO SENSE)](ins-ineo-sense.md)
- [Kamstrup](kamstrup.md)
- [MClimate](mclimate.md)
- [Nexelec](nexelec.md)
- [NKE](nke.md)
- [SENSUS](sensus.md)
- [Skiply](skiply.md)
- [SOFREL](sofrel.md)
- [STREGA](strega.md)

Fabricants et modèles pris en charge par le décodeur 17.5 sans page dédiée :

| Fabricant | Modèles |
|---|---|
| ADEUNIS | `ADEUNIS-TEMP`, `ADEUNIS-TEMP-V3`, `ADEUNIS-TEMP-V4`, `ADEUNIS-DRY-CONTACTS`, `ADEUNIS-DRY-CONTACTS-V2`, `ADEUNIS-COMFORT`, `ADEUNIS-COMFORT-V2`, `ADEUNIS-MODBUS`, `ADEUNIS-DELTA-P`, `ADEUNIS-PULSE`, `ADEUNIS-ANALOG`, `ADEUNIS-MOTION`, modèles commençant par `ADEUNIS-TIC` |
| ASCOEL | `ASCOEL-CM868LR`, `ASCOEL-TH868LR` |
| EWATTCH | `EWATTCH_AMB` |
| GESOP | `GESOP-CEGI-1`, `GESOP-CEGI-2`, `GESOP-CEGI-3-4` |
| ITRON | `ITRON-CMI4130` |
| MCF | `MCF-LW12CO2` |
| SECBox | `SECBoxV1` |
| UNABELL | `UNABELL` |

Le décodeur accepte également le modèle `MODEL_GENERIQUE` (décodage JSON générique) ; ce modèle ne crée aucune donnée lors de l'autodécouverte.

## Voir aussi

- [DevIOIELoRaWan](../../Configuration/IE/DevIOIELoRaWan.md)
- [DevIOIESigFoxV2](../../Configuration/IE/DEVIOIESigfox.md)
- [Variables internes](../variables-internes.md)
