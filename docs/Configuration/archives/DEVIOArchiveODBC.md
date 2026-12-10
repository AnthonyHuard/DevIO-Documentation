---
module: DevIOArchivesODBC
version: '1.0'
executable: DevioArchivesODBC.dll
kit: setup_DevIO
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; paramètres et comportement vérifiés sur DevI/O 17.5
    version: '1.0'
---

# DevIOArchivesODBC

## Introduction

**DevIOArchivesODBC** est le module d'archivage ODBC de DevI/O. Il enregistre dans une base de données relationnelle accessible par ODBC (SQL Server, PostgreSQL, Oracle…) :

-   les valeurs relues dans les **historiques des équipements** ;
-   les valeurs temps réel des données cochées **Archives** ;
-   la **dernière valeur** des données cochées **Dernière valeur**, tenue à jour dans une table dédiée.

Les requêtes SQL, les noms de tables et le format des dates sont entièrement paramétrables.

**Prérequis :**

-   Le composant **Archivage ODBC** du kit `setup_DevIO` (ou le kit `setup_ModuleArchivesODBC`) : il installe `DevioArchivesODBC.dll` et le modèle `Model_DevioArchivesODBC.INI` dans le dossier Bin de DevI/O.
-   Un **pilote ODBC 64 bits** pour la base cible et une **source de données (DSN)** déclarée dans **Sources de données ODBC (64 bits)**, visible du compte qui exécute le serveur DevI/O.
-   Les tables de destination, créées au préalable dans la base.

### Principe de fonctionnement

**Chargement** : au démarrage, le serveur DevI/O charge les modules d'archivage du dossier Bin (voir « Modules d'archivage chargés »). DevIOArchivesODBC lit alors son fichier `DevioArchivesODBC.INI` : **sans ce fichier, le module ne s'active pas**. Il se connecte ensuite à la source de données ODBC.

**Trois flux** alimentent le module, chacun vers sa table :

