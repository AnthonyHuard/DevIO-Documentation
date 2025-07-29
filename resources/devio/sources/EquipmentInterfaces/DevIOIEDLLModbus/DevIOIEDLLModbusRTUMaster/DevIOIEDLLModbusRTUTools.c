//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEDLLModbusRTUTools.c			V1.0					 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches Liaison / réseau MODBUS Maître)						 **/
/**																			 **/
/**		Serveur DevIO														 **/
/**		-------------------------------										 **/		
/**		IE DevIO : DevIOIEMODBUS.exe ou autre (DevIOIESofbusPL...)			 **/
/**		-------------------------------										 **/
/**		IEDLL :    DevIOIEDLLModbusRTUMaster.dll							 **/
/**		-------------------------------										 **/
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe ou DevIOICTcpIP.exe	 **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLModbusRTUMaster (.lib)	(.DLL)			 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2006		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	15/05/2005	Création en vue de l'interface SOFBUS PL 					 **/
/******************************************************************************/

// Description brève de la couche liaison-réseau MODBUS 

// Protocole de type Maître / esclave : le mâitre interroge les esclaves...
// 253 Esclaves supportés (adresse liaison  = 1 à 253)
// l'adresse  0 correspond à une diffusion. 

#define _DEVIO_MODBUS_DLL_

#include "windows.h"		// include standard WINDOWS

#include "stdio.h"

#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "DevioIEModbusAddress.h"	// include propre aux interfaces DLL Modbus

#include "DevioIEDLLModbus.h"		// include propre au protocole MODBUS toute liaison confondue
#include "DevioIEDLLModbusInternal.h"		// include propre au protocole MODBUS toute liaison confondue

