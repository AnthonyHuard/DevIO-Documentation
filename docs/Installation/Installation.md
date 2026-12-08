---
module: Installation
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; vérification sur les kits DevI/O 17.5
    version: '17.5'
---

# Installation

Cette page décrit le contenu du kit DevI/O 17.5, le déroulement de l'installation et ce qu'elle met en place sur le poste. Vérifiez au préalable les [prérequis](prerequis.md).

## Contenu du kit d'installation

Le kit est livré sous la forme d'une archive `setup-devio-x64-b17.5-r<révision>.zip`. Son contenu dépend des options commandées. Exemple :

```text
setup-devio-x64-b17.5-r<révision>
│
├── setup_all.exe
├── setup_DevIO.exe
│
└── Interfaces
    ├── setup_DevIO-Studio.exe
    ├── setup_DevIO_ConfigurationXML.exe
    ├── setup_DevIO_OpcUAServer.exe
    ├── setup_DevIOIEModbus.exe
    └── setup_DevIORedundancy.exe
```

| Programme | Rôle |
|---|---|
| `setup_all.exe` | Installe DevI/O puis tous les programmes du dossier `Interfaces`, en une seule fois. |
| `setup_DevIO.exe` | Serveur DevI/O, outil d'activation de licence, interfaces canal livrées en standard, modules d'archivage ODBC et ADO. |
| `Interfaces\setup_DevIO-Studio.exe` | DevI/O Studio et l'icône de notification DevI/O. |
| `Interfaces\setup_DevIO_ConfigurationXML.exe` | DevI/O Configuration XML. |
| `Interfaces\setup_DevIOIE<Nom>.exe` | Une interface d'échanges. |
| `Interfaces\setup_DevIO_<Nom>Server.exe` | Une interface applicative. |
| Autres programmes du dossier `Interfaces` | Options : redondance, modules d'archives, outils. |

La liste complète des programmes d'installation de la version 17.5 est donnée dans la page [Disponibilité des modules](../disponibilite.md).

**Remarque** : les programmes du dossier `Interfaces` s'installent dans le répertoire de DevI/O. Installez donc toujours `setup_DevIO.exe` en premier, ou utilisez `setup_all.exe`, qui respecte cet ordre.

## Procédure d'installation

### Étape 1 : lancer `setup_all.exe`

Lancez `setup_all.exe` avec un compte administrateur.

### Étape 2 : choisir la langue

Choisissez la langue d'installation (français ou anglais) et validez. Cette langue est reprise pour tous les programmes installés ensuite.

### Étape 3 : installer DevI/O

`setup_all.exe` lance d'abord l'installation de DevI/O (`setup_DevIO.exe`).

**Répertoire d'installation**

Le répertoire proposé est `C:\Program Files\DevIO`. Si DevI/O est déjà installé sur le poste, c'est le répertoire de l'installation existante qui est proposé. Cliquez sur **Parcourir** pour le changer, puis sur **Suivant**.

**Composants**

| Composant | Contenu | Installation complète | Installation compacte |
|---|---|---|---|
| Agent SNMP | Agent SNMP de DevI/O | Oui | Non |
| Archivage, puis Archivage ODBC | Module d'archivage [ODBC](../Configuration/archives/DEVIOArchiveODBC.md) | Oui | Non |
| Archivage, puis Archivage ADO | Module d'archivage [ADO](../Configuration/archives/DEVIOArchiveADO.md) | Oui | Non |
| Suppression automatique des logs, puis Suppression automatique des logs serveur | Tâche planifiée de purge des journaux du serveur | Oui | Oui |
| Suppression automatique des logs, puis Suppression automatique des logs protocoles | Tâche planifiée de purge des journaux des interfaces | Oui | Oui |

Choisissez un type d'installation, ou cochez les composants voulus, puis cliquez sur **Suivant**.

**Tâches supplémentaires**

