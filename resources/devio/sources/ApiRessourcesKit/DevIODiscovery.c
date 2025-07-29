/******************************************************************************/
//
// NOM DU FICHIER: DevIODiscovery.c			
//								
//   COMMENTAIRES:				
//
//	Fonctions de traitement des requêtes d'autodécouvertes :
//  PDEVIO_SRV_EQUIPMENT_DISCOVERY			psReqEquipmentDiscovery
//	PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS	psReqDiscoveryObjects
//	
//	API pour les interfaces équipements.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			03/09/2007
//
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_KIT_

#define INCL_BASE

#include <windows.h>	       // déclarations 
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"
#include "DevIOKitinternal.h"

#include "DevIOdbmanagement.h"

#define DEVIO_SRV_MAX_DISCOVERY_OBJECTS	3	// Nb entités par requêtes d'auto décuverte.

#define DEVIO_SRV_MAX_DISCOVERY_REQUEST	256 // 256 autodécouvertes simultanées possibles

PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS apsReqDiscoveryList[DEVIO_SRV_MAX_DISCOVERY_REQUEST];

typedef struct s_DEVIO_DISCOVERY_INTERNAL_HANDLE{
	USHORT usIndexInReqDiscoveryList;
	USHORT usObjectType;
	union u_Object{
		_DEVIO_EQUIPMENT		sEquipment;
		_DEVIO_BLOC				sBloc;
		_DEVIO_DATA				sData;
		_DEVIO_HISTORICAL_DATA	sHistorical;
		_DEVIO_FILE_DATA		sFile;
	}uObject;
}DEVIO_DISCOVERY_INTERNAL_HANDLE,*PDEVIO_DISCOVERY_INTERNAL_HANDLE;

/* Les fonctions sont appelées suivant la chronologie suivantes (le protocole les appelle donc soit
 au fil de l'eau de l'auto découverte, soit après lecture complète de la configuration, 
 suivant les possibilités offertes....


Début de Création de l'équipement 
		Pour Chaque bloc d'information découverts dans l'équipement :
			Début de Création d'un bloc d'E/S
				Pour chaque E/S du bloc découvertes:		
					Création de l'E/S 
					Fin de Création d l'E/S
			Fin de Création du bloc d'E/S
		
		Pour chaque E/S découverte, non attachée à un bloc :
			Création de l'E/S
			Fin de Création de l'E/S

		Pour chaque Historique  :
			Début de Création de l'Historique 
				Pour chaque E/S associée à l'historique 
						Création du lien E/S
			Fin de Création de l'Historique 

		Pour chaque Fichier (programme horaire) :
			Création du fichier.
				Début de Création de la description du contenu du fichier
			Pour toute la description du contenu du fichier
				Création d'une description de contenu
			Fin de Création de la description du contenu du fichier 

		Fin de Création du fichier
Fin de Création de l'équipement


Exemple:

  usErreur = DevIOStartDiscovery(pReqEquipmentDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								
								  DEVIO_EQUIPMENT,		// Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
								  DEVIO_OK,		// code d'erreur DEVIO associé à la découverte de la présente entité	
								  &sParameters, // la structure sParameters.sEquipement a été renseignées pour les champs découverts...
								  3,			// trois autres paramètres découverts
								  asDevIOOthersParameters, // tableaux des trois paramètres découverts
								  &HandleEquipementDiscovery
								  );									


   if(!usErreur)
   {
			....

			usErreur = DevIOStartDiscovery(HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								
								  DEVIO_BLOC,		// Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
								  DEVIO_OK,		// code d'erreur DEVIO associé à la découverte de la présente entité	
								  &sParameters, // la structure sParameters.sBloc a été renseignées pour les champs découverts...
								  0,			// trois autres paramètres découverts
								  NULL,			// pas d'autres paramètres découverts
								  &HandleBlocDiscovery
								  );									
	
		    if(!usErreur)
		    {
				....

				usErreur = DevIOStopDiscovery(HandleBlocDiscovery);
			}

			...

		usErreur = DevIOStopDiscovery(HandleEquipementDiscovery);
   }
};

*/

VOID DevIOReallocVirtualHandle(PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psLastReqDiscoveryObjects,
							   PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psNewReqDiscoveryObjects)
{
USHORT usCmpVirtualHandle;

	for(usCmpVirtualHandle = 0 ; usCmpVirtualHandle < DEVIO_SRV_MAX_DISCOVERY_REQUEST ; usCmpVirtualHandle++)
	{
		if( apsReqDiscoveryList[usCmpVirtualHandle] == psLastReqDiscoveryObjects)
		{
			apsReqDiscoveryList[usCmpVirtualHandle] = psNewReqDiscoveryObjects;
			break;
		}
	}
}

VOID	DevIOFreeVirtualhandle(PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn)
{
	DevIOMemFree((PCHAR)apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList]);
	
	apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList] = NULL ;
}


USHORT DevIOGetVirtualHandle(PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects)
{
USHORT usVirtualHandle = DEVIO_UNSIGNIFIANT_S;
USHORT usCmpVirtualHandle;

	for(usCmpVirtualHandle = 0 ; usCmpVirtualHandle < DEVIO_SRV_MAX_DISCOVERY_REQUEST ; usCmpVirtualHandle++)
	{
		if( apsReqDiscoveryList[usCmpVirtualHandle] == psReqDiscoveryObjects )
		{
			// La requête existe ..
			usVirtualHandle = usCmpVirtualHandle;
			break;
		}
	}

	if(usVirtualHandle == DEVIO_UNSIGNIFIANT_S)
	{
		for(usCmpVirtualHandle = 0 ; usCmpVirtualHandle < DEVIO_SRV_MAX_DISCOVERY_REQUEST ; usCmpVirtualHandle++)
		{
			if( apsReqDiscoveryList[usCmpVirtualHandle] == NULL)
			{
				// place libre => on prend ..
				usVirtualHandle = usCmpVirtualHandle;
				apsReqDiscoveryList[usCmpVirtualHandle] = psReqDiscoveryObjects ;
				break;
			}
		}
	}

return(usVirtualHandle);
}

