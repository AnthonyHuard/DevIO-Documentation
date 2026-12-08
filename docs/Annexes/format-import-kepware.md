---
module: Format d'import Kepware
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise du document Word 17.5 « Format d'import Kepware », vérifiée sur le code
    version: '17.5'
---

# Format d'import Kepware

## Introduction

Le fichier d'import Kepware est l'export CSV de la liste des variables (tags) d'un équipement configuré dans Kepware. DevI/O en tire les blocs et les données d'un équipement, pendant que le serveur DevI/O fonctionne.

**Qui le lit, et quand :** le fichier est lu par le module d'import de DevI/O Configuration XML lorsque l'import d'un équipement est demandé avec l'un des outils d'import suivants :

| Outil (`Tool`) | Adresses traitées |
|---|---|
| `KEP_S7` | Adresses d'automate Siemens S7. Les données sont regroupées en blocs par zone mémoire (voir « Regroupement en blocs (KEP_S7) »). |
| `KEP_FOCAS` | Adresses FOCAS. Les blocs sont déduits des noms de variables (voir « Blocs et adresses (KEP_FOCAS) »). |

Dans une demande d'import XML, l'outil et le fichier sont indiqués par l'élément `<Import>` :

```xml
<Import Tool="KEP_S7" PathFile="C:\Import\automate.csv"/>
```

La valeur de `Tool` doit être écrite exactement ainsi (majuscules et minuscules comprises) : une valeur inconnue fait échouer l'import avec le statut 11 (`DEVIO_BAD_PARAMETERS`). L'équipement est créé dans le projet s'il n'existe pas encore, puis les objets décrits dans le fichier lui sont ajoutés.

## Structure du fichier

### Règles générales

-   **En-tête obligatoire** : la première ligne contient les 17 noms de colonnes ci-dessous, écrits exactement ainsi (majuscules, minuscules et espaces compris) et sans guillemets. Le premier nom commence au tout début de la ligne ; une marque d'ordre UTF-8 (BOM) en tête de fichier est acceptée.
-   **Ordre libre** : les colonnes peuvent être placées dans n'importe quel ordre, mais toutes doivent être présentes, et aucune autre colonne n'est admise.
-   **Séparateur** : le séparateur est déduit de l'en-tête. C'est la chaîne placée entre les deux premiers noms de colonnes ; elle doit être la même entre toutes les colonnes. L'export Kepware utilise la virgule `,`.
-   **Lignes de données** : chaque ligne suivante décrit une variable et doit comporter exactement 17 valeurs. Une valeur peut être placée entre guillemets ; elle peut alors contenir le séparateur.
-   **Fin de fichier** : terminez la dernière ligne par un saut de ligne. Une dernière ligne qui n'en a pas n'est pas importée.

**Attention** : la dernière valeur d'une ligne ne doit pas être placée entre guillemets ; l'import ne parvient pas à lire une telle ligne.

### Colonnes

| Colonne | Obligatoire | Valeurs | Description |
|---|---|---|---|
| `Tag Name` | Oui | Texte | Nom de la variable. Il peut contenir plusieurs segments séparés par des points : le nom de la donnée DevI/O est le segment situé après le dernier point. Par exemple, `Alarms.Alarm0001` et `Alarms.Alarms2.Alarm0001` donnent tous deux la donnée `Alarm0001`. Avec `KEP_FOCAS`, la partie située avant le dernier point donne le bloc. |
| `Address` | Oui | Adresse Kepware | Adresse de la variable (voir « Adressage S7 » et « Blocs et adresses (KEP_FOCAS) »). |
| `Data Type` | Oui | Voir « Types de données » | Type de la variable. |
| `Respect Data Type` | Oui | — | Non utilisé. |
| `Client Access` | Oui | `RO`, `R/W`, autre | `RO` : lecture seule. `R/W` : lecture et écriture. Toute autre valeur : écriture seule. |
| `Scan Rate` | Oui | Entier, en millisecondes | Période de lecture du bloc. La période d'un bloc est celle de la première variable qui le compose. |
| `Scaling` | Oui | — | Non utilisé. |
| `Raw Low` | Oui | — | Non utilisé. |
| `Raw High` | Oui | — | Non utilisé. |
| `Scaled Low` | Oui | — | Non utilisé. |
| `Scaled High` | Oui | — | Non utilisé. |
| `Scaled Data Type` | Oui | — | Non utilisé. |
| `Clamp Low` | Oui | — | Non utilisé. |
| `Clamp High` | Oui | — | Non utilisé. |
| `Eng Units` | Oui | — | Non utilisé. |
| `Description` | Oui | Texte | Utilisé comme libellé de la donnée si l'interface d'échanges a l'argument `-DESC` et que la valeur n'est pas vide. Sinon, le libellé est le nom de la donnée. |
| `Negate Value` | Oui | — | Non utilisé. |