| Flux | Données concernées | Table | Opération |
|---|---|---|---|
| Historiques | Valeurs relues dans les historiques des équipements ; connexions et déconnexions d'équipements ; données d'historique inconnues de la configuration | `HISTO_TABLE` (ou `HISTO_TABLE_<n>` selon le type d'enregistrement) | Insertion |
| Archives temps réel | Données cochées **Archives**, à chaque changement de valeur ou d'état | `REAL_TIME_TABLE` | Insertion |
| Dernières valeurs | Données cochées **Dernière valeur**, à chaque changement | `RT_LIVE_TABLE` | Mise à jour de la ligne de la donnée ; insertion si elle n'existe pas encore |

Les valeurs d'historique écartées par le sous-échantillonnage vont dans `HISTO_TABLE_REJECTED`.

**Écriture** : les enregistrements sont placés dans une file en mémoire, regroupés par table, et écrits par une tâche dédiée toutes les 45 millisecondes environ. Si la base ne répond pas, le module se reconnecte automatiquement (voir « Base indisponible »).

## Configuration

### 1. Source de données ODBC

1.  Installer le pilote ODBC 64 bits de la base.
2.  Lancer **Sources de données ODBC (64 bits)**, onglet **DSN système**, puis **Ajouter**.
3.  Choisir le pilote, renseigner le nom de la source (DSN), le serveur et la base, puis tester la connexion.

Un **DSN système** est visible de tous les comptes, dont celui du service DevI/O. Un DSN utilisateur n'est visible que du compte qui l'a créé : il ne convient que si le serveur DevI/O s'exécute sous ce compte.

**Remarque** : le module se connecte uniquement par nom de DSN, avec l'utilisateur et le mot de passe du fichier de configuration. Une chaîne de connexion complète n'est pas acceptée dans `BASE`.

### 2. Tables

Le script `Create_Table_histo.sql`, installé dans le dossier `Data` de DevI/O avec le composant **Archivage ODBC**, crée pour SQL Server les tables `T_HISTO`, `T_RTHISTO` et `T_RTLIVE`, de structure identique. Exemples de création des trois tables selon la base :

=== "SQL Server"

    ```sql
    -- Création de la table des Historiques
    CREATE TABLE T_HISTO (
        ulID BIGINT IDENTITY(1,1) NOT NULL,
        szDate DATETIME,
        usMseconds INT,
        szType VARCHAR(60),
        szName VARCHAR(122),
        ulHandle INT,
        szState VARCHAR(60),
        szValue VARCHAR(255),
        usState INT,
        usTypeRecord INT,
        szDateRecord DATETIME DEFAULT(GETDATE()),
        PRIMARY KEY (ulID)
    );

    -- Création de la table des Archivages temps réels (et statuts)
    CREATE TABLE T_RTHISTO (
        ulID BIGINT IDENTITY(1,1) NOT NULL,
        szDate DATETIME,
        usMseconds INT,
        szType VARCHAR(60),
        szName VARCHAR(122),
        ulHandle INT,
        szState VARCHAR(60),
        szValue VARCHAR(255),
        usState INT,
        usTypeRecord INT,
        szDateRecord DATETIME DEFAULT(GETDATE()),
        PRIMARY KEY (ulID)
    );

    -- Création de la table des dernières valeurs des temps réels (et statuts)
    CREATE TABLE T_RTLIVE (
        ulID BIGINT IDENTITY(1,1) NOT NULL,
        szDate DATETIME,
        usMseconds INT,
        szType VARCHAR(60),
        szName VARCHAR(122),
        ulHandle INT,
        szState VARCHAR(60),
        szValue VARCHAR(255),
        usState INT,
        usTypeRecord INT,
        szDateRecord DATETIME DEFAULT(GETDATE()),
        PRIMARY KEY (ulID)
    );
    ```

=== "PostgreSQL"

    ```sql
    -- Création de la table des Historiques
    CREATE TABLE T_HISTO (
        ulID BIGSERIAL PRIMARY KEY,
        szDate TIMESTAMP,
        usMseconds INT,
        szType VARCHAR(60),
        szName VARCHAR(122),
        ulHandle INT,
        szState VARCHAR(60),
        szValue VARCHAR(255),
        usState INT,
        usTypeRecord INT,
        szDateRecord TIMESTAMP DEFAULT CURRENT_TIMESTAMP
    );

    -- Création de la table des Archivages temps réels (et statuts)
    CREATE TABLE T_RTHISTO (
        ulID BIGSERIAL PRIMARY KEY,
        szDate TIMESTAMP,
        usMseconds INT,
        szType VARCHAR(60),
        szName VARCHAR(122),
        ulHandle INT,
        szState VARCHAR(60),
        szValue VARCHAR(255),
        usState INT,
        usTypeRecord INT,
        szDateRecord TIMESTAMP DEFAULT CURRENT_TIMESTAMP
    );

    -- Création de la table des dernières valeurs des temps réels (et statuts)
    CREATE TABLE T_RTLIVE (
        ulID BIGSERIAL PRIMARY KEY,
        szDate TIMESTAMP,
        usMseconds INT,
        szType VARCHAR(60),
        szName VARCHAR(122),
        ulHandle INT,
        szState VARCHAR(60),
        szValue VARCHAR(255),
        usState INT,
        usTypeRecord INT,
        szDateRecord TIMESTAMP DEFAULT CURRENT_TIMESTAMP
    );
    ```

=== "Oracle"

    ```sql
    -- Création de la table des Historiques
    CREATE TABLE T_HISTO (
        ulID NUMBER GENERATED BY DEFAULT AS IDENTITY PRIMARY KEY,
        szDate TIMESTAMP,
        usMseconds NUMBER,
        szType VARCHAR2(60),
        szName VARCHAR2(122),
        ulHandle NUMBER,
        szState VARCHAR2(60),
        szValue VARCHAR2(255),
        usState NUMBER,
        usTypeRecord NUMBER,
        szDateRecord TIMESTAMP DEFAULT CURRENT_TIMESTAMP
    );

    -- Création de la table des Archivages temps réels (et statuts)
    CREATE TABLE T_RTHISTO (
        ulID NUMBER GENERATED BY DEFAULT AS IDENTITY PRIMARY KEY,
        szDate TIMESTAMP,
        usMseconds NUMBER,
        szType VARCHAR2(60),
        szName VARCHAR2(122),
        ulHandle NUMBER,
        szState VARCHAR2(60),
        szValue VARCHAR2(255),
        usState NUMBER,
        usTypeRecord NUMBER,
        szDateRecord TIMESTAMP DEFAULT CURRENT_TIMESTAMP
    );

    -- Création de la table des dernières valeurs des temps réels (et statuts)
    CREATE TABLE T_RTLIVE (
        ulID NUMBER GENERATED BY DEFAULT AS IDENTITY PRIMARY KEY,
        szDate TIMESTAMP,
        usMseconds NUMBER,
        szType VARCHAR2(60),
        szName VARCHAR2(122),
        ulHandle NUMBER,
        szState VARCHAR2(60),
        szValue VARCHAR2(255),
        usState NUMBER,
        usTypeRecord NUMBER,
        szDateRecord TIMESTAMP DEFAULT CURRENT_TIMESTAMP
    );
    ```

| Colonne | Contenu (requêtes par défaut) |
|---|---|
| `ulID` | Numéro automatique |
| `szDate`, `usMseconds` | Horodatage de la valeur et millisecondes |
| `szType` | Type de la donnée (`bool`, `float`, `double`…) |
| `szName` | Nom de la donnée : `<équipement>.<donnée>` |
| `ulHandle` | Handle DevI/O de la donnée |
| `szState`, `usState` | État en texte (`OK`, `ERROR`…) et code d'état |
| `szValue` | Valeur en texte |
| `usTypeRecord` | Type d'enregistrement (voir « Types d'enregistrement ») |
| `szDateRecord` | Date d'insertion (valeur par défaut de la base) |