USHORT	DevIOReqAddParameters(PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS *ppsReqDiscoveryObjects, 
							  USHORT usNumberOfOthersParameters,
							  PDEVIO_DISCOVERY_OTHERS_PARAMETERS psOthersParameters)
{
USHORT  usErreur = DEVIO_OK;
SIZE_T   ulTotalSizeValue= 0L;
ULONG   ulSizeNeeded;
PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters;
PCHAR   pcValue;
USHORT usCmp;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psNewReqDiscoveryObjects;

	if(usNumberOfOthersParameters)
	{
		for(usCmp = 0 ; usCmp < usNumberOfOthersParameters ; usCmp++)
		{
			if(psOthersParameters[usCmp].pszValue)
			{
				// taille totale des caractères + '/0'
				ulTotalSizeValue += strlen(psOthersParameters[usCmp].pszValue) + 1;
			}
			else
			{
				usErreur = DEVIO_BAD_PARAMETERS ;
				break;
			}
		}

		if(!usErreur && ulTotalSizeValue)
		{
			// réallouer pour stocker tous les paramètres :
			// un ID, un pointeur sur valeur et une chaîne ASCII variable pour chaque paramètre
			ulSizeNeeded = (sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS) *  usNumberOfOthersParameters) 
												+	ulTotalSizeValue;

			psNewReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOMemReAlloc(*ppsReqDiscoveryObjects,
													(*ppsReqDiscoveryObjects)->ulSize + ulSizeNeeded);

			if(psNewReqDiscoveryObjects)
			{
				DevIOReallocVirtualHandle(*ppsReqDiscoveryObjects,psNewReqDiscoveryObjects); 

				// Ajouter les paramètres en fin de la requête actuelle
				psParameters = ((PDEVIO_DISCOVERY_OTHERS_PARAMETERS)((PBYTE)(psNewReqDiscoveryObjects) 
																	+ psNewReqDiscoveryObjects->ulSize) );
				
				// les valeurs sont stockées à la suite du tableau de structure PDEVIO_DISCOVERY_OTHERS_PARAMETERS
				pcValue = (PCHAR)(&psParameters[usNumberOfOthersParameters]);

				for(usCmp = 0 ; usCmp < usNumberOfOthersParameters ; usCmp++)
				{
					psParameters[usCmp].usID     = psOthersParameters[usCmp].usID;
					psParameters[usCmp].pszValue = pcValue;
					strcpy((PCHAR)psParameters[usCmp].pszValue,psOthersParameters[usCmp].pszValue);
					pcValue += strlen(psOthersParameters[usCmp].pszValue)+1 ; // ne pas oublier le '/0'
				}

				psNewReqDiscoveryObjects->ulSize += ulSizeNeeded ;
				*ppsReqDiscoveryObjects = psNewReqDiscoveryObjects ;
			}
		}
	}

return(usErreur);
}

PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS DevIOReqDiscoveryRealloc(PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscovery, ULONG ulSize)
{
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psNewReqDiscoveryObjects;
	
	psNewReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOMemReAlloc(
								psReqDiscovery,  ulSize );

	DevIOReallocVirtualHandle(psReqDiscovery,  psNewReqDiscoveryObjects); 
	
return(psNewReqDiscoveryObjects);
}

USHORT DevIOReqDiscoverySendAlloc(PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS *ppsReqDiscovery)
{
USHORT usErreur = DEVIO_SYSTEM_ERROR;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psNewReqDiscovery;
ULONG ulReqSize;

	// la fonction vérifie si le nombre maximal d'objets de la requête est atteint : la requête est transmise 
	// au serveur puis réinitialiser dans ce cas.

	if((*ppsReqDiscovery)->usNumberOfObjects >= DEVIO_SRV_MAX_DISCOVERY_OBJECTS)
	{
		DevIOGetTime(&(*ppsReqDiscovery)->sHeader.sTimeResponse);
		// on émet la requête vers le serveur
		usErreur = DevIOReqSend(pszDevIONameServeurKit,
								DEVIO_RID_DISCOVERY_RECORD,
								*ppsReqDiscovery ,
								(USHORT)(*ppsReqDiscovery)->ulSize,
								DEVIO_PRIORITY_MIDLE_LOW );

		if(!usErreur)
		{
			// on crée une nouvelle requête initiale.
			// taille de la requête à allouer..
			ulReqSize = sizeof(DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS) + 
  			  (DEVIO_SRV_MAX_DISCOVERY_OBJECTS * sizeof(DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT)) ;  // N sObjets[]

			psNewReqDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOMemAlloc( ulReqSize);

			if(psNewReqDiscovery)
			{
				// au début, il n'y avait rien... et dieu créa etc etc..
				psNewReqDiscovery->usNumberOfObjects = 0 ;

				// lors du démarrage de l'auto découverte d'un équipement, le "HandleIn" est l'adresse
				// de la requête de demande d'auto découverte, issue du serveur...
				// les paramètres de la demande sont transmis à chaque paquet d'objets découverts
				psNewReqDiscovery->sDiscovery = (*ppsReqDiscovery)->sDiscovery;
				psNewReqDiscovery->psDiscovery = (*ppsReqDiscovery)->psDiscovery; // pour désalloc en fin d'auto découverte

				psNewReqDiscovery->ulSize = ulReqSize ;

				DevIOReallocVirtualHandle(*ppsReqDiscovery,	   psNewReqDiscovery); 

				// on désalloue la requête précédente, transmise au serveur
				DevIOMemFree((PCHAR)*ppsReqDiscovery);

				*ppsReqDiscovery = psNewReqDiscovery;
			}
		}
	}
	else
	{
		usErreur = DEVIO_OK ;
	}

return(usErreur);
}

