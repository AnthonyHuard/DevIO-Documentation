---
module: Formats de données
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; types de données, tailles, plages et noms DevI/O Studio vérifiés sur DevI/O 17.5
    version: '17.5'
---

# Formats de données

Chaque donnée DevI/O a un type, identifié par un code numérique et une constante `DEVIO_DATA_*`. Le code apparaît dans les fichiers XML d'autodécouverte et d'autoconfiguration, et dans les réponses aux [commandes en ligne](../Exploitation/commandes-en-ligne.md) en mode numérique ; en mode texte, ces réponses affichent le libellé serveur indiqué dans les tableaux ci-dessous.

## Types élémentaires

Ce sont les formats proposés dans DevI/O Studio pour les données numériques, booléennes et les éléments d'un tableau.

| Code | Constante | Nom dans DevI/O Studio | Libellé serveur | Taille | Plage de valeurs |
| --- | --- | --- | --- | --- | --- |
| 8 | `DEVIO_DATA_BOOL` | Bool | `bool` | 4 octets | 0 ou 1 |
| 9 | `DEVIO_DATA_BYTE` | Byte | `byte` | 1 octet | 0 à 255 |
| 10 | `DEVIO_DATA_UCHAR` | UChar | `uchar` | 1 octet | 0 à 255 |
| 11 | `DEVIO_DATA_CHAR` | Char | `char` | 1 octet | -128 à 127 |
| 12 | `DEVIO_DATA_USHORT` | UShort | `ushort` | 2 octets | 0 à 65 535 |
| 13 | `DEVIO_DATA_SHORT` | Short | `short` | 2 octets | -32 768 à 32 767 |
| 14 | `DEVIO_DATA_UINT` | UInt | `uInt` | 4 octets | 0 à 4 294 967 295 |
| 15 | `DEVIO_DATA_INT` | Int | `int` | 4 octets | -2 147 483 648 à 2 147 483 647 |
| 16 | `DEVIO_DATA_ULONG` | ULong | `ulong` | 4 octets | 0 à 4 294 967 295 |
| 17 | `DEVIO_DATA_LONG` | Long | `long` | 4 octets | -2 147 483 648 à 2 147 483 647 |
| 18 | `DEVIO_DATA_FLOAT` | Float | `float` | 4 octets | Réel, environ -3,4 × 10^38 à 3,4 × 10^38 |
| 19 | `DEVIO_DATA_DOUBLE` | Double | `double` | 8 octets | Réel, environ -1,8 × 10^308 à 1,8 × 10^308 |

**Remarque** : `DEVIO_DATA_ULONG` et `DEVIO_DATA_LONG` ont la même taille et la même plage que `DEVIO_DATA_UINT` et `DEVIO_DATA_INT`.

## Types composés et types particuliers

