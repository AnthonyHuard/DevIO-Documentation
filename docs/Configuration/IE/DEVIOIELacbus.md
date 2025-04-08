

# DEVIOIELacbus

L'interface d'échange **DEVIOIELacbus** supporte les services propres au dialogue entre les postes locaux de la marque **LACROIX Sofrel** et **Dev I/O**.

## Compatibilité

|           |Série |RTC|TCPIP|TCPIP/TLS|
|--------- |:----:|:-:|:---:|:-:|
|S10        |x     |x  |     |   |
|S50        |x     |x  |     |   |      
|S500       |x     |x  |x    |   |
|S4 W/TH    |x     |x  |x    | x |
|LS / LT    |      |   |x    |   |  


!!! note 
    L'interface DEVIOIELacbus offre une compatiblité **SOFBUS** pour les équipements ne supportant pas le protocole **LACBUS** (S10, S50 et S500 en mode compatibilité SOFBUS).



## Fonctions supportées

|           |Temps-Réel|Historique|Bilan|Mise à l'heure|Planning|
|--------- |:----:|:-:|:---:|:-:|:-:|
|S10        |x     |x  |x   |x  |x  |
|S50        |x     |x  |x   |x  |x  |
|S500       |x     |x  |x   |x  |x  |
|S4 W/TH    |x     |x  |x   |x  |x  |
|LS / LT    |x     |x  |x   |x  |   |

## Paramètres et configuration
### Déclaration de l'interface d'échange

??? question "Comment déclarer l'interface d'échange ?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**
    2.  Réalisez l'**import base binaire** si nécessaire
    3.  Basculer le projet en **lecture/écriture**
    4.  Cliquez-droit sur **Interfaces d'échanges** et sélectionnez **Nouvelle interface d'échange**

    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."

![DEVIOIELacbus_ie_new](./DEVIOIELacbus_ie_new.png)

???- abstract "Propriétés"

    **Mnémonique** : Nom logique de l’interface d’échanges  
    **Description** : Description logique de l’interface d’échanges  
    **Exécutable** : DevioIELacbus.exe  
    **Services empilés** : 3  
    **Temps attente réponse** : 5000  
    **Réessais** : 3  


???- abstract "Arguments"
    La lise des arguments est décrite ci-dessous, vous pouvez déclarer chaque paramètre directement par leur accronyme ou utiliser le formulaire accesible par le bouton [...]

    |Argument|Commentaire|
    |------- |----:|
    |``-DLL <RTUMaster> | <TCPIP>``|Variante Modbus (``RTUMaster`` ou ``TCPIP``) [^1]|
    |``-PC <numéro poste central>`` |Numéro de poste central, ``[1-4]`` Spécifie la zone mémoire de l'équipement à interroger par défaut|
    |``-SOFBUS`` |Indique à l’interface d’échange DEVIOIELacbus de ne communiquer qu’en protocole SOFBUS. Tous les équipements configurés ne peuvent alors être que des équipements SOFBUS.
    |``-IHDC``|Indique que les demandes d’autodécouverte ou d’importation de configuration génèrent des items séparés pour les données temps réelles et historiques.
    |``-LOG``|Active les traces|

    [^1]:une expression régulière permet de spécifier une variante en fonction du canal utilisé.  
    Exemple ``-DLL Modem*:RTUMaster,Tcp*:TCPIP`` :  
    - si le mnnemonique du canal de l'équipement match avec l'expression "*Modem*", ``RTUMaster`` sera utilisé.  
    - Si le mnenmonique du canal match avec l'expression "*Tcp*", c'est ``TCPIP`` qui sera utilisé.

### Déclaration d'un modèle d'équipement

???- question "Comment déclarer un modèle d'équipement ?"
    1.  Ouvrir votre projet avec **Dev I/O Studio**
    2.  Réalisez l'**import base binaire** si nécessaire
    3.  Basculer le projet en **lecture/écriture**
    4.  Cliquez-droit sur **Interfaces d'échanges** [**DEVIOIELacbus**](#declaration-de-linterface-dechange) préalablement déclaré et sélectionnez **Nouvel equipement**

    !!! warning "Assurez-vous que le service Dev I/O soit arrêté."

![DEVIOIELacbus_eqpt_new](./DEVIOIELacbus_eqpt_new.png)

???- abstract "Propriétés"

    **Mnémonique** : Nom logique de l'équipement modèle  
    **Description** : Description logique de l'équipement modèle  
    **Addresse** : ??  
    **Temps attente réponse** : 5000  
    **Réessais** : 3  
    **Utilisateur** :
    **Mot de passe** :

    !!! warning
        Le **Mnémonique** du modèle doit commencer par l’une des chaînes suivantes : **S50**, **S50**, **S500** , **S4** , **LS**

        D'une façon générale, il est utile de déclarer un mnemonique de modèle d'équipement permettant facilement d'identifer son type, son protocole et sa couche de communication

        Exemple:  
        - **S500_LACBUS_IP**  
        - **S500_SOFBUS_IP**  
        - **S4_LACBUS_TLS**  

???- abstract "Arguments"
    La lise des arguments est décrite ci-dessous, vous pouvez déclarer chaque paramètre directement par leur accronyme ou utiliser le formulaire accesible par le bouton [...]

    

    |Argument|Commentaire|
    |---------------------- |----|
    |``-DLL <RTUMaster> | <TCPIP>``|Variante Modbus (``RTUMaster`` ou ``TCPIP``) [^1]|
    |``-PC <numéro poste central>`` |Numéro de poste central, ``[1-4]`` |
    |``-SOFBUS`` |Indique à l’interface d’échange DEVIOIELacbus de ne communiquer qu’en protocole SOFBUS.
    |``-IHDC``|Génère des items séparés pour les données temps réelles et historiques.
    |``-LOG``|Active les traces|

??? abstract "Appels sortants"
     Associer un ou plusieurs canaux disponible. Veuillez vous référer [**Interface canal**](../Interfaces%20canaux/Generalite.md) pour en ajouter