-   Les exemples PostgreSQL et Oracle ne sont pas livrés : les adapter à la version de la base.
-   Créer aussi les tables citées dans la configuration et absentes du script (par exemple une table des valeurs rejetées, ou une table par type d'enregistrement).
-   Le nom long d'une donnée peut dépasser 122 caractères et la valeur 255 caractères : agrandir `szName` et `szValue` si nécessaire, sinon l'insertion échoue.

### 3. Fichier DevioArchivesODBC.INI

Copier `Model_DevioArchivesODBC.INI` en `DevioArchivesODBC.INI`, dans le dossier Bin de DevI/O, puis l'adapter.

**Syntaxe :**

-   Une clé par ligne : `CLE:valeur`. La valeur est tout le reste de la ligne, espaces compris.
-   Les noms de clés respectent la casse. Une clé inconnue est ignorée sans message.
-   Une ligne qui commence par `;` (en première colonne) est un commentaire.
-   Si une clé apparaît plusieurs fois, la dernière occurrence l'emporte.
-   **Terminer le fichier par un saut de ligne** : sinon la dernière ligne est ignorée.

**Attention** : dans le modèle livré, la ligne `HISTO_TABLE:T_HISTO_REJECTED` est lue comme une seconde `HISTO_TABLE` et remplace `T_HISTO`. La clé correcte pour les valeurs rejetées est `HISTO_TABLE_REJECTED`. Corriger cette ligne.

**Configuration recommandée** (tables du script livré) :

```ini
BASE:DEVHISTO
USER:devio
PWD:motdepasse
HISTO_TABLE:T_HISTO
HISTO_TABLE_REJECTED:exclude
REAL_TIME_TABLE:T_RTHISTO
RT_LIVE_TABLE:T_RTLIVE
DATE_FORMAT:%3$02u/%2$02u/%1$04u %4$02u:%5$02u:%6$02u
INSERT_REQUEST:insert into %1% (szDate,usMseconds,szType,szName,ulHandle,szState,szValue,usState,usTypeRecord) values('%2%',%18%,'%3%','%4%%5%%6%',%7%,'%8%','%10%',%9%,%11%)
UPDATE_REQUEST:update %1% set szDate='%2%',usMseconds=%18%,szType='%3%',ulHandle=%7%,szState='%8%',szValue='%10%',usState=%9% where szName='%4%%5%%6%' and usTypeRecord=%11%
MULTI_MODE:1
MULTI_BATCH_SIZE:100
```

**Attention** : renseigner `HISTO_TABLE_REJECTED`, `REAL_TIME_TABLE` et `RT_LIVE_TABLE` (une table ou `exclude`) dès que le flux correspondant peut se produire. Une table non renseignée produit des requêtes sur une table vide, donc des erreurs SQL répétées. `RT_LIVE_TABLE` n'accepte pas `exclude` : ne pas cocher **Dernière valeur** si cette table n'existe pas.

#### Connexion

| Clé | Description | Valeur par défaut |
|---|---|---|
| `BASE` | Nom de la source de données ODBC (DSN), 32 caractères au plus | `BaseArchives` |
| `USER` | Utilisateur de la base | vide |
| `PWD` | Mot de passe, en clair ou chiffré avec l'outil **DevIOPasswordEncryption** (un mot de passe chiffré est reconnu automatiquement) | vide |

#### Tables

| Clé | Description | Valeur par défaut |
|---|---|---|
| `HISTO_TABLE` | Table des valeurs d'historique. **Obligatoire** : sans elle, le module ne s'active pas. | aucune |
| `HISTO_TABLE_<n>` | Table des valeurs d'historique de type d'enregistrement `<n>` (0 à 6), à la place de `HISTO_TABLE`. `exclude` : ces valeurs ne sont pas archivées. | — |
| `HISTO_TABLE_REJECTED` | Table des valeurs d'historique écartées par le sous-échantillonnage. `exclude` : non archivées. | vide |
| `REAL_TIME_TABLE` | Table des archives temps réel (données cochées **Archives**). `exclude` : non archivées. | vide |
| `REAL_TIME_TABLE_<n>` | Table des archives temps réel de type d'enregistrement `<n>`. Ces archives sont toujours de type 1 : seule `REAL_TIME_TABLE_1` a un effet. | — |
| `RT_LIVE_TABLE` | Table des dernières valeurs (données cochées **Dernière valeur**) | vide |
| `BULK_TABLENAME` | Modèle du nom de table, appliqué à toutes les insertions (tous modes, sauf dernières valeurs). Les jokers y sont permis : `%1%` est le nom de table configuré ; `T_HISTO_%12%_%13%`, par exemple, crée une table par mois. Le résultat devient `%1%` des requêtes. | `%1%` |

#### Requêtes et formats

| Clé | Description | Valeur par défaut |
|---|---|---|
| `INSERT_REQUEST` | Requête d'insertion, avec jokers (voir « Jokers ») | voir ci-dessous |
| `UPDATE_REQUEST` | Requête de mise à jour des dernières valeurs | voir ci-dessous |
| `DATE_FORMAT` | Format de la date `%2%` (voir « Format de date ») | `%3$02u/%2$02u/%1$04u %4$02u:%5$02u:%6$02u` |
| `DATE_UTC` | `1` : dates en UTC ; `0` : heure locale du poste | 0 |
| `ARGUMENT` | Texte libre, disponible dans le joker `%19%` | vide |
| `REJECT_NOT_DOUBLE` | `1` : n'archive que les données numériques et booléennes (écarte chaînes, tableaux, structures, connexions d'équipement, données inconnues) | 0 |

