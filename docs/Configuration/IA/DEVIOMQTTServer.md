# DEVIOMQTTServer

## PRINCIPE DE FONCTIONNEMENT

Le module **DevIOMqttServer** permet à DevI/O de communiquer via MQTT, en remplacement des modules OPC DA/UA.

### Fonction

* Transmet automatiquement les données acquises par DevI/O vers un **broker MQTT**.
* Les données sont publiées au format **JSON** .
* La configuration repose sur un fichier **XML** nommé `DevIOMqttServer.xml`.

### Connexion au serveur MQTT

??? question "Comment déclarer l'interface applicative ?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**
    2.  Réalisez l'**import base binaire** si nécessaire
    3.  Basculer le projet en **lecture/écriture**
    4.  Cliquez-droit sur **Serveur**, puis **Propriétés...**

    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."

![DEVIOIAMQTT_serveur](serveurMQTT.png)

La connexion se fait via quatre paramètres principaux, configurables dans l’interface serveur DevIO ou via le fichier XML :

??? abstract "Propriétés "
     | Paramètre        | Description                                |
     | ---------------- | ------------------------------------------ |
     | **Client ID**    | Identifiant unique du client MQTT          |
     | **Port MQTT**    | Port TCP utilisé pour la connexion         |
     | **Adresse MQTT** | IP ou nom de domaine du broker MQTT cible  |
     | **WebSocket**    | (optionnel) Active la communication via WS |



!!! Remarque  
     * Des **paramètres de connexion avancés** sont disponibles dans le fichier XML .
     * Le fichier `DevIOMqttServer.xml` doit être placé dans le **répertoire d’exécution de DevI/O** pour être pris en compte.
     * L’interface DevI/O permet aussi une configuration manuelle en activant le serveur MQTT, puis en renseignant les 4 paramètres ci-dessus.



## CONFIGURATION DES ÉQUIPEMENTS DANS DEVIO

??? question "Comment déclarer un équipement?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**
    2.  Réalisez l'**import base binaire** si nécessaire
    3.  Basculer le projet en **lecture/écriture**
    4.  Cliquez-droit sur un **interface d'échange**, puis **Nouvel équipement...**."

    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."


Le paramétrage suivant permet de définir le modèle des messages envoyés.

![DEVIOIAMQTT_équipement](equipementMQTT.png)


Dans certains cas, il est nécessaire de filtrer les messages entrants selon leur origine, notamment par identifiant client MQTT.

Pour cela, le fichier de configuration XML doit contenir les attributs suivants :

`filterKey="-CLIENTID"` 
`filterValue="111"`

**Pourquoi les utiliser ?**

* filterKey="-CLIENTID" : indique que le filtre doit s’appliquer sur l'identifiant client (ClientId) de l'émetteur du message MQTT.

* filterValue="111" : précise la valeur attendue du ClientId (dans cet exemple, 111).

✅ Cela permet d’accepter uniquement les messages provenant d’un client spécifique, améliorant ainsi la sécurité ou la gestion multi-clients.


## CONFIGURATION DES DONNÉES DANS DEVIO

??? question "Comment déclarer une donnée?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**
    2.  Réalisez l'**import base binaire** si nécessaire
    3.  Basculer le projet en **lecture/écriture**
    4.  Cliquez-gauche sur les menu déroulant de **l'interface d'échange**, puis de **l'équipement** 
    5.  Cliquez-droit sur  **Données**, puis **Nouvelle donnée**, puis selectionner le type de donné voulu.
    
    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."


Les données utilisables par MqttServer doivent être configurées pour utiliser le **Serveur OPC** :

![DEVIOIAMQTT_Donnée](DonnéeMQTT.png)

## DESCRIPTION DU FICHIER DE CONFIGURATION


Il est possible de configurer un fichier XML pour récupérer et nommer des données. Ce fichier se trouve dans le répertoire `BIN` de **DevIO**.

Le fichier s'appelle `Model_DevIOMqttServer.xml`. Il s'agit d'un **modèle** contenant des commentaires pour vous aider à comprendre la structure et le fonctionnement du code.

Vous avez deux options :   
- **Modifier directement** ce fichier modèle et le renommer en `DevIOMqttServer.xml`.   
- **Le copier** et le renommer en `DevIOMqttServer.xml` pour créer votre propre configuration personnalisée.

---

#### Exemple de fichier XML fonctionnel

Voici un exemple de fichier XML valide. Nous allons ensuite vous expliquer chaque partie du fichier afin que vous puissiez le modifier selon vos besoins.

