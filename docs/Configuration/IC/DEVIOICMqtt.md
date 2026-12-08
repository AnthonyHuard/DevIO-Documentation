---
module: ICMqtt
version: '1.0'
executable: DevIOICMqtt.exe
kit: setup_DevIOICMqtt
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options et comportement vérifiés sur DevI/O 17.5
    version: '1.0'
---

# DevIOICMqtt

## Introduction

**DevIOICMqtt** est l'interface canal **MQTT** de DevI/O. Elle se connecte à un broker MQTT en tant que client et met le broker à la disposition des interfaces d'échanges : elle s'abonne aux topics qu'elles déclarent, leur transmet les messages reçus et publie les messages qu'elles émettent. Elle est livrée par le kit `setup_DevIOICMqtt`.

**Fonctions supportées :**

| Fonction | Prise en charge |
|---|---|
| Connexion à un broker en TCP (`tcp://`) ou TLS (`ssl://`) | Oui |
| Connexion par WebSocket (`ws://`) ou WebSocket sécurisé (`wss://`) | Oui |
| Authentification par nom d'utilisateur et mot de passe | Oui |
| Authentification par certificat client | Oui |
| Abonnement à des topics, avec caractères génériques `+` et `#` | Oui |
| Publication des messages des interfaces d'échanges | Oui |
| Qualité de service 0, 1 et 2 | Oui |
| Reconnexion automatique au broker | Oui |
| Acquittement des messages reçus par l'interface d'échanges (`-ACK`) | Oui |
| Durée de session et délai d'inactivité du jeu de paramètres canal | Non |

**Prérequis :**

-   Une interface d'échanges qui communique par MQTT, par exemple [DevIOIEJSONMQTTV2](../IE/DEVIOIEJSONMQTTv2.md).
-   Un broker MQTT joignable depuis le poste DevI/O, et le port correspondant ouvert dans le pare-feu.
-   Pour TLS : le fichier PEM des certificats de confiance (et, si le broker l'exige, le fichier PEM du certificat client) placé dans le dossier du projet DevI/O.
-   Pour recevoir des messages : un fichier des topics par interface d'échanges, placé dans le dossier du projet (voir « Fichier des topics »).

### Principe de fonctionnement

**Un client MQTT par canal** : le serveur DevI/O lance `DevIOICMqtt.exe` une fois pour chaque canal utilisé. Chaque canal ouvre sa propre connexion à un broker ; pour utiliser deux brokers, il faut deux canaux.

**Connexion au broker** : la connexion est établie lorsque le serveur DevI/O transmet au canal ses appels entrants. Le canal lit alors les fichiers des topics des interfaces d'échanges déclarées dans les appels entrants, se connecte au broker, puis s'abonne aux topics. Si la connexion échoue, la bibliothèque MQTT réessaie automatiquement (voir « Reconnexion au broker »).

**Messages reçus** : un message reçu sur un topic abonné est transmis à l'interface d'échanges qui a déclaré ce topic, avec le nom du topic reçu, sa qualité de service, son identifiant et l'adresse d'appel (`callAddress`) associée au topic dans le fichier des topics. L'interface d'échanges retrouve l'équipement concerné grâce à cette adresse d'appel.

**Messages publiés** : lorsqu'une interface d'échanges émet un message vers un équipement, elle fournit le topic, la qualité de service et le contenu. Le canal le publie sur le broker. Les topics de publication ne sont pas à déclarer dans le fichier des topics.

**Connexion des équipements** : la demande de connexion d'un équipement est acceptée immédiatement par le canal, que le broker soit connecté ou non.

## Configuration

Les paramètres communs aux interfaces d'échanges sont décrits dans [Paramètres communs des interfaces d'échanges](../IE/parametres-communs.md). Les arguments `-SERVER`, `-NAME`, `-HANDLE` et `-NUMBER` sont ajoutés par le serveur DevI/O : ils ne sont pas à saisir.

### 1. Déclaration de l'interface canal

**Étapes :**

