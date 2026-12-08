---
module: Fichier d'options de DevI/O Studio
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise du document Word 17.5 « Format du fichier d'options de DevIO Studio », vérifiée sur le code
    version: '17.5'
---

# Fichier d'options de DevI/O Studio

## Introduction

DevI/O Studio présente les arguments et paramètres des interfaces d'échanges, des équipements, des blocs, des historiques et des données sous forme de pages de propriétés : cases à cocher, champs numériques bornés, listes de valeurs, etc. Le contenu de ces pages est décrit dans un fichier XML, le **fichier d'options**.

**Principe de fonctionnement :**

-   Le fichier décrit, pour chaque interface d'échanges, la liste de ses arguments et la liste des paramètres des équipements qu'elle gère, ainsi que les paramètres de leurs blocs, historiques et données.
-   Il décrit aussi une interface par défaut, utilisée pour les interfaces qui n'y sont pas décrites, avec un équipement, un bloc, un historique et une donnée par défaut.
-   Le fichier XML n'est pas lu directement par DevI/O Studio : il est compilé en une DLL par l'outil `DevIO.OptionCompiler.exe` (voir « Utilisation des outils »).
-   DevI/O Studio charge la DLL d'options à son démarrage.
-   L'outil `DevIO.Options.Test.exe` permet d'essayer les pages de propriétés d'une DLL sans charger de projet.

Lorsqu'une option est modifiée dans une page de propriétés, DevI/O Studio reconstitue la chaîne des arguments ou des paramètres de l'objet (voir « Chaîne générée »). Les options présentes dans la chaîne mais absentes du fichier d'options sont conservées telles quelles.

## Structure du fichier

### Structure globale

```xml
<?xml version="1.0" encoding="utf-8"?>
<Options xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
         xmlns:xsd="http://www.w3.org/2001/XMLSchema">
  <ItemsSources>
    <!-- Liste des énumérations -->
  </ItemsSources>
  <CustomOptions>
    <!-- Liste des types spécifiques -->
  </CustomOptions>
  <Server>
    <!-- Options du serveur -->
  </Server>
  <DefaultEquipmentInterface>
    <!-- Interface par défaut, qui contient l'équipement par défaut -->
  </DefaultEquipmentInterface>
  <EquipmentInterfaces>
    <!-- Liste des interfaces d'échanges -->
  </EquipmentInterfaces>
  <TranslatedStrings>
    <TranslatedString StringId="Advanced" String="Options Avancées"/>
    <TranslatedString StringId="Default" String="Options communes"/>
  </TranslatedStrings>
</Options>
```

Les noms d'éléments et d'attributs respectent les majuscules et minuscules. Les attributs booléens prennent les valeurs `true` ou `false`. Le schéma `Options.xsd`, installé avec les outils (voir « Utilisation des outils »), décrit la structure du fichier.

| Élément | Obligatoire | Valeurs | Description |
|---|---|---|---|
| `ItemsSources` | Non | Éléments `ItemsSource` | Liste des énumérations. |
| `CustomOptions` | Non | Éléments `CustomOption` | Liste des types spécifiques. |
| `Server` | Non | Éléments `CategoryOrders` et `OptionDescs` | Options du serveur DevI/O. Elles sont compilées dans la DLL et proposées par l'outil de test [à confirmer : utilisation par DevI/O Studio]. |
| `DefaultEquipmentInterface` | Oui [à confirmer] | Élément de même structure que `EquipmentInterface` | Options et équipements des interfaces non décrites dans `EquipmentInterfaces`. Ses options sont aussi ajoutées à celles de chaque interface décrite. Le compilateur ne signale pas son absence. |
| `EquipmentInterfaces` | Non | Éléments `EquipmentInterface` | Liste des interfaces d'échanges décrites. |
| `TranslatedStrings` | Non | Éléments `TranslatedString` | Chaînes traduites (voir « Chaînes traduites »). |

### Descripteur d'option (OptionDesc)

Un élément `OptionDesc` décrit une option. On le trouve dans tous les éléments `OptionDescs`, `CommonEqOptionDescs`, `CommonBlocOptionDescs`, `CommonHistoryOptionDescs`, `Options` et `Address`.

