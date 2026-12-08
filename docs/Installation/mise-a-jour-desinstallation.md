---
module: Mise à jour et désinstallation
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Création ; vérification sur les kits DevI/O 17.5
    version: '17.5'
---

# Mise à jour et désinstallation

## Mettre à jour DevI/O

Une mise à jour se fait avec les programmes d'installation de la nouvelle version, de la même façon qu'une [installation](Installation.md).

**Avant la mise à jour**

-   Sauvegardez vos projets (dossier `Data\Bases` ou emplacement que vous avez choisi).
-   Arrêtez DevI/O s'il est lancé sur le bureau, et fermez DevI/O Studio.

**Pendant la mise à jour**

-   Le répertoire proposé est celui de l'installation existante : conservez-le.
-   Le service `Service DevIO` est arrêté automatiquement avant le remplacement des programmes.

**Ce qui est conservé**

| Élément | Comportement |
|---|---|
| Projets | Non modifiés : l'installation n'écrit pas dans les dossiers de projets. |
| Arguments du serveur et projet courant | Conservés. |
| Licence | Non modifiée. |

**Après la mise à jour**

Le service redémarre au redémarrage de l'ordinateur demandé en fin d'installation. Sans redémarrage, démarrez-le depuis l'icône de notification (voir [Démarrer votre projet](../Commencer/Demarrer%20votre%20projet.md)).

## Désinstaller DevI/O

Désinstallez DevI/O depuis **Paramètres**, **Applications** de Windows, ou depuis le raccourci de désinstallation du groupe `DevIO` du menu Démarrer.

**Ce que la désinstallation retire**

-   Le service `Service DevIO`, qui est d'abord arrêté.
-   Le dossier `Bin` de DevI/O du chemin système, si la tâche correspondante avait été cochée.
-   Les programmes installés par `setup_DevIO.exe` et par les programmes d'interfaces d'échanges, d'interfaces applicatives et de DevI/O Configuration XML, qui n'ont pas d'entrée de désinstallation propre.

**Ce qu'elle ne retire pas**

| Élément | Que faire |
|---|---|
| Projets et fichiers créés après l'installation (projets, journaux) | Supprimez-les manuellement si nécessaire. |
| Tâches planifiées de purge des journaux | Supprimez `DevIO - Suppression automatique des logs serveur` et `DevIO - Suppression automatique des logs protocoles` dans le **Planificateur de tâches**. |
| Licence | Elle reste enregistrée sur le poste et sera retrouvée par une réinstallation. |
| Arguments du serveur et projet courant | Ils restent enregistrés et seront repris par une réinstallation. |

**Programmes ayant leur propre désinstallation**

DevI/O Studio, ainsi que les outils `DevI/O Studio Tools`, `DevI/O Password Encryption` et `DevI/O PATH_BASE Selector`, ont leur propre entrée dans la liste des applications : désinstallez-les séparément. La désinstallation de DevI/O Studio ferme l'icône de notification et supprime son démarrage automatique.