??? abstract " exemple de XML"   

      ``` XML
            <?xml version="1.0" encoding="utf-8"?>
           <DevIOMqttServer server="DevIOMQTTServer" user ="" password="" endpoint="" certStore="" caCertificate="" clientCertificate="" clientPrivateKey=""
                 clientPrivateKeyPassword="" cleanSession="false" minInterval="60" maxInterval="60" ack="false" keepaliveInterval="30" connectTimeout="30" logFlush="true"
                 hostname="localhost" port="1883" clientId="client_id" websockets="false">
  	       <Model name = "data" filterKey="" filterValue="" publishTopic ="Technilog/Data/$EquipmentName/$DataName" qos="1" ignoreOnError="true">
		       <PublishMessage>{"$Value":"$Timestamp"  }</PublishMessage>
		       <Date format = "ISO" msSeparator ="."/>
		       <Ignore equipmentName="MODEL" />
	         </Model>
	         <Model name = "registerEqt" publishTopic ="jsonMQTT/registerEqt" qos="1">
		       <PublishMessage>{ "eq":"$EquipmentName" }</PublishMessage>
		       <Date format = "ISO" msSeparator ="."/>
		       <Ignore equipmentName="MODEL" />
  	       </Model>
  	       <Model name = "unregisterEqt" publishTopic ="jsonMQTT/unregisterEqt" qos="1">
		       <PublishMessage>{ "eq":"$EquipmentName" }</PublishMessage>
		       <Date format = "ISO" msSeparator ="."/>
		       <Ignore equipmentName="MODEL" />
  	       </Model>
  	       <Model name="connected" publishTopic="jsonMQTT/connected" qos="0" PoD="10">
		       <PublishMessage>{"timestamp":"$NowISO","server":"$ServerName", "connected":"true"}</PublishMessage>
		        <Date format = "ISO" msSeparator ="."/>
  	       </Model>
	         <Model name="closing" publishTopic="jsonMQTT/connected" qos="0" PoD="10">
		       <PublishMessage>{"timestamp":"$NowISO","server":"$ServerName", "connected":"false"}</PublishMessage>
		        <Date format = "ISO" msSeparator ="."/>
  	        </Model>
	         <LastWill topic="jsonMQTT/connected" qos="1">{"connected":"false","server":"$ServerName","lastWill":"true"}</LastWill>
	         <SubscribeTopics>
		       <Topic type ="Discovery" name ="jsonMQTT/discover/request" qos="1"/>
		       <Topic type ="Commands" name ="jsonMQTT/write" qos="2" update="1">
			       <script>
				       <![CDATA[
               -- objet interface
			         devio = DevIO.new()
        
               -- le message entrant est sérialisé dans la table incoming_message
                -- le topic entrant est dans la chaine incoming_topic
			         local msgId = incoming_message.id;
			         local equipmentName = incoming_message.nodeId;
			         local request = incoming_message.value.req;
			         local ackMode = incoming_message.ackMode;
			         local dataArray = {}
			         for k, v in pairs(incoming_message.value.arg) do
				         local element = {dataName = k, dataValue = v}
				         table.insert(dataArray, element)
			         end
        
               -- écriture de données sans information de bloc avec devio:writeData
			         devio:writeData(equipmentName, dataArray, true)
        
              -- écriture des données d'un bloc avec devio:writeBloc
			       -- devio:writeBloc(equipmentName, blocName, dataArray, true, true)
			
			        if ackMode == "APPLICATIVE" then
				       out_msg = {id = msgId, nodeId = equipmentName}
				       out_topic = "connector/v1/responses/command"
          
               -- si des informations sont retournées, le premier résultat est un topic, 
               --   le deuxième est le message à envoyer pour acquittement 
               --   et l'éventuel troisième est la QOS
				       return out_topic, out_msg
			       end
             ]]>
			      </script>
		        </Topic>
	          </SubscribeTopics>
	          <Ignore name = "_CNX" />
	         <Ignore name = "_CNX_CMD" />
	         <Ignore name = "_DATA_UPDATED" />
	         <Ignore name = "_HISTO_PENDING" />
	          <Ignore name = "_SERVER_WATCHDOG" />
           </DevIOMqttServer>

      ```
### XML la partie connexion 



??? abstract    "exemple de XML "

      ``` XML     
            <?xml version="1.0" encoding="utf-8"?>
            <DevIOMqttServer server="DevIOMQTTServer" user ="" password="" endpoint="" certStore="" caCertificate="" clientCertificate="" clientPrivateKey=""
                 clientPrivateKeyPassword="" cleanSession="false" minInterval="60" maxInterval="60" ack="false" keepaliveInterval="30" connectTimeout="30" logFlush="true"
                 hostname="localhost" port="1883" clientId="client_id" websockets="false">
      ```

Voici les différents attributs de la balise `<DevIOMqttServer>` et leur rôle :