```xml
<OptionDesc Name="PC"
            DisplayName="Numéro de poste central"
            Description="Numéro de poste central utilisé pendant les échanges"
            Category="Lacbus"
            OptionType="Int"
            Order="3">
  <MinValue>1</MinValue>
  <MaxValue>4</MaxValue>
  <NullValue>0</NullValue>
  <DefaultValue>1</DefaultValue>
</OptionDesc>
```

| Élément ou attribut | Type | Obligatoire | Valeurs | Description |
|---|---|---|---|---|
| `Name` | Attribut | Oui | Texte | Nom de l'option, sans tiret : c'est la chaîne qui doit être passée à DevI/O pour être reconnue comme une option valide. La casse est respectée. |
| `DisplayName` | Attribut | Non | Texte | Libellé affiché dans la page de propriétés. Absent : `Name` est affiché. |
| `Description` | Attribut | Non | Texte | Texte affiché en bas de la page lorsque l'option a le focus. Pour une option qui n'est pas de type `Custom`, il est précédé de l'option elle-même, par exemple `-PC: Numéro de poste central…`. |
| `Category` | Attribut | Non | Texte | Catégorie de regroupement des options dans la page. |
| `Order` | Attribut | Non | Entier | Ordre de l'option dans sa catégorie. |
| `OptionType` | Attribut | Oui | `Bool`, `Int`, `String`, `Enum`, `Custom`, `Password`, `File`, `Folder` | Type de l'option (voir « Types d'option »). |
| `TypeName` | Attribut | Oui si `Enum` ou `Custom` | Texte | Pour `Enum`, nom de l'énumération (`ItemsSource`). Pour `Custom`, nom du type spécifique (`CustomOption`). |
| `IsList` | Attribut | Non | `true`, `false` (défaut) | `true` si l'option est une liste de valeurs. |
| `ListSeparator` | Attribut | Oui si `IsList` vaut `true` | Texte | Séparateur des éléments de la liste. |
| `HasSpace` | Attribut | Non | `true` (défaut), `false` | `false` si l'option et sa valeur ne sont pas séparées par un espace, par exemple `-GRP0`. |
| `HasDash` | Attribut | Non | `true` (défaut), `false` | `false` si l'option n'est pas précédée d'un tiret. |
| `Nullable` | Attribut | Non | `true`, `false` (défaut) | Indique que la valeur peut être vide. Nécessaire pour un champ conditionnel du format d'un type spécifique. |
| `IsAdvanced` | Attribut | Non | `true`, `false` (défaut) | `true` : l'option n'apparaît que lorsque les options avancées sont affichées. Masquée, elle reste présente et conserve sa valeur. |
| `MaxLength` | Attribut | Non | Entier | Type `String` uniquement : nombre maximal de caractères. |
| `MinValue` | Élément | Non | Entier | Type `Int` : valeur minimale admise. |
| `MaxValue` | Élément | Non | Entier | Type `Int` : valeur maximale admise. |
| `NullValue` | Élément | Non | Entier | Type `Int` : valeur qui désactive l'option (l'option n'est pas écrite). Absent : la valeur minimale ; sans `MinValue`, le plus petit entier. |
| `DefaultValue` | Élément | Non | Selon le type | Valeur initiale de l'option (voir « Valeur par défaut »). |

#### Types d'option

| `OptionType` | Saisie dans la page | Chaîne générée |
|---|---|---|
| `Bool` | Case à cocher | `-NOM` si la case est cochée, rien sinon. |
| `Int` | Champ numérique, borné par `MinValue` et `MaxValue` | `-NOM valeur`, sauf si la valeur est égale à `NullValue`. |
| `String` | Champ texte, limité à `MaxLength` caractères si l'attribut est renseigné | `-NOM valeur` si la valeur n'est pas vide ; la valeur est placée entre guillemets si elle contient un espace. |
| `Password` | Champ de mot de passe | Comme `String`. |
| `File` | Champ avec sélection d'un fichier | Comme `String`. |
| `Folder` | Champ avec sélection d'un dossier | Comme `String`. |
| `Enum` | Liste des valeurs de l'énumération `TypeName` | Comme `String`, avec la valeur choisie. |
| `Custom` | Groupe de champs du type spécifique `TypeName` | Selon le format du type spécifique. |

