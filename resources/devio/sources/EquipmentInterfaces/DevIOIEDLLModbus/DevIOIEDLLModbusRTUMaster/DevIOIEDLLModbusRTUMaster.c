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
/** FILE NAME: DEVIOIEDLLModbusRTUmaster.c			V1.0					 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches Liaison / réseau MODBUS Maître)						 **/
/**																			 **/
/**		Serveur DevIO														 **/
/**		-------------------------------										 **/		
/**		IE DevIO : DevIOIEMODBUS.exe ou autre (DevIOIExxxxxx...)			 **/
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

#include "DevIOCreateThread.h"
#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "DevioIEModbusAddress.h"	// include propre aux interfaces DLL Modbus

#include "DevioIEDLLModbus.h"		// include propre au protocole MODBUS toute liaison confondue
#include "DevioIEDLLModbusInternal.h"		// include propre au protocole MODBUS toute liaison confondue

//************************ Données globales
//
ULONG ulWaitTimeAfterEchange = 0L;
ULONG ulWaitTimeBetweenSlaveAndMaster;

UCHAR aucServerName[DEVIO_LEN_OBJECT_LONG_NAME+1];		// nom du serveur DevIO
UCHAR aucInternalName[DEVIO_LEN_OBJECT_LONG_NAME+1];	// nom de l'interface d'échange (au sens de la configuration DevIO Studio)

DEVIO_SRV_INIT_INTERFACE_EQ sIEInitialisation;

DEVIO_STATEMACHINE_HANDLE sEqStateMachine ; // automate associé à la communication courrante avec un
											// équipement 

MODBUS_CHANNEL_EVENT_FIFO sChannelEventFifo;

// context de paramétrage des esclaves par canal (attention deux esclaves peuvent avoir
// la même adresse sur deux canaux différents 
// ce context est mis à jour en fonction des connexions et déconnexion issus de DevI/O
MODBUS_CONTEXT_CHANNEL	sChannelContext[MODBUS_RTU_MAX_CHANNEL];
DEVIO_MUTEX				hChannelContextMutex;

USHORT usNumberOfCycleOnComError = 10 ; // FUTUR.. pour réguler les cycles de scrutation des équipements en erreur

CALLBACKDEVIOIERECEIVE pModbusRTUApplicationReceive; // callback de réception de la couche supérieure

USHORT ModbusRTUApplicationAcknowledge(PDEVIOIEDLLSENDRECEIVE psRequestSend)
{
USHORT usErreur;

	// appeler la call back de la couche supérieure
	usErreur = pModbusRTUApplicationReceive(psRequestSend);

return(usErreur);
}

//*****************************************************************************************
//
// Fonctions appelées sur initiatice de l'interface d'échange ModbusRTU
//
//
//*****************************************************************************************

// Fonction d'initialisation de l'interface ModbusRTU

DEVIO_MODBUS_DLL USHORT DevIOIEDLLInitialisation(PDEVIOIEDLLINIT psRequest)
{
USHORT usErreur =DEVIO_OK;
DWORD  dwThreadID;	// ID du thread .
HANDLE hThread;

	// on mémorise le mnémonique de l'interface d'échange 
	strcpy(aucInternalName,psRequest->aucInternalName);
	// on mémorise le nom du Serveur DevIO pour pourvoir lui transmettre des 
	// changement de status propre à la communication liaison-réseau.
	strcpy(aucServerName,psRequest->aucServerName);

	// mémoriser les arguments de l'IE
	sIEInitialisation = *(psRequest->psInitialisation);

	// 
	ulWaitTimeAfterEchange = ModbusExtractParameterInt(
		sIEInitialisation.sEquipmentInterface.aucArguments,
		PARAMETER_WAIT, 0);

	ulWaitTimeBetweenSlaveAndMaster = ModbusExtractParameterInt(
		sIEInitialisation.sEquipmentInterface.aucArguments,
		PARAMETER_WAIT_SLAVE, DEFAULT_PARAMETER_WAIT_SLAVE);

	// Fonctionnement ou non en VRAI maître-esclave :
	bModbusProcessUnsollicitedData = psRequest->bModbusProcessUnsollicitedData ;


	// mémoriser la call back de réception de la couche UNI-TE
	pModbusRTUApplicationReceive = psRequest->CallBackReceive ;

	// Créer le mutex de connexion des canaux
	DevIOMutexCreate(_SEM_MODBUS_MASTER "CNX", FALSE, &hChannelContextMutex);

	// Créer le mutex et le sémaphore de la fifo des événements
	DevIOMutexCreate(_SEM_MODBUS_MASTER "EVENT", FALSE, &sChannelEventFifo.hMutex);
	DevIOSemaphoreCreate(&sChannelEventFifo.hSemaphore);

	// démarrer le THREAD de traitement des événements
	hThread = DevIOCreateThread(NULL,
							0, 
							ModbusHandlerEventStateMachine,
							NULL,	// paramètres du thread
							0,	
							&dwThreadID);
	CloseHandle(hThread);

	if(!hThread)
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

	if(!(psRequest->IeTransmitReceive))
	{
		// démarrer le THREAD d'écoute des réceptions canaux 	
		hThread = DevIOCreateThread(NULL,
								0, 
								ModbusHandlerEventChannel,
								NULL,	// paramètres du thread
								0,	
								&dwThreadID);
		CloseHandle(hThread);


		if(!hThread && usErreur == DEVIO_OK)
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}

return(usErreur);
}