Requêtes par défaut, sans clé dans le fichier :

```sql
insert into %1% (szDate,usMseconds,szType,szName,ulHandle,szState,szValue,usState,usTypeRecord) values('%2%',%18%,'%3%','%4%%5%%6%',%7%,'%8%','%10%','%9%','%11%')
update %1% set szDate='%2%',usMseconds=%18%,szType='%3%',ulHandle=%7%,szState='%8%',szValue='%10%',usState=%9% WHERE szName='%4%%5%%6%' and usTypeRecord=%11%
```

#### Mode d'insertion

| Clé | Description | Valeur par défaut |
|---|---|---|
| `MULTI_MODE` | `1` : insère plusieurs lignes par requête (`INSERT ... VALUES (...),(...)`) | 0 |
| `MULTI_BATCH_SIZE` | Nombre maximal de lignes par requête en mode multiple (SQL Server : 1000 au plus) | 1000 |
| `BULK_MODE` | `1` : insertion en masse par curseur ODBC ; prioritaire sur `MULTI_MODE` | 0 |
| `BULK_BATCH_SIZE` | Nombre maximal de lignes par opération en masse. **Ne pas renseigner** (voir « Mode en masse ») | 10000 |
| `BULK_REQUEST` | Requête `select` d'ouverture du curseur, mêmes colonnes que les `BIND_COLUMN_<n>` | `select ulId, szDate, usMseconds, szType, szName, ulHandle, szState, szValue, usState, usTypeRecord, szDateRecord from "%1%"` |
| `BIND_COLUMN_<n>` | Colonne `<n>` (à partir de 1, sans trou) de `BULK_REQUEST` : `TYPE;expression` | aucune |
| `PERFORMANCE` | `1` : écrit dans le journal la durée de chaque écriture | 0 |