#### Valeur par défaut

| `OptionType` | `DefaultValue` | Sans `DefaultValue` |
|---|---|---|
| `Bool` | `true` ou `false` (casse indifférente) | Non coché. |
| `Int` | Entier | `MinValue` ; 0 sans `MinValue`. |
| `String`, `Password`, `File`, `Folder` | Texte | Vide. |
| `Enum` | Une des valeurs de l'énumération ; une autre valeur est ignorée | Première valeur de l'énumération. |

**Remarque** : le document d'origine indiquait que la valeur nulle était utilisée en l'absence de `DefaultValue` ; pour une option `Int`, c'est la valeur minimale.

### Énumération (ItemsSource)

Une énumération définit la liste des valeurs possibles d'une option de type `Enum`.

```xml
<ItemsSource Name="DynaSAMButton">
  <ItemsSourceItems>
    <ItemsSourceItem Value="0" Label="Bouton Inactif" />
    <ItemsSourceItem Value="1" Label="Click Court" />
    <ItemsSourceItem Value="2" Label="Click Long" />
    <ItemsSourceItem Value="3" Label="Click Court et Click Long" />
  </ItemsSourceItems>
</ItemsSource>
```

| Élément ou attribut | Type | Obligatoire | Description |
|---|---|---|---|
| `ItemsSource/@Name` | Attribut | Oui | Nom de l'énumération, repris dans l'attribut `TypeName` des options de type `Enum`. |
| `ItemsSourceItems` | Élément | Oui | Liste d'éléments `ItemsSourceItem`. |
| `ItemsSourceItem/@Value` | Attribut | Oui | Valeur écrite dans la chaîne d'options. |
| `ItemsSourceItem/@Label` | Attribut | Non | Libellé présenté à l'utilisateur. Absent : la valeur est affichée. |

### Type spécifique (CustomOption)

Les types spécifiques décrivent les options qui ne suivent pas la forme `-INDICATEUR valeur` ou `-INDICATEUR` : options à plusieurs valeurs, options alternatives, etc. Chacun a sa propre règle d'analyse et de restitution, donnée par son format.

```xml
<CustomOption Name="Watchdog" Format="-WD {WatchdogNumber} {WatchdogTime}">
  <Options>
    <OptionDesc Name="WatchdogTime" DisplayName="Délai de relance" OptionType="Int" Order="2">
      <MinValue>-1</MinValue>
    </OptionDesc>
    <OptionDesc Name="WatchdogNumber" DisplayName="Nombre maxi de relance (0: infini)" OptionType="Int" Order="1">
      <MinValue>0</MinValue>
      <DefaultValue>0</DefaultValue>
      <NullValue>-1</NullValue>
    </OptionDesc>
  </Options>
</CustomOption>
```

| Élément ou attribut | Type | Obligatoire | Description |
|---|---|---|---|
| `Name` | Attribut | Oui | Nom du type spécifique, repris dans l'attribut `TypeName` des options de type `Custom`. |
| `Format` | Attribut | Oui | Règle de restitution et d'analyse de l'option : texte fixe et références aux options qui la composent, entre `{` et `}`. Voir « Champs conditionnels ». |
| `DisplayFormat` | Attribut | Non | Format utilisé pour présenter l'option sous une forme lisible. Absent : `Format` est utilisé. |
| `DisplayName` | Attribut | Non | Nom présenté à l'utilisateur. |
| `Options` | Élément | Oui | Liste des éléments `OptionDesc` qui composent le type spécifique. |

**Remarque** : les types spécifiques sont compilés dans l'ordre du fichier, avant les interfaces. Une option de type `Custom` placée dans un type spécifique ne peut donc faire référence qu'à un type spécifique décrit plus haut.

#### Champs conditionnels

Une référence de la forme `{chaîne?champ}` ou `{champ?chaîne}` associe un texte fixe à un champ : le texte n'est produit que si le champ n'est pas nul. Dans la première forme, la chaîne est produite avant la valeur du champ ; dans la seconde, après. Exemple : `{:?Channel}`. Le champ doit être déclaré avec `Nullable="true"`.

### Ordre des catégories (CategoryOrders)