« Oui » signifie que la colonne doit figurer dans l'en-tête ; la valeur d'une colonne non utilisée peut rester vide.

### Types de données

Les valeurs de `Data Type` sont reconnues sans tenir compte des majuscules et minuscules. Une valeur absente du tableau n'est pas reconnue.

| `Data Type` | `KEP_S7` | `KEP_FOCAS` |
|---|---|---|
| `Boolean` | BOOL | BOOL |
| `Byte` | BYTE | BYTE |
| `Short` | SHORT | SHORT |
| `UShort` | USHORT | USHORT |
| `UInt` | UINT | UINT |
| `Float` | FLOAT | FLOAT |
| `Double` | DOUBLE | DOUBLE |
| `Int` | SHORT | INT |
| `Word` | USHORT | Non reconnu |
| `DInt`, `Long` | INT | `Long` : LONG ; `DInt` : non reconnu |
| `DWord` | UINT | Non reconnu |
| `ULong` | UINT | ULONG |
| `Real` | FLOAT | Non reconnu |
| `String`, `Date` | STRING | Non reconnu |
| `<type> Array` (par exemple `Float Array`) | ARRAY OF `<type>` | Non reconnu |

Avec `KEP_S7`, les éléments d'une chaîne (STRING) sont de type USHORT. Les formats de données sont décrits dans [Formats de données](formats-donnees.md).

### Adressage S7

Avec `KEP_S7`, l'adresse de chaque variable est analysée selon les règles ci-dessous, appliquées dans cet ordre. Une variable dont l'adresse ne répond à aucune règle est ignorée.

Notations :

-   `z` : numéro du DB ;
-   `x` : offset (en octets) ;
-   `y` : position du bit dans l'octet (0 à 7) pour un booléen, longueur de la chaîne pour une chaîne ;
-   `n` : nombre d'éléments du tableau ;
-   `[Séparateur]` : un des caractères `.` `,` `;` `:` `_` ;
-   `[Non-chiffre]` : un ou plusieurs caractères qui ne sont pas des chiffres (par exemple `.DBX`, `,D`, `.REAL`).

Les mots-clés (`DB`, `STRING`, `DT`, `TOD`, `DATE`, `TIME`, `S5TIME`) et les zones `A`, `E`, `M`, `Z`, `T` s'écrivent en majuscules.

**Remarque** : le document d'origine citait aussi le tiret `-` comme séparateur ; il n'est pas reconnu.

| Ordre | Type de variable | Formes d'adresse | Traitement |
|---|---|---|---|
| 1 | DT, TOD, S5TIME, DATE, TIME | `DBz[Séparateur]<mot-clé>x`, `A`, `E` ou `M` suivi de `[Séparateur]<mot-clé>x` | Donnée chaîne de longueur fixe : 25 pour DT, 12 pour TOD, 10 pour DATE, 17 pour TIME, 14 pour S5TIME. Le paramètre `-DT`, `-TOD`, `-DATE`, `-TIME` ou `-S5TIME` est ajouté à la donnée. |
| 2 | Chaîne (String) | `DBz[Séparateur]STRINGx[Séparateur]y`, `A`, `E` ou `M` suivi de `[Séparateur]STRINGx[Séparateur]y` | Chaîne de longueur `y`. |
| 3 | Tableau (Array) | `DBz[Non-chiffre]x[n]`, `A`, `E` ou `M` suivi de `[Non-chiffre]x[n]` | Tableau de `n` éléments. |
| 4 | Zones A, E, M | `A`, `E` ou `M` suivi éventuellement de `[Non-chiffre]`, puis `x`, puis éventuellement `[Séparateur]y` | Donnée à l'offset `x` ; pour un booléen, bit `y`. |
| 5 | DB | `DBz[Non-chiffre]x`, suivi éventuellement de `[Séparateur]y` | Donnée à l'offset `x` du DB ; pour un booléen, bit `y`. |
| 6 | Compteur, temporisation | `Zx`, `Tx`, `Z[Séparateur]x`, `T[Séparateur]x` | Donnée à l'offset `x` de la zone `Z` ou `T`. |