### 4. Données à archiver

Dans DevI/O Studio :

| Réglage | Effet |
|---|---|
| Case **Archives** d'une donnée | Archive chaque changement de la donnée dans `REAL_TIME_TABLE` |
| Case **Dernière valeur** d'une donnée | Tient à jour la dernière valeur de la donnée dans `RT_LIVE_TABLE` |
| Historiques d'équipement | Toute valeur relue est transmise au module (`HISTO_TABLE`), sans case à cocher |
| Option serveur **Archives** : Configuration | Archives temps réel selon la case **Archives** de chaque donnée (par défaut) |
| Option serveur **Archives** : Désactivation (`-NO_ARCHIVE`) | Aucune archive temps réel. Les historiques et les dernières valeurs restent archivés. |
| Option serveur **Archives** : Forçage (`-EXCEL`) | Archives temps réel de toutes les données |
| Option serveur **Sans donnée inconnue** (`-NO_UNK`) | N'archive pas les valeurs d'historique de données inconnues de la configuration |

### 5. Vérification

1.  Redémarrer le serveur DevI/O.
2.  Ouvrir le journal le plus récent `DevioArchivesODBC<nombre>.log`, dans le dossier `log` de DevI/O (au même niveau que `Bin`).
3.  Vérifier la ligne `DevIOArchivesDBOpen OK BASE<...> USER<...> PASSWORD<******> HISTO_TABLE<...> REAL_TIME_HISTO<...>`.
4.  Vérifier l'arrivée des lignes dans les tables.

## Détails techniques

### Jokers

Les requêtes, le nom de table (`BULK_TABLENAME`) et les colonnes du mode en masse utilisent les jokers suivants :

