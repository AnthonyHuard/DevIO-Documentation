---
module: Notions clés
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Création à partir du document « Mes premiers pas » de DevI/O 17.5
    version: '17.5'
---

# Notions clés

Cette page présente le vocabulaire utilisé dans toute la documentation : l'architecture de DevI/O, ses composants et ce que contient un projet.

## Architecture

DevI/O est un frontal de communication : il relie des équipements (automates, capteurs, objets connectés, régulateurs…) à des applications (superviseurs, bases de données, plateformes IoT…), quels que soient les protocoles et les moyens de communication de chacun.

Il est organisé en couches, pilotées par le serveur DevI/O :

| Couche | Rôle | Exemples |
|---|---|---|
| Interfaces canal | Transportent les octets sur un moyen de communication : connexion, déconnexion, émission, réception. | TCP/IP, liaison série, modem |
| Interfaces d'échanges (protocoles) | Dialoguent avec les équipements dans leur protocole : lecture, écriture, historiques, mise à l'heure. | Modbus, BACnet, Lacbus |
| Serveur DevI/O | Démarre et surveille les interfaces, gère les connexions, les cycles de lecture, les variables calculées, les alarmes. | — |
| Interfaces applicatives | Mettent les données à disposition des applications. | Serveur OPC UA, MQTT |
| Modules d'archives | Enregistrent les données dans des fichiers ou des bases de données. | ODBC, ADO |

Une même interface d'échanges peut utiliser plusieurs interfaces canal (par exemple une liaison série et TCP/IP), et les données d'un même équipement peuvent être servies à plusieurs applications.

## Composants

| Composant | Rôle |
|---|---|
| Serveur DevI/O | Cœur du produit. Il charge le projet courant au démarrage, lance les interfaces et assure les échanges. Il fonctionne en service Windows, ou sur le bureau pour la mise au point. |
| DevI/O Studio | Outil de création et de modification des projets. La configuration se fait hors ligne, serveur arrêté. |
| DevI/O Configuration XML | Outil d'ajout d'équipements pendant que le serveur fonctionne, par autodécouverte, import de fichier ou autoconfiguration. |
| Icône de notification DevI/O | Menu de la barre des tâches pour démarrer ou arrêter le serveur et lancer DevI/O Studio. |
| Activer la licence | Outil d'activation de la licence du poste. |

## Projet

Un **projet** contient la description de tout ce que le serveur doit gérer : interfaces, équipements, données, variables, alarmes, archives. Il est créé et modifié avec DevI/O Studio, qui l'enregistre sur le disque au fur et à mesure des modifications.

Plusieurs projets peuvent exister sur un même poste, mais le serveur n'en utilise qu'un : le **projet courant**, choisi dans DevI/O Studio. Le serveur charge le projet courant en mémoire à son démarrage.

## Entités d'un projet

| Entité | Description |
|---|---|
| Interface canal et canal | Une interface canal est déclarée une fois ; chaque canal en est une instance, avec son adresse et ses arguments. |
| Interface d'échanges | Le protocole utilisé pour dialoguer avec un type d'équipement. |
| Équipement | Un appareil interrogé. Il est rattaché à une interface d'échanges et joint par un ou plusieurs canaux. Il possède un statut de communication. |
| Bloc | Un regroupement de données lues ou écrites ensemble, adapté au protocole. |
| Donnée (entrée-sortie) | Une valeur de l'équipement. Chaque donnée a une valeur, un statut et un horodatage. |
| Historique | Une série de valeurs horodatées enregistrées par l'équipement et relevées par paquets. |
| Variable | Une valeur calculée par le serveur à partir d'autres données (mise à l'échelle, seuil, compteur, formule…). |

Les connexions peuvent être à l'initiative du serveur (**appels sortants**) ou de l'équipement (**appels entrants**). Les données peuvent être lues sur demande, cycliquement, ou envoyées spontanément par l'équipement.

## Modes de configuration

| Mode | Outil | Serveur |
|---|---|---|
| Saisie manuelle | DevI/O Studio | Arrêté |
| Import d'un fichier de configuration d'équipement | DevI/O Configuration XML | En fonctionnement |
| Autodécouverte puis autoconfiguration d'un équipement | DevI/O Configuration XML | En fonctionnement |

L'autodécouverte n'est possible qu'avec les interfaces d'échanges qui la proposent : voir la page de chaque interface.

## Étape suivante

[Créer votre projet](creer-projet.md)