**Remarque** : pour une variable `String` d'adresse `Tx`, le document d'origine indiquait une conversion S5TIME ; le traitement appliqué par l'import est celui d'une chaîne ordinaire [à confirmer].

Une variable `String` dont l'adresse ne précise pas la longueur (par exemple `DBz.DBBx`) reçoit pour longueur l'écart avec l'offset de la variable suivante de la même zone, diminué de 2 ; pour la dernière variable de la zone, la longueur est 10.

#### Exemples d'adresses Kepware

| Type Kepware | Adresse Kepware | Type DevI/O | Adresse SIMATIC [à confirmer] |
|---|---|---|---|
| Boolean | `DBz.DBXx.y`, `DBz.DBx.y`, `DBz,Xx.y`, `DBz.Bx.y`, `DBz.Bx,y` | BOOL | `DBz.DBXx.y`, `DBz.DBx.y` |
| Float | `DBz.REALx`, `DBz,Dx` | FLOAT | `DBz.DBDx` |
| Float Array | `DBz.REALx[n]`, `DBz,Dx[n]` | ARRAY OF FLOAT | — |
| DWord | `DBz.DWORDx` | UINT | — |
| DWord Array | `DBz.DWORDx[n]` | ARRAY OF UINT | — |
| Long | `DBz.DIx` | INT | — |
| String (TIME) | `DBz.TIMEx` | STRING | — |
| String (TOD) | `DBz.TODx` | STRING | — |
| String (DATE) | `DBz.DATEx` | STRING | — |
| String (S5TIME) | `DBz.S5TIMEx` | STRING | — |
| String (DT) | `DBz.DTx` | STRING | — |
| String | `DBz.STRINGx.y` | STRING | `DBz.DBBx` |
| Word | `DBz.DBWx`, `DBz,Wx` | USHORT | `DBz.DBWx` |
| Word Array | `DBz.DBWx[n]`, `DBz,Wx[n]` | ARRAY OF USHORT | — |
| Short | `DBz.Ix` | SHORT | — |
| Short Array | `DBz.Ix[n]` | ARRAY OF SHORT | — |
| Byte | `DBz.DBBx`, `DBz,Bx` | BYTE | — |
| Byte Array | `DBz.DBBx[n]`, `DBz,Bx[n]` | ARRAY OF BYTE | — |
| Boolean | `Mx.y` | BOOL | `Mx.y` |
| Short | `MWx` | SHORT | `MWx` |
| DWord | `MDx` | UINT | `MDx` |
| Byte | `MBx` | BYTE | `MBx` |
| Boolean | `Ex.y` | BOOL | `Ex.y` |
| Short | `EDx` [à confirmer] | SHORT | `EWx` |
| DWord | `EWx` [à confirmer] | UINT | `EDx` |
| Byte | `EBx` | BYTE | `EBx` |
| Boolean | `Ax.y` | BOOL | `Ax.y` |
| Short | `ADx` [à confirmer] | SHORT | `AWx` |
| DWord | `AWx` [à confirmer] | UINT | `ADx` |
| Byte | `ABx` | BYTE | `ABx` |
| Word | `Zx` | USHORT | `Zx` |
| String (S5TIME) | `Tx` | STRING | `Tx` |

Le type DevI/O dépend de la colonne `Data Type` et non de l'adresse.

### Regroupement en blocs (KEP_S7)

Avec `KEP_S7`, les adresses Kepware ne sont pas reprises telles quelles : l'import regroupe les variables par zone (`DBz`, `A`, `E`, `M`, `Z`, `T`), les trie par offset et les répartit en blocs.

-   **Nom et adresse du bloc** : `<zone>/<offset du premier octet>`, par exemple `DB10/0`.
-   **Adresse de la donnée** : offset relatif au début du bloc, entre crochets : `[4]`, ou `[4/3]` pour le bit 3 d'un booléen. Pour une chaîne, l'offset est augmenté de 2 (en-tête de la chaîne S7), sauf pour les types DT, TOD, DATE, TIME et S5TIME.
-   **Taille d'un bloc** : un nouveau bloc commence lorsqu'une variable dépasserait la taille maximale d'une requête. Cette taille vaut 240 octets par défaut ; l'argument `-PDU <taille>` de l'interface d'échanges la modifie. Si la taille est un multiple de 120, 18 octets sont retranchés.
-   **Sens et paramètres du bloc** : le bloc prend le sens de sa première variable ; il passe en lecture et écriture dès qu'une de ses variables est `R/W`. Un bloc en lecture et écriture reçoit le paramètre `-SINGLEWRITE`.