| Joker | Contenu |
|---|---|
| `%1%` | Nom de la table |
| `%2%` | Date formatée selon `DATE_FORMAT` |
| `%3%` | Type de la donnée en texte (`bool`, `int`, `float`, `double`, `string`, `array`, `equipment`…) ; `float->double`, par exemple, si la valeur est convertie par une formule |
| `%4%` | Nom de l'équipement : partie du nom avant le premier `.` (à défaut, avant le premier `:`) |
| `%5%` | Séparateur : `.`, `:` ou vide |
| `%6%` | Nom de la donnée : partie du nom après le séparateur |
| `%7%` | Handle DevI/O de la donnée |
| `%8%` | État en texte (`OK`, `ERROR`, `BUSY`…) |
| `%9%` | Code d'état numérique (voir [Statuts](../../Annexes/statuts.md)) |
| `%10%` | Valeur en texte, apostrophes doublées |
| `%11%` | Type d'enregistrement (0 à 6) |
| `%12%` à `%17%` | Année, mois, jour, heure, minute, seconde (sans zéro de tête) |
| `%18%` | Millisecondes, sur 3 chiffres |
| `%19%` | Valeur de `ARGUMENT` |
| `%20%` | Nom du serveur DevI/O |
| `%21%` | Nom de l'ordinateur |
| `%22%` | Type d'origine de la donnée |
| `%23%` | Type final de la valeur (`double` si elle est convertie) |
| `%24%` | Nom du type d'enregistrement (voir ci-dessous) |
| `%25%` | Famille d'enregistrement : `HISTO`, `VALUES`, `ALARMS` ou `CNX` |
| `%26%` | `TRUE` si la valeur a passé le sous-échantillonnage, sinon `FALSE` |
| `%27%` | Horodatage numérique (secondes depuis le 01/01/1970) `[à confirmer : format]` |
| `%28%` | Valeur au format SQL : texte entre apostrophes, nombre sans apostrophes, `null` pour une valeur non numérique (NaN) |

**Format de la valeur (`%10%`)** :

| Type | Format |
|---|---|
| Booléen | 0 ou 1 |
| Entiers | Entier décimal |
| Réels, valeur convertie | Jusqu'à 20 chiffres significatifs (0.1 en réel simple donne 0.10000000149011611938) ; `null` si non numérique |
| Caractère | Le caractère |
| Chaîne | Le texte |
| Tableau d'octets ou de caractères | Le contenu brut |
| Autre tableau, structure | `ARRAY` ou `structure` suivi du contenu en hexadécimal |
| Connexion d'équipement | `IN` (connexion) ou `OUT` (déconnexion), suivi de l'interface et de l'adresse |

La valeur est limitée à 512 caractères.

**Noms** : pour les historiques et les archives temps réel, un nom `A:B:C` devient `A.C` et `A:B` devient `A.B`. Pour les dernières valeurs, le nom n'est pas transformé.

### Format de date

`DATE_FORMAT` utilise des champs numérotés :

| Champ | Contenu |
|---|---|
| `%1$04u` | Année sur 4 chiffres |
| `%2$02u` | Mois sur 2 chiffres |
| `%3$02u` | Jour sur 2 chiffres |
| `%4$02u` | Heure sur 2 chiffres |
| `%5$02u` | Minute sur 2 chiffres |
| `%6$02u` | Seconde sur 2 chiffres |
| `%7$03u` | Millisecondes sur 3 chiffres |

Le format par défaut donne `JJ/MM/AAAA hh:mm:ss`. L'interprétation de cette date dépend de la base et de ses réglages de langue : adapter `DATE_FORMAT` à la base cible. Un format invalide est signalé dans le journal (« ERROR Bad date format »).

### Types d'enregistrement

| Valeur (`%11%`) | Nom (`%24%`) | Famille (`%25%`) | Origine |
|---|---|---|---|
| 0 | `HISTO` | `HISTO` | Mesures, états et alarmes ; toujours 0 pour les dernières valeurs |
| 1 | `VALUES` | `VALUES` | Mesures et états ; toujours 1 pour les archives temps réel |
| 2 | `ALARMS` | `ALARMS` | Alarmes |
| 3 | `CNX` | `CNX` | Connexion d'équipement |
| 4 | `DCNX` | `CNX` | Déconnexion d'équipement |
| 5 | `UNK_EQ` | `CNX` | Équipement inconnu |
| 6 | `UNK_VAR` | `CNX` | Donnée d'historique inconnue de la configuration |

