### Release Notes

##Revision: 15312

**Date**: mercredi 19 mars 2025 09:51:33  
**Message**:
Merged ##Revision(s) 15026 from branches/Vigilia:
IE DynaSAM: mise à jour doc pour le nouveau streaming
........

----
##Revision: 15310

**Date**: mercredi 19 mars 2025 09:14:41  
**Message**:
IE VT: règle adressage des fichiers CASIP (adresse équipement_timestamp avec ms)

----
##Revision: 15308

**Date**: mardi 18 mars 2025 13:31:03  
**Message**:
IE VT: 
traitement de nouveau fichier au format .dat (Casip) via API REST - sans sauvegarde de fichier

----
##Revision: 15306

**Date**: mardi 18 mars 2025 12:33:03   
**Message**:
IE VT: 
- traitement des fichier CASIP via l'API REST
- ajout paramètre IE -FM (Folder monitoring), pour la surveillance des fichiers transférées par l'API REST
- MaJ docs

DevIO.Studio:
- Ajout options de l'IE VT



----
##Revision: 15304

**Date**: lundi 17 mars 2025 16:46:56  
**Message**:
IE VT: 
traitement de nouveau fichier au format .dat (Casip) - remonté des donnée en non sollicité
(Adresse équipement = nom du fichier, adresse du bloc = DATA)
----
##Revision: 15303

**Date**: lundi 17 mars 2025 14:46:02   
**Message**:
IE VT: 
traitement de nouveau fichier au format .dat (Casip)

----
##Revision: 15300

**Date**: lundi 17 mars 2025 09:51:11   
**Message**:
IE OPC UA Client: DevIOTime* => DevIOTime
----
##Revision: 15298

**Date**: lundi 17 mars 2025 09:11:00   
**Message**:
IE DNP3: 
- Gestion des sessions DNP3 aux connexions des équipements

----
##Revision: 15293

**Date**: jeudi 13 mars 2025 16:46:25   
**Message**:
IE DNP3: FLAG HISTORICAL pour les liens historiques (IHDC)
----
##Revision: 15291

**Date**: jeudi 13 mars 2025 15:56:02   
**Message**:
IE DNP3: 
- correction DNPDEFS_CROB_CTRL_PAIRED_TRIP/CLOSE values
- modification type (AO) et qualifier (AO/CRBO) (option IE à ajouter pour le qualifier des consignes)
----
##Revision: 15289

**Date**: jeudi 13 mars 2025 14:28:22   
**Message**:
IE TRSII: Correction statut d'équipement si WantToStopOrStopped
----
##Revision: 15287

**Date**: jeudi 13 mars 2025 12:48:32   
**Message**:
IE DNP3: 
- Option IE -FDO (Force Discover Output) pour auto découvrir les consignes dans des blocs séparer.
- Option data -NULL pour CROB_CTRL_NUL.
- Option data -SL (Select) -> par défaut DIRECT_OPERATE.
- Gestion de la connexion des équipements si session déjà ouverte mais statu OFFLINE 5session ouverte au démarrage de l'IE)

DevIO.Studio:
- Ajout options de l'IE DNP3

----
##Revision: 15286

**Date**: mardi 11 mars 2025 09:40:03   
**Message**:
IE DNP3: 
- Déconnexion des équipements sur réception de statu OFFLINE si mode non évènementielle
DevIO.Studio:
- Ajout options de l'IE DNP3
----
##Revision: 15269

**Date**: vendredi 21 février 2025 19:11:28   
**Message**:
Thingworx Server: paramètres XML connectRetries et connectTimeout pour la fonction de connexion twApi_Connect
----
##Revision: 15264

**Date**: vendredi 21 février 2025 13:16:50   
**Message**:
IE SIGFOX V2:Upcoming API change (May 2025)
----
##Revision: 15263

**Date**: vendredi 21 février 2025 12:19:44   
**Message**:
Merged ##Revision(s) 12810 from branches/Next/13:
IETRSII: sauvegarde pour évolution CV-359 - Wit : intégration de la gamme REDY
gestion de -MAXR -MAXT pour gérer le nombre de ressource et de trace à auto découvrir (valable pour EASY et REDY)

........

----
##Revision: 15262

**Date**: jeudi 20 février 2025 19:29:22   
**Message**:
Thingworx Server: positionner la persistance par twOfflineMsgStore_Initialize
----
##Revision: 15255

