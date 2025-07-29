![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.001.png)

**E d i t e u r   d e   s o l u t i o n s   i n d u s t r i e l l e s ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.002.png)![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.003.png)![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.004.png)![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.005.png)**

![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.006.png) ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.007.png) ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.008.png) ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.009.png) ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.010.png) ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.011.png)

Interface d’échanges ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.012.png)

HTTP REST

![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.013.png)

Mars 2023 

**TECHNILOG** – 102 route de Limours 78470 Saint Rémy les Chevreuse 

www[.technilog.](https://technilog.com/)com 

Dev I/O - Interface d’échanges HTTP REST ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.014.png)![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.015.png)

**Historique des révisions ![ref1]![ref2]**



|**Date** |**Auteur** |**Modification(s)** |**Version Document** |
| - | - | - | :- |
|**03/2024** |**TECHNILOG** |Mise à jour majeure du document |1\.0 |

TABLE DES MATIERES ![ref2]

![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.018.png)[` `**INTRODUCTION ET PRINCIPE DE FONCTIONNEMENT ...............................................................................................**](#_page3_x69.00_y50.92) **[**4**](#_page3_x69.00_y50.92)**

![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.019.png)[ REQUETE HTTP POUR LES PUSH DES FICHIERS TEXTE ............................................................................................................. 5 ](#_page4_x33.00_y50.92)![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.020.png)[ REQUETE HTTP POUR LE PUSH DES FICHIERS JSON ................................................................................................................. 7](#_page6_x33.00_y50.92)

![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.021.png)[` `**INTERFACE D’ÉCHANGE....................................................................................................................................................... 8**](#_page7_x33.00_y50.92)

![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.022.png)[` `**IMPORTATION ........................................................................................................................................................................ 9**](#_page8_x33.00_y50.92)

![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.023.png)[ MODELE D’EQUIPEMENT HTTP REST ............................................................................................................................................... 9 ](#_page8_x33.00_y122.92)![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.024.png)[ FORMAT DU FICHIER DE DEMANDE D’IMPORT ....................................................................................................................... 10 ](#_page9_x33.00_y50.92)![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.025.png)[ FICHIER DE CONFIGURATION .......................................................................................................................................................... 11 ](#_page10_x33.00_y50.92)![ref1]
# ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.026.png)<a name="_page3_x69.00_y50.92"></a> INTRODUCTION ET PRINCIPE DE FONCTIONNEMENT ![ref2]
L’interface DevIOIEHttpRest permet la restitution des informations depuis une API client via le protocole Serveur/Client HTTP. 

Un fichier texte de secret doit être déposé dans le dossier \_DB\_BIN si -SECRET est pèsent dans les arguments de l’interface d’échange. Ce fichier permettra à DevIO de filtrer et valider les clients à l’origine des pushs.  

Le fichier contiendra une ou plusieurs lignes sous le format suivant : 

- **<Secret \_tabulation adresse IP>** 

ou  

- **seulement >Secret> si -NOIP est présent dans les arguments de l’interface d’échange.** 

Exemple du fichier de secret :  

**471f806228834528a8212129a861cbfb  172.16.0.0/16 76eaad7df01a437eb74154fe8f4a2cda ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.027.png) 172.16.1.4** 

**cb5d68f0abe8486290f9bf85e23c0222** 

L’URL  de  base  du  service  dépend  du  serveur  DevI/O  sur  lequel  il  est  installé.  Cet  URL  est  de  la  forme : http://<serveur\_devio>:<port>/DevIO/api/{version}/. ![ref1]
## ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.028.png)<a name="_page4_x33.00_y50.92"></a> REQUETE HTTP POUR LES PUSH DES FICHIERS TEXTE ![ref3]![ref2]
La demande de fichier texte incluant les dernières valeurs acquises est faite : 

- **Automatiquement à la connexion sortante de DEVIO si paramètre -CNXGETFILE est présent dans le modèle d’équipement. (\*)**  
- **Via une télécommande spéciale REFRESH d’adresse «100 » à passer à 1 et remise à 0 automatiquement. (\*).** 

Le tableau suivant présente les différents éléments de la requête HTTP : 



|**Méthode HTTP** |**POST** |
| - | - |
|**URL** |*http://<serveur\_devio>:<port>/DevIO/api/{version}/devic es/{id\_device}/pushdata* |
|**Header** |**Valeurs** |
|accept |application/json  |
|content-type |application/x-www-form-urlencoded |
|X-DevIO-Secret |clé secrète (seulement si l’argument  -SECRET est utilisé) |
|**Données** |**Description** |
|content=<CONTENU\_DU\_FICHIER\_EN\_BASE64>  ||
|**Réponses**  |**Description** |
|202  |Le fichier a été accepté. L’acquittement après traitement se fait par écriture de consigne. |
|400  |Le fichier est incorrect ou la requête est mal formée. |
|404 |Aucun callback n’a été enregistrée pour l’équipement. |

- **Format de fichier :**  

Le fichier est constitué de lignes de texte ANSI représentant chacune une valeur horodatée du « device » concerné. Sur chaque ligne les champs sont séparés par le caractère « point-virgule » (;) 

Les champs à inclure dans chaque ligne sont les suivant :  

- **Id\_device (connu par DevI/O)**  
- **Id capteur (tel que connu dans DevI/O)**  
- **Valeur de la donnée (si format numérique flottant, le ‘.’ est utilisé comme séparateur décimal)**  
- **Horodatage au format ISO 8601 (AAAA-MM-JJThh:mm:ss.sss) en heure locale.** 
- **Exemple de fichier :**  EQUI1;001;0;2017-12-20T01:20:00.100 EQUI1;002;12;2017-12-20T01:30:00.100 EQUI1;003;13;2017-12-20T01:40:00.100 EQUI1;004;10.02;2017-12-20T01:50:00.100 EQUI1;001;0;2017-12-21T01:20:00.2 

Pour les fichiers texte, l’API client doit être à l’initiative de la première communication, pour que les communications de DEVIO vers l’API puissent fonctionnées. En particulier lors des bascules entre les serveurs DevI/O actifs dues à la redondance (Mécanisme d’auto-apprentissage via réception du message callback de l’API client). ![ref1]

Le tableau suivant présente les différents éléments de la requête HTTP : ![ref2]



|**Méthode HTTP** |POST |
| - | - |
|**URL** |*http://<serveur\_devio>:<port>/DevIO/api/{version}/ devices/{id\_device}/callback* |
|**Header** |**Valeurs** |
|accept |application/json |
|content-type |application/json |
|X-DevIO-Secret |clé secrète (seulement si l’argument -SECRET est utilisé) |
|**Données** |**Description** |
|<p>{ </p><p>"url": “http://<addresse\_device>:<port>/writecallback", "httpMethod" : "POST", </p><p>"contentType" : "application/json", </p><p>"bodytemplate" :  "{name :{sensor}, value : {value}} " </p><p>} </p>|<p>url : l’url capable de traiter les commandes/consignes. Peut inclure les balises {sensor} et {value} si les données de la commande sont passées par la méthode GET. </p><p>httpmethod : POST ou GET. </p><p>contentType :la valeur de l’attribut d’entête ‘content-type’ </p><p>bodyTemplate:si la méthode POST est utilisée, format des données à transmettre, compatible avec le format choisi dans ‘contentType’ et devant inclure les balises {sensor} et {value} </p>|

Pour que les historiques puissent être traités en appel sortant, il faut activer le polling (\_Polling à 1) lors des appels sortants. 

(\*) à condition que l’on est reçu au moins 1 appel entrant de l’API depuis le dernier démarrage de DEVIO. ![ref1]
## ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.030.png)<a name="_page6_x33.00_y50.92"></a> REQUETE HTTP POUR LE PUSH DES FICHIERS JSON ![ref3]![ref2]
Les fichiers JSON sont reçus seulement par des pushs non sollicité. Le tableau suivant présente les différents éléments de la requête HTTP : 



|**Méthode HTTP** |**POST** |
| - | - |
|**URL** |*http://<serveur\_devio>:<port>/DevIO/api/{ver sion}/devices/pushdata* |
|**Header** |**Valeurs** |
|content-type |application/json |
|X-DevIO-Secret |clé secrète (seulement si l’argument -SECRET est utilisé) |
|**Données** |**Description** |
|Fichier JSON |<p>-JSON de type OBJECT pour le traitement des donnés temps réels. </p><p>-JSON de type ARRAY pour le traitement des historiques. </p>|
|**Réponses**  |**Description** |
|200 |Le message reçus a été accepté. |
|400  |Le message reçus est incorrect ou la requête est mal formée |

- **Exemples de fichiers JSON** 

**{ ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.031.png)**

`     `**"DeviceId": 23,** 

`     `**"CapabilityId": 2,** 

`     `**"CapabilityValue": "Value2",** 

`     `**"DModif": "2020-04-14T08:00:00" }** 

**{** 

`     `**"Data":** 

`     `**[** 

`          `**{** 

`               `**"DeviceId": 23,** 

`               `**"CapabilityId": 2,** 

`               `**"CapabilityValue": "Value2",** 

`               `**"DModif": "2020-04-14T08:00:00"           }, ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.032.png)**

`          `**{** 

`               `**"DeviceId": 23,** 

`               `**"CapabilityId": 3,** 

`               `**"CapabilityValue": "Value3",** 

`               `**"DModif": "2020-04-14T08:00:00"           } ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.033.png)**

`     `**]** 

**}** 

**[ ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.034.png)**

`     `**{** 

`          `**"DeviceId": 23,** 

`          `**"CapabilityId": 2,** 

`          `**"CapabilityValue": "Value2",** 

`          `**"DModif": "2020-04-14T08:00:00"      }** 

**] ![ref1]**
# ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.035.png)<a name="_page7_x33.00_y50.92"></a> INTERFACE D’ÉCHANGE ![ref4]![ref2]
Dans DevI/O Studio, l’interface d’échange a un mnémonique libre (utilisation de IE\_HTTPREST est quand même préconisée) pointant sur l’exécutable DevIOIEHttpRest.exe. 

![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.037.png)

- **-LISTEN <x>** 

URL d’écoute http de l’interface ou x est formaté <http://adresse:port> 

- **-SECRET <x>** 

Nom du fichier secret sans extension 

- **-NOIP** 

Permet d’ignorer la vérification / validation des adresses IP dans clients à l’origine des pushs. 

- **-D <x>** 

La clé de l’adresse d’équipement dans le JSON de push. Par défaut X=deviceId 

- **-E <x>** 

La clé de l’adresse des données dans le JSON de push. Par défaut X 

- **-V <x>** 

La clé de l’adresse des données dans le JSON de push. Par défaut X=value. 

- **-T <x>** 

la clé de l’horodatage des données dans le JSON de push. Par défaut X= updateTime. 

- **-LOG** 

pour enregistrer les logs de l’interface dans des fichiers. 

- **-IT <xx>** 

nombre de secondes du timeout d’inactivité, par défaut 60. 

- **-VERBOSE** 

permet d’avoir toutes les informations de débogage de la communication cliente HTTP. ![ref1]
# ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.038.png)<a name="_page8_x33.00_y50.92"></a> IMPORTATION ![ref4]![ref2]
L’ajout ou la M.A.J d’un équipement de fait par dépose de fichier XML dans le répertoire Request du module Import de DevI/O. 
## ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.039.png)<a name="_page8_x33.00_y122.92"></a> MODELE D’EQUIPEMENT HTTP REST ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.040.png)
Il y a un modèle d’équipement pour l’interface, celui représente l’équipement type utilise par le module d’import. 

![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.041.png)

Si le paramètre -CNXGETFILE est présent, alors l’équipement demandera automatiquement le fichier texte des données horodatées lors de la connexion sortante. ![ref1]
## ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.042.png)<a name="_page9_x33.00_y50.92"></a> FORMAT DU FICHIER DE DEMANDE D’IMPORT ![ref3]![ref2]
Le format du XML à déposer dans Import\Request est le suivant :  

<?xml version="1.0" encoding="UTF-8" standalone="yes"?> ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.043.png)

