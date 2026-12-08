---
module: Variables internes
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation ; variables vérifiées sur DevI/O 17.5 (ajout des variables du serveur, de _CNX_CHANNEL, _ChannelName, _ChannelState et _IOCTRL_STATE_H ; correction du nom _IOCTRL_STATE et des actions -CWACT)
    version: '17.5'
---

# Variables internes

Le serveur DevI/O met à disposition des clients OPC des variables internes, dont le nom commence par `_`. Elles permettent de surveiller le serveur, les interfaces d'échanges, les canaux et les équipements, et de piloter les connexions et les acquisitions des équipements.

Les valeurs de statut (`_State`, `_ChannelState`, `_IOCTRL_STATE`) sont des codes de statut DevI/O : leur signification est donnée dans l'annexe [Statuts](statuts.md). La mise en œuvre pas à pas des commandes de connexion et d'acquisition est décrite dans [Pilotage de base](../Exploitation/Pilotage%20des%20%C3%A9quipements.md).

**Remarque** : avec l'argument serveur `-NO_OPC`, le serveur OPC n'est pas activé et aucune de ces variables n'est publiée.

## Emplacement dans l'arborescence OPC

| Entité | Branche OPC | Variables |
|---|---|---|
| Serveur | `Server` | `_CLIENT_WATCHDOG`, `_SERVER_WATCHDOG`, `_CMD_LINE_`, `_RESP_LINE_`, `_AUTOCNX_DISABLED`, `_HISTO_PENDING`, `_DATA_UPDATED`, `_VERSION_DB`, `_PATH_BASE`, `_ERROR_`, `_MSG_SYS_`, `_UNKNOW_CNX_`, `_REDUNDANCY_IOCTRL_`, `_REDUNDANCY_STATE_` |
| Serveur (volumes) | `Server` > `Volumes` | `_DICTIONNARY`, `_TOTAL` et une variable par type d'entité |
| Interface d'échanges | `ExchangeInterfaces` > nom de l'interface | `_State` |
| Canal | `ChannelInterfaces` > nom de l'interface canal > `Channels` > nom du canal | `_State` |
| Équipement | nom de l'équipement | `_State` |
| Données de pilotage de l'équipement | nom de l'équipement > `Data` > `Input` (variables en lecture) ou `Data` > `IO` (variables en lecture-écriture) | `_CNX`, `_CNX_IN`, `_CNX_OUT`, `_CNX_CMD`, `_CNX_CHANNEL`, `_ChannelName`, `_ChannelState`, `_Polling`, `_IOCTRL`, `_IOCTRL_STATE`, `_IOCTRL_STATE_H` |
| Bloc | nom de l'équipement > `Blocks` > nom du bloc | `_State` |
| Historique | nom de l'équipement > `Logs` > nom de l'historique | `_State` |
| Fichier | nom de l'équipement > `Files` > nom du fichier | `_State` |

Le client OPC désigne une variable du serveur par la branche suivie du nom, séparés par un point : par exemple `Server._CLIENT_WATCHDOG`.

Avec l'argument serveur `-OPCSH` (noms courts), l'arborescence est raccourcie :

-   les données de pilotage sont placées directement sous la branche de l'équipement ;
-   un canal est placé sous `Channels` > nom du canal ;
-   un historique ou un fichier est placé directement sous l'équipement (nom de l'équipement > nom de l'historique ou du fichier).

Les variables `_State` d'une interface d'échanges, d'un canal, d'un équipement, d'un bloc, d'un historique ou d'un fichier ne sont publiées que si l'entité est déclarée visible en OPC dans sa configuration.

## Serveur

