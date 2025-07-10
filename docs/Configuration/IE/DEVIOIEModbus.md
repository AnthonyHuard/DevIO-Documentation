

# DEVIOIEModbus

L’interface d’échange **DevIOIEModbus** implémente le protocole Modbus dans l’environnement **DevI/O**, en utilisant les couches **TCP/IP** pour le transport des messages.`

## Compatibilité

Le protocole Modbus TCP/IP offre une largue gamme de compatibliter avec énnormement d'équipements modernes :

- Capteurs intelligents,
- Modules d'E/S déportés,
- Variateur de vitesse,
- Interfaces homme-machine(IHM),
- passerelles industrielles.

!!! note
    Pour être sure qu'un équipement est compatible il suffit qu'il soit equiper d'un **interface Ethernet** et qu'il supporte le **Modbus TCP/IP**.

## Fonctions supportées

L’interface **DevIOIEModbus** permet de paramétrer des équipements Modbus TCP/IP esclaves/serveur et permet les opérations suivantes :

- Lecture ou écriture unitaire de **bits** d’entrée ou de sortie,
- Lecture ou écriture unitaire de **mots** ou de **registres**,
- Lecture ou écriture de **blocs** de bits ou de mots,
- Eclatement des données vers des structures de données plus complexes,
- Gestion de l’ordre des octets et de l’ordre des mots dans les données composées de plusieurs **mots** comme les nombres réels et les **doubles mots**.

!!! note
    L’interface d’échange **DevIOIEModbus** utilise les services de l’interface canal **DevIOICTCPIP** pour gérer les connexions et déconnexions et communiquer avec les équipements.
## Paramètres et configuration
### Déclaration de l'interface d'échange

??? question "Comment déclarer l'interface d'échange ?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**
    2.  Réalisez l'**import base binaire** si nécessaire
    3.  Basculer le projet en **lecture/écriture**
    4.  Cliquez-droit sur **Interfaces d'échanges** et sélectionnez **Nouvelle interface d'échange**

    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."


![DEVIOIEModbus_interface_new](./EI_Modbus.png)

???- abstract "Propriétés"

    **Mnémonique** : Nom logique de l’interface d’échanges  
    **Description** : Description logique de l’interface d’échanges  
    **Exécutable** : DEVIOIEModbus.exe  
    **Services empilés** : 3  
    **Temps attente réponse** : 5000  
    **Réessais** : 3  
     **Serveur OPC** : permet à des applications tierces compatibles OPC  d'accéder aux données collectées par DevIO en temps réel.   
     **Archives** : fonction de journalisation qui permet de conserver un historique des valeurs reçues, consultables dans le temps.       
     **Dernière valeur** : stockage temporaire de la dernière valeur reçue pour chaque donnée. Cela permet une visualisation rapide ou une réinitialisation de la valeur.



**Arguments** : 

???+ abstract "Liste des arguments"
    La lise des arguments est décrite ci-dessous, vous pouvez déclarer chaque paramètre directement par leur accronyme ou utiliser le formulaire accesible par le bouton [...]

    |Argument|Commentaire|
    |------- |----|
    |``-LOG ``  |Activer les traces pour l'interfae équipement|
    |``-IHDC `` |Création de points dédiés aux historiques|
    |``-NOP ``  |Désactiver le polling des données et des historiques|
    |``-DLL TCPIP`` |DLL de codage/décodage du protocole Modbus|
    |``-TFLOW`` |Délai maximum d'attente entre deux caractères d'une trame Modbus|
    |``-ONE ``  |L'adressage démarre à 1 pour tous les équipements|





### Déclaration d'un équipement modèle

???- question "Comment déclarer un modèle d'équipement ?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**
    2.  Réalisez l'**import base binaire** si nécessaire
    3.  Basculer le projet en **lecture/écriture**
    4.  Cliquez-droit sur **Interfaces d'échanges** [**DEVIOIEModbus**](#declaration-de-linterface-dechange) préalablement déclaré et sélectionnez **Nouvel equipement**

    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."

![DEVIOIEModbus_eqpt_new](./Equipement_Modbus.png)


???- abstract "Propriétés"

    **Mnémonique** : Nom logique de l'équipement modèle  
    **Description** : Description logique de l'équipement modèle  
    **Adresse** : ??  
    **Temps attente réponse** : 5000  
    **Réessais** : 3   
    **Famille d’évènement** : 6    
    **Utilisateur** :     
    **Mot de passe** :   
    **Serveur OPC** : permet à des applications tierces compatibles OPC  d'accéder aux données collectées par DevIO en temps réel.   
    **Archives** : fonction de journalisation qui permet de conserver un historique des valeurs reçues, consultables dans le temps.       
    **Dernière valeur** : stockage temporaire de la dernière valeur reçue pour chaque donnée. Cela permet une visualisation rapide ou une réinitialisation de la valeur.   

    !!! tip
        D'une façon générale, il est utile de déclarer un mnemonique de modèle d'équipement permettant facilement d'identifer son type, son protocole et sa couche de communication

 

**Paramètres** : 

???+ abstract "Liste des Paramètres"
    La lise des paramètres est décrite ci-dessous, vous pouvez déclarer chaque paramètre directement par leur accronyme ou utiliser le formulaire accesible par le bouton [...]

    |Paramètres|Commentaire|
    |------- |----|
    |``-MOD n `` |Adresse Modbus |
    |``-AUTOCNX``|Connexion automatique de l'équipment|
    |``-ONE ``   |L'adressage des données démarre à 1 pour tous les équipements|
    |``-PWD``|Ajouter un mot de passe pour securiser la connexion |

    !!! warning
        Les équipements **directement connectés** en réseau TCP/IP on pour **adresse Modbus 255**, et c’est **l’adresse IP** qui différentie les équipements. Les autres valeurs ( de 1 à 253 ) sont utilisée si la **station Modbus** est sur un bus série derrière une **passerelle connectée** à TCPIP.
    
 
    



**Appels sortants** : Associer un ou plusieurs canaux disponible. Veuillez vous référer [**Interface canal**](../Interfaces%20canaux) pour en ajouter

### Déclaration d'un bloc



Dans DevI/O, un bloc représente un ensemble de données Modbus échangées en une seule fois avec un équipement (par exemple un automate).
Quand on lit ou écrit une variable d’un bloc, c’est tout le bloc qui est lu ou écrit.

Il existe deux types d'accès :

- Accès mémoire : lecture ou écriture locale, sans envoyer de message à l’équipement.

- Accès synchrone/asynchrone : déclenche un échange réel avec l’équipement via Modbus.

!!! note
    Avant d’envoyer un message, il faut d’abord écrire les données dans la mémoire du bloc.


L’adresse d’un bloc est structurée comme ceci :

- ``« mnémonique objet » « adresse modbus » / « quantité »``

Où « mnémonique objet » vaut :

|Mnémonique|Type Modbus|Description|
|-------|-------|-------|
|C|Coils|Bits de sortie|
|D|Discrete Inputs|Bits d’entrée|
|I|Input Registers|Mots (16 bits) en lecture|
|H|Holding Registers|Mots (16 bits) en lecture/écriture|

#### Exemples :

???- question "Comment configurer un "bloc" ?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**.
    2.  Réalisez l'**import base binaire** si nécessaire.
    3.  Basculer le projet en **lecture/écriture**.
    4.  Cliquez sur **Interfaces d'échanges** [**DEVIOIEModbus**](#declaration-de-linterface-dechange) préalablement déclaré .
    5. Cliquez sur **l'équipement modele** que vous vennez de créer. 
    6. Cliquez-droit sur bloc et choisiez **"nouveau bloc"** et choisisez celui qui vous conviens.
    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."


=== "Coils"

     ![DEVIOIEModbus_Bloc_Coils](./Modbus_bloc_C.png)


     **Mnémonique** : Nom logique du bloc    
     **Description** : Description logique du bloc  
     **Propriétés de lecture/écriture** :   
      - ``Entrée`` : Permet uniquement la lecture de DEV I/O comme pour visualiser l'état d'une connexion   
      - ``Sortie`` : Permet uniquement la l'écriture de DEV I/O     
      - ``Entrée/Sortie`` : Permet la lecture et l'écriture de DEV I/O    
     **Périodicité** : Temps entre chaque action   
     **Adresse** : [C1/4] [(Mnémonique utiliser) (Numéro du premier bit) /(Nombre de bits à lire)]  
     **Paramètres** :    
     - ``BTYPE Mnémonique`` : Permet de definir le type des bits.    
     - ``SINGLEWRITE`` : Permet l'écriture unitaire.    
     - ``GRP n`` : Permet de definir le groupe d'aquisition , 'n' allant de -1 à 9, -1 permet de ne pas definir de groupe.   
     **Famille d’évènement** : 7   
     **Serveur OPC** : permet à des applications tierces compatibles OPC  d'accéder aux données collectées par DevIO en temps réel.   
     **Archives** : fonction de journalisation qui permet de conserver un historique des valeurs reçues, consultables dans le temps.       
     **Dernière valeur** : stockage temporaire de la dernière valeur reçue pour chaque donnée. Cela permet une visualisation rapide ou une réinitialisation de la valeur.   
  
    
  
    ??? tip "conseil pour bien définir l'adresse"

        Bloc : `[C50/100]` → on lit 100 bits à partir du bit 50  
        On veut lire le **bit 75**

        Quand on lit un bloc de données booléennes (ex. `[C50/100]`), chaque **octet contient 8 bits**. Pour trouver un bit précis, il faut savoir **dans quel octet il se trouve** et **quel est son rang dans cet octet**.

        1. **Soustraire**le bit que vous voulez lire au début du bloc .  
        → Exemple : `75 - 50 = 25`

        2. **Diviser** ce résultat par 8.  
        → `25 / 8 = 3,125`

        3. ** L'entier** (ici `3`) donne le numéro de l’**octet**.

        4. Pour connaître la position du bit dans l’octet, on prend le **reste de la soustration ** :  
        → `25 - (3 × 8) = 1` → donc **bit n°1 dans l’octet**.

        - Calcul : `75 - 50 = 25`
        - Division : `25 / 8 = 3,125`
        - Résultat : Octet = `3` / Bit = `1`

        Adresse à utiliser : `[3/1]` → Octet 3, Bit 1

        Si la division donne un nombre rond (ex. `24 / 8 = 3`), alors la position du bit est **0**.  
        Adresse : `[3/0]`


    
=== "Discret Input"

      ![DEVIOIEModbus_Bloc_Discret_Input](./Modbus_bloc_D.png)


     **Mnémonique** : Nom logique du bloc    
     **Description** : Description logique du bloc  
     **Propriétés de lecture/écriture** :   
      - ``Entrée`` : Permet uniquement la lecture de DEV I/O    
      - ``Sortie`` : Permet uniquement la l'écriture de DEV I/O     
      - ``Entrée/Sortie`` : Permet la lecture et l'écriture de DEV I/O    
     **Périodicité** : Temps entre chaque action   
     **Adresse** : [D10/10] [(Mnémonique utiliser) (Numéro du premier bit) /(Nombre de bits à lire)]  
     **Paramètres** :    
     - ``BTYPE Mnémonique`` : Permet de definir le type des bits.    
     - ``SINGLEWRITE`` : Permet l'écriture unitaire.    
     - ``GRP n`` : Permet de definir le groupe d'aquisition , 'n' allant de -1 à 9, -1 permet de ne pas definir de groupe.   
     **Famille d’évènement** : 7   
     **Serveur OPC** : permet à des applications tierces compatibles OPC  d'accéder aux données collectées par DevIO en temps réel.   
     **Archives** : fonction de journalisation qui permet de conserver un historique des valeurs reçues, consultables dans le temps.       
     **Dernière valeur** : stockage temporaire de la dernière valeur reçue pour chaque donnée. Cela permet une visualisation rapide ou une réinitialisation de la valeur.   
   
    
  
    !!! tip "Autres exemples d'adresses"

         - ``D1000/45`` → 45 bits de sortie à partir de l’adresse 1000
         - ``D200/5`` → 5 bits de sortie à partir de l’adresse 200
         - ``D10/100`` → 100 bits de sortie à partir de l’adresse 10
=== "Input Registers"

     ![DEVIOIEModbus_Bloc_Input_Registers](./Modbus_bloc_I.png)


     **Mnémonique** : Nom logique du bloc    
     **Description** : Description logique du bloc  
     **Propriétés de lecture/écriture** :   
      - ``Entrée`` : permet uniquement la lecture de DEV I/O    
      - ``Sortie`` : permet uniquement la l'écriture de DEV I/O     
      - ``Entrée/Sortie`` : permet la lecture et l'écriture de DEV I/O    
     **Périodicité** : temps entre chaque action   
     **Adresse** : [I100/70] [(Mnémonique utiliser) (Numéro du premier mot) /(Nombre de mots à lire)]  
     **Paramètres** :    
     - ``BTYPE Mnémonique`` : permet de definir le type des bits.    
     - ``SINGLEWRITE`` : permet l'écriture unitaire.    
     - ``GRP n`` : permet de definir le groupe d'aquisition , 'n' allant de -1 à 9, -1 permet de ne pas definir de groupe.   
     **Famille d’évènement** : 7   
     **Serveur OPC** : permet à des applications tierces compatibles OPC  d'accéder aux données collectées par DevIO en temps réel.   
     **Archives** : fonction de journalisation qui permet de conserver un historique des valeurs reçues, consultables dans le temps.       
     **Dernière valeur** : stockage temporaire de la dernière valeur reçue pour chaque donnée. Cela permet une visualisation rapide ou une réinitialisation de la valeur.   
  
    
  
    !!! tip "Autres exemples d'adresses"

         - ``I3/43`` → 43 mots à partir du mot 3
         - ``I184/7`` → 7 mots à partir du mot 184
         - ``I10/100`` → 100 mots à partir du mot 10


=== "Holding Registers"

      ![DEVIOIEModbus_Bloc_Holding_Registers](./Modbus_bloc_H.png)


     **Mnémonique** : Nom logique du bloc    
     **Description** : Description logique du bloc  
     **Propriétés de lecture/écriture** :   
      - ``Entrée`` : permet uniquement la lecture de DEV I/O    
      - ``Sortie`` : permet uniquement la l'écriture de DEV I/O     
      - ``Entrée/Sortie`` : permet la lecture et l'écriture de DEV I/O    
     **Périodicité** : temps entre chaque action   
     **Adresse** : [H50/25] [(Mnémonique utiliser) (Numéro du premier mot) /(Nombre de mots à lire)]  
     **Paramètres** :    
     - ``BTYPE Mnémonique`` : permet de definir le type des bits.    
     - ``SINGLEWRITE`` : permet l'écriture unitaire.    
     - ``GRP n`` : permet de definir le groupe d'aquisition , 'n' allant de -1 à 9, -1 permet de ne pas definir de groupe.   
     **Famille d’évènement** : 7   
     **Serveur OPC** : permet à des applications tierces compatibles OPC  d'accéder aux données collectées par DevIO en temps réel.   
     **Archives** : fonction de journalisation qui permet de conserver un historique des valeurs reçues, consultables dans le temps.       
     **Dernière valeur** : stockage temporaire de la dernière valeur reçue pour chaque donnée. Cela permet une visualisation rapide ou une réinitialisation de la valeur.   
    
    
  
    !!! tip "Autres exemples d'adresses"

         - ``H0/16`` → 16 mots à partir du mot 0
         - ``H200/5`` → 5 mots à partir du mot 200
         - ``H10/100`` → 100 mots à partir du mot 10



### Liste des données dans un bloc



Chaque variable d’un **bloc** est positionnée dans les données grâce à une **adresse interne**,cela permet de **lire ou écrire** précisément une **variable** dans les données d’un **bloc**. 

Il y a différentes facons d'écrit **l'adresse interne au bloc** : 

- [W « adresse du mot dans le bloc »]
 
    - ``[W2]`` → mot 2 du bloc

- [W « adresse du mot dans le bloc » / « numéro de bit »]

     * ``[W1/3]`` → 4e bit du mot 1

- [W « adresse dans le bloc » / « numéro de bit » / « nombre de bits »]
 
     * ``[W4/0/8]`` → 8 bits à partir du bit 0 du mot 4

!!! warning
     Lors de **l'adressage interne au bloc** il **ne faut pas prendre en compte l'adresse du bloc**, l'adresse interne commence **toujour a zéro** et ca **taiile** est define par **le nombre de bits ou mot** qui sont **lu** .



**Modbus** utilise un ordre des octets appelé **Big-endian** (ou convention Motorola) à l’intérieur des mots, ce qui signifie que l’octet de poids fort est envoyé en premier. Cependant, l’ordre des mots dans les données sur plusieurs mots (par exemple pour un **FLOAT**) n’est pas défini par Modbus. Par défaut, DevI/O utilise la **convention Intel** (Little-endian), mais il est possible d’indiquer l’option MOTO dans les "Paramètre" pour forcer l’interprétation Motorola, où le mot de poids fort est en premier.

- ``[W2]`` pour un float utilisera les mots 2 et 3.

!!! note
    Les **BOOL** peuvent être **extraits** à partir de **bits dans des mots**.


Pour avoir accès aux bits dans les blocs de bits c'est la même logique que pour les mots, avec des adresses comme :

- [« adresse de l’octet dans le bloc »]
   
     - ``[0]`` → Octet 0

- [« adresse de l’octet dans le bloc » / « numéro du bit »]

     - ``[1/5]`` → Bit 5 de l’octet 1

- [« adresse dans le bloc » / « numéro de bit » / « nombre de bits »]

     - ``[2/3/4]`` → 4 bits à partir du bit 3 de l’octet 2

!!! note
    Dans ce cas, les **bits contigus** sont assemblés en **octets**, et il est possible d’en **extraire des variables** de format quelconque, sous réserve que le bloc lise ou écrive un nombre suffisant de bits.

#### exemple 

???- question "Comment configurer l'adresse interne d'un "bloc" ?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**.
    2.  Réalisez l'**import base binaire** si nécessaire.
    3.  Basculer le projet en **lecture/écriture**.
    4.  Cliquez sur **Interfaces d'échanges** [**DEVIOIEModbus**](#declaration-de-linterface-dechange) préalablement déclaré .
    5. Cliquez sur **l'équipement modele** que vous avez créé. 
    6. Double-cliquez sur **bloc** avec le quelle vous souhaiter travailler 
    7. Clique-droit sur la nouvelle fenetre et choisiser **"nouvelle donnée"**
    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."

=== "Booléen"

     ![DEVIOIEModbus_Bloc_Booléen](./Modbus_Booléen.png)

     **Mnémonique** : Nom logique du bloc    
     **Description** : Description logique du bloc  
     **Bloc** :  Définir le bloc qe l'on utilise   
     **Propriétés de lecture/écriture** :   
      - ``Entrée`` : permet uniquement la lecture de DEV I/O    
      - ``Sortie`` : permet uniquement la l'écriture de DEV I/O     
      - ``Entrée/Sortie`` : permet la lecture et l'écriture de DEV I/O    
     **Périodicité** : temps entre chaque action   
     **Adresse** : [0/1] [ (Numéro d'octet) /(Numéro du bit à lire dans l'octet de 0 à 7)]  
     **Paramètres** :    
     - ``-TRGR`` : Trigreur pour déclencher la lecture de bloc     
     - ``-MEMO`` : Donnée mémoire uniquement     
     - ``-MOTO`` : Permet d'activer le format Motorola   
     **Mise à l'échelle** :Permet de convertire directement dans DEV I/O la datat en entré ou en sortie    
     **Famille d’évènement** : 8   
     **Serveur OPC** : permet à des applications tierces compatibles OPC  d'accéder aux données collectées par DevIO en temps réel.   
     **Archives** : fonction de journalisation qui permet de conserver un historique des valeurs reçues, consultables dans le temps.       
     **Dernière valeur** : stockage temporaire de la dernière valeur reçue pour chaque donnée. Cela permet une visualisation rapide ou une réinitialisation de la valeur.   
   

    
=== "Numérique"

      ![DEVIOIEModbus_Bloc_Register](./Modbus_Register.png)


    **Mnémonique** : Nom logique du bloc    
     **Description** : Description logique du bloc  
     **Bloc** :  Définir le bloc qe l'on utilise
     **Propriétés de lecture/écriture** :   
      - ``Entrée`` : permet uniquement la lecture de DEV I/O    
      - ``Sortie`` : permet uniquement la l'écriture de DEV I/O     
      - ``Entrée/Sortie`` : permet la lecture et l'écriture de DEV I/O    
     **Périodicité** : temps entre chaque action   
     **Adresse** : [W9] [W(adresse du mot ) ]  
     **Paramètres** :    
     - ``-TRGR`` : Trigreur pour déclencher la lecture de bloc     
     - ``-MEMO`` : Donnée mémoire uniquement     
     - ``-MOTO`` : Permet d'activer le format Motorola   
     **Mise à l'échelle** :Permet de convertire directement dans DEV I/O la datat en entré ou en sortie    
     **Famille d’évènement** : 8   
     **Serveur OPC** : permet à des applications tierces compatibles OPC  d'accéder aux données collectées par DevIO en temps réel.   
     **Archives** : fonction de journalisation qui permet de conserver un historique des valeurs reçues, consultables dans le temps.       
     **Dernière valeur** : stockage temporaire de la dernière valeur reçue pour chaque donnée. Cela permet une visualisation rapide ou une réinitialisation de la valeur.       
     **Format** : choisir le type qu'il conviens pour lire les données 

     | **Format**              | **Nom complet**                    | **Taille (octets)** | **Taille (bits)** | **Valeurs possibles**                           |
     |-----------------------|------------------------------------|----------------------|-------------------|--------------------------------------------------|
     | `byte`                | Octet                              | 1                    | 8                 | 0 à 255                                           |
     | `char`                | Caractère signé                    | 1                    | 8                 | -128 à 127 (selon la plateforme)                |
     | `unsigned char`       | Caractère non signé (`UChar`)      | 1                    | 8                 | 0 à 255                                           |
     | `short`               | Entier court signé                 | 2                    | 16                | -32 768 à 32 767                                 |
     | `unsigned short`      | Entier court non signé (`UShort`)  | 2                    | 16                | 0 à 65 535                                       |
     | `int`                 | Entier standard signé              | 4                    | 32                | -2 147 483 648 à 2 147 483 647                   |
     | `unsigned int`        | Entier standard non signé (`UInt`) | 4                    | 32                | 0 à 4 294 967 295                                |
     | `long`                | Entier long signé                  | 4                    | 32                | Identique à `Int` sur la plupart des systèmes   |
     | `unsigned long`       | Entier long non signé (`ULong`)    | 4                    | 32                | Identique à `UInt`                              |
     | `float`               | Flottant simple précision          | 4                    | 32                | ±3.4×10^38 (précision 7 chiffres)              |
     | `double`              | Flottant double précision          | 8                    | 64                | ±1.7×10^308 (précision 15 chiffres)            |
     
    !!! warning
         L'adresse du mot commance toujour à 0 et va jusqu'au nombre de mot a lire .    
         Exemple : 
         H100/25 on va lire 25 mot depuis l'adresse 100
         et nous voulons la data du mot 110 ,
         il faut marquer [W10]
         car le mot 100 deviens notre premier mot dans le bloc à l'adresse 0 et le mot 110 est à 10 mot de notre premier mot et il a pour adresse 10.   
         Le format du mot à aussi sont importance dans cette exemple nous somme en UChar. 



!!! tip 

    Pour verifier la bonne creation des variables interne a votre bloc ,vous pouver aller sur ``Données`` dans le même menue déroulant que pour les blocs.



### Déclaration d'une  ENTREE/SORTIE 

Les données peuvent être lues ou écrites unitairement. Dans ce cas, le mécanisme de conversion de données des blocs est inactif. Seules les variables de type BOOL ou USHORT peuvent être déclarées unitairement.

L’adresse des données unitaire est structurée comme ceci :

- ``« mnémonique objet » « adresse modbus »``

Où « mnémonique objet » vaut :

|Mnémonique objet|Type Modbus|Description|
|-------|-------|-------|
|C|Coils|Bits de sortie|
|D|Discrete Inputs|Bits d’entrée|
|I|Input Registers|Mots (16 bits) en lecture|
|H|Holding Registers|Mots (16 bits) en lecture/écriture|

L’ « adresse modbus » est la position de l’entité dans son segment dans l’équipement. Le format DevI/O doit être compatible avec le type d’objet accédé.

Exemple :

- ``C1000`` signifie bit de sortie (Coil) à partir de l'adresse 1000.


- ``H0`` signifie mot (Holding Register) à partir de l'adresse 0.