<ImportRequest> 

`  `<Device Name="EQUI1" Pin="-p1 -p2 " Model="Model\_HTTPREST"> 

`    `<DeviceParameters Address="EQUI1" /> 

`    `<DeviceCall> ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.044.png)

`      `<Call Kind="NULL" Address="" /> ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.045.png)

`    `</DeviceCall> 

`    `<Import Tool="CSVImport" PathFile="chemin complet du fichier de configuration" /> ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.046.png)

`  `</Device> 

</ImportRequest> 

Les différents paramètres à configurer sont : 

- **Device Name : Mnémonique équipement que prendra l’équipement dans le serveur DEVIO.**  
- **Device Model : le Modèle d’équipement devra correspondre à celui de la base de données DEVIO,** 
- **DeviceParameters Address : L’adresse de l’équipement.** 
- **Import Tool : Il doit contenir la clé CSVImport utile au décodage du fichier d’import.** 
- **Import PathFile : chemin complet du fichier contenant la configuration (voir document : Format d'import générique.pdf). ![ref1]**
## ![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.047.png)<a name="_page10_x33.00_y50.92"></a> FICHIER DE CONFIGURATION ![ref3]![ref2]
Le format du fichier pour l’import de type CSVImport est décrit dans le document Format d'import générique.pdf. 

- **Exemple :** 

Première ligne :  BlocName;BlocAddress;BlocAccess;Name;Address;Format;Element;Size;Access;Parameters;Description;Historical;His toParam;Periodicity;HistoPeriod 

Lignes suivantes : 

Bloc;Bloc;RW;DO1;41;bool;;;RW;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;DO2;42;bool;;;RW;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;DO3;43;bool;;;RW;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;DO4;44;bool;;;RW;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;CAPTEUR1;01;double;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;CAPTEUR2;02;double;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;CAPTEUR3;03;double;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;CAPTEUR4;04;double;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;CAPTEUR5;05;double;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;CAPTEUR6;06;double;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;CAPTEUR7;07;double;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;CAPTEUR8;08;double;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;CPT1;09;int;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;CPT2;10;int;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;DI1;11;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;DI2;12;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_E1;21;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_E2;22;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_E3;23;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_E4;24;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_E5;25;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_E6;26;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_E7;27;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_E8;28;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_E9;29;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_E10;30;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_voieA;31;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_voieB;32;bool;;;R;;;1;-ALARMS;0;1000 Bloc;Bloc;RW;Default\_Vigionella;33;bool;;;R;;;1;-ALARMS;0;1000 

Bloc;Bloc;RW;REFRESH;100;bool;;;RW;;;;;0;1000 ![ref1]
Ce document est la propriété de Technilog ; il ne peut être ni communiqué à des tiers, ni reproduit sans l’autorisation  **Page | **11**![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.048.png)![](Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.049.png)**                     V1.0 préalable écrite de Technilog et son contenu ne peut être divulgué

[ref1]: Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.016.png
[ref2]: Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.017.png
[ref3]: Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.029.png
[ref4]: Aspose.Words.3fcbd23c-4987-4ad1-a31d-188714fd2a10.036.png