| Variable | Format | Accès | Description |
|---|---|---|---|
| `_CLIENT_WATCHDOG` | LONG | Lecture-écriture | Surveillance du client OPC : le client doit modifier la valeur régulièrement. Voir ci-dessous. |
| `_SERVER_WATCHDOG` | LONG | Lecture | Compteur incrémenté par le serveur environ toutes les secondes, tant que le serveur fonctionne. Une écriture est refusée. |
| `_CMD_LINE_` | Chaîne | Lecture-écriture | Commande en ligne à exécuter par le serveur. Voir ci-dessous. |
| `_RESP_LINE_` | Chaîne | Lecture | Réponse du serveur à la dernière commande écrite dans `_CMD_LINE_`. |
| `_AUTOCNX_DISABLED` | BOOL | Lecture-écriture | Suspension des connexions automatiques des équipements. Voir ci-dessous. |
| `_HISTO_PENDING` | LONG | Lecture | Nombre d'enregistrements d'historiques en attente de traitement par le serveur. Mise à jour environ toutes les secondes. Une écriture est refusée. |
| `_DATA_UPDATED` | LONG | Lecture | Nombre de mises à jour de valeurs ou d'états traitées par le serveur depuis la publication précédente. Mise à jour environ toutes les secondes. Une écriture est refusée. |
| `_VERSION_DB` | USHORT | Lecture | Version de la base en mémoire : vaut 1 après le chargement de la base, puis augmente de 1 à chaque modification de la base en cours d'exploitation (par exemple, autoconfiguration). Après 65535, elle repasse à 2. |
| `_PATH_BASE` | Chaîne (tableau de caractères) | Lecture | Chemin de la base de configuration chargée par le serveur. |
| `_ERROR_` | USHORT | Lecture | Code d'erreur du serveur. En 17.5, le serveur crée cette variable avec la valeur 0 mais ne la met pas à jour. |
| `_MSG_SYS_` | Chaîne (tableau de caractères) | Lecture | Message système du serveur. En 17.5, le serveur crée cette variable vide mais ne la met pas à jour. |
| `_UNKNOW_CNX_` | Chaîne (tableau de caractères) | Lecture | Message signalant une connexion entrante inconnue. En 17.5, le serveur crée cette variable vide mais ne la met pas à jour. |
| `_REDUNDANCY_IOCTRL_` | USHORT | Lecture | Commande de redondance. En 17.5, le serveur crée cette variable avec la valeur 0 mais ne la met pas à jour et n'exploite pas sa valeur. |
| `_REDUNDANCY_STATE_` | USHORT | Lecture | État de la redondance. En 17.5, le serveur crée cette variable avec la valeur 0 mais ne la met pas à jour. |

#### `_CLIENT_WATCHDOG`

Au démarrage, `_CLIENT_WATCHDOG` vaut -1 : la surveillance est inactive. Dès que le client écrit une autre valeur, le serveur vérifie périodiquement que la valeur a changé depuis la vérification précédente. La période est fixée en secondes par l'argument serveur `-CW <n>` (10 secondes par défaut). Si la valeur n'a pas changé, le serveur exécute l'action définie par l'argument serveur `-CWACT <action>` :

| Valeur de `-CWACT` | Action en cas de perte de la surveillance |
|---|---|
| `-2` | Tous les équipements connectés sont déconnectés. |
| `-3` | Les interfaces sont arrêtées. |
| `-4` | Les interfaces sont arrêtées, puis le serveur DevI/O s'arrête. |
| Autre valeur ou argument absent | Aucune action. |

Le client peut aussi écrire directement une valeur de commande :

| Valeur écrite | Effet |
|---|---|
| `-1` | Désactive la surveillance. |
| `-2` | Déconnecte immédiatement tous les équipements connectés. |
| `-3` | Arrête immédiatement les interfaces. |
| `-4` | Arrête immédiatement les interfaces, puis le serveur DevI/O. |
| Autre valeur | Signe de vie du client : la surveillance est active. |

#### `_CMD_LINE_` et `_RESP_LINE_`

Une chaîne écrite dans `_CMD_LINE_` est interprétée comme une commande en ligne, avec la même syntaxe que les commandes envoyées par TCP/IP (voir [Commandes en ligne](../Exploitation/commandes-en-ligne.md)). La réponse du serveur est ensuite publiée dans `_RESP_LINE_`. Ces deux variables existent quel que soit le paramétrage de l'interpréteur de commandes TCP/IP.