1.  Dans DevI/O Studio, créer une interface canal (**Nouvelle interface canal**).
2.  Choisir l'exécutable `DevIOICMqtt.exe`.
3.  Saisir dans **Arguments** les options communes à tous les canaux de l'interface canal (voir le tableau ci-dessous).

#### Arguments de l'interface canal et des canaux

Ces options se placent dans les arguments de l'interface canal ou dans ceux d'un canal. Si une option figure aux deux endroits, c'est la valeur de l'interface canal qui est retenue.

**Broker et authentification :**

| Option | Description | Valeur par défaut |
|---|---|---|
| `-BROKER` | Adresse du broker : `[<schéma>://]<hôte>[:<port>]`, avec le schéma `tcp`, `ssl`, `ws` ou `wss`. Voir « Adresse du broker ». | aucune |
| `-ID` | Identifiant du client MQTT présenté au broker. Sans `-ID`, l'identifiant est vide. | aucune |
| `-USER` | Nom d'utilisateur transmis au broker. N'est transmis que s'il est renseigné. | aucune |
| `-PWD` | Mot de passe transmis au broker. N'est transmis que s'il est renseigné. | aucune |
| `-WS` | Utilise WebSocket lorsque `-BROKER` ne précise pas de schéma (`ws://`, ou `wss://` avec `-PEM`). Sans effet si le schéma est indiqué. | sans valeur |

**TLS :**

| Option | Description | Valeur par défaut |
|---|---|---|
| `-PEM` | Nom du fichier PEM des certificats de confiance, utilisé pour vérifier le certificat du broker. Le fichier est cherché dans le dossier du projet ; l'extension peut être omise. Obligatoire avec `ssl://` et `wss://`. Lorsque `-BROKER` ne précise pas de schéma, sa présence fait choisir `ssl://` (ou `wss://` avec `-WS`). | aucune |
| `-CPEM` | Nom du fichier PEM du certificat client, avec sa clé privée, pour l'authentification par certificat. Le fichier est cherché dans le dossier du projet ; l'extension peut être omise. N'est utilisé qu'en TLS. | aucune |

**Session et qualité de service :**

| Option | Description | Valeur par défaut |
|---|---|---|
| `-QOS` | Qualité de service par défaut : `0`, `1` ou `2`. Elle s'applique aux abonnements dont le topic n'indique pas de qualité de service, et aux publications pour lesquelles l'interface d'échanges n'en indique pas. Toute autre valeur numérique empêche le démarrage (« Error: Bad -QOS parameter »). | 0 |
| `-CLNS` | Ouvre une session propre (« clean session ») : le broker ne conserve pas les abonnements ni les messages en attente entre deux connexions. Le canal renouvelle alors ses abonnements à chaque reconnexion. Sans `-CLNS`, la session est conservée par le broker. | sans valeur |
| `-KAI` | Intervalle de maintien de connexion (keep-alive) MQTT, en secondes. 0 : valeur par défaut de la bibliothèque MQTT livrée, soit 60 secondes. | 0 |
| `-ACK` | Désactive l'acquittement automatique des messages reçus : les messages en qualité de service 1 et 2 sont acquittés auprès du broker lorsque l'interface d'échanges le demande. Sans `-ACK`, la bibliothèque MQTT les acquitte dès leur réception et les demandes d'acquittement de l'interface d'échanges sont ignorées. | sans valeur |

**Reconnexion :**

| Option | Description | Valeur par défaut |
|---|---|---|
| `-MININT` | Délai, en secondes, avant la première tentative de reconnexion au broker. Il double à chaque échec, sans dépasser `-MAXINT`. | 60 |
| `-MAXINT` | Délai maximal, en secondes, entre deux tentatives de reconnexion. | 60 |

**Traces :**

| Option | Description | Valeur par défaut |
|---|---|---|
| `-LOG` | Enregistre les traces du canal dans un fichier journal. Si **Traces écran** est coché sur le canal, les traces sont aussi affichées. | sans valeur |
| `-TRACE` | Ajoute aux traces du canal les traces internes de la bibliothèque MQTT, précédées de leur niveau (`TRACE_MAXIMUM`, `TRACE_MEDIUM`, `TRACE_MINIMUM`, `TRACE_PROTOCOL`, `LOG_ERROR`, `LOG_SEVERE`, `LOG_FATAL`). | sans valeur |