L'élément `CategoryOrders` ordonne les catégories entre elles. Il peut figurer dans `Server`, `EquipmentInterface`, `Equipment`, `Bloc`, `History` et `Data`.

```xml
<CategoryOrders>
  <CategoryOrder Category="Général" Order="1" />
  <CategoryOrder Category="Synchronisation" Order="2" />
  <CategoryOrder Category="Historiques" Order="3" />
</CategoryOrders>
```

| Attribut de `CategoryOrder` | Obligatoire | Description |
|---|---|---|
| `Category` | Oui | Nom de la catégorie, tel qu'il figure dans l'attribut `Category` des options. |
| `Order` | Oui | Rang de la catégorie dans la page. |

### Interface d'échanges (EquipmentInterface)

Décrit les arguments d'une interface d'échanges et les objets qui lui sont associés.

```xml
<EquipmentInterface Name="CognexRX">
  <CategoryOrders>
    <CategoryOrder Category="Général" Order="1"/>
    <CategoryOrder Category="Synchronisation" Order="2"/>
  </CategoryOrders>
  <OptionDescs>
    <OptionDesc Name="CCA" DisplayName="Tenir compte de l'adresse d'appel" OptionType="Bool" />
  </OptionDescs>
  <Equipments>
    <Equipment Name="Cognex" ConstantOptions="-TYPE COGNEX" />
    <Equipment Name="Rx" ConstantOptions="-TYPE RX" />
  </Equipments>
</EquipmentInterface>
```

| Élément ou attribut | Type | Obligatoire | Description |
|---|---|---|---|
| `Name` | Attribut | Oui (sauf interface par défaut) | Nom de l'interface : partie du nom de l'exécutable située entre `DevIOIE` et `.exe`. Dans l'exemple, les options s'appliquent à l'interface d'exécutable `DevIOIECognexRX.exe`. Les majuscules et minuscules doivent correspondre. |
| `ConstantOptions` | Attribut | Non | Options ajoutées systématiquement et non modifiables. |
| `CategoryOrders` | Élément | Non | Ordre des catégories. |
| `OptionDescs` | Élément | Non | Arguments propres à l'interface. |
| `CommonEqOptionDescs` | Élément | Non | Options communes à tous les équipements de l'interface. |
| `CommonBlocOptionDescs` | Élément | Non | Options communes à tous les blocs (et à toutes les données) des équipements de l'interface. |
| `CommonHistoryOptionDescs` | Élément | Non | Options communes à tous les historiques des équipements de l'interface. |
| `Equipments` | Élément | Non | Liste des éléments `Equipment` de l'interface. |
| `Logo` | Élément | Non | Image encodée en Base64 : logo de l'interface. Il est préférable de limiter sa largeur à 220 pixels. |

**Remarque** : les éléments `Blocs`, `Histories` et `EquipmentSelector` sont acceptés directement sous `EquipmentInterface`, mais ils ne sont pas pris en compte : les blocs et historiques se décrivent dans chaque équipement.

### Équipement (Equipment)

Décrit les paramètres d'un équipement, ainsi que ses blocs, historiques et données.

```xml
<Equipment Name="Generic">
  <CategoryOrders>
    <CategoryOrder Category="Général" Order="1" />
  </CategoryOrders>
  <OptionDescs>
    <OptionDesc Name="MOD" DisplayName="Adresse Modbus" Category="Général" OptionType="Int" Order="1">
      <MinValue>0</MinValue>
      <MaxValue>255</MaxValue>
      <DefaultValue>255</DefaultValue>
    </OptionDesc>
  </OptionDescs>
</Equipment>
```

| Élément ou attribut | Type | Obligatoire | Description |
|---|---|---|---|
| `Name` | Attribut | Oui (sauf équipement par défaut) | Nom du jeu d'options de l'équipement. |
| `ConstantOptions` | Attribut | Non | Options ajoutées systématiquement et non modifiables. Elles déterminent le jeu d'options à utiliser lorsque plusieurs équipements sont décrits pour la même interface (voir « Choix du jeu d'options »). |
| `DisplayName` | Attribut | Non | Nom présenté à l'utilisateur. |
| `CategoryOrders` | Élément | Non | Ordre des catégories. |
| `OptionDescs` | Élément | Non | Paramètres de l'équipement. |
| `Blocs` | Élément | Non | Liste des éléments `Bloc`. |
| `Histories` | Élément | Non | Liste des éléments `History`. |
| `DataList` | Élément | Non | Liste des éléments `Data`. |
| `Logo` | Élément | Non | Image encodée en Base64 : logo de l'équipement. En son absence, le logo de l'interface est affiché. Il est préférable de limiter sa largeur à 220 pixels. |
| `Address` | Élément | Non | Liste des éléments `OptionDesc` qui composent l'adresse de l'équipement. |
| `AddressFormat` | Élément | Non | Format de l'adresse, si celle-ci ne suit pas la forme par défaut. Même syntaxe que l'attribut `Format` d'un type spécifique. |

