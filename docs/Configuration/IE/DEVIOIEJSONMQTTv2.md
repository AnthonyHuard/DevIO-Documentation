---
module: JSONMQTTV2
version: '2.0'
executable: DevIOIEJSONMQTTV2.exe
kit: setup_DevIOIEJSONMQTTV2
revisions:
  - date: 2024-03
    auteur: TECHNILOG
    modification: Mise à jour majeure du document
    version: '1.0'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options et format des messages vérifiés sur DevI/O 17.5
    version: '2.0'
---

# DevIOIEJSONMQTTV2

## Introduction

L'interface d'échanges **DevIOIEJSONMQTTV2** échange avec des équipements des messages **JSON** transportés par le protocole **MQTT**. Elle ne communique pas directement avec le broker MQTT : elle s'appuie sur l'interface canal **DevIOICMqtt**, qui se connecte au broker, s'abonne aux topics et publie les messages.

L'interface reçoit les valeurs publiées par les équipements, publie les écritures, et peut demander les valeurs courantes ou la liste des données d'un équipement. Elle sert notamment à **chaîner deux serveurs DevI/O** : un serveur publie ses données avec l'interface applicative DevIOMQTTServer, l'autre les reçoit avec DevIOIEJSONMQTTV2 (par exemple entre un réseau industriel et une DMZ).

**Fonctions supportées :**

| Fonction | Support |
|---|:---:|
| Réception des valeurs publiées par les équipements | x |
| Écriture de données (unitaire ou par bloc) | x |
| Lecture à la demande (`-RD`) | x |
| Synchronisation des valeurs à la connexion | x |
| Historiques (valeurs horodatées marquées comme historiques) | x |
| Autodécouverte | x |
| Connexion et déconnexion à distance (`_CNX_CMD`, `_CNX`) | x |
| Réception sans connexion de l'équipement (mode non sollicité `-UD`) | x |

**Prérequis :**

-   Le kit `setup_DevIOIEJSONMQTTV2` installe `DevIOIEJSONMQTTV2.exe` dans le répertoire Bin de DevI/O.
-   L'interface canal `DevIOICMqtt.exe` est livrée par un kit distinct, `setup_DevIOICMqtt` : voir [Disponibilité des modules](../../disponibilite.md).
-   Un broker MQTT joignable depuis le poste DevI/O, et des émetteurs (équipements ou autre serveur DevI/O) qui publient au format décrit dans « Format des messages ».

### Principe de fonctionnement

**Messages publiés par l'interface.** L'interface transmet ses messages à l'interface canal en indiquant le topic de destination ; ils sont tous publiés avec la qualité de service 1 :

-   sur le topic `-RQT` (défaut `jsonMQTT/discover/request`) : les demandes de synchronisation à la connexion, de lecture (`-RD`) et d'autodécouverte ;
-   sur le topic `-WT` (défaut `jsonMQTT/write`) : les écritures, et les commandes de connexion et de déconnexion à distance (`-RCNX`).

**Messages reçus.** L'interface canal s'abonne aux topics déclarés dans son fichier des topics et transmet chaque message reçu à l'interface d'échanges, avec son topic et l'adresse d'appel associée à ce topic. L'interface d'échanges :

-   identifie l'équipement par l'adresse d'appel et par l'adresse lue dans le message (clé `-E`, par défaut `equipmentName`) ou dans le topic (`-ET`) ;
-   traite les messages reçus sur le topic `-RPT` (défaut `jsonMQTT/discover/response`) comme des réponses à ses demandes ;
-   traite tous les autres messages comme des valeurs à transmettre au serveur DevI/O ;
-   acquitte chaque message reçu auprès de l'interface canal.

Les messages reçus sont mis en file d'attente et traités à la période `-PP` (45 ms par défaut).

#### Modes de réception

| Mode | Argument | Comportement |
|---|---|---|
| Abonnement | aucun (mode par défaut) | Seuls les messages des équipements **connectés** sont traités. Une donnée n'est mise à jour qu'après avoir été lue au moins une fois par le serveur DevI/O (lecture périodique ou sur événement du bloc ou de la donnée) : cette lecture l'enregistre auprès de l'interface. Les valeurs reçues sont converties dans le type de la donnée déclaré dans DevI/O Studio et transmises au serveur bloc par bloc. Un message reçu pour un équipement non connecté est acquitté et ignoré (« Equipment not connected »). |
| Non sollicité | `-UD` | Les valeurs reçues sont transmises directement au serveur sous forme de lectures non sollicitées, que l'équipement soit connecté ou non, sans enregistrement préalable. Le type transmis est donné par la clé `-TYP` du message ou, à défaut, déduit de la valeur JSON. |

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Interface canal et fichier des topics

La connexion au broker (adresse, identifiant client, authentification, TLS, reconnexion) se configure sur le canal de l'interface canal DevIOICMqtt : voir [Interface canal DevIOICMqtt](../IC/DEVIOICMqtt.md). Un canal correspond à une connexion à un broker.

