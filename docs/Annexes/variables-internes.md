# Pilotage DevI/O en OPC — Statuts et variables internes

## Variables internes

### Equipements

???- note "**``_CNX_CMD``** Commande de connexion ou de déconnexion à un équipement"

    **Format** : ``bool``
    **Accessibilité** : Lecture/Ecriture

    | **Valeur** | **Description** |
	|------------|-----------------|
    |``true``|Demander une connexion à l'équipement|
    |``false``|Demander une déconnexion à l'équipement|

    Pilotage de la connexion à un équipement en appel sortant. En retour, ``_CNX`` passe à ``true`` si l'équipement est connecté (``_CNX_OUT`` passe également à ``true`` si la connexion est sortante).

???- note "**``_CNX``** Statut de connexion ou de déconnexion à un équipement (appel sortant ou entrant)"

    **Format** : ``bool``
    **Accessibilité** : Lecture

    | **Valeur** | **Description** |
	|------------|-----------------|
    |``true``|Equipement connecté|
    |``false``|Equipement déconnecté|

???- note "**``_CNX_OUT``** Statut de connexion ou de déconnexion à un équipement sur appel sortant"

    **Format** : ``bool``
    **Accessibilité** : Lecture

    | **Valeur** | **Description** |
	|------------|-----------------|
    |``true``|Equipement connecté en appel sortant|
    |``false``|Equipement déconnecté en appel sortant|

???- note "**``_CNX_IN``** Statut de connexion ou de déconnexion à un équipement sur appel entrant"

    **Format** : ``bool``
    **Accessibilité** : Lecture

    | **Valeur** | **Description** |
	|------------|-----------------|
    |``true``|Equipement connecté en appel entrant|
    |``false``|Equipement déconnecté en appel entrant|

???- note "**``_Polling``** Commande de lecture périodique de toutes les entités d'un équipement"

    **Format** : ``bool``
    **Accessibilité** : Lecture/Ecriture

    | **Valeur** | **Description** |
	|------------|-----------------|
    |``true``|Démarre la scrutation|
    |``false``|Stoppe la scrutation|

    Concerne toutes les entités configurées avec une périodicité de lecture. Peut également être piloté via l'argument serveur ``-NO_POLLING``, l'argument d'interface ``-NOP``, ou en définissant simplement une périodicité sur les entités concernées. Exploitable depuis un client OPC ou depuis Dev I/O Studio.

???- note "**``_IOCTRL``** Commande d'acquisition des historiques et des données temps réel"

    **Format** : ``ushort``
    **Accessibilité** : Lecture/Ecriture

    | **Valeur** | **Description** |
	|------------|-----------------|
    |``15``|Lecture en masse d'historiques|
    |``16``|Lecture en masse d'infos temps réel|
    |``17``|Lecture en masse d'historiques et d'infos temps réel|
    |``18``|Lecture des historiques sur appel entrant (``-HISTOALM``)|
    |``19``|Lecture des historiques sur appel entrant (``-HISTOALM``) et des infos temps réel|
    |``20``|Lecture des historiques d'alarmes (``-ALARMS``)|
    |``21``|Lecture des historiques d'alarmes (``-ALARMS``) et des infos temps réel|
    |``22``|Lecture de tous les historiques sauf ceux ``-ALARMS`` (= 15 moins 20)|
    |``23``|Lecture d'infos temps réel et de tous les historiques sauf ceux ``-ALARMS`` (= 17 moins 20 = 16 et 22)|
    |``24``|Enchaîne une connexion à l'équipement + 17 + une déconnexion (équivalent à ``-OSET 17`` + 1 => ``_CNX_CMD``)|
    |``25``|Stop ``-AUTOCNX``|
    |``26``|Restart ``-AUTOCNX``|
    |``28``|Stop ``-OSET``|
    |``29``|Restart ``-OSET``|
    |``30``|Lecture des données du groupe 0 (option ``-GRP0``)|
    |``31``|Lecture des données du groupe 1 (option ``-GRP1``)|
    |``32``|Lecture des données du groupe 2 (option ``-GRP2``)|
    |``33``|Lecture des données du groupe 3 (option ``-GRP3``)|
    |``34``|Lecture des données du groupe 4 (option ``-GRP4``)|
    |``35``|Lecture des données du groupe 5 (option ``-GRP5``)|
    |``36``|Lecture des données du groupe 6 (option ``-GRP6``)|
    |``37``|Lecture des données du groupe 7 (option ``-GRP7``)|
    |``38``|Lecture des données du groupe 8 (option ``-GRP8``)|
    |``39``|Lecture des données du groupe 9 (option ``-GRP9``)|
    |``40``|Mise à l'heure courante (nécessite la présence d'une donnée de type datation)|
    |``41``|Etend la période maximale de session du canal en cours d'utilisation|

???- note "**``_IOCTRL_State``** Statut d'acquisition des historiques et des données temps réel"

    **Format** : ``ushort``
    **Accessibilité** : Lecture

    | **Valeur** | **Description** |
	|------------|-----------------|
    |``0``|Connexion ou déconnexion|
    |``2``|En cours de traitement|
    |``71``|Historiques reçus en totalité|
    |``72``|Historiques non reçus en totalité|
    |``73``|Infos temps réel reçues en totalité|
    |``74``|Infos temps réel non reçues en totalité|

    Statut mis à jour à la suite d'une commande ``_IOCTRL`` ou d'une tâche d'acquisition automatique.

