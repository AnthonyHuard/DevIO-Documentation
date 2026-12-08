---
module: Statuts
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; liste des statuts vérifiée sur DevI/O 17.5 (ajout des statuts 76 à 80 et 65535, libellés texte)
    version: '17.5'
---

# Statuts DevI/O

Un statut est un code numérique que DevI/O associe à une donnée, à un équipement, à un canal ou à une interface, ou qu'il renvoie en réponse à une demande. Les codes vont de 0 à 80, plus la valeur particulière 65535.

Chaque statut possède un libellé texte. Ce libellé apparaît notamment :

-   dans les réponses aux [commandes en ligne](../Exploitation/commandes-en-ligne.md), lorsque le mode texte est activé par la commande `OPTIONS` (options `TEXT` et `ETEXT`) ; sinon le code numérique est affiché ;
-   dans le journal des connexions ;
-   dans les archives d'historiques au format CSV, lorsque l'état des valeurs y est enregistré.

Un statut sans libellé est affiché sous la forme `?Status:<code>` (cas des codes 27, 61 et 75).

**Remarque** : DevI/O classe les statuts 48 à 74 comme des statuts d'information, et non comme des erreurs. Pour un canal, `DEVIO_CONNECTION`, `DEVIO_DISCONNECTION` et `DEVIO_BUSY` ne sont pas non plus considérés comme des erreurs.

## Statuts généraux

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 0 | `DEVIO_OK` | `OK` | Opération réussie ; l'élément est dans un état normal. |
| 1 | `DEVIO_NO_OK` | `ERROR` | Échec de l'opération (erreur générale). |
| 2 | `DEVIO_BUSY` | `BUSY` | Occupé. Sur un équipement : une connexion ou une déconnexion est en cours. |
| 3 | `DEVIO_WAIT_INIT` | `WAIT_INIT` | En attente d'initialisation. |
| 26 | `DEVIO_ALREADY` | `ALREADY` | L'élément demandé existe déjà (par exemple, un abonnement déjà enregistré pour le même client). |
| 60 | `DEVIO_GROUP_OBJECT_EXIST` | `GROUP_OBJECT_EXIST` | L'entité appartient déjà à un groupe, alors qu'une appartenance à un seul groupe est demandée. |
| 65535 | `DEVIO_UNSIGNIFIANT` | `UNSIGNIFIANT` | Statut non significatif : aucun statut n'est défini pour cet élément. |

## Erreurs de traitement et de configuration

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 4 | `DEVIO_ERROR_LOAD` | `ERROR_LOAD` | Erreur de chargement. |
| 5 | `DEVIO_NOT_SUPPORTED` | `NOT_SUPPORTED` | Fonction non supportée. |
| 6 | `DEVIO_SYSTEM_ERROR` | `SYSTEM_ERROR` | Erreur système. Lors d'une autodécouverte ou d'une commande de contrôle : l'interface d'échanges de l'équipement est en défaut. |
| 7 | `DEVIO_ILLEGAL` | `ILLEGAL` | Demande illégale. Lors d'une autodécouverte ou d'une commande de contrôle : l'équipement n'a pas d'interface d'échanges. |
| 8 | `DEVIO_TOO_SMALL` | `RESSOURCE_TOO_SMALL` | Ressource ou taille insuffisante. |
| 9 | `DEVIO_NO_DATA` | `NO_DATA` | Pas de donnée disponible. |
| 10 | `DEVIO_NOT_FOUND` | `NOT_FOUND` | Élément non trouvé. |
| 11 | `DEVIO_BAD_PARAMETERS` | `BAD_PARAMETERS` | Paramètres incorrects. |
| 12 | `DEVIO_BAD_OBJECT` | `BAD_OBJECT` | Objet incorrect. |
| 13 | `DEVIO_BAD_CONFIG` | `BAD_CONFIG` | Configuration incorrecte. |
| 64 | `DEVIO_DATA_ERROR` | `DATA_ERROR` | Erreur de données. |
| 75 | `DEVIO_DB_FULL` | aucun | Base de données du serveur pleine : le nombre maximal d'objets est atteint et la création d'un nouvel objet est refusée. |

