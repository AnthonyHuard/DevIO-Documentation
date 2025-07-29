/******************************************************************************/
//
// NOM DU FICHIER: readwritehisto.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de lecture écriture d'enregistrement historiques d'équipement,
//   périodique
//   synchrones ou asynchrones.
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			22/08/2002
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

#include "DevioArchives.h"
#include "indexes.h"

_DEVIO_HISTOLINK sDevioHistoLink;

extern USHORT DevIOAddPeriodicRW(PVOID *ppPeriodicAcces, _PDEVIO_OBJECT_GLOBAL_HEADER_IO psHeaderGlobalIO, _DEVIO_OBJECT_HANDLE hObjectHandle,
							 USHORT usDevIOAccess, ULONG ulPeriodicity, USHORT usObjectType);

extern USHORT DevioRedundancyRouteRealTimeHistorical (PSZ pszSource, PDEVIO_SRV_HISTORICAL pRequest, USHORT usPriority, BOOL bUnsollicited);
USHORT DevIOResetPeriodicPending(_PDEVIO_PASSPORT psPassport);
USHORT DevIOReqSetPointers2(PCHAR pchSource, USHORT usRid, PVOID pRequest, ULONG ulRequestSize);

typedef struct _DevIoThreadHistoParam{
	UCHAR						 uacInterfaceEquipment[DEVIO_LEN_OBJECT_LONG_NAME+1];
	PDEVIO_SRV_HISTORICAL_RECORD psReqHistoRecord;
}DEVIO_THREAD_HISTO_RECORD,*PDEVIO_THREAD_HISTO_RECORD;

HANDLE hHistoQueueEvent = 0;
CRITICAL_SECTION hmutHistoQueue;
typedef struct _DevIoHistoQueueElement {
	struct _DevIoHistoQueueElement *next;
	PDEVIO_SRV_HISTORICAL_RECORD histo;
	ULONG size;
} DEVIO_HISTO_QUEUE_ELEMENT, *PDEVIO_HISTO_QUEUE_ELEMENT;
PDEVIO_HISTO_QUEUE_ELEMENT pHistoQueueFirstAlarm = 0, pHistoQueueLastAlarm = 0;
PDEVIO_HISTO_QUEUE_ELEMENT pHistoQueueFirstValue = 0, pHistoQueueLastValue = 0;
ULONG nbHistoInQueue = 0;

VOID DevioSetHistoPending(VOID)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
_DEVIO_PASSPORT sPassport;

	sValue.l = nbHistoInQueue;
	// datation
	DevIOGetTime(&sTime);

	DevIOFindGroupServerOPC(DEVIO_HISTO_PENDING,DEVIO_NO_HANDLE,DEVIO_DATA_LONG,
								aucGroupOPC,aucNameChange);

	// on transmet le reflet via OPC
	// Handle de la réponse
	sPassport.sId.usObjectType = DEVIO_SERVER;
	sPassport.sId.hObjectHandle = DEVIO_OPC_HISTO_PENDING_HANDLE;
	// valeur de l'information réponse

	usErreur = DevIOSetDataServerOPC(DEVIO_HISTO_PENDING,
							&sPassport,// il ne sera pas utilisé !!
							DEVIO_DATA_LONG,
							sValue ,
							DEVIO_OK,
							sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
}

VOID DevIOPushHisto( PDEVIO_SRV_HISTORICAL_RECORD histo, ULONG size, BOOL alarm )
{
	PDEVIO_HISTO_QUEUE_ELEMENT e = (PDEVIO_HISTO_QUEUE_ELEMENT)MemAlloc( sizeof( DEVIO_HISTO_QUEUE_ELEMENT ) );
	e->histo = histo;
	e->next = 0;
	e->size = size;
	DevIOLogMsg("DevIOPushHisto","%p %lu %s (total: %lu)", histo, size, alarm ? "ALARM" : "VALUE", nbHistoInQueue);
	EnterCriticalSection( &hmutHistoQueue );

	if (histo != 0)
		nbHistoInQueue += histo->usNumberOfRecords;

	if ( alarm != 0 )
	{
		if ( pHistoQueueLastAlarm != 0 )
		{
			pHistoQueueLastAlarm->next = e;
			pHistoQueueLastAlarm = e;
		}
		else
		{
			pHistoQueueFirstAlarm = pHistoQueueLastAlarm = e;
		}
	}
	else
	{
		if ( pHistoQueueLastValue != 0 )
		{
			pHistoQueueLastValue->next = e;
			pHistoQueueLastValue = e;
		}
		else
		{
			pHistoQueueFirstValue = pHistoQueueLastValue = e;
		}
	}

	SetEvent( hHistoQueueEvent );
	LeaveCriticalSection( &hmutHistoQueue );
}

PDEVIO_SRV_HISTORICAL_RECORD DevIOPullHistoW(ULONG wait, PULONG psize)
{
	PDEVIO_SRV_HISTORICAL_RECORD h = 0;
	if ( wait != 0 )
		WaitForSingleObject( hHistoQueueEvent, wait );

	EnterCriticalSection( &hmutHistoQueue );

	if ( pHistoQueueFirstAlarm != 0 )
	{
		PDEVIO_HISTO_QUEUE_ELEMENT tmp = pHistoQueueFirstAlarm;
		h = pHistoQueueFirstAlarm->histo;
		*psize = pHistoQueueFirstAlarm->size;
		pHistoQueueFirstAlarm = pHistoQueueFirstAlarm->next;
		if ( pHistoQueueFirstAlarm == 0 )
			pHistoQueueLastAlarm = 0;
		MemFree( (PCHAR)tmp );
	}
	else if ( pHistoQueueFirstValue != 0 )
	{
		PDEVIO_HISTO_QUEUE_ELEMENT tmp = pHistoQueueFirstValue;
		h = pHistoQueueFirstValue->histo;
		*psize = pHistoQueueFirstValue->size;
		pHistoQueueFirstValue = pHistoQueueFirstValue->next;
		if ( pHistoQueueFirstValue == 0 )
			pHistoQueueLastValue = 0;
		MemFree( (PCHAR)tmp );
	}

	if ( h != 0 )
		nbHistoInQueue -= h->usNumberOfRecords;

	LeaveCriticalSection( &hmutHistoQueue );

	return h;
}

PDEVIO_SRV_HISTORICAL_RECORD DevIOPullHisto( BOOL wait, PULONG psize )
{
	PDEVIO_SRV_HISTORICAL_RECORD h = DevIOPullHistoW( 0, psize );
	if ( h == 0 && wait )
		h = DevIOPullHistoW( INFINITE, psize );
	DevIOLogMsg("DevIOPullHisto","%p %s (total: %lu)", h, h != 0 ? h->sRecord[0].usRecordType == 2 ? "ALARM" : "VALUE" : "", nbHistoInQueue);
	return h;
}

/*********************************************************************/
//
//   FONCTION: DevIOWriteHistoMemory	
//
//   COMMENTAIRES: Ecriture des attributs des descripteurs historiques en mémoire
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
USHORT DevIOWriteHistoMemory(_PDEVIO_PASSPORT psPassport,
							_PDEVIO_HISTORICAL_ATTRIBUTS psHistoValue)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS;

	// l'écriture peut être demandée avec la dernière valeur connue en mémoire..
	// exemple : écriture périodique ou routage..
	if(psHistoValue)
	{
		// suivant le type d'objet
		switch(psPassport->sId.usObjectType)
		{
		case DEVIO_DATA_HISTORICAL:
			psPassport->sMem.psHeader->usStatus = DEVIO_BUSY;
			psPassport->sMem.psHistorical->sHistoAttributs = *psHistoValue ;
			usErreur = DEVIO_OK ;
			break;
		default :
			break;
		}
	}

return(usErreur);
}

