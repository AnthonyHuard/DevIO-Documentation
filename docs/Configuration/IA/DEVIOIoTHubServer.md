---
module: IoTHubServer
version: '1.0'
executable: DevIOIoTHubServer.dll
kit: setup_DevIO_IoTHubServer
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; attributs et comportement vérifiés sur DevI/O 17.5
    version: '1.0'
---

# DevIOIoTHubServer

## Introduction

**DevIOIoTHubServer** publie les données du serveur DevI/O vers **Microsoft Azure IoT Hub**, sous forme de messages JSON « Device To Cloud ». Il peut aussi recevoir des messages « Cloud To Device » et les traduire en écritures de données DevI/O, au moyen d'un script Lua. Il est livré par le kit `setup_DevIO_IoTHubServer` (`DevIO - Interface IoTHubServer`).

**Fonctions supportées :**

| Fonction | Prise en charge |
|---|---|
| Publication des valeurs (Device To Cloud), au format JSON libre | Oui, par modèles de message |
| Propriétés applicatives des messages | Oui |
| Messages d'enregistrement et de désenregistrement d'équipement | Oui (modèles `registerEqt` et `unregisterEqt`) |
| Réception de messages (Cloud To Device) et écriture de données | Oui, par script Lua |
| Création automatique des équipements IoT Hub | Oui : par le registre du hub ou par le service de provisionnement (DPS) |
| Authentification par clé symétrique ou par certificat X.509 | Oui |
| Transports AMQP, MQTT (TCP ou WebSocket) et HTTP | Oui |
| Multiplexage AMQP de plusieurs équipements sur une connexion | Oui (`connectionPooling`) |
| Jumeaux d'appareil (device twins) et méthodes directes | Non |

**Prérequis :**

-   Le kit `setup_DevIO_IoTHubServer`, installé dans le même dossier que DevI/O. Le module est en 64 bits et utilise le .NET Framework 4.7.2.
-   Un IoT Hub Azure, et selon le mode d'enregistrement choisi : une stratégie d'accès partagé du hub, un service de provisionnement (DPS) avec un groupe d'inscription, ou des certificats X.509 (voir « Identité des équipements IoT Hub »).
-   Un accès sortant du poste vers Azure, sur les ports du transport choisi `[à confirmer : ports par transport]`.
-   Le fichier de configuration `DevioIoTHubServer.xml` (voir étape 2). Le kit ne l'installe pas : il installe le modèle `Model_DevIOIoTHubServer.xml` dans le dossier `Bin`.

### Principe de fonctionnement

**Chargement** : avec l'argument `-IOTHUB`, le serveur DevI/O charge le module `DevIOIoTHubServer.dll`. Le module lit son fichier de configuration et enregistre dans son journal la configuration effectivement appliquée (les clés d'accès n'y figurent pas). Si le fichier est absent ou invalide, le module ne démarre pas.

**Données transmises** : le module reçoit les mêmes objets que le serveur OPC de DevI/O, c'est-à-dire ceux pour lesquels la case **Serveur OPC** est cochée dans Studio (colonne **OPC** des tableaux) `[à confirmer]`. Ils sont rattachés à leur équipement DevI/O. Les variables internes du serveur (groupe `Server`) forment un équipement à part, nommé d'après l'attribut `server`.

**Équipements IoT Hub** : chaque équipement DevI/O est publié par un client IoT Hub qui porte son nom. Ce client est créé au démarrage, ou à l'enregistrement de l'équipement dans le hub (voir « Identité des équipements IoT Hub »).

**Publication** : chaque nouvelle valeur est mise en file d'attente sur son équipement. Toutes les `period` millisecondes, le module vide les files des équipements dont le client est connecté, par paquets de `maxValuesPerMessage` valeurs au plus. Il construit les messages à partir du modèle `data` choisi pour l'équipement, puis les envoie un par un.

**Réception** : si le fichier contient un script `CloudToDevice`, chaque message reçu par un client est décodé en JSON et passé au script, qui écrit les données (voir « Recevoir des messages Cloud To Device »).

**Arrêt** : à l'arrêt du serveur DevI/O, le module envoie le message `unregisterEqt` de chaque équipement s'il est défini, puis ferme les connexions.

## Configuration

### 1. Activation dans DevI/O Studio

**Étapes :**

