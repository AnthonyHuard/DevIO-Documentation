## États DEVIO

### États généraux

| Code | Constante | Description |
| --- | --- | --- |
| 0 | DEVIO\_OK | Opération réussie |
| 1 | DEVIO\_NO\_OK | Opération échouée |
| 2 | DEVIO\_BUSY | Occupé |
| 3 | DEVIO\_WAIT\_INIT | En attente d'initialisation |
| 26 | DEVIO\_ALREADY | Service déjà effectué |

---

### Erreurs & Exceptions

| Code | Constante | Description |
| --- | --- | --- |
| 4 | DEVIO\_ERROR\_LOAD | Environnement DevI/O non opérationnel |
| 5 | DEVIO\_NOT\_SUPPORTED | Fonction non supportée |
| 6 | DEVIO\_SYSTEM\_ERROR | Erreur système |
| 7 | DEVIO\_ILLEGAL | Requête illégale |
| 8 | DEVIO\_TOO\_SMALL | Taille insuffisante |
| 9 | DEVIO\_NO\_DATA | Pas de donnée disponible |
| 10 | DEVIO\_NOT\_FOUND | Élément non trouvé |
| 11 | DEVIO\_BAD\_PARAMETERS | Paramètres incorrects |
| 12 | DEVIO\_BAD\_OBJECT | Objet incorrect |
| 13 | DEVIO\_BAD\_CONFIG | Configuration incorrecte |
| 21 | DEVIO\_CHECKSUM\_ERROR | Erreur de checksum |
| 28 | DEVIO\_ERROR\_OPEN | Erreur à l'ouverture |
| 29 | DEVIO\_HARDWARE\_FAILURE | Échec matériel |
| 30 | DEVIO\_ACCES\_DENIED | Accès refusé |
| 31 | DEVIO\_NOT\_AVAILABLE | Ressource non disponible |
| 32 | DEVIO\_NOT\_READY | Ressource non prête |
| 39 | DEVIO\_AUTHENTICATION\_FAILURE | Échec d'authentification |
| 45 | DEVIO\_OVERRUN\_ERROR | Débordement (buffer overrun) |
| 46 | DEVIO\_PARITY\_ERROR | Erreur de parité |
| 47 | DEVIO\_FRAMING\_ERROR | Erreur de trame |
| 64 | DEVIO\_DATA\_ERROR | Erreur de données |

---

### Timeout

| Code | Constante | Description |
| --- | --- | --- |
| 16 | DEVIO\_MAX\_ECHANGES | Maximum d'échanges atteint |
| 17 | DEVIO\_TIMEOUT\_SESSION | Timeout de session |
| 18 | DEVIO\_TIMEOUT\_ACTIVITY | Timeout d'inactivité |
| 19 | DEVIO\_TIMEOUT\_RESPONSE | Pas de réponse dans le temps imparti |
| 20 | DEVIO\_TIMEOUT\_BYTE | Timeout inter-caractères |

---

### Connexion / Déconnexion

| Code | Constante | Description |
| --- | --- | --- |
| 14 | DEVIO\_DISCONNECTION | Déconnexion |
| 15 | DEVIO\_CONNECTION | Connexion |
| 27 | DEVIO\_FIRST\_ERROR\_CNX | Première erreur de connexion |
| 40 | DEVIO\_LAST\_ERROR\_CNX | Dernière erreur de connexion |
| 41 | DEVIO\_EQUIPMENT\_DISCONNECTION | Déconnexion de l'équipement |
| 42 | DEVIO\_EQUIPMENT\_CONNECTION | Connexion de l'équipement effective |
| 43 | DEVIO\_PROCESS\_EQUIPMENT\_CONNECTION | Connexion de l'équipement en cours |

---

### Téléphonie / Communication

| Code | Constante | Description |
| --- | --- | --- |
| 33 | DEVIO\_LINE\_BUSY | Ligne occupée |
| 34 | DEVIO\_VOICE\_ANSWER | Réponse vocale |
| 35 | DEVIO\_NO\_ANSWER | Pas de réponse |
| 36 | DEVIO\_TEMPORIZE | Temporisation |
| 37 | DEVIO\_NO\_CARRIER | Pas de porteuse |
| 38 | DEVIO\_NO\_DIAL\_TONE | Pas de tonalité |
| 44 | DEVIO\_JUNCTION | Jonction |
| 48 | DEVIO\_DIAL\_TONE | Tonalité détectée |
| 49 | DEVIO\_DIALING | Numérotation en cours |
| 50 | DEVIO\_RING\_INDICATION | Indication de sonnerie |
| 51 | DEVIO\_PROCEEDING | Établissement en cours |
| 52 | DEVIO\_INCOMING\_CALL | Appel entrant |

---

### Tâches

| Code | Constante | Description |
| --- | --- | --- |
| 53 | DEVIO\_TASK\_START | Tâche démarrée |
| 54 | DEVIO\_TASK\_STOP | Tâche arrêtée |
| 55 | DEVIO\_TASK\_RUN | Tâche en exécution |
| 56 | DEVIO\_TASK\_INHIBITION\_ON | Tâche inhibée |
| 57 | DEVIO\_TASK\_INHIBITION\_OFF | Tâche non inhibée |

---

### Inhibitions

| Code | Constante | Description |
| --- | --- | --- |
| 23 | DEVIO\_INHIBITION | Entité inhibée |
| 24 | DEVIO\_INHIBITION\_ON | Inhibition activée |
| 25 | DEVIO\_INHIBITION\_OFF | Inhibition levée |
| 58 | DEVIO\_TRIGGER\_INHIBITION\_ON | Trigger inhibé |
| 59 | DEVIO\_TRIGGER\_INHIBITION\_OFF | Trigger non inhibé |
| 60 | DEVIO\_GROUP\_OBJECT\_EXIST | Groupe d'objets existant |
| 61 | DEVIO\_OPERAND\_INHIBITION | Opérande inhibée |
| 62 | DEVIO\_OPERAND\_INHIBITION\_ON | Inhibition opérande activée |
| 63 | DEVIO\_OPERAND\_INHIBITION\_OFF | Inhibition opérande levée |

---

### Gestion des données / Base

| Code | Constante | Description |
| --- | --- | --- |
| 22 | DEVIO\_NO\_BD\_REFRESH | Pas de rafraîchissement de la base |
| 65 | DEVIO\_DISCOVERY\_START | Démarrage de la découverte |
| 66 | DEVIO\_DISCOVERY\_STOP | Arrêt de la découverte |
| 67 | DEVIO\_IMPORT\_START | Démarrage de l'import |
| 68 | DEVIO\_IMPORT\_STOP | Arrêt de l'import |
| 69 | DEVIO\_DB\_UPDATE\_START | Démarrage de la mise à jour de la base |
| 70 | DEVIO\_DB\_UPDATE\_STOP | Fin de la mise à jour de la base |
| 71 | DEVIO\_HISTORICAL\_DATA\_COMPLETE | Données historiques complètes |
| 72 | DEVIO\_HISTORICAL\_DATA\_UNCOMPLETE | Données historiques incomplètes |
| 73 | DEVIO\_REALTIME\_DATA\_COMPLETE | Données temps réel complètes |
| 74 | DEVIO\_REALTIME\_DATA\_UNCOMPLETE | Données temps réel incomplètes |
| 75 | DEVIO\_DB\_FULL | Base de données pleine |