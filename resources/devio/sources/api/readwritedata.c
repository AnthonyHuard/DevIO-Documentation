/******************************************************************************/
//
// NOM DU FICHIER: read.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de lecture des données : lecture mémoire ou équipements
//   synchrones ou asynchrones.
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/11/2001
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2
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
#include "indexes.h"

extern DWORD	DevIOGetCurrentPID ();

BOOL DevIOIOCTRLEndStatus( USHORT usIOCTRLvalue, PUSHORT pusOkStatus, PUSHORT pusKoStatus );

extern USHORT DevIOAddPeriodicRW(PVOID *ppPeriodicAcces, _PDEVIO_OBJECT_GLOBAL_HEADER_IO psHeaderGlobalIO, _DEVIO_OBJECT_HANDLE hObjectHandle,
							 USHORT usDevIOAccess, ULONG ulPeriodicity, USHORT usObjectType);

USHORT DevIOStopAutoConnect(_PDEVIO_PASSPORT psPassport);
USHORT DevIORestartAutoConnect(_PDEVIO_PASSPORT psPassport);
USHORT DevIOStopOSET(_PDEVIO_PASSPORT psPassport);
USHORT DevIORestartOSET(_PDEVIO_PASSPORT psPassport);
USHORT	DevIOResetPeriodicPending(_PDEVIO_PASSPORT psPassport);
USHORT DevIOSetCurrentTime(_PDEVIO_PASSPORT psPassport);
USHORT DevIOExtendConnectionTime(_PDEVIO_PASSPORT psPassport);

USHORT DevIOReadRealTimeDataByGroup(_DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PBOOL pbInternalCmd,
					  USHORT usGroup);
USHORT DevIOReqSetPointers2(PCHAR pchSource, USHORT usRid, PVOID pRequest, ULONG ulRequestSize);

//extern HSYSSEM hDevIOAcces; // handles du semaphore pour la gestion des accès multi-cjients

BOOL bReadOnly;	// on ne peut que traiter les lectures..

DEVIO_API VOID DevIOReadOnly()
{
	bReadOnly = TRUE ;
}

/*********************************************************************/
//
//   FONCTION: DevIOReadMemory	
//
//   COMMENTAIRES: Lecture d'un object en mémoire
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

USHORT	DevIOReadWriteDataMemory(_PDEVIO_PASSPORT psPassport,_PDEVIO_VALUE psValue,
						  _PDEVIO_STATUS psStatut,_PDEVIO_STATE pusState,
						  _PDEVIO_TIME psTime,USHORT usRid)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS;

	// on demande une lecture mémoire de la valeur, de l'état et des statuts
	// carte, cannal, équipement..
	// par défaut : insignifiant ..
	DevIOUnsignifiant(psStatut,pusState,psTime);

	switch(psPassport->sId.usObjectType)
	{
	case DEVIO_CHANNEL_PARAMETERS :
		if(psStatut)
		{
			usErreur = DEVIO_BAD_PARAMETERS ;
		}
		break;
	case DEVIO_BOARD :
		if(psStatut)
		{
			// Statut de la carte
			psStatut->usBoard = psPassport->psBoard->sHeader.usStatus;
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->psBoard->sHeader.sTime;
		}
		if(psValue)
		{
			// Extraire la valeur de l'object
			psValue->us = psStatut->usBoard ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState =psPassport->psBoard->sHeader.usStatus;
			usErreur = DEVIO_OK ;
		}

		break;
	case DEVIO_CHANNEL_INTERFACE :
		if(psStatut)
		{
			if(psPassport->psBoard)
			{
				// Statut de la carte
				psStatut->usBoard = psPassport->psBoard->sHeader.usStatus;
			}
			// Statut de l'interface de l'équipement
			if(psPassport->psChannelInterface)
			{
				psStatut->usChannelInterface =
						psPassport->psChannelInterface->sHeader.usStatus ;
			}
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->psChannelInterface->sHeader.sTime ;
		}

		if(psValue)
		{
			// Extraire la valeur de l'object
			psValue->us = psPassport->psChannelInterface->sHeader.usStatus ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState =psPassport->psChannelInterface->sHeader.usStatus;
			usErreur = DEVIO_OK ;
		}

		break;
	case DEVIO_CHANNEL :
		if(psStatut)
		{
			// Statut de la carte
			psStatut->usBoard = psPassport->psBoard->sHeader.usStatus;
			// Statut du canal
			if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
			{
				psStatut->usChannel = psPassport->psChannel->sHeader.usStatus ;
			}
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->psChannel->sHeader.sTime ;
		}
		if(psValue)
		{
			// Extraire la valeur de l'object
			psValue->us = psPassport->psChannel->sHeader.usStatus ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState =psPassport->psChannel->sHeader.usStatus;
			usErreur = DEVIO_OK ;
		}

		break;
	case DEVIO_EQUIPMENT_INTERFACE :
		if(psStatut)
		{
			if(psPassport->psBoard)
			{
				// Statut de la carte
				psStatut->usBoard = psPassport->psBoard->sHeader.usStatus;
			}
			// Statut de l'interface de l'équipement
			if(psPassport->psEquipmentInterface)
			{
				psStatut->usEquipmentInterface =
						psPassport->psEquipmentInterface->sHeader.usStatus ;
			}
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->psEquipmentInterface->sHeader.sTime ;
		}
		if(psValue)
		{
			// Extraire la valeur de l'object
			psValue->us = psPassport->psEquipmentInterface->sHeader.usStatus ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->psEquipmentInterface->sHeader.usStatus;
			usErreur = DEVIO_OK ;
		}

		break;
	case DEVIO_EQUIPMENT :
		if(psStatut)
		{
			if(psPassport->psBoard)
			{
				// Statut de la carte
				psStatut->usBoard = psPassport->psBoard->sHeader.usStatus;
			}
			// Statut du canal
			if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
			{
				// le bloc est attaché à un canal.
				psStatut->usChannel = psPassport->psChannel->sHeader.usStatus ;
			}

			if(psPassport->psEquipmentInterface)
			{
				// Statut de l'interface de l'équipement
				psStatut->usEquipmentInterface = 
							psPassport->psEquipmentInterface->sHeader.usStatus ;
			}
			
			if(psPassport->psEquipment)
			{
				psStatut->usEquipment = psPassport->psEquipment->sHeader.usStatus ;
			}
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->psEquipment->sHeader.sTime ;
		}
		if(psValue)
		{
			// Extraire la valeur de l'object
			// ED 10032006 psValue->us = psStatut->usEquipment ; 	
			psValue->us = psPassport->psEquipment->sHeader.usStatus  ; 	
			usErreur = DEVIO_OK ;
		}

		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->psEquipment->sHeader.usStatus;
			usErreur = DEVIO_OK ;
		}

		break ;
	case DEVIO_BLOC :
		if(psStatut)
		{
			if(psPassport->psBoard)
			{
				// Statut de la carte
				psStatut->usBoard = psPassport->psBoard->sHeader.usStatus;
			}
			// Statut du canal
			if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
			{
				// le bloc est attaché à un canal.
				psStatut->usChannel = psPassport->psChannel->sHeader.usStatus ;
			}
			// Statut de l'interface de l'équipement
			if(psPassport->psEquipmentInterface)
			{
			psStatut->usEquipmentInterface = psPassport->psEquipmentInterface->sHeader.usStatus ;
			}
			if(psPassport->psEquipment)
			{
			psStatut->usEquipment = psPassport->psEquipment->sHeader.usStatus ;
			}
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->psBloc->sHeader.sTime ;
		}
		if(psValue)
		{
			// Extraire la valeur de l'object
			psValue->us = psPassport->psBloc->sHeader.usStatus ; 	
			usErreur = DEVIO_OK ;
		}

		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->psBloc->sHeader.usStatus;
			usErreur = DEVIO_OK ;
		}

		break;
	case DEVIO_DATA_BOOL :
	case DEVIO_DATA_BYTE :
	case DEVIO_DATA_UCHAR :
	case DEVIO_DATA_CHAR :
	case DEVIO_DATA_USHORT : 
	case DEVIO_DATA_SHORT :       
	case DEVIO_DATA_UINT :
	case DEVIO_DATA_INT :
	case DEVIO_DATA_ULONG :
	case DEVIO_DATA_LONG :
	case DEVIO_DATA_FLOAT :
	case DEVIO_DATA_DOUBLE :	
		if(psStatut)
		{
			// Statut de la carte
			if(psPassport->psBoard)
			{
				psStatut->usBoard = psPassport->psBoard->sHeader.usStatus;
			}
			// Statut du canal
			if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
			{
				// la donnée estraccordée à un Channel.
				psStatut->usChannel = psPassport->psChannel->sHeader.usStatus ;
			}
			// Statut de l'interface de l'équipement
			if(psPassport->psEquipmentInterface)
			{
				psStatut->usEquipmentInterface =
						psPassport->psEquipmentInterface->sHeader.usStatus ;
			}
			if(psPassport->psEquipment)
			{
				psStatut->usEquipment = psPassport->psEquipment->sHeader.usStatus ;
			}
			usErreur = DEVIO_OK ;
		}
		if(psValue)
		{
			// Extraire la valeur de l'object
			//ED05122005 *psValue = psPassport->sMem.psData->sValue ; 	
			*psValue = psPassport->sMem.psData->sPhysicalValue ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->sMem.psData->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->sMem.psData->sHeader.sTime ;
		}
		break;
	case DEVIO_DATA_ARRAY :
	case DEVIO_DATA_STRING :
	case DEVIO_DATA_STRUCTURE :
		if(psStatut)
		{
			// Statut de la carte
			if(psPassport->psBoard)
			{
				psStatut->usBoard = psPassport->psBoard->sHeader.usStatus;
			}
			// Statut du canal
			if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
			{
				// la donnee est attahée à un canal
				psStatut->usChannel = psPassport->sMem.psChannel->sHeader.usStatus ;
			}
			if(psPassport->psEquipmentInterface)
			{
				// Statut de l'interface de l'équipement
				psStatut->usEquipmentInterface = psPassport->psEquipmentInterface->sHeader.usStatus ;
			}
			if(psPassport->psEquipment)
			{
				psStatut->usEquipment = psPassport->psEquipment->sHeader.usStatus ;
				usErreur = DEVIO_OK ;
			}
		}
		if(psValue)
		{
			// on veut la valeur : tester si l'appli a bien dimentionné.
			if((psValue->sBuffer.pvData) && 
				//ED05122005 (psPassport->sMem.psData->sValue.sBuffer.usLength
				(psPassport->sMem.psData->sPhysicalValue.sBuffer.usLength
				<= psValue->sBuffer.usLengthMax	))
			{
				//ED05122005 if(psPassport->sMem.psData->sValue.sBuffer.usLength !=0)
				if(psPassport->sMem.psData->sPhysicalValue.sBuffer.usLength !=0)
				{
					// copier les éléments du tableaux
					//ED05122005 memcpy(psValue->sBuffer.pvData,
						//ED05122005 psPassport->sMem.psData->sValue.sBuffer.pvData,
						//ED05122005 psPassport->sMem.psData->sValue.sBuffer.usLength);
					memcpy(psValue->sBuffer.pvData,
							psPassport->sMem.psData->sPhysicalValue.sBuffer.pvData,
							psPassport->sMem.psData->sPhysicalValue.sBuffer.usLength);
				}
			}
			// indiquer la taille max
			psValue->sBuffer.usLengthMax = 
				//ED05122005psPassport->sMem.psData->sValue.sBuffer.usLengthMax ;
				psPassport->sMem.psData->sPhysicalValue.sBuffer.usLengthMax ;
			// indiquer la taille réelle
			psValue->sBuffer.usLength = 
				//ED05122005psPassport->sMem.psData->sValue.sBuffer.usLength ;
				psPassport->sMem.psData->sPhysicalValue.sBuffer.usLength ;
			// rappeler le type d'éléemnts du tableau (CHAR, USHORT...)
			psValue->sBuffer.usObjectType =
				//ED05122005psPassport->sMem.psData->sValue.sBuffer.usObjectType ;
				psPassport->sMem.psData->sPhysicalValue.sBuffer.usObjectType ;
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->sMem.psData->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		break;
	case DEVIO_DATA_PHYSICAL:
		if(psValue)
		{
			// Extraire la valeur de l'object
			psValue->d = psPassport->sMem.psPhysical->dValue ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->sMem.psPhysical->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->sMem.psPhysical->sHeader.sTime ;
		}
		break ;
	case DEVIO_DATA_LOGICAL:	
		if(psValue)
		{
			// Extraire la valeur de l'object
			psValue->b = psPassport->sMem.psLogical->bValue ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->sMem.psLogical->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->sMem.psLogical->sHeader.sTime ;
		}
		break ;

	case DEVIO_DATA_ALARM:	
		if(psValue)
		{
			// Extraire la valeur de l'object
			psValue->b = psPassport->sMem.psAlarm->sLogical.bValue ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->sMem.psAlarm->sLogical.sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->sMem.psAlarm->sLogical.sHeader.sTime ;
		}
		break ;

	case DEVIO_DATA_COUNTER :
		if(psValue)
		{
			// Extraire les valeurs de l'objet
			memcpy(psValue->sBuffer.pvData,
					psPassport->sMem.psCounter->sValue.sBuffer.pvData,
					DEVIO_MAX_HOURS * sizeof(DOUBLE)); 	
			// indiquer la taille max
			psValue->sBuffer.usLengthMax = 
						psPassport->sMem.psCounter->sValue.sBuffer.usLengthMax  ;
			// indiquer la taille réelle
			psValue->sBuffer.usLength = 
						psPassport->sMem.psCounter->sValue.sBuffer.usLength ;
			// rappeler le type d'éléemnts du tableau (CHAR, USHORT...)
			psValue->sBuffer.usObjectType = DEVIO_DATA_DOUBLE ;
				 
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->sMem.psCounter->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->sMem.psCounter->sHeader.sTime ;
		}
		break;
	case DEVIO_DATA_CHRONOMETER :
		if(psValue)
		{
			// Extraire les valeurs de l'objet
			memcpy(psValue->sBuffer.pvData,
					psPassport->sMem.psChronometer->sValue.sBuffer.pvData,
					DEVIO_MAX_HOURS * sizeof(DOUBLE)); 	
			// indiquer la taille max
			psValue->sBuffer.usLengthMax =  
					psPassport->sMem.psChronometer->sValue.sBuffer.usLengthMax ;
			// indiquer la taille réelle
			psValue->sBuffer.usLength =  
					psPassport->sMem.psChronometer->sValue.sBuffer.usLength;
			
			psValue->sBuffer.usObjectType = DEVIO_DATA_DOUBLE ;

			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->sMem.psCounter->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		if(psTime)
		{
			*psTime = psPassport->sMem.psCounter->sHeader.sTime ;
		}
		break ;

	case DEVIO_TASK:
		if( psTime )
		{
			*psTime = psPassport->sMem.psTask->sHeader.sTime;
		}

		if( psValue )
		{
			psValue->us = psPassport->sMem.psTask->sHeader.usStatus; 	
			usErreur = DEVIO_OK ;
		}

		if( pusState )
		{
			*pusState = psPassport->sMem.psTask->sHeader.usStatus;
			usErreur = DEVIO_OK ;
		}

		break;

	default :
		// on  ne peut pas lire ce type d'object..
		usErreur = DEVIO_BAD_OBJECT ;
		break;
	}

return(usErreur);
}