USHORT ModbusRTUStartEquipementOnChannel(BYTE byModbusAddress, PDEVIO_SRV_IOCTRL_EQUIPMENT psRequest, ULONG ulSocket)
{
USHORT usErreur = DEVIO_OK ;
USHORT usIndexChannel,usIndexEq;
USHORT usIndiceLibre  = MODBUS_RTU_MAX_CHANNEL;
//DWORD  dwDevIOThreadID;	// ID du thread .
USHORT  usCmp;

	// un seul équipement par requête de connexion IOCTL 
	usCmp = 0 ;

	// un équipement connecté sur un canal : on le mémorise
	// le serveur DEVIO règle les problème d'affectation des équipements sur les interfaces et canaux,
	// en fonction des adresses d'appel (N° de Tél, @IP...) et nature des canaux...
	//	=> si on reçoit une connexion, c'est que cet équipement, au sens de son adresse complète 
	//	(IC + IE), n'est pas déjà connecté au sens du protocole...

	memset(&psRequest->sEquipment[usCmp].sStatus,0,sizeof(psRequest->sEquipment[usCmp].sStatus) ) ;

	// l'adresse MODBUS est valide
	// il faut retrouver le canal dans la structure de contexte
	usErreur = ModbusRTUGetIndexChannelByAddress(
									psRequest->sHeader.aucChannelInterface,
									psRequest->sHeader.aucChannelAddress,
									psRequest->sEquipment[usCmp].aucEquipmentCallAddress,
									&usIndexChannel);

	if(usErreur == DEVIO_OK)
	{
		usErreur = ModbusRTUGetIndexEqByAddress(usIndexChannel,
												psRequest->sEquipment[usCmp].aucEquipmentCallAddress,
												psRequest->sEquipment[usCmp].aucAddress,
												&usIndexEq);

		// un équipement en plus sur le canal
		sChannelContext[usIndexChannel].usNumberOfEquipments += 1 ;

		// l'esclave est enregistré sur ce canal 
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n MODBUS use equipemnt index %u for <%s><%s> on <%s><%s> (NbEq = %u)", 
											usIndexEq,
											psRequest->sEquipment[usCmp].aucEquipmentCallAddress,
											psRequest->sEquipment[usCmp].aucAddress,
											sChannelContext[usIndexChannel].aucChannelInterface,
											sChannelContext[usIndexChannel].aucChannelAddress,
											sChannelContext[usIndexChannel].usNumberOfEquipments) ;			

		
		// on mémorise l'adresse complète de l'équipement (appel IC et protocole IE)
		strcpy(	sChannelContext[usIndexChannel].psEquipmentContext[usIndexEq].aucAddress,
				psRequest->sEquipment[usCmp].aucAddress );
		strcpy(	sChannelContext[usIndexChannel].psEquipmentContext[usIndexEq].aucCallAddress,
				psRequest->sEquipment[usCmp].aucEquipmentCallAddress);

		// on mémorise ces paramêtres de fonctionnement.
		sChannelContext[usIndexChannel].psEquipmentContext[usIndexEq].usMaxRetry = 
						psRequest->sEquipment[usCmp].usMaxRetry;
		
		// mémoriser le HANDLE pour les émissions de status lié à la com équipement.
		sChannelContext[usIndexChannel].psEquipmentContext[usIndexEq].hObjectHandle =
						psRequest->sEquipment[usCmp].hHandle ;

		// nom de l'équipement pour DEBUG et émission des status de com
		strcpy(sChannelContext[usIndexChannel].psEquipmentContext[usIndexEq].aucName, 
											"");
		// Timeout de réponse.
		if(psRequest->sEquipment[usCmp].ulTimeOut)
		{
			sChannelContext[usIndexChannel].psEquipmentContext[usIndexEq].ulTimeout = 
											psRequest->sEquipment[usCmp].ulTimeOut;
		}
		else
		{
			sChannelContext[usIndexChannel].psEquipmentContext[usIndexEq].ulTimeout = 
											MODBUS_DEFAULT_TIME_OUT ;
		}

		sChannelContext[usIndexChannel].ulControlFlag = ulSocket;

		/*
		// gestion des cycles d'attente sur perte de l'équipement pour ne pas pénaliser le réseau
		// pour le futur
		sChannelContext[usIndexChannel].psEquipmentContext[usIndexEq].usNumberOfCycle =
			ModbusExtractParameterInt(psRequest->sEquipment[usCmp].aucParameters,
						PARAMETER_CYCLE,DEFAULT_PARAMETER_CYCLE);
		*/

		// initialisation du décompte des tours de dialogue passés en cas d'erreur...
		sChannelContext[usIndexChannel].psEquipmentContext[usIndexEq].usWaitCycle = 0 ;
		sChannelContext[usIndexChannel].psEquipmentContext[usIndexEq].bCnx = TRUE;

		// Indiquer que le canal est connecté
		DevIOMutexRequest(sChannelContext[usIndexChannel].hSemSynchroFifo, DEVIO_WAIT_MUTEX);
		sChannelContext[usIndexChannel].bCnx = TRUE;
		DevIOMutexRelease(sChannelContext[usIndexChannel].hSemSynchroFifo);
	}
	
	// mettre à jour le status
	psRequest->sEquipment[usCmp].sStatus.iFreeCodification = (INT)usErreur;

	if(!usErreur)
	{
		psRequest->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION ;
	}
	else
	{
		psRequest->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION ;
	}