/*********************************************************************/
//
//   FONCTION: DevIOReadWriteHistoMemory	
//
//   COMMENTAIRES: Lecture des attributs fichiers en mémoire
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
USHORT	DevIOReadWriteHistoMemory(_PDEVIO_PASSPORT	psPassport,_PDEVIO_HISTORICAL_ATTRIBUTS psHistoValue,
						  _PDEVIO_STATUS psStatut,_PDEVIO_STATE pusState,
						  _PDEVIO_TIME psTime,USHORT usRid)
{
USHORT usErreur = DEVIO_BAD_PARAMETERS;

	// on demande une lecture mémoire des attributs fichiers historiques, de l'état et des statuts
	// carte, cannal, équipement..
	// par défaut : insignifiant ..
	DevIOUnsignifiant(psStatut,pusState,psTime);

	switch(psPassport->sId.usObjectType)
	{
	case DEVIO_DATA_HISTORICAL :
		if(psStatut)
		{
			// Statut de la carte
			psStatut->usBoard = psPassport->sMem.psBoard->sHeader.usStatus;
			// Statut du canal
			psStatut->usChannel = psPassport->sMem.psChannel->sHeader.usStatus ;
			// Statut de l'interface de l'équipement
			psStatut->usEquipmentInterface = psPassport->sMem.psEquipmentInterface->sHeader.usStatus ;
			psStatut->usEquipment = psPassport->sMem.psEquipment->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		if(psHistoValue)
		{
			// Extraire la valeur de l'object : les attributs fichiers..
			*psHistoValue = psPassport->sMem.psHistorical->sHistoAttributs ; 	
			usErreur = DEVIO_OK ;
		}
		if(pusState)
		{
			// Extraire l'état de l'objet
			*pusState = psPassport->sMem.psData->sHeader.usStatus ;
			usErreur = DEVIO_OK ;
		}
		// horodatage de l'entité
		if(psTime)
		{
			*psTime = psPassport->sMem.psHeader->sTime ;
		}
		break;
	default :
		// on  ne peut pas lire ce type d'object..
		usErreur = DEVIO_BAD_OBJECT ;
		break;
	}

return(usErreur);
}

/*********************************************************************/
//
//   FONCTION: DevIOReadWriteHistoResponse	
//
//   COMMENTAIRES: Traitement de la réponse interface équipement
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
USHORT DevIOReadWriteHistoResponse(USHORT usRid, _PDEVIO_PASSPORT psPassport,
							 PDEVIO_SRV_HISTORICAL psReqHisto,
							 _PDEVIO_HISTORICAL_ATTRIBUTS psHistoValue,
							_PDEVIO_STATUS psStatut, _PDEVIO_STATE pusState,
							_PDEVIO_TIME psTime)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	if(psReqHisto->sHeader.usAcces == DEVIO_PERIODIC || psReqHisto->sHeader.usAcces == DEVIO_EVENT)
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
	// on extrait la valeur, l'état l'horodatade et les statuts de la requête
	// pour les indiquer à l'application.

	DevIOLogMsg("DevIOReadWriteHistoResponse","usNumBloc %u Type %u",psPassport->ulNumBloc,
					psPassport->sId.usObjectType);												

	// les historiques peuvent être accompagnés d'un bloc de données (identiques aux bloc d'E/S)
	if(psPassport->ulNumBloc == DEVIO_UNSIGNIFIANT)
	{
		// le fichier est unitaire
		switch(psPassport->sId.usObjectType)
		{
		case DEVIO_DATA_HISTORICAL :	
			{
				// on retoure les informations attributs des fichiers historiques 
				// locaux et equipement
				if(psHistoValue)
					*psHistoValue = psReqHisto->sHistorical;
				// datation
				if(psTime)
					*psTime = psReqHisto->sTime; 
				// dernier état connu actuel
				if(pusState)
					*pusState = psReqHisto->usState   ;
				// statut liaison, interface eq, equipement....
				if(psStatut)
					*psStatut = psReqHisto->sHeader.sStatus ;

				//ED le 06/01/2008  pour mieux suivre les complete-uncomplete sur
				// non présence d'historiques
				if(usRid == DEVIO_RID_HISTORICAL)
//				if(psReqHisto->usState == DEVIO_TASK_STOP)
				{
					// mettre à jour les IOCTRL State de l'équipement qu reflète le
					// COMPLETE ou UNCOMPLETE
					DevIOSetEquipementIOCTRLState(psPassport->psEquipment,
									DEVIO_DATA_HISTORICAL,
									psReqHisto->usState,psReqHisto->sHeader.usAcces);
				}
		
				// beau boulot..on a fini;
				// on met à jour la base avec les valeurs et les statuts et états
				DevIODbSetIOHistoAllAttributs(psPassport,
									psReqHisto->sHistorical,
									psReqHisto->sHeader.sStatus,
									psReqHisto->usState,
									psReqHisto->sTime);


				// ED  le 16/5/2008: mémorsantion du contexte histo retourné par le protocole
				if(strlen(psReqHisto->sHistorical.achIEContext))
					strcpy(psPassport->sMem.psHistorical->sHistoAttributs.achIEContext,psReqHisto->sHistorical.achIEContext);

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
		// non supporté dans cette version 
	}


	if(psReqHisto->sHeader.usAcces == DEVIO_SYNCHRONE)
	{
		// terminé.. on libère le client qui est en attente sur sémaphore
		// créer un sémaphore pour attente blocante du retour synchrone.
		DevIOEndSynchronous(psReqHisto->sHeader.hClientHandle);
	}


return(usErreur);
}

struct AllocReqReadWriteHisto_ScanData {
	_PDEVIO_PASSPORT psPassport;
	ULONG size;
	ULONG count;
	ULONG index;
	PDEVIO_SRV_HISTORICAL request;
	PCHAR extradata;
};

BOOL AllocReqReadWriteHisto_Length_cb(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usHistoNumber, DEVIO_OBJECT_NUMBER usBlocNumber, LPCSTR pchBlocAddress, USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, LPCSTR pchDataAddress, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
	struct AllocReqReadWriteHisto_ScanData* pUserData = (struct AllocReqReadWriteHisto_ScanData*)userdata;

	pUserData->count++;
	if (usObjectType == DEVIO_DATA_ARRAY || usObjectType == DEVIO_DATA_STRING || usObjectType == DEVIO_DATA_STRUCTURE)
	{
		_PDEVIO_DATA psData = &sDevIODb[usObjectType].sMem.psData[usObjectNumber];
		pUserData->size += psData->sElectricalValue.sBuffer.usLengthMax;
	}

	return FALSE;
}

BOOL AllocReqReadWriteHisto_cb(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usHistoNumber, DEVIO_OBJECT_NUMBER usBlocNumber, LPCSTR pchBlocAddress, USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, LPCSTR pchDataAddress, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
	_PDEVIO_DATA psData = &sDevIODb[usObjectType].sMem.psData[usObjectNumber];
	struct AllocReqReadWriteHisto_ScanData* pUserData = (struct AllocReqReadWriteHisto_ScanData*)userdata;

	if (usObjectType == DEVIO_DATA_ARRAY || usObjectType == DEVIO_DATA_STRING || usObjectType == DEVIO_DATA_STRUCTURE)
	{
		pUserData->request->sObject[pUserData->index].sValue.sBuffer.pvData = pUserData->extradata;
		pUserData->request->sObject[pUserData->index].sValue.sBuffer.usLengthMax = psData->sElectricalValue.sBuffer.usLengthMax;
		pUserData->extradata += psData->sElectricalValue.sBuffer.usLengthMax;
	}

	sprintf(pUserData->request->sObject[pUserData->index].aucAddress,
		"[%s][%s]",
		pchBlocAddress,
		pchDataAddress);

	strcpy(pUserData->request->sObject[pUserData->index].aucParameters, psData->sHeaderIO.aucParameters);

	pUserData->request->sObject[pUserData->index].usType = usObjectType;
	pUserData->request->sObject[pUserData->index].usTypeIO = psData->sHeaderIO.usIOType;
	pUserData->request->sObject[pUserData->index].hHandle = hHandle;
	pUserData->request->sObject[pUserData->index].sTime = psData->sHeader.sTime;
	if (psData->sHeader.ulClients & DEVIO_WRITE_PENDING)
	{
		psData->sHeader.ulClients &= ~DEVIO_WRITE_PENDING;
		pUserData->request->sObject[pUserData->index].usState = DEVIO_TEMPORIZE;
	}
	else
	{
		pUserData->request->sObject[pUserData->index].usState = psData->sHeader.usStatus;
	}

	switch (usObjectType)
	{
	case DEVIO_DATA_ARRAY:
	case DEVIO_DATA_STRING:
	case DEVIO_DATA_STRUCTURE:
		pUserData->request->sObject[pUserData->index].sValue.sBuffer.usLength = psData->sElectricalValue.sBuffer.usLength;
		pUserData->request->sObject[pUserData->index].sValue.sBuffer.usLengthMax = psData->sElectricalValue.sBuffer.usLengthMax;

		if (psData->sElectricalValue.sBuffer.usLength != 0)
		{
			memcpy(pUserData->request->sObject[pUserData->index].sValue.sBuffer.pvData,
				psData->sElectricalValue.sBuffer.pvData,
				psData->sElectricalValue.sBuffer.usLength);
		}

		pUserData->request->sObject[pUserData->index].sValue.sBuffer.usObjectType = psData->sElectricalValue.sBuffer.usObjectType;
		break;
	default:
		pUserData->request->sObject[pUserData->index].sValue = psData->sElectricalValue;
		break;
	}

	pUserData->index += 1;
	pUserData->request->usNumberOfData += 1;

	return FALSE;
}

PDEVIO_SRV_HISTORICAL DevioAllocReqReadWriteHistoIndex(_PDEVIO_PASSPORT psPassport, PULONG pulTailleRequeteReadWrite)
{
	struct AllocReqReadWriteHisto_ScanData userdata;

	userdata.psPassport = psPassport;
	userdata.size = 0;
	userdata.count = 0;
	userdata.index = 0;
	userdata.request = 0;
	DevIOIndexScanHistoricalLink(psPassport->sMem.psHistorical->sHeaderIO.ulEquipmentNumber, psPassport->sId.ulObjectNumber, &AllocReqReadWriteHisto_Length_cb, &userdata);

	if (userdata.count == 0)
	{
		PDEVIO_SRV_HISTORICAL psReqReadWrite = MemAlloc(sizeof(DEVIO_SRV_HISTORICAL));
		*pulTailleRequeteReadWrite = sizeof(DEVIO_SRV_HISTORICAL);
		psReqReadWrite->usNumberOfData = 0;
		return psReqReadWrite;
	}

	*pulTailleRequeteReadWrite = sizeof(DEVIO_SRV_HISTORICAL) + ((userdata.count - 1) * sizeof(DEVIO_SRV_OBJECT)) + userdata.size;
	userdata.request = (PDEVIO_SRV_HISTORICAL)MemAlloc(*pulTailleRequeteReadWrite);
	userdata.extradata = (PCHAR)&userdata.request->sObject[userdata.count];
	userdata.request->usNumberOfData = 0;

	DevIOIndexScanHistoricalLink(psPassport->sMem.psHistorical->sHeaderIO.ulEquipmentNumber, psPassport->sId.ulObjectNumber, &AllocReqReadWriteHisto_cb, &userdata);

	return userdata.request;
}

PDEVIO_SRV_HISTORICAL DevioAllocReqReadWriteHisto(_PDEVIO_PASSPORT psPassport,
												PULONG pulTailleRequeteReadWrite)
{
PDEVIO_SRV_HISTORICAL psReqReadWrite=NULL ; // requête de lecture vers les interfaces équipements ;
USHORT usErreur;
DEVIO_OBJECT_NUMBER usIndObjet;
PUCHAR pucDataBuffer;
ULONG ulCmp,ulTailleRequeteReadWrite=0;
_DEVIO_ID sDevIOId;
_DEVIO_PASSPORT	sPassport;
ULONG	ulNbLien = 0;
_DEVIO_OBJECT_HANDLE hHandleData;

	if (sDevIOInitialisation.bUseIndexes)
		return DevioAllocReqReadWriteHistoIndex(psPassport, pulTailleRequeteReadWrite);

	// il faut recuperer le numero de l'histo dans le type
	usErreur = DevIOGetIdentity(NULL,psPassport->sId.hObjectHandle,&sDevIOId);
	
	// si pas d'erreur 
	if(!usErreur)
	{
		// pour toutes les donnees liees a cette histo
		for(ulCmp = 0; ulCmp < sDevioHistoLink.ulNumber ; ulCmp++)
		{
			// si lien appartient a cet histo
			if(sDevioHistoLink.psHistoLink[ulCmp].ulHistoNumber == sDevIOId.ulObjectNumber)
			{
				// recup du handle du lien
				usErreur = DevIONumType2Handle ( sDevioHistoLink.psHistoLink[ulCmp].usDataType,
												sDevioHistoLink.psHistoLink[ulCmp].usDataNumber,
												&hHandleData);

				// si pas d'erreur 
				if(!usErreur)
				{
					// retrouver l'identiter de ce lien
					usErreur = DevIOGetPassport(NULL,hHandleData,&sPassport);

					// si pas d'erreur
					if(!usErreur)
					{
						ulNbLien++;
						// si type tableau
						if( (sPassport.sId.usObjectType == DEVIO_DATA_ARRAY) ||
							(sPassport.sId.usObjectType == DEVIO_DATA_STRING) ||  
							((sPassport.sId.usObjectType == DEVIO_DATA_STRUCTURE)))
						{
							ulTailleRequeteReadWrite += 
								//ED05122005 sPassport.sMem.psData->sValue.sBuffer.usLengthMax;
								sPassport.sMem.psData->sElectricalValue.sBuffer.usLengthMax;
						}
					}
				}
			}
			if(usErreur)
				// fin de la boucle 
				break;
		}
	}
	// si pas d'erreur
	if(!usErreur)
	{
		if(ulNbLien>0)
		{
			// on alloue
			psReqReadWrite = MemAlloc(sizeof(DEVIO_SRV_HISTORICAL)  + 
									((ulNbLien-1) * sizeof(DEVIO_SRV_OBJECT)) + 
									ulTailleRequeteReadWrite);

			// les requêtes ont une taille en us POur MbxSend..
			*pulTailleRequeteReadWrite = (sizeof(DEVIO_SRV_HISTORICAL)  + 
									((ulNbLien-1) * sizeof(DEVIO_SRV_OBJECT)) + 
									ulTailleRequeteReadWrite);
			
			if(psReqReadWrite)
			{
				// on affecte le nombre d'element
				psReqReadWrite->usNumberOfData = (USHORT)ulNbLien;
				// on positionne les pointeurs sur les données tableaux et structures
				// attention la requête devra contenir les données des tableaux et structures
				// placées derrières l'entete DRV_READ et derrière la description du bloc
				// DEVIO_BLOC avec tout ses éléments
				// => le premier :
				pucDataBuffer = (PCHAR)((PUCHAR)(psReqReadWrite) + sizeof(DEVIO_SRV_HISTORICAL)  + 
									((ulNbLien-1) * sizeof(DEVIO_SRV_OBJECT))) ;
				usIndObjet = 0;

				// pour toutes les donnees liees a cette histo
				for(ulCmp = 0; ulCmp < sDevioHistoLink.ulNumber ; ulCmp++)
				{
					// si lien appartient a cet histo
					if(sDevioHistoLink.psHistoLink[ulCmp].ulHistoNumber == sDevIOId.ulObjectNumber)
					{
						// recup du handle du lien
						usErreur = DevIONumType2Handle ( sDevioHistoLink.psHistoLink[ulCmp].usDataType,
														sDevioHistoLink.psHistoLink[ulCmp].usDataNumber,
														&hHandleData);

						// si pas d'erreur 
						if(!usErreur)
						{
							// retrouver l'identiter de ce lien
							usErreur = DevIOGetPassport(NULL,hHandleData,&sPassport);

							// si pas d'erreur
							if(!usErreur)
							{
								// si type tableau
								if( (sPassport.sId.usObjectType == DEVIO_DATA_ARRAY) ||
									(sPassport.sId.usObjectType == DEVIO_DATA_STRING) ||  
									((sPassport.sId.usObjectType == DEVIO_DATA_STRUCTURE)))
								{
									// adresse des données dans la réquete READ
									psReqReadWrite->sObject[usIndObjet].sValue.sBuffer.pvData = pucDataBuffer ;
									// taille du buffer de données
									psReqReadWrite->sObject[usIndObjet].sValue.sBuffer.usLengthMax = 
										//ED05122005 sPassport.sMem.psData->sValue.sBuffer.usLengthMax ;
										sPassport.sMem.psData->sElectricalValue.sBuffer.usLengthMax ;
									// buffer suivant dans la requête READ
									pucDataBuffer += psReqReadWrite->sObject[usIndObjet].sValue.sBuffer.usLengthMax ;
								}
								// on renseigne l'adresse 
								// @@ BG vu avec ED 
								// type Adresse = [adresse Bloc][Adresse Donnee]
							
								sprintf(psReqReadWrite->sObject[usIndObjet].aucAddress,
										"[%s][%s]",
										sDevioHistoLink.psHistoLink[ulCmp].aucBlocAddress,
										sDevioHistoLink.psHistoLink[ulCmp].aucDataAddress);

								strcpy(psReqReadWrite->sObject[usIndObjet].aucParameters, sPassport.sMem.psData->sHeaderIO.aucParameters);

								psReqReadWrite->sObject[usIndObjet].usType	 = sPassport.sId.usObjectType ;
								psReqReadWrite->sObject[usIndObjet].usTypeIO = sPassport.sMem.psData->sHeaderIO.usIOType ;
								psReqReadWrite->sObject[usIndObjet].hHandle = sPassport.sId.hObjectHandle;
								psReqReadWrite->sObject[usIndObjet].sTime = sPassport.sMem.psData->sHeader.sTime;
								if(sPassport.sMem.psData->sHeader.ulClients & DEVIO_WRITE_PENDING)
								{
									sPassport.sMem.psData->sHeader.ulClients &= ~DEVIO_WRITE_PENDING;
									psReqReadWrite->sObject[usIndObjet].usState = DEVIO_TEMPORIZE;
								}
								else
								{
									psReqReadWrite->sObject[usIndObjet].usState = sPassport.sMem.psData->sHeader.usStatus;
								}
								// il faut renseigner la valeur
								// dernière valeur connue actuelle
								switch(sPassport.sId.usObjectType)
									{
									case DEVIO_DATA_ARRAY :
									case DEVIO_DATA_STRING :
									case DEVIO_DATA_STRUCTURE :
									// taille
										psReqReadWrite->sObject[usIndObjet].sValue.sBuffer.usLength =
												sPassport.sMem.psData->sElectricalValue.sBuffer.usLength ;
										psReqReadWrite->sObject[usIndObjet].sValue.sBuffer.usLengthMax =
												sPassport.sMem.psData->sElectricalValue.sBuffer.usLengthMax ;
										// données
										if(sPassport.sMem.psData->sElectricalValue.sBuffer.usLength!= 0)
										{
											memcpy(psReqReadWrite->sObject[usIndObjet].sValue.sBuffer.pvData,
													sPassport.sMem.psData->sElectricalValue.sBuffer.pvData,
													sPassport.sMem.psData->sElectricalValue.sBuffer.usLength);
										}
										// type 
										psReqReadWrite->sObject[usIndObjet].sValue.sBuffer.usObjectType =
												sPassport.sMem.psData->sElectricalValue.sBuffer.usObjectType;
										break;
									default:
										psReqReadWrite->sObject[usIndObjet].sValue =
	  										sPassport.sMem.psData->sElectricalValue;
										break;
									}

								usIndObjet++;
							}
						}
					}
					if(usErreur)
						// fin de la boucle 
						break;
				}
			}
			else
			{
				*pulTailleRequeteReadWrite = 0;
			}
		}
		else
		{
			// on alloue
			psReqReadWrite = MemAlloc(sizeof(DEVIO_SRV_HISTORICAL));

			// les requêtes ont une taille en us POur MbxSend..
			*pulTailleRequeteReadWrite = sizeof(DEVIO_SRV_HISTORICAL);

			// on affecte le nombre d'element
			psReqReadWrite->usNumberOfData = 0;
		}
	}
	else
	{
		*pulTailleRequeteReadWrite = 0;
	}

return(psReqReadWrite);
}

/*********************************************************************/
//
//   FONCTION: DevIOReadWriteHistoEquipment	
//
//   COMMENTAIRES: Lecture écriture d'un object en équipement synchrone ou asynchrone.
//   Les objects peuvent être des fichiers aux sens large : programmes, paramétrage, données
//		... 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

USHORT DevIOReadWriteHistoEquipment( _PDEVIO_PASSPORT psPassport, _PDEVIO_HISTORICAL_ATTRIBUTS psHistoValue,
						_PDEVIO_STATUS psStatut, _PDEVIO_STATE pusObjectState,
						_PDEVIO_TIME psTime, enum e_DEVIO_Access usAcces, USHORT usRid, USHORT usPriorityMax )
{
USHORT usErreur = DEVIO_BAD_PARAMETERS ;
PDEVIO_SRV_HISTORICAL psReqHisto ; // requête émise vers les interfaces équipements
ULONG  ulTimeAttenteReponse;
ULONG  ulTailleRequete;
DEVIO_OBJECT_NUMBER usCmp;
	// on demande une lecture mémoire des historiques internes à l'équipement.
	// par défaut : insignifiant ..
	DevIOUnsignifiant(psStatut,pusObjectState,psTime);

	if(psHistoValue  || (usRid == DEVIO_RID_HISTORICAL) )
	{
		if((((psPassport->sMem.psHistorical->sHeaderIO.usIOType == DEVIO_INPUT) || 
			(psPassport->sMem.psHistorical->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT) ) 
			&& (usRid == DEVIO_RID_HISTORICAL)) ||
			(((psPassport->sMem.psHistorical->sHeaderIO.usIOType == DEVIO_OUTPUT) || 
			(psPassport->sMem.psHistorical->sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT) ) 
			&& (usRid == DEVIO_RID_HISTORICAL))    )
		{
			usErreur = DEVIO_OK ;
			// allouer la requete DEVIO_READ à émettre vers les interfaces équipements
			psReqHisto = DevioAllocReqReadWriteHisto(psPassport,&ulTailleRequete);

			if(psReqHisto)
			{
				// on teste si l'interface équipment est opérationnel
				if(psPassport->psEquipmentInterface->sHeader.usStatus == DEVIO_OK )
				{
					// on teste si l'équipement est connecté
					if(psPassport->psEquipment->usStateConnection 
															== DEVIO_EQUIPMENT_CONNECTION)
					{
						// on crée la requête de lecture à émettre vers l'interface protocole
						// adresse de l'équipement
						strcpy(psReqHisto->aucEquipmentAddress,
												psPassport->psEquipment->aucAddress);

						strcpy(psReqHisto->aucEquipmentParameters,
												psPassport->psEquipment->aucParameters);

						//ED le 12/4/2007 on remplace la ligne si dessus par le if else:
						// possibilité d'appel entrant sur un canal qui n'est pas
						// réservé en sortant pour l'équipement..
						if((psPassport->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S) &&
							(psPassport->psEquipment->ausChannelNumber[psPassport->psEquipment->usEquipmentChannelOffset] 
								== psPassport->psEquipment->usChannelNumberInUse))
						{
							strcpy(psReqHisto->aucEquipmentCallAddress,
								psPassport->psEquipment->aucCallAddress[psPassport->psEquipment->usEquipmentChannelOffset]);
						}
						else if (psPassport->psEquipment->usEquipmentChannelOffset == DEVIO_UNSIGNIFIANT_S &&
								psPassport->psEquipment->ausChannelNumber[0] == 0 &&
								psPassport->psEquipment->aucCallAddress[0][0] != '\0')
						{
							strcpy(psReqHisto->aucEquipmentCallAddress, psPassport->psEquipment->aucCallAddress[0]);
						}
						else
						{
							// le canal sur lequel on est connecté ne correspond pas à un canal possible en  sortant => 
							// on ne connait pas la CALL adresse..
							strcpy(psReqHisto->aucEquipmentCallAddress,"");
						}


						// handle de l'équipement
						psReqHisto->hEquipmentHandle = psPassport->psEquipment->sHeader.hHandle;
						psReqHisto->hHandle = psPassport->sId.hObjectHandle;

						// identité de la variable pour une mise à jour en retour interface
						psReqHisto->sHeader.sPassport = *psPassport;
						// initialisation des statuts aux dernières valeurs connues
						psReqHisto->sHeader.sStatus.usBoard			= 
							psPassport->psBoard->sHeader.usStatus ;
						
						if(psPassport->ulNumChannel != DEVIO_UNSIGNIFIANT)
						{
							psReqHisto->sHeader.sStatus.usChannel		= 	DEVIO_OK ; 
							// nom de la couche de gestion du canal (nom de la boite APIRIC)
							sprintf(psReqHisto->sHeader.aucChannelInterface,"%s%s",
								pszDevIONameServeur,
								psPassport->psChannel->sHeader.aucName);
							// adresse du canal ex COM1
							strcpy(psReqHisto->sHeader.aucChannelAddress,
											psPassport->psChannel->aucAddress);
							// adresse du canal ex COM1
							psReqHisto->sHeader.ulInactivityDelay = 
								sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psPassport->psChannel->usChannelParametersNumber].ulInactivityDetectionDelay;

							psReqHisto->sHeader.ulSessionDelay = 
								sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[psPassport->psChannel->usChannelParametersNumber].ulTimeOutSession;

						}
						else
						{
							//pas de canal !! pourtant l'équipement est connecté !!!)
							psReqHisto->sHeader.sStatus.usChannel = DEVIO_NO_DATA ;
							strcpy(psReqHisto->sHeader.aucChannelAddress,"");
							strcpy(psReqHisto->sHeader.aucChannelInterface,"");
							psReqHisto->sHeader.ulInactivityDelay =0; 
							psReqHisto->sHeader.ulSessionDelay = 0;
						}

						// attention ne pas recpier le statut de l'équipement qui peut
						// etre DEVIO_CONNECT et durant l'échange passe à DEVIO_DECONNECT
						// mais si l'interface equipement oublie la mise à jour
						// on reconnecte !!!
						psReqHisto->sHeader.sStatus.usEquipment		= DEVIO_OK ;
						psReqHisto->sHeader.sStatus.usEquipmentInterface =
							psPassport->psEquipmentInterface->sHeader.usStatus;

						// on se placera en attente de la réponse 
						ulTimeAttenteReponse = DEVIO_WAIT_MUTEX_INFINI ;

						// positionner le mutex pour attente
						if(psPassport->sMem.psHistorical->sHeader.ulClients & DEVIO_FIRST_ACCESS)
						{
							// premier acces à la donnée pour l'interface equipement.
							psReqHisto->sHeader.usFirstLastAcces = DEVIO_ACCES_FIRST ;
							psPassport->sMem.psHistorical->sHeader.ulClients &= ~DEVIO_FIRST_ACCESS;
						}
						else
						{
							// premier acces à la donnée pour l'interface equipement.
							psReqHisto->sHeader.usFirstLastAcces = DEVIO_ACCES_N ;
						}


						// type d'I/O
						psReqHisto->usTypeIO = psPassport->sMem.psHistorical->sHeaderIO.usIOType;
													
						// heure de rafraichissement courante 
						DevIOGetTime(&psReqHisto->sTime) ;

						// dernièrs attributs des fichiers historiques locaux et equipement 
						// connus actuels

						if(!psHistoValue)
							psReqHisto->sHistorical = psPassport->sMem.psHistorical->sHistoAttributs;
						else
							psReqHisto->sHistorical = *psHistoValue ;

						// paramètres  saisis en conf
						strcpy(psReqHisto->aucParameters,
								psPassport->sMem.psHistorical->sHeaderIO.aucParameters);

						// dernier état connu actuel
						psReqHisto->usState = 
									psPassport->sMem.psHistorical->sHeader.usStatus ;
						psReqHisto->hHandle = psPassport->sId.hObjectHandle ;
	

						if(psPassport->ulNumBloc != DEVIO_UNSIGNIFIANT)
						{
							// bloc associé
							// on complète les informations 
							strcpy(psReqHisto->aucBlocAddress,
													psPassport->psBloc->sHeaderIO.aucAddress);

							// parameters
							strcpy(psReqHisto->aucBlocParameters,
									psPassport->psBloc->sHeaderIO.aucParameters);

							psReqHisto->usBlocTypeIO = psPassport->psBloc->sHeaderIO.usIOType ;

							// N données
							psReqHisto->usNumberOfData = psPassport->psBloc->usNumberOfObjects  ;

							// le nombre de données étant connu, initialier les pointeurs pour
							// données des ARAY et STRUCTURE. (idem pour READ ou WRITE
							DevIOReqSetPointers2(pszDevIONameServeur, DEVIO_RID_HISTORICAL, psReqHisto, ulTailleRequete);	

							// initialiser les infos sur les éléments
							for(usCmp = 0 ; usCmp < psPassport->psBloc->usNumberOfObjects ; usCmp++)
								{
								// adresse de la variable
								strcpy(psReqHisto->sObject[usCmp].aucAddress,
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeaderIO.aucAddress);

								strcpy(psReqHisto->sObject[usCmp].aucParameters,
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeaderIO.aucParameters);

								// type d'I/O
								psReqHisto->sObject[usCmp].usTypeIO = 
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeaderIO.usIOType;

								// heure courante arrondie au seconde
								DevIOGetTime(&psReqHisto->sObject[usCmp].sTime) ;

								// type de l'objet
								psReqHisto->sObject[usCmp].usType = 
										psPassport->psBloc->psIdElt[usCmp].usObjectType ;

								// dernière valeur connue actuelle
								switch(psPassport->psBloc->psIdElt[usCmp].usObjectType)
									{
									case DEVIO_DATA_ARRAY :
									case DEVIO_DATA_STRING :
									case DEVIO_DATA_STRUCTURE :
									// taille
										psReqHisto->sObject[usCmp].sValue.sBuffer.usLength =
												psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLength ;
										psReqHisto->sObject[usCmp].sValue.sBuffer.usLengthMax =
												psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLengthMax ;
										// données
										if(psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLength!= 0)
										{
											memcpy(psReqHisto->sObject[usCmp].sValue.sBuffer.pvData,
													psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.pvData,
													psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usLength);
										}
										// type 
										psReqHisto->sObject[usCmp].sValue.sBuffer.usObjectType =
												psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue.sBuffer.usObjectType;
										break;
									default:
										psReqHisto->sObject[usCmp].sValue =
	  										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sElectricalValue;
										break;
									}
									
									// dernier état connu actuel
									psReqHisto->sObject[usCmp].usState = 
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeader.usStatus ;
									psReqHisto->sObject[usCmp].hHandle = 
										psPassport->psBloc->psIdElt[usCmp].sMem.psData->sHeader.hHandle ;
								}
								
							usErreur = DEVIO_OK ;		
						}
						else
						{
							// pas de bloc associé
							strcpy(psReqHisto->aucBlocAddress,"");
							// une seule donnée
							// @@ BG le nb de donnees est renseigner dans la fct 
							// DevioAllocReqReadWriteHisto
							// psReqHisto->usNumberOfData = 0 ;
							usErreur = DEVIO_OK ;
						}
					}
					else
					{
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
					usErreur = DEVIO_NOT_FOUND ;

					// l'interface équipement n'est pas chargée..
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
					// émission et traitement de l'accès

					usErreur = DevIOProcessReqInterfaceEq2(psPassport,
										usRid, usPriorityMax,
										(PDEVIO_SRV_HEADER)psReqHisto, 
										ulTailleRequete, usAcces,
										pusObjectState, psStatut, ulTimeAttenteReponse, NULL);

					if(usErreur)
					{
						// on n'a pas trouvé l'interface..
						if(psStatut)
						{
							psStatut->usEquipmentInterface = DEVIO_NOT_FOUND;
							psStatut->usEquipment = DEVIO_SYSTEM_ERROR;
						}
						if(pusObjectState)
							*pusObjectState = DEVIO_SYSTEM_ERROR;
						
						DevIODbSetInterfaceEqStatut("",
								psPassport->ulNumEquipmentInterface,
								DEVIO_NOT_FOUND);
					}
					else	
					{
						if(usAcces != DEVIO_PERIODIC && usAcces != DEVIO_EVENT)
							psPassport->psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL	+= 1;

						// on retourne les dernières valeurs connues 
						// des attributs de l'historique..
						// l'accès synchrone
						usErreur = DevIOReadWriteHistoMemory(psPassport,psHistoValue,
												psStatut,pusObjectState,psTime,usRid);
					}
				}

			// libérer le message
			MemFree(psReqHisto);
			}
			else
			{
				// on n'a pa pu allouer la requète de lecture
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		} 
		else // c'est une sortie pure !!!
		{
			usErreur = DEVIO_ILLEGAL ;
		}
	}// si psValue == NULL => DEVIO_BAD_PARAMETERS

return(usErreur);
}

//
// fonction de l'API : echange d'historiques équipements
//

USHORT DevIOHistorical2(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_HISTORICAL_ATTRIBUTS psHistoValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId )
{
	return DevIOHistorical3( pszName, hDevIOHandle, usAccess, psHistoValue,
					  pusStatus, pusObjectState, psTime, psDevIOId, DEVIO_PRIORITY_HIGHT );
}

USHORT DevIOHistorical3(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_HISTORICAL_ATTRIBUTS psHistoValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId, USHORT usPriorityMax)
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
			if(psDevIOId)
			{
				// retourner les informations
				*psDevIOId = sPassport.sId;  
			}

			if(sPassport.sId.usObjectType == DEVIO_DATA_HISTORICAL)
			{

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
						// l'entité est active..
						DevIOReadWriteHistoEquipment(&sPassport, psHistoValue,
							pusStatus, pusObjectState, psTime, usAccess, DEVIO_RID_HISTORICAL, usPriorityMax );
					}
					else
					{
						// l'entité est inactive :on ne déclenche rien d'autre que les accès mémoires
						DevIOReadWriteHistoMemory(&sPassport, psHistoValue,
											pusStatus,pusObjectState,psTime,DEVIO_RID_HISTORICAL);
						// l'état inhibition prédomine par rapport à l'état réél.
						if(pusObjectState)
							*pusObjectState = DEVIO_INHIBITION;
					}
					break ;
				case 	DEVIO_MEMORY:
					//usErreur = DosSemRequest(hDevIOAcces,SEM_INDEFINITE_WAIT);
					if(!usErreur)
					{
						DevIOReadWriteHistoMemory(&sPassport, psHistoValue,
											pusStatus,pusObjectState,psTime,DEVIO_RID_HISTORICAL);
						//DosSemClear(hDevIOAcces);
					}
					
					break ;
				default :
					// donnée inconnue.. comme le soldat a part que lui est devenu
					// célèbre
					usErreur = DEVIO_BAD_PARAMETERS ;
					break;

				}
			}
			else
			{
				usErreur = DEVIO_BAD_OBJECT ;
			}
		}
		else
		{
			DevIOIdUnsignifiant(psDevIOId);
		}
	}
	else
	{
		usErreur = DEVIO_WAIT_INIT ;
	}