//
// Allocation des requêtes de leecture destinées aux interfaces équipements
// 

PDEVIO_SRV_READ DevioAllocReqReadWriteData(_PDEVIO_PASSPORT psPassport,
									  PULONG pulTailleRequeteReadWrite)
{
PDEVIO_SRV_READ psReqReadWrite=NULL ; // requête de lecture vers les interfaces équipements ;
DEVIO_OBJECT_NUMBER usCmp;
PUCHAR pucDataBuffer;
ULONG ulTailleRequeteReadWrite=0;
ULONG ulTailleDescriptionBloc ; // pour calcul sur la requètes

	// c'est une donnée unitaire ou appartenant à un bloc de données
	// on aloue la requète de demande dont la taille dépend du type d'object lu : 
	// attention au tableaux et structures dont la valeur n'est pas dans la sValue..
	if((psPassport->sId.usObjectType == DEVIO_BLOC) || 
			(psPassport->ulNumBloc != DEVIO_UNSIGNIFIANT) )
	{
		// tenir compte de toute les données du bloc qui peuvent être des tableaux ou
		// structures...
		// déja, la requête contient le header DEVIO_READ et une structure DEVIO_SRV_OBJECT
		// par objet (dont une incluse dans DEVIO_READ.
		ulTailleDescriptionBloc = ulTailleRequeteReadWrite = sizeof(DEVIO_SRV_READ)  + (
		 (psPassport->psBloc->usNumberOfObjects - 1 ) * sizeof(DEVIO_SRV_OBJECT));

		for(usCmp = 0 ; usCmp < psPassport->psBloc->usNumberOfObjects ; usCmp++)
		{
			if(((psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_ARRAY) || 
				(psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_STRING) || 
				((psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_STRUCTURE))))
			{
				// attention la requête devra contenir les données des tableaux et structures
				// placées derrières l'entete DRV_READ et derrière la description du bloc
				// DEVIO_BLOC avec tout ses éléments
				ulTailleRequeteReadWrite += 
					psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLengthMax;
			}
		}

		// on alloue
		psReqReadWrite = MemAlloc(ulTailleRequeteReadWrite);

		if(psReqReadWrite)
		{
			// pour l'émission
			*pulTailleRequeteReadWrite = ulTailleRequeteReadWrite ;
			// on positionne les pointeurs sur les données tableaux et structures
			// attention la requête devra contenir les données des tableaux et structures
			// placées derrières l'entete DRV_READ et derrière la description du bloc
			// DEVIO_BLOC avec tout ses éléments
			// => le premier :
			pucDataBuffer = (PCHAR)((PUCHAR)(psReqReadWrite) + ulTailleDescriptionBloc) ;

			for(usCmp = 0 ; usCmp < psPassport->psBloc->usNumberOfObjects ; usCmp++)
			{
				if(((psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_ARRAY) ||  
					(psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_STRING) ||  
					((psPassport->psBloc->psIdElt[usCmp].usObjectType == DEVIO_DATA_STRUCTURE))))
				{
					// adresse des données dans la réquete READ
					psReqReadWrite->sObject[usCmp].sValue.sBuffer.pvData = pucDataBuffer ;
					// taille du buffer de données
					psReqReadWrite->sObject[usCmp].sValue.sBuffer.usLengthMax = 
						psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLengthMax ;
					// buffer suivant dans la requête READ
					pucDataBuffer += psReqReadWrite->sObject[usCmp].sValue.sBuffer.usLengthMax ;
				}
			}
		}
	}
	else if((psPassport->sId.usObjectType == DEVIO_DATA_ARRAY ) || 
			(psPassport->sId.usObjectType == DEVIO_DATA_STRING ) ||
						(psPassport->sId.usObjectType == DEVIO_DATA_STRUCTURE ))
	{	
		// on alloue la mémoire pour des objets unitaires de type ARRAY ou STRUCTURE
		ulTailleRequeteReadWrite = sizeof(DEVIO_SRV_READ) + 
								//ED05122005 psPassport->sMem.psData->sValue.sBuffer.usLengthMax ;
								psPassport->sMem.psData->sElectricalValue .sBuffer.usLengthMax ;
		// Tenir compte de la taille de la variable
		psReqReadWrite = MemAlloc(ulTailleRequeteReadWrite);
		// les donnees du tableaux oude la strucure seront derrière..
		psReqReadWrite->sObject[0].sValue.sBuffer.pvData = psReqReadWrite + 1  ; 
	}

	else // on alloue la mémoire pour des objets unitaires de type BOOL -> DOUBLE
	{
		// variable unitaire: facile...
		ulTailleRequeteReadWrite = sizeof(DEVIO_SRV_READ);
		psReqReadWrite = MemAlloc(ulTailleRequeteReadWrite);
	}

	// les requêtes ont une taille en us POur MbxSend..
	*pulTailleRequeteReadWrite = ulTailleRequeteReadWrite ;

return(psReqReadWrite);
}

//
//	Analyse des requète de réponse au demande de lecture de données de type CHAR, SHORT...
//	de BLOC de données, de TABLEAUX et STRUCTURE...
//  Req : En verion 1.0, les blocs ne peuvent pas contenir de TABLEAUX ou STRUCTURE.

USHORT DevIOReadWriteDataResponse( _PDEVIO_PASSPORT psPassport, USHORT usRid, PDEVIO_SRV_READWRITE psReqReadWrite)
{
USHORT usErreur =DEVIO_OK;
USHORT usCmp;
_DEVIO_PASSPORT sPassportObject;

	// s'il y a des données..
	if(psReqReadWrite->usNumberOfData)
	{
		if(psReqReadWrite->sHeader.usAcces == DEVIO_PERIODIC || psReqReadWrite->sHeader.usAcces == DEVIO_EVENT)
		{
			DevIOResetPeriodicPending(psPassport);

			// ED le 12/05/2006 : régule possible par équipement
			if(sDevIOInitialisation.bControlFluxInterfaceEquipment)
			{
				// c'est une requête périodique, issue du serveur : on gère le flux de saturation 
				// de l'interface équipment.
				if(psPassport->psEquipmentInterface->usNbCurrentServices > 0 )
					psPassport->psEquipmentInterface->usNbCurrentServices -= 1 ;
			}
			else
			{
				if(psPassport->psEquipment->usNbCurrentServices > 0) // ED le 14/12/2007, par sécurité..
					psPassport->psEquipment->usNbCurrentServices -= 1 ;
			}
		}

		// on a recu la réponse d'une interface éuipement :
		// on extrait la valeur, l'état l'horotatade et les statuts de la requête
		// pour les indiquer à l'application.
		// c'est la donnée attendue par l'application.
		if(psPassport->ulNumBloc == DEVIO_UNSIGNIFIANT)
		{
//			DevIOLogMsg("DevIOReadWriteDataResponse","%s",psPassport->sId.aucName);

			// ED FD le 10/06/2005 : pour le fonctionnement avec  l'IE SIMULATOR ou une réponse à un READ
			// l'IE a indiquer les HANDLE dans les objets..(mais pas le passport pour le SIMULAOR qui dit
			// UNSIGNIFIANT)..
			// dans le cas d'un UNSOLLICITED READ, le HANDLE est UNSIGNIFIANT..

// ED 24032006 : ??? pas d'accord avec la modif
			if(psReqReadWrite->sHeader.sPassport.sId.hObjectHandle == DEVIO_NO_HANDLE)
			{
				usErreur = DevIOGetPassport(NULL,psReqReadWrite->sObject[0].hHandle,
														&sPassportObject);
				*psPassport = sPassportObject;
			}

			// l'E/S est unitaire
			switch(psPassport->sId.usObjectType)
			{
			case DEVIO_DATA_BOOL :
			case DEVIO_DATA_BYTE :
			case DEVIO_DATA_UCHAR :
			case DEVIO_DATA_CHAR :
			case DEVIO_DATA_USHORT : 
			case DEVIO_DATA_SHORT :       
			case DEVIO_DATA_UINT :
			case DEVIO_DATA_INT :
			case DEVIO_DATA_ULONG :
			case DEVIO_DATA_LONG :
			case DEVIO_DATA_FLOAT :
			case DEVIO_DATA_DOUBLE :	
				{
					// on met à jour la base avec les valeurs et les statuts et états
					DevIODbSetIoAllAttributs( psPassport,psReqReadWrite->sObject[0].sValue ,
											  psReqReadWrite->sHeader.sStatus,
											  &psReqReadWrite->sObject[0].usState,
											  psReqReadWrite->sObject[0].sTime );

					usErreur = DEVIO_OK ;
				}
				break ;

			case DEVIO_DATA_ARRAY :
			case DEVIO_DATA_STRING :
			case DEVIO_DATA_STRUCTURE :
				{
					// on met à jour la base avec les valeurs et les statuts et états
					DevIODbSetIoAllAttributs( psPassport,
											  psReqReadWrite->sObject[0].sValue,
											  psReqReadWrite->sHeader.sStatus,
											  &psReqReadWrite->sObject[0].usState,
											  psReqReadWrite->sObject[0].sTime );
				
					// beau boulot..on a fini;
					usErreur = DEVIO_OK ;
					
				}
				break ;

			default:
				// on  ne peut pas lire ce type d'object..
				usErreur = DEVIO_BAD_OBJECT ;
				break ;
			}
		}
		else // l'E/S est en bloc
		{
			DevIODbSetIoStart((PCHAR)psPassport->psEquipment->sHeader.aucName, (PCHAR)psPassport->psBloc->sHeader.aucName);

			// il s'agit d'un bloc de plusieurs entrées / sorties unitaires
			// ( pas de tableaux en version 1.00)
			// on complète recherche la donnée demandée par l'application
			// Parourir le bloc
			for(usCmp = 0 ; usCmp < psReqReadWrite->usNumberOfData ; usCmp++)
			{
				// important de noter que les données dans la ReqRead sont forcément dans
				// le même ordre que celles déclarée dans le bloc, dans la DB puisque
				// la requête Read est créée en suivant cet ordre...
				// usErreur = DevIOGetIdentity(aucName,psReqReadWrite->sObject[usCmp].hHandle,NULL);
				// récupérer le passport pour chque objet.
				usErreur = DevIOGetPassport(NULL,psReqReadWrite->sObject[usCmp].hHandle,&sPassportObject);

				//if(strcmp(psPassport->sId.aucName,aucName) == 0 )
				if(!usErreur)
				{
//					DevIOLogMsg("DevIOReadWriteDataResponse","%s",psPassport->sId.aucName);
					// on met à jour les autres données du bloc : les statut et etat sont
					// mis à jour uniquement pour la données recherchée = gain de temps.

					DevIODbSetIo( &sPassportObject,
								  psReqReadWrite->sObject[usCmp].sValue,
								  &psReqReadWrite->sObject[usCmp].usState,
								  psReqReadWrite->sObject[usCmp].sTime );
				}
			}

			DevIODbSetIoStop();
		}


		if(psReqReadWrite->sHeader.usAcces == DEVIO_SYNCHRONE)
		{
			// terminé.. on libère le client qui est en attente sur sémaphore
			// créer un sémaphore pour attente blocante du retour synchrone.
			DevIOEndSynchronous(psReqReadWrite->sHeader.hClientHandle);
		}
	}

/* ED pourquoi cette modif qui ne peut marcher puisque psPassport au lieu de sPassportObject ?? */
	// déclencher les événements sur les interfaces, équipements...
	if(psPassport->psEquipmentInterface)
		DevIODbSetInterfaceEqStatut(psPassport->psEquipmentInterface->sHeader.aucName,
				psPassport->ulNumEquipmentInterface,
				psReqReadWrite->sHeader.sStatus.usEquipmentInterface);
	
	if(psPassport->psEquipment)
	{
		if(psReqReadWrite->sHeader.sStatus.usEquipment == DEVIO_EQUIPMENT_DISCONNECTION)
		{
			// Ed le 16/1/2008 : suite PB aléatoire de non déconnexion : dans le cas du READ, ne pas 
			// influer sur le status de l'équipement qui sera positionné par les requête 
			psReqReadWrite->sHeader.sStatus.usEquipment = DEVIO_OK;
		}

		DevIODbSetEquipementStatut(psPassport->psEquipment->sHeader.aucName,
				psPassport->ulNumEquipment,
				psReqReadWrite->sHeader.sStatus.usEquipment);	
	}

//	DevIOLogMsg("DevIOReadWriteDataResponse","end...");

	if ( usRid == DEVIO_RID_READ )
	{
		DevIOSetEquipementIOCTRLState(psPassport->psEquipment,
					DEVIO_BLOC,psReqReadWrite->sHeader.sStatus.usEquipment,psReqReadWrite->sHeader.usAcces);
	}

return(usErreur);
}


//
// retour d'une demande de lecture périodique
//
USHORT DevIOServerEventReadWrite( UCHAR aucName[], USHORT usRid, PDEVIO_SRV_READWRITE psReqReadWrite)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	// on traite la requète pour mise à jour de la base et des changements de valeurs =>
	// evénements rafraichissement des clients, OPC, DDE, EXCEL..

	// Ed et JR le 3/5/2006 : on ne traite pas si un ordre d'écriture est en cours de création
//	DevIOLogMsg("DevIOServerEventReadWrite","Sem Request ");

//	usErreur = DosSemRequest(hDevIOAcces,SEM_INDEFINITE_WAIT);
	usErreur = DEVIO_OK;

	if(!usErreur)
	{
		usErreur = DevIOReadWriteDataResponse( &psReqReadWrite->sHeader.sPassport, usRid, psReqReadWrite );

//		DevIOLogMsg("DevIOServerEventReadWrite","Sem Clear ");

//		DosSemClear(hDevIOAcces);
	}

return(usErreur);
}


//
// Emission d'une demande vers une interface équipement et attente de la réponse si
// synchrone.
//

USHORT DevIOProcessReqInterfaceEq(_PDEVIO_PASSPORT psPassport,
							   PSZ  pszDestinateur,USHORT usRidRequest,
							   PDEVIO_SRV_HEADER psRequest,ULONG ulTailleRequete,
							   enum e_DEVIO_Access usAcces,_PDEVIO_STATE pusObjectState,
							   _PDEVIO_STATUS psStatus,LONG lTimeAttenteSem)
{
	return DevIOProcessReqInterfaceEq2( psPassport, usRidRequest, DEVIO_PRIORITY_HIGHT,
							   psRequest, ulTailleRequete, usAcces, pusObjectState,
							   psStatus, lTimeAttenteSem, NULL );

}