return(usErreur);
}


USHORT ModbusRTUStopEquipementOnChannel(BYTE byModbusAddress,PDEVIO_SRV_IOCTRL_EQUIPMENT psRequest)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmpCanal,usIndexEq;
USHORT usCmpEq;

	// un seul équipement dans le requête IO de connexion
	usCmpEq = 0;

	memset(&psRequest->sEquipment[usCmpEq].sStatus,0,sizeof(psRequest->sEquipment[usCmpEq].sStatus) ) ;

	// un équipement est déconnecté au sens de l'application.. On l'extrait de la communication sur
	// le canal.

	// déconnexion logique de l'équipement, niveau protocole
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n MODBUS <%s> Disconnexion ",psRequest->sEquipment[usCmpEq].aucAddress) ;			

	// il faut retrouver le canal dans la structure de contexte
	for(usCmpCanal = 0 ; usCmpCanal < MODBUS_RTU_MAX_CHANNEL ; usCmpCanal++)
	{
		if((_stricmp(sChannelContext[usCmpCanal].aucChannelInterface,
				   psRequest->sHeader.aucChannelInterface) == 0 ) &&
			(_stricmp(sChannelContext[usCmpCanal].aucChannelAddress,
				   psRequest->sHeader.aucChannelAddress) == 0 ))
		{
			usErreur = ModbusRTUGetIndexEqByAddress(usCmpCanal,
							psRequest->sEquipment[usCmpEq].aucEquipmentCallAddress,
							psRequest->sEquipment[usCmpEq].aucAddress,&usIndexEq);

			if(sChannelContext[usCmpCanal].psEquipmentContext[usIndexEq].bCnx == TRUE)
			{
				// un équipement en moins sur le canal
				sChannelContext[usCmpCanal].usNumberOfEquipments -= 1 ;

				// l'équipement n'est plus connecté applicativement
				sChannelContext[usCmpCanal].psEquipmentContext[usIndexEq].bCnx = FALSE ;

				if ( sChannelContext[usCmpCanal].usNumberOfEquipments == 0 )
				{
					// S'il n'y a plus d'équipement connecté sur le canal,
					// on reprend la politique Maître-esclave par défaut
					sChannelContext[usCmpCanal].bModbusProcessUnsollicitedData = bModbusProcessUnsollicitedData;
				}
			}
			break;
		}
	}

	if(usCmpCanal == MODBUS_RTU_MAX_CHANNEL)
	{
		usErreur = DEVIO_NOT_FOUND ;
	}

	// mettre à jour le status
	psRequest->sEquipment[usCmpEq].sStatus.iFreeCodification = (INT)usErreur;

	psRequest->sEquipment[usCmpEq].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION ;

