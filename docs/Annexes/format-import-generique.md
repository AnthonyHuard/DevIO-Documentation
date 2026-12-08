---
module: Format d'import générique
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise du document Word 17.5 « Format d'import générique », vérifiée sur le code
    version: '17.5'
---

# Format d'import générique

## Introduction

Le fichier d'import générique est un fichier texte de type CSV qui décrit les blocs, les données et les historiques d'un équipement. Il permet de configurer un équipement pendant que le serveur DevI/O fonctionne, sans saisie dans DevI/O Studio.

**Qui le lit, et quand :** le fichier est lu par le module d'import de DevI/O Configuration XML lorsque l'import d'un équipement est demandé avec l'outil d'import `CSVImport` ou `S7`. Dans une demande d'import XML, l'outil et le fichier sont indiqués par l'élément `<Import>` :

```xml
<Import Tool="CSVImport" PathFile="C:\Import\equipement.csv"/>
```

-   `Tool` : outil d'import. Les valeurs `CSVImport` et `S7` utilisent toutes deux le format décrit dans cette page. La valeur doit être écrite exactement ainsi (majuscules et minuscules comprises) : une valeur inconnue fait échouer l'import avec le statut 11 (`DEVIO_BAD_PARAMETERS`).
-   `PathFile` : chemin complet du fichier d'import.

L'équipement est créé dans le projet s'il n'existe pas encore, puis les objets décrits dans le fichier lui sont ajoutés.

**Interfaces d'échanges concernées :** le format ne dépend pas de l'interface d'échanges de l'équipement. Dans DevI/O Configuration XML, l'outil `CSVImport` est proposé par défaut pour les équipements des interfaces `DevIOIEFocas.exe`, `DevIOIEEDU.exe`, `DevIOIEQowisio.exe` et `DevIOIEParisHabitat.exe`, et l'outil `S7` pour ceux de l'interface `DevIOIES7.exe`. Certains arguments de l'interface d'échanges modifient le résultat de l'import (voir « Arguments de l'interface d'échanges »).

## Structure du fichier

### Règles générales

-   **En-tête obligatoire** : la première ligne du fichier contient les noms des colonnes, écrits exactement comme dans le tableau ci-dessous (majuscules et minuscules comprises). Le premier nom commence au tout début de la ligne ; une marque d'ordre UTF-8 (BOM) en tête de fichier est acceptée.
-   **Ordre libre** : les colonnes peuvent être placées dans n'importe quel ordre. Les colonnes facultatives peuvent être omises. Aucune autre colonne n'est admise.
-   **Séparateur** : le séparateur est déduit de l'en-tête. C'est la chaîne placée entre les deux premiers noms de colonnes ; elle doit être la même entre toutes les colonnes de l'en-tête. Le point-virgule `;` est le séparateur usuel.
-   **Lignes de données** : chaque ligne suivante décrit une donnée. Les valeurs sont découpées sur le séparateur, sans gestion des guillemets : une valeur ne doit donc pas contenir le séparateur. Une ligne qui comporte moins de valeurs que de colonnes est complétée par des valeurs vides ; une ligne qui en comporte plus est rejetée.
-   **Regroupement en blocs** : les lignes qui portent le même `BlocName` forment un bloc. Elles doivent toutes porter le même `BlocAddress` et le même `BlocAccess`, sinon la ligne est rejetée. Les paramètres (`BlocParameters`) et la période (`Periodicity`) du bloc sont lus sur la première ligne du bloc.

### Colonnes

