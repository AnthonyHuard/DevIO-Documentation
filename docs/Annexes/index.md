---
module: Présentation des annexes
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Création
    version: '17.5'
---

# Présentation des annexes

Les annexes rassemblent les informations de référence communes à plusieurs pages de la documentation. Les pages de configuration des interfaces y renvoient.

| Annexe | Contenu | Utile pour |
|---|---|---|
| [Variables internes](variables-internes.md) | Variables créées automatiquement par le serveur DevI/O pour piloter et surveiller les équipements, les canaux et les interfaces. | Superviser l'état des communications ou commander une connexion depuis une application cliente. |
| [Statuts](statuts.md) | Codes de statut renvoyés par DevI/O, avec leur signification. | Interpréter le statut d'une donnée, d'un équipement ou un message de journal. |
| [Formats de données](formats-donnees.md) | Types de données gérés par DevI/O et leurs codes. | Choisir le format d'une donnée, lire un fichier d'autodécouverte ou d'import. |
| [Données IoT](IoT/index.md) | Données créées pour chaque modèle de capteur IoT pris en charge, classées par fabricant. | Connaître les données disponibles après l'autodécouverte d'un capteur. |
| [Format d'import générique](format-import-generique.md) | Structure du fichier texte à colonnes décrivant les données d'un équipement. | Importer un équipement avec DevI/O Configuration XML (Focas, EDU, Qowisio, Paris Habitat, S7). |
| [Format d'import Kepware](format-import-kepware.md) | Structure des fichiers d'export Kepware acceptés à l'import, pour les automates S7 et les commandes numériques Focas. | Reprendre une configuration Kepware avec DevI/O Configuration XML. |
| [Fichier d'options de DevI/O Studio](fichier-options-studio.md) | Format du fichier qui décrit les options (arguments) proposées par DevI/O Studio pour le serveur, les interfaces, les équipements, les blocs et les données. | Comprendre ou adapter les options affichées dans DevI/O Studio. |

Les commandes texte acceptées par le serveur sont décrites dans l'onglet Utilisation : [Commandes en ligne](../Exploitation/commandes-en-ligne.md).