return(usErreur);
}

DEVIO_API USHORT DevIOHistorical(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_HISTORICAL_ATTRIBUTS psHistoValue,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dabs cette version

	usErreur = DevIOHistorical2(pszName, hDevIOHandle,  usAccess, psHistoValue,
					   pusStatus, pusObjectState,  psTime, psDevIOId);

return(usErreur);

}

//
// retour d'une demande de lecture périodique
//
USHORT DevIOServerEventReadWriteHistorical(UCHAR aucName[],USHORT usRid,PDEVIO_SRV_HISTORICAL psReqReadHisto)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	// on traite la requète pour mise à jour de la base et des changements de valeurs =>
	// evénements rafraichissement des clients, OPC, DDE, EXCEL..
	//
	usErreur = DevIOReadWriteHistoResponse( usRid, &psReqReadHisto->sHeader.sPassport,
								psReqReadHisto, NULL, NULL, NULL, NULL );


return(usErreur);
}


USHORT DevIOGetHistoricalDataIndex(DEVIO_OBJECT_NUMBER usHistoNumber,
									PSZ pszEqAddress,
									PSZ pszDataAddress,
									USHORT usTypeObject,
									PSZ pszBlocAddress,
									_PDEVIO_OBJECT_HANDLE phHandleData)
{
	DEVIO_OBJECT_NUMBER	usEquipmentNumber, usObjectNumber;
	USHORT usObjectType;
	USHORT		usError = DEVIO_NOT_FOUND;
	// init
	*phHandleData = DEVIO_NO_HANDLE;
	usError = DevIOIndexFindEquipmentByAddress(pszEqAddress, &usEquipmentNumber);
	if (usError == DEVIO_NOT_FOUND)
		return usError;

	usError = DevIOIndexFindHistoricalLink(usEquipmentNumber, usHistoNumber, pszBlocAddress, pszDataAddress, &usObjectType, &usObjectNumber);
	if (usError == DEVIO_NOT_FOUND || (usTypeObject != DEVIO_UNSIGNIFIANT && usTypeObject != usObjectType))
		return DEVIO_NOT_FOUND;
	else
	{
		_PDEVIO_DATA psData;
		psData = &(sDevIODb[usObjectType].sMem.psData[usObjectNumber]);

		*phHandleData = psData->sHeader.hHandle;
	}
	return usError;
}