Pour recevoir des messages, l'interface d'échanges doit être déclarée dans les **appels entrants** du canal, avec le paramètre `-MQ <nom>`. L'interface canal lit alors le fichier des topics `<nom>.xml` placé dans le répertoire de la base DevI/O (dossier du projet) et s'abonne aux topics qu'il déclare.

```xml
<?xml version="1.0" encoding="utf-8"?>
<Topics>
    <Model name="JSONMQTT">
        <Topic callAddress="-MQ JSONMQTT" qos="Qos1">JSONMQTT/#</Topic>
        <Topic callAddress="-MQ JSONMQTT" qos="Qos1">jsonMQTT/discover/response</Topic>
    </Model>
</Topics>
```

-   `Model` regroupe des topics ; son attribut `name` est libre.
-   `Topic` : le contenu de l'élément est le nom du topic auquel s'abonner ; les caractères génériques MQTT `+` (un niveau) et `#` (tous les niveaux suivants) sont admis.
-   `callAddress` (obligatoire) : adresse d'appel associée aux messages reçus sur ce topic. Elle doit être identique, sans tenir compte de la casse, à l'adresse d'appel des équipements concernés (voir « Déclaration de l'équipement »).
-   `qos` : `Qos0`, `Qos1` ou `Qos2` ; en son absence, la qualité de service par défaut de l'interface canal est utilisée.
-   Un élément `<Device model="...">` peut instancier un modèle : ses attributs `p1`, `p2`… remplacent `$1`, `$2`… dans `callAddress` et dans le nom du topic, et chaque élément `Device` produit un jeu de topics. Un modèle qui contient `$` sans élément `Device` correspondant rend le fichier invalide (« The list of topics is empty check the XML file »).

**Attention** : le fichier doit déclarer, en plus des topics sur lesquels les équipements publient leurs valeurs, le topic de réponse `-RPT` (par défaut `jsonMQTT/discover/response`). Sans cet abonnement, la synchronisation à la connexion, la lecture `-RD` et l'autodécouverte n'aboutissent pas.

