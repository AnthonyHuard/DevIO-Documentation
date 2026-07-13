# DEVIOMQTTServer

## Introduction

L'interface applicative **DEVIOMQTTServer** permet de configurer une passerelle MQTT pour les échanges entre équipements Dev I/O et un broker MQTT.
Elle est notemment utile lorsqu'un serveur Dev I/O a besoin de partager tout ou une partie de ses informations vers un ou plusieurs autres serveurs Dev I/O 
— les Dev I/O distants utiliseront alors l'interface d'échange **DeIOIEJSONMqtt**.

---

## Activation de l'interface applicative

??? question "Comment déclarer l'interface applicative ?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**
    2.  Réaliser l'**import base binaire** si nécessaire
    3.  Basculer le projet en **lecture/écriture**
    4.  Cliquer-droit sur **Serveur**, puis **Propriétés...**

    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."

    Dans l'onglet **MQTT**, cochez **Activation du serveur MQTT** ou renseignez ``-MQTT`` dans les arguments additionnels.

---

## Configuration des données et équipements dans Dev I/O

Les données utilisables par MqttServer doivent être configurées pour utiliser le **Serveur OPC** (case à cocher dans les propriétés de la donnée).

Pour filtrer les messages par équipement, les paramètres de l'équipement doivent contenir les clés attendues par `filterKey` / `filterValue`. Par exemple, un équipement avec le paramètre `-CLIENTID 111` sera ciblé par `filterKey="-CLIENTID"` et `filterValue="111"` dans le modèle correspondant.

---

## Fichier de configuration : DevIOMqttServer.xml

Toute la configuration du module est portée par un fichier XML nommé **DevIOMqttServer.xml**, à placer dans le répertoire des fichiers exécutables de Dev I/O (`../DevIO/Bin`). Un fichier modèle **Model_DevIOMqttServer.xml** est disponible dans ce même dossier.

La structure du fichier suit ce squelette :

```xml
<?xml version="1.0" encoding="utf-8"?>
<DevIOMqttServer server="DevIOMQTTServer" user="" password="" hostname="" port="" clientId=""
                 cleanSession="false" minInterval="60" maxInterval="60" ack="false"
                 keepaliveInterval="30" logFlush="false" websockets="false">

  <Model name="data" filterKey="" filterValue="" publishTopic="" qos="1">
    <PublishMessage><![CDATA[ { } ]]></PublishMessage>
    <Date format="" msSeparator=""/>
    <Ignore equipmentName="" />
  </Model>

  <Model name="registerEqt" publishTopic="" qos="1"> ... </Model>
  <Model name="unregisterEqt" publishTopic="" qos="1"> ... </Model>
  <Model name="connected" publishTopic="" qos="0" PoD=""> ... </Model>
  <Model name="closing" publishTopic="" qos="0" PoD=""> ... </Model>

  <LastWill topic="" qos=""> [JSON] </LastWill>

  <SubscribeTopics>
    <Topic type="Discovery" name="" qos=""/>
    <Topic type="Commands" name="" qos="">
      <Script>[script LUA]</Script>
    </Topic>
  </SubscribeTopics>

  <Ignore name="" />

</DevIOMqttServer>
```

Les éléments `Model > PublishMessage` et `Model > Date` sont **obligatoires**. Les éléments `SubscribeTopics` et `Ignore` (au niveau racine) sont **optionnels**.

---

### Paramètres de connexion (`<DevIOMqttServer>`)

#### Connexion au broker