USHORT DevIOGetHistoricalData (USHORT usHistoNumber,
								PSZ pszEqAddress,
								PSZ pszDataAddress,
								USHORT usTypeObject,
								PSZ pszBlocAddress,
								_PDEVIO_OBJECT_HANDLE phHandleData)
{
USHORT		usError = DEVIO_NOT_FOUND;
ULONG		ulIndex;


	// init
	*phHandleData = DEVIO_NO_HANDLE;

	if (sDevIOInitialisation.bUseIndexes)
		return DevIOGetHistoricalDataIndex(usHistoNumber, pszEqAddress, pszDataAddress, usTypeObject, pszBlocAddress, phHandleData);

	// recherche de la liaison
	for (ulIndex = 0; ulIndex < sDevioHistoLink.ulNumber ; ulIndex++)
	{
		if ((sDevioHistoLink.psHistoLink[ulIndex].ulHistoNumber == usHistoNumber)
			&&	(strcmp (sDevioHistoLink.psHistoLink[ulIndex].aucDataAddress, pszDataAddress) == 0)
			&&	(strcmp (sDevioHistoLink.psHistoLink[ulIndex].aucBlocAddress, pszBlocAddress) == 0))
		{
			// recup du handle de la donnee
			usError = DevIONumType2Handle ( sDevioHistoLink.psHistoLink[ulIndex].usDataType,
											sDevioHistoLink.psHistoLink[ulIndex].usDataNumber,
											phHandleData);
			// sortie du for
			break;
		}
	}

return usError;
}