## Valeurs et rafraîchissement

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 22 | `DEVIO_NO_BD_REFRESH` | `NO_BD_REFRESH` | Valeur inchangée : la nouvelle valeur reçue est identique à la précédente ; seul l'horodatage est transmis aux clients OPC. Ce statut est renvoyé dans la réponse à la lecture mais n'est pas mémorisé sur la donnée. |

## Connexion des canaux et des équipements

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 14 | `DEVIO_DISCONNECTION` | `DISCONNECTION` | Déconnexion (liaison physique, canal). |
| 15 | `DEVIO_CONNECTION` | `CONNECTION` | Connexion établie (liaison physique, canal). |
| 16 | `DEVIO_MAX_ECHANGES` | `MAX_ECHANGES` | Nombre maximal d'essais atteint : les essais de connexion de l'équipement sur ses canaux sont épuisés. |
| 36 | `DEVIO_TEMPORIZE` | `TEMPORIZE` | Demande mise en attente. Sur un équipement : la demande de connexion est temporisée parce que le canal est occupé. Sur une donnée : une écriture est en attente de traitement. |
| 41 | `DEVIO_EQUIPMENT_DISCONNECTION` | `EQUIPMENT_DISCONNECTION` | Déconnexion de l'équipement au niveau de l'interface d'échanges (protocole). |
| 42 | `DEVIO_EQUIPMENT_CONNECTION` | `EQUIPMENT_CONNECTION` | Équipement connecté au niveau de l'interface d'échanges (protocole). |
| 43 | `DEVIO_PROCESS_EQUIPMENT_CONNECTION` | `PROCESS_EQUIPMENT_CONNECTION` | Connexion de l'équipement en cours. |
| 80 | `DEVIO_UNSOLICITED_DISCONNECTION` | `UNSOLICITED_DISCONNECTION` | Déconnexion non sollicitée : enregistrée dans le journal des connexions lorsque la déconnexion n'a pas été demandée par le serveur (par exemple, durée maximale de session écoulée). |

**Remarque** : en cas de perte de la liaison physique avant la déconnexion protocolaire, l'équipement conserve l'état `DEVIO_DISCONNECTION`, afin que la prochaine connexion rétablisse d'abord la liaison physique.

## Délais et durées de session

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 17 | `DEVIO_TIMEOUT_SESSION` | `TIMEOUT_SESSION` | Durée maximale de session du canal écoulée : le canal est déconnecté. |
| 18 | `DEVIO_TIMEOUT_ACTIVITY` | `TIMEOUT_ACTIVITY` | Délai d'inactivité du canal écoulé : le canal est déconnecté. |
| 19 | `DEVIO_TIMEOUT_RESPONSE` | `TIMEOUT_RESPONSE` | Pas de réponse dans le délai imparti. |
| 20 | `DEVIO_TIMEOUT_BYTE` | `TIMEOUT_BYTE` | Délai inter-caractères dépassé. |
| 78 | `DEVIO_WARNING_SESSION_TIME` | `WARNING_SESSION_TIME` | Préavis de fin de session : `<n>` % de la durée maximale de session du canal sont écoulés. |
| 79 | `DEVIO_WARNING_INACTIVITY_TIME` | `WARNING_INACTIVITY_TIME` | Préavis d'inactivité : `<n>` % du délai d'inactivité du canal sont écoulés. |

**Remarque** : les préavis 78 et 79 ne sont émis que si le champ **Paramètres** des paramètres de canal contient respectivement `-WS <n>` ou `-WI <n>`, avec `<n>` compris entre 1 et 99, et seulement par les interfaces canal qui gèrent ces options (voir par exemple [DevIOICSocket](../Configuration/IC/DEVIOICSocket.md)).

## Erreurs de connexion d'un canal