1.  Ouvrir le projet dans DevI/O Studio et le passer en lecture/écriture.
2.  Ouvrir les propriétés du serveur.
3.  Ajouter `-IOTHUB` dans **Arguments additionnels**.
4.  Cocher **Serveur OPC** sur les équipements, blocs ou données à publier.
5.  Créer le fichier `DevioIoTHubServer.xml` (étape 2), puis redémarrer le serveur DevI/O.

#### Arguments du serveur DevI/O

| Libellé dans Studio | Argument | Effet sur IoT Hub |
|---|---|---|
| Arguments additionnels | `-IOTHUB` | Charge le module IoT Hub. |
| Serveur OPC DA (rubrique OPC) | `-OPCDA` | Avec `-IOTHUB`, le serveur OPC DA n'est plus chargé. Cocher cette case pour conserver aussi le serveur OPC DA. |
| Log OPC Classic (rubrique OPC) | `-OPCLOG <niveau>` | Niveau de trace du module (voir « Diagnostic »). Sans niveau, le module applique le niveau 4. |
| Désactivation historiques (rubrique OPC) | `-OPCNH` | Les valeurs historisées reçues des équipements ne sont pas transmises au module. |
| Temporisation historiques (rubrique OPC) | `-OPCWH <ms>` | Pause, en millisecondes, après la transmission de chaque valeur historisée. |
| Heure locale (rubrique OPC) | `-OPCLT` | Les horodatages sont transmis en heure locale au lieu de l'heure UTC. Le format de date `ISO` reste suffixé par `Z`. |

`-IOTHUB` peut être combiné avec les autres interfaces applicatives (OPC UA, MQTT…).

### 2. Fichier DevioIoTHubServer.xml

Le module cherche `DevioIoTHubServer.xml` d'abord dans le dossier du projet (base DevI/O), puis dans le dossier `Bin`. Pour le créer, copier `Model_DevIOIoTHubServer.xml` sous ce nom, puis l'adapter.

Structure du fichier :

```xml
<DevIOIoTHubServer server="DevioIoTHubServer" hostName="[iotHubName].azure-devices.net"
        protocol="Amqp" deviceId="$EquipmentName"
        sharedAccessName="iothubowner" sharedAccessKey="[clé]"
        registerDevices="true" registerServer="false" logFlush="true">
  <Model name="data">
    <DeviceToCloudMessage>{"equipment":"$EquipmentName","data":{"$DataName":"$Value"}}</DeviceToCloudMessage>
    <Date format="ISO" msSeparator="."/>
  </Model>
  <CloudToDevice>
    <Script>...</Script>
  </CloudToDevice>
  <IgnoreEquipment equipmentName="MODEL"/>
  <Ignore name="_CNX"/>
</DevIOIoTHubServer>
```

| Élément | Rôle | Voir |
|---|---|---|
| `DevIOIoTHubServer` (racine) | Connexion, identité des équipements, publication, reconnexion, traces | Étapes 3 à 5 |
| `Model` | Format des messages envoyés | Étape 6 |
| `CloudToDevice` | Script de traitement des messages reçus | Étape 7 |
| `Ignore`, `IgnoreEquipment` | Données et équipements exclus | Étape 8 |

**Attention** : les valeurs de `protocol` et de `storeLocation` sont sensibles à la casse (`Amqp`, et non `amqp`). Une valeur inconnue de `protocol` est remplacée par `Http1` sans message d'erreur. Les valeurs `true` et `false` des autres attributs ne sont pas sensibles à la casse.

### 3. Attributs de connexion