**Remarque** : `-QOS` attend un nombre. Une valeur texte comme `Qos1` est lue comme 0, sans message d'erreur. Les valeurs `Qos0`, `Qos1` et `Qos2` ne s'emploient que dans le fichier des topics.

### 2. Déclaration des canaux

**Étapes :**

1.  Créer un canal (**Nouveau canal**) rattaché à l'interface canal.
2.  Renseigner **Mnémonique** et **Adresse**.
3.  Saisir dans **Arguments** les options propres à ce canal (même liste que ci-dessus), par exemple `-BROKER` et `-ID` lorsque chaque canal se connecte à un broker différent.
4.  Cocher **Traces écran** pour afficher les traces du canal.

Le jeu de paramètres canal (durée de session maximum, délai d'inactivité) n'est pas géré par DevIOICMqtt.

### 3. Appels entrants et fichier des topics

Le groupe **Appels entrants** du canal associe chaque interface d'échanges qui reçoit des messages à un fichier des topics :

| Paramètre de l'appel entrant | Description |
|---|---|
| `-MQ <nom>` | Fichier des topics de cette interface d'échanges : `<nom>.xml`, dans le dossier du projet DevI/O. |

Chaque interface d'échanges déclarée dans les appels entrants doit avoir son paramètre `-MQ`.

**Attention** : un appel entrant sans `-MQ` (« Bad parameter INCOMING_CALL ... »), un fichier des topics introuvable ou invalide, interrompt le traitement de tous les appels entrants du canal : le canal ne se connecte pas au broker.

#### Fichier des topics

```xml
<?xml version="1.0" encoding="utf-8"?>
<Topics>
    <Model name="Capteurs">
        <Topic callAddress="-MQ CAPTEURS" qos="Qos1">usine/capteurs/#</Topic>
        <Topic callAddress="-MQ CAPTEURS" qos="Qos1">jsonMQTT/discover/response</Topic>
    </Model>
</Topics>
```

| Élément ou attribut | Description |
|---|---|
| `Topics` | Élément racine. |
| `Model` | Regroupe des topics. L'attribut `name` est libre ; il sert à rattacher des éléments `Device` (voir ci-dessous). |
| `Topic` | Un abonnement. Le contenu de l'élément est le nom du topic ; les caractères génériques `+` (un niveau) et `#` (tous les niveaux suivants) sont admis. |
| `callAddress` | Obligatoire. Adresse d'appel associée aux messages reçus sur ce topic. Elle doit être identique, sans tenir compte de la casse, à l'adresse d'appel des équipements concernés (voir étape 4). Un élément `Topic` sans `callAddress` arrête la lecture du modèle. |
| `qos` | `Qos0`, `Qos1` ou `Qos2`. En son absence, la qualité de service `-QOS` du canal est utilisée. Une autre valeur fait échouer l'abonnement (« Quality of service(...) not valid »). |

#### Modèles instanciés (`Device`)

Un élément `Device` décline un modèle pour plusieurs équipements. Ses attributs `p1`, `p2`… remplacent `$1`, `$2`… dans `callAddress` et dans le nom des topics du modèle désigné par l'attribut `model`. Chaque élément `Device` produit un jeu de topics.

```xml
<?xml version="1.0" encoding="utf-8"?>
<Topics>
    <Model name="Station">
        <Topic callAddress="-MQ $1" qos="Qos1">stations/$1/mesures</Topic>
    </Model>
    <Device model="Station" p1="ST01"/>
    <Device model="Station" p1="ST02"/>
</Topics>
```

Ce fichier abonne le canal à `stations/ST01/mesures` (adresse d'appel `-MQ ST01`) et à `stations/ST02/mesures` (adresse d'appel `-MQ ST02`).

-   Dans un modèle instancié, un topic n'est retenu que si son nom ou son `callAddress` contient `$1`. `$2`, `$3`… ne sont remplacés que dans une chaîne qui contient aussi `$1`.
-   Un modèle qui contient `$` sans élément `Device` correspondant rend le fichier invalide (« The list of topics is empty check the XML file »).
-   En 17.5, les valeurs `p1`, `p2`… s'ajoutent d'un élément `Device` à l'autre, même lorsqu'ils désignent des modèles différents. N'utiliser des éléments `Device` que pour un seul modèle par fichier.

### 4. Adresse d'appel des équipements

Dans la fenêtre de l'équipement, le groupe **Appels sortants** associe le canal à une adresse d'appel. Pour DevIOICMqtt, l'adresse d'appel est une chaîne libre qui relie l'équipement à ses topics :

-   **Réception** : les messages reçus sur un topic sont transmis avec le `callAddress` de ce topic ; l'adresse d'appel de l'équipement doit lui être identique, sans tenir compte de la casse.
-   **Publication** : les messages publiés pour l'équipement sont rattachés à son adresse d'appel dans les traces du canal.

Le format de l'adresse d'appel attendu par chaque interface d'échanges est décrit dans sa fiche (par exemple `-MQ JSONMQTT` pour [DevIOIEJSONMQTTV2](../IE/DEVIOIEJSONMQTTv2.md)).

### 5. Exemple de fichier d'import XML

Interface canal MQTT avec un canal connecté en TLS à un broker, l'interface d'échanges `IE_JSONMQTT` en appel entrant avec le fichier des topics `JSONMQTT.xml`, et un équipement :

```xml
<IC Mnemonic="IC_Mqtt" Program="DevIOICMqtt.exe" Arguments="-LOG">
  <Channel Mnemonic="Canal_MQTT" Address="Canal_MQTT" Arguments="-BROKER ssl://broker.exemple.local -PEM ca -ID DevIO_Site1 -USER devio -PWD motdepasse -QOS 1" ChannelParameters="_CParam_NULL" Trace="1">
    <In Interface="IE_JSONMQTT" Parameters="-MQ JSONMQTT"/>
  </Channel>
</IC>
...
<Connection Channel="Canal_MQTT" Parameters="_CParam_NULL" DeviceCall="-MQ JSONMQTT"/>
```

Le fichier `ca.pem` (ou `ca` avec une autre extension) doit se trouver dans le dossier du projet. Sans port, l'adresse `ssl://broker.exemple.local` devient `ssl://broker.exemple.local:8883`.

## Détails techniques

### Adresse du broker

| `-BROKER` | Adresse utilisée |
|---|---|
| Avec schéma `tcp://`, `ssl://`, `ws://` ou `wss://` | Telle quelle. `-WS` est sans effet et `-PEM` ne change pas le schéma. |
| Avec un autre schéma (`mqtt://`, `http://`…) | Le canal ne démarre pas : « Error: mqtt protocol not supported(...) ». |
| Sans schéma, sans `-PEM` | `tcp://<adresse>`, ou `ws://<adresse>` avec `-WS`. |
| Sans schéma, avec `-PEM` | `ssl://<adresse>`, ou `wss://<adresse>` avec `-WS`. |

Lorsque l'adresse ne contient pas de port, le canal ajoute le port par défaut du schéma :

| Schéma | Ajout |
|---|---|
| `tcp://` | `:1883` |
| `ssl://` | `:8883` |
| `ws://` | `:80/mqtt` |
| `wss://` | `:443/mqtt` |

Pour un broker WebSocket dont le chemin n'est pas `/mqtt`, indiquer l'adresse complète avec le port et le chemin, par exemple `wss://broker.exemple.local:8084/ws`.

### TLS et certificats

-   Le certificat présenté par le broker est vérifié à l'aide des certificats de confiance du fichier `-PEM`.
-   Le fichier `-CPEM` contient le certificat client ; sa clé privée doit figurer dans le même fichier. DevIOICMqtt ne propose pas de mot de passe de clé privée.
-   Les deux fichiers sont cherchés dans le dossier du projet. Sans extension, le premier fichier `<nom>.*` trouvé est utilisé.
-   Version MQTT : le canal tente d'abord MQTT 3.1.1, puis MQTT 3.1 en cas d'échec (comportement par défaut de la bibliothèque MQTT livrée).

### Reconnexion au broker

-   **Échec de la première connexion** : le journal affiche le motif (par exemple « Connection Refused, bad user name or password ») puis « The client connection to the broker(...) failed ». La bibliothèque MQTT réessaie ensuite automatiquement ; une fois connecté, le canal s'abonne aux topics.
-   **Perte de connexion** : le journal affiche « MqttCallback::connection_lost », puis « MqttCallback::connected » à la reconnexion. Avec `-CLNS`, le canal renouvelle ses abonnements ; sans `-CLNS`, il compte sur la session conservée par le broker.
-   **Délai entre deux tentatives** : `-MININT` secondes pour la première, doublé à chaque échec, sans dépasser `-MAXINT`. Avec les valeurs par défaut (60 et 60), une tentative a lieu environ toutes les minutes.
-   **Reconnexion à la demande** : certaines interfaces d'échanges proposent une donnée `MQTTRCNX` (par exemple DevIOIEOrange). L'écriture de la valeur 1 déconnecte le canal du broker (« The client disconnection from the broker(...) succeed »), puis le reconnecte. Les abonnements sont renouvelés avec `-CLNS` ; sans `-CLNS`, le canal compte sur la session conservée par le broker.

La perte de la connexion au broker n'est pas signalée au serveur DevI/O : les équipements restent connectés.

### Réception des messages

-   Un message reçu est rattaché à un seul abonnement : le premier qui correspond, dans l'ordre alphabétique des noms de topics du fichier. Éviter que deux topics, du même fichier ou de deux appels entrants, couvrent les mêmes messages.
-   Correspondance appliquée par le canal :
    -   topic sans caractère générique : nom identique ;
    -   topic contenant `#` : le topic reçu contient la partie qui précède `#` ;
    -   topic contenant `+` : chaque `+` correspond à une suite quelconque de caractères.
-   Un message qui ne correspond à aucun abonnement est ignoré (« EventCbMessageArrived : Topic(...) not found »).

### Publication

-   La qualité de service d'une publication est celle fournie par l'interface d'échanges, ou `-QOS` si elle n'en fournit pas.
-   En qualité de service 0, la publication est considérée comme terminée dès son envoi. En qualité de service 1 ou 2, le canal attend la confirmation du broker.
-   Le résultat d'une publication n'est pas renvoyé à l'interface d'échanges : un échec n'apparaît que dans les traces du canal (« Message not delivered to topic (...) »).

## FAQ et dépannage

### Problèmes courants

**L'interface canal ne démarre pas : « Error: Bad parameters ».**
Les arguments ajoutés par le serveur DevI/O sont absents : l'exécutable a été lancé hors du serveur DevI/O.

**L'interface canal ne démarre pas : « Error: Bad -QOS parameter ».**
`-QOS` vaut un nombre autre que 0, 1 ou 2. Corriger la valeur.

**L'interface canal ne démarre pas : « Error: mqtt protocol not supported(...) ».**
Le schéma de `-BROKER` n'est pas `tcp://`, `ssl://`, `ws://` ou `wss://`. Corriger l'adresse, ou retirer le schéma.

**Le canal ne se connecte pas au broker : « Bad parameter INCOMING_CALL ... ».**
Une interface d'échanges des appels entrants n'a pas de paramètre `-MQ`. Ajouter `-MQ <nom>` à son appel entrant.

**Le canal ne se connecte pas au broker : « The list of topics is empty check the XML file(...) ».**
Le fichier des topics de l'interface d'échanges indiquée ne déclare aucun topic exploitable : modèle vide, `$` sans élément `Device` correspondant, ou topics d'un modèle instancié sans `$1`. Corriger le fichier.

**Le canal ne se connecte pas au broker : « XML Root not found » ou erreur d'analyse XML.**
Le fichier `<nom>.xml` est vide ou mal formé. Vérifier sa syntaxe et son emplacement (dossier du projet).

**La connexion TLS échoue : « CA certificate file name not found ».**
L'adresse utilise `ssl://` ou `wss://` sans `-PEM`. Ajouter `-PEM <fichier>`.

**La connexion TLS échoue : « CA certificate file(...) not found » ou « Client certificate file(...) not found ».**
Le fichier `-PEM` ou `-CPEM` est absent du dossier du projet. Copier le fichier ou corriger son nom.

**La connexion est refusée : « Connection Refused, bad user name or password » ou « Connection Refused, not authorized ».**
Le broker refuse les identifiants ou les droits du client. Vérifier `-USER`, `-PWD` et la configuration du broker.

**La connexion est refusée : « Connection Refused, identifier rejected ».**
Le broker refuse l'identifiant client, par exemple vide. Renseigner `-ID` avec un identifiant accepté par le broker.

**Un abonnement échoue : « Topic (...) : failed subscription ».**
Le broker refuse l'abonnement (droits, nom de topic) ou la qualité de service du topic n'est pas `Qos0`, `Qos1` ou `Qos2`. Vérifier le fichier des topics et les droits du client sur le broker.

**Les messages arrivent dans les traces du canal, mais l'interface d'échanges ne les traite pas.**
L'adresse d'appel de l'équipement ne correspond pas au `callAddress` du topic, ou le message est rattaché à un autre abonnement qui couvre le même topic. Comparer l'adresse d'appel affichée en tête des lignes de données (`<adresse d'appel>/<topic>/<identifiant>/`) avec celle de l'équipement.

**« Failed to send data to <...><...> ».**
Le message reçu n'a pas pu être transmis à l'interface d'échanges indiquée, par exemple parce qu'elle n'est pas démarrée.

**Les messages reçus en qualité de service 1 ou 2 ne sont pas acquittés auprès du broker.**
Avec `-ACK`, un message n'est acquitté que si l'interface d'échanges le demande. Vérifier que l'interface d'échanges gère l'acquittement, ou retirer `-ACK`.

### Diagnostic

-   Activer `-LOG` sur le canal pour conserver les traces dans le journal, et cocher **Traces écran** pour les suivre en direct. Sans l'un ni l'autre, aucune trace n'est produite.
-   Les lignes de données affichent en tête l'adresse d'appel, le topic et l'identifiant du message : `<adresse d'appel>/<topic>/<identifiant>/`.
-   `-TRACE` ajoute les traces de la bibliothèque MQTT ; à réserver au diagnostic, car elles sont nombreuses.

| Message | Signification |
|---|---|
| `INCOMING_CALL <interface>` | Lecture du fichier des topics de l'interface d'échanges |
| `The client connection to the broker(<adresse>) succeed` | Connexion au broker établie |
| `The client connection to the broker(<adresse>) failed` | Première connexion au broker en échec ; la bibliothèque MQTT réessaie |
| `Connection Refused, ...` | Motif du refus de connexion renvoyé par le broker |
| `Topic (<...>) : successful subscription` | Abonnement accepté par le broker |
| `Topic (<...>) : failed subscription` | Abonnement refusé ou impossible |
| `MqttCallback::connection_lost[<motif>]` | Connexion au broker perdue |
| `MqttCallback::connected` | Reconnexion au broker |
| `Message delivered successfully to topic (<...>)` | Publication terminée |
| `Message not delivered to topic (<...>)` | Publication en échec |
| `EventCbMessageArrived : Topic(<topic>) not found` | Message reçu sans abonnement correspondant |
| `Failed to send data to <interface><adresse d'appel>` | Message reçu non transmis à l'interface d'échanges |
| `The client disconnection from the broker(<adresse>) succeed` | Déconnexion demandée par `MQTTRCNX`, suivie d'une reconnexion |
| `CA certificate file(<fichier>) not found` | Fichier `-PEM` absent du dossier du projet |

## Annexes et références utiles

-   [Paramètres communs des interfaces d'échanges](../IE/parametres-communs.md)
-   [DevIOIEJSONMQTTV2](../IE/DEVIOIEJSONMQTTv2.md) : interface d'échanges utilisant DevIOICMqtt
-   [Interface canal DevIOICSocket](DEVIOICSocket.md)
-   [Disponibilité des modules](../../disponibilite.md)
-   [Statuts DevI/O](../../Annexes/statuts.md)
