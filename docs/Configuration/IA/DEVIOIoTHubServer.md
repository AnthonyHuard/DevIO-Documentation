# DEVIOIoTHubServer

> **En quelques mots** : ce module permet à Dev I/O d'envoyer automatiquement vos données terrain vers le cloud **Microsoft Azure IoT Hub**, sans configuration OPC. Les données remontent en temps réel au format JSON, et Azure peut également renvoyer des commandes vers vos équipements.

---

### Sommaire

- [Avant de commencer](#avant-de-commencer)
- [Paramètres et configuration](#parametres-et-configuration)
- [Définir quelles données envoyer](#definir-quelles-donnees-envoyer)
- [Vérifier que ça fonctionne](#verifier-que-ca-fonctionne)
- [Dépannage](#depannage)
- [Référence avancée](#reference-avancee)

---

## Avant de commencer

Avant de démarrer, assurez-vous d'avoir :

- Dev I/O installé et fonctionnel avec un projet existant.  
- Une licence Dev I/O activée.  
- Les informations de connexion à votre hub Azure IoT (adresse, clé d'accès ou certificat).

---

## Paramètres et configuration

### Activation de l'interface applicative

    1. Ouvrez votre projet avec **Dev I/O Studio** en mode Administrateur 🛡️.
    2. Réalisez l'**import base binaire** si nécessaire.
    3. Basculez le projet en **Lecture/Écriture**.
    4. Clic droit sur **Serveur** → **Propriétés…**

    !!! warning "Assurez-vous que le service Dev I/O est arrêté avant de modifier la configuration."

Renseignez `-IOTHUB` dans le champ **Arguments additionnels**, puis cliquez sur **Appliquer**.

Le module intervient en remplacement ou en complément des modules OPC DA ou UA. Les options de transmission des données sont communes.

??? abstract "Paramètres avancés"

    | Paramètre | Description |
    |---|---|
    | Désactivation historiques | Désactive la remontée des valeurs historisées |
    | Écritures identiques | Force l'écriture OPC de valeurs identiques |
    | Heure locale | Utilise l'heure locale pour l'horodatage des valeurs |

---

### DevIOIoTHubServer.xml

La configuration complète se fait dans `DevIOIoTHubServer.xml`, à créer dans le répertoire d'installation de Dev I/O (`…\DevIO\Bin`).

#### Mode Passerelle

Dev I/O agit comme un **seul équipement** côté IoT Hub. Toutes les données de tous vos équipements terrain sont envoyées vers un unique `deviceId` (typiquement `DevioIoTHubServer`).

👉 À utiliser quand vous avez peu d'équipements ou que la distinction par équipement n'est pas nécessaire côté Azure.

#### Mode Équipements

Dev I/O crée **autant d'équipements IoT Hub que d'équipements Dev I/O**. Chaque équipement terrain a son propre `deviceId` dans Azure.

👉 À utiliser pour une supervision fine par équipement dans Azure.

!!! note
    Le mode Équipements requiert `protocol="amqp"` ou `protocol="amqp_ws"` et `deviceId="$EquipmentName"`.

---

#### Authentification

##### Par clé symétrique

| Attribut | Description |
|---|---|
| `sharedAccessKeyName` | Le nom de la clé d'accès partagée utilisée pour connecter l'appareil au service IoT Hub |
| `sharedAccessKey` | La valeur de la clé d'accès partagée |

```xml title="Configuration type — clé symétrique"
<DevIOIoTHubServer server="DevioIoTHubServer"
  hostName="[iotHubName].azure-devices.net"
  protocol="amqp"
  deviceId="$EquipmentName"
  sharedAccessKeyName="[KeyName]"
  sharedAccessKey="[key]"
  logFlush="true"
  autoReset="true"
  registerDevices="true">
```

!!! note "Où trouver ces informations dans Azure ?"
    - `hostName` : portail Azure → votre IoT Hub → *Vue d'ensemble* → **Nom d'hôte**
    - `sharedAccessKeyName` et `sharedAccessKey` : *Stratégies d'accès partagé*

##### Par certificat X.509

| Attribut | Description | Valeur par défaut |
|---|---|---|
| `storeLocation` | Emplacement du certificat Windows : `CurrentUser` ou `LocalMachine` | `CurrentUser` |

```xml title="Configuration type — certificat X.509"
<DevIOIoTHubServer server="DevioIoTHubServer"
  hostName="[iotHubName].azure-devices.net"
  protocol="amqp"
  deviceId="$EquipmentName"
  storeLocation="CurrentUser"
  logFlush="true"
  autoReset="true"
  registerDevices="true">
```

!!! note "Remarque"
    - Le nom du sujet (CN) du certificat doit correspondre au nom de l'équipement dans Dev I/O (`CN=$EquipmentName`).
    - Le certificat doit être installé dans le dossier **Personnel** (My) du magasin correspondant à `storeLocation`.

---

#### Provisioning

Dev I/O peut provisionner automatiquement les équipements dans IoT Hub avec `registerDevices="true"`.

Le DPS (Device Provisioning Service) nécessite un **groupe d'enregistrement** dans Azure (`idScope`).

**Avec clé symétrique :**

| Attribut | Description |
|---|---|
| `idScope` | Étendue de l'ID pour l'identification au service de provisioning |
| `enrollmentGroupSharedAccessKey` | Clé d'accès partagée du groupe d'inscription |

**Avec certificat X.509 :**

| Attribut | Description | Valeur par défaut |
|---|---|---|
| `idScope` | Étendue de l'ID | — |
| `storeLocation` | `CurrentUser` ou `LocalMachine` | `CurrentUser` |

**États d'enregistrement DPS :**

| Code | Signification |
|---|---|
| `Assigned` | Enregistrement réussi |
| `Assigning` | En attente d'attribution IoT Hub |
| `Disabled` | L'appareil est désactivé |
| `Failed` | Échec de l'inscription |
| `Unassigned` | L'appareil n'est pas encore en ligne |

??? abstract "Propriétés génériques"

    | Attribut | Description | Valeur par défaut |
    |---|---|---|
    | `protocol` | Protocole de transport : `Amqp`, `Amqp_ws`, `Amqp_tcp`, `Mqtt`, `Mqtt_ws`, `Mqtt_tcp`, `Http1` | `Http1` |
    | `deviceId` | Nom de l'équipement. Pour plusieurs équipements : `$EquipmentName` | `$EquipmentName` |
    | `server` | Nom du module | `DevIOIoTHubServer` |
    | `registerDevices` | Active l'enregistrement automatique des équipements dans IoT Hub | `false` |
    | `logFlush` | Écrit les traces en temps réel dans le fichier de log | `false` |
    | `reconnectPeriod` | Période de reconnexion des équipements (secondes) | `60` |
    | `autoReset` | `true` : réinitialise la reconnexion à chaque expiration de `reconnectPeriod` | `false` |
    | `maxValuesPerMessage` | Nombre maximum de valeurs par message (la taille en octets dépend du modèle utilisé) | `2000` |
    | `bTrueFalse` | Transmet les valeurs booléennes au format numérique (0 ou 1) | `false` |
    | `subscribeToReceive` | `true` : callback — abonnement aux messages Cloud→Device (non supporté en HTTP). `false` : polling continu | `false` |
    | `noRetry` | Active la stratégie de reconnexion **Exponential Backoff with Jitter** | `true` |
    | `retryTimeout` | Durée maximale avant arrêt des tentatives de reconnexion (secondes) | `10` |
    | `maxRetry` | Nombre max de tentatives avant réinitialisation du client | `0` |
    | `dataMapping` | Redirige les traces de mappage vers un fichier de log dédié | `false` |

---

## Définir quelles données envoyer

Par défaut, **aucune donnée n'est envoyée** tant qu'elle n'est pas explicitement activée.

Pour chaque donnée que vous souhaitez publier vers Azure :

1. Dans Dev I/O Studio, double-cliquez sur la donnée.
2. Cochez **Serveur OPC** ✔️ dans ses propriétés.
3. Cliquez sur **Appliquer**.

!!! note "Qu'est-ce qu'une donnée dans Dev I/O ?"
    Une donnée représente une mesure ou un état issu d'un équipement terrain (ex : température, pression, état d'une vanne…).  

Le fichier XML définit le **format du message** envoyé à Azure via l'élément `<Model>` :

```xml title="Modèle de message Device→Cloud"
<Model name="data">
  <DeviceToCloudMessage>
    {"equipment":"$EquipmentName","mesure":"$DataName","valeur":$Value,"horodatage":"$NowISO"}
  </DeviceToCloudMessage>
  <Date format="ISO" msSeparator="."/>
</Model>
```

---

## Vérifier que ça fonctionne

1. **Redémarrez** le service Dev I/O.  
2. Lancez Dev I/O **en mode console** pour voir les traces en direct 🧪.  
3. Dans les traces, recherchez des lignes contenant `IOTHUB` — elles confirment que le module est actif.
4. Côté Azure, vérifiez la réception dans votre IoT Hub → *Vue d'ensemble* → **Messages reçus**.

---

## Dépannage

- **Aucun message reçu dans Azure**  
  → Vérifier que `-IOTHUB` est bien dans les arguments du serveur.  
  → Vérifier que **Serveur OPC** est coché sur les données concernées.  
  → Passer le niveau de log à `2` (TraceFull) pour voir les messages complets.

- **Erreur de connexion / authentification**  
  → Vérifier `hostName`, `sharedAccessKeyName` et `sharedAccessKey` dans le fichier XML.  
  → S'assurer que la clé n'a pas expiré dans le portail Azure.

- **Certificat refusé**  
  → Vérifier que le certificat est installé dans le bon magasin (`CurrentUser` ou `LocalMachine`).  
  → Vérifier que le CN du certificat correspond au nom de l'équipement Dev I/O.

- **Reconnexion en boucle**  
  → Vérifier la connectivité réseau vers Azure.  
  → Consulter les paramètres `reconnectPeriod` et `retryTimeout` dans les propriétés génériques.

- **Données non publiées**  
  → Vérifier que `filterKey` / `filterValue` du `<Model>` correspondent aux paramètres de l'équipement.

---

## Référence avancée

??? abstract "Personnaliser le format des messages `<Model>`"

    | Attribut | Description | Valeurs possibles |
    |---|---|---|
    | `name` | Déclencheur du modèle | `data`, `registerEqt`, `unregisterEqt` |
    | `filterKey` | Filtre sur un paramètre d'équipement | — |
    | `filterValue` | Valeur du filtre | — |

    **Format de date (`<Date>`) :**

    | Format | Résultat |
    |---|---|
    | `ISO` | `2026-03-03T10:30:45.123Z` |
    | `UNIX` | Secondes depuis le 01/01/1970 |
    | Variables | Combinaison libre de `$Year`, `$Month`, `$Day`, etc. |

    **Propriétés personnalisées sur les messages :**
    ```xml
    <DeviceToCloudMessageProperties>
      <Property name="mon-attribut" value="$Date"/>
    </DeviceToCloudMessageProperties>
    ```

    **Transformer un nom à la volée** (variables de type texte) :
    ```
    $Variable<sep>motif<sep>remplacement<sep>option
    ```
    Exemple — remplacer `_` par `-` : `$EquipmentName/_/-/g`

    **Toutes les variables disponibles :**

    | Variable | Type | Description |
    |---|---|---|
    | `$EquipmentName` | Str | Nom de l'équipement |
    | `$DataName` | Str | Nom de la donnée |
    | `$Value` | Selon donnée | Valeur de la donnée |
    | `$State` | Int | Statut de la donnée |
    | `$Timestamp` | Int | Millisecondes depuis le 01/01/1970 UTC |
    | `$NowISO` | Str | Horodatage ISO (ex: `2026-03-03T10:30:45.123Z`) |
    | `$Now` | Int | Horodatage actuel (secondes) |
    | `$Date` | Str | Date au format configuré dans `<Date>` |
    | `$Year` / `$Month` / `$Day` | Int | Composants de la date |
    | `$Hours` / `$Minutes` / `$Seconds` / `$Millisecs` | Int | Composants de l'heure |
    | `$DataAddress` | Str | Adresse de la donnée |
    | `$BlocName` | Str | Nom du bloc |
    | `$EquipmentAddress` | Str | Adresse de l'équipement |
    | `$EquipmentParameters` | Str | Paramètres de l'équipement |
    | `$ServerName` | Str | Nom du serveur |
    | `$ServerVersion` | Str | Version du serveur |
    | `$ObjectType` | Int | Type de la donnée (0=Bool, 5=Int, 9=Float…) |
    | `$ObjectTypeName` | Str | Libellé du type de donnée |
    | `$Type` | Int | Accès : 0=Lecture, 1=Écriture, 2=Lecture-écriture |
    | `$RecordType` | Int | Type d'enregistrement |
    | `$IsHisto` | Bool | Donnée présente dans les historiques |
    | `$HistoValue` | Bool | Valeur lue depuis les historiques |
    | `$Alarm` | Bool | Enregistrement de type Alarme |
    | `$AlarmFamily` | Bool | Famille d'alarme |
    | `$Family` | Int | Numéro de famille |
    | `$Internal` | Bool | Variable interne DevIO (ex: `_CNX`) |

??? abstract "Recevoir des commandes depuis Azure `<CloudToDevice>`"

    Les messages envoyés depuis Azure sont traités par un **script Lua** dans `<Script>`.

    **Écriture d'une donnée unique :**
    ```lua
    DevIO.writeData(equipmentName, dataArray, update)
    ```

    **Écriture d'un bloc de données :**
    ```lua
    DevIO.writeBloc(equipmentName, blocName, dataArray, writeState, update)
    ```

    | Paramètre | Description |
    |---|---|
    | `equipmentName` | Nom de l'équipement cible |
    | `blocName` | Nom du bloc de données |
    | `dataArray` | Liste des paires nom/valeur |
    | `writeState` | `true` : écrit aussi la donnée `_State` du bloc |
    | `update` | `true` : masque les événements générés par l'écriture |

??? abstract "Exclure des données ou des équipements"

    **Exclure une donnée :**
    ```xml
    <Ignore name="nom_de_la_donnee"/>
    ```

    **Exclure un équipement entier :**
    ```xml
    <IgnoreEquipment equipmentName="nom_equipement"/>
    ```

    Plusieurs éléments `<Ignore>` et `<IgnoreEquipment>` peuvent être déclarés.

??? abstract "États de connexion"

    | Code | Description |
    |---|---|
    | `Connection_Ok` | Le client est connecté ✅ |
    | `Communication_Error` | Déconnecté — `Disconnected` (erreur définitive) ou `Disconnected_Retrying` (reconnexion en cours) |
    | `Device_Disabled` | L'appareil a été supprimé ou désactivé dans Azure |
    | `Bad_Credential` | Identifiants incorrects |
    | `Retry_Expired` | Stratégie de reconnexion expirée avant rétablissement |
    | `No_Network` | Perte de réseau détectée |
    | `Client_Close` | Le client a été fermé normalement |