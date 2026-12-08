---
module: Créer votre projet
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; libellés vérifiés sur DevI/O Studio 17.5
    version: '17.5'
---

# Créer votre projet

Cette page explique comment créer un projet avec DevI/O Studio, le définir comme projet courant du serveur et régler les paramètres de démarrage du serveur. Les notions utilisées sont présentées dans [Notions clés](notions-cles.md).

## Lancer DevI/O Studio

Lancez DevI/O Studio depuis le groupe `DevIO` du menu Démarrer, depuis l'icône du Bureau si elle a été créée, ou depuis l'icône de notification (**Lancer DevI/O Studio**).

Lancez-le **en tant qu'administrateur** : la définition du projet courant et des arguments du serveur est enregistrée pour tout l'ordinateur et nécessite ces droits.

## Créer ou ouvrir un projet

**Créer un projet**

1.  Dans l'onglet **Général**, groupe **Projet**, cliquez sur **Nouveau projet**.
2.  Choisissez le dossier et saisissez le nom du projet.
3.  Validez. DevI/O Studio crée un sous-dossier portant le nom du projet, qui contient le fichier de projet `<nom>.pro`, puis ouvre le projet.

**Remarque** : le dossier `Data\Bases` du répertoire de DevI/O, créé à l'installation, est prévu pour accueillir les projets.

**Ouvrir un projet existant**

Dans l'onglet **Général**, groupe **Projet**, cliquez sur **Ouvrir projet** et sélectionnez le fichier `.pro` du projet.

## Définir le projet courant

Le serveur DevI/O utilise le projet enregistré comme **base actuelle**.

1.  Dans l'explorateur de projet, faites un clic droit sur **Serveur**, puis cliquez sur **Propriétés...**.
2.  Dans la fenêtre **Serveur**, le groupe **Base de registres** affiche la **Base actuelle**.
3.  Cliquez sur **Remplacer** pour que le projet ouvert devienne la base actuelle. Le changement est enregistré immédiatement.

Si DevI/O Studio n'a pas les droits nécessaires, le message « Impossible d'inscrire le projet actuel dans la base de registres » s'affiche : relancez DevI/O Studio en tant qu'administrateur.

## Régler les paramètres du serveur

La fenêtre **Serveur** regroupe les paramètres de démarrage du serveur :

| Zone | Contenu | Enregistrement |
|---|---|---|
| **Paramètres** et **Paramètres avancés** | Options du serveur classées par rubrique : Serveur, Fonctionnement, OPC, Surveillance, Auto Configuration XML, Archives, Redondance… | Dans le projet, au clic sur **Appliquer** |
| **Arguments additionnels** | Options saisies directement, sous forme d'arguments (`-OPTION valeur`) | Dans le projet, au clic sur **Appliquer** |
| **Base de registres**, champ **Arguments** | Arguments communs à tous les projets du poste | Sur le poste, au clic sur **Enregistrer** |

Au démarrage, le serveur prend en compte les arguments enregistrés sur le poste puis ceux du projet courant.

**Remarque** : une option reconnue par DevI/O Studio et saisie dans **Arguments additionnels** est replacée dans sa rubrique à la prochaine ouverture de la fenêtre.

### Configuration de départ conseillée

La configuration suivante convient à un premier projet. Elle correspond aux arguments `-LOG -NO_POLLING -CNXINEQ -CNXOUTEQ -OPCSH -UASM -WD 0 5 -NO_TZ`.

| Rubrique | Paramètre | Valeur | Effet |
|---|---|---|---|
| Serveur | Traces serveur | Coché | Génère des fichiers de traces du serveur. |
| Fonctionnement | Périodicités | Inhibées et pilotées par l'équipement | Les périodicités de lecture sont pilotées par l'équipement. |
| Fonctionnement | Réponse appel entrant (équipements) | Coché | Acquiert et acquitte automatiquement les alarmes sur appel entrant, pour les équipements ayant l'option `-IAA`. |
| Fonctionnement | Synchronise les équipements | Coché | Lance automatiquement un service sur connexion sortante, pour les équipements ayant l'option `-OSET` ou `-OSEC`. |
| OPC | Noms courts OPC | Coché | Utilise des noms courts dans OPC. |
| OPC | Serveur UA | Coché | Utilise le serveur OPC UA par défaut. |
| Surveillance | Interfaces relances | 0 | Nombre maximum de relances d'une interface arrêtée anormalement ; 0 pour un nombre illimité. |
| Surveillance | Interfaces délai | 5 | Temps de bon fonctionnement des interfaces. |
| Auto Configuration XML | Sans programme horaires | Coché | Désactive la lecture des programmes horaires lors de l'autoconfiguration d'un équipement. |

Les options `-IAA`, `-OSET` et `-OSEC` des équipements sont décrites dans [Paramètres communs](../Configuration/IE/parametres-communs.md).

Cliquez sur **Appliquer** pour enregistrer les paramètres dans le projet.

## Compléter le projet

Déclarez ensuite les interfaces et les équipements de votre installation. La page de chaque interface décrit sa déclaration et ses arguments :

-   [Interfaces d'échanges](../Configuration/IE/liste%20des%20protocoles.md) ;
-   [Interface canal TCP/IP](../Configuration/IC/DEVIOICSocket.md).

**Attention** : le serveur DevI/O ne démarre pas tant que le projet courant est ouvert en lecture-écriture dans DevI/O Studio. Fermez le projet (**Fermer projet**) ou passez-le en **Lecture seule** avant de démarrer le serveur.

## Étape suivante

[Démarrer votre projet](demarrer-projet.md)