| Attribut | Description | Valeur par défaut |
|---|---|---|
| `server` | Nom de l'équipement qui regroupe les variables internes du serveur DevI/O, et son identité IoT Hub avec `registerServer`. | `DevIOIoTHubServer` |
| `hostName` | Nom d'hôte de l'IoT Hub : `[iotHubName].azure-devices.net`. Inutile avec le DPS, qui fournit le hub. | aucune |
| `protocol` | Transport : `Amqp` (TCP avec repli WebSocket), `Amqp_ws`, `Amqp_tcp`, `Mqtt` (TCP avec repli WebSocket `[à confirmer]`), `Mqtt_ws`, `Mqtt_tcp`, `Http1`. **Obligatoire.** | aucune |
| `deviceId` | Identité IoT Hub : un nom fixe, ou une valeur contenant `$` (par exemple `$EquipmentName`) pour utiliser le nom de chaque équipement DevI/O. **Obligatoire.** | aucune |
| `sharedAccessName` | Nom de la stratégie d'accès partagé du hub (par exemple `iothubowner`), pour l'enregistrement par le registre du hub. | aucune |
| `sharedAccessKey` | Clé de cette stratégie. Avec un `deviceId` fixe et sans `registerDevices`, clé de l'équipement IoT Hub. | aucune |
| `storeLocation` | Active l'authentification par certificat X.509 et désigne le magasin Windows : `CurrentUser` ou `LocalMachine`. Toute autre valeur non vide donne `CurrentUser`. | aucune (clé symétrique) |
| `idScope` | Étendue d'ID (ID Scope) du service de provisionnement. | aucune |
| `enrollmentGroupSharedAccessKey` | Clé du groupe d'inscription du DPS (authentification par clé symétrique). | aucune |
| `serviceUri` | Point d'accès du DPS. | `global.azure-devices-provisioning.net` |
| `dpsProtocol` | Transport vers le DPS, mêmes valeurs que `protocol`. | valeur de `protocol` |

### 4. Identité des équipements IoT Hub

Un équipement DevI/O n'est publié que par un client IoT Hub qui porte **exactement son nom**. Deux configurations sont possibles.

#### Un équipement IoT Hub par équipement DevI/O

`deviceId` contient `$` (par exemple `$EquipmentName`) et `registerDevices="true"`. À la fin de la création des données, le module enregistre chaque équipement DevI/O dans le hub, sous son nom, puis crée son client. La méthode d'enregistrement dépend des attributs renseignés, dans cet ordre :

| Méthode | Attributs | Fonctionnement |
|---|---|---|
| DPS, clé symétrique | `idScope` et `enrollmentGroupSharedAccessKey` | La clé de l'équipement est dérivée de la clé du groupe d'inscription et du nom de l'équipement. Le hub est celui attribué par le DPS. |
| DPS, certificat X.509 | `idScope` et `storeLocation` | Le certificat de l'équipement est cherché dans le magasin (voir « Certificats X.509 »). |
| Registre du hub | `hostName`, `sharedAccessName`, `sharedAccessKey` ; `storeLocation` pour une connexion par certificat | Si l'équipement existe dans le hub, le module utilise sa clé primaire (ou le certificat). Sinon, il le crée avec des clés symétriques générées. |

Sans aucun de ces attributs, l'équipement n'est pas enregistré (« sharedAccessKey value not found » dans le journal). Une inscription DPS qui n'aboutit pas à l'état `Assigned` est retentée.

-   Un échec d'enregistrement est retenté après 1 s, 1 s, 2 s, 4 s, 8 s, 16 s, 32 s, puis toutes les 60 s.
-   Un équipement DevI/O dont toutes les données ont un nom commençant par `_` n'est pas enregistré (« No data found »).
-   Avec `registerServer` (vrai par défaut), l'équipement des variables internes du serveur est enregistré de la même façon, sous le nom donné par `server`.

**Remarque** : avec `storeLocation`, un équipement créé par le registre du hub reçoit tout de même des clés symétriques générées.

#### Une identité fixe

