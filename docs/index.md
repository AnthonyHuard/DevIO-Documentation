---
module: Introduction
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne pour DevI/O 17.5
    version: '17.5'
---

# Documentation DevI/O 17.5

DevI/O est un frontal de communication multicanal, multiprotocole et multi-application. Il relie des équipements de toute nature (automates, régulateurs, compteurs, capteurs, objets connectés) à des applications (superviseurs, MES, bases de données, plateformes IoT), quels que soient leurs protocoles et leurs moyens de communication.

Il est utilisé pour l'acquisition et la concentration de données, l'interconnexion d'équipements et d'applications, le stockage et l'archivage des informations, la sécurisation des échanges et la gestion de parcs d'équipements : supervision, contrôle-commande, télécollecte, télégestion, télédiagnostic, télémaintenance.

Cette documentation décrit la version **17.5** de DevI/O.

## Ce que fait DevI/O

-   **Côté équipements**, il dialogue avec chaque équipement dans son protocole, au travers des interfaces d'échanges, sur la liaison adaptée (série, TCP/IP, modem…) fournie par les interfaces canal.
-   **Côté applications**, il met les données à disposition par des protocoles ouverts (OPC UA, MQTT…) au travers des interfaces applicatives, et les enregistre au travers des modules d'archives.
-   **Au centre**, le serveur DevI/O gère les connexions et les cycles de lecture, les historiques, les variables calculées, les alarmes, et surveille le bon fonctionnement des interfaces.

Les notions utilisées dans la documentation sont présentées dans [Notions clés](Commencer/notions-cles.md).

## Par où commencer

1.  Vérifiez les [prérequis](Installation/prerequis.md) du poste.
2.  [Installez](Installation/Installation.md) DevI/O et ses interfaces.
3.  [Activez la licence](Installation/ActivateLicence.md).
4.  [Créez votre projet](Commencer/creer-projet.md) avec DevI/O Studio.
5.  [Démarrez votre projet](Commencer/demarrer-projet.md).

## Organisation de la documentation

| Onglet | Contenu |
|---|---|
| Accueil | Cette présentation et la [liste des modules](disponibilite.md) livrés en 17.5. |
| Installation | Prérequis, installation, activation de la licence, mise à jour et désinstallation. |
| Commencer | Notions clés, création et démarrage d'un premier projet. |
| Configuration | Une page par interface et par module : rôle, déclaration dans DevI/O Studio, arguments et paramètres. |
| Utilisation | Autoconfiguration des équipements et pilotage du serveur. |
| Annexes | Références : variables internes, statuts, formats de données, commandes en ligne. |

## Développements spécifiques

DevI/O fournit un ensemble de services standard, mais reste ouvert aux développements. Lorsque ces services ne couvrent pas entièrement le besoin d'une application, que ce soit pour l'interface avec les équipements, l'interface avec les applications clientes ou les traitements des informations, Technilog peut enrichir le produit de fonctions spécifiques, qui bénéficient de son architecture commune.