USHORT DevIOProcessReqInterfaceEq2(_PDEVIO_PASSPORT psPassport,
							   USHORT usRidRequest, USHORT usPriorityMax,
							   PDEVIO_SRV_HEADER psRequest, ULONG ulTailleRequete,
							   enum e_DEVIO_Access usAcces,_PDEVIO_STATE pusObjectState,
							   _PDEVIO_STATUS psStatus, LONG lTimeAttenteSem, PCHAR* ppchLocked)
{
USHORT usErreur = DEVIO_OK;
USHORT usPriorite;
HANDLE hDevioSrvSynchrone ; // pour synchronisation avec la réception d'événements.
UCHAR  achApiricName[LENMNEMO+1];

	// pour accès PERIODIC ou ASYNCHRONE,
	// les  interfaces équipement répondent sur la boite du serveur
	// sinonpour le SYNCHRONE , les réponses se font sur les boites des clients;
	psRequest->usAcces = usAcces ;	
	// identifiant du client pour association des réponses (synchrones)
//	psRequest->hClientHandle = sDevIOClient.hHandle ;
	psRequest->hClientHandle = (_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID();
	// Id dynamique associé à la question pour association avec la réponse.
	psRequest->usClientRid = DevIOGetRid();

	if(usAcces == DEVIO_SYNCHRONE)
	{
		// créer un sémaphore pour attente blocante du retour synchrone.
		// le sémaphore sera positionner par le tread SERVEUR de réception des messages
		usErreur = DevIOSetSynchronous(&hDevioSrvSynchrone, psRequest->hClientHandle);
			
		if(!usErreur)
		{
			// la priorité est très élevée car c'est un service application bloquant
			switch(usRidRequest)
			{
			// requête par ordre de priorite.
			case DEVIO_RID_READ:
			case DEVIO_RID_READ_DAYTIME :
				usPriorite = DEVIO_PRIORITY_HIGHT ;
				break;
			case DEVIO_RID_WRITE:
			case DEVIO_RID_WRITE_DAYTIME :
				usPriorite = DEVIO_PRIORITY_HIGHT ;
				break;
			default:
				usPriorite = DEVIO_PRIORITY_LOW ;
				break;
			}

			if ( usPriorite > usPriorityMax )
				usPriorite = usPriorityMax;

			//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
			sprintf(achApiricName,"%s%s",pszDevIONameServeur,psPassport->psEquipmentInterface->sHeader.aucName);

			DevIOIndexRequest(psRequest, usRidRequest, achApiricName);

			// envoyer la requête à l'interface équipement adéquoite.
			// la priorité est élevée car c'est un service application.
			usErreur = MbxSendL(achApiricName,
								//psPassport->psEquipmentInterface->sHeader.aucName,
								usRidRequest,psRequest,
								ulTailleRequete,
								// priorité haute, car demande application
								usPriorite);

			if(!usErreur)
			{
				if (ppchLocked != NULL && *ppchLocked != NULL)
				{
					DevIoDBUnLock(*ppchLocked);
					*ppchLocked = NULL;
				}
				// se placer en attente du retour mutex
				
				// !!!!! normalement on pourra utiliser ulTimeAttenteReponse pour
				// rendre non blocantes les applications en cas de problèmes...
				usErreur = DevIOWaitSynchronous(hDevioSrvSynchrone, lTimeAttenteSem);
				
				if(usErreur)
				{
					usErreur = DEVIO_SYSTEM_ERROR ;

					// on n'a pas trouvé le mutex..
					if(pusObjectState)
						*pusObjectState				= DEVIO_SYSTEM_ERROR;
				}
				// décoder la réponse et faire suivre les données à l'appli en retour de fonction
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR ;

				// on n'a pas trouvé l'interface..
				if(psStatus)
				{
					psStatus->usEquipment		= DEVIO_SYSTEM_ERROR ;
					psStatus->usEquipmentInterface = DEVIO_NOT_FOUND ;
				}
				
				if(pusObjectState)
					*pusObjectState				= DEVIO_SYSTEM_ERROR;

				DevIODbSetInterfaceEqStatut("",
							psPassport->ulNumEquipmentInterface,DEVIO_NOT_FOUND);

			}
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR ;

			// on n'a pas trouvé le mutex..
			if(psStatus)
				{
				psStatus->usEquipment		= DEVIO_SYSTEM_ERROR ;
				psStatus->usEquipmentInterface = DEVIO_NOT_FOUND ;
				}
				
			if(pusObjectState)
				*pusObjectState				= DEVIO_SYSTEM_ERROR;

			DevIODbSetInterfaceEqStatut("",
						psPassport->ulNumEquipmentInterface,DEVIO_NOT_FOUND);
		}
	}
	else if (usAcces == DEVIO_ASYNCHRONE) // Acces asynchrone 
	{
		// envoyer la requête à l'interface équipement adéquoite.

		// la priorité est élevée car c'est un service application, mais non blocant
		// écriture + prioritaire que lecture...
		switch(usRidRequest)
		{
		// requête par ordre de priorite.
		case DEVIO_RID_READ:
			// on ne compte que les READ ASYNCHRONE en _IOCTRL équipement
			psPassport->psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL	+= 1 ;
			usPriorite = DEVIO_PRIORITY_MIDLE_LOW ;
			break;
		case DEVIO_RID_WRITE:
			usPriorite = DEVIO_PRIORITY_MIDLE_HIGHT ;
			break;
		default:
			usPriorite = DEVIO_PRIORITY_LOW ;
			break;
		}

		if ( usPriorite > usPriorityMax )
			usPriorite = usPriorityMax;

		//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
		sprintf(achApiricName,"%s%s",pszDevIONameServeur,psPassport->psEquipmentInterface->sHeader.aucName);

		DevIOIndexRequest(psRequest, usRidRequest, achApiricName);

		usErreur = MbxSendL(achApiricName,
								//psPassport->psEquipmentInterface->sHeader.aucName,
								usRidRequest,psRequest,
								// priorité haute, car demande application
								ulTailleRequete,usPriorite);

		if(usErreur)
		{
			// on ne compte que les READ ASYNCHRONE dans la gestion des read globaux _IOCTRL equipement
			switch(usRidRequest)
			{
				// la requête n'est pas traitée
				case DEVIO_RID_READ:
					psPassport->psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL	-= 1 ;
					break;
			}
		}
	}
	else if((usAcces == DEVIO_IE_REQUEST)||(usAcces == DEVIO_INTERNAL))
	{
		// envoyer la requête à l'interface équipement adéquoite.

		// la priorité est élevée car c'est un service application, mais non blocant
		// écriture + prioritaire que lecture...
		usPriorite = DEVIO_PRIORITY_HIGHT ;

		//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
		sprintf(achApiricName,"%s%s",pszDevIONameServeur,psPassport->psEquipmentInterface->sHeader.aucName);

		DevIOIndexRequest(psRequest, usRidRequest, achApiricName);

		usErreur = MbxSendL(achApiricName,
								//psPassport->psEquipmentInterface->sHeader.aucName,
								usRidRequest,psRequest,
								// priorité haute, car demande application
								ulTailleRequete,usPriorite);

	}
	else if(usAcces == DEVIO_PERIODIC || usAcces == DEVIO_EVENT) // Acces periodic
	{
		DevIOResetPeriodicPending(psPassport);

		// ED le 12/05/2006 : régule possible par équipement
		if(sDevIOInitialisation.bControlFluxInterfaceEquipment)
		{
			// c'est une requête périodique, issue du serveur : on gère le flux de saturation 
			// de l'interface équipment.
			psPassport->psEquipmentInterface->usNbCurrentServices += 1 ;
		}
		else
		{
			psPassport->psEquipment->usNbCurrentServices += 1 ;
		}

		//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
		sprintf(achApiricName,"%s%s",pszDevIONameServeur,psPassport->psEquipmentInterface->sHeader.aucName);

		DevIOIndexRequest(psRequest, usRidRequest, achApiricName);

		// envoyer la requête à l'interface équipement adéquoite.
		// la priorité est basse car c'est un service de "fond"
		usErreur = MbxSendL(achApiricName,
							//psPassport->psEquipmentInterface->sHeader.aucName,
								usRidRequest,psRequest,
								// priorité haute, car demande application
								ulTailleRequete,DEVIO_PRIORITY_LOW);
	}


return(usErreur);
}

/*********************************************************************/
//
//   FONCTION: DevIoReqRead	
//
//   COMMENTAIRES: initialisation des données adresses... de la requête
//					read.
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

USHORT DevIoReqReadWrite(_PDEVIO_PASSPORT psPassport, PDEVIO_SRV_READ psReqReadWrite, ULONG ulTailleRequete)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS ;
DEVIO_OBJECT_NUMBER usCmp;

	switch(psPassport->sId.usObjectType)
	{
	case DEVIO_DATA_BOOL :
	case DEVIO_DATA_BYTE :
	case DEVIO_DATA_UCHAR :
	case DEVIO_DATA_CHAR :
	case DEVIO_DATA_USHORT : 
	case DEVIO_DATA_SHORT :       
	case DEVIO_DATA_UINT :
	case DEVIO_DATA_INT :
	case DEVIO_DATA_ULONG :
	case DEVIO_DATA_LONG :
	case DEVIO_DATA_FLOAT :
	case DEVIO_DATA_DOUBLE :	
	case DEVIO_DATA_ARRAY :
	case DEVIO_DATA_STRING :
	case DEVIO_DATA_STRUCTURE :
		{
		// on complète les informations de l'E/S
		// pas de bloc
// ED le 25/9/2006 plus ici pour le SINGLEWRITE		strcpy(psReqReadWrite->aucBlocAddress,"");
		// une seule donnée
		psReqReadWrite->usNumberOfData = 1 ;

		// la variable est donc en premier élément du tableau OBJECT
		// adresse de la variable
		strcpy(psReqReadWrite->sObject[0].aucAddress,
					psPassport->sMem.psData->sHeaderIO.aucAddress);
		// paramètres
		strcpy(psReqReadWrite->sObject[0].aucParameters,
					psPassport->sMem.psData->sHeaderIO.aucParameters);

		//Periodicity de la donnée
		psReqReadWrite->ulPeriodicity = 
									psPassport->sMem.psData->sHeaderIO.ulPeriodicity;


		// type d'I/O
		psReqReadWrite->sObject[0].usTypeIO = psPassport->sMem.psData->sHeaderIO.usIOType;

		// dernier état connu actuel
		if(psPassport->sMem.psData->sHeader.ulClients & DEVIO_WRITE_PENDING)
		{
			psPassport->sMem.psData->sHeader.ulClients &= ~DEVIO_WRITE_PENDING;
			psReqReadWrite->sObject[0].usState = DEVIO_TEMPORIZE;
		}
		else
		{
			psReqReadWrite->sObject[0].usState = psPassport->sMem.psData->sHeader.usStatus;
		}
		// type de l'objet
		psReqReadWrite->sObject[0].usType = psPassport->sId.usObjectType;
		psReqReadWrite->sObject[0].hHandle = psPassport->sId.hObjectHandle;

		// heure stockée en mémoire!
		psReqReadWrite->sObject[0].sTime = psPassport->sMem.psData->sHeader.sTime;

		switch(psPassport->sId.usObjectType)
		{
			case DEVIO_DATA_ARRAY :
			case DEVIO_DATA_STRING :
			case DEVIO_DATA_STRUCTURE :
			{
				// longueurs
				psReqReadWrite->sObject[0].sValue.sBuffer.usLength = psPassport->sMem.psData->sElectricalValue.sBuffer.usLength;
				psReqReadWrite->sObject[0].sValue.sBuffer.usLengthMax = psPassport->sMem.psData->sElectricalValue.sBuffer.usLengthMax;

				// type 
				psReqReadWrite->sObject[0].sValue.sBuffer.usObjectType = psPassport->sMem.psData->sElectricalValue.sBuffer.usObjectType;

				// pointeurs
				DevIOReqSetPointers2(pszDevIONameServeur, DEVIO_RID_READ, psReqReadWrite, ulTailleRequete);

				// données
				if(psPassport->sMem.psData->sElectricalValue.sBuffer.usLength != 0)
				{
					memcpy(	psReqReadWrite->sObject[0].sValue.sBuffer.pvData,
							psPassport->sMem.psData->sElectricalValue.sBuffer.pvData,
							psPassport->sMem.psData->sElectricalValue.sBuffer.usLength);
				}

				break;
			}
			default:
			{
				// dernière valeur connue actuelle
				psReqReadWrite->sObject[0].sValue = 
				//ED05122005			psPassport->sMem.psData->sValue ;
						psPassport->sMem.psData->sElectricalValue ;
			}
		}
		
		usErreur = DEVIO_OK ;
		}
		break ;

	case DEVIO_BLOC :
		{
		// il s'agit d'un bloc de plusieurs entrées / sorties : 						
		// on complète les informations de l'E/S unitaire (pas de tableaux
		// en version 1.0)
		// pas de bloc
		strcpy(psReqReadWrite->aucBlocAddress,
							psPassport->psBloc->sHeaderIO.aucAddress);
		// paramètres
		strcpy(psReqReadWrite->aucBlocParameters,
							psPassport->psBloc->sHeaderIO.aucParameters);

		psReqReadWrite->usBlocTypeIO = psPassport->psBloc->sHeaderIO.usIOType ;


		// handle du bloc
		psReqReadWrite->hBlocHandle = 
								psPassport->psBloc->sHeader.hHandle;

		//Periodicity du bloc
		psReqReadWrite->ulPeriodicity = 
								psPassport->sMem.psBloc->sHeaderIO.ulPeriodicity;


		// une seule donnée
		/*psReqReadWrite->usNumberOfData = 
							psPassport->psBloc->usNumberOfObjects  ;*/

		// le nombre de données étant connu, initialier les pointeurs pour
		// données des ARAY et STRUCTURE.
		DevIOReqSetPointers2(pszDevIONameServeur, DEVIO_RID_READ, psReqReadWrite, ulTailleRequete);	

		// initialiser les infos sur les éléments
		psReqReadWrite->usNumberOfData = 0;
		for(usCmp = 0 ; usCmp < psPassport->psBloc->usNumberOfObjects ; usCmp++)
			{
				// La variable doit exister
				if(psPassport->psBloc->psIdElt[usCmp].ulObjectNumber != DEVIO_UNSIGNIFIANT )
				{
					// adresse de la variable
					strcpy(psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].aucAddress,
						psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeaderIO.aucAddress);
					// parametres
					strcpy(psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].aucParameters,
						psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeaderIO.aucParameters);

					// type d'I/O
					psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].usTypeIO = 
								psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeaderIO.usIOType;

					// heure stockée en mémoire!
					psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].sTime = psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeader.sTime;

					// type de l'objet
					psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].usType = 
						psPassport->psBloc->psIdElt[usCmp].usObjectType ;

					// dernière valeur connue actuelle
					switch(psPassport->psBloc->psIdElt[usCmp].usObjectType)
					{
						case DEVIO_DATA_ARRAY :
						case DEVIO_DATA_STRING :
						case DEVIO_DATA_STRUCTURE :
							// taille
							psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].sValue.sBuffer.usLength =
								psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLength ;
							psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].sValue.sBuffer.usLengthMax =
								psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLengthMax ;
							// données
							if(psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLength!= 0)
							{
								memcpy(psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].sValue.sBuffer.pvData,
									psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.pvData,
									psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLength);
							}
							// type 
							psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].sValue.sBuffer.usObjectType =
								psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usObjectType;

							break;
						default:
							psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].sValue =
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue;
							break;
					}
					
					// dernier état connu actuel
					if(psPassport->psBloc->psIdElt[usCmp].sMem.psHeader->ulClients & DEVIO_WRITE_PENDING)
					{
						psPassport->psBloc->psIdElt[usCmp].sMem.psHeader->ulClients &= ~DEVIO_WRITE_PENDING;
						psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].usState = DEVIO_TEMPORIZE;
					}
					else
					{
						psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].usState = 
						psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeader.usStatus ;
					}
					psReqReadWrite->sObject[psReqReadWrite->usNumberOfData].hHandle = 
						psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeader.hHandle ;
				
					// Une donnée en plus
					psReqReadWrite->usNumberOfData++;
					usErreur = DEVIO_OK ;
				}
			}

			if( psReqReadWrite->usNumberOfData == 0 )
				usErreur = DEVIO_NO_DATA;
			break ;
		}
	default:
		// on  ne peut pas lire ce type d'object..
		usErreur = DEVIO_BAD_OBJECT ;
		break ;
	}