#### `_AUTOCNX_DISABLED`

| Valeur | Signification |
|---|---|
| `false` | Les équipements configurés en connexion automatique (paramètre `-AUTOCNX`) sont connectés automatiquement. |
| `true` | Les connexions automatiques sont suspendues pour tous les équipements. |

La valeur au démarrage est donnée par l'argument serveur `-ACM <n>` : une valeur `<n>` différente de 0 démarre le serveur avec les connexions automatiques suspendues. Sans cet argument, elle vaut `false`.

#### Volumes

La branche `Server` > `Volumes` contient des compteurs d'entités, au format ULONG et en lecture seule :

| Variable | Signification |
|---|---|
| `_DICTIONNARY` | Nombre d'entrées du dictionnaire de la base. |
| `_<TYPE>` | Nombre d'entités du type indiqué. Le nom est formé à partir du nom du type d'entité, en majuscules, les espaces étant remplacés par `_`. |
| `_TOTAL` | Nombre total d'entités. |

Les compteurs sont mis à jour lors de la création ou de la suppression d'une entité en cours d'exploitation (par exemple, autoconfiguration).

**Attention** : en 17.5, `_DICTIONNARY` et `_AUTOCNX_DISABLED` partagent le même identifiant interne dans le serveur OPC. La valeur de l'une peut être publiée à la place de l'autre, et une écriture dans `_DICTIONNARY` peut agir comme une écriture dans `_AUTOCNX_DISABLED` `[à confirmer]`.

## Interface d'échanges

| Variable | Format | Accès | Description |
|---|---|---|---|
| `_State` | USHORT | Lecture | Statut de l'interface d'échanges (code de statut DevI/O). |

## Canal

| Variable | Format | Accès | Description |
|---|---|---|---|
| `_State` | USHORT | Lecture | Statut du canal (code de statut DevI/O) : statuts de connexion, d'erreur de connexion, de transmission ou d'établissement d'appel transmis par l'interface canal. Voir [Statuts](statuts.md). |

## Équipement

### Création des données de pilotage

Les données de pilotage d'un équipement (`_CNX`, `_CNX_CMD`, `_IOCTRL`, etc.) sont des données de l'équipement, créées automatiquement :

-   par DevI/O Studio, à la création de l'équipement, si la case **Créer automatiquement les données de pilotage de l'équipement** est cochée. Elle est cochée par défaut ; elle n'est pas proposée lorsque la base est ouverte partiellement ;
-   par le serveur, lorsqu'il crée lui-même un équipement en cours d'exploitation (autoconfiguration), sauf avec l'argument serveur `-NOVARAUTO`. Si les arguments de l'interface d'échanges contiennent `-CNXONLY`, seule `_CNX` est créée dans ce cas.

La donnée `_IOCTRL_STATE_H` n'est créée que si l'argument serveur `-OPCSF` est présent.

**Remarque** : le serveur reconnaît les commandes `_CNX_CMD`, `_Polling` et `_IOCTRL` à leur nom, sans tenir compte de la casse. Ne renommez pas ces données.

### Variables de l'équipement