### Bloc (Bloc) et historique (History)

Les éléments `Bloc` et `History` décrivent les paramètres d'un bloc et d'un historique. Ils ont la même structure.

```xml
<Bloc Name="Bloc Coils" ConstantOptions="-BTYPE C">
  <OptionDescs>
    <OptionDesc Name="SINGLEWRITE" OptionType="Bool">
      <DefaultValue>true</DefaultValue>
    </OptionDesc>
  </OptionDescs>
</Bloc>
```

```xml
<History>
  <OptionDescs>
    <OptionDesc Name="DEL" DisplayName="Suppression après traitement" OptionType="Bool">
      <DefaultValue>true</DefaultValue>
    </OptionDesc>
    <OptionDesc Name="SEP" DisplayName="Séparateur de champs" OptionType="String">
      <DefaultValue>,</DefaultValue>
    </OptionDesc>
  </OptionDescs>
</History>
```

| Élément ou attribut | Type | Obligatoire | Description |
|---|---|---|---|
| `Name` | Attribut | Oui ; non si un seul bloc ou historique [à confirmer] | Nom du jeu d'options. |
| `ConstantOptions` | Attribut | Non | Options ajoutées systématiquement et non modifiables. Elles déterminent le jeu d'options à utiliser lorsque plusieurs blocs (ou historiques) sont décrits pour le même équipement. |
| `DisplayName` | Attribut | Non | Nom présenté à l'utilisateur. |
| `CategoryOrders` | Élément | Non | Ordre des catégories. |
| `OptionDescs` | Élément | Non | Paramètres du bloc ou de l'historique. |
| `Address` | Élément | Non | Liste des éléments `OptionDesc` qui composent l'adresse. |
| `AddressFormat` | Élément | Non | Format de l'adresse, si celle-ci ne suit pas la forme par défaut. Même syntaxe que l'attribut `Format` d'un type spécifique. |

### Donnée (Data)

L'élément `Data` décrit les paramètres d'une donnée. Il a la même structure que `Bloc`.

| Élément ou attribut | Type | Obligatoire | Description |
|---|---|---|---|
| `Name` | Attribut | Oui (sauf donnée par défaut) | Nom du jeu d'options. |
| `ConstantOptions` | Attribut | Non | Options ajoutées systématiquement ; elles déterminent le jeu d'options à utiliser lorsque plusieurs données sont décrites pour le même équipement. |
| `DisplayName` | Attribut | Non | Nom présenté à l'utilisateur. |
| `CategoryOrders` | Élément | Non | Ordre des catégories. |
| `OptionDescs` | Élément | Non | Paramètres de la donnée. |

**Remarque** : l'attribut `DevIOType` et les éléments `Address` et `AddressFormat` sont acceptés dans `Data` mais ne sont pas pris en compte.

### Chaînes traduites (TranslatedStrings)

| Attribut de `TranslatedString` | Valeurs | Description |
|---|---|---|
| `StringId` | `Advanced`, `Default`, `EquipmentInterface`, `EquipmentInterfaces`, `Equipment`, `Equipments`, `Bloc`, `Blocs`, `History`, `Histories`, `Address` | Identifiant de la chaîne. |
| `String` | Texte | Texte traduit. |

La chaîne `Advanced` est ajoutée, entre parenthèses, au titre des pages d'options avancées (« Options avancées » par défaut). Les chaînes sont enregistrées dans la DLL [à confirmer : utilisation des autres identifiants].

### Options communes et jeux d'options par défaut

