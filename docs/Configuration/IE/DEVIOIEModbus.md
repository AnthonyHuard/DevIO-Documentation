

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



**Arguments** : 

???+ abstract "Liste des arguments"
    La lise des arguments est décrite ci-dessous, vous pouvez déclarer chaque paramètre directement par leur accronyme ou utiliser le formulaire accesible par le bouton [...]

    |Argument|Commentaire|
    |------- |----|
    |``-ONE ``  |L'adressage démarre à 1 pour tous les équipements|
    |``-LOG ``  |Activer les traces pour l'interfae équipement|
    |``-IHDC `` |Création de points dédiés aux historiques|
    |``-NOP ``  |Désactiver le polling des données et des historiques|
    |``-DLL TCPIP`` |DLL de codage/décodage du protocole Modbus|
    |``-TFLOW`` |Délai maximum d'attente entre deux caractères d'une trame Modbus|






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
    **Addresse** : ??  
    **Temps attente réponse** : 5000  
    **Réessais** : 3   
    **Famille d’évènement** : 6    
    **Utilisateur** :     
    **Mot de passe** :   

    !!! tip
        D'une façon générale, il est utile de déclarer un mnemonique de modèle d'équipement permettant facilement d'identifer son type, son protocole et sa couche de communication

 

**Paramètres** : 

???+ abstract "Liste des Paramètres"
    La lise des paramètres est décrite ci-dessous, vous pouvez déclarer chaque paramètre directement par leur accronyme ou utiliser le formulaire accesible par le bouton [...]

    |Paramètres|Commentaire|
    |------- |----|
    |``-MOD n `` |Adresse Modbus |
    |``-AUTOCNX``|Connexion automatique de l'équipment|
    |``-ONE ``   |L'adressage démarre à 1 pour tous les équipements|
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

Exemples :

- ``C1000/45`` → 45 bits de sortie à partir de l’adresse 1000
- ``H0/16`` → 16 mots (holding registers) à partir de l’adresse 0

Chaque variable d’un bloc est positionnée dans les données grâce à une adresse interne, de type :

- [W « adresse du mot dans le bloc »]
 
    - ``[W2]`` → mot 2 du bloc

- [W « adresse du mot dans le bloc » / « numéro de bit »]

     * ``[W1/3]`` → 4e bit du mot 1

- [W « adresse dans le bloc » / « numéro de bit » / « nombre de bits »]
 
     * ``[W0/0/8]`` → 8 bits à partir du bit 0 du mot 0

!!! note 
    Cela permet de **lire ou écrire** précisément une **variable** dans les données d’un **bloc**.     

**Modbus** utilise un ordre des octets appelé **Big-endian** (ou convention Motorola) à l’intérieur des mots, ce qui signifie que l’octet de poids fort est envoyé en premier. Cependant, l’ordre des mots dans les données sur plusieurs mots (par exemple pour un **FLOAT**) n’est pas défini par Modbus. Par défaut, DevI/O utilise la **convention Intel** (Little-endian), mais il est possible d’indiquer l’option MOTO pour forcer l’interprétation Motorola, où le mot de poids fort est en premier.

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
