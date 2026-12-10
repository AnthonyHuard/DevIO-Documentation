---
module: OPCUAServer
version: '1.0'
executable: DevIOOpcUAServer.exe
kit: setup_DevIO_OpcUAServer
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options et comportement vérifiés sur DevI/O 17.5
    version: '1.0'
---

# DevIOOpcUAServer

## Introduction

**DevIOOpcUAServer** est le serveur **OPC UA** de DevI/O. Il met les données du serveur DevI/O (équipements, blocs, données, variables, états) à la disposition des clients OPC UA : superviseurs, MES, passerelles. Il est livré par le kit `setup_DevIO_OpcUAServer` (`DevIO - Serveur OPC UA`).

**Fonctions supportées :**

| Fonction | Prise en charge |
|---|---|
| Navigation dans l'arborescence des données DevI/O | Oui |
| Lecture et abonnement aux valeurs | Oui |
| Écriture des valeurs, de la périodicité et des seuils d'alarme | Oui |
| Lecture d'historique brut (HistoryRead « Raw ») | Oui, avec la sauvegarde des historiques (`-UAH`) |
| Lecture d'historique agrégé, modifié ou à instant donné | Non |
| Événements et alarmes DevI/O | Oui (événements système et conditions d'alarme) |
| Sécurité : aucune, signature, signature et chiffrement | Oui |
| Connexion anonyme, par nom d'utilisateur ou par certificat | Oui |
| Méthodes OPC UA | Non |

**Prérequis :**

-   Le kit `setup_DevIO_OpcUAServer`, installé dans le même dossier que DevI/O. L'exécutable vise le .NET Framework 4.7.2.
-   Le port du point d'accès OPC UA (62541 par défaut) ouvert dans le pare-feu pour les clients distants.
-   Pour la sauvegarde des historiques (`-UAH`) : une instance SQL Server `.\SQLEXPRESS` sur le poste, avec une base `DEVIO_OPCUA` accessible au compte qui exécute DevI/O (voir « Historiques »).

### Principe de fonctionnement

**Deux composants** : le serveur DevI/O charge le module `DevioOPCUAServer.dll`, qui lance l'exécutable `DevIOOpcUAServer.exe` et s'y connecte par une liaison TCP privée (port 2525 par défaut, sur le poste local). Les clients OPC UA se connectent, eux, au point d'accès OPC UA de l'exécutable (`opc.tcp://...:62541/DevIOOpcUA/Server` par défaut). Le port 2525 n'est pas un port OPC UA.

**Démarrage** : au démarrage du serveur DevI/O, le module vérifie la signature de `DevIOOpcUAServer.exe`, le lance, puis s'y connecte (une tentative toutes les 5 secondes, 12 au plus au premier démarrage). Il lui transmet ensuite toutes les données de la base DevI/O. Tant que cette transmission n'a pas commencé, les sessions OPC UA sont refusées (`BadServerHalted`).

**Surveillance** : si `DevIOOpcUAServer.exe` s'arrête, ou s'il ne donne plus signe de vie pendant 30 secondes, le serveur DevI/O le relance, s'y reconnecte et lui retransmet les données. À l'arrêt du serveur DevI/O, l'exécutable est arrêté.

**Fenêtre** : `DevIOOpcUAServer.exe` s'exécute avec une fenêtre (`DevIO OPCUA Server`) qui affiche les adresses du point d'accès, les sessions et les abonnements en cours. **Fermer cette fenêtre arrête le serveur OPC UA** ; le serveur DevI/O le relance alors.

## Configuration

### 1. Activation dans DevI/O Studio

**Étapes :**

1.  Ouvrir le projet dans DevI/O Studio et le passer en lecture/écriture.
2.  Ouvrir les propriétés du serveur, rubrique **OPC**.
3.  Cocher **Serveur UA**.
4.  Enregistrer, puis redémarrer le serveur DevI/O.

#### Arguments du serveur DevI/O pour OPC UA

| Libellé dans Studio | Argument | Description | Valeur par défaut |
|---|---|---|---|
| Serveur UA | `-UASM` | Active le serveur OPC UA : le serveur DevI/O lance `DevIOOpcUAServer.exe` depuis son dossier `Bin`. | non coché |
| Serveur UA spécifique | `-UASM <chemin>` | Active le serveur OPC UA en lançant l'exécutable indiqué (chemin complet) au lieu de celui du dossier `Bin`. | aucune |
| Port TCP serveur UA | `-UASP <port>` | Port de la liaison privée entre le serveur DevI/O et `DevIOOpcUAServer.exe`. Doit être identique au réglage `TcpPort` de l'exécutable (voir étape 3). Ce n'est pas le port OPC UA. | 2525 |
| Adresse serveur UA (avancé) | `-UASA <adresse>` | Active OPC UA sans lancer l'exécutable : le serveur DevI/O se connecte à un `DevIOOpcUAServer.exe` déjà en cours d'exécution à cette adresse (nom ou adresse IP). L'exécutable distant doit écouter sur une adresse joignable (`IpAddressOrHostName`). | aucune |
| Événementiel | `-UAEVT` | Lance le serveur OPC UA comme `-UASM`. En 17.5, il ne s'en distingue qu'en présence de **Serveur OPC DA** (`-OPCDA`) `[à confirmer]`. | non coché |
| Sauvegarde historiques UA | `-UAH` | Enregistre les valeurs dans la base SQL Server du serveur OPC UA et permet la lecture d'historique par les clients OPC UA (voir « Historiques »). | non coché |

#### Options OPC communes, avec effet sur OPC UA

Ces options de la rubrique **OPC** s'appliquent à toutes les interfaces OPC du serveur DevI/O, dont OPC UA.

| Libellé dans Studio | Argument | Effet sur le serveur OPC UA |
|---|---|---|
| Noms courts OPC | `-OPCSH` | Arborescence courte : les données sont placées directement sous l'équipement, sans les niveaux `Blocks`, `Data`, `Input`, `Output`, `IO`, `Logs`, `Files`… (voir « Espace d'adressage »). |
| Écritures identiques | `-OPCSVAL` | Une mise à jour avec une valeur identique est tout de même notifiée aux clients, avec la qualité `GoodLocalOverride`. |
| Désactivation historiques | `-OPCNH` | Les valeurs historisées reçues des équipements ne sont pas transmises au serveur OPC UA comme mises à jour. |
| Temporisation historiques | `-OPCWH <ms>` | Pause, en millisecondes, après la transmission de chaque valeur historisée. |
| Heure locale | `-OPCLT` | Les horodatages sont transmis en heure locale au lieu de l'heure UTC. Le serveur OPC UA les traite comme des heures UTC `[à confirmer]`. |
| Inhibition notification | `-OPCPOL` | Sans effet sur le serveur OPC UA. |