| Attribut                   | Description                                                                                                  | Défaut  |
|----------------------------|--------------------------------------------------------------------------------------------------------------|---------|
| `hostname`                 | Adresse du broker MQTT (ex. `localhost`, `mqtt.example.com`).                                               |         |
| `port`                     | Port de connexion (par défaut `1883`, ou `8883` en TLS).                                                    |         |
| `clientId`                 | Identifiant unique du client MQTT.                                                                           |         |
| `user`                     | Nom d'utilisateur pour l'authentification (laisser vide si non requis).                                     |         |
| `password`                 | Mot de passe pour l'authentification (laisser vide si non requis).                                          |         |
| `endpoint`                 | URI de connexion complet vers le broker (utilisé notamment pour WebSockets ou configurations avancées).     |         |
| `websockets`               | Active le protocole WebSocket pour la connexion.                                                             | `false` |
| `cleanSession`             | Si `false`, les abonnements et messages en attente sont conservés entre les sessions.                        | `false` |
| `keepaliveInterval`        | Intervalle de keep-alive MQTT (en secondes).                                                                 | `30`    |
| `minInterval`              | Intervalle minimal (en secondes) entre deux tentatives de reconnexion. Doublé à chaque échec.               | `60`    |
| `maxInterval`              | Intervalle maximal (en secondes) entre deux tentatives de reconnexion.                                       | `60`    |
| `ack`                      | Désactive l'acquittement automatique des messages. Par défaut, l'acquittement est envoyé avant le traitement des données. | `false` |
| `connectTimeout`           | Durée maximale (en secondes) pour établir une connexion.                                                     |         |

#### Certificats TLS

| Attribut                   | Description                                                                                              |
|----------------------------|----------------------------------------------------------------------------------------------------------|
| `certStore`                | Chemin vers le répertoire contenant les certificats (vide si TLS non requis).                           |
| `caCertificate`            | Nom du fichier PEM du certificat racine (sans extension), situé dans `certStore`.                       |
| `clientCertificate`        | Nom du fichier PEM du certificat client (sans extension), situé dans `certStore`.                       |
| `clientPrivateKey`         | Nom du fichier PEM de la clé privée client (sans extension), situé dans `certStore`.                    |
| `clientPrivateKeyPassword` | Mot de passe de la clé privée (à chiffrer via DevIOPasswordEncryption).                                 |

#### Fonctionnement du module

| Attribut              | Description                                                                                      | Défaut            |
|-----------------------|--------------------------------------------------------------------------------------------------|-------------------|
| `server`              | Nom relatif du module MqttServer, pour différencier plusieurs Dev I/O sur le même broker.       | `DevIOMQTTServer` |
| `period`              | Période de consolidation des événements de changement de valeurs (en ms).                        | `45`              |
| `maxValuesPerMessage` | Limite le nombre de valeurs incluses dans un même message (la taille en octets dépend du modèle). | `2000`            |
| `logFlush`            | Force l'écriture immédiate de chaque entrée de log, pour consultation en temps réel.            | `false`           |

---

### Script de connexion dynamique (`<DevIOMqttServer.Script>`)