USHORT ModbusRTUGetIndexChannelByAddress(PSZ pszChannelInterface, PSZ pszChannelAddress, PSZ pszCallAddress,
										 PUSHORT pusIndexChannel)
{
USHORT usErreur = DEVIO_NOT_FOUND;
USHORT usCmpCanal;
USHORT usIndexFree = DEVIO_UNSIGNIFIANT_S;
UCHAR  aucSemModbusRTU[LEN_NAME_SEM+1];

	DevIOMutexRequest(hChannelContextMutex, DEVIO_WAIT_MUTEX);

	for(usCmpCanal = 0 ; usCmpCanal < MODBUS_RTU_MAX_CHANNEL ; usCmpCanal++)
	{
		if((	_stricmp(sChannelContext[usCmpCanal].aucChannelInterface, pszChannelInterface) == 0 )&&
			(_stricmp(sChannelContext[usCmpCanal].aucChannelAddress, pszChannelAddress) == 0 ))
		{
			// c'est notre canal
			*pusIndexChannel = usCmpCanal;
			strcpy( sChannelContext[usCmpCanal].aucEquipmentCallAddress, pszCallAddress );
			usErreur = DEVIO_OK;
			break;
		}
		else if((_stricmp(sChannelContext[usCmpCanal].aucChannelInterface,"") == 0 ) &&
				(_stricmp(sChannelContext[usCmpCanal].aucChannelAddress,  "") == 0 ) && 
				usIndexFree == DEVIO_UNSIGNIFIANT_S)

		{
			usIndexFree = usCmpCanal;
		}
	}

	if(usCmpCanal == MODBUS_RTU_MAX_CHANNEL)
	{
		// le canal n'a pas été encore utilisé.
		// on utilise si existante une place libre
		if(usIndexFree != DEVIO_UNSIGNIFIANT_S)
		{
			// un canal en plus
			*pusIndexChannel = usIndexFree;

			DevIOScreenMsg(	DEVIO_SCR_BLACK,"\n MODBUS use new channel index %u on <%s><%s> ( <%s> ) ", 
							usIndexFree,
							pszChannelInterface,
							pszChannelAddress,
							pszCallAddress);

			strcpy( sChannelContext[usIndexFree].aucChannelInterface, pszChannelInterface );
			strcpy( sChannelContext[usIndexFree].aucChannelAddress, pszChannelAddress );
			strcpy( sChannelContext[usIndexFree].aucEquipmentCallAddress, pszCallAddress );
			
			// Fonctionnement ou non en VRAI Maître-esclave (ex: NAPBUS..) : par défaut init IE
			sChannelContext[usIndexFree].bModbusProcessUnsollicitedData = bModbusProcessUnsollicitedData;

			sChannelContext[usIndexFree].ulControlFlag = 0;

			// sémaphore entre thread reception, fonction send et handler timer
			sprintf(aucSemModbusRTU,"%s%03u%02u",_SEM_MODBUS_MASTER,sIEInitialisation.sEquipmentInterface.sHeader.hHandle, usIndexFree);
			
			usErreur = DevIOMutexCreate(aucSemModbusRTU, FALSE,
							&sChannelContext[usIndexFree].hSemSynchroFifo);

			if(!usErreur)
			{
				// créer un timer utile à la gestion des sessions de polling et
				// sélecting, sur le canal
				usErreur = DevIOTimerAlloc(ModbusHandlerTimer, // fonction appelée sur expiration
								&sChannelContext[usIndexFree].usIdxTimer, // numéro de timer alloué
								MODBUS_RESOLUTION_TIMER,
								&sChannelContext[usIndexFree]); // context rappelé lors de l'appel à ModbusRTUHandlerTimer
			}

			if(!usErreur)
			{
				// créer un TIMER utile au controle de flux de la réception des trames
				usErreur = DevIOTimerAlloc(ModbusHandlerTimerFluxRecept, // fonction appelée sur expiration
						&sChannelContext[usIndexFree].usIdxTimerFluxRecept, // numéro de timer alloué
						MODBUS_RESOLUTION_TIMER,
						&sChannelContext[usIndexFree]); // context rappelé lors de l'appel à ModbusRTUHandlerTimer
			}

			if(!usErreur)
			{
				// créer un TIMER utile à la régulation de flux inter cycles
				usErreur = DevIOTimerAlloc(ModbusHandlerTimerWait, // fonction appelée sur expiration
						&sChannelContext[usIndexFree].usIdxTimerWait, // numéro de timer alloué
						MODBUS_RESOLUTION_TIMER,
						&sChannelContext[usIndexFree]); // context rappelé lors de l'appel à ModbusRTUHandlerTimer

				// On active l'automate de communication sur cette voie.
				ModbusStartPLStateMachine(&sChannelContext[usIndexFree]);
			}
		}
		else
		{
			// plus de place
			usErreur = DEVIO_TOO_SMALL ;

			DevIOScreenMsg(	DEVIO_SCR_RED,
							"\n MODBUS Too many channels IE on <%s><%s> ",
							pszChannelInterface,
							pszChannelAddress );
		}
	}

	DevIOMutexRelease(hChannelContextMutex);

return usErreur;
}

USHORT ModbusRTUGetIndexEqByAddress(USHORT usCanal,PSZ pszEquipmentCallAddress,
									PSZ pszEquipmentAddress, PUSHORT pusIndexEq)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