`deviceId` est un nom fixe et `registerDevices` vaut `false`. Au démarrage, le module crée un seul client sous ce nom, authentifié par `sharedAccessKey` (clé de l'équipement IoT Hub) ou par certificat X.509 avec `storeLocation`.

**Attention** : dans cette configuration, seules les données de l'équipement DevI/O qui porte le nom `deviceId` sont publiées (par exemple les variables internes du serveur si `deviceId` est égal à `server`). Les valeurs des autres équipements ne sont pas envoyées. Pour publier tous les équipements, utiliser un `deviceId` contenant `$` avec `registerDevices="true"`.

**Remarque** : avec un `deviceId` contenant `$` et sans `registerDevices`, aucun client n'est créé et rien n'est publié.

#### Certificats X.509

-   Le certificat est cherché dans le magasin **Personnel** (`My`) de `storeLocation`, par le nom de sujet égal au nom de l'équipement IoT Hub. Il doit y en avoir exactement un.
-   La clé privée doit être accessible au compte qui exécute DevI/O `[à confirmer]`.
-   Avec une identité fixe, si le certificat est introuvable, le module ne démarre pas (« no certificate found for device ... »).
-   Le multiplexage AMQP (`connectionPooling`) ne s'applique pas aux équipements authentifiés par certificat.

### 5. Publication, reconnexion et traces

**Enregistrement des équipements :**

| Attribut | Description | Valeur par défaut |
|---|---|---|
| `registerDevices` | Enregistre chaque équipement DevI/O dans le hub (étape 4). | `false` |
| `registerServer` | Enregistre aussi l'équipement des variables internes du serveur, sous le nom `server`. | `true` |

**Publication :**

| Attribut | Description | Valeur par défaut |
|---|---|---|
| `period` | Période de publication, en millisecondes. | 45 |
| `maxValuesPerMessage` | Nombre maximal de valeurs traitées par paquet, pour un équipement. Les valeurs d'un paquet sont réparties dans les messages selon le modèle (voir « Regroupement des valeurs »). | 2000 |
| `bTrueFalse` | `true` : les booléens sont publiés `true`/`false`. `false` : ils sont publiés `1`/`0`. | `false` |
| `subscribeToReceive` | `true` : réception des messages Cloud To Device par abonnement (sauf en `Http1`). `false` : réception par interrogation continue. Sans script `CloudToDevice`, aucun message n'est reçu. | `false` |

**Reconnexion :**

| Attribut | Description | Valeur par défaut |
|---|---|---|
| `reconnectPeriod` | Période, en secondes, de la temporisation de reconnexion, armée quand un client perd sa connexion. À chaque échéance, le client est recréé et rouvert. 0 : pas de reconnexion par le module. | 60 |
| `autoReset` | `true` : la temporisation se répète jusqu'à la reconnexion. `false` : une seule tentative, jusqu'au prochain changement d'état de la connexion. | `false` |
| `retryTimeout` | Délai maximal, en secondes, d'une opération du client IoT Hub. | 10 |
| `noRetry` | `true` : les nouvelles tentatives internes du SDK Azure sont désactivées ; seule la reconnexion du module s'applique. | `true` |
| `maxRetry` | Nombre de tentatives de reconnexion échouées après lequel l'équipement est supprimé puis enregistré de nouveau. 0 : jamais. | 0 |

**Multiplexage AMQP :**

| Attribut | Description | Valeur par défaut |
|---|---|---|
| `connectionPooling` | Les équipements partagent des connexions AMQP au lieu d'une connexion chacun. Sans effet avec MQTT, `Http1` ou `storeLocation` (le journal l'indique au démarrage). | `false` |
| `maxPoolSize` | Nombre de connexions du groupe, de 1 à 65535. 0 ou une valeur hors bornes : valeur par défaut du SDK Azure. | 0 |

**Traces :**

| Attribut | Description | Valeur par défaut |
|---|---|---|
| `logFlush` | Écrit chaque trace immédiatement dans le fichier de journal. | `false` |
| `dataMapping` | Écrit les traces de correspondance entre données DevI/O et équipements dans un journal à part (`DevIOIoTHubServerDataMapping_...log`). | `false` |

`period`, `reconnectPeriod`, `retryTimeout` et `maxValuesPerMessage` doivent être des entiers positifs : une autre valeur empêche le démarrage du module.

### 6. Modèles de message

Chaque élément `Model` définit un message. Son attribut `name` indique quand il est envoyé :

| `name` | Envoi |
|---|---|
| `data` | À chaque publication de valeurs. |
| `registerEqt` | À l'enregistrement de l'équipement, au démarrage ou après l'ajout de l'équipement. |
| `unregisterEqt` | À la suppression de l'équipement de la configuration et à l'arrêt du serveur DevI/O. |

Les messages `registerEqt` et `unregisterEqt` ne sont associés à aucune donnée.