DEVIO_KIT USHORT DevIOStartDayTimeDiscovery(PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn, // requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								  _PDEVIO_DAY_TIME_DATA					psDayTime,	// structure DB Devio renseignés pour les champs découverts..
								  USHORT								usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
								  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
								  PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut					// Handle de session d'auto découverte de l'entité
								  )
{
USHORT usErreur;
ULONG ulReqSize;
_PDEVIO_DAY_TIME_DATA psReqDayTime ;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects;

	// la requête a été allouée précédemment 
	psReqDiscoveryObjects = apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList];

	// la requête a été allouée précédemment 

	// on test s'il faut transmettre la requête et on réinitialise cette dernière si nécessaire
	// En effet les entités découvertes sont transmises par paquets au serveur
	usErreur = DevIOReqDiscoverySendAlloc(&psReqDiscoveryObjects);

	if(!usErreur)
	{
		ulReqSize = psReqDiscoveryObjects->ulSize ;

		// on poursuit l'auto découverte.
		// on alloue pour la structure équipement
		psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOReqDiscoveryRealloc(
					psReqDiscoveryObjects,  ulReqSize +  sizeof(_DEVIO_DAY_TIME_DATA) );

		if(psReqDiscoveryObjects)
		{
			// 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = DEVIO_NO_FLAG ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usObjectType  = DEVIO_DATA_DAY_TIME ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStartStop   = DEVIO_STOP ;
			
			// on stocke la structure EQUIPMENT à la suite du message.
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructDB = ulReqSize ;
			psReqDayTime = (_PDEVIO_DAY_TIME_DATA)((PCHAR)psReqDiscoveryObjects + ulReqSize) ;
			*psReqDayTime = *psDayTime ;

			// mémoriser la taille de la requête actuelle
			ulReqSize += sizeof(_DEVIO_DAY_TIME_DATA) ;

			psReqDiscoveryObjects->ulSize = ulReqSize ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usNumberOfOthersParameters =
													usNumberOfOthersParameters ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructParameters = 
				psReqDiscoveryObjects->ulSize;

			// ajouter les paramètres à la suite et mettre à jour la taille de la requête résultante
			// la requête est réalouée dynamiquement
			DevIOReqAddParameters(&psReqDiscoveryObjects, 
								  usNumberOfOthersParameters,psOthersParameters);

			// un objet dans la requête = l'équipement
			psReqDiscoveryObjects->usNumberOfObjects += 1 ;

			phHandleOut = (PVOID)psReqDiscoveryObjects;
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}


USHORT DevIOStartHistoricalLinkDiscovery(PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn,
										   _PDEVIO_HISTORICAL_LINK psHistoricalLink,
										  USHORT								usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
										  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
										  PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut,					// Handle de session d'auto découverte de l'entité
										  ULONG	ulInfoFlags)

{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
_PDEVIO_HISTORICAL_LINK psReqLink;
ULONG ulReqSize;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects;

	// la requête a été allouée précédemment 
	psReqDiscoveryObjects = apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList];

	// la requête a été allouée précédemment 

	// on test s'il faut transmettre la requête et on réinitialise cette dernière si nécessaire
	// En effet les entités découvertes sont transmises par paquets au serveur
	usErreur = DevIOReqDiscoverySendAlloc(&psReqDiscoveryObjects);

	if(!usErreur)
	{
		ulReqSize = psReqDiscoveryObjects->ulSize ;

		// on poursuit l'auto découverte.
		// on alloue pour la structure équipement
		psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOReqDiscoveryRealloc(
					psReqDiscoveryObjects,  ulReqSize +  sizeof(_DEVIO_HISTORICAL_LINK) );

		if(psReqDiscoveryObjects)
		{
			// 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = ulInfoFlags ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usObjectType  = DEVIO_LINK_HISTORICAL ;
			// un lien est directement découvert, sans entité hierarchiquement inférieur à venir
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStartStop   = DEVIO_STOP ;
			
			// on stocke la structure EQUIPMENT à la suite du message.
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructDB = ulReqSize ;
			psReqLink = (_PDEVIO_HISTORICAL_LINK)((PCHAR)psReqDiscoveryObjects + ulReqSize) ;
			*psReqLink = *psHistoricalLink;

			// passer en nom long, minimum Equipement:IO
			if(!psHistoricalLink->bLongName)
			{
				sprintf(psReqLink->aucName,"%s%c%s",
						psReqDiscoveryObjects->sDiscovery.sHeader.sPassport.sId.aucName,
						DEVIO_LONG_NAME_SEPARATION_CHAR,psHistoricalLink->aucName);
			}

			// mémoriser la taille de la requête actuelle
			ulReqSize += sizeof(_DEVIO_HISTORICAL_LINK) ;

			psReqDiscoveryObjects->ulSize = ulReqSize ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usNumberOfOthersParameters =
													usNumberOfOthersParameters ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructParameters = 
				psReqDiscoveryObjects->ulSize;

			// ajouter les paramètres à la suite et mettre à jour la taille de la requête résultante
			// la requête est réalouée dynamiquement
			DevIOReqAddParameters(&psReqDiscoveryObjects, 
								  usNumberOfOthersParameters,psOthersParameters);

			// un objet dans la requête = l'équipement
			psReqDiscoveryObjects->usNumberOfObjects += 1 ;

			phHandleOut = NULL;
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

USHORT DevIODiscoveryGetObjectType(DEVIO_DISCOVERY_OBJECT_HANDLE hHandleIn)
{
PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn;

	phHandleIn = (PDEVIO_DISCOVERY_INTERNAL_HANDLE)hHandleIn;

return(phHandleIn->usObjectType);
}

USHORT DevIOStopEquipmentDiscovery(PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn,
								   USHORT usState,INT iFreeCodification)
{
USHORT usErreur;
ULONG ulReqSize;
_PDEVIO_EQUIPMENT psReqEquipment ;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects;
	// la requête a été allouée précédemment 
	psReqDiscoveryObjects = apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList];

	// on test s'il faut transmettre la requête et on réinitialise cette dernière si nécessaire
	// En effet les entités découvertes sont transmises par paquets au serveur
	usErreur = DevIOReqDiscoverySendAlloc(&psReqDiscoveryObjects);

	if(!usErreur)
	{
		ulReqSize = psReqDiscoveryObjects->ulSize ;

		// on poursuit l'auto découverte.
		// on alloue pour la structure équipement
		psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOReqDiscoveryRealloc(
					psReqDiscoveryObjects,  ulReqSize +  sizeof(_DEVIO_EQUIPMENT) );

		if(psReqDiscoveryObjects)
		{
			// 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = DEVIO_NO_FLAG ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usObjectType  = DEVIO_EQUIPMENT ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStartStop   = DEVIO_STOP ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStatus = usState;

			// on stocke la structure 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructDB = ulReqSize ;
			
			psReqEquipment = (_PDEVIO_EQUIPMENT)((PCHAR)psReqDiscoveryObjects + ulReqSize) ;
			*psReqEquipment =  phHandleIn->uObject.sEquipment ;

			// mémoriser la taille de la requête actuelle
			ulReqSize += sizeof(_DEVIO_EQUIPMENT) ;

			psReqDiscoveryObjects->ulSize = ulReqSize ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usNumberOfOthersParameters = 0 ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructParameters = 0 ; 

			// un objet dans la requête = l'équipement
			psReqDiscoveryObjects->usNumberOfObjects += 1 ;

			DevIOGetTime(&psReqDiscoveryObjects->sHeader.sTimeResponse);

			// transmettre la requête de décuverte des entités découvertes...
			// on émet la requête vers le serveur
			usErreur = DevIOReqSend(pszDevIONameServeurKit,
								DEVIO_RID_DISCOVERY_RECORD,
								psReqDiscoveryObjects ,
								(USHORT)(psReqDiscoveryObjects->ulSize),
								DEVIO_PRIORITY_MIDLE_LOW );

			DevIOFreeVirtualhandle(phHandleIn);

			DevIOMemFree((PCHAR)phHandleIn);
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}


USHORT DevIOStopHistoricalDiscovery(PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn,
								   USHORT usState,INT iFreeCodification)
{
USHORT usErreur;
ULONG ulReqSize;
_PDEVIO_HISTORICAL_DATA psReqHistorical ;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects;
	// la requête a été allouée précédemment 
	psReqDiscoveryObjects = apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList];

	// on test s'il faut transmettre la requête et on réinitialise cette dernière si nécessaire
	// En effet les entités découvertes sont transmises par paquets au serveur
	usErreur = DevIOReqDiscoverySendAlloc(&psReqDiscoveryObjects);

	if(!usErreur)
	{
		ulReqSize = psReqDiscoveryObjects->ulSize ;

		// on poursuit l'auto découverte.
		// on alloue pour la structure équipement
		psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOReqDiscoveryRealloc(
					psReqDiscoveryObjects,  ulReqSize +  sizeof(_DEVIO_HISTORICAL_DATA) );

		if(psReqDiscoveryObjects)
		{
			// 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = DEVIO_NO_FLAG ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usObjectType  = DEVIO_DATA_HISTORICAL ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStartStop   = DEVIO_STOP ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStatus = usState;

			// on stocke la structure 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructDB = ulReqSize ;
			
			psReqHistorical = (_PDEVIO_HISTORICAL_DATA)((PCHAR)psReqDiscoveryObjects + ulReqSize) ;
			*psReqHistorical =  phHandleIn->uObject.sHistorical ;

			// mémoriser la taille de la requête actuelle
			ulReqSize += sizeof(_DEVIO_HISTORICAL_DATA) ;

			psReqDiscoveryObjects->ulSize = ulReqSize ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usNumberOfOthersParameters = 0 ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructParameters = 0 ; 

			// un objet dans la requête = l'équipement
			psReqDiscoveryObjects->usNumberOfObjects += 1 ;

			DevIOMemFree((PCHAR)phHandleIn);
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}


DEVIO_KIT USHORT DevIOStartHistoricalDiscovery(PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn,
								  _PDEVIO_HISTORICAL_DATA				psHistorical,	// structure DB Devio renseignés pour les champs découverts..
								  USHORT								usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
								  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
								  PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut					// Handle de session d'auto découverte de l'entité
								  )
{
USHORT usErreur;
ULONG ulReqSize;
_PDEVIO_HISTORICAL_DATA psReqHistorical ;
PDEVIO_DISCOVERY_INTERNAL_HANDLE psDiscoveryHandle;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects;

	// la requête a été allouée précédemment 
	psReqDiscoveryObjects = apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList];

	// on test s'il faut transmettre la requête et on réinitialise cette dernière si nécessaire
	// En effet les entités découvertes sont transmises par paquets au serveur
	usErreur = DevIOReqDiscoverySendAlloc(&psReqDiscoveryObjects);

	if(!usErreur)
	{
		ulReqSize = psReqDiscoveryObjects->ulSize ;

		// on poursuit l'auto découverte.
		// on alloue pour la structure équipement
		psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOReqDiscoveryRealloc(
					psReqDiscoveryObjects,  ulReqSize +  sizeof(_DEVIO_HISTORICAL_DATA) );

		if(psReqDiscoveryObjects)
		{
			// 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = DEVIO_NO_FLAG ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usObjectType  = DEVIO_DATA_HISTORICAL ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStartStop   = DEVIO_START ;
			
			// on stocke la structure EQUIPMENT à la suite du message.
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructDB = ulReqSize ;
			psReqHistorical = (_PDEVIO_HISTORICAL_DATA)((PCHAR)psReqDiscoveryObjects + ulReqSize) ;
			*psReqHistorical = *psHistorical ;

			// mémoriser la taille de la requête actuelle
			ulReqSize += sizeof(_DEVIO_HISTORICAL_DATA) ;

			psReqDiscoveryObjects->ulSize = ulReqSize ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usNumberOfOthersParameters =
													usNumberOfOthersParameters ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructParameters = 
				psReqDiscoveryObjects->ulSize;

			// ajouter les paramètres à la suite et mettre à jour la taille de la requête résultante
			// la requête est réalouée dynamiquement
			DevIOReqAddParameters(&psReqDiscoveryObjects, 
								  usNumberOfOthersParameters,psOthersParameters);

			// un objet dans la requête = l'équipement
			psReqDiscoveryObjects->usNumberOfObjects += 1 ;

			psDiscoveryHandle = (PDEVIO_DISCOVERY_INTERNAL_HANDLE)DevIOMemAlloc(sizeof(DEVIO_DISCOVERY_INTERNAL_HANDLE));
				
			if(psDiscoveryHandle)
			{
				psDiscoveryHandle->usIndexInReqDiscoveryList = DevIOGetVirtualHandle(psReqDiscoveryObjects);

				psDiscoveryHandle->usObjectType = DEVIO_DATA_HISTORICAL;
				psDiscoveryHandle->uObject.sHistorical = *psHistorical ;

				*phHandleOut = (PVOID)psDiscoveryHandle;
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

DEVIO_KIT USHORT DevIOStartFileDiscovery(PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn, // requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								  _PDEVIO_FILE_DATA						psFile,	// structure DB Devio renseignés pour les champs découverts..
								  USHORT								usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
								  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
								  PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut					// Handle de session d'auto découverte de l'entité
								  )
{
USHORT usErreur;
ULONG ulReqSize;
_PDEVIO_FILE_DATA psReqFile ;
PDEVIO_DISCOVERY_INTERNAL_HANDLE psDiscoveryHandle;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects;

	// la requête a été allouée précédemment 
	psReqDiscoveryObjects = apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList];

	// la requête a été allouée précédemment 

	// on test s'il faut transmettre la requête et on réinitialise cette dernière si nécessaire
	// En effet les entités découvertes sont transmises par paquets au serveur
	usErreur = DevIOReqDiscoverySendAlloc(&psReqDiscoveryObjects);

	if(!usErreur)
	{
		ulReqSize = psReqDiscoveryObjects->ulSize ;

		// on poursuit l'auto découverte.
		// on alloue pour la structure équipement
		psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOReqDiscoveryRealloc(
					psReqDiscoveryObjects,  ulReqSize +  sizeof(_DEVIO_FILE_DATA) );

		if(psReqDiscoveryObjects)
		{
			// 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = DEVIO_NO_FLAG ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usObjectType  = DEVIO_DATA_FILE ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStartStop   = DEVIO_START ;
			
			// on stocke la structure EQUIPMENT à la suite du message.
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructDB = ulReqSize ;
			psReqFile = (_PDEVIO_FILE_DATA)((PCHAR)psReqDiscoveryObjects + ulReqSize) ;
			*psReqFile = *psFile ;

			// mémoriser la taille de la requête actuelle
			ulReqSize += sizeof(_DEVIO_FILE_DATA) ;

			psReqDiscoveryObjects->ulSize = ulReqSize ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usNumberOfOthersParameters =
													usNumberOfOthersParameters ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructParameters = 
				psReqDiscoveryObjects->ulSize;

			// ajouter les paramètres à la suite et mettre à jour la taille de la requête résultante
			// la requête est réalouée dynamiquement
			DevIOReqAddParameters(&psReqDiscoveryObjects, 
								  usNumberOfOthersParameters,psOthersParameters);

			// un objet dans la requête = l'équipement
			psReqDiscoveryObjects->usNumberOfObjects += 1 ;

			psDiscoveryHandle = (PDEVIO_DISCOVERY_INTERNAL_HANDLE)DevIOMemAlloc(sizeof(DEVIO_DISCOVERY_INTERNAL_HANDLE));
				
			if(psDiscoveryHandle)
			{
				psDiscoveryHandle->usIndexInReqDiscoveryList = DevIOGetVirtualHandle(psReqDiscoveryObjects);

				psDiscoveryHandle->usObjectType = DEVIO_DATA_FILE;
				psDiscoveryHandle->uObject.sFile = *psFile ;

				*phHandleOut = (PVOID)psDiscoveryHandle;
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

USHORT DevIOStopBlocDiscovery(PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn,
								   USHORT usState,INT iFreeCodification)
{
USHORT usErreur;
ULONG ulReqSize;
_PDEVIO_BLOC psReqBloc ;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects;

	// la requête a été allouée précédemment 
	psReqDiscoveryObjects = apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList];

	// on test s'il faut transmettre la requête et on réinitialise cette dernière si nécessaire
	// En effet les entités découvertes sont transmises par paquets au serveur
	usErreur = DevIOReqDiscoverySendAlloc(&psReqDiscoveryObjects);

	if(!usErreur)
	{
		ulReqSize = psReqDiscoveryObjects->ulSize ;

		// on poursuit l'auto découverte.
		// on alloue pour la structure équipement
		psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOReqDiscoveryRealloc(
					psReqDiscoveryObjects,  ulReqSize +  sizeof(_DEVIO_BLOC) );

		if(psReqDiscoveryObjects)
		{
			// 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = DEVIO_NO_FLAG ; //because fin de bloc 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usObjectType  = DEVIO_BLOC ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStartStop   = DEVIO_STOP ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStatus = usState;

			// on stocke la structure 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructDB = ulReqSize ;
			
			psReqBloc = (_PDEVIO_BLOC)((PCHAR)psReqDiscoveryObjects + ulReqSize) ;
			*psReqBloc =  phHandleIn->uObject.sBloc ;

			// mémoriser la taille de la requête actuelle
			ulReqSize += sizeof(_DEVIO_BLOC) ;

			psReqDiscoveryObjects->ulSize = ulReqSize ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usNumberOfOthersParameters = 0 ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructParameters = 0 ; 

			// un objet dans la requête = l'équipement
			psReqDiscoveryObjects->usNumberOfObjects += 1 ;

			DevIOMemFree((PCHAR)phHandleIn);
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

DEVIO_KIT USHORT DevIOStartBlocDiscovery(PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn, // requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								  _PDEVIO_BLOC							psBloc,	// structure DB Devio renseignés pour les champs découverts..
								  USHORT								usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
								  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
								  PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut,					// Handle de session d'auto découverte de l'entité
								  ULONG									ulInfoFlags)
{
USHORT usErreur;
ULONG ulReqSize;
_PDEVIO_BLOC psReqBloc ;
PDEVIO_DISCOVERY_INTERNAL_HANDLE psDiscoveryHandle;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects;

	// la requête a été allouée précédemment 
	psReqDiscoveryObjects = apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList];

	// la requête a été allouée précédemment 

	// on test s'il faut transmettre la requête et on réinitialise cette dernière si nécessaire
	// En effet les entités découvertes sont transmises par paquets au serveur
	usErreur = DevIOReqDiscoverySendAlloc(&psReqDiscoveryObjects);

	if(!usErreur)
	{
		ulReqSize = psReqDiscoveryObjects->ulSize ;

		// on poursuit l'auto découverte.
		// on alloue pour la structure équipement
		psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOReqDiscoveryRealloc(
					psReqDiscoveryObjects,  ulReqSize +  sizeof(_DEVIO_BLOC) );

		if(psReqDiscoveryObjects)
		{
			// 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = ulInfoFlags ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usObjectType  = DEVIO_BLOC ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStartStop   = DEVIO_START ;
			
			// on stocke la structure EQUIPMENT à la suite du message.
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructDB = ulReqSize ;
			psReqBloc = (_PDEVIO_BLOC)((PCHAR)psReqDiscoveryObjects + ulReqSize) ;
			*psReqBloc = *psBloc ;

			// mémoriser la taille de la requête actuelle
			ulReqSize += sizeof(_DEVIO_BLOC) ;

			psReqDiscoveryObjects->ulSize = ulReqSize ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usNumberOfOthersParameters =
													usNumberOfOthersParameters ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructParameters = 
				psReqDiscoveryObjects->ulSize;

			// ajouter les paramètres à la suite et mettre à jour la taille de la requête résultante
			// la requête est réalouée dynamiquement
			DevIOReqAddParameters(&psReqDiscoveryObjects, 
								  usNumberOfOthersParameters,psOthersParameters);

			// un objet dans la requête = l'équipement
			psReqDiscoveryObjects->usNumberOfObjects += 1 ;

			psDiscoveryHandle = (PDEVIO_DISCOVERY_INTERNAL_HANDLE)DevIOMemAlloc(sizeof(DEVIO_DISCOVERY_INTERNAL_HANDLE));
				
			if(psDiscoveryHandle)
			{
				psDiscoveryHandle->usIndexInReqDiscoveryList = DevIOGetVirtualHandle(psReqDiscoveryObjects);

				psDiscoveryHandle->usObjectType = DEVIO_BLOC;
				psDiscoveryHandle->uObject.sBloc = *psBloc ;

				*phHandleOut = (PVOID)psDiscoveryHandle;
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}


DEVIO_KIT USHORT DevIOStartIODiscovery(PDEVIO_DISCOVERY_INTERNAL_HANDLE phHandleIn, // requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								  enum e_DEVIO_Objects usObjectType,	 // Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
								  _PDEVIO_DATA							psData,	// structure DB Devio renseignés pour les champs découverts..
								  USHORT								usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
								  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
								  PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut,				// Handle de session d'auto découverte de l'entité
								  ULONG	ulInfoFlags)
{
USHORT usErreur;
ULONG ulReqSize;
_PDEVIO_DATA psReqData ;
PDEVIO_DISCOVERY_INTERNAL_HANDLE psDiscoveryHandle;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects;

	// la requête a été allouée précédemment 
	psReqDiscoveryObjects = apsReqDiscoveryList[phHandleIn->usIndexInReqDiscoveryList];

	// on test s'il faut transmettre la requête et on réinitialise cette dernière si nécessaire
	// En effet les entités découvertes sont transmises par paquets au serveur
	usErreur = DevIOReqDiscoverySendAlloc(&psReqDiscoveryObjects);

	if(!usErreur)
	{
		ulReqSize = psReqDiscoveryObjects->ulSize ;

		// on poursuit l'auto découverte.
		// on alloue pour la structure équipement
		psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOReqDiscoveryRealloc(
					psReqDiscoveryObjects,  ulReqSize +  sizeof(_DEVIO_DATA) );

		if(psReqDiscoveryObjects)
		{
			// 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = ulInfoFlags ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usObjectType  = usObjectType ;
			
			// une E/S est  découverte totalement => STOP immédiat...
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStartStop   = DEVIO_STOP ;
			
			// on stocke la structure EQUIPMENT à la suite du message.
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructDB = ulReqSize ;
			psReqData = (_PDEVIO_DATA)((PCHAR)psReqDiscoveryObjects + ulReqSize) ;
			*psReqData = *psData ;

			// mémoriser la taille de la requête actuelle
			ulReqSize += sizeof(_DEVIO_DATA) ;

			psReqDiscoveryObjects->ulSize = ulReqSize ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usNumberOfOthersParameters =
													usNumberOfOthersParameters ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructParameters = 
				psReqDiscoveryObjects->ulSize;

			// ajouter les paramètres à la suite et mettre à jour la taille de la requête résultante
			// la requête est réalouée dynamiquement
			DevIOReqAddParameters(&psReqDiscoveryObjects, 
								  usNumberOfOthersParameters,psOthersParameters);

			// un objet dans la requête = l'équipement
			psReqDiscoveryObjects->usNumberOfObjects += 1 ;

			psDiscoveryHandle = (PDEVIO_DISCOVERY_INTERNAL_HANDLE)DevIOMemAlloc(sizeof(DEVIO_DISCOVERY_INTERNAL_HANDLE));
				
			if(psDiscoveryHandle)
			{
				psDiscoveryHandle->usIndexInReqDiscoveryList = DevIOGetVirtualHandle(psReqDiscoveryObjects);

				psDiscoveryHandle->usObjectType = usObjectType;
				psDiscoveryHandle->uObject.sData = *psData ;

				*phHandleOut = (PVOID)psDiscoveryHandle;
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}


DEVIO_KIT USHORT DevIOStartEquipmentDiscovery(PDEVIO_SRV_EQUIPMENT_DISCOVERY psReqDiscovery, // requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								  _PDEVIO_EQUIPMENT						psEquipment,	// structure DB Devio renseignés pour les champs découverts..
								  USHORT								usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
								  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
								  PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut					// Handle de session d'auto découverte de l'entité
								  )
{
USHORT usErreur=DEVIO_OK;
PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS	psReqDiscoveryObjects;
ULONG ulReqSize;
_PDEVIO_EQUIPMENT psReqEquipment ;
PDEVIO_DISCOVERY_INTERNAL_HANDLE psDiscoveryHandle;


	// la requête PDEVIO_SRV_EQUIPMENT_DISCOVERY contient les références sur l'auto découverte, issues
	// de la DLL source de la demande, pilotée par l'API.

	// le message est construit comme suit:     | ulSize
	//											| sDiscovery (issue de la demande)
	//											| usNumberOfObjects = n  ;
	//											| DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT sObject[0] 
	//											| .....
	//											| DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT sObject[1]
	//										    | DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT sObject[n-1]
	//											|------------------------------------------------
	//											| Struct DBObject[0] = DEVIO_EQUIPMENT, DEVIO_DATA, 
	//											|					 DEVIO_HISTO, DEVIO_FILE
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[0] pour Objet[0]
	//											| ...
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[X] pour Objet[0]
	//											| AsciiValue0
	//											| ...			
	//											| AsciiValueX			
	//                                          |------------------------------------------------
	//											| Struct DBObject[1] = DEVIO_EQUIPMENT, DEVIO_DATA, 
	//											|					 DEVIO_HISTO, DEVIO_FILE
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[0] pour Objet[1]
	//											| ...
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[P] pour Objet[1]
	//											| AsciiValue0
	//											| ...			
	//											| AsciiValueP			

	//                                          |------------------------------------------------
	//											| ...
	//											| ... 	
	//                                          |------------------------------------------------
	//											| Struct DBObject[n-1] = DEVIO_EQUIPMENT, DEVIO_DATA, 
	//											|					 DEVIO_HISTO, DEVIO_FILE
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[Q] pour Objet[n-1]
	//										    | ...
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[Q] pour Objet[n-1]
	//											| AsciiValue0
	//											| ...			
	//											| AsciiValueQ


	// Pensons bien qu'il peut y avoir plusieurs sessions d'autodécouverte en parallèle...
	// la requête contient un nombre non figé d'objets.
	// 
	// taille de la requête à allouer..
	ulReqSize = sizeof(DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS) + 
  	  (DEVIO_SRV_MAX_DISCOVERY_OBJECTS * sizeof(DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT)) ;  // 1 sObjets[]

	psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOMemAlloc( ulReqSize);

	if(psReqDiscoveryObjects)
	{
		// au début, il n'y avait rien... et dieu créa etc etc..
		psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = DEVIO_NO_FLAG ;
		psReqDiscoveryObjects->usNumberOfObjects = 0 ;

		// lors du démarrage de l'auto découverte d'un équipement, le "HandleIn" est l'adresse
		// de la requête de demande d'auto découverte, issue du serveur...
		// les paramètres de la demande sont transmis à chaque paquet d'objets découverts
		psReqDiscoveryObjects->sDiscovery = *psReqDiscovery ;
		psReqDiscoveryObjects->psDiscovery = psReqDiscovery; // pour désalloc en fin d'auto découverte

		// on alloue pour la structure équipement
		psReqDiscoveryObjects = (PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)DevIOMemReAlloc(
										psReqDiscoveryObjects, ulReqSize +  sizeof(_DEVIO_EQUIPMENT));

 		if(psReqDiscoveryObjects)
		{
			// 
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulInfoFlags  = DEVIO_NO_FLAG ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usObjectType  = DEVIO_EQUIPMENT ;
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usStartStop   = DEVIO_START ;
			
			// on stocke la structure EQUIPMENT à la suite du message.
			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructDB = ulReqSize ;
			psReqEquipment = (_PDEVIO_EQUIPMENT)((PCHAR)psReqDiscoveryObjects + ulReqSize) ;
			*psReqEquipment = *psEquipment ;

			// mémoriser la taille de la requête actuelle
			ulReqSize += sizeof(_DEVIO_EQUIPMENT) ;
			psReqDiscoveryObjects->ulSize = ulReqSize ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].usNumberOfOthersParameters =
													usNumberOfOthersParameters ;

			psReqDiscoveryObjects->sObject[psReqDiscoveryObjects->usNumberOfObjects].ulOffsetStructParameters = 
				psReqDiscoveryObjects->ulSize;


			// ajouter les paramètres à la suite et mettre à jour la taille de la requête résultante
			// la requête est réalouée dynamiquement
			DevIOReqAddParameters(&psReqDiscoveryObjects, 
								  usNumberOfOthersParameters,psOthersParameters);

			// un objet dans la requête = l'équipement
			psReqDiscoveryObjects->usNumberOfObjects = 1 ;

			psDiscoveryHandle = (PDEVIO_DISCOVERY_INTERNAL_HANDLE)DevIOMemAlloc(sizeof(DEVIO_DISCOVERY_INTERNAL_HANDLE));
				
			if(psDiscoveryHandle)
			{
				psDiscoveryHandle->usIndexInReqDiscoveryList = DevIOGetVirtualHandle(psReqDiscoveryObjects);

				psDiscoveryHandle->usObjectType = DEVIO_EQUIPMENT;
				psDiscoveryHandle->uObject.sEquipment = *psEquipment ;

				*phHandleOut = (PVOID)psDiscoveryHandle;
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

DEVIO_KIT USHORT DevIOStartDiscovery(DEVIO_DISCOVERY_OBJECT_HANDLE	    hHandleIn, // handle retourné par un appel précédent à DevIOStartDiscovery
																		 // ou adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								
								  enum e_DEVIO_Objects usObjectType,	 // Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
								  _DEVIO_PSTRUCT						sDevIODB,			// structure DB Devio renseignés pour les champs découverts..
								  USHORT								usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
								  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
								  PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut,					// Handle de session d'auto découverte de l'entité
								  ULONG									ulInfoFlags //informations complementaire: ALARME, HISTORIQUE, SEUIL MAX...
								  )
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;


	*phHandleOut = NULL ; // par défaut pas de handle de retour sur entité

	switch(usObjectType)
	{
	case DEVIO_EQUIPMENT :
		// début de découverte d'un équipement : on initialise l'ensemble des ressources mémoires
		// nécessaires. 
		//
		usErreur = DevIOStartEquipmentDiscovery((PDEVIO_SRV_EQUIPMENT_DISCOVERY)hHandleIn,
												sDevIODB.psEquipment,
												usNumberOfOthersParameters,	psOthersParameters,
												phHandleOut);
		break;

	case DEVIO_BLOC:
		usErreur = DevIOStartBlocDiscovery(hHandleIn, 
												sDevIODB.psBloc,
												usNumberOfOthersParameters,	psOthersParameters,
												phHandleOut,
												ulInfoFlags);
		break;

	case DEVIO_DATA_BOOL:		
	case DEVIO_DATA_BYTE:
	case DEVIO_DATA_UCHAR:
	case DEVIO_DATA_CHAR:
	case DEVIO_DATA_USHORT:
	case DEVIO_DATA_SHORT:       
	case DEVIO_DATA_UINT:
	case DEVIO_DATA_INT:
	case DEVIO_DATA_ULONG:
	case DEVIO_DATA_LONG:
	case DEVIO_DATA_FLOAT:
	case DEVIO_DATA_DOUBLE:	
	case DEVIO_DATA_ARRAY:
	case DEVIO_DATA_STRUCTURE:
	case DEVIO_DATA_STRING:
		usErreur = DevIOStartIODiscovery(hHandleIn,usObjectType, 
												sDevIODB.psData,
												usNumberOfOthersParameters,	psOthersParameters,
												phHandleOut,
												ulInfoFlags);
		break;
	case DEVIO_DATA_DAY_TIME:
		usErreur = DevIOStartDayTimeDiscovery(hHandleIn,
												sDevIODB.psDayTime,
												usNumberOfOthersParameters,	psOthersParameters,
												phHandleOut);
		break;
	case DEVIO_DATA_HISTORICAL:
		usErreur = DevIOStartHistoricalDiscovery(hHandleIn,
												sDevIODB.psHistorical,
												usNumberOfOthersParameters,	psOthersParameters,
												phHandleOut);
		break;
	case DEVIO_LINK_HISTORICAL:
		usErreur = DevIOStartHistoricalLinkDiscovery(hHandleIn,sDevIODB.psHistoricalLink,
												usNumberOfOthersParameters,	psOthersParameters,
												phHandleOut,
												ulInfoFlags);
		break;

	case DEVIO_DATA_FILE:
		usErreur = DevIOStartFileDiscovery(hHandleIn,
												sDevIODB.psFile,
												usNumberOfOthersParameters,	psOthersParameters,
												phHandleOut);
		break;
	case DEVIO_DATA_PHYSICAL:
	case DEVIO_DATA_LOGICAL:
	case DEVIO_DATA_ALARM:
	case DEVIO_DATA_COUNTER:
	case DEVIO_DATA_CHRONOMETER:
		usErreur = DEVIO_NOT_SUPPORTED; // non supporté actuellement
		break;
	}

return(usErreur);
}


DEVIO_KIT USHORT DevIOStopDiscovery(DEVIO_DISCOVERY_OBJECT_HANDLE hHandleIn,
									_DEVIO_STATE		usState,
									INT		iFreeCodification) // handle retourné par un appel précédent à DevIOStartDiscovery
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
USHORT usObjectType;

	// On est sensible à la fin de découverte des entités hierarchiquement supérieure à quelque chose...

	if(hHandleIn)
	{
		usObjectType = DevIODiscoveryGetObjectType(hHandleIn);

		switch(usObjectType)
		{
		case DEVIO_EQUIPMENT :
			// Fin de la découverte d'un équipement : on transmet au serveur et on relâche
			// l'ensemble des ressources mémoires utilisées. 
			//
			usErreur = DevIOStopEquipmentDiscovery(hHandleIn,usState,iFreeCodification);
			break;

		case DEVIO_BLOC:
			usErreur = DevIOStopBlocDiscovery(hHandleIn,usState,iFreeCodification);
			break;

		case DEVIO_DATA_HISTORICAL:
			usErreur = DevIOStopHistoricalDiscovery(hHandleIn,usState,iFreeCodification);
			break;

		default:
			// rien à faire .. on désalloue le Handle
			DevIOMemFree((PCHAR)hHandleIn);
			break;
		}
	}

return(usErreur);
}