### 2. Déclaration de l'interface d'échanges

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIEJSONMQTTV2.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIEJSONMQTTV2.exe`.
-   **Argument(s)** : arguments du tableau ci-dessous, séparés par des espaces (par exemple `-UD -IT 0 -LOG`). Aucun argument n'est obligatoire.
-   **Attente réponse par défaut** : délai d'attente des réponses pour les équipements qui n'ont pas leur propre valeur ; 5000 ms si le champ vaut 0.
-   **Trace (Écran)** : affiche les messages de trace de l'interface (voir « Diagnostic »).

**Remarque** : les arguments `-E`, `-B`, `-D`, `-V`, `-S`, `-T`, `-TYP`, `-DESCR`, `-H` et `-R` ne changent pas le comportement de l'interface : ils renomment les clés JSON attendues dans les messages et utilisées dans les messages publiés. Ils doivent être identiques chez l'émetteur et le récepteur.

**Remarque** : DevI/O Studio propose aussi `-NR` (Forcer le statut NO_BD_REFRESH) et `-TYPE` (Type de la donnée). Ces options ne sont pas reconnues par l'interface en version 17.5 : utiliser `-TYP` pour la clé du type ; `-NR` est sans effet.

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-B` | Nom de la clé JSON contenant l'adresse du bloc, dans les messages reçus et publiés. | `blocName` |
| `-D` | Nom de la clé JSON contenant l'adresse de la donnée. | `dataName` |
| `-DESCR` | Nom de la clé JSON contenant la description d'une donnée dans la réponse d'autodécouverte ; en son absence, la description est l'adresse de la donnée. | `dataDescr` |
| `-DP` | Autodécouverte des paramètres : la réponse d'autodécouverte doit contenir le champ `equipmentParameters` (paramètres de l'équipement, obligatoire avec cet argument) ; le champ `parameters` de chaque donnée est repris dans les paramètres de la donnée. | sans valeur |
| `-E` | Nom de la clé JSON contenant l'adresse de l'équipement, dans les messages reçus et publiés. | `equipmentName` |
| `-ET` | Position, à partir de 0, de l'adresse de l'équipement dans le topic des messages reçus (niveaux séparés par `/`) : avec le topic `jsonMQTT/Maison/MyEqpt`, `-ET 2` donne l'adresse `MyEqpt`. Si le topic compte moins de niveaux, l'adresse est lue dans la clé `-E` du message. -1 : l'adresse est toujours lue dans la clé `-E`. | -1 |
| `-H` | Nom de la clé JSON booléenne qui signale une valeur d'historique (`true`). Ce n'est pas un interrupteur : les valeurs ainsi marquées alimentent les historiques au lieu des valeurs temps réel (voir « Historiques »). | `histoValue` |
| `-IOC` | Commande `_IOCTRL` demandée au serveur DevI/O lorsqu'un message reçu en mode abonnement contient des valeurs d'historique (15 : lecture de tous les historiques). Voir « Historiques ». | 15 |
| `-IRCNX` | Connexion et déconnexion à distance entrantes : un message reçu pour un équipement non connecté, contenant la donnée `_CNX` avec une valeur entière non nulle, provoque une demande de connexion de cet équipement au serveur DevI/O ; un message contenant `_CNX` avec la valeur 0 pour un équipement connecté provoque sa déconnexion. La donnée `_CNX` doit figurer dans un tableau sans adresse de bloc. Voir « Connexion et déconnexion à distance ». | sans valeur |
| `-IT` | Délai d'inactivité de l'équipement, en secondes : en l'absence de lecture, d'écriture, de lecture d'historique et de message traité pendant ce délai, l'interface déconnecte l'équipement. 0 : pas de délai. En mode non sollicité (`-UD`), les messages reçus ne relancent pas ce délai. | 60 |
| `-LOG` | Enregistre les messages de trace de l'interface dans un fichier journal portant le nom interne de l'interface, dans le répertoire des journaux DevI/O. | sans valeur |
| `-NS` | Pas de synchronisation à la connexion : l'équipement est déclaré connecté immédiatement, sans demander les valeurs courantes à l'émetteur. | sans valeur |
| `-PP` | Période de traitement des messages reçus, en millisecondes : les messages transmis par l'interface canal sont mis en file d'attente et traités à cette période. Après chaque traitement, les valeurs reçues pour les données lues par le serveur (mode abonnement) lui sont transmises bloc par bloc. | 45 |
| `-R` | Nom de la clé JSON contenant le type d'enregistrement d'une valeur d'historique : 0 (mesures/états et alarmes), 1 (mesures/états) ou 2 (alarmes). En son absence, le type 1 est utilisé. | `recordType` |
| `-RD` | Lecture à la demande : chaque lecture d'un bloc ou d'une donnée par le serveur publie une demande de lecture sur le topic `-RQT` et attend la réponse sur le topic `-RPT`, dans le délai d'attente réponse de l'équipement. Sans cet argument, une lecture n'émet aucun message : les valeurs sont mises à jour par les messages reçus. | sans valeur |
| `-RPT` | Topic de réponse : nom placé dans le champ `responseTopic` des demandes publiées par l'interface (synchronisation à la connexion, lecture avec `-RD`, autodécouverte). Les messages reçus sur ce topic sont traités comme des réponses à ces demandes, et non comme des valeurs. L'interface canal doit être abonnée à ce topic. | `jsonMQTT/discover/response` |
| `-RQT` | Topic sur lequel l'interface publie ses demandes : synchronisation à la connexion, lecture avec `-RD`, autodécouverte. | `jsonMQTT/discover/request` |
| `-S` | Nom de la clé JSON contenant le statut de la donnée (code de qualité entier, voir « Format des messages »). En son absence, la valeur reçue a le statut `DEVIO_OK` (0). | `dataState` |
| `-T` | Nom de la clé JSON contenant l'horodatage de la donnée (voir « Format des messages »). En son absence, la valeur est horodatée à sa réception. | `timestamp` |
| `-TYP` | Nom de la clé JSON contenant le type de la donnée (code entier, voir « Format des messages »). Utilisée en mode non sollicité (`-UD`) uniquement ; en mode abonnement, la valeur est convertie dans le type de la donnée déclaré dans DevI/O Studio. | `dataType` |
| `-UD` | Mode non sollicité : les valeurs reçues sont transmises directement au serveur DevI/O sous forme de lectures non sollicitées, que l'équipement soit connecté ou non, sans attendre que le serveur ait lu les données. Sans cet argument (mode abonnement), seuls les messages des équipements connectés sont traités, pour les données que le serveur a lues au moins une fois. Voir « Modes de réception ». | sans valeur |
| `-V` | Nom de la clé JSON contenant la valeur de la donnée. | `dataValue` |
| `-WT` | Topic sur lequel l'interface publie les écritures et, avec `-RCNX`, les commandes de connexion et de déconnexion à distance (`_CNX_CMD`). | `jsonMQTT/write` |

### 3. Déclaration de l'équipement

**Propriétés de l'équipement :**

-   **Adresse** : adresse de l'équipement telle qu'elle figure dans les messages reçus (valeur de la clé `-E`, ou niveau `-ET` du topic). La comparaison ne tient pas compte de la casse. Cette adresse est aussi placée dans tous les messages publiés pour l'équipement.
-   **Paramètres** : paramètres du tableau ci-dessous (par exemple `-RCNX`).
-   **Attente réponse** : délai d'attente des réponses de l'émetteur (synchronisation, lecture `-RD`, autodécouverte, connexion à distance) ; la valeur de l'interface est utilisée si le champ vaut 0.
-   **Canal sortant** : le canal de l'interface canal DevIOICMqtt et l'adresse d'appel de l'équipement. L'adresse d'appel doit être identique à l'attribut `callAddress` des topics du fichier des topics sur lesquels l'équipement publie (par exemple `-MQ JSONMQTT`).

**Connexion de l'équipement.** À la connexion demandée par le serveur DevI/O :