USHORT DevioBaseTextWriteHistorical(PDEVIO_SRV_HISTORICAL_RECORD psReqHistoRecord,
											 _DEVIO_TIME sDevioTime,
											 ULONG ulHandle,
											 PSZ pszName,
											 PSZ pszDescription,
											_DEVIO_VALUE sObjectValue,
											 PSZ pszState,
											 USHORT usState,
											 USHORT usType,
											 PSZ pszOthersParameters,
											 USHORT usRecordType)
{
USHORT usErreur = DEVIO_SYSTEM_ERROR;
FILE *hFile;
CHAR pszNomFichier[MAX_PATH+1];
struct tm*  pstTime;
CHAR aucName[DEVIO_LEN_OBJECT_LONG_NAME+1];
PCHAR pchDeuxPoints;
BOOL bWriteHeader = FALSE;
struct stat statbuff;

	time_t ullTime = sDevioTime.ulTimeT;
    pstTime = localtime(&(ullTime));

    if(pstTime)
    {
		strcpy(aucName,psReqHistoRecord->sHistoricalRequest.sHeader.sPassport.sId.aucName);
		pchDeuxPoints = strchr(aucName,':');

		if(pchDeuxPoints)
			*pchDeuxPoints = ' ';

		if(strlen(psReqHistoRecord->sHistoricalRequest.sHistorical.aucDirFileSource) )
		{
			if(sDevIOInitialisation.bArchTxtContainsDay)
				sprintf(pszNomFichier,"%s\\%s_%04u%02u%02u.txt",
					psReqHistoRecord->sHistoricalRequest.sHistorical.aucDirFileSource,
					aucName,
					1900+pstTime->tm_year,pstTime->tm_mon+1,pstTime->tm_mday);
			else
				sprintf(pszNomFichier,"%s\\%s_%04u%02u%02u%02u.txt",
					psReqHistoRecord->sHistoricalRequest.sHistorical.aucDirFileSource,
					aucName,
					1900+pstTime->tm_year,pstTime->tm_mon+1,pstTime->tm_mday,pstTime->tm_hour);
		}
		else
		{
			if(sDevIOInitialisation.bArchTxtContainsDay)
				sprintf(pszNomFichier,"%s\\%s_%04u%02u%02u.txt",
					DevIOSetGetArchivePath(NULL),
					aucName,
					1900+pstTime->tm_year,pstTime->tm_mon+1,pstTime->tm_mday);
			else
				sprintf(pszNomFichier,"%s\\%s_%04u%02u%02u%02u.txt",
					DevIOSetGetArchivePath(NULL),
					aucName,
					1900+pstTime->tm_year,pstTime->tm_mon+1,pstTime->tm_mday,pstTime->tm_hour);
		}

		if (stat( pszNomFichier, &statbuff ) != 0)
			bWriteHeader = TRUE;

		hFile = fopen(pszNomFichier,"a+t");

		if(hFile)
		{
			PCHAR pt = strchr(DevIOValue2Text(usType, sObjectValue) + 1, '<');
			size_t len = pt ? strlen(pt+1) : 0;
			PCHAR pt2 = strchr(pszName, '.');
			CHAR sep = '.';

			if((usType == DEVIO_DATA_ARRAY) || 
				(usType == DEVIO_DATA_STRING) ||
				(usType == DEVIO_DATA_STRUCTURE) ||
				(usType == DEVIO_OBJECTS_ARRAY) )
			{
				pt -= 1;
				len += 2;
			}

			if(!pt2)
			{
				pt2 = strchr(pszName, ':');
				sep = ':';
			}

			if (pt2) *pt2 = '\0';

			if (bWriteHeader)
			{
				fprintf(hFile,"Timestamp;Date;Device;Name;Value;State;Type;Description;Record Type\n");
			}

			fprintf(hFile,"%llu%03u;%04u-%02u-%02uT%02u:%02u:%02u.%03u;%s;%s%c%s;%*.*s;%s;%s;%s;%u\n",
				sDevioTime.ulTimeT,
				sDevioTime.usMs,
				1900+pstTime->tm_year,pstTime->tm_mon+1,pstTime->tm_mday,pstTime->tm_hour,pstTime->tm_min,pstTime->tm_sec,
				sDevioTime.usMs,

				pszName,
				pszName,
				sep,
				pt2 ? pt2 + 1 : "",
				(int)(len ? len - 1 : len),
				(int)(len ? len - 1 : len),
				len ? pt + 1 : ""
				,pszState,
				DevIOObjectType2Text(usType),
				pszDescription,
				usRecordType);

			if (pt2) *pt2 = sep;

			usErreur = DEVIO_OK;

			fclose(hFile);
		}
	}

return(usErreur);
}

USHORT DevIOServerArchiveHistoricalData(PDEVIO_SRV_HISTORICAL_RECORD psReqHistoRecord)
{
USHORT		usErreur = DEVIO_OK ;
USHORT		usReturn;
USHORT		usIndex;
USHORT      usCmpDllArchives, usArchiveObjectType[DEVIO_MAX_HISTO_RECORD+1];
_DEVIO_PASSPORT sPassportRealTime[DEVIO_MAX_HISTO_RECORD+1];
_DEVIO_OBJECT_HANDLE hHandleDataRealTime[DEVIO_MAX_HISTO_RECORD+1];
_DEVIO_VALUE sPhysicalValue[DEVIO_MAX_HISTO_RECORD+1];
BOOL abPhysicalValueSet[DEVIO_MAX_HISTO_RECORD+1];
clock_t start, summed1, summed2, overall;
int processed = 0;
static _DEVIO_ID	sDevioIdHisto;
static USHORT usDBVersion = 0;
static _DEVIO_OBJECT_HANDLE hLastHistorical = DEVIO_NO_HANDLE;
BOOL bNewHistoPassport = FALSE;

	usErreur = DevIoDBLockEvent();
	if ( usErreur != DEVIO_OK )
		return usErreur;

	start = clock();
	summed1 = summed2 = -start;

	DevIOLogMsg("DevIOServerArchiveHistoricalData","<%s><%lu> Processing %d records",
				psReqHistoRecord->sHeader.sPassport.sId.aucName,
				psReqHistoRecord->sHeader.sPassport.sId.hObjectHandle,
				psReqHistoRecord->usNumberOfRecords);

	memset(usArchiveObjectType, 0, sizeof usArchiveObjectType);
	memset(sPassportRealTime, 0, sizeof sPassportRealTime);
	memset( hHandleDataRealTime, 0, sizeof hHandleDataRealTime );
	memset(sPhysicalValue, 0, sizeof sPhysicalValue);
	memset(abPhysicalValueSet, 0, sizeof abPhysicalValueSet);

	if (hLastHistorical != psReqHistoRecord->sHeader.sPassport.sId.hObjectHandle || usDBVersion != sDevIOInitialisation.usDBVersion)
	{
		// recup de l'ID de l'historique
		memset(&sDevioIdHisto, 0, sizeof(_DEVIO_ID));
		usErreur = DevIOGetIdentity(DEVIO_NO_NAME, psReqHistoRecord->sHeader.sPassport.sId.hObjectHandle, &sDevioIdHisto);
		if (usErreur != DEVIO_OK)
		{
			// On a perdu le handle (!!!!), on essaie avec le nom
			usErreur = DevIOGetIdentity(psReqHistoRecord->sHeader.sPassport.sId.aucName, DEVIO_NO_HANDLE, &sDevioIdHisto);
			if (usErreur != DEVIO_OK)
			{
				DevIOLogMsg("DevIOServerArchiveHistoricalData", "Really processed 0 records : Error reading History (%lu)", psReqHistoRecord->sHeader.sPassport.sId.hObjectHandle);
				DevIoDBUnLockEvent();
				return usErreur;
			}
		}
		hLastHistorical = psReqHistoRecord->sHeader.sPassport.sId.hObjectHandle;
		usDBVersion = sDevIOInitialisation.usDBVersion;
		bNewHistoPassport = TRUE;
	}

	for (usIndex = 0; usIndex < psReqHistoRecord->usNumberOfRecords; usIndex++)
	{
		abPhysicalValueSet[usIndex] = FALSE;
		// ED le 10/4/2007 : si l'histo a pu être lu..
		if(psReqHistoRecord->sRecord[usIndex].usState != DEVIO_NO_BD_REFRESH)
		{
			static UCHAR aucLastDataAddress[DEVIO_LEN_ADDRESS + 1] = "";
			static UCHAR aucLastBlocAddress[DEVIO_LEN_ADDRESS + 1] = "";
			static _DEVIO_OBJECT_HANDLE hLastRecord = DEVIO_NO_HANDLE;
			static _DEVIO_PASSPORT sLastPassport;
			static USHORT usGetHistoricalDataError = DEVIO_OK;
			static USHORT usGetPassportError = DEVIO_OK;
			BOOL bNew = FALSE;

			// recuperation du handle de la donnee "temps reelle" ou "image histo" associée à l'historique : 
			// attention ce n'est pas forcément cette donnée qui est mise à jour !! une autre donnée
			// reflet de l'historique de l'info temps réel peut (non obligatoire) être définie avec des adresses
			// différentes...

			if (strcmp(aucLastDataAddress, psReqHistoRecord->sRecord[usIndex].aucDataAddress) != 0 ||
				strcmp(aucLastBlocAddress, psReqHistoRecord->sRecord[usIndex].aucBlocAddress) != 0 ||
				sLastPassport.usDBVersion != usDBVersion ||
				bNewHistoPassport == TRUE)
			{
				// la donnée "temps réel"
				usGetHistoricalDataError = DevIOGetHistoricalData(sDevioIdHisto.ulObjectNumber,
													psReqHistoRecord->sHistoricalRequest.aucEquipmentAddress,
													psReqHistoRecord->sRecord[usIndex].aucDataAddress,
													psReqHistoRecord->sRecord[usIndex].usObjectType,
													psReqHistoRecord->sRecord[usIndex].aucBlocAddress,
													&hLastRecord);
				
				strcpy(aucLastDataAddress, psReqHistoRecord->sRecord[usIndex].aucDataAddress);
				strcpy(aucLastBlocAddress, psReqHistoRecord->sRecord[usIndex].aucBlocAddress);
				bNew = TRUE;
			}

			hHandleDataRealTime[usIndex] = hLastRecord;

			if (usGetHistoricalDataError == DEVIO_OK)
			{
				processed += 1;

				if (bNew)
				{
					// recup d'infos de la donnée associée "temps réel"
					usGetPassportError = DevIOGetPassport(DEVIO_NO_NAME, hHandleDataRealTime[usIndex],
						&sLastPassport);
					if (usGetPassportError == DEVIO_OK)
					{
						// ED le 17/12/2007 modif pour homogénéiser les noms 
						CHAR pszEquipmentName[DEVIO_LEN_OBJECT_NAME + 1];
						CHAR pszLevel1Name[DEVIO_LEN_OBJECT_LONG_NAME + 1];
						CHAR pszLevel0Name[DEVIO_LEN_OBJECT_LONG_NAME + 1];

						if (!sDevIOInitialisation.bLongName)
						{
							DevIOLongName2ShortName(sPassportRealTime[usIndex].sId.aucName, pszEquipmentName,
								pszLevel1Name, pszLevel0Name);

							sprintf(sPassportRealTime[usIndex].sId.aucName, "%s.%s", pszEquipmentName, pszLevel0Name);
						}
					}
				}

				sPassportRealTime[usIndex] = sLastPassport;

				if(usGetPassportError == DEVIO_OK)
				{
					time_t ulTimeModulo = 0UL;
					USHORT usRecordTypeSubsampling = HISTO_RECORD_TYPE_SUBSAMPLING;
					BOOL bAccepted = FALSE;

					usArchiveObjectType[usIndex] = sPassportRealTime[usIndex].sId.usObjectType;

					//Ajout CF 06062007 on calcule la valeur éventuellement convertie (si l'E/S à une formule)
					if(DevIOIsConvertedData(&sPassportRealTime[usIndex]) )
					{
						// Modif CF 06/06/2007 on postionne le type pour les formules 
						usArchiveObjectType[usIndex] |= DEVIO_DATA_TYPE_2_DOUBLE ;
					}

					DevIOInputDataConvert2(&sPassportRealTime[usIndex], &psReqHistoRecord->sRecord[usIndex].sValue,&sPhysicalValue[usIndex], psReqHistoRecord->sRecord[usIndex].usObjectType);
					abPhysicalValueSet[usIndex] = TRUE;

					DevIOTestSubsampling(&sPassportRealTime[usIndex], &psReqHistoRecord->sRecord[usIndex].sTime, TRUE, &bAccepted);

					if (bAccepted)
						usRecordTypeSubsampling = 0;

					psReqHistoRecord->sRecord[usIndex].usRecordType = psReqHistoRecord->sRecord[usIndex].usRecordType | usRecordTypeSubsampling;


					//---------------------------------------------------------------------------------------------
					if ( !sDevIOInitialisation.bOPCNoHisto && bAccepted )
					{
						summed2 += clock();
						sPassportRealTime[usIndex].sMem.psHeader->usEvenFamilly = DEVIO_ALWAY_EVENT; // Forcer la remontée à OPC
						DevIODbSetIo2( &sPassportRealTime[usIndex],
									  psReqHistoRecord->sRecord[usIndex].sValue,
									  &psReqHistoRecord->sRecord[usIndex].usState,
									  psReqHistoRecord->sRecord[usIndex].sTime, psReqHistoRecord->sRecord[usIndex].usRecordType, TRUE, FALSE );

						if(sDevIOInitialisation.ulOpcHistoWait)
							Sleep(sDevIOInitialisation.ulOpcHistoWait);
						summed2 -= clock();
					}
				}
			}
			else if ( !sDevIOInitialisation.bArchNoUnknown )
			{
				// la donnee n'est pas dans l'historique

				// ce doit etre un type de donnee
				USHORT usTypeUnknown = psReqHistoRecord->sRecord[usIndex].usObjectType;
				CHAR achUnknown[DEVIO_LEN_OBJECT_LONG_NAME + 1];

				hHandleDataRealTime[usIndex] = 0;

				for(usCmpDllArchives = 0 ; usCmpDllArchives < sDevIOInitialisation.usDevIONumberOfDllArchives ;  
					usCmpDllArchives++)
				{

					if( psReqHistoRecord->sRecord[usIndex].aucBlocAddress[0] != '\0' )
						sprintf( achUnknown, "%s.%s.%s", psReqHistoRecord->sHistoricalRequest.sHeader.sPassport.psEquipment->sHeader.aucName,
														 psReqHistoRecord->sRecord[usIndex].aucBlocAddress,
														 psReqHistoRecord->sRecord[usIndex].aucDataAddress );
					else
						sprintf( achUnknown, "%s.%s", psReqHistoRecord->sHistoricalRequest.sHeader.sPassport.psEquipment->sHeader.aucName,
													  psReqHistoRecord->sRecord[usIndex].aucDataAddress );

					// les historiques sont des donnees pures
					if(( usTypeUnknown < DEVIO_DATA_BOOL ) || ( usTypeUnknown > DEVIO_DATA_DOUBLE ))
						usTypeUnknown = DEVIO_DATA_HISTORICALS_RECORDS;

					usReturn = sDevIOInitialisation.sDevIOArchivesFunctions[usCmpDllArchives].DBRecord(
								psReqHistoRecord->sHistoricalRequest.sHistorical,
								psReqHistoRecord->sRecord[usIndex].sTime,
								DEVIO_UNSIGNIFIANT / 100, // 8 digits
								achUnknown,
								"", // description : non utilisé dans cette version
								psReqHistoRecord->sRecord[usIndex].sValue,
								psReqHistoRecord->sRecord[usIndex].usState,
								usTypeUnknown,
								"", // others parameters : non utilisé dans cette version
								HISTO_RECORD_TYPE_UNKNOWN );
				}

			}
		}
		else
		{
			hHandleDataRealTime[usIndex] = 0;
		}
	}

	DevIoDBUnLockEvent();


	for (usIndex = 0; usIndex < psReqHistoRecord->usNumberOfRecords; usIndex++)
	{
		if (hHandleDataRealTime[usIndex] != 0)
		{
			// archivage en append dans le fichier associé à l'historique..
			usReturn = DevioBaseTextWriteHistorical (
						psReqHistoRecord,
						psReqHistoRecord->sRecord[usIndex].sTime,
						hHandleDataRealTime[usIndex],
						sPassportRealTime[usIndex].sId.aucName,
						"",
						abPhysicalValueSet[usIndex] ? sPhysicalValue[usIndex] : psReqHistoRecord->sRecord[usIndex].sValue,
						DevIOStatus2Text (psReqHistoRecord->sRecord[usIndex].usState),
						psReqHistoRecord->sRecord[usIndex].usState,
						sPassportRealTime[usIndex].sId.usObjectType,
						"",
						psReqHistoRecord->sRecord[usIndex].usRecordType);

			// Archivages dans d'autres formats que le format standard..
			for(usCmpDllArchives = 0 ; usCmpDllArchives < sDevIOInitialisation.usDevIONumberOfDllArchives ;  
				usCmpDllArchives++)
			{
				summed1 += clock();
				usReturn = sDevIOInitialisation.sDevIOArchivesFunctions[usCmpDllArchives].DBRecord(
							psReqHistoRecord->sHistoricalRequest.sHistorical,
							psReqHistoRecord->sRecord[usIndex].sTime,
							hHandleDataRealTime[usIndex],
							sPassportRealTime[usIndex].sId.aucName,
							"", // description : non utilisé dans cette version
							abPhysicalValueSet[usIndex] ? sPhysicalValue[usIndex] : psReqHistoRecord->sRecord[usIndex].sValue, //Modif CF 06062007 valeur mise à l'échelle
							psReqHistoRecord->sRecord[usIndex].usState,
							usArchiveObjectType[usIndex], //sPassportRealTime[ucIndex].sId.usObjectType,
							"",
							psReqHistoRecord->sRecord[usIndex].usRecordType); // others parameters : non utilisé dans cette version
				summed1 -= clock();
			}
		}
	}

	summed1 += clock();
	summed2 += clock();
	overall =  clock() - start;

	DevIOLogMsg("DevIOServerArchiveHistoricalData","Really processed %d records in %ld ms (ODBC alone: %ld ms - SetIO %ld )"
			,processed
			,(long)( 1000L * ( overall ) / CLOCKS_PER_SEC )
			,(long)( 1000L * ( overall - summed1 ) / CLOCKS_PER_SEC )
			,(long)( 1000L * ( overall - summed2 ) / CLOCKS_PER_SEC )
			);

return (usErreur);
}