-   Les options de l'interface par défaut (`DefaultEquipmentInterface`) sont ajoutées à celles de chaque interface décrite.
-   Le premier `Equipment` de l'interface par défaut est l'équipement par défaut ; son premier `Bloc`, son premier `History` et sa première `Data` sont le bloc, l'historique et la donnée par défaut. Les éléments suivants sont ignorés.
-   Chaque équipement reçoit les options de l'équipement par défaut et celles de `CommonEqOptionDescs` de son interface. Chaque bloc reçoit celles du bloc par défaut et de `CommonBlocOptionDescs` ; chaque historique, celles de l'historique par défaut et de `CommonHistoryOptionDescs`. Chaque donnée reçoit celles du bloc par défaut et de `CommonBlocOptionDescs`.
-   Une option propre à un objet qui porte le même `Name` qu'une option commune remplace celle-ci.

### Choix du jeu d'options

Pour afficher la page d'un objet, DevI/O Studio choisit le jeu d'options ainsi :

-   **Interface d'échanges** : l'élément `EquipmentInterface` dont le `Name` correspond au nom de l'exécutable ; à défaut, l'interface par défaut.
-   **Équipement** : si l'interface ne décrit aucun équipement, l'équipement par défaut ; si elle en décrit un seul, celui-ci ; si elle en décrit plusieurs, le premier dont les `ConstantOptions` figurent, en mots entiers, dans les paramètres de l'équipement ; à défaut, l'équipement par défaut.
-   **Bloc, historique, donnée** : même règle, à partir des paramètres du bloc, de l'historique ou de la donnée.

## Exemple

Fichier minimal décrivant une interface par défaut et l'interface d'exécutable `DevIOIECognexRX.exe` :

```xml
<?xml version="1.0" encoding="utf-8"?>
<Options xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
         xmlns:xsd="http://www.w3.org/2001/XMLSchema">
  <ItemsSources />
  <CustomOptions />
  <DefaultEquipmentInterface>
    <OptionDescs>
      <OptionDesc Name="LOG" DisplayName="Activer les traces" Category="Général" OptionType="Bool" />
    </OptionDescs>
    <Equipments>
      <Equipment>
        <OptionDescs>
          <OptionDesc Name="AUTOCNX" DisplayName="Connexion automatique" Category="Général" OptionType="Bool" Order="1" />
        </OptionDescs>
        <Blocs>
          <Bloc>
            <OptionDescs>
              <OptionDesc Name="SINGLEWRITE" DisplayName="Écritures unitaires" Category="Général" OptionType="Bool" />
              <OptionDesc Name="GRP" DisplayName="Groupe d'acquisition" Category="Général" OptionType="Int" HasSpace="false">
                <MinValue>-1</MinValue>
                <MaxValue>9</MaxValue>
                <NullValue>-1</NullValue>
              </OptionDesc>
            </OptionDescs>
          </Bloc>
        </Blocs>
      </Equipment>
    </Equipments>
  </DefaultEquipmentInterface>
  <EquipmentInterfaces>
    <EquipmentInterface Name="CognexRX">
      <OptionDescs>
        <OptionDesc Name="CCA" DisplayName="Tenir compte de l'adresse d'appel" OptionType="Bool" />
      </OptionDescs>
      <Equipments>
        <Equipment Name="Cognex" ConstantOptions="-TYPE COGNEX" />
        <Equipment Name="Rx" ConstantOptions="-TYPE RX" />
      </Equipments>
    </EquipmentInterface>
  </EquipmentInterfaces>
  <TranslatedStrings>
    <TranslatedString StringId="Advanced" String="Options Avancées"/>
  </TranslatedStrings>
</Options>
```

Avec ce fichier, la page de l'interface `DevIOIECognexRX.exe` propose `LOG` (option commune) et `CCA`. Un équipement de cette interface dont les paramètres contiennent `-TYPE RX` reçoit le jeu d'options `Rx`. Pour un bloc dont la case **Écritures unitaires** est cochée et le groupe vaut 2, DevI/O Studio écrit `-SINGLEWRITE -GRP2`.

**Attention** : voir la remarque sur le contrôle final du compilateur dans « Erreurs et contrôles » avant de compiler un fichier aussi réduit.

## Utilisation des outils

### Présentation