| Élément ou attribut | Description |
|---|---|
| `name` | Nom du modèle. **Obligatoire.** |
| `filterKey` | Paramètre d'équipement recherché dans les paramètres de l'équipement DevI/O. |
| `filterValue` | Valeur attendue après `filterKey`, séparée par une espace. Vide : seule la présence de `filterKey` est testée. |
| `DeviceToCloudMessage` | Objet JSON du message, avec des variables (voir « Variables »). **Un seul par modèle, obligatoire.** |
| `Date` | `format` : `ISO`, `UNIX` ou un gabarit de variables ; `msSeparator` : séparateur des millisecondes en `ISO` (`.` par défaut). |
| `DeviceToCloudMessageProperties` | Propriétés du message : éléments `Property` avec `name` et `value`. `value` est une constante ou une seule variable (`$Date`). |
| `Ignore equipmentName="..."` | Dans un modèle : l'équipement nommé n'utilise pas ce modèle. |

**Choix du modèle** : plusieurs modèles peuvent porter le même nom. Pour chaque équipement, le module retient le premier, dans l'ordre du fichier, qui n'exclut pas l'équipement et dont le filtre correspond. Sans modèle retenu, l'équipement ne publie pas de message de ce type.

**Remarque** : `filterKey` et `filterValue` sont des expressions régulières. La valeur n'est pas délimitée à droite : `filterValue="PUMP"` retient aussi `PUMP2`.

**Le module ne démarre pas** si un modèle n'a pas de nom, n'a pas de `DeviceToCloudMessage` ou en a plusieurs, ou si son contenu n'est pas un objet JSON valide.

#### Variables

Une variable s'écrit entre guillemets, comme une valeur (`"$Value"`) ou comme un nom de propriété (`"$DataName"`). Dans le message, elle est remplacée par une valeur du type indiqué : `"$Value"` donne un nombre pour une donnée numérique.

| Variable | Type | Description |
|---|---|---|
| `$EquipmentName` | Texte | Nom de l'équipement |
| `$EquipmentAddress` | Texte | Adresse de l'équipement |
| `$EquipmentParameters` | Texte | Paramètres de l'équipement |
| `$BlocName` | Texte | Nom du bloc (vide sans bloc) |
| `$DataName` | Texte | Nom de la donnée |
| `$DataAddress` | Texte | Adresse de la donnée |
| `$Value` | Selon la donnée | Valeur (voir « Valeurs publiées ») |
| `$State` | Entier | Statut DevI/O de la valeur |
| `$Timestamp` | Entier | Horodatage de la valeur, en millisecondes depuis le 01/01/1970 |
| `$Date` | Texte | Horodatage de la valeur au format de l'élément `Date` |
| `$Year`, `$Month`, `$Day`, `$Hours`, `$Minutes`, `$Seconds`, `$Millisecs` | Entier | Composantes de l'horodatage de la valeur |
| `$Now` | Entier | Heure d'envoi, en millisecondes depuis le 01/01/1970 (UTC) |
| `$NowISO` | Texte | Heure d'envoi au format ISO (UTC), avec le séparateur `msSeparator` |
| `$ServerName` | Texte | Nom du poste |
| `$ServerVersion` | Texte | Version du serveur DevI/O |
| `$ObjectType` | Entier | Type de la donnée (voir tableau suivant) |
| `$ObjectTypeName` | Texte | Libellé du type de la donnée |
| `$Type` | Entier | Sens : 0 entrée, 2 entrée-sortie ; les sorties DevI/O sont transmises comme entrée-sortie |
| `$IsHisto` | Booléen | Donnée historisée |
| `$HistoValue` | Booléen | Valeur issue d'un historique |
| `$RecordType` | Entier | Type d'enregistrement d'historique |
| `$Alarm` | Booléen | Enregistrement de type alarme |
| `$Family` | Entier | Famille de la donnée |
| `$Internal` | Booléen | Variable interne DevI/O (famille 254) |
| `$AlarmFamily` | Booléen | Famille d'alarme (famille 253) |

| `$ObjectType` | `$ObjectTypeName` |
|---|---|
| 0 | `bool` |
| 1 | `byte` |
| 2 | `char` |
| 3 | `ushort` |
| 4 | `short` |
| 5 | `int` |
| 6 | `uint` |
| 7 | `ulong` |
| 8 | `long` |
| 9 | `float` |
| 10 | `double` |
| 11 | `string` |
| 12 | `day_time` |
| 13 | `array` |

**Format de date** (`Date format`) :

| Format | Résultat |
|---|---|
| `ISO` | `2026-12-09T10:30:45.123Z` (séparateur `msSeparator`) |
| `UNIX` | Secondes depuis le 01/01/1970 |
| Gabarit | Texte libre dont les variables `$Year`, `$Month`, `$Day`, `$Hours`, `$Minutes`, `$Seconds`, `$Millisecs` sont remplacées |