| Tâche | Effet |
|---|---|
| Activer la licence | Ouvre l'outil d'activation de licence à la fin de l'installation de DevI/O. Voir [Activer la licence](ActivateLicence.md). |
| Ajouter le répertoire de l'application au chemin système (nécessite un redémarrage) | Ajoute le dossier `Bin` de DevI/O à la variable d'environnement `PATH`. |

Cliquez sur **Suivant**, vérifiez le récapitulatif puis cliquez sur **Installer**.

Si la tâche **Activer la licence** est cochée, l'outil d'activation s'ouvre pendant l'installation. Saisissez la clé, ou fermez l'outil pour activer la licence plus tard.

### Étape 4 : installer les programmes du dossier `Interfaces`

`setup_all.exe` lance ensuite, l'un après l'autre, chaque programme du dossier `Interfaces`. Pour chacun, vérifiez le récapitulatif et cliquez sur **Installer**.

L'installation de DevI/O Studio propose deux tâches :

| Tâche | Effet |
|---|---|
| Créer une icône sur le Bureau | Raccourci vers DevI/O Studio sur le Bureau. |
| `Démarrage automatique de l'icône de notification DevIO` | L'icône de notification DevI/O se lance à l'ouverture de chaque session Windows. |

L'icône de notification est lancée à la fin de l'installation de DevI/O Studio.

### Étape 5 : redémarrer

À la fin, `setup_all.exe` demande de redémarrer l'ordinateur. Acceptez le redémarrage : il est nécessaire, en particulier pour la prise en compte du chemin système.

## Ce que l'installation met en place

**Service Windows**

L'installation de DevI/O déclare le service `Service DevIO`, en démarrage automatique. Il n'est pas démarré par l'installation : il démarre au redémarrage de l'ordinateur, ou depuis l'icône de notification (voir [Démarrer votre projet](../Commencer/Demarrer%20votre%20projet.md)).

**Attention** : sans licence activée, le serveur DevI/O refuse de fonctionner en service. Activez la licence avant de démarrer le service.

**Répertoires**

| Répertoire | Contenu |
|---|---|
| `<répertoire DevI/O>\Bin` | Programmes du serveur, des interfaces et des outils. |
| `<répertoire DevI/O>\Data` | Scripts de purge des journaux, scripts SQL des modules d'archivage. |
| `<répertoire DevI/O>\Data\Bases` | Emplacement prévu pour les projets. |
| `<répertoire DevI/O>\Data\Models` | Emplacement prévu pour les modèles. |
| `<répertoire DevI/O>\Studio` | DevI/O Studio. |
| `<répertoire DevI/O>\Tray` | Icône de notification DevI/O. |
| `<répertoire DevI/O>\Documentations` | Documentation PDF. |

Le répertoire de DevI/O est modifiable par tous les utilisateurs du poste.

**Menu Démarrer**

Le groupe `DevIO` du menu Démarrer contient :

-   **Activer la licence** ;
-   la documentation ;
-   la désinstallation de DevI/O ;
-   DevI/O Studio et l'icône de notification, si DevI/O Studio est installé ;
-   DevI/O Configuration XML, s'il est installé.

**Tâches planifiées de purge des journaux**

| Tâche planifiée | Composant | Heure | Action |
|---|---|---|---|
| `DevIO - Suppression automatique des logs serveur` | Suppression automatique des logs serveur | Tous les jours à 00h20 | Exécute `<répertoire DevI/O>\Data\remsrvlogs.ps1` avec la valeur 7 (jours) |
| `DevIO - Suppression automatique des logs protocoles` | Suppression automatique des logs protocoles | Tous les jours à 00h25 | Exécute `<répertoire DevI/O>\Data\remielogs.ps1` avec la valeur 7 (jours) |

Les tâches s'exécutent sous le compte SYSTEM. Pour changer l'heure ou la durée de conservation, modifiez la tâche dans le **Planificateur de tâches** de Windows.

## Installer un programme seul

Chaque programme du kit peut être lancé seul, par exemple pour ajouter une interface d'échanges à une installation existante. Il s'installe dans le répertoire de DevI/O déjà présent sur le poste.

## Étape suivante

[Activer la licence](ActivateLicence.md)