USHORT DevIOServerArchiveHistoricalCnx( PDEVIO_SRV_HISTORICAL_RECORD psRecord )
{
USHORT usErreur = DEVIO_OK;
USHORT usCmpDllArchives;
_DEVIO_HISTORICAL_ATTRIBUTS sHistorical;
_DEVIO_VALUE sValue;
CHAR achValue[DEVIO_LEN_ARCHIVE_VALUE_ASCII + 1];
CHAR achInOut[] = "OUT|";


	DevIOLogMsg( "DevIOServerArchiveHistoricalCnx", "DevIOServerArchiveHistoricalCnx" );

	usErreur = DevIoDBLockEvent();
	
	if(!usErreur)
	{
		memset( &sHistorical, 0, sizeof ( _DEVIO_HISTORICAL_ATTRIBUTS ));
		memset( &sValue, 0, sizeof( _DEVIO_VALUE ));

		// construction de szValue
		if( psRecord->sRecord[0].sValue.b )
			sprintf( achInOut, "IN|" );

		sprintf( achValue, "%s%s|%s|%s", achInOut,
										 psRecord->sHistoricalRequest.aucEquipmentInterface,
										 psRecord->sHistoricalRequest.sHeader.aucChannelInterface, 
										 psRecord->sHistoricalRequest.aucEquipmentCallAddress );

		sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
		sValue.sBuffer.usLengthMax = DEVIO_LEN_ARCHIVE_VALUE_ASCII;
		sValue.sBuffer.usLength = (USHORT)(strlen( achValue ));
		sValue.sBuffer.pvData = &achValue;

		for( usCmpDllArchives = 0; usCmpDllArchives < sDevIOInitialisation.usDevIONumberOfDllArchives; usCmpDllArchives++ )
			usErreur = sDevIOInitialisation.sDevIOArchivesFunctions[usCmpDllArchives].DBRecord(
						sHistorical,
						psRecord->sRecord[0].sTime,
						psRecord->sHistoricalRequest.hEquipmentHandle,
						psRecord->sHistoricalRequest.aucEquipmentAddress,
						"", // description : non utilisé dans cette version
						sValue,
						psRecord->sRecord[0].usState,
						DEVIO_EQUIPMENT,
						"", // others parameters : non utilisé dans cette version
						psRecord->sRecord[0].usRecordType );


		DevIoDBUnLockEvent();
	}

	DevIOLogMsg("DevIOServerArchiveHistoricalCnx","Really processed records" );

return (usErreur);
}

USHORT DevIOServerArchiveHistoricalCtrlState( PDEVIO_SRV_HISTORICAL_RECORD psRecord )
{
USHORT usErreur = DEVIO_OK;
CHAR pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME + 1];
_DEVIO_PASSPORT sPassport;

	DevIOLogMsg( "DevIOServerArchiveHistoricalCtrlState", "DevIOServerArchiveHistoricalCtrlState" );

	usErreur = DevIoDBLockEvent();
	
	if(!usErreur)
	{
		// On met le mnémonique dans "psRecord->sHistoricalRequest.aucEquipmentAddress"
		sprintf( pszObjectName, "%s%c%s", psRecord->sHistoricalRequest.aucEquipmentAddress, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_ENTITY_IOCTRL_STATE_H );
		usErreur = DevIOGetPassport(pszObjectName, DEVIO_NO_HANDLE, &sPassport);

		if (usErreur == DEVIO_OK)
		{
			sPassport.sMem.psHeader->usEvenFamilly = DEVIO_ALWAY_EVENT; // Forcer la remontée à OPC
			DevIODbSetIo2( &sPassport,
						  psRecord->sRecord[0].sValue,
						  &psRecord->sRecord[0].usState,
						  psRecord->sRecord[0].sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE, FALSE );

			if(sDevIOInitialisation.ulOpcHistoWait)
				Sleep(sDevIOInitialisation.ulOpcHistoWait);
		}
		else
		{
			DevIOLogMsg( "DevIOServerArchiveHistoricalCtrlState", "Unknown data <%s>",  pszObjectName);
		}

		DevIoDBUnLockEvent();
	}

return (usErreur);
}

DWORD WINAPI DevIOThreadHisto(LPVOID unused)
{
PDEVIO_SRV_HISTORICAL_RECORD pReqData = 0;

	// on se place en attente des messages propres au enregistrement d'historiques..
	while(sDevIOInitialisation.usNbClients || pReqData != 0)
	{
		ULONG ulTailleRequete = 0;
		pReqData = DevIOPullHisto(sDevIOInitialisation.usNbClients != 0, &ulTailleRequete);
		if ( pReqData != 0 )
		{
			if(( pReqData->sHistoricalRequest.sHeader.usClientRid == DEVIO_RID_CONNECTION )
			|| ( pReqData->sHistoricalRequest.sHeader.usClientRid == DEVIO_RID_UNSOLLICITED_CONNECTION )
			|| ( pReqData->sHistoricalRequest.sHeader.usClientRid == DEVIO_RID_DISCONNECTION )
			|| ( pReqData->sHistoricalRequest.sHeader.usClientRid == DEVIO_RID_UNSOLLICITED_DISCONNECTION )
			|| ( pReqData->sHistoricalRequest.sHeader.usClientRid == DEVIO_RID_INCOMING_CONNECTION_ERROR )
			|| ( pReqData->sHistoricalRequest.sHeader.usClientRid == 0 
					&& pReqData->usNumberOfRecords == 1 
					&& pReqData->sRecord[0].usRecordType == HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN ))
			{
				// historique d'une (de)connexion equipement
				// pas de recallage de pointeurs, c'est un enregistrement pur, qui vient de DevIO
				DevIOServerArchiveHistoricalCnx( pReqData );
			}
			else if (pReqData->sHistoricalRequest.sHeader.usClientRid == DEVIO_RID_HISTORICAL)
			{
				// historique de la "fin d'archivage des valerurs d'une requete d'historique"
				DevioRedundancyRouteRealTimeHistorical(pReqData->sHistoricalRequest.aucEquipmentInterface, &pReqData->sHistoricalRequest, DEVIO_PRIORITY_HIGH, FALSE);
			}
			else if (pReqData->sHistoricalRequest.sHeader.usClientRid == DEVIO_RID_HISTORICAL_RECORD)
			{
				// historique de la fin d'archivage des valeurs de données d'historique non sollicitées
				DevioRedundancyRouteRealTimeHistorical(pReqData->sHistoricalRequest.aucEquipmentInterface, &pReqData->sHistoricalRequest, DEVIO_PRIORITY_HIGH, TRUE);
			}
			else if ( pReqData->sHistoricalRequest.sHeader.usClientRid == DEVIO_RID_UNSOLLICITED_IOCTRL ) // Pas l'air d'être utilisé
			{
				DevIOServerArchiveHistoricalCtrlState( pReqData );
			}
			else
			{
				DevIOReqSetPointers2(pszDevIONameServeur, DEVIO_RID_HISTORICAL_RECORD, pReqData, ulTailleRequete);
				DevIOServerArchiveHistoricalData( pReqData );
			}
			
			// libération de la rêquête
			MemFree(pReqData);
		}
	}

	return 0;
}


struct DevIOReadHistoricalDataByGroup_ScanUserData {
	_PDEVIO_PASSPORT psPassport;
	PCHAR pchOptionGroup;
	USHORT usErreur;
};

BOOL DevIOReadHistoricalDataByGroup_ScanHistos(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
_PDEVIO_HISTORICAL_DATA psHisto;
struct DevIOReadHistoricalDataByGroup_ScanUserData *pUserData = (struct DevIOReadHistoricalDataByGroup_ScanUserData *)userdata;

	psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usObjectNumber]);
	if (strstr(psHisto->sHeaderIO.aucParameters, pUserData->pchOptionGroup) != 0)
	{
		pUserData->psPassport->psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL += 1;
		DevIOAddPeriodicRW(&pUserData->psPassport->psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psHisto, psHisto->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_DATA_HISTORICAL);
		pUserData->usErreur = DEVIO_OK;
	}

	return FALSE; // Don't stop
}