**Remarque** : déclarer l'élément `Date` dans chaque modèle. Sans lui, `$Date` est vide et `$NowISO` n'a pas de séparateur avant les millisecondes.

#### Transformer une variable texte

```
$Variable<sep>motif<sep>remplacement<sep>[option]
```

-   `<sep>` est un caractère quelconque, le même trois fois.
-   `motif` est une expression régulière ; `remplacement` peut reprendre les groupes capturés.
-   `option` : absente, première occurrence seulement ; `g`, toutes les occurrences ; un nombre, ce nombre d'occurrences.

Exemple : `"$EquipmentName/_/-/g"` remplace tous les `_` du nom de l'équipement par `-`.

#### Regroupement des valeurs

Les valeurs d'un même paquet sont regroupées dans un même message quand elles ont les mêmes valeurs pour les variables du modèle placées **en valeur** parmi les suivantes : `$EquipmentName`, `$EquipmentAddress`, `$EquipmentParameters`, `$BlocName`, `$DataName`, `$DataAddress`, `$Timestamp`, `$Date`, `$ServerName`, `$ServerVersion`, `$RecordType`, `$HistoValue`, `$Alarm`, `$Internal`, `$Family`, `$AlarmFamily`, `$ObjectTypeName`. Les valeurs issues d'écritures de blocs différentes ne sont jamais regroupées dans un même message.

| Modèle | Messages obtenus |
|---|---|
| `{"equipment":"$EquipmentName","data":{"$DataName":"$Value"}}` | Un message par équipement (et par écriture de bloc), avec les données dans `data` |
| `{"equipment":"$EquipmentName","data":"$DataName","value":"$Value"}` | Un message par donnée |
| `{"equipment":"$EquipmentName","ts":"$Timestamp","data":{"$DataName":"$Value"}}` | Un message par horodatage |

#### Valeurs publiées

| Type DevI/O | Valeur JSON |
|---|---|
| Booléen | `1`/`0`, ou `true`/`false` avec `bTrueFalse` |
| Entiers | Nombre entier |
| Réels | Nombre ; une valeur non finie (infinie ou NaN) n'est pas publiée |
| Chaîne | Texte |
| Tableau de caractères | Objet JSON si le contenu en est un, sinon texte |
| Tableau d'un autre type | Tableau JSON |

Chaque message est envoyé avec le type de contenu `application/json` et l'encodage `utf-8`.

### 7. Recevoir des messages Cloud To Device

Les messages reçus sont traités par le script Lua de l'élément `CloudToDevice/Script`. Sans script, le module ne reçoit aucun message.

-   Le message doit être un objet JSON. Il est fourni au script dans la table globale `incoming_message`.
-   Le texte du message est décodé en ASCII : les caractères accentués ne sont pas conservés `[à confirmer]`.
-   `print(...)` et `out(...)` écrivent dans le journal du module (« LUA print : ... »).

**Fonctions disponibles :**

```lua
DevIO.writeData(equipmentName, dataArray, update)
DevIO.writeBloc(equipmentName, blocName, dataArray, writeState, update)
```

| Paramètre | Description |
|---|---|
| `equipmentName` | Nom de l'équipement DevI/O. L'équipement doit être enregistré dans le module. |
| `blocName` | Nom du bloc (`writeBloc`). |
| `dataArray` | Table d'éléments `{dataName = "...", dataValue = ...}`. `dataValue` est un nombre, un booléen ou un texte. |
| `writeState` | `true` : écrit aussi 1 dans la donnée `_State` du bloc (`writeBloc`). |
| `update` | Transmis inversé au serveur comme indicateur « sans événement » : `true`, l'écriture génère ses événements ; `false` ou absent, elle n'en génère pas `[à confirmer : effet sur les clients]`. |

**Exemple** : écrire les données reçues dans `{"equipment":"EQ1","value":{"arg":{"CONSIGNE":20}}}` :

```lua
local dataArray = {}
for k, v in pairs(incoming_message.value.arg) do
  table.insert(dataArray, {dataName = k, dataValue = v})
end
DevIO.writeData(incoming_message.equipment, dataArray, false)
```

**Écritures possibles :**

