<!--# [NOM_INTERFACE]

## Introduction

L'interface **[NOM_INTERFACE]** permet l'intégration d'équipements [TYPE_EQUIPEMENT] dans l'environnement DevIO. Elle gère la communication avec [PROTOCOLE/TECHNOLOGIE], la collecte des données, la supervision et le pilotage des équipements connectés.

**Cas d'usage typiques** :
- [Cas d'usage 1]
- [Cas d'usage 2]
- [Cas d'usage 3]

---

## Compatibilité et prérequis

- **Versions supportées** : DevIO v[VERSION] et supérieures
- **Environnements** : Windows (toutes versions compatibles DevIO)
- **Dépendances** : [Dépendances spécifiques]
- **Matériel requis** : [Matériel/drivers nécessaires]

---

## Fonctionnalités supportées

- **[Fonctionnalité 1]** : Description détaillée
- **[Fonctionnalité 2]** : Description détaillée
- **[Fonctionnalité 3]** : Description détaillée
- **Options avancées** : [Options spécifiques]

---

## Configuration de l'interface

### Déclaration de l'interface d'échange

1. Ouvrir votre projet dans **DevIO Studio**
2. Réaliser l'**import base binaire** si nécessaire
3. Basculer le projet en **lecture/écriture**
4. Clic-droit sur **Interfaces d'échanges** > **Nouvelle Interface d'échange**

!!! warning "Assurez-vous que le service DevIO soit arrêté."

### Paramètres de configuration

| Option           | Description                                      | Valeur par défaut / Exemple    |
|------------------|--------------------------------------------------|---------------------------------|
| `-SERVER`        | Nom du serveur DevIO                             | Obligatoire                     |
| `-NAME`          | Nom de l'interface d'échange                     | Obligatoire                     |
| `-LOG`           | Active la journalisation                         | (flag)                          |
| [Autres options] | [Description]                                    | [Valeur]                        |

### Propriétés de l'interface

- **Mnémonique** : Nom logique de l'interface (ex : [EXEMPLE_MNEMO])
- **Description** : Texte libre
- **Exécutable** : [NOM_EXECUTABLE].exe
- **Nb max de services empilés** : 3 (par défaut)
- **Attente réponse par défaut** : 5000 ms
- **Réessais** : 3
- **Trace (Écran)** : Option de debug

---

## Configuration du modèle d'équipement

### Déclaration d'un équipement

1. Clic-droit sur l'interface d'échange créée
2. Sélectionner **Nouvel équipement**
3. Renseigner les propriétés de l'équipement

### Propriétés de l'équipement

- **Mnémonique** : Nom logique de l'équipement
- **Description** : Texte libre
- **Adresse** : [Format d'adresse spécifique]
- **Mot de passe** : [Si applicable]
- **Réessais** : 5 (par défaut)
- **Attente réponse** : 5000 ms

### Arguments spécifiques

| Argument         | Description                                      | Valeur                          |
|------------------|--------------------------------------------------|---------------------------------|
| [ARG1]           | [Description]                                    | [Valeur/Format]                 |
| [ARG2]           | [Description]                                    | [Valeur/Format]                 |

### Canaux associés

Associer un ou plusieurs canaux disponibles. Voir [Interface canal](../IC/) pour la configuration des canaux de communication.

---

## Utilisation et supervision

### Mise en service

1. **Vérifier** la configuration de l'interface et des équipements
2. **Démarrer** le service DevIO
3. **Contrôler** les statuts dans DevIO Studio
4. **Tester** la communication avec les équipements

### Supervision

- **Statuts** : Vérification des états de communication
- **Données** : Visualisation des valeurs remontées
- **Alarmes** : Configuration des seuils et alertes
- **Historiques** : Consultation des données archivées

### Commandes

- **Lecture** : Interrogation des équipements
- **Écriture** : Envoi de commandes/consignes
- **Configuration** : Paramétrage à distance

---

## FAQ et dépannage

### Problèmes courants

**Q : L'interface ne démarre pas**
A : Vérifier que :
- Le service DevIO est arrêté lors de la configuration
- L'exécutable est présent dans le répertoire DevIO
- Les paramètres obligatoires sont renseignés

**Q : Pas de communication avec l'équipement**
A : Contrôler :
- L'adresse de l'équipement
- La configuration du canal de communication
- Les paramètres réseau/série selon le protocole

**Q : Données incohérentes**
A : Vérifier :
- Le mapping des variables
- Les unités et facteurs d'échelle
- La configuration des blocs de données

### Messages d'erreur

- **DEVIO_NOT_FOUND** : Interface non trouvée ou non démarrée
- **DEVIO_ERROR_LOAD** : Erreur de chargement de l'exécutable
- **DEVIO_TIMEOUT** : Timeout de communication avec l'équipement

---

## Annexes et références utiles

### Documentation technique

- [Guide de configuration des interfaces](../)
- [Variables internes DevIO](../../Exploitation/Variables%20internes.md)
- [Gestion des canaux](../IC/)

### Liens externes

- [Documentation constructeur] (si applicable)
- [Spécifications du protocole] (si applicable)

### Support

- Documentation DevIO générale
- Support technique Technilog
- Communauté utilisateurs DevIO

---

## Voir aussi

- [Autres interfaces d'échanges](../)
- [Configuration des canaux](../IC/)
- [Outils d'administration DevIO](../../about.md) -->