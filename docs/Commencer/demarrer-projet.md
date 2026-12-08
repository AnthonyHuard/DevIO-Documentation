---
module: Démarrer votre projet
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; libellés et comportements vérifiés sur DevI/O 17.5
    version: '17.5'
---

# Démarrer votre projet

Le serveur DevI/O se démarre de deux façons :

| Mode | Usage | Licence nécessaire |
|---|---|---|
| **Service** | Exploitation : le serveur fonctionne en arrière-plan et démarre avec l'ordinateur. | Licence activée (état `OK`) |
| **Bureau** | Mise au point, essais, formation : le serveur s'exécute dans une fenêtre de console. | Licence activée, ou mode démonstration |

## Avant de démarrer

-   La licence est activée : voir [Activer la licence](../Installation/ActivateLicence.md).
-   Un projet courant est défini : voir [Créer votre projet](creer-projet.md).
-   Le projet courant n'est pas ouvert en lecture-écriture dans DevI/O Studio : fermez-le ou passez-le en **Lecture seule**.

## Icône de notification DevI/O

L'icône de notification DevI/O, dans la zone de notification de la barre des tâches, donne accès au démarrage et à l'arrêt du serveur. Elle est lancée à la fin de l'installation de DevI/O Studio, puis à chaque ouverture de session si la tâche de démarrage automatique a été cochée. Sinon, lancez-la depuis le groupe `DevIO` du menu Démarrer.

Faites un clic droit sur l'icône pour ouvrir son menu :

| Entrée du menu | Effet |
|---|---|
| Chemin de la base actuelle | Rappelle le projet courant. Affiche « Pas de base DevI/O configurée » si aucun projet courant n'est défini. |
| Démarrer le service DevI/O | Démarre le service `Service DevIO`. |
| Arrêter le service DevI/O | Arrête le service. |
| Lancer DevI/O sur le bureau | Démarre le serveur dans une fenêtre de console, dans le mode d'affichage choisi (voir ci-dessous). |
| Arrêter DevI/O sur le bureau | Arrête le serveur lancé sur le bureau. |
| Lancer DevI/O Studio | Ouvre DevI/O Studio. |
| À propos... | Affiche la version de DevI/O. |
| Quitter | Ferme l'icône de notification. |

## Démarrer en service

Choisissez **Démarrer le service DevI/O** dans le menu de l'icône de notification.

Le service `Service DevIO` est en démarrage automatique : il démarre avec Windows à chaque redémarrage de l'ordinateur, sans ouverture de session. Il peut aussi être piloté depuis la console **Services** de Windows.

**Attention** : sans licence activée, le serveur s'arrête aussitôt lancé en service. Son journal contient alors le message « DEMO mode incompatible with service mode. Stopping ».

## Démarrer sur le bureau

Choisissez **Lancer DevI/O sur le bureau**, puis un mode d'affichage :

| Mode d'affichage | Messages affichés dans la fenêtre |
|---|---|
| Mode d'affichage détaillé | Messages d'état avec leurs détails. |
| Mode d'affichage normale | Messages d'état. |
| Mode d'affichage silencieux | Aucun message. |

Le serveur s'exécute dans une fenêtre intitulée « Serveur DevI/O - Mode Console ». Pour l'arrêter, choisissez **Arrêter DevI/O sur le bureau**.

**Remarque** : en mode démonstration, le serveur lancé sur le bureau s'arrête de lui-même à la fin de la durée de démonstration affichée par l'outil d'activation de licence.

**Remarque** : avant de lancer le serveur sur le bureau, l'icône de notification vérifie sa signature numérique. Si elle est incorrecte, le message « La signature numérique de DevI/O est incorrecte. » s'affiche et le serveur n'est pas lancé.

## En cas de problème

| Message | Cause | Que faire |
|---|---|---|
| Pas de base DevI/O configurée (menu de l'icône) | Aucun projet courant n'est défini. | Définissez le projet courant dans DevI/O Studio (bouton **Remplacer**). |
| `DevIO Already started or Project opened in Read/Write mode in DevIO Studio` (fenêtre de console) | Le serveur est déjà démarré sur ce projet (en service ou sur le bureau), ou le projet est ouvert en lecture-écriture dans DevI/O Studio. | Arrêtez l'autre serveur, ou fermez le projet dans DevI/O Studio. |
| Impossible de lancer le service DevI/O | Windows a refusé de démarrer le service. | Vérifiez que le compte a les droits d'administration. |
| Impossible d'arrêter le service DevI/O | Windows a refusé d'arrêter le service. | Vérifiez que le compte a les droits d'administration. |
| Impossible de démarrer DevI/O en mode console | Le programme du serveur n'a pas pu être lancé. | Le message indique la cause donnée par Windows. |
| DEMO mode incompatible with service mode. Stopping (journal du serveur) | Le serveur a été lancé en service sans licence activée. | Activez la licence, ou lancez le serveur sur le bureau. |
