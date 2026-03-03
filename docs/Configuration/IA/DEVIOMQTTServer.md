# DEVIOMQTTServer

> **En quelques mots** : ce module transforme Dev I/O en **passerelle MQTT**. Les données terrain remontent automatiquement vers un broker MQTT au format JSON. Plusieurs serveurs Dev I/O peuvent également s'échanger des informations via MQTT.

---

### Sommaire

- [Avant de commencer](#avant-de-commencer)
- [Paramètres et configuration](#parametres-et-configuration)
- [Définir quelles données envoyer](#definir-quelles-donnees-envoyer)
- [Recevoir des commandes](#recevoir-des-commandes)
- [Utilisation avec Azure IoT Hub](#utilisation-avec-azure-iot-hub)
- [Vérifier que ça fonctionne](#verifier-que-ca-fonctionne)
- [Dépannage](#depannage)
- [Référence avancée](#reference-avancee)

---

## Avant de commencer

Avant de démarrer, assurez-vous d'avoir :

- Dev I/O installé et fonctionnel avec un projet existant.  
- Une licence Dev I/O activée.  
- L'adresse et le port de votre broker MQTT (ex : `localhost:1883`).

---

## Paramètres et configuration

### Activation de l'interface applicative

??? question "Comment déclarer l'interface applicative ?"
    1. Ouvrez votre projet avec **Dev I/O Studio** en mode Administrateur 🛡️.
    2. Réalisez l'**import base binaire** si nécessaire.
    3. Basculez le projet en **Lecture/Écriture**.
    4. Clic droit sur **Serveur** → **Propriétés…** → onglet **MQTT**.

    !!! warning "Assurez-vous que le service Dev I/O est arrêté avant de modifier la configuration."

L'onglet MQTT se présente de la façon suivante :

```
MQTT
──────────────────────────────────────────────────────────────────────────────
Activation du serveur MQTT :  [x]
Adresse MQTT               :  
Port MQTT                  :  1883
Id client                  :  id_client
Utiliser les websockets    :  [ ]
──────────────────────────────────────────────────────────────────────────────
```

Cochez **Activation du serveur MQTT**, puis cliquez sur **Appliquer**.

> Vous pouvez également ajouter `-MQTT` aux **Arguments additionnels** du serveur.

!!! note
    Les paramètres avancés de l'onglet sont dépréciés : privilégiez la configuration via le fichier **DevIOMQTTServer.xml**.

---

### DevIOMQTTServer.xml

La configuration complète se fait dans `DevIOMQTTServer.xml`, à créer dans le répertoire d'installation de Dev I/O (`…\DevIO\Bin`). Un modèle nommé `Model_DevIOMqttServer.xml` est fourni avec le produit.

#### Connexion au broker

Voici un modèle prêt à l'emploi. Remplacez les valeurs en `[MAJUSCULES]` :

```xml title="Configuration type"
<DevIOMqttServer server="DevIOMQTTServer"
  hostname="[ADRESSE-DU-BROKER]"
  port="1883"
  clientId="[MON-CLIENT-ID]"
  user=""
  password=""
  cleanSession="false"
  keepaliveInterval="30"
  connectTimeout="30"
  logFlush="false">

  <Model name="data" publishTopic="devio/data/$EquipmentName" qos="1">
    <PublishMessage>{"eq":"$EquipmentName","data":[{"name":"$DataName","value":"$Value","time":"$NowISO"}]}</PublishMessage>
    <Date format="ISO" msSeparator="."/>
  </Model>

</DevIOMqttServer>
```

#### Authentification

Si votre broker requiert une authentification, renseignez `user` et `password` dans la balise `<DevIOMqttServer>`.

Pour une connexion **TLS** (broker sécurisé) :

| Attribut | Description |
|---|---|
| `certStore` | Chemin vers le répertoire contenant les certificats |
| `caCertificate` | Nom du certificat CA (sans extension, format `.pem`) |
| `clientCertificate` | Nom du certificat client (sans extension, format `.pem`) |
| `clientPrivateKey` | Nom de la clé privée (sans extension, format `.pem`) |
| `clientPrivateKeyPassword` | Mot de passe de la clé privée (chiffré via DevIOPasswordEncryption) |

!!! warning
    Ne saisissez jamais un mot de passe en clair. Utilisez **DevIOPasswordEncryption** pour générer les valeurs chiffrées 🚫.

---

#### Modèles de publication `<Model>`

Chaque modèle est associé à un type d'événement :

| Nom du modèle | Déclencheur |
|---|---|
| `data` | Publication des données de mesure |
| `registerEqt` | Ajout d'un équipement dans Dev I/O |
| `unregisterEqt` | Suppression d'un équipement dans Dev I/O |
| `connected` | Connexion du serveur Dev I/O au broker |
| `closing` | Déconnexion volontaire du serveur Dev I/O |

```xml title="data"
<Model name="data" filterKey="-CLIENTID" filterValue="111"
  publishTopic="jsonMQTT/read/$EquipmentName" qos="1" ignoreOnError="true">
  <PublishMessage>{"eq":"$EquipmentName","data":[{"name":"$DataName","value":"$Value","time":"$Timestamp"}]}</PublishMessage>
  <Date format="ISO" msSeparator="."/>
  <Ignore equipmentName="MODEL"/>
</Model>
```

```xml title="connected / closing"
<Model name="connected" publishTopic="jsonMQTT/connected" qos="0">
  <PublishMessage>{"timestamp":"$NowISO","server":"$ServerName","connected":"true"}</PublishMessage>
</Model>

<Model name="closing" publishTopic="jsonMQTT/connected" qos="0">
  <PublishMessage>{"timestamp":"$NowISO","server":"$ServerName","connected":"false"}</PublishMessage>
</Model>
```

#### Last Will and Testament `<LastWill>`

Message publié automatiquement par le broker si Dev I/O se déconnecte brutalement (perte réseau, arrêt inopiné).

```xml
<LastWill topic="jsonMQTT/connected" qos="1">
  {"connected":"false","server":"$ServerName","lastWill":"true"}
</LastWill>
```

---

## Définir quelles données envoyer

Par défaut, **aucune donnée n'est envoyée** tant qu'elle n'est pas explicitement activée.

Pour chaque donnée que vous souhaitez publier vers le broker :

1. Dans Dev I/O Studio, double-cliquez sur la donnée.
2. Cochez **Serveur OPC** ✔️ dans ses propriétés.
3. Cliquez sur **Appliquer**.

!!! note "Qu'est-ce qu'une donnée dans Dev I/O ?"
    Une donnée représente une mesure ou un état issu d'un équipement terrain (ex : température, pression, état d'une vanne…).  

---


## Recevoir des commandes

Dev I/O peut s'abonner à des topics MQTT pour recevoir des commandes depuis un système externe. Cette fonctionnalité est configurée via `<SubscribeTopics>` dans le fichier XML.

### Topics de commandes (`Commands`)

Les messages reçus doivent respecter ce format JSON :

```json
{
  "equipmentName": "nom_equipement",
  "blocName": "nom_bloc",
  "data": [
    { "dataName": "Temperature", "dataValue": "20" },
    { "dataName": "Luminosite",  "dataValue": "10" }
  ],
  "write": "false"
}
```

- `blocName` : laisser vide si les données n'appartiennent à aucun bloc.
- `write` : `true` écrit également la donnée `_State` du bloc.

!!! warning "Données système à préfixer"
    Les données (CNX, CNX_CMD, CNX_IN, CNX_OUT, Polling, IOCTRL, IOCTRL_STATE, CNX_CHANNEL, ChannelState, ChannelName, State) doivent être préfixées par `REMOTE_` dans les messages de commande.

Le script Lua associé au topic traite chaque message reçu. Deux fonctions sont disponibles :

**Écriture d'une donnée unique :**
```lua
DevIO.writeData(equipmentName, dataArray, update)
```

**Écriture d'un bloc de données :**
```lua
DevIO.writeBloc(equipmentName, blocName, dataArray, writeState, update)
```

Configuration XML type :

```xml
<SubscribeTopics>
  <Topic type="Commands" name="jsonMQTT/write" qos="1">
    <Script><![CDATA[
      local equipmentName = incoming_message.equipment
      local dataArray = {}
      for k, v in pairs(incoming_message.values) do
        table.insert(dataArray, {dataName=k, dataValue=v})
      end
      DevIO.writeData(equipmentName, dataArray, false)
    ]]></Script>
  </Topic>
</SubscribeTopics>
```

!!! note
    Plusieurs éléments `<Topic>` peuvent être déclarés pour souscrire à plusieurs topics simultanément.  
    Si aucune configuration n'est présente, les commandes sont écoutées sur `jsonMQTT/write` par défaut.

### Auto-découverte (`Discovery`)

Le module peut répondre à des requêtes de découverte : un système externe demande la liste des données ou des équipements disponibles dans Dev I/O.

**Format de la requête :**
```json
{
  "equipmentName": "nom_equipement",
  "responseTopic": "topic/de/reponse"
}
```

- Si `equipmentName` est renseigné → Dev I/O retourne les données de cet équipement.
- Si `equipmentName` est vide → Dev I/O retourne la liste de tous les équipements.

**Configuration XML :**
```xml
<SubscribeTopics>
  <Topic type="Discovery" name="jsonMQTT/discover/request" qos="1"/>
</SubscribeTopics>
```

!!! note
    Si aucune configuration n'est définie, les demandes d'auto-découverte sont écoutées sur `jsonMQTT/discover/request` par défaut.

---

## Utilisation avec Azure IoT Hub

Le module MQTT peut se connecter directement à **Azure IoT Hub** sans passer par le module IoTHubServer dédié.

### Paramètres dans Dev I/O Studio

| Paramètre | Valeur |
|---|---|
| Adresse MQTT | `[iothub-name].azure-devices.net` |
| Port MQTT | `8883` |
| Id client | `[device-id]` (nom du device dans Azure) |
| Utiliser les websockets | Non |

### Authentification par certificat X.509 auto-signé

Azure authentifie le device par **empreinte numérique**. L'empreinte doit être renseignée lors de la création du device (*X.509 Self-Signed*) dans le portail Azure.

Le fichier XML doit contenir :

| Attribut | Valeur |
|---|---|
| `caCertificate` | Certificat racine DigiCert Baltimore Root (format PEM inline) |
| `selfSignedCertificate` | Certificat X.509 auto-signé + clé privée (format PEM inline) |
| `user` | `[iothub-name].azure-devices.net/[device-id]` |
| `password` | Laisser vide |

### Authentification par certificat X.509 signé par une CA

Le certificat est signé par une autorité de certification enregistrée dans Azure IoT Hub (*X.509 CA Signed*).

| Attribut | Valeur |
|---|---|
| `caCertificate` | Certificat X.509 signé par la CA (format PEM inline) |
| `user` | `[iothub-name].azure-devices.net/[device-id]` |
| `password` | Laisser vide |

!!! tip "Conseil"
    Pour une intégration Azure complète (provisioning DPS, messages Cloud→Device, états de connexion), préférez le module **DEVIOIoTHubServer** dédié.  

---

## Vérifier que ça fonctionne

1. **Redémarrez** le service Dev I/O.  
2. Lancez Dev I/O **en mode console** pour voir les traces en direct 🧪.  
3. Dans les traces, recherchez des lignes contenant `MQTT` — elles confirment que le module est actif et connecté.
4. Côté broker, vérifiez la réception des messages sur le topic configuré (ex. avec un client MQTT comme MQTT Explorer).

---

## Dépannage

- **Pas de connexion au broker**  
  → Vérifier `hostname` et `port` dans le fichier XML.  
  → Vérifier que le broker est accessible depuis la machine Dev I/O (ping, firewall).

- **Aucun message publié**  
  → Vérifier que **Serveur OPC** est coché sur les données concernées.  
  → Vérifier que le `publishTopic` du modèle `data` est correct.

- **Erreur d'authentification**  
  → Vérifier `user` et `password` dans le fichier XML.  
  → Si TLS : vérifier les chemins et noms des certificats dans `certStore`.

- **Reconnexion en boucle**  
  → Vérifier `minInterval` et `maxInterval` (intervalles de reconnexion).  
  → Vérifier la stabilité du réseau vers le broker.

---

## Référence avancée

??? abstract "Tous les attributs de `<DevIOMqttServer>`"

    | Attribut | Description | Valeur par défaut |
    |---|---|---|
    | `server` | Nom du serveur Dev I/O — différencie plusieurs Dev I/O sur le même broker | `DevIOMQTTServer` |
    | `period` | Période de consolidation des changements de valeurs avant envoi (ms) | `45` |
    | `hostname` | Adresse du broker MQTT | `localhost` |
    | `port` | Port de connexion | `1883` |
    | `clientId` | Identifiant unique du client MQTT | — |
    | `user` | Nom d'utilisateur (laisser vide si non requis) | — |
    | `password` | Mot de passe (laisser vide si non requis) | — |
    | `endpoint` | URI complet de connexion (WebSockets ou configurations avancées) | — |
    | `websockets` | `true` : utilise WebSocket pour la connexion | `false` |
    | `cleanSession` | `false` : conserve les abonnements entre sessions | `false` |
    | `keepaliveInterval` | Intervalle de keep-alive MQTT (secondes) | `30` |
    | `connectTimeout` | Durée maximale pour établir une connexion (secondes) | `30` |
    | `minInterval` | Intervalle minimal entre deux reconnexions (secondes) | `60` |
    | `maxInterval` | Intervalle maximal entre deux reconnexions (secondes) | `60` |
    | `ack` | Acquittement des messages | `false` |
    | `logFlush` | Écrit les traces en temps réel dans le fichier de log | `false` |
    | `certStore` | Chemin vers le répertoire des certificats TLS | — |
    | `caCertificate` | Certificat CA (sans extension, format `.pem`) | — |
    | `clientCertificate` | Certificat client (sans extension, format `.pem`) | — |
    | `clientPrivateKey` | Clé privée (sans extension, format `.pem`) | — |
    | `clientPrivateKeyPassword` | Mot de passe de la clé privée (chiffré) | — |

??? abstract "Variables disponibles dans `<PublishMessage>` et `publishTopic`"

    | Variable | Type | Dans `publishTopic` | Dans `PublishMessage` |
    |---|---|:---:|:---:|
    | `$EquipmentName` | Str | ✅ | ✅ |
    | `$DataName` | Str | ✅ | ✅ |
    | `$Value` | Selon donnée | ❌ | ✅ |
    | `$State` | Int | ❌ | ✅ |
    | `$Timestamp` | Int | ✅ | ✅ |
    | `$Date` | Str | ✅ | ✅ |
    | `$NowISO` | Str | ❌ | ✅ |
    | `$Now` | Int | ❌ | ✅ |
    | `$Year` / `$Month` / `$Day` | Int | ❌ | ✅ |
    | `$Hours` / `$Minutes` / `$Seconds` / `$Millisecs` | Int | ❌ | ✅ |
    | `$DataAddress` | Str | ✅ | ✅ |
    | `$BlocName` | Str | ✅ | ✅ |
    | `$EquipmentAddress` | Str | ✅ | ✅ |
    | `$EquipmentParameters` | Str | ✅ | ✅ |
    | `$ServerName` | Str | ✅ | ✅ |
    | `$ServerVersion` | Str | ✅ | ✅ |
    | `$ObjectType` | Int | ❌ | ✅ |
    | `$ObjectTypeName` | Str | ✅ | ✅ |
    | `$Type` | Int | ❌ | ✅ |
    | `$RecordType` | Int | ✅ | ✅ |
    | `$IsHisto` | Bool | ❌ | ✅ |
    | `$HistoValue` | Bool | ✅ | ✅ |
    | `$Alarm` | Bool | ✅ | ✅ |
    | `$AlarmFamily` | Bool | ✅ | ✅ |
    | `$Family` | Int | ✅ | ✅ |
    | `$Internal` | Bool | ✅ | ✅ |