| Variable | Format | Accès | Description |
|---|---|---|---|
| `_State` | USHORT | Lecture | Statut de l'équipement (code de statut DevI/O). |
| `_CNX` | BOOL | Lecture | État de connexion de l'équipement, en appel sortant ou entrant. |
| `_CNX_OUT` | BOOL | Lecture | État de connexion de l'équipement en appel sortant. |
| `_CNX_IN` | BOOL | Lecture | État de connexion de l'équipement en appel entrant. |
| `_CNX_CMD` | BOOL | Lecture-écriture | Commande de connexion ou de déconnexion de l'équipement. |
| `_CNX_CHANNEL` | USHORT | Lecture-écriture | Index du canal de l'équipement en cours d'utilisation. |
| `_ChannelName` | Chaîne (261 caractères) | Lecture | Nom du canal en cours d'utilisation ; vide si l'équipement n'utilise pas de canal. |
| `_ChannelState` | USHORT | Lecture | Statut du canal en cours d'utilisation (code de statut DevI/O). |
| `_Polling` | BOOL | Lecture-écriture | Commande de la scrutation (lectures périodiques) de l'équipement. |
| `_IOCTRL` | USHORT | Lecture-écriture | Commande d'acquisition ou d'action sur l'équipement. |
| `_IOCTRL_STATE` | USHORT | Lecture | Statut de la dernière commande `_IOCTRL`. |
| `_IOCTRL_STATE_H` | USHORT | Lecture | Statut de la dernière commande `_IOCTRL`, synchronisé avec le traitement des historiques (Store and Forward). |

#### `_State` de l'équipement

Le statut de l'équipement prend les codes de statut DevI/O. Les principales valeurs positionnées par le serveur sont les suivantes (liste non exhaustive, voir [Statuts](statuts.md)) :

| Valeur | Signification |
|---|---|
| `2` (`DEVIO_BUSY`) | Connexion ou déconnexion en cours. |
| `14` (`DEVIO_DISCONNECTION`) | Déconnexion. |
| `15` (`DEVIO_CONNECTION`) | Connexion. |
| `16` (`DEVIO_MAX_ECHANGES`) | Essais de connexion épuisés. |
| `31` (`DEVIO_NOT_AVAILABLE`) | Aucun canal de l'équipement n'est disponible. |
| `36` (`DEVIO_TEMPORIZE`) | Demande de connexion temporisée. |
| `41` (`DEVIO_EQUIPMENT_DISCONNECTION`) | Équipement déconnecté. |
| `42` (`DEVIO_EQUIPMENT_CONNECTION`) | Équipement connecté. |
| `52` (`DEVIO_INCOMING_CALL`) | Appel entrant. |
| `65` / `66` (`DEVIO_DISCOVERY_START` / `DEVIO_DISCOVERY_STOP`) | Début / fin de l'autodécouverte. |
| `67` / `68` (`DEVIO_IMPORT_START` / `DEVIO_IMPORT_STOP`) | Début / fin de l'import XML. |
| `69` / `70` (`DEVIO_DB_UPDATE_START` / `DEVIO_DB_UPDATE_STOP`) | Début / fin de l'autoconfiguration XML. |
| `76` / `77` (`DEVIO_CONTROL_START` / `DEVIO_CONTROL_STOP`) | Début / fin du traitement d'une demande de contrôle. |

#### `_CNX`, `_CNX_OUT` et `_CNX_IN`

| Situation | `_CNX` | `_CNX_OUT` | `_CNX_IN` |
|---|---|---|---|
| Équipement connecté en appel sortant | `true` | `true` | `false` |
| Équipement connecté en appel entrant | `true` | `false` | `true` |
| Équipement déconnecté, ou échec de connexion | `false` | `false` | `false` |

Au démarrage du serveur, ces trois variables valent `false`.

#### `_CNX_CMD`

| Valeur écrite | Effet |
|---|---|
| `true` | Demande la connexion de l'équipement. Si `_CNX_CHANNEL` contient l'index d'un canal déclaré pour l'équipement, la connexion est demandée sur ce canal, avec l'adresse d'appel correspondante. |
| `false` | Demande la déconnexion de l'équipement. Pendant une autodécouverte de l'équipement, la déconnexion n'est pas effectuée. |

Le serveur remet `_CNX_CMD` à `false` lorsque l'équipement est déconnecté sans que le client l'ait demandé, ou lorsque la connexion échoue. Il la remet aussi à `false` pour déconnecter l'équipement à la fin d'une acquisition lancée par `_IOCTRL` = 24 ou par les options de synchronisation à la connexion (voir « Commandes `_IOCTRL` lancées par le serveur »).