| Colonne | Obligatoire | Valeurs | Description |
|---|---|---|---|
| `BlocName` | Oui | Texte, vide, `Logical` ou `Analog` | Nom (mnémonique) du bloc de la donnée. Vide : la donnée est créée sans bloc. `Logical` : la ligne crée une variable logique. `Analog` : la ligne crée une variable analogique. Voir « Blocs particuliers ». |
| `BlocAddress` | Oui | Texte | Adresse du bloc. |
| `BlocAccess` | Oui | `R`, `RW`, autre | Sens du bloc : `R` lecture seule, `RW` lecture et écriture. Toute autre valeur (par exemple `W`) donne un bloc en écriture seule. |
| `BlocParameters` | Non | Texte | Paramètres du bloc. Vide (ou colonne absente) : un bloc `RW` reçoit le paramètre `-SINGLEWRITE`, sauf si l'interface d'échanges a l'argument `-ALLWRITE`. Si les paramètres contiennent le mot `-ALARMS`, les données de format `bool` du bloc sont créées avec l'indicateur d'alarme. |
| `Name` | Oui | Texte | Nom (mnémonique) de la donnée. |
| `Address` | Oui | Texte | Adresse de la donnée. Pour le format `time`, voir « Adresse d'une donnée de format time ». |
| `Format` | Oui | Voir « Valeurs de Format et Element » | Format de la donnée. |
| `Element` | Oui | Voir « Valeurs de Format et Element » | Format des éléments d'une donnée `string` ou `array`. La colonne doit figurer dans l'en-tête ; la valeur peut rester vide pour les autres formats. Les valeurs `string` et `array` ne sont pas admises dans cette colonne. |
| `Size` | Oui | Entier | Nombre d'éléments d'une donnée `string` ou `array`. La taille maximale de la donnée vaut `Size` multiplié par la taille d'un élément. La colonne doit figurer dans l'en-tête. |
| `Access` | Oui | `R`, `RW`, autre | Sens de la donnée : `R` lecture seule, `RW` lecture et écriture, toute autre valeur écriture seule. |
| `Parameters` | Oui | Texte | Paramètres de la donnée, selon l'interface d'échanges. Pour les blocs `Logical` et `Analog`, équation de la variable. La colonne doit figurer dans l'en-tête ; la valeur peut rester vide. |
| `Description` | Non | Texte | Libellé de la donnée. Vide : le nom de la donnée est utilisé. |
| `Historical` | Non | `1` ou autre | `1` : la donnée est historisée (voir « Historiques »). Toute autre valeur, `0` par exemple : la donnée n'est pas historisée. Si la colonne est absente, aucun historique n'est créé. |
| `HistoParam` | Non | Texte | Paramètres de l'historique. |
| `HistoPeriod` | Non | Entier, en millisecondes | Période de lecture de l'historique. Vide : 0. |
| `Periodicity` | Non | Entier, en millisecondes | Période de lecture du bloc. Colonne absente : 1000 ms. Valeur vide : 0. |
| `Unit` | Non | Texte | Unité de la donnée. |
| `Label0` | Non | Texte | Libellé de l'état bas (0) de la donnée. |
| `Label1` | Non | Texte | Libellé de l'état haut (1) de la donnée. |
| `Always` | Non | `1` ou autre | `1` : la donnée est créée avec le numéro de famille 255 [à confirmer : effet pour l'utilisateur]. |

### Valeurs de Format et Element

Les valeurs sont écrites en minuscules. Une valeur absente de ce tableau n'est pas reconnue.

| Valeur | Format DevI/O | Admis dans `Element` |
|---|---|---|
| `bool` | Booléen | Oui |
| `byte` | Octet (8 bits) | Oui |
| `short` | Entier signé 16 bits | Oui |
| `ushort` | Entier non signé 16 bits | Oui |
| `int` | Entier signé 32 bits | Oui |
| `uint` | Entier non signé 32 bits | Oui |
| `long` | Entier signé 32 bits | Oui |
| `ulong` | Entier non signé 32 bits | Oui |
| `float` | Réel simple précision | Oui |
| `double` | Réel double précision | Oui |
| `string` | Chaîne de caractères | Non |
| `array` | Tableau | Non |
| `time` | Date et heure de l'équipement | Oui |
| `file` | Fichier | Oui |

Les formats de données sont décrits dans [Formats de données](formats-donnees.md).

**Remarque** : l'exemple de la fin de cette page utilise `ushort` comme élément des données `string`.

### Adresse d'une donnée de format time

L'adresse d'une donnée `time` énumère les adresses de ses composantes, séparées par des virgules, chacune sous la forme `<code>:<adresse>` :

| Code | Composante |
|---|---|
| `YY` | Année |
| `MO` | Mois |
| `DD` | Jour |
| `HH` | Heure |
| `MI` | Minute |
| `SS` | Seconde |
| `WD` | Numéro du jour dans la semaine |
| `WN` | Numéro de la semaine |

Exemple : `YY:100,MO:101,DD:102,HH:103,MI:104,SS:105`. Les codes non reconnus sont ignorés.

### Blocs particuliers

| `BlocName` | Objets créés |
|---|---|
| Vide | Les données sont créées sans bloc. Leur période de lecture est celle de la colonne `Periodicity` de la première ligne sans bloc. Si elles sont historisées, elles sont rattachées à l'historique unique `Histo` (voir « Historiques »). |
| `Logical` | Une variable logique par ligne. Son nom est `Name`, son équation est `Parameters`. Les colonnes `Description`, `Unit`, `Label0`, `Label1` et `Always` s'appliquent. |
| `Analog` | Une variable analogique par ligne, construite comme une variable logique. |
| Autre valeur | Un bloc nommé `BlocName`, d'adresse `BlocAddress`, qui contient les données de ses lignes. Les données d'un bloc sont créées avec une période nulle : c'est le bloc qui porte la période. |

### Historiques

Des historiques sont créés si la colonne `Historical` est présente et qu'au moins une ligne porte la valeur `1`.

**Un historique par bloc** (cas par défaut) : pour chaque bloc qui contient au moins une donnée historisée, l'import crée l'historique `<BlocName>_H` (même nom et même adresse) :

-   ses paramètres sont ceux de la colonne `HistoParam` de la dernière ligne du bloc ; si cette valeur est vide, ce sont les paramètres `BlocParameters` du bloc ;
-   sa période est celle de la colonne `HistoPeriod` de la dernière ligne du bloc (0 si la colonne est absente) ;
-   il reçoit un lien par donnée historisée : l'adresse du lien est l'adresse de la donnée, l'adresse de donnée du lien est l'adresse de la donnée suivie de ses paramètres `Parameters` (sauf avec l'argument `-NOHDP`), et le bloc du lien est désigné par la valeur de `BlocName`.

**Historique unique** : avec l'argument `-1HISTO`, toutes les données historisées sont rattachées à un seul historique nommé `Histo`. Sans cet argument, les données historisées créées sans bloc (`BlocName` vide) sont aussi rattachées à `Histo`. Les paramètres et la période de `Histo` sont ceux de la dernière ligne historisée concernée.

**Données dédiées aux historiques** : avec l'argument `-IHDC`, l'import crée en plus un bloc d'entrée de période nulle qui contient une copie, en lecture seule, de chaque donnée historisée, et les liens d'historique désignent ce bloc. Ce bloc se nomme `<BlocName>_BLOC_H` pour un historique par bloc, et `BLOC_HISTO` pour l'historique unique.

### Arguments de l'interface d'échanges

Ces arguments sont lus dans les arguments de l'interface d'échanges de l'équipement importé. Ils sont reconnus dès que la chaîne figure dans les arguments.

| Argument | Effet sur l'import |
|---|---|
| `-1HISTO` | Crée un seul historique (`Histo`) pour toutes les données historisées, au lieu d'un historique par bloc. |
| `-NOHDP` | N'ajoute pas les paramètres de la donnée (`Parameters`) à l'adresse de donnée des liens d'historique. |
| `-ALLWRITE` | Supprime l'ajout automatique du paramètre `-SINGLEWRITE` aux blocs `RW` dont la colonne `BlocParameters` est vide. |
| `-IHDC` | Crée des données dédiées aux historiques dans un bloc distinct (voir « Historiques »). |

## Exemple

Fichier d'import d'un bloc `BlocDB` en lecture et écriture dont toutes les données sont historisées :

```text
BlocName;BlocAddress;BlocAccess;Name;Address;Format;Element;Size;Access;Parameters;Description;Historical;HistoParam;HistoPeriod;Periodicity
BlocDB;BlocDB;RW;Bool_DB;Bool_DB;bool;;;RW;;;1;-ALARMS;1000;
BlocDB;BlocDB;RW;Int_DB;Int_DB;short;;;RW;;;1;-ALARMS;1000;
BlocDB;BlocDB;RW;DInt_DB;DInt_DB;int;;;RW;;;1;-ALARMS;1000;
BlocDB;BlocDB;RW;dword_DB;dword_DB;uint;;;RW;;;1;-ALARMS;1000;
BlocDB;BlocDB;RW;ArrayOfint_DB;ArrayOfint_DB;array;short;3;RW;;;1;-ALARMS;1000;
BlocDB;BlocDB;RW;word_DB;word_DB;ushort;;;RW;;;1;-ALARMS;1000;
BlocDB;BlocDB;RW;Bool_DB_2;Bool_DB_2;bool;;;RW;;;1;-ALARMS;1000;
BlocDB;BlocDB;RW;String_DB;String_DB;string;ushort;4;RW;;;1;-ALARMS;1000;
BlocDB;BlocDB;RW;Char_DB;Char_DB;string;ushort;1;RW;;;1;-ALARMS;1000;
BlocDB;BlocDB;RW;DT_DB;DT_DB;string;ushort;25;RW;;;1;-ALARMS;1000;
```

Résultat de l'import, sans argument particulier sur l'interface d'échanges :

-   le bloc `BlocDB` (lecture et écriture, paramètre `-SINGLEWRITE` car `BlocParameters` est absent, période 0 car la colonne `Periodicity` est présente et vide) et ses dix données ;
-   l'historique `BlocDB_H` (paramètres `-ALARMS`, période 1000 ms) et un lien pour chaque donnée.

## Erreurs et contrôles

L'import s'arrête à la première erreur. Aucun bloc, donnée ni historique n'est alors créé, et le statut d'erreur est retourné comme résultat de l'import de l'équipement. Un message est écrit dans les traces lorsque la journalisation est active.

| Situation | Message | Statut |
|---|---|---|
| En-tête invalide : colonne obligatoire absente, colonne inconnue, séparateurs différents, texte avant la première colonne | `Error in reading header : <ligne>` | 11 (`DEVIO_BAD_PARAMETERS`) |
| Ligne invalide : plus de valeurs que de colonnes, bloc déjà décrit avec une autre adresse ou un autre sens | `Error in reading file line : <ligne>` | 12 (`DEVIO_BAD_OBJECT`) |
| Fichier introuvable, illisible ou vide | `Unable to open <fichier>` | 28 (`DEVIO_ERROR_OPEN`) |
| Outil d'import inconnu (attribut `Tool`) | — | 11 (`DEVIO_BAD_PARAMETERS`) |

La signification des statuts est donnée dans [Statuts](statuts.md).

## Voir aussi

-   [Format d'import Kepware](format-import-kepware.md) : import d'un export de configuration Kepware.
-   [Formats de données](formats-donnees.md) : types de données gérés par DevI/O.
-   [Paramètres communs des interfaces d'échanges](../Configuration/IE/parametres-communs.md) : saisie des arguments d'une interface d'échanges.
