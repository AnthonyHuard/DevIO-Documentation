---
module: <Nom court, ex. Modbus>
version: '<version du document, ex. 2.0>'
executable: <exécutable, ex. DevIOIEModbus.exe>
kit: <kit Inno Setup, ex. setup_DevIOIEModbus>
famille: <à valider>
revisions:
  - date: <AAAA-MM>
    auteur: TECHNILOG
    modification: <modification>
    version: '<version>'
---

# Documentation DevIO — Interface d'échanges <Nom>

*Interface d'échanges <Nom> — DevI/O 17.5.*

<!--
GABARIT COMMUN DES FICHES IE — règles (ce commentaire est à supprimer dans la fiche) :
- Dialecte commun DocGen / MkDocs : listes indentées de 4 espaces ; pas de !!!, ===, {: }, SVG, image distante ;
  balises <param> hors code entre backticks ; images ![](<Images/...png>){width=NNNpx} ;
  remarques en paragraphes « **Remarque** : ... » ou « **Attention** : ... ».
- Tous les chapitres 1 à 9 sont présents et numérotés ainsi ; un chapitre sans objet contient « Sans objet. ».
- Les titres #### des tableaux d'arguments sont remplis par tools/ie_params.py (--update) : ne pas les modifier
  à la main. Les descriptions et niveaux complétés à la main vont dans tools/ie/<exécutable>.yml.
- Rien n'est déduit : chaque comportement décrit est vérifiable dans le code DevI/O 17.5.
  Ce qui ne peut pas l'être est marqué [à confirmer].
-->

## 1. Présentation

<Rôle de l'interface, protocole, matériels concernés, limites connues.>

## 2. Prérequis

<Dépendances livrées par le kit (DLL), logiciels tiers, ports réseau, licences.>

## 3. Principe de fonctionnement

<Services pris en charge : connexion, lecture, écriture, historiques, alarmes, appels entrants, autodécouverte.>

## 4. Configuration dans DevI/O Studio

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, `-SINGLEWRITE`, etc.)
sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 4.1 Interface d'échanges

<Propriétés de l'interface : exécutable, canal associé, etc.>

#### Arguments de l'interface d'échanges

Sans objet.

### 4.2 Équipements

<Format de l'adresse de l'équipement (d'après le code).>

#### Arguments de l'équipement

Sans objet.

#### Mots-clés de l'adresse de l'équipement

Sans objet.

### 4.3 Blocs

#### Arguments des blocs

Sans objet.

#### Mots-clés de l'adresse des blocs

Sans objet.

### 4.4 Données

<Format de l'adresse des données (d'après le code).>

#### Paramètres des données

Sans objet.

#### Mots-clés de l'adresse des données

Sans objet.

### 4.5 Historiques et alarmes

#### Paramètres des historiques

Sans objet.

### 4.6 Arguments à classer

#### Arguments dont le niveau n'est pas établi par le code

Sans objet.

## 5. Autodécouverte et autoconfiguration

#### Arguments d'autodécouverte

Sans objet.

## 6. Statistiques et variables internes

## 7. Diagnostic

<Traces (-LOG, -VERBOSE…), messages d'erreur réellement émis par le code.>

## 8. Exemples

## 9. Annexes