return(usErreur);
}

// Connexion / déconnexion d'un esclave. Les esclaves peuvent être sur RS485 ou sur Modem !
// les équipements sont donc "connectables"
// Attention, DevIO supporte les voies redondées. Un même esclave peut donc être vu 
// au travers de canaux différents. Néanmoins, deux esclaves de même adresse ModbusRTU ne peuvent
// être gérés par une même interface (unicité de l'adresse IE-EQ).
//
DEVIO_MODBUS_DLL USHORT DevIOIEDLLEquipmentConnectionDeconnexion(USHORT usAction,
												PDEVIOIEDLLCNX psRequest)
{
USHORT usErreur  =DEVIO_OK;

	// un equipement vient d'être connecté  ou déconnecté au niveau d'u canal (ou et
	// en connexion physique "implicite" de par sa configuration dans DevIo Studio.
	
	switch(usAction)
	{
	case DEVIO_CNX:
		// on mémorise dans le contexte du canal cet équipement pour qu'il soit soumis au "polling"
		usErreur = ModbusRTUStartEquipementOnChannel(psRequest->byModbusAddress, psRequest->psEqCnx, psRequest->ulSocket);
		break;

	case DEVIO_DISCNX:
		// on démémorise dans le contexte du canal cet équipement pour qu'il ne soit plus 
		// soumis au "polling"
		usErreur = ModbusRTUStopEquipementOnChannel(psRequest->byModbusAddress,psRequest->psEqCnx);
		break;
	
	default :
		usErreur = DEVIO_BAD_PARAMETERS;
		break;
	}

return(usErreur);
}
//notification de la reception
DEVIO_MODBUS_DLL VOID DevIOIEDLLReceive(USHORT usRid,PSZ pszSource,USHORT usLength,PDEVIO_SRV_RECEIVE psRequest)
{
	PMODBUS_CHANNEL_EVENT_RECEIVE_DATA pEvent;
	BOOL   bFreeEvent;

	// on alloue la taille
	pEvent = (PMODBUS_CHANNEL_EVENT_RECEIVE_DATA) DevIOMemAlloc(
				sizeof(MODBUS_CHANNEL_EVENT_RECEIVE_DATA) + usLength);
	if(pEvent)
	{
		bFreeEvent = TRUE;
		pEvent->header.process = ModbusProcessChannelEventReceiveData;
		memcpy(pEvent->pszSource,pszSource,DEVIO_NAME_LAYER+1);
		memcpy(pEvent->pData,psRequest,usLength);
		
		switch(usRid)
		{
			case DEVIO_RID_EVENT_CHANNEL :
				//  réception
				ModbusPushChannelEvent( &pEvent->header );
				bFreeEvent = FALSE;
				break;
			default:
				break;
		}
		if ( bFreeEvent ) DevIOMemFree( (PCHAR) pEvent );
	}

}