Le type d'enregistrement d'une valeur d'historique est fourni par l'interface d'échanges de l'équipement.

### Modes d'insertion

-   **Unitaire** (par défaut) : une requête `INSERT_REQUEST` par valeur.
-   **Multiple** (`MULTI_MODE:1`) : la partie de `INSERT_REQUEST` qui précède la parenthèse suivant `values` est écrite une fois, puis la partie entre parenthèses est répétée pour chaque ligne, jusqu'à `MULTI_BATCH_SIZE` lignes. Seul le joker `%1%` est permis avant `values`. Sans `values` dans la requête, le module revient au mode unitaire.
-   **En masse** (`BULK_MODE:1`) : le module ouvre `BULK_REQUEST` en curseur, lie les colonnes `BIND_COLUMN_<n>` et ajoute les lignes par lots.
-   **Dernières valeurs** : dans tous les modes, une requête `UPDATE_REQUEST` par valeur ; si aucune ligne n'est mise à jour, `INSERT_REQUEST`. La ligne de chaque donnée est donc créée automatiquement.
-   Les écritures se font sans transaction explicite, en validation automatique du pilote.

#### Mode en masse

`BIND_COLUMN_<n>:TYPE;expression` décrit la colonne `<n>` du résultat de `BULK_REQUEST`.

-   **Types** : `CHAR[n]`, `VARCHAR[n]`, `DECIMAL[n]`, `NUMERIC[n]`, `INTEGER`, `SMALLINT`, `REAL`, `FLOAT`, `DOUBLE`, `SIGNED BIGINT`, `UNSIGNED BIGINT`, `SIGNED INTEGER`, `UNSIGNED INTEGER`, `SIGNED SMALLINT`, `UNSIGNED SMALLINT`, `SIGNED TINYINT`, `UNSIGNED TINYINT`, `TIMESTAMP`, `DATE`, `TIME`, `GUID`. Toujours donner la taille `[n]` des types texte.
-   **Expression** : un joker seul, ou une combinaison (`%4%%5%%6%`). `TIMESTAMP`, `DATE` et `TIME` ne s'utilisent qu'avec `%2%`.