#### `_CNX_CHANNEL`

| Valeur | Signification |
|---|---|
| `0` à `15` | Index du canal utilisé, dans la liste des canaux de l'équipement (0 pour le premier canal). |
| `65535` | Aucun canal en cours d'utilisation (équipement déconnecté, valeur au démarrage). |

Le serveur met à jour `_CNX_CHANNEL` à la connexion et à la déconnexion de l'équipement. Une valeur écrite par le client avant `_CNX_CMD` = `true` sert à choisir le canal de la connexion `[à confirmer : prise en compte d'une écriture du client, la donnée n'étant pas une commande interne]`.

#### `_ChannelState`

Lorsque le statut du canal en cours d'utilisation change pour une valeur autre que `0` (`DEVIO_OK`), le statut est recopié dans `_ChannelState` de chaque équipement qui utilise ce canal. Au démarrage du serveur, `_ChannelState` vaut `14` (`DEVIO_DISCONNECTION`) ; elle reprend cette valeur lorsque l'équipement cesse d'utiliser un canal.

#### `_Polling`

| Valeur écrite | Effet |
|---|---|
| `true` | Active la scrutation de l'équipement : les données configurées avec une périodicité de lecture sont lues périodiquement. |
| `false` | Arrête la scrutation de l'équipement. |

Avec l'argument serveur `-NO_POLLING`, ou l'argument `-NOP` dans les arguments de l'interface d'échanges, la scrutation est inactive au démarrage et `_Polling` vaut `false`.

#### `_IOCTRL`

L'écriture d'une valeur dans `_IOCTRL` lance la commande correspondante sur l'équipement. Les commandes de lecture s'appliquent à un équipement connecté, sauf la commande 24 qui connecte l'équipement. Ce que lit chaque commande dépend de l'interface d'échanges : reportez-vous à la fiche de l'interface.

| Valeur | Commande |
|---|---|
| `15` | Lecture de tous les historiques. |
| `16` | Lecture de toutes les données temps réel. |
| `17` | Lecture de tous les historiques, puis de toutes les données temps réel. |
| `18` | Lecture des historiques sur appel entrant. |
| `19` | Lecture des historiques sur appel entrant, puis de toutes les données temps réel. |
| `20` | Lecture des historiques d'alarmes. |
| `21` | Lecture des historiques d'alarmes, puis de toutes les données temps réel. |
| `22` | Lecture des historiques autres que les historiques d'alarmes. |
| `23` | Lecture des historiques autres que les historiques d'alarmes, puis de toutes les données temps réel. |
| `24` | Si l'équipement est déconnecté : connexion, commande 17, puis déconnexion à la fin des lectures. Si l'équipement est déjà connecté : commande 17, sans déconnexion. |
| `25` | Suspend la connexion automatique (`-AUTOCNX`) de cet équipement et le déconnecte. |
| `26` | Rétablit la connexion automatique de cet équipement. |
| `28` | Suspend la synchronisation sur appel sortant (`-OSET`) de cet équipement et le déconnecte. |
| `29` | Rétablit la synchronisation sur appel sortant de cet équipement. |
| `30` à `39` | Lecture des données temps réel du groupe 0 à 9. |
| `40` | Mise à l'heure de l'équipement : l'heure courante est écrite dans la première donnée de datation de l'équipement déclarée en sortie ou en entrée-sortie. |
| `41` | Prolonge la durée de session du canal utilisé par l'équipement connecté. |

Les autres valeurs, dont `27`, ne lancent aucune commande : `_IOCTRL_STATE` est remis à `0`.

#### `_IOCTRL_STATE`