| Code | Constante | Nom dans DevI/O Studio | Libellé serveur | Contenu |
| --- | --- | --- | --- | --- |
| 20 | `DEVIO_DATA_ARRAY` | Array | `array` | Tableau d'éléments de même type élémentaire. |
| 21 | `DEVIO_DATA_STRUCTURE` | aucun | `structure` | Structure (suite d'octets). Non proposée à la création dans DevI/O Studio. |
| 22 | `DEVIO_DATA_STRING` | String | `string` | Chaîne de caractères. |
| 23 | `DEVIO_DATA_DAY_TIME` | Horodatage | `day time` | Date et heure de l'équipement. |
| 24 | `DEVIO_DATA_HISTORICAL` | Historique | `historical` | Historiques de l'équipement. |
| 25 | `DEVIO_DATA_HISTORICALS_RECORDS` | aucun | `historical record` | Enregistrements d'historiques. |
| 26 | `DEVIO_DATA_FILE` | Fichier | `file` | Fichiers échangés avec l'équipement. |
| 27 | `DEVIO_DATA_PHYSICAL` | Analogique | `physical` | Variable analogique du serveur ; sa valeur est un réel (`double`). |
| 28 | `DEVIO_DATA_LOGICAL` | Logique | `logical` | Variable logique du serveur. |
| 29 | `DEVIO_DATA_COUNTER` | Compteur | `counter` | Variable compteur du serveur. |
| 30 | `DEVIO_DATA_CHRONOMETER` | Chronomètre | `chronometer` | Variable chronomètre du serveur. |
| 35 | `DEVIO_DATA_ALARM` | Alarme | `alarm` | Alarme. |

Les codes 0 à 7 et 31 à 34 désignent des objets qui ne sont pas des données (serveur, canaux, interfaces, équipements, blocs, tâches, groupes, scripts).

## Formats dans DevI/O Studio

Une donnée est créée sous un équipement ou un bloc par le menu contextuel **Nouvelle donnée**. Le choix du menu détermine le type, puis le champ **Format** précise le type élémentaire :

| Menu | Type créé | Champ Format | Champ Taille |
| --- | --- | --- | --- |
| **booléenne...** | `DEVIO_DATA_BOOL` | non affiché | non affiché |
| **numérique...** | Type élémentaire choisi dans **Format** | Byte, UChar, Char, UShort, Short, UInt, Int, ULong, Long, Float ou Double (Byte par défaut) | non affiché |
| **chaîne...** | `DEVIO_DATA_STRING` | non affiché (éléments au format UShort) | nombre de caractères, 1 au minimum |
| **tableau...** | `DEVIO_DATA_ARRAY` | type des éléments : Bool ou l'un des formats numériques (Byte par défaut) | nombre d'éléments, de 2 jusqu'à 65 535 octets au total |
| **horodatage...** | `DEVIO_DATA_DAY_TIME` | non affiché | non affiché |
| **fichier...** | `DEVIO_DATA_FILE` | non affiché | non affiché |

Pour un tableau, le nombre maximal d'éléments est donc 65 535 divisé par la taille d'un élément (par exemple 32 767 éléments UShort ou 8 191 éléments Double).

Une donnée de type horodatage ne possède pas d'adresse globale : ses adresses sont saisies séparément pour l'année (`YY`), le mois (`MO`), le jour (`DD`), l'heure (`HH`), les minutes (`MI`), les secondes (`SS`), le jour de la semaine (`WD`) et le numéro de semaine (`WN`). Une donnée de type fichier se configure par ses répertoires source et destination.

**Remarque** : la syntaxe du champ **Adresse** d'une donnée dépend de l'interface d'échanges de l'équipement. Elle est décrite dans la page de chaque interface.

## Données converties par une équation

Lorsqu'une équation d'entrée ou de sortie est associée à une donnée de type élémentaire (codes 8 à 19), la valeur physique de la donnée est un réel `double`. Le type est alors signalé par le code du type élémentaire augmenté de 65 280 (valeur hexadécimale `FF00`), et le libellé serveur prend la forme `<type>->double`, par exemple `ushort->double` (code 65 292).

Les tableaux, les chaînes et les structures ne sont pas convertis.

## Codes dans les fichiers XML d'autodécouverte et d'autoconfiguration

Dans le résultat d'une autodécouverte, chaque donnée est décrite par un nœud `IO` dont les attributs suivants portent des codes numériques :

| Attribut | Contenu |
| --- | --- |
| `Type` | Code du type de la donnée (tableaux ci-dessus). |
| `IOType` | Sens de la donnée : 0 entrée, 1 sortie, 2 entrée/sortie. |
| `Format` | Tableaux, chaînes et structures uniquement : code du type élémentaire des éléments. |
| `Elements` | Tableaux, chaînes et structures uniquement : nombre maximal d'éléments. |

Lors d'une autoconfiguration, si l'attribut `Format` est absent pour un tableau, une chaîne ou une structure, la donnée est créée comme chaîne (`DEVIO_DATA_STRING`) de 128 éléments au format `DEVIO_DATA_USHORT`. Renseignez toujours `Elements` avec `Format`.