-   Les données en entrée seule ne sont pas écrites.
-   Booléens, entiers, réels, chaînes et tableaux de caractères sont écrits. Les tableaux d'un autre type ne sont pas modifiés.
-   Un nom de donnée inconnu est ignoré sans message.

### 8. Exclure des données ou des équipements

| Élément | Effet |
|---|---|
| `<Ignore name="..." path="..."/>` | Les données dont le nom correspond à `name` et dont le chemin OPC du groupe correspond à `path` (`.*` par défaut, format du chemin `[à confirmer]`) ne sont pas publiées. Ce sont des expressions régulières, appliquées au texte entier. |
| `<IgnoreEquipment equipmentName="..."/>` | L'équipement nommé (nom exact) n'est pas enregistré dans le hub et n'envoie ni `registerEqt` ni `unregisterEqt`. |
| `<Ignore equipmentName="..."/>` dans un `Model` | Le modèle n'est pas utilisé pour cet équipement. |

Plusieurs éléments de chaque sorte peuvent être déclarés. Le modèle livré exclut l'équipement `MODEL` et les variables internes `_CNX`, `_CNX_CMD`, `_DATA_UPDATED`, `_HISTO_PENDING`, `_SERVER_WATCHDOG`.

**Remarque** : une donnée exclue par `Ignore` peut encore être écrite par un message Cloud To Device.

## Détails techniques

### Noms des données

Le nom publié (`$DataName`) est le nom de la donnée, sans les niveaux de l'arborescence OPC (`Blocks`, `Data`, `Input`, `Output`, `IO`, `Logs`, `Files`, `Variables`…). Le nom du bloc est fourni à part par `$BlocName`. Les noms courts OPC (`-OPCSH`) donnent les mêmes noms.

### États de connexion

Chaque changement d'état d'un client est écrit dans le journal : « connection status of `<équipement>` changed to `<état>` {`<raison>`} ».

| État | Signification |
|---|---|
| `Connected` | Le client est connecté. La temporisation de reconnexion est arrêtée. |
| `Disconnected_Retrying` | Déconnecté, nouvelle tentative en cours par le SDK Azure. |
| `Disconnected` | Déconnecté. La temporisation de reconnexion du module est armée. |
| `Disabled` | Client fermé, ou équipement désactivé dans le hub. |

| Raison | Signification |
|---|---|
| `Connection_Ok` | Connexion établie |
| `Communication_Error` | Erreur de communication |
| `Bad_Credential` | Identifiants refusés |
| `Expired_SAS_Token` | Jeton d'accès expiré |
| `Device_Disabled` | Équipement supprimé ou désactivé dans le hub |
| `Retry_Expired` | Délai de nouvelle tentative du SDK dépassé |
| `No_Network` | Pas de réseau |
| `Client_Close` | Fermeture du client |

Tant qu'aucun client n'est connecté, rien n'est publié : les valeurs restent en file d'attente en mémoire.

## FAQ et dépannage

### Problèmes courants

**Le module ne démarre pas.**
Le fichier `DevioIoTHubServer.xml` est absent du dossier du projet et du dossier `Bin`, ou il est invalide : `deviceId` ou `protocol` absent, valeur non numérique pour `period`, `reconnectPeriod`, `retryTimeout` ou `maxValuesPerMessage`, modèle incorrect. Le journal du module indique la cause (« parseConfigFile : ... », « parseModel : ... », « parseMessageTemplate : json format error ... »).

**Aucun message n'arrive dans Azure.**
Vérifier dans l'ordre :
-   `-IOTHUB` figure dans les arguments du serveur, et le journal du serveur indique « Loading DevIOIoTHubServer.dll » ;
-   les données ont la case **Serveur OPC** cochée ;
-   un client IoT Hub porte le nom de l'équipement : `deviceId` contenant `$` avec `registerDevices="true"`, ou identité fixe égale au nom de l'équipement (voir étape 4) ;
-   le client est connecté (« changed to Connected » dans le journal) ;
-   un modèle `data` est retenu pour l'équipement (nom, filtre, `Ignore`).

**Le transport n'est pas celui attendu.**
`protocol` est sensible à la casse : `amqp` ou `mqtt` en minuscules donnent `Http1`. Le journal affiche au démarrage la valeur lue, pas le transport retenu.