### Blocs et adresses (KEP_FOCAS)

Avec `KEP_FOCAS` :

-   le bloc d'une variable est la partie de `Tag Name` située avant le dernier point ; une variable sans point est créée sans bloc ;
-   une adresse de la forme `STATINFO_<suite>` ou `PRG_<suite>` (majuscules ou minuscules) place la variable dans le bloc `STATINFO` ou `PRG` ; l'adresse de la donnée devient `<suite>`, en majuscules ;
-   une adresse `TOFS:<a>:<b>` devient `TOFS<a>/<b>` ; une adresse `ZOFS:<a>` ou `ZOFS:<a>:<b>` devient `ZOFS<a>` ou `ZOFS<a>/<b>` ;
-   les autres adresses sont reprises telles quelles ;
-   le bloc prend le sens de sa première variable et passe en lecture et écriture dès qu'une de ses variables est `R/W` ; un bloc en lecture et écriture reçoit le paramètre `-SINGLEWRITE`.

### Arguments de l'interface d'échanges

Ces arguments sont lus dans les arguments de l'interface d'échanges de l'équipement importé.

| Argument | Effet sur l'import |
|---|---|
| `-DESC` | Utilise la colonne `Description` comme libellé des données, au lieu de leur nom. |
| `-PDU <taille>` | `KEP_S7` uniquement : taille maximale d'un bloc, en octets (240 par défaut). |

## Exemple

Export de trois variables d'un automate S7, importé avec l'outil `KEP_S7` :

```text
Tag Name,Address,Data Type,Respect Data Type,Client Access,Scan Rate,Scaling,Raw Low,Raw High,Scaled Low,Scaled High,Scaled Data Type,Clamp Low,Clamp High,Eng Units,Description,Negate Value
Alarms.Alarm0001,DB10.DBX0.0,Boolean,1,R/W,100,,,,,,,,,,Alarme 1,
Mesures.Debit,DB10.REAL4,Float,1,RO,100,,,,,,,,,,Débit,
Mesures.Compteur,DB10.DBW8,Word,1,RO,100,,,,,,,,,,Compteur,
```

Résultat : un bloc `DB10/0` en lecture et écriture (paramètre `-SINGLEWRITE`, période 100 ms) contenant les données `Alarm0001` (BOOL, adresse `[0/0]`), `Debit` (FLOAT, adresse `[4]`) et `Compteur` (USHORT, adresse `[8]`).

## Erreurs et contrôles

L'import s'arrête à la première erreur. Aucun bloc ni donnée n'est alors créé, et le statut d'erreur est retourné comme résultat de l'import de l'équipement. Un message est écrit dans les traces lorsque la journalisation est active.

| Situation | Message | Statut |
|---|---|---|
| En-tête invalide : colonne absente, colonne inconnue, séparateurs différents, guillemets ou texte avant la première colonne | `Error in reading header : <ligne>` | 11 (`DEVIO_BAD_PARAMETERS`) |
| Ligne qui ne comporte pas exactement 17 valeurs | `Error in reading file line : <ligne>` | 12 (`DEVIO_BAD_OBJECT`) |
| Fichier introuvable, illisible ou vide | `Unable to open <fichier>` | 28 (`DEVIO_ERROR_OPEN`) |
| Outil d'import inconnu (attribut `Tool`) | — | 11 (`DEVIO_BAD_PARAMETERS`) |

Les variables dont l'adresse n'est pas reconnue (`KEP_S7`) sont ignorées sans message. La signification des statuts est donnée dans [Statuts](statuts.md).

## Voir aussi

-   [Format d'import générique](format-import-generique.md) : format d'import CSV propre à DevI/O.
-   [Formats de données](formats-donnees.md) : types de données gérés par DevI/O.
-   [Paramètres communs des interfaces d'échanges](../Configuration/IE/parametres-communs.md) : saisie des arguments d'une interface d'échanges.