return(usErreur);
}

USHORT	DevIOWriteMemory(_PDEVIO_PASSPORT psPassport,_PDEVIO_VALUE psValue,
						 _PDEVIO_STATE pusObjectState,_PDEVIO_TIME psTime, BOOL bNoEvents)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS;
_DEVIO_TIME sTime ;
_DEVIO_STATE usObjectState;

	// écriture en mémoire effectuée par une application : pas de traitement
	// par une interface quelqconque (cas des équipements internes et/ou variables...)
	if(psValue)
	{
		// suivant le type d'objet
		switch(psPassport->sId.usObjectType)
		{
		case DEVIO_BOARD :
			// Statut de la carte
			DevIODbSetBoardStatut("",
							psPassport->sId.ulObjectNumber,psValue->us);
			usErreur = DEVIO_OK;
			break;
		case DEVIO_CHANNEL_INTERFACE:
			DevIODbSetChannelInterfaceStatut("",
							psPassport->sId.ulObjectNumber,psValue->us);
			usErreur = DEVIO_OK;
			break;
		case DEVIO_CHANNEL :
			DevIODbSetChannelStatut("",
								psPassport->sId.ulObjectNumber,psValue->us, "" );
			usErreur = DEVIO_OK;
			break;
		case DEVIO_EQUIPMENT_INTERFACE :
			DevIODbSetInterfaceEqStatut("", 
								psPassport->sId.ulObjectNumber,psValue->us);
			usErreur = DEVIO_OK;

			break;
		case DEVIO_EQUIPMENT :
			DevIODbSetEquipementStatut("",
								psPassport->sId.ulObjectNumber,psValue->us);
			usErreur = DEVIO_OK;
			break ;
		case DEVIO_DATA_BOOL :
		case DEVIO_DATA_BYTE :
		case DEVIO_DATA_UCHAR :
		case DEVIO_DATA_CHAR :
		case DEVIO_DATA_USHORT : 
		case DEVIO_DATA_SHORT :       
		case DEVIO_DATA_UINT :
		case DEVIO_DATA_INT :
		case DEVIO_DATA_ULONG :
		case DEVIO_DATA_LONG :
		case DEVIO_DATA_FLOAT :
		case DEVIO_DATA_DOUBLE :	
		case DEVIO_DATA_ARRAY :
		case DEVIO_DATA_STRING :
		case DEVIO_DATA_STRUCTURE :
			// datation.
			if(psTime)
			{
				sTime=*psTime;
			}
			else
			{
				DevIOGetTime(&sTime);
			}

			{		
				USHORT usState = DEVIO_OK;
				if(psPassport->sMem.psData->sHeader.ulClients & DEVIO_WRITE_PENDING)
					usState = DEVIO_TEMPORIZE;
				usErreur = DevIODbSetIo2( psPassport, *psValue, &usState, sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE, bNoEvents );
				if (pusObjectState)
					*pusObjectState = usState;
			}
			break;
		case DEVIO_DATA_COUNTER:
			// on veut la valeur : tester si l'appli a bien dimensionné.
			if((psValue->sBuffer.pvData) && 
				(psPassport->sMem.psCounter->sValue.sBuffer.usLengthMax
													>= psValue->sBuffer.usLength	))
			{
				if(psValue->sBuffer.usLength !=0)
				{
					// copier les éléments du tableaux
					memcpy(psPassport->sMem.psCounter->sValue.sBuffer.pvData,
						psValue->sBuffer.pvData,psValue->sBuffer.usLength);
				}
				// indiquer la taille réelle
				psPassport->sMem.psCounter->sValue.sBuffer.usLength  =
													psValue->sBuffer.usLength ; 
				
				psPassport->sMem.psHeader->usStatus = DEVIO_BUSY;				
				usErreur = DEVIO_OK ;
			}
			else
			{
				usErreur = DEVIO_TOO_SMALL ;
			}
			// indiquer la taille max à l'application
			psValue->sBuffer.usLengthMax = 
				psPassport->sMem.psCounter->sValue.sBuffer.usLengthMax ;

			// rappeler le type d'éléments du tableau (CHAR, USHORT...)
			psValue->sBuffer.usObjectType =
				psPassport->sMem.psCounter->sValue.sBuffer.usObjectType ;
			break;
		case DEVIO_DATA_CHRONOMETER:
			// on veut la valeur : tester si l'appli a bien dimensionné.
			if((psValue->sBuffer.pvData) && 
				(psPassport->sMem.psChronometer->sValue.sBuffer.usLengthMax
													>= psValue->sBuffer.usLength	))
			{
				if(psValue->sBuffer.usLength !=0)
				{
					// copier les éléments du tableaux
					memcpy(psPassport->sMem.psChronometer->sValue.sBuffer.pvData,
						psValue->sBuffer.pvData,psValue->sBuffer.usLength);
				}
				// indiquer la taille réelle
				psPassport->sMem.psChronometer->sValue.sBuffer.usLength  =
													psValue->sBuffer.usLength ; 
				
				psPassport->sMem.psHeader->usStatus = DEVIO_BUSY;				
				usErreur = DEVIO_OK ;
			}
			else
			{
				usErreur = DEVIO_TOO_SMALL ;
			}
			// indiquer la taille max à l'application
			psValue->sBuffer.usLengthMax = 
				psPassport->sMem.psChronometer->sValue.sBuffer.usLengthMax ;

			// rappeler le type d'éléments du tableau (CHAR, USHORT...)
			psValue->sBuffer.usObjectType =
				psPassport->sMem.psChronometer->sValue.sBuffer.usObjectType ;
		
			break;

		case DEVIO_DATA_LOGICAL:
		case DEVIO_DATA_ALARM:
		case DEVIO_DATA_PHYSICAL:
			if(pusObjectState)
			{
				usObjectState = *pusObjectState;
			}
			else
			{
				usObjectState = DEVIO_OK;
			}

			if(psTime)
			{
				sTime=*psTime;
			}
			else
			{
				// datation.
				DevIOGetTime(&sTime);
			}

			usErreur = DevIODbSetInterpretedIo(psPassport,*psValue,*psValue,
											usObjectState,sTime);
			break ;
		default :
			// on  ne peut pas lire ce type d'object..
			usErreur = DEVIO_BAD_OBJECT ;
			break;
		}
	}	
	else
	{
		// cas des routage par exemple
		usErreur = DEVIO_OK;
	}

return(usErreur);
}

USHORT	DevIOWritePostMemory(_PDEVIO_PASSPORT psPassport,
							 //ED05122005 _PDEVIO_VALUE psValue
							 _PDEVIO_VALUE psPhysicalValue)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS;
_DEVIO_ID sId;
//USHORT usCmp;

	// écriture en mémoire préalable, avent écriture par l'interface équipement.

	// l'écriture peut être demandée avec la dernière valeur connue en mémoire..
	// exemple : écriture périodique ou routage..
	if(psPhysicalValue)
	{
		// suivant le type d'objet
		switch(psPassport->sId.usObjectType)
		{
		case DEVIO_BOARD :
			// Statut de la carte
			psPassport->psBoard->sHeader.usStatus = psPhysicalValue->us;
			usErreur = DEVIO_OK ;
			break;
		case DEVIO_CHANNEL :
			psPassport->psChannel->sHeader.usStatus = psPhysicalValue->us;
			usErreur = DEVIO_OK ;			
			break;
		case DEVIO_EQUIPMENT_INTERFACE :
			psPassport->psEquipmentInterface->sHeader.usStatus = psPhysicalValue->us;
			usErreur = DEVIO_OK ;			
			break;
		case DEVIO_EQUIPMENT :
			psPassport->psEquipmentInterface->sHeader.usStatus = psPhysicalValue->us;
			usErreur = DEVIO_OK ;
			break ;
		case DEVIO_BLOC :
			usErreur = DEVIO_OK ;
			break;
		case DEVIO_DATA_BOOL :
		case DEVIO_DATA_BYTE :
		case DEVIO_DATA_UCHAR :
		case DEVIO_DATA_CHAR :
		case DEVIO_DATA_USHORT : 
		case DEVIO_DATA_SHORT :       
		case DEVIO_DATA_UINT :
		case DEVIO_DATA_INT :
		case DEVIO_DATA_ULONG :
		case DEVIO_DATA_LONG :
		case DEVIO_DATA_FLOAT :
		case DEVIO_DATA_DOUBLE :	
			// valeur de l'object
			
			 //ED05122005 psPassport->sMem.psData->sValue = *psValue; 	

			//ED23032006 : sortie interne : générer un événement..
			psPassport->sMem.psData->sPhysicalValue = *psPhysicalValue; 	

			usErreur = DevIOGetIdentity(DEVIO_NO_NAME,
									psPassport->psEquipmentInterface->sHeader.hHandle,
									&sId);

			if(!usErreur && (sId.ulObjectNumber != 0))
			{
				DevIOOutputDataConvert(psPassport,
									 &psPassport->sMem.psData->sPhysicalValue,
									 &psPassport->sMem.psData->sElectricalValue);
				psPassport->sMem.psHeader->usStatus = DEVIO_BUSY;
			}
			else
			{
				// c'est une sortie interne, la valeur éléctrique sera mise à jour par
				// DevIOSetIO();
				psPassport->sMem.psHeader->usStatus = DEVIO_OK;
			}


			usErreur = DEVIO_OK ;
			break;

		case DEVIO_DATA_ARRAY :
		case DEVIO_DATA_STRING :
		case DEVIO_DATA_STRUCTURE :
			if (psPhysicalValue->sBuffer.pvData != 0 && 
				psPassport->sMem.psData->sPhysicalValue.sBuffer.usLengthMax >= psPhysicalValue->sBuffer.usLength)
			{
				if (psPhysicalValue->sBuffer.usLength != 0)
				{
					// copier les éléments du tableaux
					memcpy(psPassport->sMem.psData->sPhysicalValue.sBuffer.pvData,
						psPhysicalValue->sBuffer.pvData, psPhysicalValue->sBuffer.usLength);
				}
				// indiquer la taille réelle
				psPassport->sMem.psData->sPhysicalValue.sBuffer.usLength = psPhysicalValue->sBuffer.usLength ; 

				DevIOOutputDataConvert(psPassport,
										 &psPassport->sMem.psData->sPhysicalValue,
										 &psPassport->sMem.psData->sElectricalValue);
				
				psPassport->sMem.psHeader->usStatus = DEVIO_BUSY;				
				usErreur = DEVIO_OK ;
			}
			else
			{
				usErreur = DEVIO_TOO_SMALL ;
			}

			// indiquer la taille max à l'application
			psPhysicalValue->sBuffer.usLengthMax = 
				psPassport->sMem.psData->sPhysicalValue.sBuffer.usLengthMax ;

			// rappeler le type d'éléemnts du tableau (CHAR, USHORT...)
			psPhysicalValue->sBuffer.usObjectType =
				psPassport->sMem.psData->sPhysicalValue.sBuffer.usObjectType ;

			break;
		case DEVIO_DATA_COUNTER:

			// A VERIFIER SI ON EST PAS SUR DU COPIER / COLLER AVEC LES TABLEAUX. COUNTER => sBuffer ????


			// on veut la valeur : tester si l'appli a bien dimensionné.
			if((psPhysicalValue->sBuffer.pvData) && 
				(psPassport->sMem.psCounter->sValue.sBuffer.usLengthMax
													>= psPhysicalValue->sBuffer.usLength	))
			{
				if(psPhysicalValue->sBuffer.usLength !=0)
				{
					// copier les éléments du tableaux
					memcpy(psPassport->sMem.psCounter->sValue.sBuffer.pvData,
						psPhysicalValue->sBuffer.pvData,psPhysicalValue->sBuffer.usLength);
				}
				// indiquer la taille réelle
				psPassport->sMem.psCounter->sValue.sBuffer.usLength  =
													psPhysicalValue->sBuffer.usLength ; 
				
				psPassport->sMem.psHeader->usStatus = DEVIO_BUSY;				
				usErreur = DEVIO_OK ;
			}
			else
			{
				usErreur = DEVIO_TOO_SMALL ;
			}
			// indiquer la taille max à l'application
			psPhysicalValue->sBuffer.usLengthMax = 
				psPassport->sMem.psCounter->sValue.sBuffer.usLengthMax ;

			// rappeler le type d'éléments du tableau (CHAR, USHORT...)
			psPhysicalValue->sBuffer.usObjectType =
				psPassport->sMem.psCounter->sValue.sBuffer.usObjectType ;
			break;
		case DEVIO_DATA_CHRONOMETER:

			// A VERIFIER SI ON EST PAS SUR DU COPIER / COLLER AVEC LES TABLEAUX. CHRONOMETER => sBuffer ????


			// on veut la valeur : tester si l'appli a bien dimensionné.
			if((psPhysicalValue->sBuffer.pvData) && 
				(psPassport->sMem.psChronometer->sValue.sBuffer.usLengthMax
													>= psPhysicalValue->sBuffer.usLength	))
			{
				if(psPhysicalValue->sBuffer.usLength !=0)
				{
					// copier les éléments du tableaux
					memcpy(psPassport->sMem.psChronometer->sValue.sBuffer.pvData,
						psPhysicalValue->sBuffer.pvData,psPhysicalValue->sBuffer.usLength);
				}
				// indiquer la taille réelle
				psPassport->sMem.psChronometer->sValue.sBuffer.usLength  =
													psPhysicalValue->sBuffer.usLength ; 
				
				psPassport->sMem.psHeader->usStatus = DEVIO_BUSY;				
				usErreur = DEVIO_OK ;
			}
			else
			{
				usErreur = DEVIO_TOO_SMALL ;
			}
			// indiquer la taille max à l'application
			psPhysicalValue->sBuffer.usLengthMax = 
				psPassport->sMem.psChronometer->sValue.sBuffer.usLengthMax ;

			// rappeler le type d'éléments du tableau (CHAR, USHORT...)
			psPhysicalValue->sBuffer.usObjectType =
				psPassport->sMem.psChronometer->sValue.sBuffer.usObjectType ;
			break;
		case DEVIO_DATA_PHYSICAL:
			psPassport->sMem.psPhysical->dValue = psPhysicalValue->d ; 	
			usErreur = DEVIO_OK ;
			break ;
		case DEVIO_DATA_LOGICAL:	
			psPassport->sMem.psLogical->bValue = psPhysicalValue->b ; 	
			usErreur = DEVIO_OK ;
			break ;
		case DEVIO_DATA_ALARM:	
			psPassport->sMem.psAlarm->sLogical.bValue = psPhysicalValue->b ; 	
			usErreur = DEVIO_OK ;
			break ;
/*
		case DEVIO_DATA_COUNTER:
			for(usCmp = 0 ; usCmp < DEVIO_MAX_HOURS ; usCmp++)
				psPassport->sMem.psCounter->adValue[usCmp] = psValue[usCmp].d   ; 	
			usErreur = DEVIO_OK ;
			break;
		case DEVIO_DATA_CHRONOMETER:
			for(usCmp = 0 ; usCmp < DEVIO_MAX_HOURS ; usCmp++)
				psPassport->sMem.psChronometer->adValue[usCmp]= psValue[usCmp].d ; 	
			usErreur = DEVIO_OK ;
			break ;
*/
		default :
			// on  ne peut pas lire ce type d'object..
			usErreur = DEVIO_BAD_OBJECT ;
			break;
		}
	}	
	else
	{
		// cas des routage par exemple
		usErreur = DEVIO_OK;
	}