1.  avec `-RCNX` sur l'équipement : l'interface publie la commande de connexion à distance et attend sa confirmation (voir « Connexion et déconnexion à distance ») ; sans confirmation dans le délai d'attente réponse, la connexion échoue (« remote connection failed ») ;
2.  sauf avec `-NS` : l'interface publie une demande de synchronisation sur le topic `-RQT` et attend la réponse sur le topic `-RPT` ; les valeurs reçues servent aux premières lectures des blocs et des données. Si la réponse n'arrive pas dans le délai d'attente réponse, le message « data synchronisation failed » est affiché mais l'équipement est tout de même déclaré connecté ;
3.  l'équipement est déclaré connecté et le délai d'inactivité `-IT` démarre.

**Déconnexion.** L'équipement est déconnecté à la demande du serveur, ou par l'interface lorsque le délai d'inactivité `-IT` expire sans lecture, écriture, lecture d'historique ni message traité.

**Remarque** : `-AUTOCNX` (connexion automatique de l'équipement), souvent placé dans les paramètres de l'équipement, est traité par le serveur DevI/O et non par l'interface : voir la page des paramètres communs.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-RCNX` | Connexion et déconnexion à distance sortantes : à la connexion de l'équipement par le serveur, l'interface publie sur le topic `-WT` la commande `_CNX_CMD` = 1 et attend en retour un message contenant `_CNX` non nul ; à la déconnexion, elle publie `_CNX_CMD` = 0 et attend `_CNX` = 0. Sur déconnexion pour inactivité, `_CNX_CMD` = 0 est publié sans attente. Voir « Connexion et déconnexion à distance ». | sans valeur |

### 4. Blocs et données

**Adresse du bloc.** Dans un message reçu, chaque tableau de données est rattaché à un bloc :

-   si le message contient la clé `-B` (par défaut `blocName`) avec une chaîne, cette chaîne est l'adresse du bloc pour tous les tableaux du message ; une chaîne vide désigne les données placées directement sous l'équipement ;
-   sinon, l'adresse du bloc est le **nom du tableau**.

L'adresse du bloc dans DevI/O Studio doit donc être identique à la valeur de `blocName` ou au nom du tableau.

**Adresse de la donnée.** L'adresse d'une donnée est la valeur de la clé `-D` (par défaut `dataName`) de l'objet JSON correspondant. Les noms des données de pilotage d'un équipement distant reçoivent le préfixe `REMOTE` : `_CNX`, `_CNX_IN`, `_CNX_OUT`, `_CNX_CMD`, `_CNX_CHANNEL`, `_ChannelName`, `_ChannelState`, `_IOCTRL`, `_IOCTRL_STATE`, `_IOCTRL_STATE_H`, `_Polling` et `_State` deviennent `REMOTE_CNX`, `REMOTE_CNX_IN`, etc. Ce préfixe évite la confusion avec les données de pilotage de l'équipement local ; il est retiré dans les messages publiés.

**Lecture.**

-   En mode abonnement, la première lecture d'un bloc ou d'une donnée par le serveur l'enregistre auprès de l'interface ; les valeurs reçues ensuite pour ce bloc et ces adresses sont transmises au serveur. Une donnée jamais lue par le serveur n'est pas mise à jour (« no data found in registration map » si aucune donnée de l'équipement n'a été lue, « no data registred for ... » si aucune donnée du bloc ne l'a été).
-   La première lecture d'un bloc après la connexion utilise les valeurs reçues lors de la synchronisation.
-   Avec `-RD`, chaque lecture publie une demande de lecture et attend la réponse (voir « Messages publiés par l'interface ») ; sans réponse dans le délai d'attente réponse, la lecture se termine en erreur (« action time out »).
-   Sans `-RD`, une lecture n'émet aucun message.
-   Un accès en lecture à un bloc ou une donnée de type Sortie est refusé avec le message « Bad IO Type for input » et le statut `DEVIO_ILLEGAL` (7).

**Écriture.** L'écriture d'un bloc ou d'une donnée publie sur le topic `-WT` un message contenant l'adresse de l'équipement, l'adresse du bloc, le champ `write` et la liste des données écrites (voir « Messages publiés par l'interface »).

-   Le statut de l'écriture est celui de la transmission du message à l'interface canal : `DEVIO_OK` (0) ne signifie pas que l'émetteur a appliqué la valeur.
-   Une écriture périodique sur un bloc ou une donnée de type Entrée/Sortie n'émet aucun message : la donnée passe au statut `DEVIO_NO_BD_REFRESH` (22).
-   Un accès en écriture à un bloc ou une donnée de type Entrée est refusé avec le message « Bad IO Type for output » et le statut `DEVIO_ILLEGAL` (7).
-   La donnée `<bloc>:_State` n'est pas incluse dans l'écriture d'un bloc entier.

#### Arguments des blocs

| Option | Description | Valeur par défaut |
|---|---|---|
| `-SINGLEWRITE` | Le champ `write` du message d'écriture du bloc vaut `false` au lieu de `true`. Ce paramètre est aussi traité par le serveur DevI/O (écritures unitaires) : voir la page des paramètres communs. | sans valeur |

### 5. Historiques

Une valeur est une valeur d'historique lorsque son objet JSON contient la clé `-H` (par défaut `histoValue`) avec la valeur booléenne `true`. Elle n'est alors pas transmise comme valeur temps réel.

Les historiques de l'équipement sont adressés ainsi :

| Valeurs d'historique reçues | Adresse de l'historique |
|---|---|
| dans un tableau sans adresse de bloc | `histo` |
| dans le bloc `<bloc>` | `<bloc>_H` |

Chaque lien de l'historique désigne une donnée par son adresse (valeur de la clé `-D`). Le type d'enregistrement est lu dans la clé `-R` (par défaut `recordType`) : 0 (mesures/états et alarmes), 1 (mesures/états, valeur par défaut) ou 2 (alarmes).

-   **Mode abonnement** : lorsqu'un message contenant des valeurs d'historique est reçu pour un équipement connecté, l'interface conserve le message et demande au serveur la commande `_IOCTRL` de `-IOC` (15 par défaut : lecture de tous les historiques). La lecture de l'historique restitue les valeurs conservées. L'horodatage est obligatoire (clé `-T`) ; seules les valeurs plus récentes que le dernier enregistrement déjà restitué sont ajoutées.
-   **Mode non sollicité (`-UD`)** : les valeurs d'historique sont transmises immédiatement au serveur, dans l'historique `histo` ou `<bloc>_H` ; sans horodatage, elles sont datées de leur réception.

### 6. Autodécouverte et configuration XML

L'autodécouverte d'un équipement connecté publie une demande sur le topic `-RQT` et attend la réponse sur le topic `-RPT`. Elle est lancée par le serveur DevI/O à la demande de l'outil de configuration XML : voir [AutoConfiguration](../../Exploitation/Autoconfiguration.md). Le serveur DevI/O doit être démarré.

La réponse décrit les données de l'équipement, regroupées par bloc (format dans « Réponse d'autodécouverte »). L'autodécouverte crée :

-   un bloc par nom de tableau, avec une période de 1000 ms et le type Entrée/Sortie ;
-   les données du tableau de nom vide `""` directement sous l'équipement, avec une période de 1000 ms ;
-   pour chaque donnée marquée `histo`, un lien dans l'historique `histo` (données sans bloc) ou `<bloc>_H` ;
-   avec `-DP`, les paramètres de l'équipement (champ `equipmentParameters`) et les paramètres de chaque donnée (champ `parameters`).

Une donnée du tableau `""` nommée `Blocks:<bloc>:_State` décrit l'état du bloc `<bloc>` d'un serveur DevI/O distant : elle est créée dans ce bloc sous le nom `<préfixe>_REMOTE_State`, où `<préfixe>` est le nom du bloc jusqu'au premier `_`. Si son champ `parameters` contient le mot `-SINGLEWRITE`, le bloc créé reçoit le paramètre `-SINGLEWRITE`.

Sans réponse dans le délai d'attente réponse, l'autodécouverte se termine avec le statut `DEVIO_NOT_FOUND` (10). Une réponse incomplète (champ obligatoire absent ou de mauvais type) la termine avec le statut `DEVIO_NO_OK` (1).

## Détails techniques

### Format des messages

Les clés ci-dessous sont les clés par défaut ; elles se renomment avec les arguments de l'interface (`-E`, `-B`, `-D`, etc.).

#### Message de valeurs reçu

```json
{
    "equipmentName": "EQ001",
    "blocName": "Mesures",
    "data": [
        { "dataName": "Temperature", "dataValue": 21.5, "dataState": 2, "timestamp": "2026-12-08T10:15:00.250+01:00" },
        { "dataName": "Alarme", "dataValue": true },
        { "dataName": "Temperature", "dataValue": 20.9, "timestamp": 1796720400000, "histoValue": true }
    ]
}
```

| Clé | Argument | Obligatoire | Contenu |
|---|---|:---:|---|
| `equipmentName` | `-E` | oui, sauf avec `-ET` | Adresse de l'équipement (chaîne). Absente : le message est acquitté et ignoré (« equipment address not found »). |
| `blocName` | `-B` | non | Adresse du bloc (chaîne). Absente : l'adresse du bloc est le nom de chaque tableau. |
| nom de tableau | — | oui | Au moins un tableau non vide d'objets de données, au premier niveau du message ou dans un objet imbriqué. Aucun tableau : « data array not found ». |
| `dataName` | `-D` | oui | Adresse de la donnée. |
| `dataValue` | `-V` | oui | Valeur : booléen, nombre, chaîne ou, en mode abonnement, tableau de valeurs pour une donnée de type Array. |
| `dataState` | `-S` | non | Code de qualité (tableau ci-dessous). Absente : statut `DEVIO_OK` (0). |
| `timestamp` | `-T` | non | Horodatage (format ci-dessous). Absente : date de réception. |
| `dataType` | `-TYP` | non | Code de type (tableau ci-dessous), utilisé en mode `-UD` uniquement. |
| `histoValue` | `-H` | non | `true` : valeur d'historique. |
| `recordType` | `-R` | non | Type d'enregistrement d'historique : 0, 1 (défaut) ou 2. |

**Codes de qualité (`dataState`)** : la valeur reçue est convertie en statut DevI/O.

| Code reçu | Signification | Statut DevI/O |
|---|---|---|
| 0 | Mauvaise | `DEVIO_NO_OK` (1) |
| 1 | Incertaine | `DEVIO_ILLEGAL` (7) |
| 2 | Bonne | `DEVIO_OK` (0) |
| 3 | Erreur de configuration | `DEVIO_BAD_CONFIG` (13) |
| 4 | Non connecté | `DEVIO_DISCONNECTION` (14) |
| 9 | Hors service | `DEVIO_BAD_OBJECT` (12) |
| 10 | Dernière valeur utilisable | `DEVIO_TEMPORIZE` (36) |
| autre | — | `DEVIO_NO_OK` (1) |

**Codes de type (`dataType`, mode `-UD`)** :

| Code reçu | Type DevI/O |
|---|---|
| 0 | Bool |
| 1 | Byte |
| 2 | Char |
| 3 | UShort |
| 4 | Short |
| 5 | Int |
| 6 | UInt |
| 7 | ULong |
| 8 | Long |
| 9 | Float |
| 10 | Double |
| 11 | String |
| 13 | Array |

Sans `dataType` (ou avec un autre code), la valeur est transmise selon son type JSON : booléen comme valeur logique, entier de 0 à 4 294 967 295 comme valeur entière (au-delà de 2 147 483 647, la valeur transmise est négative), nombre décimal ou autre entier (négatif ou supérieur) comme valeur réelle, chaîne comme chaîne de caractères.

**Horodatage (`timestamp`)** :

| Forme | Exemple | Interprétation |
|---|---|---|
| Nombre entier | `1796721300250` | Millisecondes depuis le 1er janvier 1970 (UTC). |
| Chaîne de 10 chiffres, millisecondes facultatives | `"1796721300.250"` | Secondes depuis le 1er janvier 1970 (UTC). |
| Chaîne de 13 chiffres | `"1796721300250"` | Millisecondes depuis le 1er janvier 1970 ; en version 17.5, les millisecondes sont perdues. |
| Chaîne ISO 8601 | `"2026-12-08T10:15:00.250+01:00"` | Date et heure ; le décalage (`+hh:mm`, `+hhmm` ou `Z`) est facultatif. Sans décalage, l'heure est l'heure locale du poste DevI/O. |

Un horodatage sous forme de chaîne non reconnue affiche « GetTime: Bad time ... ».

#### Messages publiés par l'interface

| Message | Topic | Contenu |
|---|---|---|
| Synchronisation à la connexion | `-RQT` | `{ "equipmentName": "EQ001", "responseTopic": "jsonMQTT/discover/response" }` |
| Lecture (`-RD`) | `-RQT` | `{ "equipmentName": "EQ001", "blocName": "Mesures", "dataName": "", "read": true, "responseTopic": "jsonMQTT/discover/response" }` ; pour une donnée sans bloc, `blocName` est vide et `dataName` contient l'adresse de la donnée. |
| Autodécouverte | `-RQT` | `{ "equipmentName": "EQ001", "responseTopic": "jsonMQTT/discover/response" }` |
| Écriture | `-WT` | `{ "equipmentName": "EQ001", "blocName": "Consignes", "write": true, "data": [ { "dataName": "Consigne", "dataValue": 21.0 } ] }` ; `write` vaut `false` si le bloc a le paramètre `-SINGLEWRITE`. |
| Connexion à distance (`-RCNX`) | `-WT` | `{ "equipmentName": "EQ001", "data": [ { "dataName": "_CNX_CMD", "dataValue": 1 } ] }` |
| Déconnexion à distance (`-RCNX`) | `-WT` | identique, avec `"dataValue": 0` |

**Valeurs écrites** : Bool est écrit en booléen JSON ; Byte, UChar, Char, Short, UShort, Int, UInt, Long et ULong en entier ; Float et Double en nombre ; String en chaîne. L'écriture des données de type Array n'est pas prise en charge [à confirmer : contenu publié pour une donnée Array].

**Attention** : en version 17.5, une valeur UShort supérieure à 32 767 est écrite comme un nombre négatif, et une valeur UInt ou ULong supérieure à 2 147 483 647 également.

#### Réponse de synchronisation et de lecture

La réponse est publiée par l'émetteur sur le topic `-RPT`. Elle contient l'adresse de l'équipement et un objet `data` dont chaque clé est une adresse de bloc (`""` pour les données sans bloc) :

```json
{
    "equipmentName": "EQ001",
    "data": {
        "Mesures": [
            { "dataName": "Temperature", "dataValue": 21.5, "dataState": 2, "timestamp": 1796721300250 }
        ],
        "": [
            { "dataName": "Etat", "dataValue": 1 }
        ]
    }
}
```

En réponse à une lecture `-RD`, une réponse qui n'est pas un objet JSON ou sans objet `data` fait passer les données lues au statut `DEVIO_ILLEGAL` (7) (« data not found »).

**Attention** : en version 17.5, les valeurs de tableau reçues dans une réponse ou en mode abonnement ne sont restituées que pour les éléments Bool, Byte, UInt, ULong, Float et Double ; un tableau de Short, UShort, Int ou Long est restitué vide.

#### Réponse d'autodécouverte

La réponse est publiée sur le topic `-RPT` :

```json
{
    "equipmentName": "EQ001",
    "equipmentParameters": "-RCNX",
    "data": {
        "Mesures": [
            { "dataName": "Temperature", "dataDescr": "Température ambiante", "format": 19, "type": 0, "histo": 1 },
            { "dataName": "Libelle", "format": 22, "type": 2, "size": 64, "element": 12 }
        ],
        "": [
            { "dataName": "_CNX", "format": 8, "type": 0 }
        ]
    }
}
```

| Champ de donnée | Obligatoire | Contenu |
|---|:---:|---|
| `dataName` (`-D`) | oui | Adresse de la donnée. |
| `format` | oui | Code du type DevI/O de la donnée (par exemple 8 : Bool, 19 : Double, 20 : Array, 22 : String) : voir [Formats de données](../../Annexes/formats-donnees.md). Attention : ces codes sont différents de ceux de `dataType`. |
| `type` | oui | Sens : 0 (Entrée), 1 (Sortie), 2 (Entrée/Sortie). |
| `size`, `element` | pour String et Array | Taille maximale, et code du type DevI/O des éléments. |
| `dataDescr` (`-DESCR`) | non | Description ; à défaut, l'adresse de la donnée. |
| `histo` | non | Entier non nul : la donnée est ajoutée à l'historique `histo` ou `<bloc>_H`. |
| `family` | non | Numéro de famille d'événements de la donnée. |
| `archive` | non | `true` : la donnée est marquée pour l'archivage. |
| `lastValue` | non | `true` : la donnée est marquée pour le traitement des valeurs temps réel par les modules d'archives. |
| `parameters` | non | Paramètres de la donnée, repris avec `-DP`. |

Avec `-DP`, le champ `equipmentParameters` (chaîne) est obligatoire.

### Connexion et déconnexion à distance

Ces mécanismes permettent de piloter, depuis un serveur DevI/O, la connexion d'un équipement d'un autre serveur DevI/O.

**Sortante (`-RCNX` sur l'équipement).** Lorsque le serveur connecte l'équipement, l'interface publie `_CNX_CMD` = 1 sur le topic `-WT`, puis attend un message contenant la donnée `_CNX` avec une valeur entière non nulle. Lorsque le serveur déconnecte l'équipement, elle publie `_CNX_CMD` = 0 et attend `_CNX` = 0. Une déconnexion pour inactivité publie `_CNX_CMD` = 0 sans attendre de réponse. Les connexions et déconnexions non sollicitées ne publient rien.

**Entrante (`-IRCNX` sur l'interface).** Un message contenant `_CNX` avec une valeur entière non nulle, reçu pour un équipement non connecté, demande au serveur DevI/O la connexion de cet équipement. Un message contenant `_CNX` = 0, reçu pour un équipement connecté, demande sa déconnexion.

Dans les deux cas, la donnée `_CNX` n'est reconnue que si elle figure dans un tableau **sans adresse de bloc**, c'est-à-dire dans un message qui contient la clé `blocName` avec une chaîne vide, et si sa valeur est un entier JSON (et non un booléen ou une chaîne) :

```json
{ "equipmentName": "EQ001", "blocName": "", "data": [ { "dataName": "_CNX", "dataValue": 1 } ] }
```

### Chaînage de deux serveurs DevI/O

Pour transmettre les données d'un serveur DevI/O A vers un serveur DevI/O B :

-   sur A, l'interface applicative DevIOMQTTServer publie les données et répond aux demandes de synchronisation, d'autodécouverte et d'écriture : voir [DevIOMQTTServer](../IA/DEVIOMQTTServer.md) ;
-   sur B, DevIOIEJSONMQTTV2 reçoit les données via l'interface canal DevIOICMqtt.

Les topics (`-RQT`, `-RPT`, `-WT`) et les clés JSON (`-E`, `-B`, `-D`, `-V`, etc.) doivent être identiques des deux côtés. Les données de pilotage des équipements de A apparaissent sur B avec le préfixe `REMOTE` (par exemple `REMOTE_CNX`).

## FAQ et dépannage

### Problèmes courants

**Aucune valeur n'est mise à jour.**

-   Vérifier que le canal est déclaré dans les appels entrants de l'interface avec `-MQ <nom>`, que le fichier `<nom>.xml` existe dans le dossier du projet et qu'il déclare les topics de publication.
-   Vérifier que l'adresse d'appel de l'équipement est identique à l'attribut `callAddress` du topic.
-   Vérifier que l'adresse de l'équipement correspond à la valeur de `equipmentName` (ou au niveau `-ET` du topic).
-   En mode abonnement, l'équipement doit être connecté et les blocs ou données doivent avoir été lus au moins une fois par le serveur (« no data registred for ... »).

**« Equipment not connected » à chaque message.**
En mode abonnement, les messages d'un équipement non connecté sont ignorés. Connecter l'équipement (par exemple avec `-AUTOCNX`), ou utiliser le mode non sollicité `-UD`.

**La connexion prend le délai d'attente réponse puis affiche « data synchronisation failed ».**
L'émetteur ne répond pas à la demande de synchronisation, ou l'interface canal n'est pas abonnée au topic `-RPT`. L'équipement est tout de même connecté. Ajouter le topic `-RPT` au fichier des topics, ou utiliser `-NS` si l'émetteur ne gère pas la synchronisation.

**La connexion échoue avec « remote connection failed ».**
Avec `-RCNX`, la confirmation `_CNX` n'a pas été reçue dans le délai d'attente réponse. Vérifier que l'émetteur publie `_CNX` en entier JSON, dans un message avec `"blocName": ""`, sur un topic auquel l'interface canal est abonnée.

**L'équipement se déconnecte tout seul.**
Le délai d'inactivité `-IT` (60 s par défaut) a expiré. En mode non sollicité, les messages reçus ne relancent pas ce délai. Augmenter `-IT`, ou le fixer à 0 pour le désactiver.

**Les historiques ne sont pas alimentés en mode abonnement.**
Vérifier que les valeurs portent `"histoValue": true` et un horodatage, et que l'historique de l'équipement a l'adresse `histo` (données sans bloc) ou `<bloc>_H`.

**L'autodécouverte se termine avec `DEVIO_NOT_FOUND` (10).**
Aucune réponse n'a été reçue sur le topic `-RPT` dans le délai d'attente réponse.

**L'autodécouverte se termine avec `DEVIO_NO_OK` (1).**
La réponse n'est pas un objet JSON, n'a pas d'objet `data`, ou une donnée n'a pas `dataName`, `format` ou `type` (ou `size` et `element` pour String et Array), ou, avec `-DP`, `equipmentParameters` est absent.

### Diagnostic

Les messages de trace sont affichés lorsque la case « Trace (Écran) » de l'interface est cochée. L'argument `-LOG` les enregistre en outre dans un fichier journal portant le nom interne de l'interface, dans le répertoire des journaux DevI/O.

| Message | Signification |
|---|---|
| `Message received: [<topic><qos><msgId><message>]` | Message reçu de l'interface canal |
| `MsgId(<n>): Json data error` | Le message n'est pas un JSON valide ; il est acquitté et ignoré |
| `MsgId(<n>): equipment address not found` | Clé `-E` absente du message |
| `MsgId(<n>): Json data error(data array not found)` | Aucun tableau de données dans le message |
| `Equipment(<...>) not connected (EventIncomingCall)` | Message reçu pour un équipement non connecté, en mode abonnement |
| `ActionUnsollData :: no data registred for <bloc>` | Aucune donnée de ce bloc n'a encore été lue par le serveur |
| `ActionUnsollData :: value not found in json file` | Clé `-V` absente d'une donnée enregistrée |
| `No real-time data is found in the message id <n> for Equipment (<...>)` | Mode `-UD` : aucune valeur temps réel exploitable dans le message |
| `GetTime: Bad time <...>` | Horodatage non reconnu |
| `Equipment(<...>) : start reading sync data <topic>` | Demande de synchronisation publiée |
| `Equipment(<...>) : data synchronisation failed` | Pas de réponse de synchronisation dans le délai |
| `Equipment(<...>) : start remote Connect <topic>` | Commande de connexion à distance publiée (`-RCNX`) |
| `Equipment(<...>) : remote connection failed` | Pas de confirmation `_CNX` dans le délai |
| `Equipment(<...>): unsollicited disconnection` | Déconnexion par l'interface (inactivité, ou `_CNX` = 0 avec `-IRCNX`) |
| `Waiting <n> s of inactivity in Equipment(<...>)` | Délai d'inactivité relancé |
| `Equipment(<...>): action time out (ActionReadData)` | Pas de réponse à une lecture `-RD` |
| `equipment(<...>): action time out (ActionDiscovery)` | Pas de réponse d'autodécouverte (statut `DEVIO_NOT_FOUND` (10)) |
| `Equipment(<...>): equipmentParameters not found` | `-DP` : champ `equipmentParameters` absent de la réponse d'autodécouverte |
| `Bad IO Type for input` / `Bad IO Type for output` | Sens d'accès incompatible avec le bloc ou la donnée (statut `DEVIO_ILLEGAL` (7)) |
| `Equipment(<...>): send <message>` | Message d'écriture publié |

## Annexes et références utiles

**Différence avec DevIOIEJSONMQTT** : l'interface d'échanges DevIOIEJSONMQTT (première version, kit `setup_DevIOIEJSONMQTT`) est une interface distincte, avec ses propres arguments ; cette fiche ne la décrit pas.

**Options proposées par DevI/O Studio et non reconnues** : `-NR` et `-TYPE` (voir la remarque sous les arguments de l'interface).

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Interface canal DevIOICMqtt](../IC/DEVIOICMqtt.md)
-   [Interface applicative DevIOMQTTServer](../IA/DEVIOMQTTServer.md)
-   [Variables internes](../../Annexes/variables-internes.md)
-   [Statuts](../../Annexes/statuts.md)
-   [Formats de données](../../Annexes/formats-donnees.md)