**Les messages contiennent un message par donnée au lieu d'un message groupé.**
Le modèle place `$DataName` en valeur. Le placer en nom de propriété : `{"$DataName":"$Value"}` (voir « Regroupement des valeurs »).

**Les booléens sont publiés 1/0.**
C'est la valeur par défaut. Mettre `bTrueFalse="true"` pour obtenir `true`/`false`.

**Erreur d'authentification (`Bad_Credential`).**
Vérifier `hostName` et la clé : clé de la stratégie du hub pour l'enregistrement par le registre, clé de l'équipement pour une identité fixe, clé du groupe d'inscription pour le DPS.

**Certificat introuvable (« no certificate found for device ... »).**
Le certificat doit être dans le magasin **Personnel** de `storeLocation`, avec un sujet égal au nom de l'équipement IoT Hub, et être le seul à correspondre.

**L'équipement n'est pas enregistré (« No data found »).**
Toutes ses données publiées ont un nom commençant par `_`. Publier au moins une autre donnée de l'équipement.

**Les commandes Cloud To Device sont sans effet.**
Le fichier n'a pas de script `CloudToDevice`, le message n'est pas un objet JSON, l'équipement ou la donnée n'existe pas, ou la donnée est en entrée seule. Ajouter des `print` dans le script pour suivre son exécution.

**Reconnexions en boucle.**
Vérifier l'accès réseau vers Azure et le transport (un pare-feu peut bloquer AMQP ou MQTT en TCP : essayer `Amqp_ws` ou `Mqtt_ws`). Régler `reconnectPeriod`, `autoReset` et `maxRetry`.

### Diagnostic

-   **Journal du serveur DevI/O** : chargement du module (« Loading DevIOIoTHubServer.dll ») ou échec (« Error loading DevIOIoTHubServer.dll »).
-   **Journal du module** : dossier `log` au même niveau que `Bin`, fichiers `DevIOIoTHubServer_<horodatage>_<n>.log`. Un nouveau fichier est ouvert toutes les 65 536 lignes. Au démarrage, le journal affiche le fichier chargé et la configuration effective.
-   **Niveau de trace** : réglé par **Log OPC Classic** (`-OPCLOG`) :

| Niveau | Traces |
|---|---|
| 0 ou 1 | Début des messages JSON (30 premiers caractères) |
| 2 | Messages JSON complets, propriétés des messages |
| 3 | Sections critiques |
| 4 | Correspondance des données et informations complémentaires |
| 5 | Niveau 4, plus les traces internes du SDK Azure (niveau Informational), préfixées par « sdk : » |
| 6 | Niveau 5, plus le détail des échanges du SDK Azure (niveau Verbose) |
| 7 | Toutes les traces |

| Message (journal du module) | Signification |
|---|---|
| `parseConfigFile : ... is not a valid xml file` | Fichier de configuration introuvable ou illisible |
| `parseConfigFile : deviceId value not found` / `protocol value not found` | Attribut obligatoire absent |
| `parseMessageTemplate : json format error ...` | `DeviceToCloudMessage` n'est pas du JSON valide |
| `registerEquipment : register device ... faulted ...` | Échec d'enregistrement par le registre du hub, retenté |
| `ProvisioningCallback : device ... not assigned<...>` | Inscription DPS non aboutie, retentée |
| `ProvisioningCallback : device ... registered to <...>` | Inscription DPS réussie, avec le hub attribué |
| `connectionStatusCallback : connection status of ... changed to ...` | Changement d'état de connexion |
| `reconnectionCallback : maxRetry ... reached ...` | `maxRetry` atteint : l'équipement est recréé |
| `sendEvent : exception on sendEvent ...` | Échec d'envoi d'un message |
| `receivedMessage : json format error ...` | Message reçu qui n'est pas du JSON |
| `processReceivedMessage : LUA ... failed ...` | Erreur dans le script Lua |

## Annexes et références utiles

-   [Variables internes](../../Annexes/variables-internes.md) : variables du groupe `Server`
-   [Statuts DevI/O](../../Annexes/statuts.md) : valeurs de `$State`
-   [Serveur OPC UA DevIOOpcUAServer](DEVIOOPCUAServer.md) : options OPC communes
-   [Disponibilité des modules](../../disponibilite.md)
-   Documentation Azure IoT Hub et Device Provisioning Service (Microsoft)