DEVIO_MODBUS_DLL USHORT DevIOIEDLLSend(PDEVIOIEDLLSENDRECEIVE psSend)
{
USHORT usErreur  =DEVIO_OK;
USHORT usIndexChannel, usIndiceEq;

	// on recoit une demande de "selecting". On mémorise la demande dans la file des selecting
	// en attente pour l'équipement.
	// il faut retrouver le canal dans la structure de contexte
	usErreur = ModbusRTUGetIndexChannelByAddress(
		psSend->aucChannelInterface,
		psSend->aucChannelAddress,
		psSend->aucEquipmentCallAddress,
		&usIndexChannel);

	if(usErreur == DEVIO_OK)
	{
		// on a le canal
		usErreur = ModbusRTUGetIndexEqByAddress(
			usIndexChannel,
			psSend->aucEquipmentCallAddress,
			psSend->aucEquipmentAddress,
			&usIndiceEq);

		// l'équipement est-il connecté (donc en polling régulier)
		if(	psSend->bModbusSlaveReponse ||
			sChannelContext[usIndexChannel].psEquipmentContext[usIndiceEq].bCnx )
		{
			// s'il sa'git d'une réponse issue de UNI-TE suite à la réception d'une trame
			// (fonction SERVER UNI-TE), cette émission est faite sous couverture du
			// thread de réception et l'accès à la file est retenu : il ne faut pas
			// prendre le sémaphore d'accès

			// C'est une question de DEVIO : il faut protéger l'acès à la pile car durant ce 
			// temps, le THREAD de reception et les TIMER peuvent peut être
			// manipuler cette dernière.
			usErreur = DevIOMutexRequest(sChannelContext[usIndexChannel].hSemSynchroFifo,
											DEVIO_WAIT_MUTEX);
			if(!usErreur)
			{
				if ( psSend->bModbusSlaveReponse || sChannelContext[usIndexChannel].bCnx )
				{
					// on empile en FIFO la demande
					ModbusAddRequestInQueue(&sChannelContext[usIndexChannel],
											&sChannelContext[usIndexChannel].psQueueSelecting,
											psSend);

					DevIOMutexRelease(sChannelContext[usIndexChannel].hSemSynchroFifo);

					// on déclenche... dans le cas où on est au NEUTRE
					ModbusPushChannelEventStateMachine( &sChannelContext[usIndexChannel], EVTRTUM_REQUEST );
				}
				else
				{
					DevIOMutexRelease(sChannelContext[usIndexChannel].hSemSynchroFifo);

					DevIOScreenMsg(DEVIO_SCR_RED,"\nMaster / Send : channel %s disconnected !; ",
													psSend->aucChannelAddress);

					usErreur = DEVIO_EQUIPMENT_DISCONNECTION ;
				}
			}
	
		}
		else
		{
			// équipement déconnecté au niveau protocole
			DevIOScreenMsg(DEVIO_SCR_RED,"\nMaster / Send : equipement %u disconnected !; ",
											psSend->byModbusAddress);

			usErreur = DEVIO_EQUIPMENT_DISCONNECTION ;
		}
	}
	else
	{
		// canal inconnu
		DevIOScreenMsg(DEVIO_SCR_RED,"\nMaster / Send : unknowed channel for equipment %u ; ",
											psSend->byModbusAddress);
	}

return(usErreur);
}

DEVIO_MODBUS_DLL USHORT DevIOIEDLLIoCtrl(PDEVIOIEDLLIOCTRL psRequest)
{
USHORT usErreur  =DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_RED,": IOCTRL Not supported !! " );

return(usErreur);
}


DEVIO_MODBUS_DLL USHORT DevIOIEDLLUpdateEquipmentAddress(PSZ szChannelInterface,
														 PSZ szChannelAddress,
														 PSZ szEquipmentCallAddress,
														 PSZ szCurrentEquipmentAddress,
														 PSZ szNewEquipmentAddress)
{
USHORT usErreur  =DEVIO_OK;
USHORT usIndexChannel, usIndiceEq;

	// il faut retrouver le canal dans la structure de contexte
	usErreur = ModbusRTUGetIndexChannelByAddress(
		szChannelInterface,
		szChannelAddress,
		szEquipmentCallAddress,
		&usIndexChannel);

	if(usErreur == DEVIO_OK)
	{
		// on a le canal

		// Recherche de l'équipement avec son adresse actuelle
		usErreur = DEVIO_NOT_FOUND ;
		for(usIndiceEq = 0 ; usIndiceEq < sChannelContext[usIndexChannel].usNumberOfEquipmentsAlloc ; usIndiceEq++)
		{
			if((_stricmp(szCurrentEquipmentAddress,
					sChannelContext[usIndexChannel].psEquipmentContext[usIndiceEq].aucAddress) == 0 ) &&
				(_stricmp(szEquipmentCallAddress,
					sChannelContext[usIndexChannel].psEquipmentContext[usIndiceEq].aucCallAddress) == 0 ))
			{
				// c'est notre équipement

				// Mise à jour de l'adresse équipement
				strcpy(sChannelContext[usIndexChannel].psEquipmentContext[usIndiceEq].aucAddress,
					   szNewEquipmentAddress);

				usErreur = DEVIO_OK ;
			}
		}

		if (usErreur != DEVIO_OK)
		{
			// Equipement inconnu
			DevIOScreenMsg(DEVIO_SCR_RED,"\nMaster / UpdateEquipmentAddress : unknowed equipment for @ <%s> ; ",
												szCurrentEquipmentAddress);
		}
	}
	else
	{
		// canal inconnu
		DevIOScreenMsg(DEVIO_SCR_RED,"\nMaster / UpdateEquipmentAddress : unknowed channel <%s> for @ <%s> ; ",
											szChannelInterface, szChannelAddress);
	}

return(usErreur);
}