### 2. Point d'accès OPC UA

Le point d'accès se règle dans le fichier `DevIOOpcUAServer.Config.xml`, installé dans le dossier `Bin` de DevI/O.

| Élément | Valeur livrée |
|---|---|
| Adresse (`BaseAddresses`) | `opc.tcp://localhost:62541/DevIOOpcUA/Server` |
| Nom de l'application | `DevIO OPCUA Server` |
| URI de l'application | `urn:localhost:DevIOOPCUA:Server` |
| Politiques de sécurité | `None` ; `Basic256` en signature (Sign) ; `Basic128Rsa15` en signature et chiffrement (SignAndEncrypt) |
| Jetons utilisateur | Anonyme, nom d'utilisateur, certificat |
| Sessions simultanées | 100 au plus |
| Intervalle de publication | 100 ms à 3 600 000 ms |
| File de notifications | 10 000 au plus par élément surveillé |

Pour changer le port OPC UA, modifier le port de `BaseAddresses`, ouvrir le nouveau port dans le pare-feu, puis redémarrer le serveur DevI/O. Côté client, l'adresse à utiliser est `opc.tcp://<nom ou adresse du poste>:62541/DevIOOpcUA/Server` `[à confirmer : remplacement de localhost par le nom du poste]`.

**Remarque** : un client qui impose les politiques récentes (`Basic256Sha256`, `Aes128_Sha256_RsaOaep`, `Aes256_Sha256_RsaPss`) ne trouve pas de point d'accès correspondant avec le fichier livré.

### 3. Réglages de DevIOOpcUAServer.exe.config

Les autres réglages de l'exécutable figurent dans `DevIOOpcUAServer.exe.config` (dossier `Bin`), section `DevIOOpcUA.Server.Properties.Settings`. Ce sont des réglages « utilisateur » .NET : une valeur enregistrée dans le profil Windows du compte qui exécute DevI/O (`user.config`) l'emporte sur celle du fichier `.exe.config`. Redémarrer le serveur DevI/O après toute modification.

**Liaison avec le serveur DevI/O :**

| Réglage | Description | Valeur livrée |
|---|---|---|
| `TcpPort` | Port d'écoute de la liaison privée avec le serveur DevI/O. Doit être identique à `-UASP`. | 2525 |
| `IpAddressOrHostName` | Adresse d'écoute de cette liaison. À changer seulement avec `-UASA`, quand le serveur DevI/O est sur un autre poste. | localhost |
| `KeepAliveTime` | Délai, en millisecondes, sans envoi vers le serveur DevI/O au bout duquel un message de maintien est envoyé. Doit rester nettement inférieur à 30 secondes. | 5000 |
| `DevIOServers` | Noms des dossiers racines créés sous `Objects` : un par serveur DevI/O. Les données d'un serveur DevI/O dont le nom n'y figure pas ne sont pas visibles. | `DEVIOSRV.OPCServer` |

