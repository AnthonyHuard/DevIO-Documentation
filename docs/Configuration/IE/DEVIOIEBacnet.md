

# DEVIOIEBACnet

TO DO

## Compatibilité

## Fonctions supportées

## Paramètres et configuration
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


![DEVIOIEEBacnet_eqpt_new](../assets/DEVIOIEBACnet_eqpt_new.png)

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