Le fichier XML doit être compilé en DLL. Au démarrage, DevI/O Studio charge en priorité la DLL `DevIO.Options.Compiled.xx.dll`, où `xx` est le code de la langue de l'interface utilisateur (`fr` en français, `en` en anglais). Si elle est absente, il charge `DevIO.Options.Compiled.dll`. Ces DLL doivent se trouver dans le dossier de `DevIO.Studio.exe`. DevI/O Studio ne fonctionne pas sans DLL d'options valide [à confirmer].

Les outils sont installés par le kit `setup_DevIO-Studio-Tools.exe`, dans le sous-dossier `StudioTools` du dossier d'installation de DevI/O (par défaut `C:\Program Files\DevIO\StudioTools`). Le kit installe aussi le schéma `Options.xsd`.

### Compilateur d'options

Outil en ligne de commande :

```text
DevIO.OptionCompiler options.xml assembly.dll
```

-   `options.xml` : fichier d'options ; il peut comporter un chemin.
-   `assembly.dll` : nom de la DLL à générer, sans chemin. La DLL est générée dans le dossier courant ; si une DLL de ce nom y existe déjà, elle est d'abord supprimée.

Le compilateur affiche la liste des objets et options compilés. Les options communes sont repérées par `(C)` et les options constantes par `(c)`.

### Décompilateur d'options

Recrée un fichier XML à partir d'une DLL d'options :

```text
DevIO.OptionDecompiler assembly.dll options.xml
```

Si le fichier XML existe déjà, il est remplacé. Le fichier produit fait référence au schéma `Options.xsd`.

### Programme de test

Permet d'essayer les options d'une DLL sans disposer d'un projet DevI/O adapté :

```text
DevIO.Options.Test <chemin de la DLL compilée>
```

Sans argument, le programme charge `DevIO.Options.Compiled.dll` dans le dossier courant.

-   La liste déroulante du haut sélectionne le jeu d'options courant (serveur, interfaces, équipements, blocs, historiques et leurs adresses).
-   La case **Options avancées** affiche les options avancées du jeu sélectionné.
-   Le champ de saisie du bas permet de tester l'analyse d'une chaîne d'options et le remplissage des champs ; l'analyse est déclenchée par le bouton **Parse**.
-   Lorsque des options sont saisies, la ligne de commande résultante s'affiche au-dessus du champ de saisie.

## Erreurs et contrôles

Messages du compilateur :

| Message | Cause | Effet |
|---|---|---|
| `Usage: options.xml assembly.dll` | Moins de deux arguments. | Arrêt. |
| `<fichier> doesn't exist` | Fichier XML introuvable. | Arrêt. |
| `ERREUR: le type spécifique <nom> est introuvable` | Option `Custom` dont le `TypeName` ne correspond à aucun `CustomOption` décrit avant elle. | Échec de la compilation. |
| `ERREUR: la source d'items <nom> est introuvable` | Option `Enum` dont le `TypeName` ne correspond à aucun `ItemsSource`. | Échec de la compilation. |
| `AVERTISSEMENT: champ dupliqué <nom> mis à jour` | Une option propre porte le même nom qu'une option commune. | L'option propre remplace l'option commune ; la compilation continue. |
| `AVERTISSEMENT: champ commun dupliqué <nom>` | Deux options communes de même nom pour un même objet. | Échec de la compilation. |
| `Erreur dans la génération de l'assembly <dll>` | Suite à l'une des erreurs ci-dessus. | La DLL n'est pas générée. |

Un fichier XML mal formé ou non conforme à la structure décrite ici fait échouer la lecture du fichier.

**Attention** : après avoir enregistré la DLL, le compilateur effectue un contrôle qui suppose la présence des types spécifiques `OPCUAServer`, `OutputSynchro` et `OptionThingWorx` et de l'interface `Modbus`. Si l'un d'eux manque, le compilateur s'arrête sur une erreur ; la DLL a toutefois déjà été enregistrée [à confirmer : DLL utilisable dans ce cas].

## Voir aussi

-   [Paramètres communs des interfaces d'échanges](../Configuration/IE/parametres-communs.md) : arguments communs à toutes les interfaces d'échanges.
-   [Créer votre projet](../Commencer/creer-projet.md) : présentation de DevI/O Studio.
