# Création de votre projet 

## Dev I/O Studio

Exécutez **Dev I/O Studio** en **mode Administrateur** 🛡️ afin de garantir l’accès complet aux composants et répertoires nécessaires.

---

## Nouveau projet

1. Dans l’onglet **Général**, cliquez sur **Nouveau projet**.
2. Sélectionnez un emplacement et définissez le **nom du projet**.

!!! note
    Il est recommandé de créer votre projet dans :  
    `<repertoire d'installation>/Data/Bases` 📁

---

## Paramétrage du serveur

1. Effectuez un clic droit sur **Serveur**, puis sélectionnez **Propriétés...**.
2. Dans **Arguments additionnels**, laissez le champ vide ou ajoutez uniquement les paramètres nécessaires.  
   Liste des arguments disponibles :  
   [Variables internes](../Exploitation/Variables%20internes.md) 📄  
   ou via **Référence → Variable interne**.
3. Cliquez sur **Remplacer** pour définir la base comme **courante**.
4. Cliquez sur **Appliquer**. ✅

---

## Déclaration d’une Interface d’Échange (IE)

L’Interface d’Échange définit le **protocole de communication** utilisé entre Dev I/O Studio et l’équipement.

---

### Étape 1 : Créer une nouvelle Interface d’Échange

1. Dans l’arborescence, ouvrez **Interfaces d’échanges**.
2. Clic droit → **Nouvelle interface d’échange** ➕
3. Une fenêtre de configuration apparaît.

---

### Étape 2 : Définir le mnémonique

Dans le champ **Mnémonique**, saisissez un identifiant clair.

Convention recommandée :  
**IE_NomDeLInterface**

---

### Étape 3 : Sélectionner l’exécutable

1. Ouvrez la liste **Programme / Exécutable**.
2. Sélectionnez l’exécutable correspondant au protocole utilisé par vos équipements.
3. Liste disponible via : **Configuration → Interface d’échange**

---

### Étape 4 : Définir les arguments (optionnel)

Le champ **Arguments** est facultatif.

Pour consulter les paramètres possibles :  
**Référence → Variables internes → Interface**

👉 Si vous n’êtes pas sûr, laissez vide.

---

### Étape 5 : Paramétrer la communication

Conservez les valeurs par défaut :

- Temps d’attente : **5000 ms**
- Réessais : **3**
- Services empilés : **3**

Cochez :  
✔️ **Traces écran**

---

### Étape 6 : Options supplémentaires (optionnel)

Options possibles :

- Serveur OPC  
- Archives  
- Dernière valeur  

👉 À activer uniquement si nécessaire.

---

### Étape 7 : Valider

Cliquez sur **Appliquer**.

---

## Ajouter un équipement à l’IE

Un équipement représente l’appareil ou le module avec lequel l’IE communique.

---

### Étape 1 : Créer un équipement

1. Dans votre IE : clic droit → **Nouvel équipement**.
2. Une fenêtre s’ouvre.

---

### Étape 2 : Définir le mnémonique

Convention recommandée :  
**modele_TypeAppareil**

Ce premier équipement sert généralement de **modèle**.

---

### Étape 3 : Définir l’adresse

Dans le champ **Adresse**, saisir :

- le **même nom que le mnémonique**, ou  
- le **nom réel de l’appareil**

---

### Étape 4 : Paramétrage de l’équipement

Vous pouvez définir :

- des paramètres propres au type d’équipement,  
- un **utilisateur / mot de passe** si requis 🔐,  
- des valeurs personnalisées pour les temps d’attente et réessais.

---

### Étape 5 : Associer un canal (IC)

⚠️ L’Interface Canal doit être créée au préalable.

1. Dans **Canaux disponibles**, sélectionnez le canal souhaité.
2. Cliquez sur **→** pour l’associer.
3. Saisissez l’**adresse d’appel** (ex. IP + port).

---

### Étape 6 : Options supplémentaires (optionnel)

- Serveur OPC  
- Archives  
- Dernière valeur  

---

### Étape 7 : Valider

Cliquez sur **Appliquer**.

---

## Déclaration d’une Interface Canal (IC)

L’Interface Canal définit la **connexion physique** (TCP, série, socket, etc.).

---

### Étape 1 : Créer une Interface / Canal

1. Dans l’arborescence : **Interfaces / Canaux**.
2. Clic droit → **Nouvelle interface / canal** ➕
3. Une fenêtre s’ouvre.

---

### Étape 2 : Définir le mnémonique

Convention recommandée :  
**IC_NomDuCanal**

---

### Étape 3 : Sélectionner l’exécutable

1. Dans **Programme / Exécutable**, choisissez l’exécutable approprié.
2. Référence : **Configuration → Interfaces / Canaux**

---

### Étape 4 : Arguments (optionnel)

Laissez vide si vous ne connaissez pas les paramètres.

---

### Étape 5 : Options supplémentaires (optionnel)

- Serveur OPC  
- Archives  
- Dernière valeur  

---

### Étape 6 : Valider l’interface

Cliquez sur **Appliquer**.

---

### Étape 7 : Créer un canal

1. Clic droit → **Nouveau canal**
2. Convention recommandée :  
   **Canal_NomDuCanal**
3. Dans **Adresse**, saisissez le même nom que le mnémonique.
4. Ajoutez des arguments si nécessaire.
5. Cliquez sur **Appliquer**.

---

### Étape 8 : Associer le canal à l’IE

1. Dans **Interfaces d’échange disponibles**, sélectionnez l’IE souhaitée.
2. Cliquez sur **→** pour l’associer.
3. Renseignez l’adresse IP ou l’identifiant de l’équipement.
4. Activez les options souhaitées.

---

## Exemples

Pour importer une configuration XML, placez le fichier dans :

..\Data\Base<projet>_DB_BIN_XML\Update\Request

!!! warning
    ⚠️ **Ne jamais utiliser ces configurations en production.**  
    Une configuration incorrecte peut impacter un projet existant.