**Attention** : en 17.5, la clé `BULK_BATCH_SIZE` est mal lue et donne toujours une taille de lot nulle : le mode en masse ne fonctionne pas si elle est présente. Supprimer cette ligne du fichier (la taille par défaut, 10 000, s'applique alors). Les liaisons `SIGNED BIGINT`, `UNSIGNED BIGINT`, `TINYINT` et `REAL` ne sont pas fiables : préférer `INTEGER`, `SMALLINT` et `DOUBLE`.

### Base indisponible

-   **Au démarrage** : si la connexion échoue, le module reste chargé et réessaie (« ERROR DevIOArchivesDBOpen SQLConnect » dans le journal).
-   **Après une erreur d'écriture** : le module ferme et rouvre la connexion (« DevioThreadODBC reinit connection ODBC »), environ toutes les secondes, sans limite. Les valeurs non écrites restent en file.
-   **File d'attente** : en mémoire uniquement, limitée à 4 lots (4 × `MULTI_BATCH_SIZE` en mode multiple, 4 × 50 en mode unitaire). Quand elle est pleine, le serveur DevI/O attend qu'une place se libère. À l'arrêt, les valeurs qui n'ont pas pu être écrites sont abandonnées (« Request skipped » dans le journal).

| Mode | Requête en échec |
|---|---|
| Unitaire | Réessayée indéfiniment, même si l'erreur est permanente (table absente, syntaxe) : les valeurs suivantes restent bloquées derrière elle. Le journal indique pourtant « Request skipped ». |
| Multiple | Le lot est abandonné et ses valeurs sont perdues. |
| En masse | L'ajout est réessayé. Si l'ouverture du curseur sur une table échoue, cette table est abandonnée jusqu'au redémarrage. |
| Dernières valeurs | Le reste du lot de la table peut être perdu. |

**Attention** : en mode unitaire, une requête incorrecte (table inexistante, colonne trop courte, apostrophe dans un nom) bloque tout l'archivage. Vérifier le journal après chaque modification de la configuration.

### Modules d'archivage chargés

-   Sans fichier `DevioArchives.ini` dans le dossier Bin, le serveur DevI/O charge tous les modules `DevioArchives*.dll` de ce dossier (jusqu'à 10).
-   Avec ce fichier, il ne charge que les modules listés, un par ligne (`NomDll` ou `NomDll:chemin`) ; une ligne qui commence par `#` est ignorée.
-   Un module non signé n'est pas chargé.
-   Le composant **Archivage ADO** s'installe avec le même kit : sans `DevioArchives.ini`, son module est chargé lui aussi.

## FAQ et dépannage

### Problèmes courants

**Rien n'est archivé et aucun journal `DevioArchivesODBC*.log` n'est créé.**
Le module n'est pas chargé : absent de `DevioArchives.ini`, non signé, ou non installé. Consulter le journal du serveur DevI/O (« Library ... loaded successfully »).

**Le journal indique « DevioArchivesODBC.INI not found ».**
Le fichier `DevioArchivesODBC.INI` est absent du dossier Bin, ou il ne contient pas la clé `HISTO_TABLE`.

**Le journal indique « ERROR DevIOArchivesDBOpen SQLConnect ».**
Le DSN n'existe pas pour le compte du serveur DevI/O (utiliser un DSN système, en 64 bits), ou l'utilisateur et le mot de passe sont refusés.

**Toutes les valeurs d'historique arrivent dans `T_HISTO_REJECTED`.**
Le fichier reprend la ligne `HISTO_TABLE:T_HISTO_REJECTED` du modèle livré. La remplacer par `HISTO_TABLE_REJECTED:T_HISTO_REJECTED` (ou `exclude`).

**L'archivage s'arrête et le journal répète la même « Request skipped ».**
En mode unitaire, une requête rejetée par la base est réessayée sans fin. Corriger la cause (table, colonnes, format de date), puis redémarrer le serveur DevI/O.

**Les dates sont rejetées ou mal interprétées (jour et mois inversés).**
Adapter `DATE_FORMAT` au format attendu par la base, et `DATE_UTC` au fuseau voulu.

**Le mode en masse n'écrit rien.**
Supprimer la ligne `BULK_BATCH_SIZE`, et vérifier que les `BIND_COLUMN_<n>` correspondent, dans l'ordre, aux colonnes de `BULK_REQUEST`.

**Une chaîne contenant une apostrophe est stockée avec deux apostrophes.**
Les apostrophes des chaînes sont doublées deux fois dans `%10%`. Utiliser `%28%`, qui produit une valeur SQL déjà entre apostrophes.

**Le nom d'une donnée diffère entre la table des dernières valeurs et les autres tables.**
Les `:` du nom sont remplacés par `.` pour les historiques et les archives temps réel, pas pour les dernières valeurs.

### Conseils

-   Activer `PERFORMANCE:1` pour mesurer la durée des écritures, puis choisir le mode d'insertion.
-   Pour SQL Server, le mode multiple (`MULTI_MODE:1`, `MULTI_BATCH_SIZE` au plus 1000) réduit nettement le nombre de requêtes.
-   Un nouveau journal est créé à chaque démarrage : penser à purger le dossier `log`.

## Annexes et références utiles

-   [Statuts DevI/O](../../Annexes/statuts.md)
-   [DevIOArchivesADO](DEVIOArchiveADO.md) : archivage par ADO
-   [Installation](../../Installation/Installation.md) : composants Archivage ODBC et ADO
