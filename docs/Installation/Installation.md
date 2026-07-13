# Installation

Cette section détaille l’installation de Dev I/O et de ses différents composants, ainsi que le contenu du kit fourni afin de vous guider pas à pas dans le déploiement de la solution.

## Contenu du kit d'installation

Généralement, le contenu d'un kit d'installation se présente de la manière suivante, selon vos options commandées.

``` powershell
 setup-devio-x64-b17.5-r_____
│
├──  setup_all.exe
├──  setup_DevIO.exe
│
└──  Interfaces
    ├──  setup_DevIO-Studio.exe
    ├──  setup_DevIOIEModbus.exe
    ├──  setup_DevIO_ConfigurationXML.exe
    ├──  setup_DevIO_OpcUAServer.exe
    └──  setup_Redundancy.exe
```

A minima, le kit est composé de plusieurs "setup" incluant:

- Dev I/O ``setup_DevIO.exe``
- DevIO Studio ``setup_DevIO-Studio.exe``
- DevIO ConfigurationXML ``setup_DevIO_ConfigurationXML.exe``
- d'une ou plusieurs interface(s) d'échange(s) (ex:``setup_DevIOIEModbus``)
- d'une ou plusieurs interface(s) applicative(s) (ex:``setup_DevIO_OpcUAServer.exe``)
- d'eventuelles options, comme la redondance (``setup_Redundancy.exe``)

Même si chacun des setup peuvent être installé de façon indépendante, il est recommandé d'executer ``setup_all.exe``. Celui-ci installera Dev I/O ainsi que l'ensemble des composants situé dans le repertoire ``Interfaces``.

---
## Procédure d'installation
### Etape 1 : Executez `setup_all.exe`
### Etape 2 : Choix de la langue

- Sélectionnez la langue d'installation (par défaut Français).
- Validez en cliquant sur **OK**.

### Etape 3 : Installation du produit DevI/O et de ses interfaces

Cliquez sur **Installer**

### Etape 4 : Choix du répertoire d’installation du produit DevI/O

- Par défaut, Dev I/O est installé dans le répertoire ``C:\Program Files\DevIO``. 
- Cliquez sur **Parcourir** pour modifier le repertoire d'installation.
- Cliquez sur **Suivant** pour poursuivre l’installation.


### Etape 5 : Choix des composants

Les composants suivants peuvent être activés :

| Composant                                   | Description                                                                                 | Recommandation |
|---------------------------------------------|---------------------------------------------------------------------------------------------|----------------|
| Agent SNMP                                  | Active Dev I/O en tant qu’agent SNMP *(fonction obsolète / deprecated)*                    |  Non recommandé |
| Archivage ADO                               | Active le module d’archivage [DevIOArchiveADO](../Configuration/archives/DEVIOArchiveADO.md)                                            | Selon besoin |
| Archivage ODBC                              | Active le module d’archivage [DevIOArchiveODBC](../Configuration/archives/DEVIOArchiveODBC.md)                                           | Selon besoin |
| Suppression automatique des logs serveur [^1]    | Active la purge automatique des journaux serveur *(tâche planifiée)*                        |  Recommandé |
| Suppression automatique des logs protocole [^2] | Active la purge automatique des journaux protocolaires *(tâche planifiée)*                  |  Recommandé |

Cliquer sur **Suivant** pour poursuivre l'installation.
  
### Etape 6 : Tâches supplémentaire

- **Activer la licence** : Exécute automatiquement l'activateur de licence à la poursuite de l'installation.
Se référer au chapitre [Activer la licence](ActivateLicence.md).

- **Ajouter le répertoire d'installation au chemin système** : Ajoute ``<répertoire d'installation DevIO\bin>`` à la variable d'environnement **PATH** [recommanded]

Cliquez sur **Suivant** pour poursuivre l’installation.

### Etape 7 : Confirmation

Vérifiez vos choix, et cliquez sur **Installer**

!!! notes

    Si vous avez choisi d'activer la licence lors du processus d'installation, vous serez invité à renter une clé logicielle. 
    Veuillez vous référer au chapitre [Activer la licence](ActivateLicence.md) ou cliquez sur **Quitter** pour passer cette étape et activer la licence utltérieurement.

L’installation de Dev I/O et des interfaces d’échanges associées commence.
Pour chacune des interfaces, cliquez sur **Installer**.

En fonction du type de composant, se reporter au chapitre associé pour obtenir un complément d’information lié à l'installation.

### Etape 8 : Fin de l'installation

- A la fin de l'installation, vous êtes invité à redemmarrer votre ordinateur (recommandé).
- Cliquez sur **Terminer**



## Notes et références
[^1]:Créer une tâche planifiée Windows nommée *DevIO - Suppression automatique des logs serveur*. Cette tâche exécute ``<répertoire d'installation DevIO>/Data/remsrvlogs.ps1`` **tous les jours à 00h20** (par défaut). Ce script powershell prend en paramètre un nombre de jours (**7** par défaut). Pour modifier ces paramètres, utilisez l'outil **Planificateur de tâches**.

[^2]:Créer une tâche planifiée Windows nommée *DevIO - Suppression automatique des logs protocole*. Cette tâche exécute ``<répertoire d'installation DevIO>/Data/remielogs.ps1`` **tous les jours à 00h25** (par défaut). Ce script powershell prend en paramètre un nombre de jours (**7** par défaut). Pour modifier ces paramètres, utilisez l'outil **Planificateur de tâches**.
Tâche plannifiée Windows 






