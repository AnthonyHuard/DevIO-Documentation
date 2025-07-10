# DEVIOIETRSII

L’interface supporte les familles d’équipements DOMINO (ACS), CLIP, EASY, REDY et FORCE

>  **Note importante** :  
> Pour **DevIO**, un équipement **REDY** est considéré comme un équipement **EASY**.


## Échanges ASCII

Le protocole repose sur des échanges de **messages ASCII** entre le **maître** et les **esclaves**.  
Les messages utilisent les caractères de contrôle suivants :

 Caractères de contrôle

| Mnémonique | Code hexadécimal | Description         | Rôle                  |
|------------|------------------|---------------------|------------------------|
| ESPACE     | 20               | Espace              | Séparateur de champ   |
| HT         | 09               | Tabulation          | Séparateur de champ   |
| ETX        | 03               | Fin de texte        | Caractère de fin      |
| CR         | 0D               | Retour chariot      | Caractère de fin      |
| CR LF      | 0A               | Saut de ligne       | Caractère de fin      |

Format général d'une requête

Le format général d’une requête est le suivant  
*(les caractères `<` et `>` sont là pour la lisibilité et ne font pas partie du message)* :

``<Nom_requête><ESPACE ou HT><DONNEES><ESPACE ou CHECKSUM><CR ou CR LF ou ETX>``

 Utilisation du **Checksum**

L’utilisation du **checksum** n’est **pas obligatoire** au fonctionnement du protocole TRSII, mais il permet de **fiabiliser les communications**.

 Calcul du checksum :

1. Somme des valeurs ASCII de tous les caractères de la requête  
   *(hors CR ou ETX de fin de message)*  
2. Calcul du **modulo 64** de cette somme (reste de la division entière)
3. Calcul du **complément à 64** du modulo
4. Ajout de **64** au complément final

!!! warning
     Si la requête comporte un checksum, **le séparateur de champ doit obligatoirement être le caractère HT**.


Niveaux d'accès

Chaque requête est régie par un **niveau d’accès** compris entre **0 et 4** :

- **Niveau 0 à 3** : Accès partiel selon la requête
- **Niveau 4** : Permet l’exécution de **toutes les requêtes**

## Requêtes TRSII supportées par DevI/O

DevI/O supporte les requêtes **TRSII** suivantes selon les protocoles **EASY**, **CLIP** et **FORCE** :

 Tableau des requêtes

| Fonction                                              | Code EASY/REDY | Code CLIP | Code FORCE |
|-------------------------------------------------------|-----------|-----------|-------------|
| Lecture du niveau d’accès                             | ACCES     | ACCES     | ACCES       |
| Lecture de l’identité de l’équipement                 | IDENT?    | IDENT?    | IDENT?      |
| Demande de la référence de la version logicielle      | —         | REF ?     | REF ?       |
| Lecture du plus ancien événement non acquitté         | EVEN?     | EVEN?     | EVEN?       |
| Acquittement du plus ancien événement non acquitté    | EVEN !    | EVEN !    | EVEN !      |
| Demande des événements                                | J ?       | J ?       | J ?         |
| Lecture de l’état d’une ressource                     | ETAT?     | ETAT?     | ETAT?       |
| Écriture de l’état d’une ressource                    | ETAT!     | ETAT!     | ETAT!       |
| Écriture de l’activité de la ressource horaire        | ETAT!     | ETAT!     | ETAT!       |
| Lecture de la date                                    | DATE ?    | DATE ?    | DATE ?      |
| Écriture de la date                                   | DATE !    | DATE !    | DATE !      |
| Lecture de l’heure                                    | TIME ?    | TIME ?    | TIME ?      |
| Écriture de l’heure                                   | TIME !    | TIME !    | TIME !      |
| Lecture des paramètres d’une ressource                | RESS?     | RESS?     | RESS?       |
| Demande l’état d’une trace (Autodécouverte)           | TP ?      | TP ?      | TRACE ?     |
| Demande l’état d’une trace (Historique)               | T ?       | T ?       | TRACE ?     |
| Demande planning horaire d’une boucle                 | —         | PB ?      | PB ?        |
| Écriture planning horaire d’une boucle                | —         | PB !      | PB !        |
| Demande planning horaire d’une exception              | —         | PE ?      | PE ?        |
| Écriture planning horaire d’une exception             | —         | PE !      | PE !        |
| Demande la liste des ressources d’un planning         | —         | PA ?      | PA ?        |
| Écriture des ressources d’un planning annuel          | —         | PA !      | PA !        |
| Demande la liste des plannings                        | eRESSL ?  | —         | —           |
| Demande la liste des labels des plannings             | eRESS?    | —         | —           |
| Écriture du planning quotidien / hebdomadaire         | eRESS !   | —         | —           |