**Espace d'adressage et données :**

| Réglage | Description | Valeur livrée |
|---|---|---|
| `ForceMonitoring` | `True` : toutes les données d'un dossier parcouru par un client restent mises à jour, même sans abonnement. `False` : une donnée n'est mise à jour qu'en présence d'un abonnement. | False |
| `ForceNotificationQueueSize` | Taille minimale imposée à la file de notifications des éléments surveillés, si le client demande moins. 0 : la taille demandée par le client est conservée. | 0 |
| `UncertainAtStart` | Qualité des valeurs à la création des données : `All` (toutes en `UncertainInitialValue`), `String` (chaînes et tableaux seulement), toute autre valeur (qualité transmise par DevI/O). Valeurs sensibles à la casse. | None |
| `ConfigNodes` | Crée sous `<serveur>/Server` les nœuds de configuration à distance (voir « Nœuds de configuration »). | False |
| `PlanningNodes` | Crée sous chaque équipement l'arborescence des plannings (`Planning`). | False |
| `PlanningPerEquipmentNodes` | Crée sous chaque équipement doté de plannings les nœuds de lecture et d'écriture de planning en XML. | False |
| `IoctrlDelay` | Délai, en millisecondes, avant le dépôt d'une requête de configuration à distance (mise à jour, suppression, autoconfiguration). | 5000 |
| `AutoConfig` | `True` : une réponse de découverte ou d'import qui contient une mise à jour de base est automatiquement redéposée comme requête de mise à jour. | False |
| `EssaisReconnexion` | Nombre de nouvelles tentatives d'une requête de planning lorsque l'équipement est déconnecté. | 3 |
| `TempsReconnexion` | Délai, en millisecondes, entre deux tentatives d'une requête de planning. | 60000 |

**Historiques :**

| Réglage | Description | Valeur livrée |
|---|---|---|
| `CleanDatabasePeriod_Hour` | Période de purge de la base d'historique, en heures. 0 : pas de purge. | 0 |
| `MaxSampleLifetime_Day` | Durée de conservation, en jours, comptée depuis l'enregistrement. 0 : pas de limite. | 90 |
| `MaxTotalSampleCount` | Nombre maximal d'échantillons conservés. 0 : pas de limite. | 100000000 |
| `DeleteReadOnce` | `True` : la purge supprime aussi les échantillons déjà lus par un client. | False |

**Authentification :**

| Réglage | Description | Valeur livrée |
|---|---|---|
| `RequireLogin` | `True` : seule la connexion par nom d'utilisateur et mot de passe est acceptée (voir étape 4). | False |
| `SecretFile` | Fichier des comptes. `%DEVIO_PATH_BASE%` (dossier du projet) et `%DEVIO_PATH_BIN%` sont remplacés. | `%DEVIO_PATH_BASE%\secret.xml` |

`Legacy` est sans effet en 17.5. `Upgraded` est un indicateur interne : ne pas le modifier.

### 4. Authentification

Avec `RequireLogin` à `True`, les connexions anonymes et par certificat sont refusées (« Login failed: Anonymous login not allowed »). L'utilisateur et le mot de passe saisis par le client sont comparés au fichier `SecretFile`, relu à chaque connexion.

```xml
<?xml version="1.0" encoding="utf-8"?>
<SecretFile IdProperty="(?:^| )-CID ([^ ]*)(?:$| )">
  <Connections>
    <Connection ConnectionId="Client1" Password="bvqHuLGAh0NNJVKx44bJvw==" />
    <Connection ConnectionId="Client2" Password="5hmwc3ML5D3+M6v641mRCA==" />
  </Connections>
</SecretFile>
```

| Élément ou attribut | Description |
|---|---|
| `Connection` | Un compte : `ConnectionId` est le nom d'utilisateur. |
| `Password` | Mot de passe chiffré avec l'outil **DevIOPasswordEncryption**. Un mot de passe en clair n'est pas reconnu. |
| `IdProperty` | Expression régulière appliquée aux paramètres de chaque équipement. Un utilisateur connecté ne voit un équipement que si l'expression y trouve une correspondance dont l'unique groupe capturé est égal à son nom. Dans l'exemple, l'utilisateur `Client1` voit les équipements dont les paramètres contiennent `-CID Client1`. |

**Attention** : la restriction par `IdProperty` ne s'applique qu'à la navigation. Un client qui connaît l'identifiant (NodeId) d'une donnée peut la lire et l'écrire, quel que soit l'utilisateur connecté.

### 5. Certificats

Les emplacements des certificats sont définis dans `DevIOOpcUAServer.Config.xml` (`SecurityConfiguration`). Les magasins livrés sont des dossiers :