**Date**: mercredi 19 février 2025 13:21:55   
**Message**:
IoTHubServer:
- nettoyage du path pour les variables
- Ignorer l'utilisation de RetryPolicyType Enum (This enum has been deprecated. Please use Microsoft.Azure.Devices.Client.SetRetryPolicy(IRetryPolicy retryPolicy) instead.)
- MaJ docs


----
##Revision: 15253

**Date**: mercredi 19 février 2025 08:30:53   
**Message**:
Merged ##Revision(s) 15245 from branches/Next/13:
IoT decoder NEXELEC : Mise en place de la mise à échelle de la période des données historisées (suite ou mise à jour Décodeur Nexelec)
........

----
##Revision: 15246

**Date**: mardi 18 février 2025 14:52:41   
**Message**:
IoTHubServer:
Mise à niveau avec MqttServer -> catch exception (qui ne devrait pas arriver) quand la chaine est vide
----
##Revision: 15241

**Date**: jeudi 13 février 2025 16:38:45   
**Message**:
Merged ##Revision(s) 15220 from branches/Next/13:
IE Bacnet: force la connexion non sollicitée -FUAC (Force Unsol Alarm Cnx) -> en absence de l'option -NOUAH, la remonté d'alarme devrais fonctionner sans problème.

........

----
##Revision: 15221

**Date**: mercredi 5 février 2025 14:09:39   
**Message**:
IE OPC UA Client: 
POLLING des données -> option -READ
Correction lecture des données type UINT64 et INT64 (concerne seulement 17.5)
Renommée certains paramètres
----
##Revision: 15218

**Date**: lundi 3 février 2025 09:56:42   
**Message**:
IE DNP3: 
changement Type de record (MEASURE)
ajustement mnémoniques des données du bloc EVENT
Mise en place de la famille 255 par défaut, sinon option IE pour annulé l'ajout
----
##Revision: 15214

**Date**: jeudi 30 janvier 2025 13:47:51   
**Message**:
Kit values: support LONG & ULONG 64
----
##Revision: 15209

**Date**: mardi 28 janvier 2025 12:08:08   
**Message**:
IE DNP3: correction lancement de l'IE en absence de l'option -EQS
----
##Revision: 15201

**Date**: jeudi 23 janvier 2025 12:08:22   
**Message**:
Merged ##Revision(s) 15200 from branches/Next/13:
DevIOIESigfoxV2: correction exception sur le variable duplicates (seulement pour les appareils avec option de contrat MÉTADONNÉES RÉSEAU)
........

----
##Revision: 15197

**Date**: jeudi 23 janvier 2025 10:42:30   
**Message**:
Version DEVIO: alignement de la version avec le numéro de la branche Next
----
##Revision: 15189

**Date**: mardi 21 janvier 2025 14:45:10   
**Message**:
IoT decoder Kamstrup :ajout ERROR FLAGS BITS POUR Cmi4140 {1 ... 8}
----
##Revision: 15177

**Date**: jeudi 16 janvier 2025 11:24:34   
**Message**:
IE Open Protocol: fichier de ressources avec le numéro de version produit
----
##Revision: 15175

**Date**: mercredi 15 janvier 2025 12:51:38   
**Message**:
Merged ##Revision(s) 15172 from branches/elyo_histo_alarmes:
IoT decoder ADEUNIS : Correction erreur compilation

........

----
##Revision: 15170

**Date**: mercredi 15 janvier 2025 11:05:01   
**Message**:
Merged ##Revision(s) 14332 from branches/Next/13:
IE TRSII: les trames RTC peuvent arriver pendant longtemps. On relance le timer tant qu'on reçoit quelque chose
........

----
##Revision: 15167

**Date**: mardi 14 janvier 2025 15:29:31   
**Message**:
IoT decoder ADEUNIS : 
- ajout nouveau format pour le modèle de décodage ADEUNIS-TIC
- gestion des horodatage pour compteur PME-PMI
----
##Revision: 15163

**Date**: mercredi 8 janvier 2025 16:42:42   
**Message**:
IE OPC UA Client: ajout catch exception pour le browse
----
##Revision: 15149

**Date**: lundi 6 janvier 2025 11:16:23   
**Message**:
IE TorqBee: correction action connect SOLLICITED CNX
----