return(usErreur);
}


/*********************************************************************/
//
//   FONCTION: DevIOReadDataEquipment	
//
//   COMMENTAIRES: Lecture d'un object en équipement synchrone ou asynchrone.
//   Les objects peuvent être : des E/S unitaires, ou des E/S en bloc ou
//   des tableaux ou structures.
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

USHORT DevIOReadWriteDataEquipment(_PDEVIO_PASSPORT psPassport,_PDEVIO_VALUE psValue,
						_PDEVIO_STATUS psStatut, _PDEVIO_STATE pusObjectState,
						_PDEVIO_TIME psTime, enum e_DEVIO_Access usAcces, USHORT usRid, USHORT usPriorityMax, PCHAR* ppchLocked )
{
USHORT usErreur = DEVIO_BAD_PARAMETERS ;
PDEVIO_SRV_READWRITE psReqReadWrite ; // requête émise vers les interfaces équipements
ULONG ulTailleRequete ;
ULONG ulTimeAttenteReponse;
_PDEVIO_PASSPORT psPassportReadWrite;
_DEVIO_PASSPORT sPassportBloc;
_DEVIO_TIME sTime;
_DEVIO_VALUE sElectricalValue;
_DEVIO_ID sId;

	// on demande une lecture / écriture de la valeur d'une données ou de l'état et 
	// des statuts des carte, cannal, équipement..
	// par défaut : insignifiant ..
	DevIOUnsignifiant(psStatut,pusObjectState,psTime);

	if(psValue  || (usRid == DEVIO_RID_WRITE) )
	{
		if((((psPassport->sMem.psData->sHeaderIO.usIOType == DEVIO_INPUT) || 
			(psPassport->sMem.psData->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT) ) 
			&& (usRid == DEVIO_RID_READ)) ||
			(((psPassport->sMem.psData->sHeaderIO.usIOType == DEVIO_OUTPUT) || 
			(psPassport->sMem.psData->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT) ) 
			&& (usRid == DEVIO_RID_WRITE))  
			|| sDevIOInitialisation.bSimulation
			|| usAcces == DEVIO_IE_REQUEST)
		{

			usErreur = DevIOGetIdentity(DEVIO_NO_NAME,psPassport->psEquipmentInterface->sHeader.hHandle,
								&sId);

			if(!usErreur && (sId.ulObjectNumber == 0))
			{
				USHORT usState = DEVIO_OK;

				//ED23032006
				// c'est une entrée sortie dans l'équipement interne
				DevIOGetTime(&sTime);

				memset(&sElectricalValue, 0, sizeof sElectricalValue);

				// la valeur physique a été écrite en mémoire (DevioWritePostMemory)
				DevIOOutputDataConvert(psPassport,
									 &psPassport->sMem.psData->sPhysicalValue,
									 &sElectricalValue);
				
				// on a lu ou écrit la donnée en mémoire : on simule un évenement pour les classes..
				usErreur = DevIODbSetIo( psPassport, sElectricalValue, &usState, sTime );				

				if(psStatut)
				{
					psStatut->usBoard				= DEVIO_OK;
					psStatut->usEquipment			= DEVIO_OK ;
					psStatut->usEquipmentInterface	= DEVIO_OK;
					psStatut->iFreeCodification		= DEVIO_OK;
					psStatut->usChannelInterface	= DEVIO_OK;
					psStatut->usChannel				= DEVIO_OK;

				}

				if(pusObjectState)
					*pusObjectState	= usErreur ;

				// ED le 31/8/2006 Ok : on peut relacher les accès à la mémoire : on ne craint plus de perdre
				// une valeur écrite, par une action de lecture...
//				DevIOLogMsg("DevIOReadWriteDataEquipment","Sem Clear ");
	
//				if(usAcces != DEVIO_INTERNAL) // ED le 20/9/2006
//					DosSemClear(hDevIOAcces);
			}
			else
			{
				usErreur = DEVIO_OK ;
				// allouer la requete DEVIO_READ à émettre vers les interfaces équipements
				psReqReadWrite = DevioAllocReqReadWriteData(psPassport,&ulTailleRequete);

				if(psReqReadWrite)
				{
					// on teste si l'interface équipment est opérationnel
					if(psPassport->psEquipmentInterface->sHeader.usStatus == DEVIO_OK )
					{
						// on teste si l'équipement est connecté
						if(psPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION || 
							(psPassport->psEquipment->usStateConnection != DEVIO_EQUIPMENT_CONNECTION && usRid == DEVIO_RID_WRITE && usAcces == DEVIO_IE_REQUEST)||
							(strstr(psPassport->psEquipmentInterface->aucArguments,"-DW")) )
						{
							// on crée la requête de lecture à émettre vers l'interface protocole
							// adresse de l'équipement
							strcpy(psReqReadWrite->aucEquipmentAddress,
												psPassport->psEquipment->aucAddress);

							strcpy(psReqReadWrite->aucEquipmentParameters,
												psPassport->psEquipment->aucParameters);

							//ED le 12/4/2007 on remplace la ligne si dessus par le if else:
							// possibilité d'appel entrant sur un canal qui n'est pas
							// réservé en sortant pour l'équipement..
							if((psPassport->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S) &&
								(psPassport->psEquipment->ausChannelNumber[psPassport->psEquipment->usEquipmentChannelOffset] 
									== psPassport->psEquipment->usChannelNumberInUse))
							{
								strcpy(psReqReadWrite->aucEquipmentCallAddress,
									psPassport->psEquipment->aucCallAddress[psPassport->psEquipment->usEquipmentChannelOffset]);
							}
							else if (psPassport->psEquipment->usEquipmentChannelOffset == DEVIO_UNSIGNIFIANT_S &&
									psPassport->psEquipment->ausChannelNumber[0] == 0 &&
									psPassport->psEquipment->aucCallAddress[0][0] != '\0')
							{
								strcpy(psReqReadWrite->aucEquipmentCallAddress, psPassport->psEquipment->aucCallAddress[0]);
							}
							else
							{
								// le canal sur lequel on est connecté ne correspond pas à un canal possible en  sortant => 
								// on ne connait pas la CALL adresse..
								strcpy(psReqReadWrite->aucEquipmentCallAddress,"");
							}

							// handle de l'équipement
							psReqReadWrite->hEquipmentHandle = 
										psPassport->psEquipment->sHeader.hHandle;

							// identité de la variable pour une mise à jour en retour interface
							psReqReadWrite->sHeader.sPassport = *psPassport;
							
							// initialisation des statuts aux dernières valeurs connues
							psReqReadWrite->sHeader.sStatus.usBoard	= 
									psPassport->psBoard->sHeader.usStatus;
							
							// type d'I/O
							psReqReadWrite->usBlocTypeIO = psPassport->sMem.psData->sHeaderIO.usIOType;
							
							if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
							{
								psReqReadWrite->sHeader.sStatus.usChannel		=  DEVIO_OK; 
								// nom de la couche de gestion du canal (nom de la boite APIRIC)
								sprintf(psReqReadWrite->sHeader.aucChannelInterface,"%s%s",
									pszDevIONameServeur,
									psPassport->psChannel->sHeader.aucName);
								// adresse du canal ex COM1
								strcpy(psReqReadWrite->sHeader.aucChannelAddress,
												psPassport->psChannel->aucAddress);

								psReqReadWrite->sHeader.ulInactivityDelay = 
									sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psPassport->psChannel->usChannelParametersNumber].ulInactivityDetectionDelay;

								psReqReadWrite->sHeader.ulSessionDelay = 
									sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psPassport->psChannel->usChannelParametersNumber].ulTimeOutSession;
							}
							else
							{
								//pas de canal !! pourtant l'équipement est connecté !!!)
								psReqReadWrite->sHeader.sStatus.usChannel = DEVIO_NO_DATA ;
										psPassport->psChannel->sHeader.usStatus; 
								// nom de la couche de gestion du canal (nom de la boite APIRIC)
								strcpy(psReqReadWrite->sHeader.aucChannelInterface,"");
								// adresse du canal ex COM1
								strcpy(psReqReadWrite->sHeader.aucChannelAddress,"");

								psReqReadWrite->sHeader.ulInactivityDelay = 0 ;
								psReqReadWrite->sHeader.ulSessionDelay = 0 ;
							}
							// attention ne pas recpier le statut de l'équipement qui peut
							// etre DEVIO_CONNECT et durant l'échange passe à DEVIO_DECONNECT
							// mais si l'interface equipement oublie la mise à jour
							// on reconnecte !!!
							psReqReadWrite->sHeader.sStatus.usEquipment	= DEVIO_OK ;

							psReqReadWrite->sHeader.sStatus.usEquipmentInterface = 
									psPassport->psEquipmentInterface->sHeader.usStatus;

							// on se placera en attente de la réponse 
							ulTimeAttenteReponse = DEVIO_WAIT_MUTEX_INFINI ;

							psReqReadWrite->sHeader.ulTimeOut = psPassport->psEquipment->ulTimeOut;		
							psReqReadWrite->sHeader.usNumberOfRetry = psPassport->psEquipment->usMaxRetry ;

					
							// positionner le mutex pour attente
							if(psPassport->sMem.psData->sHeader.ulClients & DEVIO_FIRST_ACCESS)
							{
								// premier acces à la donnée pour l'interface equipement.
								psReqReadWrite->sHeader.usFirstLastAcces = DEVIO_ACCES_FIRST ;
								psPassport->sMem.psData->sHeader.ulClients &= ~DEVIO_FIRST_ACCESS;
							}
							else
							{
								// premier acces à la donnée pour l'interface equipement.
								psReqReadWrite->sHeader.usFirstLastAcces = DEVIO_ACCES_N ;
							}
							// on vérifie si la donnée est en bloc

							// ED - CF 02/05/06: possibilité d'écriture unitaire d'une sortie en bloc

							if( (psPassport->ulNumBloc != DEVIO_UNSIGNIFIANT) && 
								((usRid != DEVIO_RID_WRITE) || ((usRid == DEVIO_RID_WRITE)
								&& (!DevioGetFlagSingleWrite(psPassport->psEquipment,psPassport->psBloc)) ) ))

							//if(psPassport->ulNumBloc != DEVIO_UNSIGNIFIANT)  
							{
								// donnée en bloc, c'est donc le bloc qui est délaré en scrutation.
								// on réupère les information sur le bloc

								usErreur = DevIOGetPassport("",psPassport->psBloc->sHeader.hHandle,
																				&sPassportBloc) ;
								// c'est le bloc qui est déclenché 
								psPassportReadWrite = &sPassportBloc ;
						
							}
							else
							{
								// donnée unitaire, c'est elle seule qu'on scrute ou écrit

								// ED 25/9/2006 : elle est unitaire sur le plan de l'écriture/lecture, mais
								// elle fait partie d'un bloc => on fait suivre l'@ et les param du bloc

								if(DevioGetFlagSingleWrite(psPassport->psEquipment,psPassport->psBloc))
								{
									strcpy(psReqReadWrite->aucBlocAddress,
												psPassport->psBloc->sHeaderIO.aucAddress);
									// paramètres
									strcpy(psReqReadWrite->aucBlocParameters,
														psPassport->psBloc->sHeaderIO.aucParameters);
								}
								else
								{
									strcpy(psReqReadWrite->aucBlocAddress,"");
									// paramètres
									strcpy(psReqReadWrite->aucBlocParameters,"");
								}

								// dns tout les cas c'est le passport de l'infos..
								psPassportReadWrite = psPassport ;
								usErreur = DEVIO_OK;
							}
							
							if(!usErreur)
							{
								// on sait si c'est un bloc ou une donnée unitaire. 
								// on initialise la requête
								usErreur = DevIoReqReadWrite(psPassportReadWrite, psReqReadWrite, ulTailleRequete);
							}
						}
						else
						{
							// on retourne les dernières valeurs connues ou les valeurs rafraichies lors de 
							// l'accès synchrone
							usErreur = DevIOReadWriteDataMemory(psPassport,psValue,
															psStatut,pusObjectState,psTime,usRid);

							usErreur = DEVIO_DISCONNECTION ;
							// équipement non connecté : il faut connecté d'abord...
							if(psStatut)
								psStatut->usEquipment = DEVIO_DISCONNECTION ;
							if(pusObjectState)
								*pusObjectState		  = DEVIO_DISCONNECTION ;
						}
					}
					else
					{
						// on retourne les dernières valeurs connues ou les valeurs rafraichies lors de 
						// l'accès synchrone
						usErreur = DevIOReadWriteDataMemory(psPassport,psValue,
														psStatut,pusObjectState,psTime,usRid);

						// l'interface équipement n'est pas chargée..
						usErreur = DEVIO_NOT_FOUND ;
						
						if(psStatut)
						{
							psStatut->usEquipment = DEVIO_SYSTEM_ERROR ;
							psStatut->usEquipmentInterface	= 
											psPassport->psEquipmentInterface->sHeader.usStatus;
						}
						if(pusObjectState)
							*pusObjectState	= DEVIO_SYSTEM_ERROR ;
					}


					if(!usErreur)
					{
						// ED JR le 03/5/2006 Ok : on peut relacher les accès à la mémoire : on ne craint plus de perdre
						// une valeur écrite, par une action de lecture...
//						DevIOLogMsg("DevIOReadWriteDataEquipment","Sem Clear ");

//						if(usAcces != DEVIO_INTERNAL) // ED le 20/9/2006
//							DosSemClear(hDevIOAcces);
				
						// émission et traitement de l'accès
						usErreur = DevIOProcessReqInterfaceEq2(psPassport,
											usRid, usPriorityMax,
											(PDEVIO_SRV_HEADER)psReqReadWrite, 
											ulTailleRequete, usAcces, pusObjectState,
											psStatut, ulTimeAttenteReponse, ppchLocked);

						if(usErreur)
						{
							// on n'a pas trouvé l'interface..
							if(psStatut)
								psStatut->usEquipment			= DEVIO_SYSTEM_ERROR ;

							if(pusObjectState)
								*pusObjectState				= DEVIO_SYSTEM_ERROR;

							DevIODbSetInterfaceEqStatut("",
									psPassport->ulNumEquipmentInterface,
									DEVIO_NOT_FOUND);
							if(psStatut)
								psStatut->usEquipmentInterface = DEVIO_NOT_FOUND ;
						}
						else // sinon on est en asynchrone ou synchrone
						{
							// on retourne les dernières valeurs connues ou les valeurs rafraichies lors de 
							// l'accès synchrone
							usErreur = DevIOReadWriteDataMemory(psPassport,psValue,
															psStatut,pusObjectState,psTime,usRid);

						}
					}
					else
					{
//						DevIOLogMsg("DevIOReadWriteDataEquipment","Sem Clear ");
//						if(usAcces != DEVIO_INTERNAL) // ED le 20/9/2006
//							DosSemClear(hDevIOAcces);
					}
				// libérer le message
				MemFree(psReqReadWrite);
				}
				else
				{
					// on n'a pa pu allouer la requète de lecture
					usErreur = DEVIO_SYSTEM_ERROR ;

					if(psStatut)
					{
						psStatut->usEquipment = DEVIO_SYSTEM_ERROR ;
					}

					if(pusObjectState)
						*pusObjectState	= DEVIO_SYSTEM_ERROR ;

					// ED JR le 03/5/2006 Ok : on peut relacher les accès à la mémoire : on ne craint plus de perdre
					// une valeur écrite, par une action de lecture...
//					DevIOLogMsg("DevIOReadWriteDataEquipment","Sem Clear ");
					
//					if(usAcces != DEVIO_INTERNAL) // ED le 20/9/2006
//						DosSemClear(hDevIOAcces);
				}
			}
		} 
		else // c'est une sortie pure !!!
		{
			// on retourne les dernières valeurs connues ou les valeurs rafraichies lors de 
			// l'accès synchrone
			usErreur = DevIOReadWriteDataMemory(psPassport,psValue,
											psStatut,pusObjectState,psTime,usRid);

			usErreur = DEVIO_ILLEGAL ;

			if(psStatut)
				{
					psStatut->usEquipment = DEVIO_ILLEGAL ;
				}

			if(pusObjectState)
				*pusObjectState	= DEVIO_ILLEGAL ;

			// ED JR le 03/5/2006 Ok : on peut relacher les accès à la mémoire : on ne craint plus de perdre
			// une valeur écrite, par une action de lecture...
//			DevIOLogMsg("DevIOReadWriteDataEquipment","Sem Clear ");
			
//			if(usAcces != DEVIO_INTERNAL) // ED le 20/9/2006
//				DosSemClear(hDevIOAcces);

		}

	}// si psValue == NULL => DEVIO_BAD_PARAMETERS