USHORT usCmpEq;
USHORT usIndexFree = DEVIO_UNSIGNIFIANT_S;

	*pusIndexEq = DEVIO_UNSIGNIFIANT_S; // par défaut

	for(usCmpEq = 0 ; usCmpEq < sChannelContext[usCanal].usNumberOfEquipmentsAlloc ; usCmpEq++)
	{
		if((_stricmp(pszEquipmentAddress,
				sChannelContext[usCanal].psEquipmentContext[usCmpEq].aucAddress) == 0 ) &&
			(_stricmp(pszEquipmentCallAddress,
				sChannelContext[usCanal].psEquipmentContext[usCmpEq].aucCallAddress) == 0 ))
		{
			// c'est notre équipement
			*pusIndexEq = usCmpEq ;
			usErreur = DEVIO_OK ;
			break;
		}
		else if((usIndexFree == DEVIO_UNSIGNIFIANT_S)  && 
				(!sChannelContext[usCanal].psEquipmentContext[usCmpEq].bCnx) )
		{
			usIndexFree = usCmpEq ;
		}
	}

	if(*pusIndexEq == DEVIO_UNSIGNIFIANT_S )
	{
		// l'équipement n'est pas déjà enregistré, on donne un indexe libre
		if(usIndexFree != DEVIO_UNSIGNIFIANT_S)
		{
			*pusIndexEq = usIndexFree ;
			// un équipement en plus sur le canal
			usErreur = DEVIO_OK ;
		}
		else
		{
			// il faut créer un nouvelle enregistrement et la table est saturée !!!
			*pusIndexEq = sChannelContext[usCanal].usNumberOfEquipmentsAlloc;


			sChannelContext[usCanal].usNumberOfEquipmentsAlloc +=  MODBUS_NUMBER_EQ_ALLOC;

			usErreur = DEVIO_OK ;			

			if(sChannelContext[usCanal].psEquipmentContext)
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n MODBUS RTU realloc %u index on channel index %u ", 
						sChannelContext[usCanal].usNumberOfEquipmentsAlloc ,usCanal);

				sChannelContext[usCanal].psEquipmentContext = (PMODBUS_CONTEXT_EQ)
					DevIOMemReAlloc(sChannelContext[usCanal].psEquipmentContext,
						sizeof(MODBUS_CONTEXT_EQ ) * sChannelContext[usCanal].usNumberOfEquipmentsAlloc);
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n MODBUS RTU alloc %u index on channel index %u ", 
						sChannelContext[usCanal].usNumberOfEquipmentsAlloc ,usCanal);

				sChannelContext[usCanal].psEquipmentContext = (PMODBUS_CONTEXT_EQ)
					DevIOMemAlloc(sizeof(MODBUS_CONTEXT_EQ ) 
											* sChannelContext[usCanal].usNumberOfEquipmentsAlloc);
			}
		}
	}

return(usErreur);
}

/*
USHORT ModbusGetLinkAddress(CHAR aucAddress[] , PBYTE pbyAdrLiaisonModbusRTU)
{
USHORT usErreur = DEVIO_OK ;

	// l'adresse equipement est uniquement constituée de l'adresse Modbus de niveau Liaison
	// cette adresse doit être comprise entre 0 (diffusion) et 255 (normalement 247 inclu), 
	// de 248 à 255, les adresses étant réservées.
	*pbyAdrLiaisonModbusRTU = (BYTE)atoi(aucAddress);

	if((*pbyAdrLiaisonModbusRTU < MODBUS_MIN_ADR_LIAISON) ||
					(*pbyAdrLiaisonModbusRTU >  MODBUS_MAX_ADR_LIAISON))
	{
		usErreur = DEVIO_BAD_CONFIG;
	}

return(usErreur);
}
*/
INT ModbusExtractParameterInt(PSZ pszAllParameters,PSZ pszParameterLookfor,INT iDefaut)
{
USHORT usWaitAfterEchange = 1 ; // par défaut, une milli pour le retournement.
PSZ pszParameterInt ;
INT iParameter  ;

	// pa rdéafut une valeur
	iParameter = iDefaut;

	// rechercher la clé associé au paramètre, de type -XXXX
	if(pszParameterInt = strstr(pszAllParameters , pszParameterLookfor) )
	{
		// se placer derrière la chaine (-XXXX)
		pszParameterInt = pszParameterInt + strlen(pszParameterLookfor) + 1 ;

		// extraire la valeur INT
		iParameter = atoi(pszParameterInt);
	}

return(iParameter);
}