???- note "**``_State``** Statut de l'équipement"

    **Format** : ``ushort``
    **Accessibilité** : Lecture

    | **Code** | **Statut** | **Description** |
    |----------|------------|-----------------|
    | 0        | OK   |                 |
    | 1        | NO_OK|                 |
    | 2        | BUSY | Occupé          |
    | 14       | DISCONNECTION | Déconnexion |
    | 15       | CONNECTION | Connexion |
    | 16       | MAX_ECHANGES | Maximum d'échanges atteint |
    | 17       | TIMEOUT_SESSION | Session terminée sur « timeout » session |
    | 18       | TIMEOUT_ACTIVITY | Session terminée sur « timeout » d'inactivité |
    | 41       | EQUIPMENT_DISCONNECTION | Equipement déconnecté |
    | 42       | EQUIPMENT_CONNECTION | Equipement connecté |
    | 65       | DISCOVERY_START | Début de l'autodécouverte |
    | 66       | DISCOVERY_STOP  | Fin de l'autodécouverte |
    | 67       | IMPORT_START    | Début de l'import par fichier |
    | 68       | IMPORT_STOP     | Fin de l'import par fichier |
    | 69       | DB_UPDATE_START | Début de l'autoconfiguration |
    | 70       | DB_UPDATE_STOP  | Fin de l'autoconfiguration |

    Mis en œuvre via un abonnement OPC dans Dev I/O Studio. Le code complet des statuts (``_STATE``) est référencé en fin de document.

---

### Canal

???- note "**``_State``** Statut du canal"

    **Format** : ``ushort``
    **Accessibilité** : Lecture

    | **Code** | **Statut** | **Description** |
    |----------|------------|-----------------|
    | 2        | BUSY | Occupé |
    | 31       | NOT_AVAILABLE | Indisponible |
    | 32       | NOT_READY | Ressource non prête |
    | 33       | LINE_BUSY | Ligne occupée |
    | 34       | VOICE_ANSWER | Réponse |
    | 35       | NO_ANSWER | Pas de réponse |
    | 36       | TEMPORIZE | Temporisation |
    | 37       | NO_CARRIER | Pas de porteuse |
    | 38       | NO_DIAL_TONE | Pas de tonalité |
    | 44       | JUNCTION | Jonction |
    | 45       | OVERRUN_ERROR | Erreur |
    | 46       | PARITY_ERROR | Erreur de parité |
    | 47       | FRAMING_ERROR | Erreur de trame |
    | 48       | DIAL_TONE | Tonalité OK |
    | 49       | DIALING | Numérotation en cours |
    | 50       | RING_INDICATION | Indication de sonnerie |
    | 51       | PROCEEDING | En cours |
    | 52       | INCOMING_CALL | Appel entrant |

    Mis en œuvre via un abonnement OPC dans Dev I/O Studio. Le référencement complet des statuts (``_STATE``) figure en fin de document.

---

### Bloc

???- note "**``_State``** Statut du bloc — déclenchement de l'écriture"

    **Format** : ``ushort``
    **Accessibilité** : Lecture/Ecriture

    Ecriture du bloc entier.

    Lorsque le paramètre ``-SINGLEWRITE`` est présent dans un bloc, les données du bloc sont écrites une par une, au moment de l'écriture dans la donnée du bloc.

    Si le paramètre ``-SINGLEWRITE`` est absent, les données écrites sont d'abord stockées en mémoire : il faut alors une écriture dans la variable ``_State`` (la valeur écrite est ignorée) pour déclencher l'écriture simultanée de toutes les variables du bloc, avec les valeurs précédemment stockées ou acquises.

    Vérifier dans l'interface d'échanges (IE) quel est le bon mode de fonctionnement à appliquer. Les interfaces Thingworx (écritures JSON) et Mqtt (attribut ``write``) gèrent ce mode de fonctionnement de manière automatique.

---

### Serveur

???- note "**``Server._CLIENT_WATCHDOG``** Surveillance du client OPC"

    **Format** : mis à disposition du client OPC
    **Accessibilité** : Lecture/Ecriture (incrémentation attendue du client)

    Cette variable doit être incrémentée périodiquement par le client OPC (par exemple le superviseur). Si elle n'est pas modifiée au bout de N secondes (paramètre serveur Dev I/O ``-CW N``), une action est déclenchée selon le paramètre serveur ``-CWACT`` :

    | **Valeur ``-CWACT``** | **Description** |
	|------------|-----------------|
    |``-4``|Le serveur Dev I/O est arrêté (arrêt des interfaces puis du serveur)|
    |``-3``|Les tâches protocoles sont arrêtées (arrêt des interfaces)|
    |``-2``|Les équipements sont déconnectés (toutes les connexions en cours sont interrompues)|
    |``-1``|La surveillance est interrompue (valeur de ``Server._CLIENT_WATCHDOG``)|

???- note "**``Server._SERVER_WATCHDOG``** Surveillance du serveur OPC"

    **Format** : entier incrémental
    **Accessibilité** : Lecture

    Permet de signaler que le serveur OPC (= serveur Dev I/O) est présent. Cette valeur est incrémentée par le serveur tant que le processus s'exécute.

---