USHORT DevIOReadHistoricalDataByGroup(_DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PBOOL pbInternalCmd,
					  USHORT usGroup)
{
// demande de lecture de toutes les données temps réel d'un même équipement.
USHORT usErreur = DEVIO_NOT_FOUND;
_PDEVIO_HISTORICAL_DATA psHisto; // pointeur sur les structures mémoires d'E/S
USHORT usCmp;
_DEVIO_ID	sIdEquipment;
CHAR achOptionGroup[15];
struct DevIOReadHistoricalDataByGroup_ScanUserData userdata;

	strcpy(achOptionGroup, "-GRP");
	achOptionGroup[strlen("-GRP")] = '0' + usGroup;
	achOptionGroup[strlen("-GRP") + 1] = '\0';

	// trouver le numéro d'équipement associé à la variable de demande de lecture en bloc des Histos
	DevIOGetIdentity(DEVIO_NO_NAME, sPassport.psEquipment->sHeader.hHandle, &sIdEquipment);

if (sDevIOInitialisation.bUseIndexes)
{
	userdata.psPassport = &sPassport;
	userdata.usErreur = usErreur;
	userdata.pchOptionGroup = achOptionGroup;
	DevIOIndexScanHistoricals(sIdEquipment.ulObjectNumber, &DevIOReadHistoricalDataByGroup_ScanHistos, &userdata);
	usErreur = userdata.usErreur;
}
else
{
	for( usCmp = 0; usCmp < sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber; usCmp++ )
	{
		psHisto = &sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCmp];
		if (psHisto->sHeaderIO.ulEquipmentNumber != DEVIO_UNSIGNIFIANT)
		{
			if( psHisto->sHeader.aucName[0] != 0 )
			{
				if (psHisto->sHeaderIO.ulEquipmentNumber == sIdEquipment.ulObjectNumber
					&& strstr(psHisto->sHeaderIO.aucParameters, achOptionGroup) != 0)
				{
					sPassport.psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL += 1;
					DevIOAddPeriodicRW(&sPassport.psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psHisto, psHisto->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_DATA_HISTORICAL);
					usErreur = DEVIO_OK;
		  		}
			}
		}
	}
}
	
return usErreur;
}


struct DevIOReadAllHistoricalsData_ScanUserData {
	_PDEVIO_PASSPORT psPassport;
	USHORT usErreur;
};

BOOL DevIOReadAllHistoricalsData_ScanHistos(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
_PDEVIO_HISTORICAL_DATA psHisto;
struct DevIOReadAllHistoricalsData_ScanUserData *pUserData = (struct DevIOReadAllHistoricalsData_ScanUserData *)userdata;

	psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usObjectNumber]);
	pUserData->psPassport->psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL += 1;
	DevIOAddPeriodicRW(&pUserData->psPassport->psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psHisto, psHisto->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_DATA_HISTORICAL);
	pUserData->usErreur = DEVIO_OK;

	return FALSE; // Don't stop
}

USHORT DevIOReadAllHistoricalsData(_DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PBOOL pbInternalCmd)
{
// demande de lecture de tous les Historiques d'un même équipement.
USHORT usErreur = DEVIO_NOT_FOUND;
_PDEVIO_HISTORICAL_DATA psHisto; // pointeur sur les structures mémoires d'E/S
DEVIO_OBJECT_NUMBER usCmp ;
_DEVIO_ID	sIdEquipment;
struct DevIOReadAllHistoricalsData_ScanUserData userdata;

	// trouver le numéro d'équipement associé à la variable de demande de lecture en bloc des Histos
	DevIOGetIdentity(DEVIO_NO_NAME,sPassport.psEquipment->sHeader.hHandle,&sIdEquipment);

if (sDevIOInitialisation.bUseIndexes)
{
	userdata.psPassport = &sPassport;
	userdata.usErreur = usErreur;
	DevIOIndexScanHistoricals(sIdEquipment.ulObjectNumber, &DevIOReadAllHistoricalsData_ScanHistos, &userdata);
	usErreur = userdata.usErreur;
}
else
{
	// pour chaque entité dans le type
	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber ; usCmp++)
	{
		psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCmp]);

		if( psHisto->sHeader.aucName[0] != 0 )
		{
			if(psHisto->sHeaderIO.ulEquipmentNumber == sIdEquipment.ulObjectNumber)
			{
				sPassport.psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL += 1;
				DevIOAddPeriodicRW(&sPassport.psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psHisto, psHisto->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_DATA_HISTORICAL);
				usErreur = DEVIO_OK;
		  	}
		}
	}
}
	
return(usErreur);
}


BOOL DevIOReadAllHistoricalsIncomingCallData_ScanHistos(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
_PDEVIO_HISTORICAL_DATA psHisto;
struct DevIOReadAllHistoricalsData_ScanUserData *pUserData = (struct DevIOReadAllHistoricalsData_ScanUserData *)userdata;

	psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usObjectNumber]);
	if(strstr(psHisto->sHeaderIO.aucParameters,DEVIO_PARAMETER_HISTORICAL_INCOMING_CALL))
	{
		pUserData->psPassport->psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL += 1;
		DevIOAddPeriodicRW(&pUserData->psPassport->psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psHisto, psHisto->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_DATA_HISTORICAL);
		pUserData->usErreur = DEVIO_OK;
	}

	return FALSE; // Don't stop
}

USHORT DevIOReadAllHistoricalsIncomingCallData(_DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PBOOL pbInternalCmd)
{
// demande de lecture de tous les Historiques d'un même équipement, dédiés aux appels entrants
USHORT usErreur = DEVIO_OK ;
_PDEVIO_HISTORICAL_DATA psHisto; // pointeur sur les structures mémoires d'E/S
DEVIO_OBJECT_NUMBER usCmp ;
_DEVIO_ID	sIdEquipment;
struct DevIOReadAllHistoricalsData_ScanUserData userdata;

	// trouver le numéro d'équipement associé à la variable de demande de lecture en bloc des Histos
	usErreur = DevIOGetIdentity(DEVIO_NO_NAME,sPassport.psEquipment->sHeader.hHandle,&sIdEquipment);

	if (!usErreur && sDevIOInitialisation.bUseIndexes)
	{
		userdata.psPassport = &sPassport;
		userdata.usErreur = usErreur;
		DevIOIndexScanHistoricals(sIdEquipment.ulObjectNumber, &DevIOReadAllHistoricalsIncomingCallData_ScanHistos, &userdata);
		usErreur = userdata.usErreur;
	}
	else if(!usErreur)
	{
		usErreur = DEVIO_NOT_FOUND;

		// pour chaque entité dans le type
		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber ; usCmp++)
		{
			psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCmp]);

			if( psHisto->sHeader.aucName[0] != 0 )
			{
				if(psHisto->sHeaderIO.ulEquipmentNumber == sIdEquipment.ulObjectNumber)
				{
					// l'historique est-il déclaré comme lisible en appel entrant ?
					if(strstr(psHisto->sHeaderIO.aucParameters,DEVIO_PARAMETER_HISTORICAL_INCOMING_CALL))
					{
						sPassport.psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL += 1;
						DevIOAddPeriodicRW(&sPassport.psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psHisto, psHisto->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_DATA_HISTORICAL);
						usErreur = DEVIO_OK;
					}
		  		}
			}
		}
	}
	
return(usErreur);
}

BOOL DevIOReadAllHistoricalsAlarms_ScanHistos(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
_PDEVIO_HISTORICAL_DATA psHisto;
struct DevIOReadAllHistoricalsData_ScanUserData *pUserData = (struct DevIOReadAllHistoricalsData_ScanUserData *)userdata;

	psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usObjectNumber]);
	if(strstr(psHisto->sHeaderIO.aucParameters,DEVIO_PARAMETER_ALARMS))
	{
		pUserData->psPassport->psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL += 1;
		DevIOAddPeriodicRW(&pUserData->psPassport->psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psHisto, psHisto->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_DATA_HISTORICAL);
		pUserData->usErreur = DEVIO_OK;
	}

	return FALSE; // Don't stop
}

USHORT DevIOReadAllHistoricalsAlarms(_DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PBOOL pbInternalCmd)
{
// demande de lecture de tous les Historiques d'un même équipemen, dédiés aux appels entrants
USHORT usErreur = DEVIO_OK ;
_PDEVIO_HISTORICAL_DATA psHisto; // pointeur sur les structures mémoires d'E/S
DEVIO_OBJECT_NUMBER usCmp ;
_DEVIO_ID	sIdEquipment;
struct DevIOReadAllHistoricalsData_ScanUserData userdata;

	// trouver le numéro d'équipement associé à la variable de demande de lecture en bloc des Histos
	usErreur = DevIOGetIdentity(DEVIO_NO_NAME,sPassport.psEquipment->sHeader.hHandle,&sIdEquipment);

	if (!usErreur && sDevIOInitialisation.bUseIndexes)
	{
		userdata.psPassport = &sPassport;
		userdata.usErreur = usErreur;
		DevIOIndexScanHistoricals(sIdEquipment.ulObjectNumber, &DevIOReadAllHistoricalsAlarms_ScanHistos, &userdata);
		usErreur = userdata.usErreur;
	}
	else if(!usErreur)
	{
		usErreur = DEVIO_NOT_FOUND;

		// pour chaque entité dans le type
		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber ; usCmp++)
		{
			psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCmp]);

			if( psHisto->sHeader.aucName[0] != 0 )
			{
				if(psHisto->sHeaderIO.ulEquipmentNumber == sIdEquipment.ulObjectNumber)
				{
					// l'historique est-il déclaré comme lisible en appel entrant ?
					if(strstr(psHisto->sHeaderIO.aucParameters,DEVIO_PARAMETER_ALARMS))
					{
						sPassport.psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL += 1;
						DevIOAddPeriodicRW(&sPassport.psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psHisto, psHisto->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_DATA_HISTORICAL);
						usErreur = DEVIO_OK;
					}
		  		}
			}
		}
	}
	
return(usErreur);
}


BOOL DevIOReadAllHistoricalsNotAlarms_ScanHistos(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata)
{
_PDEVIO_HISTORICAL_DATA psHisto;
struct DevIOReadAllHistoricalsData_ScanUserData *pUserData = (struct DevIOReadAllHistoricalsData_ScanUserData *)userdata;

	psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usObjectNumber]);
	if(!strstr(psHisto->sHeaderIO.aucParameters,DEVIO_PARAMETER_ALARMS))
	{
		pUserData->psPassport->psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL += 1;
		DevIOAddPeriodicRW(&pUserData->psPassport->psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psHisto, psHisto->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_DATA_HISTORICAL);
		pUserData->usErreur = DEVIO_OK;
	}

	return FALSE; // Don't stop
}

USHORT DevIOReadAllHistoricalsNotAlarms(_DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus,_PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,PBOOL pbInternalCmd)
{
// demande de lecture de tous les Historiques d'un même équipemen, dédiés aux appels entrants
USHORT usErreur = DEVIO_OK ;
_PDEVIO_HISTORICAL_DATA psHisto; // pointeur sur les structures mémoires d'E/S
DEVIO_OBJECT_NUMBER usCmp ;
_DEVIO_ID	sIdEquipment;
struct DevIOReadAllHistoricalsData_ScanUserData userdata;

	// trouver le numéro d'équipement associé à la variable de demande de lecture en bloc des Histos
	usErreur = DevIOGetIdentity(DEVIO_NO_NAME,sPassport.psEquipment->sHeader.hHandle,&sIdEquipment);

	if (!usErreur && sDevIOInitialisation.bUseIndexes)
	{
		userdata.psPassport = &sPassport;
		userdata.usErreur = usErreur;
		DevIOIndexScanHistoricals(sIdEquipment.ulObjectNumber, &DevIOReadAllHistoricalsNotAlarms_ScanHistos, &userdata);
		usErreur = userdata.usErreur;
	}
	else if(!usErreur)
	{
		usErreur = DEVIO_NOT_FOUND;

		// pour chaque entité dans le type
		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber ; usCmp++)
		{
			psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCmp]);

			if( psHisto->sHeader.aucName[0] != 0 )
			{
				if(psHisto->sHeaderIO.ulEquipmentNumber == sIdEquipment.ulObjectNumber)
				{
					// l'historique est-il déclaré comme lisible en appel entrant ?
					if(!strstr(psHisto->sHeaderIO.aucParameters,DEVIO_PARAMETER_ALARMS))
					{
						sPassport.psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL += 1;
						DevIOAddPeriodicRW(&sPassport.psEquipmentInterface->pPeriodicAcces, (_PDEVIO_OBJECT_GLOBAL_HEADER_IO)psHisto, psHisto->sHeader.hHandle, DEVIO_EVENT, 0, DEVIO_DATA_HISTORICAL);
						usErreur = DEVIO_OK;
					}
		  		}
			}
		}
	}
	