USHORT	ModbusAddRequestInQueue(PMODBUS_CONTEXT_CHANNEL psContextChannel,
								PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting,
								 PDEVIOIEDLLSENDRECEIVE	psSend)
{
USHORT usErreur = DEVIO_OK ;
PDEVIOIEDLLSENDRECEIVE pLast,pSelecting;

	// ne pas prendre le sémaphore d'exclusion FIFO : il est réservé par la fonction appelante
	// UTWApplicationReponseRequest via la fonction de réception APPLICATION (UNI-TE)
	// Cette fonction est également protégé entre les émission DEVIO et les émissions suite
	// à une réception réseau (SERVER) : un sémaphore arbite ces deux cas..
	
	// se placer au début de la file
	pLast = pSelecting = *ppsQueueSelecting ;

	while(pSelecting)
	{
		// mémoriser le dernier élément;
		pLast = pSelecting;
		// passer au suivant
		pSelecting = pSelecting->pNext ;
	}

	pSelecting = (PDEVIOIEDLLSENDRECEIVE)DevIOMemAlloc(sizeof(DEVIOIEDLLSENDRECEIVE) );

	if(pSelecting)
	{
		psContextChannel->usNumberOfRequestInFifo += 1 ;

		// on mémorise la demande
		*pSelecting = *psSend ;

		DevIOScreenMsg(DEVIO_SCR_BLACK,
				"\n ModbusAddRequestInQueue %s %s %s => Nb = %u ",
				psSend->aucChannelInterface,psSend->aucChannelAddress,psSend->aucEquipmentCallAddress,
				psContextChannel->usNumberOfRequestInFifo);

		pSelecting->pNext = NULL;
		if (pLast)
			pLast->pNext = pSelecting;
		else
			*ppsQueueSelecting = pSelecting;
	}
	else
	{
		// PB mémoire
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

PDEVIOIEDLLSENDRECEIVE ModbusGetRequestInQueue(PMODBUS_CONTEXT_CHANNEL psContextChannel,
											   PUSHORT pusIndiceEquipment)
											  
{
PDEVIOIEDLLSENDRECEIVE pSelecting;
USHORT usErreur = DEVIO_OK;
USHORT usCmpEq;
	
	*pusIndiceEquipment = DEVIO_UNSIGNIFIANT_S;

	// se placer au début de la file qui est gérée en FIFO
	pSelecting =  psContextChannel->psQueueSelecting ;

	if(pSelecting && !pSelecting->bModbusSlaveReponse)
	{
		for(usCmpEq = 0 ; usCmpEq < psContextChannel->usNumberOfEquipmentsAlloc ; usCmpEq++ )
		{
			// on recherche l'équipement associé à cette demande...
			if(_stricmp(pSelecting->aucEquipmentAddress,
					psContextChannel->psEquipmentContext[usCmpEq].aucAddress) == 0 )
			{
				// c'est notre équipement
				*pusIndiceEquipment = usCmpEq ;
				break;
			}
		}

		if(*pusIndiceEquipment == DEVIO_UNSIGNIFIANT_S)
		{
			// on a une demande mais pas d'équipement...
			pSelecting = NULL ;
		}
	}

return(pSelecting);
}

USHORT	ModbusRemoveRequestInQueue(PMODBUS_CONTEXT_CHANNEL psContextChannel,
								   PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting,
								   PDEVIOIEDLLSENDRECEIVE	psSend)
{
USHORT usErreur = DEVIO_OK;
PDEVIOIEDLLSENDRECEIVE pPrevious,pSelecting;

	//UTWFreeFifo(ppsQueueSelecting,FALSE);

	usErreur = DEVIO_NO_OK ;

	// se placer au début de la file
	pPrevious = pSelecting = *ppsQueueSelecting ;

	while(pSelecting)
	{
		if(pSelecting == psSend)		
		{
			psContextChannel->usNumberOfRequestInFifo -= 1 ;

			DevIOScreenMsg(DEVIO_SCR_BLACK,
					"\n ModbusRemoveRequestInQueue %s %s %s => Nb = %u ",
					psSend->aucChannelInterface,psSend->aucChannelAddress,psSend->aucEquipmentCallAddress,
					psContextChannel->usNumberOfRequestInFifo);

			// c'est notre demande
			if(pSelecting == *ppsQueueSelecting)
			{
				// c'est le premier élément de la file
				// on rechaine
				*ppsQueueSelecting = pSelecting->pNext ;
			}
			else
			{
				// on rechaine  le suivant avec le précédent
				pPrevious->pNext = pSelecting->pNext ;  
			}

			// on libère
			DevIOMemFree((PBYTE)pSelecting);

			usErreur = DEVIO_OK;
			break;
		}
		else
		{	
			// on mémorise le précédent
			pPrevious = pSelecting ;
			// suivant
			pSelecting = pSelecting->pNext;
		}
	}

return(usErreur);
}

VOID ModbusPushChannelEvent(PMODBUS_CHANNEL_EVENT pChannelEvent)
{
PMODBUS_CHANNEL_EVENT pLast, pPrevious;

	DevIOMutexRequest(sChannelEventFifo.hMutex, DEVIO_WAIT_MUTEX);

	// se placer à la fin de la file
	pPrevious = pLast = sChannelEventFifo.pFirst;
	while (pLast)
	{
		pPrevious = pLast;
		pLast = pLast->pNext ;
	}

	// Empiler l'évenement
	if (pPrevious)
	{
		// à la fin de la liste
		pPrevious->pNext = pChannelEvent;
	}
	else
	{
		// premier élément de la file
		sChannelEventFifo.pFirst = pChannelEvent;
	}

	DevIOMutexRelease(sChannelEventFifo.hMutex);

	// Signaler l'évenement
	DevIOSemaphoreSignal(sChannelEventFifo.hSemaphore);
}

PMODBUS_CHANNEL_EVENT ModbusPullChannelEvent()
{
PMODBUS_CHANNEL_EVENT pChannelEvent;

	// Attendre qu'un evenement soit signalé
	DevIOSemaphoreWait(sChannelEventFifo.hSemaphore, DEVIO_SEMAPHORE_INFINITE);

	DevIOMutexRequest(sChannelEventFifo.hMutex, DEVIO_WAIT_MUTEX);

	// se placer au début de la file
	pChannelEvent = sChannelEventFifo.pFirst;

	// Dépiler l'évenement
	if (sChannelEventFifo.pFirst)
	{
		sChannelEventFifo.pFirst = sChannelEventFifo.pFirst->pNext;
	}

	DevIOMutexRelease(sChannelEventFifo.hMutex);

	return pChannelEvent;
}

VOID ModbusPushChannelEventStateMachine(
	PMODBUS_CONTEXT_CHANNEL psContextChannel,
	enum MODBUS_RTU_MASTER_EVENT eStateMachineEvent
	)
{
	PMODBUS_CHANNEL_EVENT_STATE_MACHINE pEvent = (PMODBUS_CHANNEL_EVENT_STATE_MACHINE) DevIOMemAlloc(
		sizeof(MODBUS_CHANNEL_EVENT_STATE_MACHINE)
		);

	pEvent->header.process = ModbusProcessChannelEventStateMachine;
	pEvent->psContextChannel = psContextChannel;
	pEvent->eStateMachineEvent = eStateMachineEvent;

	ModbusPushChannelEvent( &pEvent->header );
}

USHORT ModbusCRC16(BYTE pbyPDU[], USHORT usLenPDU)
{
USHORT usCrc16;
USHORT usCmpByte ,usCmpBit;
BOOL	bRetenue;

	usCrc16 = 0xffff;

	for(usCmpByte = 0; usCmpByte < usLenPDU ;usCmpByte++)
    {
		usCrc16 ^= (pbyPDU[usCmpByte] & 0x00ff);
		
		for(usCmpBit=0;usCmpBit<8;usCmpBit++)
		{
			if(usCrc16 &0x0001)
				bRetenue = 1;
			else
				bRetenue = 0;
			
			usCrc16 = usCrc16 >> 1;
			
			if(bRetenue)
				usCrc16 ^= 0xa001;
		}
	}

return(usCrc16);
}

VOID ModbusNotifyEquipmentStatus(PSZ pszNameEquipment,
									_DEVIO_OBJECT_HANDLE hObjectHandle,
									USHORT usStatus)
{
DEVIO_SRV_STATUS sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	// identité de l'objet pour le serveur
	sSrvStatus.sObjectId.hObjectHandle	= hObjectHandle;
	sSrvStatus.sObjectId.usObjectType	= DEVIO_EQUIPMENT ;

	sSrvStatus.bHeritage = FALSE ;

	strcpy(sSrvStatus.sObjectId.aucName,pszNameEquipment);
	
	sSrvStatus.sStatus.usEquipment = usStatus ;

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_STATUS,&sSrvStatus);
	// et faire suivre au serveur
	DevIOReqSend(aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);
}


USHORT ModbusPDUDump(PBYTE abyPdu, USHORT usLenPDU)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;

	for(usCmp = 0 ; usCmp < usLenPDU	; usCmp++)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"%02x ",abyPdu[usCmp]);
	}
	
return(usErreur);
}

