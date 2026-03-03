# Module d'interface Thingworx

> **En quelques mots** : ce module connecte Dev I/O à la plateforme **Thingworx** (PTC), spécialisée dans les applications IoT industrielles. Les équipements terrain remontent leurs données en temps réel et Thingworx peut également envoyer des commandes vers Dev I/O. La communication est **bidirectionnelle**.

---

### Sommaire

- [Avant de commencer](#avant-de-commencer)
- [Paramètres et configuration](#parametres-et-configuration)
- [Configuration dans Thingworx](#configuration-dans-thingworx)
- [Vérifier que ça fonctionne](#verifier-que-ca-fonctionne)
- [Dépannage](#depannage)
- [Référence avancée](#reference-avancee)

---

## Avant de commencer

Avant de démarrer, assurez-vous d'avoir :

- Dev I/O installé et fonctionnel avec un projet existant.  
- Une licence Dev I/O activée.  
- L'accès à une instance Thingworx (adresse du serveur, port, clé d'API).

---

## Paramètres et configuration

### Activation de l'interface applicative

??? question "Comment déclarer l'interface applicative ?"
    1. Ouvrez votre projet avec **Dev I/O Studio** en mode Administrateur 🛡️.
    2. Réalisez l'**import base binaire** si nécessaire.
    3. Basculez le projet en **Lecture/Écriture**.
    4. Clic droit sur **Serveur** → **Propriétés…** → section **Thingworx**.

    !!! warning "Assurez-vous que le service Dev I/O est arrêté avant de modifier la configuration."

Renseignez les quatre paramètres de connexion, puis cliquez sur **Appliquer** :

| Paramètre | Description |
|---|---|
| **Serveur Thingworx** | Adresse du serveur Thingworx |
| **Port Thingworx** | Port de connexion (ex : `80`, `443`) |
| **Api Key** | Clé d'API générée dans Thingworx pour le compte de connexion |
| **Cryptage des échanges** | Active le chiffrement des communications (HTTPS/WSS) |

Le module utilise les **SDK Edge Thingworx** et communique via **WebSockets**. Il intervient en remplacement des modules OPC DA ou UA.

---

### Définir quelles données envoyer

Par défaut, **aucune donnée n'est envoyée** tant qu'elle n'est pas explicitement activée.

Pour chaque donnée que vous souhaitez exposer dans Thingworx :

1. Dans Dev I/O Studio, double-cliquez sur la donnée.
2. Cochez **Serveur OPC** ✔️ dans ses propriétés.
3. Cliquez sur **Appliquer**.

!!! note "Qu'est-ce qu'une donnée dans Dev I/O ?"
    Une donnée représente une mesure ou un état issu d'un équipement terrain (ex : température, pression, état d'une vanne…).  

**Correspondance des types de données :**

| Type Dev I/O | Type Thingworx |
|---|---|
| Bool | BOOLEAN |
| Byte, Char, Ushort, Short, Int, Uint, Ulong, Long | INTEGER |
| Float, Double | NUMBER |
| Array of Char | STRING |
| String | STRING |

---

### DevIOThingworxServer.xml (optionnel)

Par défaut, le module fonctionne sans fichier de configuration supplémentaire : chaque équipement Dev I/O correspond à un **Thing** Thingworx, chaque donnée à une **propriété**.

Un fichier XML optionnel permet d'aller plus loin en **regroupant des données** sous forme de structures JSON ou d'InfoTables. → Voir [Référence avancée](#reference-avancee).

---

## Configuration dans Thingworx

### Créer un Thing pour chaque équipement

Dans Thingworx, chaque équipement Dev I/O doit être représenté par un **Thing** :

- **Nom du Thing** : doit correspondre exactement au **mnémonique Dev I/O** de l'équipement.
- **Template** : `RemoteThing`

### Définir les propriétés

Chaque donnée Dev I/O correspond à une **propriété** du Thing :

- **Type** : `Remote`
- **Nom** : mnémonique Dev I/O de la donnée
- **Base Type** : selon la table de correspondance ci-dessus
- **Read-only** : doit correspondre au type entrée/sortie configuré dans Dev I/O

!!! note "Conseil d'organisation"
    Utilisez des **ThingShapes** pour regrouper les propriétés par nature :
    - `DevIOEquipment` : données de contrôle communes à tous les équipements
    - Une ThingShape spécifique par type d'équipement

### Ajouter des services (optionnel)

Des **Services** JavaScript peuvent être ajoutés pour faire le lien entre un Mashup Thingworx et les commandes disponibles sur l'équipement (ex : `QueryStatus`, `SetTorqueReleasePoint`, `StartStreaming`…).

Des exports XML de ces objets sont fournis en exemple.

---

## Vérifier que ça fonctionne

1. **Redémarrez** le service Dev I/O.  
2. Lancez Dev I/O **en mode console** pour voir les traces en direct 🧪.  
3. Dans Thingworx, ouvrez le Thing correspondant à un équipement et vérifiez que les propriétés se mettent à jour.

---

## Dépannage

- **Le Thing ne reçoit pas de données**  
  → Vérifier que le nom du Thing correspond exactement au mnémonique Dev I/O.  
  → Vérifier que **Serveur OPC** est coché sur les données concernées.  
  → Vérifier l'adresse du serveur, le port et la clé d'API.

- **Erreur de connexion**  
  → Vérifier la connectivité réseau vers le serveur Thingworx.  
  → Si cryptage activé, vérifier que le serveur supporte HTTPS/WSS sur le port configuré.

- **Propriété non mise à jour**  
  → Vérifier que le `Base Type` de la propriété correspond à la table de correspondance.  
  → Vérifier que l'attribut `Read-only` est cohérent avec le type entrée/sortie Dev I/O.

---

## Référence avancée

??? abstract "Paramètres de `DevIOThingworxServer.xml`"

    Ces paramètres sont regroupés dans la balise `<DevIOThingworxServer>` du fichier `DevIOThingworxServer.xml`, à placer dans le répertoire des exécutables Dev I/O.

    ```xml
    <DevIOThingworxServer server="DevIOServer"
      period="45"
      msgThreadCount="4"
      msgThreadIterations="5"
      msgThreadPeriod="15"
      taskerThreadIterations="5"
      taskerThreadPeriod="15"
      flushLog="false"
      caCertificate="">
    ```

    | Paramètre | Description |
    |---|---|
    | `server` | Nom du Thing représentant l'objet "Server" de Dev I/O. Permet de faire cohabiter plusieurs Dev I/O sur une seule instance Thingworx. |
    | `period` | Période d'envoi des valeurs vers Thingworx (ms). Dev I/O accumule les données sur ce laps de temps et les envoie en bloc pour optimiser le flux. |
    | `msgThreadCount` | Nombre de threads alloués au traitement des messages descendants |
    | `msgThreadIterations` | Nombre de scrutations des messages avant de rendre la main |
    | `msgThreadPeriod` | Période des threads de messages |
    | `taskerThreadIterations` | Nombre de fonctions "tasker" démarrées |
    | `taskerThreadPeriod` | Délai d'attente entre les appels aux fonctions "tasker" |
    | `flushLog` | Synchronise le fichier de log avec les opérations en temps réel (ralentit les performances) |
    | `caCertificate` | Chemin complet vers un fichier certificat (format `.pem` ou `.der`) pour sécuriser les communications |

??? abstract "Regroupement en structures JSON"

    Les données d'un bloc Dev I/O peuvent être fusionnées en un unique objet JSON. C'est le **bloc** qui apparaît comme propriété dans Thingworx, avec le type `JSON`.

    **Exemple — avec énumération explicite des champs :**
    ```xml
    <Json path=".*:Infos_MID7410">
      <Data name="TimeCoefficient"/>
      <Data name="AngleCurve"/>
      <Data name="TorqueCurve"/>
    </Json>
    ```

    **Exemple — avec expression régulière et renommage automatique :**
    ```xml
    <Json path=".*:LAST_TORQUING">
      <Data name="LT_(.*)" transform="$1"/>
    </Json>
    ```

    - `path` : nom du bloc (mnémonique d'équipement inclus). Supporte les expressions régulières.
    - `name` : filtre sur le nom de la donnée.
    - `transform` : renomme le champ dans l'objet JSON (`$1` extrait le premier groupe capturant).

    !!! warning
        Veillez à ne pas rendre le filtre `name` trop large, au risque de capturer des données hors du bloc ciblé.

??? abstract "Regroupement en InfoTables"

    Les données d'un bloc peuvent être regroupées dans une propriété de type **InfoTable**, conforme à une **DataShape** Thingworx.

    Ce mode est adapté aux blocs dont toutes les données partagent le même horodatage (ex : un résultat de serrage complet).

    **Exemple de configuration complète :**
    ```xml
    <?xml version="1.0" encoding="utf-8"?>
    <DevIOThingworxServer>

      <DataShape name="TorquingData">
        <Element pattern=".*_(TorquingId)"         format="$1"/>
        <Element pattern=".*_(Year)"               format="$1"/>
        <Element pattern=".*_(Month)"              format="$1"/>
        <Element pattern=".*_(TorqueMax)"          format="$1"/>
        <Element pattern=".*_(TorqueSetPoint)"     format="$1"/>
        <Element pattern=".*_(AngleMax)"           format="$1"/>
        <Element pattern=".*_(PreloadingValue)"    format="$1"/>
      </DataShape>

      <InfoTable name="LastTorquing"   pattern="LT_.*"/>
      <InfoTable name="UnackTorquing"  pattern="UT_.*"/>
      <InfoTable name="OldestTorquing" pattern="OT_.*"/>

    </DevIOThingworxServer>
    ```

    - `<DataShape>` : définit la correspondance entre les mnémoniques Dev I/O et les noms de champs Thingworx via des expressions régulières.
    - `<InfoTable>` : associe un groupe de données (par préfixe) à une propriété InfoTable dans Thingworx.
    - Plusieurs `<DataShape>` peuvent être déclarées dans le même fichier.

    !!! note
        Le fichier doit être présent dans le répertoire des exécutables Dev I/O pour être activé.