return(usErreur);
}

VOID DevIOEnqueueHistoricalRecord(UCHAR aucName[], PDEVIO_SRV_HISTORICAL_RECORD psReqHistoRecord, ULONG ulTaille)
{
	USHORT usCmp,
			usNbAlarms = 0,
			usNbValues = 0;
	ULONG	ulSizeAlarms = 0,
			ulSizeValues = 0;

	// on fait suivre le nom de l'interface équipement pour l'identification
	// non sollicitée des données.
	strcpy(psReqHistoRecord->sHistoricalRequest.aucEquipmentInterface,aucName);

	for ( usCmp = 0; usCmp < psReqHistoRecord->usNumberOfRecords; ++usCmp )
	{
		if (psReqHistoRecord->sRecord[usCmp].usRecordType == HISTO_RECORD_TYPE_ALARM )
		{
			usNbAlarms += 1;

			if((psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_ARRAY) || 
				(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_STRING) ||
				(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_STRUCTURE) ||
				(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_OBJECTS_ARRAY) )
			{
				ulSizeAlarms += psReqHistoRecord->sRecord[usCmp].sValue.sBuffer.usLength ;
			}
		}
		else
		{
			usNbValues += 1;

			if((psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_ARRAY) || 
				(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_STRING) ||
				(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_STRUCTURE) ||
				(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_OBJECTS_ARRAY) )
			{
				ulSizeValues += psReqHistoRecord->sRecord[usCmp].sValue.sBuffer.usLength ;
			}
		}
	}

	if (ulTaille < sizeof(DEVIO_SRV_HISTORICAL_RECORD) + ulSizeAlarms + ulSizeValues)
	{
		DevIOLogMsg("DevIOEnqueueHistoricalRecord", "Error in record request size. Given: %lu, expected: %lu", ulTaille, sizeof(DEVIO_SRV_HISTORICAL_RECORD) + ulSizeAlarms + ulSizeValues);
		return;
	}

	if ( usNbAlarms == 0 || usNbValues == 0 )
	{
		DevIOPushHisto( psReqHistoRecord, ulTaille, usNbAlarms != 0 );
	}
	else
	{
		PDEVIO_SRV_HISTORICAL_RECORD psAlarmRecords = (PDEVIO_SRV_HISTORICAL_RECORD)MemAlloc( sizeof(DEVIO_SRV_HISTORICAL_RECORD) + ulSizeAlarms );
		PDEVIO_SRV_HISTORICAL_RECORD psValueRecords = (PDEVIO_SRV_HISTORICAL_RECORD)MemAlloc( sizeof(DEVIO_SRV_HISTORICAL_RECORD) + ulSizeValues );
		PBYTE pbData = (PBYTE)(psReqHistoRecord + 1),
				pbDataAlarms = (PBYTE)(psAlarmRecords + 1),
				pbDataValues = (PBYTE)(psValueRecords + 1);

		psAlarmRecords->sHeader = psReqHistoRecord->sHeader;
		psAlarmRecords->sHistoricalRequest = psReqHistoRecord->sHistoricalRequest;
		psAlarmRecords->usOffsetDataArray = psReqHistoRecord->usOffsetDataArray;
		psAlarmRecords->usNumberOfRecords = usNbAlarms;

		psValueRecords->sHeader = psReqHistoRecord->sHeader;
		psValueRecords->sHistoricalRequest = psReqHistoRecord->sHistoricalRequest;
		psValueRecords->usOffsetDataArray = psReqHistoRecord->usOffsetDataArray;
		psValueRecords->usNumberOfRecords = usNbValues;

		usNbAlarms = 0;
		usNbValues = 0;
		for ( usCmp = 0; usCmp < psReqHistoRecord->usNumberOfRecords; ++usCmp )
		{
			if ( psReqHistoRecord->sRecord[usCmp].usRecordType == HISTO_RECORD_TYPE_ALARM )
			{
				psAlarmRecords->sRecord[usNbAlarms++] = psReqHistoRecord->sRecord[usCmp];

				if((psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_ARRAY) || 
					(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_STRING) ||
					(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_STRUCTURE) ||
					(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_OBJECTS_ARRAY) )
				{
					ULONG len = psReqHistoRecord->sRecord[usCmp].sValue.sBuffer.usLength;

					memcpy(pbDataAlarms, pbData, len);
					pbData += len;
					pbDataAlarms += len;
				}
			}
			else
			{
				psValueRecords->sRecord[usNbValues++] = psReqHistoRecord->sRecord[usCmp];

				if((psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_ARRAY) || 
					(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_STRING) ||
					(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_DATA_STRUCTURE) ||
					(psReqHistoRecord->sRecord[usCmp].usObjectType == DEVIO_OBJECTS_ARRAY) )
				{
					ULONG len = psReqHistoRecord->sRecord[usCmp].sValue.sBuffer.usLength;

					memcpy(pbDataValues, pbData, len);
					pbData += len;
					pbDataValues += len;
				}
			}
		}

		DevIOPushHisto( psAlarmRecords, sizeof(DEVIO_SRV_HISTORICAL_RECORD) + ulSizeAlarms, TRUE );
		DevIOPushHisto( psValueRecords, sizeof(DEVIO_SRV_HISTORICAL_RECORD) + ulSizeValues, FALSE );
		MemFree(psReqHistoRecord);
	}
}

VOID DevIOEnqueueHistoricalRD(UCHAR aucName[], PDEVIO_SRV_HISTORICAL pReqHisto)
{
	// mise en file d'attente d'une requete de fin de dépilement de valeurs de données d'historiques

	if (pReqHisto)
	{
		// seulement si statut DEVIO_OK (si TASK_START/RUN/STOP ou NO_DATA, l'index ne change pas)
		if (pReqHisto->usState == DEVIO_OK)
		{
			// si historique contient des données
			if (pReqHisto->usNumberOfData > 0)
			{
				PDEVIO_SRV_HISTORICAL_RECORD pReqHR;
				ULONG ulSizeObjects = (pReqHisto->usNumberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);
				USHORT index;

				for (index = 0; index < pReqHisto->usNumberOfData; index++)
				{
					if ((pReqHisto->sObject[index].usType == DEVIO_DATA_ARRAY) ||
						(pReqHisto->sObject[index].usType == DEVIO_DATA_STRING) ||
						(pReqHisto->sObject[index].usType == DEVIO_DATA_STRUCTURE))
						ulSizeObjects += pReqHisto->sObject[index].sValue.sBuffer.usLengthMax;
				}

				pReqHR = (PDEVIO_SRV_HISTORICAL_RECORD)MemAlloc(sizeof(DEVIO_SRV_HISTORICAL_RECORD) + ulSizeObjects);
				memset(pReqHR, 0, sizeof(DEVIO_SRV_HISTORICAL_RECORD) + ulSizeObjects);

				memcpy(&pReqHR->sHistoricalRequest, pReqHisto, sizeof(DEVIO_SRV_HISTORICAL) + ulSizeObjects);

				// simulation d'un historique de 0 enregistrement ! avec un RID qui va bien
				pReqHR->sHistoricalRequest.sHeader.usClientRid = DEVIO_RID_HISTORICAL;

				strcpy(pReqHR->sHistoricalRequest.aucEquipmentInterface, aucName);
				
				// push de la requête
				DevIOPushHisto(pReqHR, sizeof(DEVIO_SRV_HISTORICAL_RECORD) + ulSizeObjects, FALSE);
			}
		}
	}
}

VOID DevIOEnqueueHistoricalRecordsRD(PDEVIO_SRV_HISTORICAL_RECORD pReqHR, ULONG ulTaille)
{
	// mise en file d'attente de la requete de fin de dépilement de valeurs de données d'historiques recues spontanément

	if (pReqHR)
		DevIOPushHisto(pReqHR, ulTaille, FALSE);

}

PDEVIO_SRV_HISTORICAL_RECORD DevIOBuildRequestHistoricalRecordsRD(UCHAR aucName[], PDEVIO_SRV_HISTORICAL_RECORD pReqHR)
{
	// construction d'une requête de fin de dépilement de valeurs de données d'historiques recues spontanément

	if (pReqHR)
	{
		// si il y a des données
		if (pReqHR->usNumberOfRecords > 0)
		{
			_DEVIO_ID sDevioId;
			UCHAR indexInit;

			// allocation pour 1 objet (simple: pas de valeur pour les éventuels types avec buffer)
			// l'idée, c'est de répertorier les données qui devront être transférer par la redondance
			// Préallocation taille maxi pour ne pas faire de réallocation couteuses
			PDEVIO_SRV_HISTORICAL_RECORD pReqRD = (PDEVIO_SRV_HISTORICAL_RECORD)MemAlloc(sizeof(DEVIO_SRV_HISTORICAL_RECORD) + (pReqHR->usNumberOfRecords * sizeof(DEVIO_SRV_OBJECT)));

			memset(pReqRD, 0, sizeof(DEVIO_SRV_HISTORICAL_RECORD) + (pReqHR->usNumberOfRecords * sizeof(DEVIO_SRV_OBJECT)));
			memcpy(&pReqRD->sHistoricalRequest, pReqHR, sizeof(DEVIO_SRV_HISTORICAL));
			pReqRD->sHistoricalRequest.usNumberOfData = 0;
			for (indexInit = 0; indexInit < pReqHR->usNumberOfRecords; indexInit++)
			{
				pReqRD->sHistoricalRequest.sObject[indexInit].hHandle = DEVIO_NO_HANDLE;
			}

			memset(&sDevioId, 0, sizeof(_DEVIO_ID));

			if (DevIOGetIdentity(DEVIO_NO_NAME, pReqHR->sHistoricalRequest.hHandle, &sDevioId) == DEVIO_OK)
			{
				UCHAR index;
				for (index = 0; index < pReqHR->usNumberOfRecords; index++)
				{
					_DEVIO_OBJECT_HANDLE hHandle = DEVIO_NO_HANDLE;
					if (DevIOGetHistoricalData(sDevioId.ulObjectNumber, pReqHR->sHistoricalRequest.aucEquipmentAddress, pReqHR->sRecord[index].aucDataAddress, pReqHR->sRecord[index].usObjectType, pReqHR->sRecord[index].aucBlocAddress, &hHandle) == DEVIO_OK)
					{
						pReqRD->sHistoricalRequest.sObject[pReqRD->sHistoricalRequest.usNumberOfData].hHandle = hHandle;
						pReqRD->sHistoricalRequest.sObject[pReqRD->sHistoricalRequest.usNumberOfData].usType = pReqHR->sRecord[index].usObjectType;
						pReqRD->sHistoricalRequest.sObject[pReqRD->sHistoricalRequest.usNumberOfData].usState = pReqHR->sRecord[index].usState;

						pReqRD->sHistoricalRequest.usNumberOfData++;
					}
					else
					{
						DevIOLogMsg("DevIOBuildRequestHistoricalRecordsRD", "Error get data historical : address <%s> bloc <%s>", pReqHR->sRecord[index].aucDataAddress, pReqHR->sRecord[index].aucBlocAddress);
					}
				}

				if (pReqRD->sHistoricalRequest.usNumberOfData)
				{
					// simulation d'un historique de 0 enregistrement ! avec un RID qui va bien
					pReqRD->sHistoricalRequest.sHeader.usClientRid = DEVIO_RID_HISTORICAL_RECORD;

					strcpy(pReqRD->sHistoricalRequest.aucEquipmentInterface, aucName);
					
					return pReqRD;
				}
			}
			else
			{
				DevIOLogMsg("DevIOBuildRequestHistoricalRecordsRD", "Error get historical handle (%u) identity", pReqHR->sHistoricalRequest.hHandle);
			}

			// Si on est là, la mémoire doit être rendu
			MemFree(pReqRD);
		}
	}

return 0;
}