| Magasin | Dossier | Contenu |
|---|---|---|
| Certificat de l'application | `%CommonApplicationData%\OPC Foundation\CertificateStores\PrivateKeys` | Certificat et clé privée du serveur, de sujet `DevIO OPCUA Server` (`SubjectName`) |
| Pairs de confiance | `%CommonApplicationData%\OPC Foundation\CertificateStores\TrustList` | Certificats des clients autorisés |
| Émetteurs de confiance | `%CommonApplicationData%\OPC Foundation\CertificateStores\CertificateAuthorities` | Certificats des autorités qui signent les certificats clients |

`%CommonApplicationData%` correspond en général à `C:\ProgramData`.

-   Au démarrage, l'exécutable contrôle son certificat d'application (et le crée s'il est absent `[à confirmer]`).
-   Le fichier livré n'active pas l'acceptation automatique des certificats clients : pour une connexion sécurisée, copier le certificat du client dans `TrustList\certs` `[à confirmer : comportement de la pile OPC UA]`.
-   Pour un certificat délivré par une autorité, son sujet doit correspondre à `SubjectName` et son URI d'application à l'URI de l'application (`urn:localhost:DevIOOPCUA:Server` dans le fichier livré) `[à confirmer]`.

### 6. Historiques

Pour que les clients OPC UA puissent lire l'historique des données :

1.  Installer une instance SQL Server sur le poste. La chaîne de connexion livrée, dans `DevIOOpcUAServer.exe.config` (`connectionStrings`, entrée `UnderlyingSystemDbHistoContext`), vise l'instance `.\SQLEXPRESS` et la base `DEVIO_OPCUA`, en sécurité intégrée : l'accès se fait avec le compte Windows qui exécute DevI/O. Adapter cette chaîne pour une autre instance ; une mise à jour du kit la conserve.
2.  Vérifier que la base `DEVIO_OPCUA` et sa table `EntityVariables` existent, ou que le compte a le droit de les créer. Leur création automatique au premier enregistrement n'est pas établie `[à confirmer]`.
3.  Cocher **Sauvegarde historiques UA** (`-UAH`) dans les arguments du serveur DevI/O.
4.  Publier en OPC les données à historiser.
5.  Régler la purge (`CleanDatabasePeriod_Hour`, `MaxSampleLifetime_Day`, `MaxTotalSampleCount`, `DeleteReadOnce`) : **sans réglage, la base n'est jamais purgée**.

Le fonctionnement complet est décrit dans « Historique OPC UA (Historical Access) ».

## Détails techniques

### Espace d'adressage

Sous `Objects`, un dossier par entrée de `DevIOServers` (par défaut `DEVIOSRV.OPCServer`) contient l'arborescence du serveur DevI/O.

| Objet DevI/O | Chemin (noms longs) | Chemin avec `-OPCSH` |
|---|---|---|
| Donnée d'un bloc, en entrée | `<équipement>/Blocks/<bloc>/Input/<donnée>` | `<équipement>/<donnée>` |
| Donnée d'un bloc, en sortie | `<équipement>/Blocks/<bloc>/Output/<donnée>` | `<équipement>/<donnée>` |
| Donnée d'un bloc, en entrée-sortie | `<équipement>/Blocks/<bloc>/IO/<donnée>` | `<équipement>/<donnée>` |
| Donnée sans bloc | `<équipement>/Data/Input/<donnée>` (ou `Output`, `IO`) | `<équipement>/<donnée>` |
| Horloge | `<équipement>/TimestampClocks/<donnée>` | `<équipement>/<donnée>` |
| Historique | `<équipement>/Logs/<historique>/...` | `<équipement>/<historique>/...` |
| Fichier | `<équipement>/Files/<fichier>/...` | `<équipement>/<fichier>/...` |
| État d'un objet | `.../_State` | `.../_State` |
| Interfaces d'échanges, interfaces canal, canaux | `ExchangeInterfaces/...`, `ChannelInterfaces/<IC>/Channels/...` | `ExchangeInterfaces/...`, `Channels/...` |

-   **Identifiants (NodeId)** : chaînes, dans l'espace de noms `http://technilog.com/DevIOOPCUA/Server`. Dossier : `2:<chemin>` ; donnée : `2:<chemin>?<nom>` ; propriété : `2:<chemin>?<nom>/<propriété>`. Exemple : `2:DEVIOSRV.OPCServer/EQ1/Blocks/BLOC1/Input?TEMP`.
-   **Propriétés de chaque donnée** : `Address`, `IsHistory`, `RecordType`, `HistoValue` ; `Period` (périodicité, modifiable) si la donnée en a une ; `LowerBound` et `UpperBound` (seuils d'alarme, modifiables) si la donnée en a.
-   **Équipements** : le dossier d'un équipement porte ses paramètres (`EquipmentParameters`).
-   **Modifications de configuration** : après la création ou la modification de données (autoconfiguration, par exemple), un événement `GeneralModelChangeEvent` est émis environ 1 seconde après la dernière donnée reçue.

### Types de données

| Type DevI/O | Type OPC UA |
|---|---|
| Booléen | Boolean |
| Caractère, octet | Byte |
| Entier court signé / non signé | Int16 / UInt16 |
| Entier et entier long signés | Int32 |
| Entier et entier long non signés | UInt32 |
| Réel simple | Float |
| Réel double | Double |
| Date et heure | DateTime |
| Chaîne | String |
| Tableau de caractères | String |
| Tableau d'un autre type | Tableau à une dimension de ce type |

### Qualité et horodatage

| Qualité DevI/O | StatusCode OPC UA |
|---|---|
| Bonne | Good |
| Forçage local | GoodLocalOverride |
| Incertaine | Uncertain |
| Dernière valeur utilisable | UncertainLastUsableValue |
| Dernière valeur connue (communication perdue) | UncertainNoCommunicationLastUsableValue |
| Capteur non étalonné | UncertainSensorNotAccurate |
| Limites dépassées | UncertainEngineeringUnitsExceeded |
| Sous-normale | UncertainSubNormal |
| Mauvaise | Bad |
| Erreur de configuration | BadConfigurationError |
| Non connecté | BadNotConnected |
| Défaut équipement | BadDeviceFailure |
| Défaut capteur | BadSensorFailure |
| Défaut de communication | BadCommunicationError |
| Hors service | BadOutOfService |

-   L'horodatage source est l'horodatage DevI/O de la valeur, en UTC. Après une écriture par un client, il prend l'heure de l'écriture.
-   Avec `UncertainAtStart`, les valeurs initiales portent `UncertainInitialValue`.

### Historique OPC UA (Historical Access)

Avec `-UAH`, DevIOOpcUAServer enregistre dans une base SQL Server les valeurs qu'il reçoit du serveur DevI/O, et les restitue aux clients OPC UA par le service de lecture d'historique (HistoryRead). Il ne lit pas les historiques des équipements : il ne restitue que ce qu'il a lui-même enregistré.

#### Activation

-   Le serveur DevI/O signale `-UAH` à DevIOOpcUAServer à chaque connexion de la liaison privée. L'historique est inactif au lancement de l'exécutable, puis activé à la première connexion d'un serveur DevI/O qui a `-UAH`.
-   Le réglage vaut pour tout l'exécutable : si plusieurs serveurs DevI/O s'y connectent, un seul serveur avec `-UAH` suffit à activer l'enregistrement pour tous.
-   Historique actif, toutes les données exposées (y compris celles de `<serveur>/Server`) sont annoncées comme historisées (attribut `Historizing` vrai, droit `HistoryRead` dans `AccessLevel`). Le droit `HistoryWrite` n'est jamais donné.

#### Enregistrement des valeurs

```mermaid
flowchart LR
    EQ[Équipement] --> SRV[Serveur DevI/O]
    SRV -- "changement de valeur ou d'état<br/>(données publiées en OPC)" --> UA[DevIOOpcUAServer]
    UA -- "une ligne par valeur" --> SQL[(SQL Server<br/>DEVIO_OPCUA)]
    CLI[Client OPC UA] -- HistoryRead Raw --> UA
    UA -- lecture --> SQL
```

| Point | Fonctionnement |
|---|---|
| Données concernées | Les données publiées en OPC, transmises par le serveur DevI/O. Les données de `<serveur>/Server` ne sont pas enregistrées. La case **Historique** des données et la propriété `IsHistory` n'ont aucun effet. |
| Moment | À chaque mise à jour transmise par le serveur DevI/O : changement de valeur au-delà de la bande morte, changement d'état, ou toute mise à jour pour une donnée de famille d'événements « toujours ». Un abonnement OPC UA n'est pas nécessaire. |
| Valeur initiale | La valeur transmise à la création de la donnée (démarrage, reconnexion) n'est pas enregistrée. |
| Horodatage | Horodatage DevI/O de la valeur : heure fournie par l'équipement si le protocole en donne une, sinon heure de réception par DevI/O. En UTC, sauf avec `-OPCLT` (heure locale). |
| Historiques d'équipement | Les valeurs relues dans les historiques des équipements sont transmises une à une avec leur horodatage d'origine, et enregistrées comme les autres. `-OPCNH` supprime cette transmission ; `-OPCWH <ms>` ajoute une pause entre deux valeurs. |
| Doublons | Une valeur de même donnée et de même horodatage qu'une valeur déjà enregistrée est ignorée. |
| Rythme | Une insertion par valeur, dans l'ordre de réception, sans regroupement. Les valeurs en attente sont perdues à l'arrêt de l'exécutable. |

**Types enregistrés :**

| Type DevI/O | Enregistrement | Type relu par le client |
|---|---|---|
| Booléen | Oui | Boolean |
| Octet | Oui | Byte |
| Caractère | **Non** (valeur ignorée) | — |
| Entier court signé | Oui | Int16 |
| Entier court non signé | Oui | Int16 (au lieu de UInt16) |
| Entier signé, entier long signé | Oui | Int32 |
| Entier non signé | Oui | Int32 (au lieu de UInt32) |
| Entier long non signé | Oui | UInt32 |
| Réel simple, réel double | Oui | Float, Double |
| Date et heure | Oui | DateTime |
| Chaîne, tableau de caractères | Oui | String |
| Tableau d'un autre type | Ligne sans valeur | valeur nulle |

**Attention** : une valeur d'entier court non signé supérieure à 32767 (ou d'entier non signé supérieure à 2147483647) est relue négative dans l'historique, alors que la valeur courante est correcte.

#### Stockage

Les valeurs sont stockées dans la table `EntityVariables` de la base :

| Colonne | Contenu |
|---|---|
| `ID` | Numéro d'ordre d'insertion |
| `Name` | Chemin complet de la donnée : `<serveur>/<chemin>/<nom>` (430 caractères au plus) |
| `Timestamp` | Horodatage de la valeur |
| `DevioType` | Type DevI/O de la donnée |
| `Status` | Qualité OPC UA (StatusCode) |
| `boolean`, `i64`, `singleFloat`, `doubleFloat`, `datetime`, `str` | Valeur, dans la colonne correspondant à son type |
| `InsertTimestamp` | Date d'insertion, en heure locale du poste |
| `ReadOnce` | Valeur déjà lue par un client (voir « Marquage des valeurs lues ») |

Le couple chemin et horodatage est unique. Les propriétés `RecordType` et `HistoValue` ne sont pas stockées.

#### Lecture par les clients

Seule la lecture brute (**ReadRaw**, sans valeurs modifiées) est prise en charge.

| Critères du client | Valeurs renvoyées |
|---|---|
| Début et fin, début avant fin | Valeurs de début (inclus) à fin (exclu), de la plus ancienne à la plus récente |
| Début et fin, début après fin | Valeurs de fin (incluse) à début (exclu), de la plus récente à la plus ancienne |
| Début égal à fin | Valeurs d'horodatage exactement égal |
| Fin et nombre de valeurs | Valeurs antérieures à la fin, de la plus récente à la plus ancienne |
| Début et nombre de valeurs | **Valeurs antérieures au début**, de la plus récente à la plus ancienne (et non les valeurs postérieures) |
| Ni début ni fin, ou une seule borne sans nombre de valeurs | Refus : `BadInvalidTimestampArgument` |

-   **Nombre de valeurs** : 0 = pas de limite. Le serveur n'impose aucune limite propre.
-   **Point de continuation** : le serveur n'en crée jamais. Si le nombre de valeurs limite la réponse, le statut est `GoodMoreData`, mais la suite ne peut pas être demandée : relancer la lecture en partant de l'horodatage de la dernière valeur reçue.
-   **Bornes** (`ReturnBounds`) : ajoutent la dernière valeur avant le début et la première après la fin ; une borne inexistante est renvoyée avec la qualité `BadBoundNotFound`.
-   **Horodatages** : chaque valeur est renvoyée avec l'horodatage enregistré, à la fois comme horodatage source et serveur. Le choix du client (`TimestampsToReturn`) n'est pas pris en compte.
-   **Statut** : `GoodNoData` si aucune valeur, `GoodMoreData` si la réponse est tronquée, `Good` sinon. Une donnée inconnue renvoie `GoodNoData`.

| Autre service d'historique | Résultat |
|---|---|
| Valeurs modifiées (ReadModified), agrégats (ReadProcessed), valeur à instant donné (ReadAtTime) | `BadHistoryOperationUnsupported` |
| Historique des événements | `BadHistoryOperationUnsupported` |
| Insertion, remplacement, mise à jour d'historique (HistoryUpdate) | `BadHistoryOperationUnsupported` |
| Suppression d'historique (DeleteRaw) | Annoncée dans les capacités du serveur mais non utilisable : `BadHistoryOperationUnsupported` |

#### Marquage des valeurs lues

Chaque lecture marque « lues » (`ReadOnce`) **toutes** les valeurs de la plage interrogée, y compris celles qui ne sont pas renvoyées parce que le nombre de valeurs était limité. Avec un seul horodatage (début ou fin) et un nombre de valeurs, ce sont toutes les valeurs antérieures à cet horodatage. Les valeurs de bornes ne sont pas marquées. Le marquage est conservé en base.

Ce marquage n'a d'effet qu'avec `DeleteReadOnce` : les valeurs marquées sont alors supprimées à la purge suivante.

**Attention** : avec `DeleteReadOnce`, une lecture limitée en nombre de valeurs peut entraîner la suppression de valeurs jamais transmises au client.

#### Purge de la base

La purge s'exécute si `CleanDatabasePeriod_Hour` est supérieur à 0 (valeur livrée : 0, donc **pas de purge**). Elle démarre dès l'activation de l'historique, puis se répète toutes les `CleanDatabasePeriod_Hour` heures (une fraction d'heure est acceptée). À chaque passage, trois critères sont appliqués dans cet ordre, chacun supprimant **au plus 5 000 lignes** :