| Valeur | Signification |
|---|---|
| `0` | Aucune commande en cours : valeur au démarrage, après une déconnexion de l'équipement, après un échec de connexion et après les commandes 25, 26, 28, 29, 40 et 41. |
| `2` | Commande de lecture en cours. |
| `71` | Lecture des historiques terminée : toutes les lectures ont abouti. |
| `72` | Lecture des historiques terminée : au moins une lecture a échoué. |
| `73` | Lecture des données temps réel terminée : toutes les lectures ont abouti. |
| `74` | Lecture des données temps réel terminée : au moins une lecture a échoué. |

Si la commande ne trouve rien à lire, le statut de fin (71 ou 73) est positionné immédiatement. Lorsque `_IOCTRL_STATE` repasse à `0`, `_IOCTRL` est également remis à `0`.

#### `_IOCTRL_STATE_H`

Avec l'argument serveur `-OPCSF` (Store and Forward), chaque valeur prise par `_IOCTRL_STATE` est aussi placée dans la file de traitement des historiques. `_IOCTRL_STATE_H` prend cette valeur lorsque la file l'atteint, c'est-à-dire après le traitement des historiques reçus avant elle. Le client peut ainsi savoir quand la remontée des historiques est terminée.

#### Commandes `_IOCTRL` lancées par le serveur

Le serveur écrit lui-même dans `_IOCTRL` dans les cas suivants :

| Cas | Option | Commande écrite |
|---|---|---|
| Connexion entrante de l'équipement | Argument serveur `-CNXINACQALARM` | Valeur de l'argument serveur `-IOCTRLALARM <n>`, sinon `21`. L'équipement est déconnecté à la fin des lectures. |
| Connexion entrante de l'équipement | Argument serveur `-CNXINEQ`, et paramètre `-IAA [n]` ou `-ISE [n]` de l'équipement ou de l'interface d'échanges | `n` s'il est indiqué, sinon `21`. Avec `-IAA`, l'équipement est déconnecté à la fin des lectures ; avec `-ISE`, il reste connecté. |
| Connexion sortante de l'équipement | Argument serveur `-CNXOUTEQ`, et paramètre `-OSET [n]` ou `-OSEC [n]` de l'équipement ou de l'interface d'échanges | `n` s'il est indiqué, sinon `15`. Avec `-OSET`, l'équipement est déconnecté à la fin des lectures ; avec `-OSEC`, il reste connecté. |

Une valeur `n` en dehors des plages 15 à 23 et 30 à 39 est remplacée par la valeur par défaut. Une interface d'échanges peut également demander une commande `_IOCTRL` au serveur.

## Bloc

| Variable | Format | Accès | Description |
|---|---|---|---|
| `_State` | USHORT | Lecture-écriture (bloc en sortie ou en entrée-sortie) | Statut du bloc. Une écriture déclenche l'écriture du bloc ; la valeur écrite est ignorée. |

#### Écriture d'un bloc

Le mode d'écriture des données d'un bloc dépend du paramètre `-SINGLEWRITE` :

| Paramètre `-SINGLEWRITE` | Écriture d'une donnée du bloc par un client OPC |
|---|---|
| Absent | La valeur est seulement mémorisée. Une écriture dans `_State` du bloc (valeur quelconque) déclenche l'écriture de l'ensemble du bloc vers l'équipement, avec les valeurs mémorisées ou acquises. |
| Présent | Chaque donnée est écrite vers l'équipement dès qu'elle est modifiée. |

`-SINGLEWRITE` s'applique s'il figure dans les paramètres du bloc, dans les paramètres de l'équipement ou dans les arguments du serveur.

Vérifiez dans la fiche de l'interface d'échanges le mode d'écriture à appliquer. Les serveurs ThingWorx (écritures JSON) et MQTT (attribut `write`) gèrent ce mode automatiquement `[à confirmer]`.

## Historique et fichier

| Variable | Format | Accès | Description |
|---|---|---|---|
| `_State` (historique) | USHORT | Lecture | Statut de l'historique (code de statut DevI/O). |
| `_State` (fichier) | USHORT | Selon le sens du fichier | Statut du fichier (code de statut DevI/O). `[à confirmer : effet d'une écriture]` |