## Configuration de l’interface DEVIOIETRSII

??? question "Comment déclarer l'interface d'échange ?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**
    2.  Réalisez l'**import base binaire** si nécessaire
    3.  Basculer le projet en **lecture/écriture**
    4.  Cliquez-droit sur **Interfaces d'échanges** et sélectionnez **Nouvelle interface d'échange**

    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."

Les paramètres suivants décrivent les champs à remplir pour la configuration de l’interface d’échanges **DEVIOIETRSII**.

![DEVIOIETRSII_](./IE_TRSII.png)


???- info "Propriétés"

    - **Mnémonique**  
      Chaîne alphanumérique libre, associée au nom logique de l’interface d’échanges.  
      *Exemple :* `IE_TRSII`

    - **Description**  
        Texte libre.


    - **Exécutable **  
      `DevIOIETRSII.exe`

        - **Nb max de services empilés**  
        `3` *(par défaut)*

        - **Attente réponse par défaut**  
        `5000` 
         Temps d’attente d’une **réponse d’un équipement**.

        - **Réessais**  
        `3`  
         Nombre de **réessais après une erreur ou une absence de réponse**, avant de déclencher une erreur sur l’équipement.

        - **Trace (Écran)**  
         Option utile pour la **mise au point** – affiche les traces du protocole en direct.


???- abstract "Arguments"

    La lise des arguments est décrite ci-dessous, vous pouvez déclarer chaque paramètre directement par leur accronyme ou utiliser le formulaire accesible par le bouton [...]

    - `-LOG`  
     Active le **suivi du fonctionnement du protocole** 

    - `-IHDC`  
     Indique que les demandes **d’autodécouverte** génèrent des **items séparés** pour les **données temps réel** et **historiques**



## Configuration de équipement TRSII

???- question "Comment déclarer un modèle d'équipement ?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**
    2.  Réalisez l'**import base binaire** si nécessaire
    3.  Basculer le projet en **lecture/écriture**
    4.  Cliquez-droit sur **Interfaces d'échanges** [**DEVIOIETRSII**](#declaration-de-linterface-dechange) préalablement déclaré et sélectionnez **Nouvel equipement**

    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."

![DEVIOIETRSII_](./Equipement_TRSII.png)

???- info "Propriétés"

    - **Mnémonique**  
        Chaîne alphanumérique libre, associée au nom logique de l’équipement.

    - **Description**  
        Texte libre.

    - **Adresse**  
        Identité de l’équipement .

    - **Mot de passe **  
        Mot de passe à envoyer à l’équipement. 

    - **Réessais**  
        `5` 

    - **Attente réponse par défaut**  
        `5000`   
        Temps de réponse (en millisecondes) attendu de l’équipement **après une requête**.

???- abstract "Arguments"
    La lise des arguments est décrite ci-dessous, vous pouvez déclarer chaque paramètre directement par leur accronyme ou utiliser le formulaire accesible par le bouton [...]
    

    - `–TEQUI <type équipement>`  
            Représente le type d’équipement.  
            *Valeurs possibles* : `DOMINNO`, `CLIP`, `EASY`, `REDY` , `FORCE`

    - `–CHECKSUM`  
            Indique si la requête comporte un **checksum**.  
            Si le checksum est présent, le caractère séparateur est obligatoirement la **tabulation** (`0x09`).

    - `–FINTRAME <caractère fin trame>`  
            Définit le **caractère de fin de trame** à envoyer.  
            *Valeurs possibles* : `CR`, `ETX`

    - `–SEPAR <caractère séparateur>`  
            Définit le **caractère séparateur des champs** de la trame.  
            *Valeur par défaut* : `ESP` (`0x20`)  
            Si ce n’est pas `ESP`, alors le séparateur sera la **tabulation** (`0x09`).

    - `–STIME`  
            Met à jour **la date et l’heure** dans l’équipement lors de la connexion.

    - `–FASTC`  
            Permet une connexion plus rapide à l’équipement s’il **n’y a pas d’appels entrants**.

 
??? abstract "Appels sortants"
     Associer un ou plusieurs canaux disponible. Veuillez vous référer [**Interface canal**](../Interfaces%20canaux/Generalite.md) pour en ajouter

??? warning "Identité unique requise pour chaque équipement"
    Chaque équipement doit posséder une **identité unique** (*adresse au sens DevI/O*) afin d’être identifié lors d’un **appel entrant**.