Les codes 27 à 40 forment la plage des erreurs de connexion d'un canal. Les codes 27 et 40 en sont les bornes et ne décrivent pas une erreur particulière.

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 27 | `DEVIO_FIRST_ERROR_CNX` | aucun | Borne de début de la plage des erreurs de connexion. |
| 28 | `DEVIO_ERROR_OPEN` | `ERROR_OPEN` | Erreur à l'ouverture. |
| 29 | `DEVIO_HARDWARE_FAILURE` | `HARDWARE_FAILURE` | Défaillance matérielle. |
| 30 | `DEVIO_ACCES_DENIED` | `ACCES_DENIED` | Accès refusé. |
| 31 | `DEVIO_NOT_AVAILABLE` | `NOT_AVAILABLE` | Non disponible. Lors de la connexion d'un équipement : aucun canal de l'équipement n'est disponible. |
| 32 | `DEVIO_NOT_READY` | `NOT_READY` | Non prêt. |
| 33 | `DEVIO_LINE_BUSY` | `LINE_BUSY` | Ligne occupée (réponse du modem ou du réseau). |
| 34 | `DEVIO_VOICE_ANSWER` | `VOICE_ANSWER` | Une personne a répondu à la place d'un modem. |
| 35 | `DEVIO_NO_ANSWER` | `NO_ANSWER` | Pas de réponse du correspondant. |
| 37 | `DEVIO_NO_CARRIER` | `NO_CARRIER` | Pas de porteuse (réponse du modem). |
| 38 | `DEVIO_NO_DIAL_TONE` | `NO_DIAL_TONE` | Pas de tonalité (réponse du modem). |
| 39 | `DEVIO_AUTHENTICATION_FAILURE` | `AUTHENTICATION_FAILURE` | Échec d'authentification. |
| 40 | `DEVIO_LAST_ERROR_CNX` | `LAST_ERROR_CNX` | Borne de fin de la plage des erreurs de connexion. |

Le code 36 (`DEVIO_TEMPORIZE`), situé dans cette plage, est décrit avec les statuts de connexion.

## Erreurs de transmission

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 21 | `DEVIO_CHECKSUM_ERROR` | `CHECKSUM_ERROR` | Erreur de somme de contrôle (checksum). |
| 44 | `DEVIO_JUNCTION` | `JUNCTION` | Jonction `[à confirmer]`. |
| 45 | `DEVIO_OVERRUN_ERROR` | `OVERRUN_ERROR` | Débordement en réception (overrun). |
| 46 | `DEVIO_PARITY_ERROR` | `PARITY_ERROR` | Erreur de parité. |
| 47 | `DEVIO_FRAMING_ERROR` | `FRAMING_ERROR` | Erreur de trame (framing). |

## Établissement des appels

Ces statuts informent de la progression d'un appel ; ce ne sont pas des erreurs.

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 48 | `DEVIO_DIAL_TONE` | `DIAL_TONE` | Tonalité détectée. |
| 49 | `DEVIO_DIALING` | `DIALING` | Numérotation en cours. |
| 50 | `DEVIO_RING_INDICATION` | `RING` | Sonnerie détectée sur la ligne. |
| 51 | `DEVIO_PROCEEDING` | `PROCEEDING` | Appel en cours d'établissement. |
| 52 | `DEVIO_INCOMING_CALL` | `INCOMING_CALL` | Appel entrant : une connexion entrante est reçue sur le canal (par exemple, une connexion TCP entrante) ; l'équipement appelant prend ce statut. |

## Tâches

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 53 | `DEVIO_TASK_START` | `TASK_START` | Tâche démarrée. |
| 54 | `DEVIO_TASK_STOP` | `TASK_STOP` | Tâche arrêtée. |
| 55 | `DEVIO_TASK_RUN` | `TASK_RUN` | Tâche en cours d'exécution. |

