# DevIOIoTHubServer

L'interface **DevIOIoTHubServer** connecte un serveur Dev I/O à Azure IoT Hub. Elle est utile pour :

- envoyer les données des équipements Dev I/O vers le cloud Azure ☁️
- gérer l'enregistrement automatique des devices dans IoT Hub
- supporter plusieurs modes d'authentification (clés ou certificats)

> 💡 L'interface doit être activée via le paramètre `-IOTHUB` ou configurée dans un fichier XML.

---

## Activation dans Dev I/O Studio 

1. Ouvrez votre projet avec **Dev I/O Studio**
2. (si besoin) importez la base binaire
3. passez le projet en **lecture/écriture**
4. clic-droit sur **Serveur** → **Propriétés…**

> ⚠️ Assurez‑vous que le service Dev I/O est arrêté avant de modifier la configuration.

Visualisation stylisée de l'onglet **Arguments additionnels** :

```
Arguments additionnels
──────────────────────────────────────────────────────────────────────────────
-IOTHUB
──────────────────────────────────────────────────────────────────────────────

```

> (ajoutez `-IOTHUB` pour activer le module)

- Renseignez `-IOTHUB` dans les arguments additionnels
- Le module Dev I/O agit alors comme un pont vers Azure IoT Hub

> 🔧 Les paramètres avancés (historiques, écritures, etc.) sont disponibles dans l'onglet dédié.

---

## Configuration par fichier XML 

#### Mode "Passerelle"

Dans ce mode, Dev I/O agit comme un seul équipement point de vue IoTHub. Les données des équipements au sens de Dev I/O sont ainsi envoyés vers un seul et unique deviceId IoTHub (typiquement: `deviceId="DevioIoTHubServer"`).

#### Mode "Equipements"

Dans ce mode, Dev I/O gère autant d'équipement IoTHub que d'équipements au sens Dev I/O. Ce mode requiert les champs `protocol="amqp"` ou `protocol="amqp_ws"` et `deviceId="$EquipmentName"`

#### Authentification

##### Par clé symétrique

| Attribut            | Description                                                                             | 
|---------------------|-----------------------------------------------------------------------------------------|
| `sharedAccessKeyName` | Le nom de la clé d'accès partagée utilisée pour connecter l'appareil au service IoT Hub |
| `sharedAccessKey`     | La clé d'accès partagée                                                                 |

```xml title="Configuration type pour l'authentification par clé symétrique"

<DevIOIoTHubServer server="DevioIoTHubServer" hostName="[iotHubName].azure-devices.net" protocol="amqp" deviceId="$EquipmentName" sharedAccessKeyName="[KeyName]" sharedAccessKey="[key]" logFlush="true" autoReset="true" registerDevices="true" >

```

##### Par certificat

| Attribut     | Description                                      | Valeur par défaut |
|--------------|--------------------------------------------------|-------------------|
| `storeLocation`| L'emplacement du certificat. Valeur possible : `CurrentUser`, `LocalMachine` | `CurrentUser`       |

```xml title="Configuration type pour l'authentification par certificat"

<DevIOIoTHubServer server="DevioIoTHubServer" hostName="[iotHubName].azure-devices.net" protocol="amqp" deviceId="$EquipmentName" sharedAccessKeyName="[KeyName]" sharedAccessKey="[key]" logFlush="true" autoReset="true" registerDevices="true" >

```

!!! note "Remarque"

    - Le nom du sujet des certificats utilisés doit correspondre au nom des équipements dans DevIO (CN=`$EquipmentName`).
    - Le(s) certificat(s) doit(vent) être installé(s) dans le dossier "Personnel" (My) (cf:`storeLocation`)

---

## Provisioning 

Dev I/O peut provisionner automatiquement les devices dans IoTHub avec `registerDevices="true"`.

### Device Provisioning Service (DPS)

Ce mode d'enregistrement nécessite la présence d'un groupe d'enregistrement dans IoTHub (`idScope`).

---

## Propriétés génériques 

Voici les attributs principaux disponibles lors de la configuration :

| Attribut              | Description                                          | Par défaut      |
|-----------------------|------------------------------------------------------|-----------------|
| `protocol`            | Mode de communication : `Amqp`, `Amqp_ws`, `Mqtt`, `Http1` | `Http1` |
| `deviceId`            | Identifiant du device IoTHub | `$EquipmentName` |
| `registerDevices`     | Enregistrement automatique | `false` |
| `server`              | Nom du module | `DevIOIoTHubServer` |
| `logFlush`            | Écriture immédiate des logs | `false` |
| `reconnectPeriod`     | Période de reconnexion (s) | `60s` |
| `autoReset`           | Réinitialiser à chaque intervalle | `true` |
| `maxValuesPerMessage` | Max valeurs/message | `2000` |
| `bTrueFalse`          | Format booléen (true/false) | `false` |
| `subscribeToReceive`  | Cloud-à-appareil : true=abonnement, false=polling | `false` |
| `retryTimeout`        | Timeout exp. backoff | `10s` |