| Ordre | Critère | Condition |
|---|---|---|
| 1 | Valeurs déjà lues | `DeleteReadOnce` à `True` |
| 2 | Valeurs insérées depuis plus de `MaxSampleLifetime_Day` jours (date d'insertion, pas horodatage de la valeur) | `MaxSampleLifetime_Day` supérieur à 0 |
| 3 | Valeurs les plus anciennes au-delà de `MaxTotalSampleCount` lignes | `MaxTotalSampleCount` supérieur à 0 |

Si l'enregistrement produit plus de 5 000 lignes par période, la purge ne suffit pas : raccourcir `CleanDatabasePeriod_Hour`.

**Remarque** : la durée de vie se compte depuis l'insertion. Des valeurs anciennes relues dans un historique d'équipement restent donc en base `MaxSampleLifetime_Day` jours après leur enregistrement.

#### Erreurs

-   **Base inaccessible** : si l'accès à la base échoue à l'ouverture, le journal du serveur OPC UA indique l'exception, puis « Historical is canceled ». L'enregistrement est arrêté et l'historique n'est plus annoncé sur les données. Il reprend à la prochaine connexion du serveur DevI/O avec `-UAH` (redémarrage du serveur DevI/O ou relance de l'exécutable).
-   **Autres échecs d'écriture** (doublon, chemin trop long, type non pris en charge…) : la valeur est ignorée sans message et l'enregistrement continue.
-   **Purge** : un échec est indiqué dans le journal (« Exception dans DeleteAlreadyRead », « DeleteOldSample » ou « DeleteSamples ») ; les autres critères sont tout de même appliqués.
-   **Base lente** : l'écriture en base se fait dans le traitement de la liaison privée. Si elle prend du retard, le serveur DevI/O peut considérer l'exécutable comme muet (30 secondes) et le relancer `[à confirmer par essai]`.

### Écriture

L'écriture d'une donnée par un client est transmise au serveur DevI/O, qui l'envoie à l'équipement. Le serveur OPC UA répond `Good` dès la transmission, sans attendre le résultat de l'écriture sur l'équipement : le résultat réel se lit ensuite dans la valeur et la qualité de la donnée.

### Événements et alarmes

-   Un événement DevI/O sans valeur est publié comme événement système (`SystemEvent`).
-   Un événement dont la première valeur est booléenne est publié comme condition d'alarme (`AlarmCondition`) : état actif selon cette valeur, nom donné par la deuxième valeur (« Alarm » à défaut), sévérité DevI/O.
-   Les événements sont émis par le dossier du serveur DevI/O, lui-même source d'événements de l'objet `Server` : un client abonné aux événements de `Server` les reçoit.

### Nœuds de configuration

Avec `ConfigNodes`, les nœuds suivants sont créés sous `<serveur>/Server` :

| Nœud | Accès | Rôle |
|---|---|---|
| `_CONFIG_REQUEST` | Écriture | Requête XML de découverte (`DiscoveryRequest`), d'import (`ImportRequest`) ou de mise à jour de base (`DevioDbUpdate`), déposée dans le dossier `_XML` du projet. |
| `_CONFIG_RESPONSE` | Lecture | Réponse XML complète. |
| `_CONFIG_STATUS` | Lecture | État : 2 en cours, 1 erreur, sinon résultat de la réponse (`ResultatDecouverte`). |
| `_DELETE_REQUEST` | Écriture | Nom de l'équipement à supprimer. |
| `_DELETE_STATUS` | Lecture | État de la suppression. |

Le format des requêtes est celui de l'autoconfiguration : voir [Configuration XML (AutoConfiguration)](../../Exploitation/Autoconfiguration.md).

## FAQ et dépannage

### Problèmes courants

**Le client ne trouve pas le serveur sur le port 2525.**
Le port 2525 est celui de la liaison privée avec le serveur DevI/O. Le point d'accès OPC UA est `opc.tcp://<poste>:62541/DevIOOpcUA/Server` par défaut.

**Le serveur OPC UA ne démarre pas ; le journal du serveur DevI/O indique « not signed or invalid certificate ».**
L'exécutable lancé (`DevIOOpcUAServer.exe` ou celui de **Serveur UA spécifique**) n'est pas signé ou sa signature est invalide. Réinstaller le kit `setup_DevIO_OpcUAServer`.

**Les sessions sont refusées avec `BadServerHalted`.**
Le serveur DevI/O n'a pas encore transmis ses données, ou la liaison privée n'est pas établie. Vérifier que le serveur DevI/O est démarré et que `-UASP` et `TcpPort` sont identiques.

**Le client ne voit aucune donnée sous `Objects`.**
Le nom du serveur DevI/O ne figure pas dans `DevIOServers`, ou `IdProperty` masque les équipements de l'utilisateur connecté. Vérifier ces deux réglages.

**La connexion échoue : « Login failed: Anonymous login not allowed ».**
`RequireLogin` vaut `True`. Se connecter avec un nom d'utilisateur et un mot de passe déclarés dans le fichier `SecretFile`.

**La connexion échoue : « Login failed for user: ... ».**
Le compte est absent du fichier `SecretFile`, ou le mot de passe ne correspond pas. Chiffrer le mot de passe avec **DevIOPasswordEncryption**.

**Le client refuse le certificat du serveur, ou le serveur refuse celui du client.**
Échanger les certificats : copier celui du client dans `TrustList\certs`, et faire approuver celui du serveur (`PrivateKeys\certs`) par le client. Vérifier aussi l'heure des deux postes.

**Le client exige une politique de sécurité absente.**
Le fichier livré propose `None`, `Basic256` (Sign) et `Basic128Rsa15` (SignAndEncrypt). Choisir l'une d'elles côté client.

**Les valeurs lues sans abonnement ne changent pas.**
Sans abonnement, une donnée n'est mise à jour qu'avec `ForceMonitoring` à `True`. S'abonner aux données, ou activer ce réglage.

**La lecture d'historique ne renvoie rien.**
`-UAH` n'est pas activé, la base SQL Server n'est pas accessible (« Historical is canceled » dans le journal), la donnée n'est pas publiée en OPC, ou le mode de lecture n'est pas « Raw ». Une donnée de type caractère n'est jamais enregistrée.

**La lecture avec un début et un nombre de valeurs renvoie des valeurs plus anciennes que le début.**
C'est le fonctionnement du serveur : avec un début seul, il renvoie les valeurs antérieures. Renseigner le début et la fin.

**La lecture s'arrête avec `GoodMoreData` et le client ne peut pas obtenir la suite.**
Le serveur ne fournit pas de point de continuation. Relancer la lecture à partir de l'horodatage de la dernière valeur reçue, ou ne pas limiter le nombre de valeurs.

**La base d'historique grossit sans limite.**
`CleanDatabasePeriod_Hour` vaut 0 (valeur livrée) : la purge est désactivée. Lui donner une période en heures.

**Des valeurs ont disparu de l'historique avant d'avoir été lues.**
Avec `DeleteReadOnce`, une lecture limitée en nombre de valeurs marque toute la plage interrogée comme lue. Désactiver `DeleteReadOnce`, ou lire sans limite de nombre.

**Le serveur OPC UA s'arrête quand on ferme sa fenêtre.**
C'est le comportement prévu : la fenêtre ferme l'exécutable. Le serveur DevI/O le relance.

### Diagnostic

-   **Journal du serveur DevI/O** : chargement du module (« Loading DevioOPCUAServer.dll »), relance de l'exécutable (« Resetting server module »), défaut de signature.
-   **Journal du serveur OPC UA** : `%DEVIO_PATH_BIN%\..\Log\DevIOOpcUA.log`, recréé à chaque démarrage. Le fichier livré n'enregistre que les erreurs (`TraceMasks` à 1 dans `DevIOOpcUAServer.Config.xml`).
-   **Fenêtre du serveur OPC UA** : adresses du point d'accès, sessions et abonnements en cours.

| Message (journal du serveur OPC UA) | Signification |
|---|---|
| `Error in GetHostAddresses : Listener is not created (...)` | L'adresse `IpAddressOrHostName` ou le port `TcpPort` n'est pas utilisable |
| `Error in AcceptSocket` | Échec d'acceptation de la liaison privée |
| `ERROR Socket Receive` / `ERROR - Socket Send` | Liaison privée avec le serveur DevI/O interrompue |
| `Error Writing Tag <...> : it doesn't exist (handle ...)` | Mise à jour reçue pour une donnée inconnue |
| `Historical is canceled` | Enregistrement d'historique arrêté : la base n'est pas accessible (précédé de `Exception : ...`) |
| `Exception dans DeleteOldSample` (ou `DeleteAlreadyRead`, `DeleteSamples`) | Échec de la purge de la base |

## Annexes et références utiles

-   [Créer un projet](../../Commencer/creer-projet.md) : activation du serveur OPC UA dans un premier projet
-   [Configuration XML (AutoConfiguration)](../../Exploitation/Autoconfiguration.md)
-   [Client OPC UA DevIOIEOPCUAClient](../IE/DevIOIEOPCUAClient.md) : interface d'échanges cliente OPC UA
-   [Disponibilité des modules](../../disponibilite.md)
-   [Statuts DevI/O](../../Annexes/statuts.md)
