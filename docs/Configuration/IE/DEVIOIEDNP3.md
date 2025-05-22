

# DEVIOIEDNP3

L’interface d’échange DevIOIEDNP3 implémente le protocole DNP3 dans l’environnement DevI/O. Le principe de fonctionnement de ce dernier est de créer des abonnements aux différents points configurés à la suite d’une action de lecture. La réception d'une notification permet le déclenchement d'une lecture non sollicite de ces points


## Compatibilité

Le protocole **DNP3** (Distributed Network Protocol) est principalement utilisé pour la **téléconduite** et la **supervision** dans les domaines comme :

- Postes électriques / réseaux électriques

- Automates de stations de pompage

- Systèmes SCADA pour l’énergie, l’eau, le gaz

- Industrie ferroviaire ou réseaux critiques

## Fonctions supportées


## Paramètres et configuration

DNP3 est conçu pour :

- Lire des données fiables et horodatées

- Gérer les événements localement

- Commander des actionneurs avec sécurité

- Fonctionner efficacement sur des réseaux lents ou instables

- S’intégrer dans des systèmes critiques via des options avancées de sécurité



### Adressage des données
L’adresse des données est de la forme :
 ``« Abréviation du groupe d’objet DNP3 » [« Numéro du point »]``


Exemple :

- ``BI[0]``

- ``BO[3]``


Les valeurs possibles de l’abréviation du groupe d’objet DNP3 sont présentées dans le tableau suivant :

|Groupe d'objet|Abréviation du groupe d'objet|Type de données|Description|
    |------- |----|-------|---------|
    |Binary Input |BI|BOOL|  |
    |Binary Input Change |BIC|BOOL|Reflété dans l’objet Binary Input.|
    |Double Bit Input|DBI|BYTE| |
    |Double Bit Input Change|DBIC|BYTE|Reflété dans l’objet Double Bit |Input.|
    |Binary Output|BO|BOOL| |
    |Binary Output Event|BOE|BOOL|Reflété dans l’objet Binary Output.|
    |Control Relay Output Block|CROB|BOOL|Reflété dans l’objet Binary Output.|
    |Binary Output Command Event|BOCE|BOOL|Reflété dans l’objet Binary Output.|
    |Binary Counter|BC|ULONG| |
    |Frozen Counter|FC|ULONG|  |
    |Counter Change Event|CCE|ULONG|Reflété dans l’objet Binary Counter.|
    |Frozen Counter Event|FCE|ULONG|Reflété dans l’objet Frozen Counter.|
    |Analog Input|AI|DOUBLE|  |
    |Frozen Analog Input|FAI|DOUBLE|  |
    |Analog Change Event|ACE|DOUBLE|Reflété dans l’objet Analog Input.|
    |Frozen Analog Event|FAE|DOUBLE|Reflété dans l’objet Frozen Analog Input.|
    |Analog Output|AO|DOUBLE| |
    |Analog Output Block|AOB|DOUBLE|Reflété dans l’objet Analog Output.|
    |Analog Output Event|AOE|DOUBLE|Reflété dans l’objet Analog Output.|
    |Analog Output Command Event|AOCE|DOUBLE|Reflété dans l’objet Analog Output.|
    |Octet String Object|STR|STRING |  |
    |Octet String Event Object|STRE|STRING|Reflété dans l’objet Octet String Object.|
    |Extended Octet String Object|ESTR|STRING| |
    |Extended Octet String Event Object|ESTRE|STRING|Reflété dans l’objet Extended Octet String Object.|


### Déclaration de l'interface d'échange

!!! tip "A partir de votre projet Dev I/O Studio"

    1- clic-droit sur *Interfaces d'échanges*  
    2- *Nouvelle Interface d'échange*.

**Mnémonique** : Nom logique de l’interface d’échanges  
**Description** : Description logique de l’interface d’échanges  
**Exécutable** : DEVIOIEModbus.exe  

**Services empilés** : 3  
**Temps attente réponse** : 5000  
**Réessai** : 3  

**Famille d’évènement** : Non applicable  

**Serveur OPC** : Non applicable  

**Arguments** : ``a completer``

???+ abstract "Liste des arguments"
    La lise des arguments est décrite ci-dessous, vous pouvez déclarer chaque paramètre directement par leur accronyme ou utiliser le formulaire accesible par le bouton [...]

    |Argument|Commentaire|
    |------- |----|


### Déclaration d'un équipement modèle

!!! tip "A partir de votre projet Dev I/O Studio"

    1- clic-droit sur l'interface d'échange de type [**DEVIOIEEDNP3**](#déclaration-de-linterface-déchange) préalablement déclaré.  
    2- *Nouvel equipement*


![DEVIOIEEDNP3_eqpt_new](../assets/DEVIOIEEDNP3_eqpt_new.png)

**Mnémonique** : Nom logique de l'équipement modèle

!!! note
    D'une façon générale, il est utile de déclarer un mnemonique de modèle d'équipement permettant facilement d'identifer son type, son protocole et sa couche de communication


**Description** : Description logique de l'équipement modèle  
**Addresse** : ??  

**Temps attente réponse** : 5000  
**Réessais** : 3  

**Famille d’évènement** : 6

**Serveur OPC** : Non applicable  

**Paramètres** : ``a completer``

**Utilisateur** :

**Mot de passe** :


**Appels sortants** : Associer un ou plusieurs canaux disponible. Veuillez vous référer [**Interface canal**](../Interfaces%20canaux) pour en ajouter