return(usErreur);
}


//****************************************************************************
//
// FONCTION:  DevIORW()		
//
//   COMMENTAIRES:							 
//	 
//	Cette fonction permet les échanges des données suivantes en lecture écritures
//
//   PARAMETRES:
//
//
//   CODE DE RETOUR:		
//
//    DEVIO_OK:			fonction correstement utilisé.	
//    
//
//*****************************************************************************
USHORT DevIORead2( PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess, _PDEVIO_VALUE psValue,
					  _PDEVIO_STATUS pusStatus, _PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId )
{
	return DevIORead3( pszName, hDevIOHandle, usAccess, psValue, pusStatus, pusObjectState,
					  psTime, psDevIOId, DEVIO_PRIORITY_HIGHT );
}

USHORT DevIORead3( PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess, _PDEVIO_VALUE psValue,
					  _PDEVIO_STATUS pusStatus, _PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId, USHORT usPriorityMax )
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dabs cette version
_DEVIO_PASSPORT sPassport ;

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
//			DevIOLogMsg("DevIORead","Start %s",sPassport.sId.aucName);

			if(psDevIOId)
			{
				// retourner les informations
				*psDevIOId = sPassport.sId ;  

				if(DevIOIsConvertedData(&sPassport) )
				{
					// on indique que le type est forcé en DOUBLE
					psDevIOId->usObjectType |= DEVIO_DATA_TYPE_2_DOUBLE ;
				}
			}

			// y a t-il une interface equipement??
			if((!sPassport.psEquipmentInterface) || 
				_stricmp(sPassport.psEquipmentInterface->sHeader.aucName,INTERFEQ_NULL) ==0 )  
			{
				// non donc c'est une donnée interne :l'acces nepeut-ête que mémoire
				usAccess = DEVIO_MEMORY;
			}


			switch(usAccess)
			{
			case 	DEVIO_SYNCHRONE:
			case 	DEVIO_ASYNCHRONE:
			case 	DEVIO_PERIODIC:
			case 	DEVIO_EVENT:
			case 	DEVIO_INTERNAL:
				if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
				{
					// ED et JR le 3/5/2006
//					DevIOLogMsg("DevIORead","Sem Request (A Synchrone Periodic)");
//					if(usAccess != DEVIO_INTERNAL) // ED le 20/9/2006
//						usErreur = DosSemRequest(hDevIOAcces,SEM_INDEFINITE_WAIT);
						usErreur = DEVIO_OK;

					if(!usErreur)
					{
						// l'entité est active..
						usErreur = DevIOReadWriteDataEquipment( &sPassport, psValue,
										pusStatus, pusObjectState, psTime, usAccess, DEVIO_RID_READ, usPriorityMax, NULL );
					}
				}
				else
				{
					// l'entité est inactive :on ne déclenche rien d'autre que les accès mémoires
					usErreur = DevIOReadWriteDataMemory(&sPassport,psValue,
											pusStatus,pusObjectState,psTime,DEVIO_RID_READ);
					
					// l'état inhibition prédomine par rapport à l'état réél.
					if(pusObjectState)
						*pusObjectState = DEVIO_INHIBITION;
				}

				break ;
			case 	DEVIO_MEMORY:
				if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
				{
					usErreur = DevIOReadWriteDataMemory(&sPassport,psValue,
											pusStatus,pusObjectState,psTime,DEVIO_RID_READ);
				}
				else
				{
					usErreur = DevIOReadWriteDataMemory(&sPassport,psValue,
											pusStatus,pusObjectState,psTime,DEVIO_RID_READ);
					// l'état inhibition prédomine par rapport à l'état réél.
					if(pusObjectState)
						*pusObjectState = DEVIO_INHIBITION;
				}
				break ;

			default :
				// type d'accès inconnu.
				usErreur = DEVIO_BAD_PARAMETERS ;
				break;

			}

//			DevIOLogMsg("DevIORead","Stop %s",sPassport.sId.aucName);
		}
		else
		{
			// donnée inconnue.. comme le soldat a part que lui est devenu
			// célèbre
			DevIOIdUnsignifiant(psDevIOId);
		}
	}
	else
	{
		usErreur = DEVIO_WAIT_INIT ;
	}

return(usErreur);
}