| Attribut                  | Description                                                                 |
|---------------------------|-----------------------------------------------------------------------------|
| `server`                  | Nom du serveur DevIO MQTT à utiliser.                                      |
| `user`                    | Nom d'utilisateur pour l’authentification (laisser vide si non requis).    |
| `password`                | Mot de passe pour l’authentification (laisser vide si non requis).         |
| `endpoint`                |   ???                                  |
| `certStore`               | le chemin par le quelle devIO doit passer pour trouver les certificats               |
| `caCertificate`           | le certificat d'autorité celui qui nous cert pour valider les certificats client et pour le bon fonctionnement de devIO il faut que le fichier passe en `.pem`                                   |
| `clientCertificate`       |le certificat du client et pour le bon fonctionnement de devIO il faut que le fichier passe en `.pem`                              |
| `clientPrivateKey`        |la clé priver du client et pour defini par son certificat pour le bon fonctionnement de devIO il faut que le fichier passe en `.pem`                                               |
| `clientPrivateKeyPassword`|le mdp de la clé priver si celle ci a ete cryper                |
| `cleanSession`            |  Permet de ne pas sauvegarder la session du client dans le serveur MQTT. Les messages reçus lorsque DevI/O est hors ligne sont perdus.   |
| `minInterval`             | Intervalle de relance minimum d’une reconnexion en seconde. Doubler à chaque tentative échouée                 |
| `maxInterval`             | Intervalle de relance maximal d’une reconnexion en seconde. Le doublage s'arrête ici lors de tentatives infructueuses                 |
| `ack`                     | Activation de l’envoi non automatique des acquittements. par défaut, le mode d’acquittement automatique des messages est utilisé. Cela signifie qu’un acquittement est envoyé avant le traitement des données.             |
| `keepaliveInterval`       | Intervalle de keep-alive MQTT (en secondes).                               |
| `connectTimeout`          | Délai maximal de connexion (en secondes).                                  |
| `logFlush`                |Force l’écriture de chaque message de log pour permettre   l’ouverture et la consultation du fichier pendant le fonctionnement                         |
| `hostname`                | Adresse du serveur MQTT (ex. `localhost`).                                 |
| `port`                    | Port de connexion MQTT (par défaut `1883`).                                |
| `clientId`                | Identifiant unique du client MQTT.                                         |
| `websockets`              | Si `true`, utilise une connexion via WebSockets au lieu de TCP.            |
 


---

### XML la partie publication 



??? abstract    "exemple de publication "

      ``` XML     
            <Model name = "data" filterKey="" filterValue="" publishTopic ="" qos="1" ignoreOnError="true">
		       <PublishMessage>{"$Value":"$Timestamp"  }</PublishMessage>
		       <Date format = "ISO" msSeparator ="."/>
		       <Ignore equipmentName="MODEL" />
      ```




Cette balise permet de définir une règle de publication des données vers un **topic MQTT**.

### Attributs de `<Model>`



L’élément « Model » permet de regrouper l’ensemble des attributs et éléments essentiels pour l’encodage et l’envoie des données remontées.

#### Attributs

 Modèles de publication MQTT (`<Model>`)

Les modèles `<Model>` permettent de définir **comment les messages sont publiés** vers le broker MQTT. Ils peuvent être filtrés selon les équipements et configurés pour différentes situations (connexion, déconnexion, enregistrement...).

??? abstract "Attribut principaux"


     | Attribut            | Description                                                                                                            | Valeurs possibles                                       |
     |---------------------|--------------------------------------------------------------------------------------------------------------------------------------|-------------------------------------------|
     | `name`           | Type de modèle utilisé                                                                                             | `data`, `registerEqt`, `unregisterEqt`, `connected`, `closing` |
     | `filterKey`      | indique que le filtre doit s’appliquer sur l'identifiant client  de l'émetteur du message  MQTT                                                                     | —                                         |
     | `filterValue`    | précise la valeur attendue du ClientId                                              | —                                         |
     | `publishTopic`   | Topic MQTT utilisé pour publier les messages. Peut inclure des variables dynamiques (voir ci-dessous).                                  | Exemple : `devio/data/$EquipmentName`     |
     | `qos`            | Qualité de Service MQTT                                                                                                                 | `0`, `1`, `2` (typiquement `1`)           |
     | `ignoreOnError`  | Si `true`, ignore les erreurs de publication sans interrompre le processus. | `true` ou `fals`                                                                                      |

      **Note** : Vous pouvez insérer des variables dynamiques dans `publishTopic` avec le `$` au début de la variable
      comme :  
     `$EquipmentName`, `$DataName`, `$Type`, etc. 




 Types de modèles (`name`)



??? abstract "Types disponibles et leur fonction"

     | Type (`name`)    | Rôle                                                                                                                              |
     |------------------|-----------------------------------------------------------------------------------------------------------------------------------|
     | `data`           | Modèle principal pour la publication des données. Un modèle de ce type est **obligatoire**.                                       |
     | `registerEqt`    | Sert à publier un message **d'enregistrement** des équipements lors du démarrage ou de la création à chaud.                      |
     | `unregisterEqt`  | Envoie un message de **désenregistrement** des équipements à l'arrêt de DevIO.                                                   |
     | `connected`      | Message de **démarrage** de DevIO.                                                                                                |
     | `closing`        | Message de **fermeture** de DevIO.                                                                                                |



 Exemples de `publishTopic`


??? abstract "Cas d’usage fréquents"
     | `publishTopic`                          | Effet                                                                                                   |
     |----------------------------------------|---------------------------------------------------------------------------------------------------------|
     | `devio/data`                           | Tous les messages sont publiés sur un **topic unique**.                                                 |
     | `devio/data/$EquipmentName`            | Un topic différent est utilisé **par équipement**.                                                      |
     | `devio/data/$EquipmentName/$DataName`  | Un topic par **équipement + donnée**.                                                                   |
     | `devio/data/$DataName`                 | Les mêmes données de plusieurs équipements se retrouvent dans un **topic commun**.                      |

      **Note** : Vous pouvez insérer des variables dynamiques dans `publishTopic` avec le `$` au début de la variable




 Exemple `filterKey` / `filterValue`