Cet élément permet de spécifier un script **LUA** pour calculer dynamiquement les paramètres de connexion lorsqu'ils ne sont pas connus à l'avance (par exemple, un `user` ou `password` dérivé d'une clé secrète). Les attributs déclarés sur l'élément sont accessibles comme variables LUA dans le script. Le script doit retourner un tableau associatif contenant les attributs à initialiser.

```xml
<DevIOMqttServer.Script key="xxxx" device="TestDevIOGW"><![CDATA[
  local sha256 = require("sha256")
  local base64 = require("base64")
  local user = key..'/'..device
  return { user = user,
           password = sha256.hmac_sha256(base64.decode(key)) }
]]></DevIOMqttServer.Script>
```

---

### Modèles de publication (`<Model>`)

Chaque modèle définit le format d'un message publié vers le broker, selon un type d'événement.

#### Types de modèles

| `name`          | Déclencheur                                                                                                          |
|-----------------|----------------------------------------------------------------------------------------------------------------------|
| `data`          | Publication des données de mesure. **Obligatoire.** `filterKey` / `filterValue` permettent d'associer différents modèles à différents équipements. |
| `registerEqt`   | Publication lors de l'ajout d'un équipement dans Dev I/O (au démarrage ou à chaud).                                 |
| `unregisterEqt` | Publication lors de la suppression d'un équipement dans Dev I/O.                                                     |
| `connected`     | Publication lors de la connexion du serveur Dev I/O au broker.                                                       |
| `closing`       | Publication lors de la déconnexion volontaire du serveur Dev I/O.                                                    |

#### Attributs du modèle

| Attribut        | Description                                                                                                          |
|-----------------|----------------------------------------------------------------------------------------------------------------------|
| `filterKey`     | Nom du paramètre d'équipement permettant de sélectionner ce modèle (optionnel).                                     |
| `filterValue`   | Valeur attendue du paramètre ci-dessus pour déclencher ce modèle (optionnel).                                       |
| `publishTopic`  | Topic MQTT de publication. Supporte les wildcards (voir tableau). Exemples : `devio/data`, `devio/data/$EquipmentName`, `devio/data/$EquipmentName/$DataName`. |
| `qos`           | Qualité de service MQTT (0, 1 ou 2).                                                                                 |

#### Exemples de modèles

```xml title="data"
<Model name="data" filterKey="-CLIENTID" filterValue="111"
       publishTopic="jsonMQTT/read/$EquipmentName" qos="1" ignoreOnError="true">
  <PublishMessage>{ "eq":"$EquipmentName", "data":[{ "name":"$DataName", "value":"$Value", "time":"$Timestamp" }] }</PublishMessage>
  <Date format="ISO" msSeparator="."/>
  <Ignore equipmentName="MODEL" />
</Model>
```

```xml title="registerEqt"
<Model name="registerEqt" publishTopic="jsonMQTT/registerEqt" qos="1">
  <PublishMessage>{ "eq":"$EquipmentName" }</PublishMessage>
  <Date format="ISO" msSeparator="."/>
  <Ignore equipmentName="MODEL" />
</Model>
```

```xml title="connected"
<Model name="connected" publishTopic="jsonMQTT/connected" qos="0" PoD="10">
  <PublishMessage>{"timestamp":"$NowISO","server":"$ServerName","connected":"true"}</PublishMessage>
  <Date format="ISO" msSeparator="."/>
</Model>
```

```xml title="closing"
<Model name="closing" publishTopic="jsonMQTT/connected" qos="0" PoD="10">
  <PublishMessage>{"timestamp":"$NowISO","server":"$ServerName","connected":"false"}</PublishMessage>
  <Date format="ISO" msSeparator="."/>
</Model>
```

#### PublishMessage

Le corps du message est un JSON valide, décrit dans la balise `<PublishMessage>`. Les valeurs fixes et les wildcards (voir tableau ci-dessous) peuvent y être combinées librement. Le contenu doit être encapsulé dans une section `<![CDATA[...]]>` pour éviter les conflits avec la syntaxe XML.

Lorsqu'un tableau JSON est présent dans le message, plusieurs données peuvent être accumulées dans un même message. Sans tableau, la dernière valeur écrase la précédente sur la période de consolidation définie par `period`. Un message est généré par combinaison des champs marqués comme « clé de message » dans le tableau des wildcards.

#### Format de date (`<Date>`)

```xml
<Date format="ISO" msSeparator="."/>
```

L'attribut `format` accepte : `ISO` (AAAA-MM-JJThh:mi:ss.msZ), `UNIX` (secondes depuis le 01/01/1970 UTC), ou un format construit à partir des variables `$Year`, `$Month`, `$Day`, `$Hours`, `$Minutes`, `$Seconds`, `$Millisecs`, `$Timestamp`. L'attribut `msSeparator` est optionnel et ne s'applique qu'au format ISO.

---

### Last Will and Testament (`<LastWill>`)

Le **Last Will** est le message que le broker publiera automatiquement si Dev I/O se déconnecte de manière inattendue (perte réseau, arrêt inopiné du service). Seule la variable `$ServerName` est utilisable dans ce message, car il est enregistré au moment de la connexion.

```xml
<LastWill topic="jsonMQTT/connected" qos="1">
  {"connected":"false","server":"$ServerName","lastWill":"true"}
</LastWill>
```

---

### Souscriptions (`<SubscribeTopics>`)

`SubscribeTopics` définit les topics sur lesquels le module écoute les messages entrants. Plusieurs éléments `<Topic>` sont autorisés.

```xml
<SubscribeTopics>
  <Topic type="Discovery" name="jsonMQTT/discover/request" qos="1"/>
  <Topic type="Commands" name="jsonMQTT/write" qos="1">
    <Script>[script LUA]</Script>
  </Topic>
</SubscribeTopics>
```

L'attribut `type` distingue deux usages :

- **`Discovery`** : traitement des demandes d'auto-découverte.
- **`Commands`** : traitement des demandes d'écriture de données.

Le script LUA associé à un topic `Commands` reçoit le message entrant dans la variable `incoming_message` et dispose de deux fonctions d'écriture :

- `DevIO.writeData(equipmentName, dataArray, update)` — écriture d'une ou plusieurs données.
- `DevIO.writeBloc(equipmentName, blocName, dataArray, writeState, update)` — écriture d'un bloc de données.

!!! info "Topics par défaut"
    Si aucune configuration n'est présente côté JSONMQTT, les demandes d'auto-découverte arrivent sur `jsonMQTT/discover/request` et les demandes d'écriture sur `jsonMQTT/write`.

---

### Exclusions (`<Ignore>`)

L'élément `<Ignore>` permet d'exclure une donnée des actions de lecture/écriture. Plusieurs éléments `Ignore` peuvent être déclarés.

```xml
<Ignore name="nom_de_la_donnee" />
```

!!! warning
    Pour que les connexions/déconnexions distantes fonctionnent correctement entre l'interface MqttServer et l'IE JSONMQTTV2, la donnée `_CNX` **ne doit pas** être ignorée.

---

### Wildcards

Les wildcards suivants peuvent être utilisés dans les topics (`publishTopic`) et dans les corps de messages (`PublishMessage`).

| Variable               | Description                                                               | Type         | Dans topic | Dans message |
|------------------------|---------------------------------------------------------------------------|--------------|:----------:|:------------:|
| `$Year`                | Année                                                                     | Int          | ❌         | ✅           |
| `$Month`               | Mois                                                                      | Int          | ❌         | ✅           |
| `$Day`                 | Jour                                                                      | Int          | ❌         | ✅           |
| `$Hours`               | Heure                                                                     | Int          | ❌         | ✅           |
| `$Minutes`             | Minutes                                                                   | Int          | ❌         | ✅           |
| `$Seconds`             | Secondes                                                                  | Int          | ❌         | ✅           |
| `$Millisecs`           | Millisecondes                                                             | Int          | ❌         | ✅           |
| `$Timestamp`           | Millisecondes depuis le 01/01/1970 UTC                                    | Int          | ✅         | ✅           |
| `$Date`                | Format de date défini dans `<Date>`                                       | Str          | ✅         | ✅           |
| `$Now`                 | Timestamp actuel (secondes)                                               | Int          | ❌         | ✅           |
| `$NowISO`              | Horodatage ISO 8601                                                       | Str          | ❌         | ✅           |
| `$Value`               | Valeur de la donnée                                                       | Selon donnée | ❌         | ✅           |
| `$State`               | Statut de la donnée                                                       | Int          | ❌         | ✅           |
| `$ObjectType`          | Type de la donnée                                                         | Int          | ❌         | ✅           |
| `$Type`                | Type d'accès à la donnée                                                  | Int          | ❌         | ✅           |
| `$EquipmentName`       | Nom de l'équipement                                                       | Str          | ✅         | ✅           |
| `$EquipmentParameters` | Paramètres de l'équipement                                                | Str          | ✅         | ✅           |
| `$EquipmentAddress`    | Adresse de l'équipement                                                   | Str          | ✅         | ✅           |
| `$DataName`            | Nom de la donnée                                                          | Str          | ✅         | ✅           |
| `$DataAddress`         | Adresse de la donnée                                                      | Str          | ✅         | ✅           |
| `$BlocName`            | Nom du bloc                                                               | Str          | ✅         | ✅           |
| `$ServerName`          | Nom du serveur                                                            | Str          | ✅         | ✅           |
| `$ServerVersion`       | Version du serveur                                                        | Str          | ✅         | ✅           |
| `$IsHisto`             | Indique si la donnée est historique                                       | Bool         | ❌         | ✅           |
| `$RecordType`          | Type d'enregistrement de la donnée                                        | Int          | ✅         | ✅           |
| `$HistoValue`          | Valeur lue depuis les historiques                                         | Bool         | ✅         | ✅           |
| `$Alarm`               | Donnée marquée comme alarme                                               | Bool         | ✅         | ✅           |
| `$Internal`            | Donnée interne Dev I/O (ex. `_CNX`)                                       | Bool         | ✅         | ✅           |
| `$Family`              | Numéro de famille                                                         | Int          | ✅         | ✅           |
| `$AlarmFamily`         | Indique si la donnée appartient à une famille d'alarme                    | Bool         | ✅         | ✅           |
| `$ObjectTypeName`      | Libellé du type de donnée                                                 | Str          | ✅         | ✅           |

---

## Auto-découverte

Lorsqu'un message est reçu sur un topic de type **Discovery**, le module répond sur le topic indiqué dans `responseTopic`.

**Format de la requête :**
```json
{
  "equipmentName": "nom_de_l_équipement",
  "responseTopic": "topic/de/réponse"
}
```

- Si `equipmentName` est renseigné et reconnu → le module retourne la liste des données disponibles pour cet équipement.
- Si `equipmentName` est vide → le module retourne la liste de tous les équipements disponibles.

**Réponse : liste des données d'un équipement**
```json
{
  "dataDiscover": {
    "nom_du_bloc": [
      { "dataName": "nom_de_la_donnée", "format": 18, "histo": 1, "type": 2 }
    ]
  },
  "equipmentName": "nom_de_l_équipement"
}
```

Les valeurs possibles pour `format` sont : `8` (booléen), `9` (byte), `12` (uint32), `13` (int32), `14` (uint16), `15` (int16), `18` (float), `19` (double), `20` (tableau), `22` (string/char). Pour `type` : `0` (lecture seule), `1` (écriture seule), `2` (lecture/écriture).

**Réponse : liste des équipements**
```json
{
  "equipments": ["équipement1", "équipement2"]
}
```

---

## Format des messages de commandes

Les messages reçus sur un topic de type **Commands** doivent respecter la structure suivante :

```json
{
  "equipmentName": "nom_de_l_équipement",
  "blocName": "nom_du_bloc",
  "data": [
    { "dataName": "Temperature", "dataValue": "20" },
    { "dataName": "Luminosite",  "dataValue": "10" }
  ],
  "write": "false"
}
```

`blocName` peut être vide si les données n'appartiennent à aucun bloc. `write` contrôle l'écriture de la donnée `_State` du bloc (`false` si le paramètre `-SINGLEWRITE` est présent, `true` sinon).

!!! warning "Préfixe REMOTE_"
    Les données internes de l'interface d'équipement (`CNX`, `CNX_CMD`, `CNX_IN`, `CNX_OUT`, `Polling`, `IOCTRL`, `IOCTRL_STATE`, `IOCTRL_STATE_H`, `CNX_CHANNEL`, `ChannelState`, `ChannelName`, `State`) doivent être préfixées par **`REMOTE_`** dans les messages de commande.

---

## Configuration Azure IoT Hub

### Paramètres DevIO Studio

| Champ                 | Valeur                                    |
|-----------------------|-------------------------------------------|
| Adresse MQTT          | `{iothub_host_name}.azure-devices.net`    |
| Port MQTT             | `8883`                                    |
| Id client             | `{device_id}`                             |
| Utiliser les websockets | Non                                     |

### Paramètres dans le fichier XML

Deux modes d'authentification sont disponibles.

**Certificat X.509 auto-signé** (authentification par empreinte numérique) — 4 attributs obligatoires :

| Attribut                 | Valeur                                                        |
|--------------------------|---------------------------------------------------------------|
| `caCertificate`          | Certificat DigiCert Baltimore Root (voir azure-iot-sdk-c)    |
| `selfSignedCertificate`  | Certificat X.509 auto-signé + clé privée (format PEM)        |
| `user`                   | `{iothub_host_name}.azure-devices.net/{device_id}`           |
| `password`               | *(vide)*                                                      |

**Certificat X.509 signé par une autorité de certification** — 3 attributs obligatoires :

| Attribut        | Valeur                                                        |
|-----------------|---------------------------------------------------------------|
| `caCertificate` | Certificat X.509 généré et signé par l'autorité (format PEM) |
| `user`          | `{iothub_host_name}.azure-devices.net/{device_id}`           |
| `password`      | *(vide)*                                                      |