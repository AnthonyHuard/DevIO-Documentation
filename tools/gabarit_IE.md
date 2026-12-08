---
module: <Nom>
version: '2.0'
executable: DevIOIE<Nom>.exe
kit: setup_DevIOIE<Nom>
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options vérifiées sur DevI/O 17.5
    version: '2.0'
---

# DevIOIE<Nom>

<!--
Gabarit des fiches d'interfaces d'échanges (squelette des pages de la branche main).
Règles :
- Documentation utilisateur : aucune référence au code source (fichier, ligne, fonction, variable interne).
  Tout ce qui est écrit doit pourtant être vérifié dans le code de la branche ; la preuve est consignée
  dans tools/ie/<exécutable>.yml (champ source), jamais dans la fiche.
- Pas de capture d'écran.
- Les titres « #### » listés ci-dessous sont générés par tools/ie_params.py --update : ne pas modifier
  leur contenu à la main. Un titre généré dont la section est vide peut être supprimé ; s'il manque
  alors que le code définit des options de ce niveau, --check échoue.
- Les sections ## et ### numérotées sont toujours présentes, dans cet ordre ; « Sans objet. » si vide.
- Remarques : paragraphe commençant par **Remarque** : ou **Attention** : (converti en encadré).
- Listes indentées de 4 espaces ; graphie « DevI/O » ; pas de !!!, ===, ???, {: }.
- Supprimer ce commentaire dans la fiche.
-->

## Introduction

<Rôle de l'interface, protocole, équipements concernés.>

Cette interface permet :

-   <fonction 1> ;
-   <fonction 2>.

**Compatibilité et fonctions supportées :**

| Fonction | Support |
|---|:---:|
| <fonction> | x |

**Prérequis :**

-   <logiciels, bibliothèques livrées par le kit, ports réseau, licences>.

### Principe de fonctionnement

<Connexion, lecture, écriture, historiques, alarmes, appels entrants.>

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Déclaration de l'interface d'échanges (`IE_<NOM>`)

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIE<Nom>.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIE<Nom>.exe`.
-   <propriétés réellement utilisées par l'interface>

#### Arguments de l'interface d'échanges

Sans objet.

### 2. Déclaration du modèle d'équipement

**Propriétés de l'équipement :**

-   **Adresse** : <format de l'adresse>.

#### Arguments de l'équipement

Sans objet.

#### Mots-clés de l'adresse de l'équipement

Sans objet.

### 3. Blocs et données

<Format des adresses de blocs et de données, types.>

#### Arguments des blocs

Sans objet.

#### Mots-clés de l'adresse des blocs

Sans objet.

#### Paramètres des données

Sans objet.

#### Mots-clés de l'adresse des données

Sans objet.

### 4. Historiques et alarmes

#### Paramètres des historiques

Sans objet.

### 5. Autodécouverte et fichier d'import XML

#### Arguments d'autodécouverte

Sans objet.

## Détails techniques

<Sous-sections ### propres à l'interface : modes, adressage, sécurité, redondance…>

## FAQ et dépannage

### Problèmes courants

<Uniquement des situations dont le comportement est établi : message ou état produit, cause, correction.>

### Diagnostic

<Traces (-LOG…), statuts et variables internes renseignés par l'interface.>

## Annexes et références utiles

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Variables internes](../../Exploitation/Variables%20internes.md)