## Inhibitions

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 23 | `DEVIO_INHIBITION` | `INHIBITION` | Entité inhibée : la mise à jour de sa valeur n'est pas effectuée. |
| 24 | `DEVIO_INHIBITION_ON` | `INHIBITION_ON` | Début d'inhibition de l'entité. |
| 25 | `DEVIO_INHIBITION_OFF` | `INHIBITION_OFF` | Fin d'inhibition de l'entité. |
| 56 | `DEVIO_TASK_INHIBITION_ON` | `TASK_INHIBITION_ON` | Début d'une inhibition de type tâche. |
| 57 | `DEVIO_TASK_INHIBITION_OFF` | `TASK_INHIBITION_OFF` | Fin d'une inhibition de type tâche. |
| 58 | `DEVIO_TRIGGER_INHIBITION_ON` | `TRIGGER_INHIBITION_ON` | Début d'une inhibition de type déclencheur (trigger). |
| 59 | `DEVIO_TRIGGER_INHIBITION_OFF` | `TRIGGER_INHIBITION_OFF` | Fin d'une inhibition de type déclencheur (trigger). |
| 61 | `DEVIO_OPERAND_INHIBITION` | aucun | Opérande inhibé. |
| 62 | `DEVIO_OPERAND_INHIBITION_ON` | `OPERAND_INHIBITION_ON` | Un opérande d'une variable est dans un état d'inhibition (codes 23, 24, 56, 58, 61 ou 62). |
| 63 | `DEVIO_OPERAND_INHIBITION_OFF` | `OPERAND_INHIBITION_OFF` | Un opérande d'une variable sort d'inhibition (codes 25, 57, 59 ou 63). |

## Autodécouverte, import, configuration et commandes d'équipement

Ces statuts sont portés par l'équipement concerné.

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 65 | `DEVIO_DISCOVERY_START` | `DISCOVERY_START` | Début de l'autodécouverte de l'équipement. |
| 66 | `DEVIO_DISCOVERY_STOP` | `DISCOVERY_STOP` | Fin de l'autodécouverte de l'équipement. |
| 67 | `DEVIO_IMPORT_START` | `IMPORT_START` | Début de l'import XML de la configuration de l'équipement. |
| 68 | `DEVIO_IMPORT_STOP` | `IMPORT_STOP` | Fin de l'import XML de la configuration de l'équipement. |
| 69 | `DEVIO_DB_UPDATE_START` | `DB_UPDATE_START` | Début de la mise à jour de la configuration de l'équipement par l'autoconfiguration XML. |
| 70 | `DEVIO_DB_UPDATE_STOP` | `DB_UPDATE_STOP` | Fin de la mise à jour de la configuration de l'équipement par l'autoconfiguration XML. |
| 76 | `DEVIO_CONTROL_START` | `CONTROL_START` | Début du traitement d'une demande de contrôle sur l'équipement. Également renvoyé lorsqu'une demande de contrôle est déjà en cours. |
| 77 | `DEVIO_CONTROL_STOP` | `CONTROL_STOP` | Fin du traitement d'une demande de contrôle sur l'équipement. |

## Fin des commandes d'acquisition

Ces statuts sont affectés à la variable interne `_IOCTRL_State` de l'équipement lorsque toutes les lectures lancées par une commande `_IOCTRL` sont terminées (voir [Variables internes](variables-internes.md)).

| Code | Constante | Libellé | Description |
| --- | --- | --- | --- |
| 71 | `DEVIO_HISTORICAL_DATA_COMPLETE` | `HISTORICAL_DATA_COMPLETE` | Lecture des historiques terminée : toutes les lectures ont abouti. |
| 72 | `DEVIO_HISTORICAL_DATA_UNCOMPLETE` | `HISTORICAL_DATA_UNCOMPLETE` | Lecture des historiques terminée : au moins une lecture a échoué. |
| 73 | `DEVIO_REALTIME_DATA_COMPLETE` | `REALTIME_DATA_COMPLETE` | Lecture des données temps réel terminée : toutes les lectures ont abouti. |
| 74 | `DEVIO_REALTIME_DATA_UNCOMPLETE` | `REALTIME_DATA_UNCOMPLETE` | Lecture des données temps réel terminée : au moins une lecture a échoué. |