USHORT DevIOInternalCommand(_DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psPhysicalValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PBOOL pbInternalCmd)
{
USHORT usErreur = DEVIO_OK;
PSZ pszCmdPrefix;
PSZ pszEquipmentName = "";
PSZ pszCmdName = "";
_DEVIO_ID sDevIOId;
PDEVIO_DISCOVERY_EXTENSION psEqDiscoveryExtension;
CHAR   pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];

	*pbInternalCmd = FALSE;

	pszCmdPrefix = strstr(sPassport.sId.aucName,":_");

	// le nom commence-t-il par '_' (avec éventuellement un nom d'équipement devant)
	if(pszCmdPrefix)
	{
		*pbInternalCmd = TRUE ;
		// la commande est relative à un object à nom long => cela porte sur une commande
		// attachée à un équipement
		*pszCmdPrefix = 0 ; // on sépare l'équipement de la commande
		pszEquipmentName = sPassport.sId.aucName ;
		// on se place derrière ':'
		pszCmdName = pszCmdPrefix+1 ;
	}
	else if(sPassport.sId.aucName[0] == '_')
	{
		*pbInternalCmd = TRUE ;
		// Ajout CF 13/03/07 initialisation
		pszCmdName = sPassport.sId.aucName;
	}

	if(*pbInternalCmd)
	{
		// traitement de la commande..
		if(_stricmp(pszCmdName,DEVIO_CNX_COMMAND) == 0 )
		{
			usAccess = DEVIO_ASYNCHRONE ;

			// connexion / déconnexin équipement.
			if(psPhysicalValue->b == TRUE)
			{
				_DEVIO_PASSPORT sPassportInfo;
				USHORT usCnxChannel;
				PCHAR pszRequiredChannel = 0, pszRequiredAddress = 0;

				// connexion de l'équipement.
				DevIOLogMsg("DevIOInternalCommand","start DevIOConnect3 %s",pszEquipmentName);

				sprintf( pszObjectName, "%s%c%s", pszEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_CNX_CHANNEL );
				usErreur = DevIOGetPassport(pszObjectName, DEVIO_NO_HANDLE, &sPassportInfo);
				if ( !usErreur )
				{
					usCnxChannel = sDevIODb[DEVIO_DATA_USHORT].sMem.psData[sPassportInfo.sId.ulObjectNumber].sPhysicalValue.us;
					usErreur = DevIOGetPassport(pszEquipmentName,DEVIO_NO_HANDLE,&sPassportInfo);
					if (usCnxChannel < DEVIO_MAX_CHANNEL_EQ && sPassportInfo.psEquipment->ausChannelNumber[usCnxChannel] != DEVIO_UNSIGNIFIANT)
					{
						DEVIO_OBJECT_NUMBER usNumChannel = sPassportInfo.psEquipment->ausChannelNumber[usCnxChannel];
						_PDEVIO_CHANNEL psChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel]);

						pszRequiredChannel = psChannel->sHeader.aucName;
						pszRequiredAddress = sPassportInfo.psEquipment->aucCallAddress[usCnxChannel];
					}
				}

				usErreur = DevIOConnect3(pszEquipmentName,DEVIO_NO_HANDLE,
						usAccess,
						0,0,0,	// timeout, session = par défaut dans la base
						pusStatus,pusObjectState,
						psTime, &sDevIOId,
						NULL,
						FALSE, pszRequiredChannel, pszRequiredAddress, DEVIO_UNSIGNIFIANT_S);

				DevIOLogMsg("DevIOInternalCommand","stop DevIOConnect3 %s",pszEquipmentName);
			}
			else
			{
				// déconnexion de l'équipement.
				DevIOLogMsg("DevIOInternalCommand","start DevIODisconnect2 %s",pszEquipmentName);

				usErreur = DevIOGetExtension(pszEquipmentName,
									DEVIO_NO_HANDLE,
									DEVIO_UNSIGNIFIANT_S, 
									DEVIO_REFERENCE_EXTENSION_DISCOVERY,&psEqDiscoveryExtension);
				
				if(usErreur == DEVIO_NOT_FOUND)
				{
					usErreur = DevIODisconnect2(pszEquipmentName,DEVIO_NO_HANDLE,
								usAccess, pusStatus, pusObjectState,
								psTime,&sDevIOId,NULL);
				}
				else
				{
					//ED le 28/4/2008: dans  le cas ou les applications font n'importent quoi et pilotent les CNX indépendamment
					// des autodécouvertes et auto-conf..on favorise l'autodécouverte..
					DevIOLogMsg("DevIOInternalCommand","Differ DevIODisconnect2 %s on discovery",pszEquipmentName);
				}

				DevIOLogMsg("DevIOInternalCommand","stop DevIODisconnect2 %s",pszEquipmentName);

			}
		}
		else if(_stricmp(pszCmdName,DEVIO_POLLING_COMMAND) == 0 )
		{
			// connexion / déconnexin équipement.
			if(psPhysicalValue->b == TRUE)
			{
				// connexion de l'équipement.
				DevIOLogMsg("DevIOInternalCommand","start DevIOActivePeriodic2 %s",pszEquipmentName);
				usErreur = DevIOActivePeriodic2(pszEquipmentName,DEVIO_NO_HANDLE,NULL);
				DevIOLogMsg("DevIOInternalCommand","stop DevIOActivePeriodic2 %s",pszEquipmentName);

			}
			else
			{
				usErreur = DevIODesactivePeriodic2(pszEquipmentName,DEVIO_NO_HANDLE,NULL );	
			}
		}
		else if(_stricmp(pszCmdName,DEVIO_ENTITY_IOCTRL) == 0 )
		{
			// c'est une commande d'IOCTRL
			if(strlen(pszEquipmentName))
			{
				DevIOLogMsg("DevIOInternalCommand","start DevIODbSetIoCtrlEquipment %s = %u",pszEquipmentName,psPhysicalValue->us);

				switch(psPhysicalValue->us)
				{
				case DEVIO_READ_ALL_HISTORICALS_INCOMING_CALL_DATA:
				case DEVIO_READ_ALL_ALARMS_HISTORICALS:
				case DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_ALARMS:
				case DEVIO_READ_ALL_NOT_ALARMS_HISTORICALS:
				case DEVIO_READ_ALL_REALTIME_AND_NOT_HISTORICAL_ALARMS:
				case DEVIO_READ_ALL_HISTORICALS_DATA:
				case DEVIO_READ_ALL_REALTIME_DATA:
				case DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_INCOMING_CALL_DATA:
				case DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_DATA:
				case DEVIO_CONNECT_READ_ALL_REALTIME_AND_HISTORICAL_DATA:
				case DEVIO_READ_REALTIME_DATA_GROUP_0:
				case DEVIO_READ_REALTIME_DATA_GROUP_1:
				case DEVIO_READ_REALTIME_DATA_GROUP_2:
				case DEVIO_READ_REALTIME_DATA_GROUP_3:
				case DEVIO_READ_REALTIME_DATA_GROUP_4:
				case DEVIO_READ_REALTIME_DATA_GROUP_5:
				case DEVIO_READ_REALTIME_DATA_GROUP_6:
				case DEVIO_READ_REALTIME_DATA_GROUP_7:
				case DEVIO_READ_REALTIME_DATA_GROUP_8:
				case DEVIO_READ_REALTIME_DATA_GROUP_9:
				case DEVIO_SET_CURRENT_TIME:
				case DEVIO_EXTEND_SESSION_TIME:
					DevIODbSetIoCtrlEquipment(pszEquipmentName,DEVIO_BUSY);
					break;

				default:
					break;
				}

				// commande sur un équipement
				switch(psPhysicalValue->us)
				{
				case DEVIO_READ_ALL_HISTORICALS_INCOMING_CALL_DATA:
					// elle porte sur un équipement
					usErreur = DevIOReadAllHistoricalsIncomingCallData(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					break;


				case DEVIO_READ_ALL_ALARMS_HISTORICALS:
					// elle porte sur un équipement
					usErreur = DevIOReadAllHistoricalsAlarms(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					break;

				case DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_ALARMS:
					usErreur = DevIOReadAllHistoricalsAlarms(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					if(usErreur == DEVIO_NOT_FOUND)
						psPhysicalValue->us = DEVIO_READ_ALL_REALTIME_DATA;

					usErreur = DevIOReadAllRealTimeData(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					if (usErreur == DEVIO_NOT_FOUND && psPhysicalValue->us != DEVIO_READ_ALL_REALTIME_DATA)
					{
						psPhysicalValue->us = DEVIO_READ_ALL_ALARMS_HISTORICALS;
						usErreur = DEVIO_OK;
					}
					break;

				case DEVIO_READ_ALL_NOT_ALARMS_HISTORICALS:
					usErreur = DevIOReadAllHistoricalsNotAlarms(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					break;
	
				case DEVIO_READ_ALL_REALTIME_AND_NOT_HISTORICAL_ALARMS:
					usErreur = DevIOReadAllHistoricalsNotAlarms(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					if(usErreur == DEVIO_NOT_FOUND)
						psPhysicalValue->us = DEVIO_READ_ALL_REALTIME_DATA;

					usErreur = DevIOReadAllRealTimeData(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					if (usErreur == DEVIO_NOT_FOUND && psPhysicalValue->us != DEVIO_READ_ALL_REALTIME_DATA)
					{
						psPhysicalValue->us = DEVIO_READ_ALL_NOT_ALARMS_HISTORICALS;
						usErreur = DEVIO_OK;
					}
					break;

				case DEVIO_READ_ALL_HISTORICALS_DATA:
					// elle porte sur un équipement
					usErreur = DevIOReadAllHistoricalsData(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					break;

				case DEVIO_READ_ALL_REALTIME_DATA:
					// elle porte sur un équipement
					usErreur = DevIOReadAllRealTimeData(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					break;

				case DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_INCOMING_CALL_DATA:
					usErreur = DevIOReadAllHistoricalsIncomingCallData(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					if(usErreur == DEVIO_NOT_FOUND)
						psPhysicalValue->us = DEVIO_READ_ALL_REALTIME_DATA;

					usErreur = DevIOReadAllRealTimeData(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					if (usErreur == DEVIO_NOT_FOUND && psPhysicalValue->us != DEVIO_READ_ALL_REALTIME_DATA)
					{
						psPhysicalValue->us = DEVIO_READ_ALL_HISTORICALS_INCOMING_CALL_DATA;
						usErreur = DEVIO_OK;
					}
					break;

				case DEVIO_CONNECT_READ_ALL_REALTIME_AND_HISTORICAL_DATA:
					usErreur = DevIOConnectAndReadAll(sPassport, usAccess, psPhysicalValue,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					if (usErreur == DEVIO_CONNECTION)
					{
						// Déjà connecté
						psPhysicalValue->us = DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_DATA;
						// Passer au case suivant
					}
					else
						break;

				case DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_DATA:
					usErreur = DevIOReadAllHistoricalsData(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					if(usErreur == DEVIO_NOT_FOUND)
						psPhysicalValue->us = DEVIO_READ_ALL_REALTIME_DATA;

					usErreur = DevIOReadAllRealTimeData(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd);
					if (usErreur == DEVIO_NOT_FOUND && psPhysicalValue->us != DEVIO_READ_ALL_REALTIME_DATA)
					{
						psPhysicalValue->us = DEVIO_READ_ALL_HISTORICALS_DATA;
						usErreur = DEVIO_OK;
					}
					break;

				case DEVIO_STOP_AUTOCNX:
					DevIOStopAutoConnect(&sPassport);
					DevIODbSetIoCtrlEquipment(pszEquipmentName,DEVIO_OK);
					break;

				case DEVIO_RESTART_AUTOCNX:
					DevIORestartAutoConnect(&sPassport);
					DevIODbSetIoCtrlEquipment(pszEquipmentName,DEVIO_OK);
					break;

				case DEVIO_STOP_OSET:
					DevIOStopOSET(&sPassport);
					DevIODbSetIoCtrlEquipment(pszEquipmentName,DEVIO_OK);
					break;

				case DEVIO_RESTART_OSET:
					DevIORestartOSET(&sPassport);
					DevIODbSetIoCtrlEquipment(pszEquipmentName,DEVIO_OK);
					break;

				case DEVIO_READ_REALTIME_DATA_GROUP_0:
				case DEVIO_READ_REALTIME_DATA_GROUP_1:
				case DEVIO_READ_REALTIME_DATA_GROUP_2:
				case DEVIO_READ_REALTIME_DATA_GROUP_3:
				case DEVIO_READ_REALTIME_DATA_GROUP_4:
				case DEVIO_READ_REALTIME_DATA_GROUP_5:
				case DEVIO_READ_REALTIME_DATA_GROUP_6:
				case DEVIO_READ_REALTIME_DATA_GROUP_7:
				case DEVIO_READ_REALTIME_DATA_GROUP_8:
				case DEVIO_READ_REALTIME_DATA_GROUP_9:
					usErreur = DevIOReadRealTimeDataByGroup(sPassport, usAccess,
										pusStatus, pusObjectState,
										psTime, psDevIOId, pbInternalCmd, psPhysicalValue->us - DEVIO_READ_REALTIME_DATA_GROUP_0);
					break;

				case DEVIO_SET_CURRENT_TIME:
					usErreur = DevIOSetCurrentTime(&sPassport);
					DevIODbSetIoCtrlEquipment(pszEquipmentName,DEVIO_OK);
					break;

				case DEVIO_EXTEND_SESSION_TIME:
					usErreur = DevIOExtendConnectionTime(&sPassport);
					DevIODbSetIoCtrlEquipment(pszEquipmentName, DEVIO_OK);
					break;

				default:
					usErreur = DEVIO_NOT_FOUND;
					break;
				}

				if (usErreur == DEVIO_NOT_FOUND)
				{
					USHORT usOkStatus, usKoStatus;
					BOOL ok = DevIOIOCTRLEndStatus( psPhysicalValue->us, &usOkStatus, &usKoStatus );

					//complement DDM6854
					if (ok)
						DevIOWriteMemory(&sPassport,psPhysicalValue,pusObjectState,psTime, FALSE);
					else
						usOkStatus = DEVIO_OK;
					DevIODbSetIoCtrlEquipment(pszEquipmentName, usOkStatus);
				}

				DevIOLogMsg("DevIOInternalCommand",
						"%s : Historicals CompleteSinceLastIOCTRL %lu UnCompleteSinceLastIOCTRL %lu InProcessSinceLastIOCTRL %lu",
											sPassport.psEquipment->sHeader.aucName,
											sPassport.psEquipment->usNumberOfHistoricalsCompleteSinceLastIOCTRL,
											sPassport.psEquipment->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL,
											sPassport.psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL );
				DevIOLogMsg("DevIOInternalCommand",
						"%s : RealTime CompleteSinceLastIOCTRL %lu UnCompleteSinceLastIOCTRL %lu InProcessSinceLastIOCTRL %lu",
											sPassport.psEquipment->sHeader.aucName,
											sPassport.psEquipment->usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL,
											sPassport.psEquipment->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL,
											sPassport.psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL );

				DevIOLogMsg("DevIOInternalCommand","stop DevIODbSetIoCtrlEquipment %s = %u",pszEquipmentName,psPhysicalValue->us);

				usErreur = DEVIO_OK;
			}
		}
		else
		{
			*pbInternalCmd = FALSE;
		}
	}

return usErreur;
}

BOOL DevIOIOCTRLEndStatus( USHORT usIOCTRLvalue, PUSHORT pusOkStatus, PUSHORT pusKoStatus )
{
	BOOL bOk = TRUE;
	switch ( usIOCTRLvalue )
	{
	case DEVIO_READ_ALL_HISTORICALS_INCOMING_CALL_DATA:
	case DEVIO_READ_ALL_ALARMS_HISTORICALS:
	case DEVIO_READ_ALL_NOT_ALARMS_HISTORICALS:
	case DEVIO_READ_ALL_HISTORICALS_DATA:
		*pusKoStatus = DEVIO_HISTORICAL_DATA_UNCOMPLETE;
		*pusOkStatus = DEVIO_HISTORICAL_DATA_COMPLETE;
		break;

	case DEVIO_READ_ALL_REALTIME_AND_NOT_HISTORICAL_ALARMS:
	case DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_INCOMING_CALL_DATA:
	case DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_DATA:
	case DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_ALARMS:
	case DEVIO_READ_ALL_REALTIME_DATA:
	case DEVIO_CONNECT_READ_ALL_REALTIME_AND_HISTORICAL_DATA:
	case DEVIO_READ_REALTIME_DATA_GROUP_0:
	case DEVIO_READ_REALTIME_DATA_GROUP_1:
	case DEVIO_READ_REALTIME_DATA_GROUP_2:
	case DEVIO_READ_REALTIME_DATA_GROUP_3:
	case DEVIO_READ_REALTIME_DATA_GROUP_4:
	case DEVIO_READ_REALTIME_DATA_GROUP_5:
	case DEVIO_READ_REALTIME_DATA_GROUP_6:
	case DEVIO_READ_REALTIME_DATA_GROUP_7:
	case DEVIO_READ_REALTIME_DATA_GROUP_8:
	case DEVIO_READ_REALTIME_DATA_GROUP_9:
		*pusKoStatus = DEVIO_REALTIME_DATA_UNCOMPLETE;
		*pusOkStatus = DEVIO_REALTIME_DATA_COMPLETE;
		break;
	default:
		bOk = FALSE;
		break;
	}
	return bOk;
}

BOOL DevIOIOCTRLEnded( UCHAR auchEquipmentName[], USHORT usStatus )
{
BOOL bEnded = FALSE;
USHORT usErreur;
_DEVIO_PASSPORT sPassportInfo ;
CHAR   pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
USHORT usIOCTRLvalue = 0;

	sprintf( pszObjectName, "%s%c%s", auchEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_EQPT_IOCTRL_COMMAND );
	usErreur = DevIOGetPassport(pszObjectName,DEVIO_NO_HANDLE,&sPassportInfo);

	if ( !usErreur )
	{
		USHORT usOkStatus, usKoStatus;
		usIOCTRLvalue = sDevIODb[DEVIO_DATA_USHORT].sMem.psData[sPassportInfo.sId.ulObjectNumber].sPhysicalValue.us;
		bEnded = DevIOIOCTRLEndStatus( usIOCTRLvalue, &usOkStatus, &usKoStatus ) &&
					(usStatus == usKoStatus || usStatus == usOkStatus);
	}

	DevIOLogMsg("DevIOIOCTRLEnded","Object name %s: %s. IOCTRL: %u %u %u", pszObjectName, DevIOStatus2Text (usErreur), usIOCTRLvalue, usStatus, bEnded);
	return bEnded;
}

//****************************************************************************
//
// FONCTION:  DevIORW()		
//
//   COMMENTAIRES:							 
//	 
//	Cette fonction permet les échanges des données suivantes en lecture écritures
//
//   PARAMETRES:
//
//
//   CODE DE RETOUR:		
//
//    DEVIO_OK:			fonction correstement utilisé.	
//    
//
//*****************************************************************************
USHORT DevIOWrite3(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psPhysicalValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId, BOOL bNoEvents, PCHAR* ppchLocked)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dabs cette version
_DEVIO_PASSPORT sPassport ;
BOOL	bInternalCmd;
BOOL	bTrigger = FALSE;
BOOL	bOverwrite = FALSE;

	DevIOUnsignifiant(pusStatus, pusObjectState, psTime);

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			usErreur = DevIOInternalCommand(sPassport, usAccess, psPhysicalValue,
						  pusStatus,pusObjectState,psTime,psDevIOId,&bInternalCmd);

			if(!bInternalCmd)
			{
				if(psDevIOId)
				{
					// retourner les informations
					*psDevIOId = sPassport.sId ;  

					if(DevIOIsConvertedData(&sPassport) )
					{
						// on indique que le type est forcé en DOUBLE
						psDevIOId->usObjectType |= DEVIO_DATA_TYPE_2_DOUBLE ;
					}
				}

				// y a t-il une interface equipement??
				if(sPassport.psEquipmentInterface == 0 || 
					_stricmp(sPassport.psEquipmentInterface->sHeader.aucName,INTERFEQ_NULL) == 0 ||
					strstr(sPassport.sMem.psHeaderGlobalIO->sHeaderIO.aucParameters, "-MEMO") != 0)
				{
					// non donc c'est une donnée interne :l'acces ne peut-ête que mémoire
					usAccess = DEVIO_MEMORY;
					DevIOLogMsg("DevIOWrite","<%s>: -MEMO", sPassport.sId.aucName);
				}
				else if(strstr(sPassport.psEquipmentInterface->aucArguments,"-OVERWRITE") != 0)
				{
					usAccess = DEVIO_REMEMBER_WRITE;

					bTrigger = sPassport.ulNumBloc != DEVIO_UNSIGNIFIANT && strstr(sPassport.sMem.psHeaderGlobalIO->sHeaderIO.aucParameters, "-TRGR") != 0;

					DevIOLogMsg("DevIOWrite","<%s>: -OVERWRITE(IE)%s", sPassport.sId.aucName, bTrigger ? " -TRGR" : "");
				}
				else if((sPassport.ulNumBloc != DEVIO_UNSIGNIFIANT)
					&& ((bOverwrite = (strstr(sPassport.psBloc->sHeaderIO.aucParameters, "-OVERWRITE") != 0))
						|| strstr(sPassport.psBloc->sHeaderIO.aucParameters, "-ONTRGR") != 0))
				{
					if (bOverwrite != FALSE)
						usAccess = DEVIO_REMEMBER_WRITE;

					bTrigger = strstr(sPassport.sMem.psHeaderGlobalIO->sHeaderIO.aucParameters, "-TRGR") != 0;
					DevIOLogMsg("DevIOWrite","<%s>: %s%s", sPassport.sId.aucName, bOverwrite ? "-OVERWRITE(Bloc)" : "-ONTRGR", bTrigger ? " -TRGR" : "");
				}
				else
				{
					DevIOLogMsg("DevIOWrite","<%s>: %s", sPassport.sId.aucName, DevIOAcces2Text(usAccess));
				}
			
				
				switch(usAccess)
				{
				case 	DEVIO_SYNCHRONE:
				case 	DEVIO_ASYNCHRONE:
					// dans ce cas la demande est issues de l'application :
					if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
					{
						// il faut au préalable positionner la valeur demandée dans la mémoire avec l'état
						// DEVIO_BUSY
						usErreur = DevIOWritePostMemory(&sPassport,psPhysicalValue);

						if(!usErreur)
						{
							// l'écriture sera faite avec la valeur en mémoure
							// l'entité est active..
							usErreur = DevIOReadWriteDataEquipment( &sPassport, psPhysicalValue,
												pusStatus, pusObjectState, psTime, usAccess, DEVIO_RID_WRITE, DEVIO_PRIORITY_HIGHT, ppchLocked );
						}
					}
					else
					{
						// l'état inhibition prédomine par rapport à l'état réél.
						if(pusObjectState)
							*pusObjectState = DEVIO_INHIBITION;
					}
					break;
				case 	DEVIO_PERIODIC:
				case 	DEVIO_EVENT:
				case    DEVIO_IE_REQUEST :
				case	DEVIO_INTERNAL:
					// l'écriture sera faite avec la valeur en mémoure
					if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
					{
						// l'entité est active..
						usErreur = DevIOReadWriteDataEquipment( &sPassport, psPhysicalValue,
										pusStatus, pusObjectState, psTime, usAccess, DEVIO_RID_WRITE, DEVIO_PRIORITY_HIGHT, ppchLocked );
					}
					else
					{
						// l'entité est inactive :on ne déclenche rien d'autre que les accès mémoires
						usErreur = DevIOReadWriteDataMemory(&sPassport,psPhysicalValue,
												pusStatus,pusObjectState,psTime,DEVIO_RID_WRITE);
						
						// l'état inhibition prédomine par rapport à l'état réél.
						if(pusObjectState)
							*pusObjectState = DEVIO_INHIBITION;
					}

					break ;
				case DEVIO_REMEMBER_WRITE:
					sPassport.sMem.psHeader->ulClients |= DEVIO_WRITE_PENDING;

				case 	DEVIO_MEMORY:
					// test si inhibé ?
					if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
					{
						usErreur = DevIOWriteMemory(&sPassport, psPhysicalValue, pusObjectState, psTime, bNoEvents);

						if(!usErreur)
						{
							usErreur = DevIOReadWriteDataMemory(&sPassport,psPhysicalValue,
													pusStatus,pusObjectState,psTime,DEVIO_RID_WRITE);

							if (bTrigger)
							{
								DevIOAddPeriodicRW(&sPassport.psEquipmentInterface->pPeriodicAcces,
													(_PDEVIO_OBJECT_GLOBAL_HEADER_IO)sPassport.psBloc,
													sPassport.psBloc->sHeader.hHandle,
													DEVIO_EVENT, 0, DEVIO_BLOC);
							}
						}
						else
						{
							sPassport.sMem.psHeader->ulClients &= ~DEVIO_WRITE_PENDING;
						}
					}
					else
					{
						sPassport.sMem.psHeader->ulClients &= ~DEVIO_WRITE_PENDING;
						usErreur = DevIOReadWriteDataMemory(&sPassport,psPhysicalValue,
													pusStatus,pusObjectState,psTime,DEVIO_RID_WRITE);

						// l'état inhibition prédomine par rapport à l'état réél.
						if(pusObjectState)
							*pusObjectState = DEVIO_INHIBITION;
					}
					

					break ;
				


				default :
					// type d'accès inconnu.
					usErreur = DEVIO_BAD_PARAMETERS ;
					break;

				}
			}
			else
			{
				// récupérer tous les adress DB liées à cette données de type CMD INTERNE et son
				// identité (Handle, type, num...
				usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

				if(!usErreur)
				{
					// écriture en mémoire, car CMD INTERNE...
					usErreur = DevIOWriteMemory(&sPassport,psPhysicalValue,pusObjectState,psTime, bNoEvents);
				}
			}
		}
		else
		{
			// donnée inconnue.. comme le soldat a part que lui est devenu
			// célèbre
			DevIOIdUnsignifiant(psDevIOId);
		}
	}
	else
	{
		usErreur = DEVIO_WAIT_INIT ;
	}

return(usErreur);
}

USHORT DevIOWrite2(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
	enum e_DEVIO_Access usAccess, _PDEVIO_VALUE psPhysicalValue,
	_PDEVIO_STATUS pusStatus, _PDEVIO_STATE pusObjectState,
	_PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId)
{
	return DevIOWrite3(pszName, hDevIOHandle, usAccess, psPhysicalValue, pusStatus, pusObjectState, psTime, psDevIOId, FALSE, NULL);
}


DEVIO_API USHORT DevIOWriteAllOutput(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dabs cette version
_DEVIO_PASSPORT sPassport ;
USHORT usObjectType;
DEVIO_OBJECT_NUMBER usCmp;
_PDEVIO_DATA psData; // pointeur sur les structures mémoires d'E/S
_PDEVIO_BLOC psBloc;
_PDEVIO_EQUIPMENT psEquipment;

	// on demande l'émettre toutes les sorties vers un équipement.
	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			switch(sPassport.sId.usObjectType)
			{
			case DEVIO_EQUIPMENT:
				// on demande la connection d'un équipement.
				break;
			default:
				usErreur = DEVIO_BAD_PARAMETERS ;
			}

			if(!usErreur)
			{
				// on recherche toutes les sorties de l'équipement :
				// elles sont en bloc ou non : si en bloc, seuls les blocs sont transmis.
				for(usObjectType = DEVIO_DATA_BOOL ; usObjectType < DEVIO_DATA_STRING ; usObjectType++)
				{
					for(usCmp = 0 ; usCmp < sDevIODb[usObjectType].ulNumber ; usCmp++)
					{
						psData = &(sDevIODb[usObjectType].sMem.psData[usCmp]);
						
						psEquipment = 
							&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psData->sHeaderIO.ulEquipmentNumber];

						// si l'entrée n'est pas une info interne de nom "_Xxxx"
						if( (psData->sHeader.aucName[0] != '_') && ((psData->sHeaderIO.usIOType == DEVIO_OUTPUT) || 
							(psData->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT) ) && 
							(psData->sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT ) &&
							(_stricmp(psEquipment->sHeader.aucName,sPassport.sId.aucName ) == 0)		)
						{
							// sortie ou entrée sortie dans le bon equipement, non de type BLOC
							// On envoie sa dernière valeur
							usErreur = DevIOWrite2(DEVIO_NO_NAME,psData->sHeader.hHandle,
													DEVIO_ASYNCHRONE, &(psData->sPhysicalValue),
													NULL,NULL,NULL,NULL);
						}
					}	
				}
			
				// écriture des blocs de sorties
				for( usCmp = 0; usCmp < sDevIODb[DEVIO_BLOC].ulNumber; usCmp++ )
				{
					psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[usCmp];
					if(psBloc->sHeaderIO.ulEquipmentNumber != DEVIO_UNSIGNIFIANT)
					{
						psEquipment = 
							&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psBloc->sHeaderIO.ulEquipmentNumber];
						
						if( ((psBloc->sHeaderIO.usIOType == DEVIO_OUTPUT) || 
							(psBloc->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT) ) && 
							(_stricmp(psEquipment->sHeader.aucName,sPassport.sId.aucName ) == 0)		)
						{
							// sortie ou entrée sortie dans le bon equipement, non de type BLOC
							// On envoie sa dernière valeur
							usErreur = DevIOWrite2(DEVIO_NO_NAME,
													psBloc->psIdElt[0].sMem.psData->sHeader.hHandle,
													DEVIO_ASYNCHRONE, 
													&(psBloc->psIdElt[0].sMem.psData->sPhysicalValue),
													NULL,NULL,NULL,NULL);
						}
					}
				}
 			}
		}
	}

return(usErreur);
}

struct DevIOReadAllRealTimeData_ScanUserData {
	_PDEVIO_PASSPORT psPassport;
	PCHAR pchOptionGroup;
	USHORT usErreur;
	BOOL bUsePeriodicity;
};

BOOL DevIOReadAllRealTimeData_ScanBlocs(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
_PDEVIO_BLOC psBloc;
struct DevIOReadAllRealTimeData_ScanUserData *pUserData = (struct DevIOReadAllRealTimeData_ScanUserData *)userdata;

	psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[usObjectNumber];
	if ((psBloc->sHeaderIO.usIOType == DEVIO_INPUT || psBloc->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT)
		&& ((pUserData->bUsePeriodicity && psBloc->sHeaderIO.ulPeriodicity) ||
			(!pUserData->bUsePeriodicity && strstr(psBloc->sHeaderIO.aucParameters, pUserData->pchOptionGroup) != 0))
		&& (psBloc->usNumberOfObjects > 1 || (psBloc->usNumberOfObjects == 1 && psBloc->asIdElt[0].ulObjectNumber != DEVIO_UNSIGNIFIANT))
		)
	{
		pUserData->psPassport->psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL	+= 1;
		DevIOAddPeriodicRW(&pUserData->psPassport->psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psBloc, psBloc->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_BLOC);
		pUserData->usErreur = DEVIO_OK;
	}

	return FALSE; // Don't stop
}

BOOL DevIOReadAllRealTimeData_ScanData(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usBlocNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
_PDEVIO_DATA  psData;
struct DevIOReadAllRealTimeData_ScanUserData *pUserData = (struct DevIOReadAllRealTimeData_ScanUserData *)userdata;

	psData = &(sDevIODb[usObjectType].sMem.psData[usObjectNumber]);

	if ( ( psData->sHeaderIO.usIOType == DEVIO_INPUT || psData->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT )
		&& psData->sHeader.aucName[0] != '_'
		&& ((pUserData->bUsePeriodicity && psData->sHeaderIO.ulPeriodicity) ||
			(!pUserData->bUsePeriodicity && strstr(psData->sHeaderIO.aucParameters, pUserData->pchOptionGroup) != 0)))
	{
		pUserData->psPassport->psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL	+= 1;
		DevIOAddPeriodicRW(&pUserData->psPassport->psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psData, psData->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_BLOC);
		pUserData->usErreur = DEVIO_OK;
	}

	return FALSE; // Don't stop
}

USHORT DevIOReadAllRealTimeData(_DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PBOOL pbInternalCmd)
{
// demande de lecture de toutes les données temps réel d'un même équipement.
USHORT usErreur = DEVIO_NOT_FOUND;
_PDEVIO_BLOC psBloc; // pointeur sur les structures mémoires d'E/S
_PDEVIO_DATA  psData;
USHORT usDataType ;
DEVIO_OBJECT_NUMBER usCmp;
_DEVIO_ID	sIdEquipment;
struct DevIOReadAllRealTimeData_ScanUserData userdata;

	// trouver le numéro d'équipement associé à la variable de demande de lecture en bloc des Histos
	DevIOGetIdentity(DEVIO_NO_NAME,sPassport.psEquipment->sHeader.hHandle,&sIdEquipment);

if (sDevIOInitialisation.bUseIndexes)
{
	userdata.psPassport = &sPassport;
	userdata.usErreur = usErreur;
	userdata.pchOptionGroup = "";
	userdata.bUsePeriodicity = TRUE;
	DevIOIndexScanBlocs(sIdEquipment.ulObjectNumber, FALSE /* NoBloc exclu */, &DevIOReadAllRealTimeData_ScanBlocs, &userdata);
	DevIOIndexScanDataInBloc(sIdEquipment.ulObjectNumber, DEVIO_UNSIGNIFIANT /* NoBloc */, DEVIO_UNSIGNIFIANT_S, &DevIOReadAllRealTimeData_ScanData, &userdata);
	usErreur = userdata.usErreur;
}
else
{
	for( usCmp = 0; usCmp < sDevIODb[DEVIO_BLOC].ulNumber; usCmp++ )
	{
		psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[usCmp];
		if (psBloc->sHeaderIO.ulEquipmentNumber != DEVIO_UNSIGNIFIANT)
		{
			if( psBloc->sHeader.aucName[0] != 0 )
			{
				if (psBloc->sHeaderIO.ulEquipmentNumber == sIdEquipment.ulObjectNumber
					 &&
					(psBloc->sHeaderIO.usIOType == DEVIO_INPUT || psBloc->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT)
					&& psBloc->sHeaderIO.ulPeriodicity
					&& (psBloc->usNumberOfObjects > 0)
					)
				{
					sPassport.psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL	+= 1;
					DevIOAddPeriodicRW(&sPassport.psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psBloc, psBloc->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_BLOC);
					usErreur = DEVIO_OK;
		  		}
			}
		}
	}
	if (sDevIOInitialisation.bReadNoBlockRealTime)
	{
		// pour chaque entité dans le type
		for(usDataType = DEVIO_DATA_BOOL ; usDataType <= DEVIO_DATA_STRING ; usDataType++)
		{
		for(usCmp = 0 ; usCmp < sDevIODb[usDataType].ulNumber ; usCmp++)
			{
				psData = &(sDevIODb[usDataType].sMem.psData[usCmp]);

				if ( psData->sHeader.aucName[0] != 0 )
				{
				if ( psData->sHeaderIO.ulEquipmentNumber == sIdEquipment.ulObjectNumber &&
					psData->sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT &&
						( psData->sHeaderIO.usIOType == DEVIO_INPUT || psData->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT ) &&
						psData->sHeader.aucName[0] != '_' && psData->sHeaderIO.ulPeriodicity )
					{
						sPassport.psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL	+= 1;
						DevIOAddPeriodicRW(&sPassport.psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psData, psData->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_BLOC);
						usErreur = DEVIO_OK;
		  			}
				}
			}
		}
	}
}
	
return usErreur;
}

USHORT DevIOReadRealTimeDataByGroup(_DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PBOOL pbInternalCmd,
					  USHORT usGroup)
{
// demande de lecture de toutes les données temps réel d'un même équipement.
USHORT usErreur = DEVIO_NOT_FOUND;
_PDEVIO_BLOC psBloc; // pointeur sur les structures mémoires d'E/S
_PDEVIO_DATA  psData;
USHORT usDataType ;
DEVIO_OBJECT_NUMBER usCmp;
_DEVIO_ID	sIdEquipment;
CHAR achOptionGroup[15];
struct DevIOReadAllRealTimeData_ScanUserData userdata;

	strcpy(achOptionGroup, "-GRP");
	achOptionGroup[strlen("-GRP")] = '0' + usGroup;
	achOptionGroup[strlen("-GRP") + 1] = '\0';

	// trouver le numéro d'équipement associé à la variable de demande de lecture en bloc des Histos
	DevIOGetIdentity(DEVIO_NO_NAME,sPassport.psEquipment->sHeader.hHandle,&sIdEquipment);

if (sDevIOInitialisation.bUseIndexes)
{
	userdata.psPassport = &sPassport;
	userdata.usErreur = usErreur;
	userdata.pchOptionGroup = achOptionGroup;
	userdata.bUsePeriodicity = FALSE;
	DevIOIndexScanBlocs(sIdEquipment.ulObjectNumber, FALSE /* NoBloc exclu */, &DevIOReadAllRealTimeData_ScanBlocs, &userdata);
	DevIOIndexScanDataInBloc(sIdEquipment.ulObjectNumber, DEVIO_UNSIGNIFIANT /* NoBloc */, DEVIO_UNSIGNIFIANT_S, &DevIOReadAllRealTimeData_ScanData, &userdata);
	usErreur = userdata.usErreur;
}
else
{
	for( usCmp = 0; usCmp < sDevIODb[DEVIO_BLOC].ulNumber; usCmp++ )
	{
		psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[usCmp];
		if (psBloc->sHeaderIO.ulEquipmentNumber != DEVIO_UNSIGNIFIANT)
		{
			if( psBloc->sHeader.aucName[0] != 0 )
			{
				if (psBloc->sHeaderIO.ulEquipmentNumber == sIdEquipment.ulObjectNumber
					 && (psBloc->sHeaderIO.usIOType == DEVIO_INPUT || psBloc->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT)
					&& strstr(psBloc->sHeaderIO.aucParameters, achOptionGroup) != 0
					&& (psBloc->usNumberOfObjects > 0)
					)
				{
					sPassport.psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL	+= 1;
					DevIOAddPeriodicRW(&sPassport.psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psBloc, psBloc->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_BLOC);
					usErreur = DEVIO_OK;
		  		}
			}
		}
	}

	// pour chaque entité dans le type
	for(usDataType = DEVIO_DATA_BOOL ; usDataType <= DEVIO_DATA_STRING ; usDataType++)
	{
		for(usCmp = 0 ; usCmp < sDevIODb[usDataType].ulNumber ; usCmp++)
		{
			psData = &(sDevIODb[usDataType].sMem.psData[usCmp]);

			if ( psData->sHeader.aucName[0] != 0 )
			{
				if ( psData->sHeaderIO.ulEquipmentNumber == sIdEquipment.ulObjectNumber &&
					psData->sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT &&
					( psData->sHeaderIO.usIOType == DEVIO_INPUT || psData->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT ) &&
					psData->sHeader.aucName[0] != '_' && strstr(psData->sHeaderIO.aucParameters, achOptionGroup) != 0 )
				{
					sPassport.psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL	+= 1;
					DevIOAddPeriodicRW(&sPassport.psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psData, psData->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_BLOC);
					usErreur = DEVIO_OK;
		  		}
			}
		}
	}
}
	
return usErreur;
}

DEVIO_API USHORT DevIOWrite(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psPhysicalValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId)
{
USHORT usErreur;

	usErreur = DevIoDBLock("DevIOWrite");

	if(!usErreur)
	{
		PCHAR pchLocked = "DevIOWrite";
		usErreur = DevIOWrite3(pszName, hDevIOHandle, usAccess, psPhysicalValue, pusStatus, pusObjectState,
						psTime, psDevIOId, FALSE, &pchLocked);

		if (pchLocked != NULL)
			DevIoDBUnLock(pchLocked);
	}

return(usErreur);
}

DEVIO_API USHORT DevIORead(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId)
{
USHORT usErreur;

	usErreur = DevIoDBLock("DevIORead");

	if(!usErreur)
	{
		usErreur = DevIORead2(pszName, hDevIOHandle, usAccess, psValue, pusStatus, pusObjectState,
						psTime, psDevIOId);


		DevIoDBUnLock("DevIORead");
	}

return(usErreur);
}


