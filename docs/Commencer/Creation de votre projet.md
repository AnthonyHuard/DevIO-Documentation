# Création de votre projet

## Dev I/O Studio
Lancer **Dev I/O Studio** en mode administrateur 🛡️.  
Cette étape garantit un fonctionnement correct des services internes.

---

## Nouveau projet
Pour démarrer un projet :

1. Dans l’onglet **Général**, cliquer sur **Nouveau projet**.
2. Choisir un dossier de destination.
3. Donner un nom clair au projet.

!!! note
    Par convention, les projets sont généralement enregistrés dans :  
    `<repertoire d'installation>/Data/Bases` 📁

---

## Paramètre serveur
Le serveur constitue le cœur du projet. Il doit être configuré avant toute création d’interfaces.

1. Clic droit sur **Serveur** → **Propriétés…**
2. Dans **Arguments additionnels**, laisser vide ou ajouter uniquement les paramètres nécessaires.  
   Les paramètres disponibles sont décrits dans : [`Variables internes`](../Exploitation/Variables internes.md)  
   OU dans **Référence → Variable interne**.
3. Cliquer sur **Remplacer** pour définir la base comme base courante.
4. Cliquer sur **Appliquer**.

---

## Interface d’Échange (IE)
L’Interface d’Échange définit **le protocole de communication** utilisé pour dialoguer avec un équipement (ex : Modbus, TCP, protocoles constructeurs, etc.).  
Elle prépare la partie “logique” de la communication 🔧.

### Création de l’Interface d’Échange
1. Dans l’arborescence, ouvrir **Interfaces d’échanges**.
2. Clic droit → **Nouvelle interface d’échange**.
3. Renseigner le **mnémonique** de l’IE (nom court et explicite).
4. Choisir l’**exécutable** correspondant au protocole utilisé.  
   Liste disponible dans **Configuration → Interface d’échange**.
5. Ajouter des **arguments supplémentaires** si le protocole en requiert.  
   Les arguments disponibles sont répertoriés dans **Référence → Variables internes → Interface**.
6. Définir les paramètres de communication :
    - Temps d’attente : `5000 ms`
    - Réessais : `3`
    - Services empilés : `3`
7. Activer **Traces écran** pour faciliter le diagnostic.
8. (Optionnel) Activer :  
    - Serveur OPC  
    - Archives  
    - Dernière valeur
9. Cliquer sur **Appliquer**.

### Ajout d’un équipement (Device)
Chaque IE doit contenir au moins un équipement.

1. Clic droit sur l’IE → **Nouvel équipement**.
2. Saisir le **mnémonique** de l’équipement.
3. Dans **Adresse**, indiquer :
    - soit le même nom que le mnémonique,
    - soit le nom réel de l’appareil.
4. Ajouter les **paramètres spécifiques** au matériel (si requis).  
   Exemples : identifiant, mot de passe, options internes, modes.
5. Ajuster les délais de réponse si nécessaire.
6. Si un canal IC a déjà été configuré :  
    - sélectionner le canal dans la liste,  
    - cliquer sur **→** pour l’associer.
7. Cliquer sur **Appliquer** pour valider.

---

## Interface d’Application (IC)
L’Interface d’Application définit **le moyen de transport** utilisé pour communiquer avec l’équipement 🌐 (Socket, MQTT, radio…).

### Création de l’Interface canal
1. Dans **Interfaces / Canaux**, clic droit → **Nouvelle interface / canal**.
2. Définir un **mnémonique** clair.
3. Sélectionner l’**exécutable** correspondant au type de canal souhaité.  
   Les exécutables disponibles sont listés dans **Configuration → Interfaces / Canaux**.
4. Ajouter des **arguments** uniquement si nécessaires.
5. (Optionnel) Activer :
    - Serveur OPC  
    - Archives  
    - Dernière valeur
6. Cliquer sur **Appliquer**.

### Création d’un canal
Le canal assure la communication concrète via l’IC.

1. Clic droit sur l’IC → **Nouveau canal**.
2. Définir un **mnémonique** (nom du canal).
3. Dans **Adresse**, saisir le même nom que le mnémonique.
4. Ajouter des arguments si requis par le type de communication.
5. Cliquer sur **Appliquer**.

### Associer le canal à une Interface d’Échange
1. Dans **Interfaces d’échanges disponibles**, sélectionner l’IE à utiliser.
2. Cliquer sur **→** pour créer la liaison.
3. Indiquer l’adresse de communication (par ex. une adresse IP + port).
4. (Optionnel) Activer :
    - Serveur OPC  
    - Archives  
    - Dernière valeur
5. Cliquer sur **Appliquer**.

---

## Import de configuration
Pour importer un fichier XML de configuration, déposer le fichier dans :

```
..\Data\Base\<projet>_DB_BIN_XML\Update\Request
```

!!! warning
    Ne pas utiliser ces fichiers directement sur un environnement de production.  
    Une mauvaise configuration peut impacter le fonctionnement d’un projet existant.