Filtrer selon les équipements

Si vos équipements ont un paramètre `-EQPT` avec pour valeurs possibles `LS` ou `S500`, vous pouvez définir deux modèles distincts :

```xml
    <Model name="data" filterKey="EQPT" filterValue="LS" publishTopic="devio/data/LS" qos="1" />
    <Model name="data" filterKey="EQPT" filterValue="S500" publishTopic="devio/data/S500" qos="1" />
```

### Balise `<PublishMessage>`



La balise `<PublishMessage>` permet de définir **le contenu du message MQTT** que l’on souhaite publier.

Ce contenu doit être au **format JSON**. Comme ce JSON est intégré dans un document XML, il est important d’utiliser une **section CDATA** pour éviter les conflits de syntaxe entre les caractères spéciaux du JSON (`{}`, `"`, etc.) et le langage XML.

#### Exemple :

Bonnes pratiques

* Le contenu de `<PublishMessage>` est publié sur les topics configurés dans `<PublishTopics>`.

* Utiliser le format JSON strictement valide.

* L’encapsulation CDATA est obligatoire pour que les symboles JSON ({}, :, "…) ne perturbent pas la lecture du fichier XML.


Variables dynamiques 

Il est possible d’utiliser des variables dynamiques dans le message JSON. Ces variables seront automatiquement remplacées par leur valeur réelle lors de l’envoi :


??? abstract " Liste des variables"
    | Variable     | Signification                                        |
    | ------------ | ---------------------------------------------------- |
    | `$DataValue` | Valeur de la donnée transmise                        |
    | `$DataName`  | Nom de la donnée                                     |
    | `$Equipment` | Nom de l’équipement                                  |
    | `$Timestamp` | Horodatage de la donnée (si configuré dans `<Date>`) |
    | `$BlocName`  | Nom du bloc (si applicable)                          |


### Variables de messages ou de topics

 Variables disponibles dans les messages et topics MQTT

Lors du formatage d’un **message JSON** ou de la **chaîne de topic**, différentes variables peuvent être utilisées. Certaines servent à identifier de manière unique les messages (clé de message), d’autres fournissent des données de contexte temporel ou technique.


??? abstract " Liste des variables"

     | Variable             | Description                                                                 | Type       | Sert de clé de message |
     |----------------------|-----------------------------------------------------------------------------|------------|-------------------------|
     | `$Year`              | Année                                                                       | Int        | ❌Non                     |
     | `$Month`             | Mois                                                                        | Int        | ❌Non                     |
     | `$Day`               | Jour                                                                        | Int        | ❌Non                     |
     | `$Hours`             | Heure                                                                       | Int        | ❌Non                     |
     | `$Minutes`           | Minutes                                                                     | Int        | ❌Non                     |
     | `$Seconds`           | Secondes                                                                    | Int        | ❌Non                     |
     | `$Millisecs`         | Millisecondes                                                               | Int        | ❌Non                     |
     | `$Timestamp`         | Timestamp (ms depuis 01/01/1970 UTC)                                        | Int        | ✅ Oui                  |
     | `$Date`              | Format de la date                                               | Str        | ✅ Oui                  |
     | `$Now`               | Timestamp actuel (secondes)                                                 | Int        | ❌Non                     |
     | `$NowISO`            | Horodatage ISO 8601                                                         | Str        | ❌Non                     |
     | `$Value`             | Valeur de la donnée                                                         | Selon donnée | ❌Non                   |
     | `$State`             | Statut de la donnée                                                         | Int        | ❌Non                     |
     | `$ObjectType`        | Type de la donnée                                                           | Int        | ❌Non                     |
     | `$Type`              | Type d’accès à la donnée                                                    | Int        | ❌Non                     |
     | `$EquipmentName`     | Nom de l’équipement                                                         | Str        | ✅ Oui                  |
     | `$EquipmentParameters` | Paramètres de l’équipement                                               | Str        | ✅ Oui                  |
     | `$EquipmentAddress`  | Adresse de l’équipement                                                     | Str        | ✅ Oui                  |
     | `$DataName`          | Nom de la donnée                                                            | Str        | ✅ Oui                  |
     | `$DataAddress`       | Adresse de la donnée                                                        | Str        | ✅ Oui                  |
     | `$BlocName`          | Nom du bloc                                                                 | Str        | ✅ Oui                  |
     | `$ServerName`        | Nom du serveur                                                              | Str        | ✅ Oui                  |
     | `$ServerVersion`     | Version du serveur                                                          | Str        | ✅ Oui                  |
     | `$IsHisto`           | Indique si la donnée est historique                                         | Bool       | ❌Non                     |
     | `$RecordType`        | Type d’enregistrement de la donnée                                          | Int        | ✅ Oui                  |
     | `$HistoValue`        | Valeur lue depuis les historiques                                           | Bool       | ✅ Oui                  |
     | `$Alarm`             | Donnée marquée comme alarme                                                 | Bool       | ✅ Oui                  |
     | `$Internal`          | Donnée interne DevIO (ex: `_CNX`)                                           | Bool       | ✅ Oui                  |
     | `$Family`            | Numéro de famille                                                           | Int        | ✅ Oui                  |
     | `$AlarmFamily`       | Indique si la donnée appartient à une famille d’alarme                      | Bool       | ✅ Oui                  |
     | `$ObjectTypeName`    | Libellé du type de donnée                                                   | Str        | ✅ Oui                  |

</details>



 Remarques importantes

- Lorsqu’un **tableau de données** est présent dans un message JSON, il permet **l'accumulation de plusieurs valeurs** dans un seul message.
- Si **aucun tableau n'est défini**, seule la **dernière valeur est retenue** par période de consolidation (`period` de `DevIOMqttServer`).
- Un message est généré à partir des informations clés extraites juste avant le tableau JSON .


??? abstract " Exemple de message JSON (`JSONMQTT`)"
 

     ```json
     {
      "equipmentName": "$EquipmentName",
       "values": [
        {
          "dataName": "$DataName",
         "timestamp": "$Timestamp",
         "dataValue": "$Value"
      }
     ]
     }
     ```


### Balise `<Date>`

L’élément <Date> permet de spécifier le format des dates utilisées dans les messages échangés. Il accepte plusieurs styles de formats selon les besoins de l’application.


Détails des attributs

| Attribut      | Description                                                                                  | Obligatoire | Valeurs possibles                                                                                                                                                                                                                                                          |
| ------------- | -------------------------------------------------------------------------------------------- | ----------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `format`      | Définit le format de la date à utiliser.                                                     | ✅ Oui       | - `ISO` : format standard `AAAA-mm-jjThh:mi:ss.msZ`<br>- `UNIX` : timestamp en secondes depuis le 01/01/1970 à 00:00 UTC<br>- Format personnalisé utilisant les variables : `$Year`, `$Month`, `$Day`, `$Hours`, `$Minutes`, `$Seconds`, `$Millisecs`, `$Timestamp` |
| `msSeparator ` | Spécifie le séparateur des millisecondes (uniquement utile avec le format `ISO`). Optionnel. | ❌ Non       | Chaîne de caractères, par exemple `"."`, `","`, etc.                                                                                                                                                                                                                       |

!!! tip "Remarques :"
     * Le format personnalisé permet une flexibilité totale sur la forme de la date, en combinant les variables listées.

     * L’attribut msSeparator ne doit être utilisé que si le format choisi est ISO.

     * Pour le format UNIX, seule la valeur numérique des secondes depuis l’époque (epoch) est attendue.


### Balise `<Ignore>`


L’élément `<Ignore>` permet de **filtrer des données spécifiques** afin qu’elles soient **exclues des actions de lecture ou d’écriture** via MQTT.

 Syntaxe

```xml
<Ignore name="nom_de_la_donnée" />
```

| Attribut        | Description                                    |
| --------------- | ---------------------------------------------- |
| `name` | Nom de l’équipement à ignorer (ex. `"MODEL"`). |



#### Comportement

-Toutes les données spécifiées via un ou plusieurs éléments <Ignore> seront ignorées lors des opérations de lecture et d’écriture.

-Il est possible d'utiliser plusieurs balises <Ignore> pour exclure plusieurs données.

#### Remarque importante

La donnée spéciale **_CNX** ne doit pas être ignorée si vous souhaitez gérer les connexions/déconnexions distantes entre :

- une instance DevIO utilisant le module **MqttServer** et une instance utilisant **JSONMQTTV2**



### LastWill

??? abstract    "exemple de LastWill "

     ``` XML
      <LastWill topic="jsonMQTT/connected" qos="1">{"connected":"false","server":"$ServerName","lastWill":"true"}</LastWill>
     ```


Le **testament MQTT** est un message enregistré lors de la connexion au broker MQTT. Il est automatiquement diffusé par le broker aux clients abonnés si DevIO est déconnecté de manière inattendue :

- Perte de communication

- Arrêt inopiné du service




??? abstract " Attributs de l’élément"
     | Attribut | Description                                                       |
     | -------- | ----------------------------------------------------------------- |
     | `topic`  | Le **topic** sur lequel le message de testament sera publié       |
     | `qos`    | La **qualité de service (QoS)** utilisée pour diffuser le message |

!!! warning 
     Le contenu du message de testament est un modèle JSON pouvant contenir une seule variable : $ServerName.

     Cela s’explique par le fait que le message est enregistré dès la connexion, avant que d’autres variables soient disponibles.


## Exemple de configuration : `<SubscribeTopics>`

Cette section permet de définir les **topics MQTT en écoute**, ainsi que les scripts de traitement des messages reçus.

??? abstract    "exemple de suscription "

      ```xml
          <SubscribeTopics>
          <Topic type="Discovery" name="jsonMQTT/discover/request" qos="1"/>
          <Topic type="Commands" name="jsonMQTT/write" qos="2" update="1">
             <script>
             <![CDATA[
              -- Objet interface
              devio = DevIO.new()

              -- Le message entrant est désérialisé dans la table `incoming_message`
              -- Le topic d’origine est contenu dans la chaîne `incoming_topic`
              local msgId = incoming_message.id
              local equipmentName = incoming_message.nodeId
              local request = incoming_message.value.req
              local ackMode = incoming_message.ackMode
              local dataArray = {}

              for k, v in pairs(incoming_message.value.arg) do
                   local element = {dataName = k, dataValue = v}
                  table.insert(dataArray, element)
              end

              -- Écriture des données sans information de bloc
              devio:writeData(equipmentName, dataArray, true)

              -- Pour écrire un bloc complet, utilisez :
              -- devio:writeBloc(equipmentName, blocName, dataArray, true, true)

              if ackMode == "APPLICATIVE" then
                  out_msg = {id = msgId, nodeId = equipmentName}
                  out_topic = "connector/v1/responses/command"

                  -- Si des informations sont retournées :
                  -- - Le premier résultat est le topic
                  -- - Le deuxième est le message à envoyer
                  -- - Le troisième (optionnel) est la QoS
                  return out_topic, out_msg
              end
                          ]]>
                      </script>
                  </Topic>
              </SubscribeTopics>
      ```

Attributs de `<Topic>`

| Attribut | Description                                                            |
| -------- | ---------------------------------------------------------------------- |
| `type`   | Type du topic : `Discovery`, `Commands`, etc.                          |
| `name`   | Nom du topic MQTT à écouter.                                           |
| `qos`    | Qualité de service du topic MQTT (0, 1 ou 2).                          |
| `update` | Si présent et à `1`, permet la mise à jour automatique à la réception. |

Balise `<script>`

La balise `<script>` contient un script Lua exécuté à chaque réception de message sur le topic.
Le message MQTT reçu est analysé, puis traité par la logique définie dans ce script.

Principales variables utilisées :

* incoming_message : contient le message JSON reçu, converti en table Lua.

* incoming_topic : contient le nom du topic MQTT ayant reçu le message.

* devio : interface de communication DevIO (lecture/écriture de données).

Le script peut retourner :

* out_topic : le topic MQTT de réponse.

* out_msg : le message JSON à publier en réponse.

### DevIOMqttServer.Script

Cet élément permet de spécifier un script LUA destiné à préparer dynamiquement les paramètres de connexion au serveur MQTT, dans le cas où ceux-ci ne sont pas connus à l’avance.

Les attributs de la balise <DevIOMqttServer.Script> sont libres.

Chaque attribut devient une variable Lua accessible dans le script.

Le script doit retourner un tableau associatif (table Lua) contenant les attributs calculés à injecter dans le bloc DevIOMqttServer.

??? abstract    "exemple de script calculant `<user>` et `<password>`"

               ``` LUA
                    <DevIOMqttServer.Script key="xxxx" device="TestDevIOGW"><![CDATA[
                    local sha256 = require("sha256")
                    local base64 = require("base64")

                    -- Création du nom d’utilisateur à partir des paramètres
                    local user = key .. '/' .. device

                    -- Calcul du mot de passe (exemple fictif avec HMAC-SHA256)
                    local password = sha256.hmac_sha256(base64.decode(key))

                    -- Retour des paramètres calculés
                    return {
                    user = user,
                    password = password
                    }
                    ]]></DevIOMqttServer.Script>
               ```

## PRINCIPE DE FONCTIONNEMENT DE L’AUTO DÉCOUVERTE

#### Auto-découverte MQTT (`Discovery`)

Le module `MqttServer` permet une **auto-découverte** des équipements ou des données disponibles. Cette fonctionnalité repose sur la réception de messages sur un topic configuré avec le type `Discovery`. 

Lorsqu’un message est reçu sur un tel topic, DevIO répond automatiquement sur un topic spécifié (`responseTopic`) selon le contenu du champ `equipmentName`.

#### Structure du message `Discovery` reçu

```json
{
  "equipmentName": "nom_de_l_equipement",
  "responseTopic": "topic/de/reponse"
}
``` 

| Champ           | Description                                                        |
| --------------- | ------------------------------------------------------------------ |
| `equipmentName` | Le nom de l’équipement dont on souhaite obtenir les détails.       |
| `responseTopic` | Le topic sur lequel DevIO doit publier la réponse à cette demande. |

 Réponses possibles

-  Découverte des données d’un équipement

Si equipmentName est spécifié et reconnu par DevIO, celui-ci renvoie la liste des données associées à cet équipement, groupées par blocs si applicable.

??? abstract " Exemple de réponse JSON "

     ```json
     {
      "dataDiscover": {
        "NomDuBloc": [
      {
         "dataName": "NomDeLaDonnee",
         "format": 13,
         "histo": 1,
         "type": 2
       }
      ]
      },
      "equipmentName": "NomDeLEquipement"
     }
     ``` 

??? abstract " Description des champs "

     | Champ      | Description                                                                                       |
     | ---------- | ------------------------------------------------------------------------------------------------- |
     | `dataName` | Nom de la donnée.                                                                                 |
     | `format`   | Format de la donnée (voir tableau ci-dessous).                                                    |
     | `histo`    | Présence de la donnée dans l’historique (`1 = oui`, `0 = non`).                                   |
     | `type`     | Type d’accès à la donnée :<br> `0 = lecture seule`, `1 = écriture seule`, `2 = lecture/écriture`. |

??? abstract " Formats de données (format) "

     | Code | Type de données                    |
     | ---- | ---------------------------------- |
     | 8    | booléen                            |
     | 9    | octet (byte)                       |   
     | 12   | entier long non signé (uint32)     |
     | 13   | entier long signé (int32)          |
     | 14   | entier non signé 16 bits (uint16)  |
     | 15   | entier signé 16 bits (int16)       |
     | 18   | flottant                           |
     | 19   | réel (flottant)                    |
     | 20   | tableau                            |
     | 22   | chaîne de caractères (string/char) |

!!! tip 
     Si la donnée est un tableau ou une chaîne, d'autres champs comme size ou element peuvent être précisés pour décrire leur structure.

Découverte de la liste des équipements

Si le champ equipmentName est vide, le module retourne la liste complète des équipements connus par DevIO.

 Exemple de réponse JSON
```json
{
  "equipments": [
    "Equipement1",
    "Equipement2"
  ]
}
``` 

!!! warnig "Remarques"
     Cette fonctionnalité est utile pour intégrer dynamiquement les équipements dans des systèmes externes via MQTT, sans configuration manuelle.

Les topics Discovery doivent être déclarés avec type="Discovery" dans la configuration <SubscribeTopics>.



## FORMAT DES MESSAGES DE COMMANDES

#### Écriture de commandes MQTT (`Commands`)

Les messages reçus sur un topic de type `Commands` permettent de déclencher des **écritures de données** dans un équipement DevIO via MQTT. Ce type de message est utilisé pour modifier des valeurs à distance, individuellement ou par bloc.

---


??? abstract " Structure attendue du message `Commands` "
     ```json
     {
       "equipmentName": "nom_de_l_equipement",
       "blocName": "nom_du_bloc",
       "data": [
         {
            "dataName": "nom_de_la_donnee",
            "dataValue": "valeur"
         }
      ],
      "write": "true"
     }
     ``` 

??? abstract " Paramètres : "
     | Champ           | Description                                                                                                                                                                            |
     | --------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
     | `equipmentName` | Le nom de l’équipement cible.                                                                                                                                                          |
     | `blocName`      | (Optionnel) Le nom du bloc de données. Si vide, les données ne sont pas associées à un bloc.                                                                                           |
     | `data`          | Liste des données à écrire, chacune avec son nom et sa valeur.                                                                                                                         |
     | `write`         | Booléen (`true` ou `false`) indiquant si la donnée spéciale `_State` du bloc doit être écrite.<br>- `false` si le bloc contient `-SINGLEWRITE` dans ses paramètres.<br>- `true` sinon. |


Exemple complet :
```json
{
  "equipmentName": "001",
  "blocName": "bloc",
  "data": [
    {
      "dataName": "Temperature",
      "dataValue": "20"
    },
    {
      "dataName": "Luminosite",
      "dataValue": "10"
    }
  ],
  "write": "false"
}
```

!!! warning 
    Les données internes suivantes doivent être préfixées par REMOTE_ lorsqu’elles sont utilisées avec un équipement DevIO via le module MqttServer :

        CNX, CNX_CMD, CNX_IN, CNX_OUT, Polling, IOCTRL, IOCTRL_STATE, IOCTRL_STATE_H, CNX_CHANNEL, ChannelState, ChannelName, State

Exemple : 

```json
{
  "dataName": "REMOTE_CNX",
  "dataValue": "1"
}
```

Cette structure permet de piloter précisément un ou plusieurs équipements à distance via MQTT, avec un comportement configurable par bloc.



## CONFIGURATION DE L’IOT HUB AZURE

Le paramétrage de la connexion MQTT avec **l’iot hub** azure est décrit ci-dessous :

### Paramétrage du serveur «DevIOStudio»



Pour établir une communication entre le module `MqttServer` et **Azure IoT Hub**, voici les paramètres à utiliser :

IMAGE

??? abstract " Paramètres "
     | Élément              | Valeur attendue                                              |
     |----------------------|--------------------------------------------------------------|
     | **Adresse MQTT**     | `{iothub host name}.azure-devices.net`                      |
     | **Port MQTT**        | `8883`                                                      |
     | **Client ID**        | `{device id}` (identifiant unique de l'équipement)          |
     | **Websockets**       | `Non` (la connexion doit être effectuée **sans Websockets**) |

>  Le `device id` doit correspondre au nom exact de l’appareil enregistré dans Azure IoT Hub.

---

Ces paramètres sont indispensables pour assurer une **connexion sécurisée** en TLS avec le cloud Azure via le protocole MQTT.


#### Paramétrage du serveur «fichier de configuration xml»


La connexion au service **Azure IoT Hub** peut se faire via une **authentification par certificats X.509**. Le type de certificat utilisé détermine les paramètres de configuration requis.

---

####   Certificat X.509 auto-signé

> Cette méthode repose sur l'utilisation d’un **certificat auto-signé**, c’est-à-dire généré localement sans autorité externe. Azure IoT Hub valide ce certificat via **l’empreinte numérique (thumbprint)**.

IMAGE

####  Conditions
- Fonctionne **uniquement** avec l’**authentification par empreinte numérique**.
- L’empreinte doit être **déclarée lors de la création du device** dans Azure IoT Hub.

 
??? abstract " Paramètres requis dans le fichier XML : "

     | Attribut               | Description                                                    |
     |------------------------|----------------------------------------------------------------|
     | `caCertificate`        | Certificat CA (exemple : DigiCert Baltimore Root). Utilisé pour sécuriser la connexion TLS. |
     | `selfSignedCertificate`| Le certificat X.509 auto-signé (incluant **clé publique et privée**). |
     | `user`                 | Format : `{iothub host name}.azure-devices.net/{deviceId}` |
     | `password`             | Vide (`""`) – **non utilisé**. |

 
??? abstract " Exemple de certificat `caCertificate` "
     ```text
     -----BEGIN CERTIFICATE-----
     MIIDdzCCAl+gAwIBAgIEAgAAuTANBgkqhkiG9w0BAQUFADBaMQswCQYDVQQGEwJJ
     RTESMBAGA1UEChMJQmFsdGltb3JlMRMwEQYDVQQLEwpDeWJlclRydXN0MSIwIAYD
     VQQDExlCYWx0aW1vcmUgQ3liZXJUcnVzdCBSb290MB4XDTAwMDUxMjE4NDYwMFoX
     DTI1MDUxMjIzNTkwMFowWjELMAkGA1UEBhMCSUUxEjAQBgNVBAoTCUJhbHRpbW9y
     ZTETMBEGA1UECxMKQ3liZXJUcnVzdDEiMCAGA1UEAxMZQmFsdGltb3JlIEN5YmVy
     VHJ1c3QgUm9vdDCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBAKMEuyKr
     mD1X6CZymrV51Cni4eiVgLGw41uOKymaZN+hXe2wCQVt2yguzmKiYv60iNoS6zjr
     IZ3AQSsBUnuId9Mcj8e6uYi1agnnc+gRQKfRzMpijS3ljwumUNKoUMMo6vWrJYeK
     mpYcqWe4PwzV9/lSEy/CG9VwcPCPwBLKBsua4dnKM3p31vjsufFoREJIE9LAwqSu
     XmD+tqYF/LTdB1kC1FkYmGP1pWPgkAx9XbIGevOF6uvUA65ehD5f/xXtabz5OTZy
     dc93Uk3zyZAsuT3lySNTPx8kmCFcB5kpvcY67Oduhjprl3RjM71oGDHweI12v/ye
     jl0qhqdNkNwnGjkCAwEAAaNFMEMwHQYDVR0OBBYEFOWdWTCCR1jMrPoIVDaGezq1
     BE3wMBIGA1UdEwEB/wQIMAYBAf8CAQMwDgYDVR0PAQH/BAQDAgEGMA0GCSqGSIb3
     DQEBBQUAA4IBAQCFDF2O5G9RaEIFoN27TyclhAO992T9Ldcw46QQF+vaKSm2eT92
     9hkTI7gQCvlYpNRhcL0EYWoSihfVCr3FvDB81ukMJY2GQE/szKN+OMY3EU/t3Wgx
     jkzSswF07r51XgdIGn9w/xZchMB5hbgF/X++ZRGjD8ACtPhSNzkE1akxehi/oCr0
     Epn3o0WC4zxe9Z2etciefC7IpJ5OCBRLbf1wbWsaY71k5h+3zvDyny67G7fyUIhz
     ksLi4xaNmjICq44Y3ekQEe5+NauQrz4wlHrQMz2nZQ/1/I6eYs9HRCwBXbsdtTLS
     R9I4LtD+gdwyah617jzV/OeBHRnDJELqYzmp
     -----END CERTIFICATE-----
     ```

Cette méthode repose sur un certificat émis par une autorité reconnue (ex. DigiCert, Let's Encrypt...).

Conditions

L’IoT Hub valide automatiquement la chaîne de confiance du certificat.

L’empreinte n’a pas besoin d’être enregistrée manuellement.

IMAGE

 Paramètres requis dans le fichier XML :

| Attribut        | Description                                                |
| --------------- | ---------------------------------------------------------- |
| `caCertificate` | Certificat CA utilisé pour la chaîne de confiance.         |
| `user`          | Format : `{iothub host name}.azure-devices.net/{deviceId}` |
| `password`      | Vide (`""`) – **non utilisé**.                             |


Remarques importantes

Le certificat doit être encodé en PEM, incluant les balises :

-----BEGIN CERTIFICATE----- ... -----END CERTIFICATE-----

Pour les auto-signés : aussi -----BEGIN PRIVATE KEY----- ... -----END PRIVATE KEY-----

Assurez-vous que le deviceId utilisé dans user correspond exactement à celui déclaré dans Azure IoT Hub.