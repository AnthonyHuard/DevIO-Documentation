/******************************************************************************/
//
// NOM DU FICHIER: DBSet
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions dde mise àjour des valeurs dans la base de données
// mémoire : valeurs états, statuts..
//	
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			18/01/2002
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	    
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>
#include <sys\timeb.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"
#include "DevIOOPCServer.h"
#include "DevIODDEServer.h"

#include "DevioArchives.h"

_DEVIO_EQUATIONLINK  sDevIOEquationLink; // tables des liens entre entités pour les équations

typedef struct _sMappingChannelEquipment
{
	USHORT	usStatus;
	CHAR	achName[DEVIO_LEN_OBJECT_NAME + 1];
} S_MAPPING_CHANNEL_EQUIPMENT, *PS_MAPPING_CHANNEL_EQUIPMENT;

extern _PDEVIO_ALGO		G_psDevioAlgo;
extern USHORT			G_usNbAlgo;

extern	USHORT DevIOEquipmentAutoConnection(USHORT usAutoCnx,_PDEVIO_EQUIPMENT psEquipment);
extern VOID DevIOProcessTriggerRead(_PDEVIO_PASSPORT psPassport);
extern VOID DevIOProcessTriggerConnection(_PDEVIO_PASSPORT psPassport);
extern BOOL DevIOIOCTRLEnded( UCHAR auchEquipmentName[], USHORT usStatus );

extern VOID DevIOReInitEquipmentCallConnectTask(DEVIO_OBJECT_NUMBER usEquipmentNumber, USHORT usStatus);

extern USHORT DevIOReleaseEquipmentCallConnectTask(DEVIO_OBJECT_NUMBER usEquipmentNumber);

extern USHORT DevIOCnxLogMsg( USHORT usEntity, PSZ pszEquipment, PSZ pszFormat, ... );

extern USHORT DevIOServerEventControl(UCHAR aucName[],USHORT usStatus);

extern HANDLE G_hMutexConnectionTask;

extern VOID DevIODbSetEqChannelStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumEq,USHORT usStatut);

USHORT DevIOWriteCtrlStatusToArchives( PSZ pszEqName, USHORT usStatus, _DEVIO_TIME sTime );

ULONG nbDataUpdated = 0;
VOID DevioSetDataUpdated(VOID)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
_DEVIO_PASSPORT sPassport;

	sValue.l = InterlockedExchange(&nbDataUpdated, 0);
	// datation
	DevIOGetTime(&sTime);

	DevIOFindGroupServerOPC(DEVIO_DATA_UPDATED,DEVIO_NO_HANDLE,DEVIO_DATA_LONG,
								aucGroupOPC,aucNameChange);

	// on transmet le reflet via OPC
	// Handle de la réponse
	sPassport.sId.usObjectType = DEVIO_SERVER;
	sPassport.sId.hObjectHandle = DEVIO_OPC_DATA_UPDATED_HANDLE;
	// valeur de l'information réponse

	usErreur = DevIOSetDataServerOPC(DEVIO_DATA_UPDATED,
							&sPassport,// il ne sera pas utilisé !!
							DEVIO_DATA_LONG,
							sValue ,
							DEVIO_OK,
							sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
}

/*********************************************************************/
//
//   FONCTION: DevIOUnsignifiant	
//
//   COMMENTAIRES: 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

VOID DevIOUnsignifiant(_PDEVIO_STATUS psStatut, _PDEVIO_STATE pusObjectState,
						_PDEVIO_TIME psTime)
{
	if(psStatut)
	{
		psStatut->usBoard = DEVIO_UNSIGNIFIANT_S ;
		psStatut->usChannel = DEVIO_UNSIGNIFIANT_S ;
		psStatut->usChannelInterface = DEVIO_UNSIGNIFIANT_S ;
		psStatut->usEquipment = DEVIO_UNSIGNIFIANT_S ;
		psStatut->usEquipmentInterface = DEVIO_UNSIGNIFIANT_S ;
		psStatut->iFreeCodification = 0 ;
	}

	if(pusObjectState)
	{
		// par défaut, pas de valeur =>
		*pusObjectState = DEVIO_UNSIGNIFIANT_S ;
	}

	if(psTime)
	{
		// heure courante
		time_t ullTime = psTime->ulTimeT;
		psTime->ulTimeT = time(&ullTime) ;
		psTime->usMs	= 0 ;
	}
}


VOID DevIOSetStatusInternalEquipment(USHORT usStatus,
									 _PDEVIO_STATUS psStatus ,
									 _PDEVIO_STATE pusObjectState,
									 _PDEVIO_TIME psTime)
{
	if(psStatus)
	{
		psStatus->usBoard = DEVIO_OK ;
		psStatus->usChannel = DEVIO_NO_DATA ;
		psStatus->usChannelInterface = DEVIO_NO_DATA ;
		psStatus->usEquipment = usStatus ;
		psStatus->usEquipmentInterface = DEVIO_NO_DATA ;
	}

	if(pusObjectState)
	{
		// par défaut, pas de valeur =>
		*pusObjectState = usStatus ;
	}

	if(psTime)
	{
		// heure courante
		DevIOGetTime(psTime);
	}
}



VOID DevIOIdUnsignifiant(_PDEVIO_ID psDevIOId)
{
	if(psDevIOId)
	{
		strcpy(psDevIOId->aucName,"?????");
		psDevIOId->usObjectType = DEVIO_UNSIGNIFIANT_S;
		psDevIOId->ulObjectNumber = DEVIO_UNSIGNIFIANT;
		psDevIOId->hObjectHandle = DEVIO_NO_HANDLE;
	}
}


VOID DevIOEventAndClientsOpc(_PDEVIO_PASSPORT psPassport,
							_DEVIO_VALUE sPhysicalValue,_PDEVIO_DAY_TIME_VALUE psDayTime,
							_DEVIO_STATE usState,_DEVIO_TIME sTime,
							DOUBLE dValeur )
{

/* Ne rien faire pour l'instant sans mesurer l'impact dans les SCADA..

	if(psPassport->sMem.psHeader->ulClients & DEVIO_OPC)
	{
		// mettre à jour la donnée dans le server OPC
		DevIOSetDataServerOPC(psPassport->sId.aucName,psPassport,
								psPassport->sId.usObjectType,
								sPhysicalValue,
								usState,sTime);
	}
*/
}

//
// traitement des evénements et clients
//

USHORT DevIOEventAndClients(_PDEVIO_PASSPORT psPassport,
							_DEVIO_VALUE sPhysicalValue,_PDEVIO_DAY_TIME_VALUE psDayTime,
							_DEVIO_STATE usState,_DEVIO_TIME sTime,
							DOUBLE dValeur, USHORT usTypeRecord, BOOL bHistory )
{
USHORT				usCmp ;
_PDEVIO_EVENT		psReqEvent;
ULONG				ulTailleReqEvent;
USHORT				usErreur = DEVIO_OK;
_PDEVIO_CALL_BACK	psFctCallBack ;
ULONG				ulInd;
BOOL				bValue;

	InterlockedIncrement(&nbDataUpdated);
	
	if(psPassport->sMem.psHeader->ulClients & DEVIO_OPC)
	{
		// mettre à jour la donnée dans le server OPC
		DevIOSetDataServerOPC(psPassport->sId.aucName,psPassport,
								psPassport->sId.usObjectType,
								sPhysicalValue,
								usState,sTime, usTypeRecord, bHistory);
	}

	// la DB vient d'être mise à jour. Il y a changement de valeur ou d'état
	if(psPassport->sMem.psHeader->ulClients & DEVIO_DDE)		
	{
		// la donnée est utilisable sous DDE
		DevIOSetDataServerDDE(psPassport->sId.aucName,psPassport,
								psPassport->sId.usObjectType,
								sPhysicalValue,
//								adTotalisateur,
								usState,sTime);
	}

//JR ajout de l'ecriture dans l'agent snmp si le poste est 
	if(psPassport->sMem.psHeader->ulClients & DEVIO_SNMP)
	{
		// mettre à jour la donnée dans le server OPC
		DevIOSetDataServerSNMP(psPassport->sId.aucName,
									psPassport,
									psPassport->sId.usObjectType,
									sPhysicalValue,
//									DOUBLE adTotalisateur[],
									usState,
									sTime);
	}


	if(psPassport->sMem.psHeader->ulClients & DEVIO_ARCHIVES_REALTIME)
	{
		// mettre à jour la donnée dans le server OPC
		DevIOSetDataToArchivesRealTime(	psPassport->sId.aucName,
										psPassport,
										psPassport->sId.usObjectType,
										sPhysicalValue,
										usState,sTime);
	}

	// ED le 23/03/2005 
	if(psPassport->sMem.psHeader->ulClients & DEVIO_TCPIP)
	{
		// mettre à jour la donnée dans le server OPC
		DevIOSetDataServerAPITcpIp(psPassport->sId.aucName,psPassport,
								psPassport->sId.usObjectType,
								sPhysicalValue,
//								adTotalisateur,
								usState,sTime);
	}


	// archivage dans CACHE Mémoire pour fichiers tabulés EXCEL
	if(!sDevIOInitialisation.bArchiveInhibe && ((psPassport->sMem.psHeader->ulClients & DEVIO_EXCEL) || sDevIOInitialisation.bForceExcel))
	{
		DevIOSetArchiveData(psPassport->sId.aucName,
							psPassport->sId.hObjectHandle,
							psPassport->sId.usObjectType,
							sPhysicalValue,
//							adTotalisateur,
							usState,sTime);

	}

	// archivage dans le fichier de suivi, en vue d'une extraction sur activation d'un groupe
	// de contexte (X secondes avant => historique de l'inforation).
	// Chaque objet dispose d'un fichier "suivi", qui mémorise tous les changements de valeur
	// sur X secondes, avec X max des X de tous les groupes contenant l'objet...
	if(psPassport->sMem.psHeader->ulClients & DEVIO_DATA_CONTEXT)	
	{
		DevIODataForContext(psPassport->sId.aucName,
							psPassport->sId.hObjectHandle,
							&usState, &sTime,&sPhysicalValue);
	}

	// déclenchement d'un trigger de groupe de contexte => touts les objets du groupes doivent 
	// être enregistrés durant X secondes avant montée du trigger (ils sont retrouvés dans les
	// fichiers de suivi) et Y secondes après montée du trigger...
	if(psPassport->sMem.psHeader->ulClients & DEVIO_TRIGGER_CONTEXT)	
	{
		switch(psPassport->sId.usObjectType)
		{
		// les trigger ne peuvent être que des valeurs 0 ou 1( bool ou logique)
		case DEVIO_DATA_BOOL:
			//ED05122005 bValue = psPassport->sMem.psData->sValue.b ;
			bValue = psPassport->sMem.psData->sPhysicalValue.b ;
			break;
		case DEVIO_DATA_LOGICAL:
			bValue = psPassport->sMem.psLogical->bValue;
			break;
		case DEVIO_DATA_ALARM:
			bValue = psPassport->sMem.psAlarm->sLogical.bValue;
			break;
		default:
			bValue = FALSE ;
		}

		// on teste la valeur du trigger 
		// (ATTENTION : un trigger doit avoir une famille dans un
		// premier temps, pour ne voir que les changaments de valeur...)
		if(bValue)
		{
			// le trigger passe à TRUE => déclenchement des groupes qui l'utilisent...
			DevIOActiveTriggerGroupContexte(psPassport->sId.hObjectHandle,sTime);
		}
	}

	
	// si EVENEMENT et la famille d'événement est Ok => EVENT, sinon EVENEMENT = FALSE 
	// DEVIO_ALWAY_EVENT
	// DEVIO_NO_EVENT   

	// si EVENEMENT => envoyer aux thread clients  qui mémorisent dans leur files internes
	// puis réveillent les EVENTS clients associé aux familles..
	if (psPassport->sMem.psHeader->usEvenFamilly != DEVIO_NO_EVENT)
	{
		switch(psPassport->sId.usObjectType)
		{
			case DEVIO_DATA_ARRAY :
			case DEVIO_DATA_STRING :
			case DEVIO_DATA_STRUCTURE :
			case DEVIO_DATA_CHRONOMETER:
			case DEVIO_DATA_COUNTER:
				// il faut prendre en compte les N données du tableau ou les octets de la
				// structure
				ulTailleReqEvent = sizeof(_DEVIO_EVENT) + sPhysicalValue.sBuffer.usLength ;
				psReqEvent = MemAlloc(ulTailleReqEvent);
				// longeur max et reélle
				psReqEvent->uValue.sData.sBuffer.usLength = sPhysicalValue.sBuffer.usLength ;
				psReqEvent->uValue.sData.sBuffer.usLengthMax = sPhysicalValue.sBuffer.usLengthMax ;
				psReqEvent->uValue.sData.sBuffer.usObjectType = sPhysicalValue.sBuffer.usObjectType ;
				
				if(sPhysicalValue.sBuffer.usLength)
				{
					// faire pointer les données en fin de requête
					psReqEvent->uValue.sData.sBuffer.pvData = psReqEvent + 1 ;
					// données
					memcpy(psReqEvent->uValue.sData.sBuffer.pvData,
							sPhysicalValue.sBuffer.pvData,sPhysicalValue.sBuffer.usLength);
				}
				else
				{
					// pas de données : hangement de status ?
					psReqEvent->uValue.sData.sBuffer.pvData = NULL;
				}
				
				break;
			case DEVIO_DATA_DAY_TIME :
				// horloge interne équipement
				ulTailleReqEvent = sizeof(_DEVIO_EVENT);
				psReqEvent = MemAlloc(ulTailleReqEvent);
				// donnée DAY TIME
				psReqEvent->uValue.sDayTime = *psDayTime;

				break;
			default:
				// données simple
				ulTailleReqEvent = sizeof(_DEVIO_EVENT);
				psReqEvent = MemAlloc(ulTailleReqEvent);
				// donnée simple
				if(!DevIOIsConvertedData(psPassport) )
				{
					usErreur = DevIoDouble2Value(psPassport->sId.usObjectType,
										dValeur,&(psReqEvent->uValue.sData));
				}
				else
				{
					// ED05122005 : les E/S avec formule sont vues comme des DOUBLES...
					usErreur = DevIoDouble2Value(DEVIO_DATA_DOUBLE,
											dValeur,&(psReqEvent->uValue.sData));
				}

				if(usErreur)
				{
					// valeur en erreur
					psReqEvent->usState = DEVIO_ILLEGAL ;
				}
				break;
		}

		if(psReqEvent)
		{
			usErreur = DevIOGetIdentity(NULL,psPassport->sId.hObjectHandle,&(psReqEvent->sId));
			
			if(!usErreur)
			{
				if(DevIOIsConvertedData(psPassport) )
				{
					psReqEvent->sId.usObjectType |= DEVIO_DATA_TYPE_2_DOUBLE ;
				}

				// communication or state status
				psReqEvent->usState = usState ;
				psReqEvent->sTime = sTime;
				// trier par famille
				psReqEvent->usEvenFamilly = psPassport->sMem.psHeader->usEvenFamilly ;

				// on doit signaler le changements aux clients applications 
				for(usCmp = 0 ; usCmp <sDevIOClientList.usNumber; usCmp++)
				{
					if(sDevIOClientList.sInformations[usCmp].abEventFamilly[psPassport->sMem.psHeader->usEvenFamilly])
					{
						// le client a activé l'abonnement aux changements d'états et valeurs de 
						// cette famille d'informtions
						usErreur = MbxSendL(sDevIOClientList.sInformations[usCmp].achEvent,
										DEVIO_RID_EVENT_DATA,psReqEvent,
										ulTailleReqEvent,
										// priorité haute, car demande application
										DEVIO_PRIORITY_LOW);

						if(usErreur)
							usErreur = DEVIO_NOT_FOUND ;
					}
				}
			}
		
		MemFree(psReqEvent);
		}
	}

	// si utilisée dans une formule de variable =>calculer toute les équations on garantissant
	// la chronologie des valeurs
	if(psPassport->sMem.psHeader->ulClients & DEVIO_LANGUAGE )
	{
		// Si des liens ont été définis pour les équations
		if(sDevIOEquationLink.ulNumber && sDevIOEquationLink.psEquationLink)
		{
			// RAPPEL : la table des liens est constituée de la façon suivante:
			// Soit les équations : A = B + C  et B = Z + Y
			// les liens sont :
			//		Objet Origines			Objet Destination
			//      --------------			-----------------
			//				B			|			A
			//				C			|			A
			//				Z			|			B
			//				Y			|			B

			// Pour tous les liens
			for(ulInd=0; ulInd<sDevIOEquationLink.ulNumber; ulInd++)
			{
				// Si l'entité qui vient d'être modifiée se trouve comme "origine" (opérande) du lien
				if((psPassport->sId.usObjectType == 
						sDevIOEquationLink.psEquationLink[ulInd].usOriginObjectType) &&
				   (psPassport->sId.ulObjectNumber == 
						sDevIOEquationLink.psEquationLink[ulInd].ulOriginObjectNumber))
				{
					// Calcul de l'équation
					DevIOInterpreteEquation(sDevIOEquationLink.psEquationLink[ulInd].hDestinationObjectHandle,
											sDevIOEquationLink.psEquationLink[ulInd].usDestinationObjectType,
											sDevIOEquationLink.psEquationLink[ulInd].ulDestinationObjectNumber);
				}
			}
		}
		else
		{
			// On scrute toute la base !!!

			// la donnée est utilisée dans le langage : on interprète toutes
			// les formules.
			// dans le futur : optimiser en calculant que les formules qui utilisent
			// cette données....
			DevIOInterpreteAllEquations(psPassport,usState,sTime,sPhysicalValue);
		}
	}

	// si routage de l'information, alerter le routeur..
	if((psPassport->sMem.psHeader->psOutputLink) &&
		// ED le 11/4/2006 : possibilité d'inhiber le routage d'une info, dynamiquement
		!(psPassport->sMem.psHeader->ulClients & DEVIO_LINK_OUTPUT_INHIBIT) )
	{
		// placer la donnée dans la file de routage. 
		DevIOSetOutputLink(psPassport,
							psPassport->sId.aucName,
							psPassport->sId.hObjectHandle,
							psPassport->sId.usObjectType,
							sPhysicalValue,
							usState,sTime);
	}


	if(psPassport->sMem.psHeader->ulClients & DEVIO_TRIGGER_INHIBITION)
	{
		// l'information est un trigger d'au moins une inhibition
		DevIOSetTriggerInhibition(psPassport,
							psPassport->sId.aucName,
							psPassport->sId.hObjectHandle,
							psPassport->sId.usObjectType,
							sPhysicalValue,
							usState,sTime,DEVIO_TRIGGER_INHIBITION_ON,
											DEVIO_TRIGGER_INHIBITION_OFF);
	}


	// CT 210607: declenchement des connection
	if (psPassport->sMem.psHeader->ulClients & DEVIO_TRIGGER_CONNECT)
	{
		// l'information est un trigger d'au moins une connection
		// Trigger de lecture sur valeur à 1
		if (sPhysicalValue.b)
			DevIOProcessTriggerConnection (psPassport);
	}


	if(psPassport->sMem.psHeader->ulClients & DEVIO_TRIGGER_READ)
	{
		// l'information est un trigger d'au moins une lecture (data, histo, fichier)
		// Trigger de lecture sur valeur à 1
		if(sPhysicalValue.b)
			DevIOProcessTriggerRead(psPassport);
	}

// @@ BG 28 04
	if(psPassport->sMem.psHeader->ulClients & DEVIO_TRIGGER_TASK)
	{
		// l'information est un trigger d'au moins une tâche
		DevIOSetTriggerTask(psPassport,
							psPassport->sId.aucName,
							psPassport->sId.hObjectHandle,
							psPassport->sId.usObjectType,
							sPhysicalValue,
							usState,sTime,DEVIO_TRIGGER_INHIBITION_ON,
											DEVIO_TRIGGER_INHIBITION_OFF);
	}


	// Y a-t-il une fonction Handler pour le client courant ?.
	psFctCallBack = psPassport->sMem.psHeader->psFctCallBack;

	while(psFctCallBack != NULL)
	{
		if(psFctCallBack->hDevIOClient ==  sDevIOClient.hHandle)
		{
			// c'est une call back à nous : on la déclenche
			/*
			*(psFctCallBack->pFctCallBack)(psPassport->sMem.psHeader->hHandle,
									(_DEVIO_CLIENT_OBJECT_HANDLE)NULL, // handle client
									&sReqEvent,
									psPassport->sMem.psHeader->pExtension); // pExtension
			*/
			psFctCallBack = psFctCallBack->pNext ;
		}

	}

	
return(usErreur);
}

VOID DevIODbSetBoardStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usCmp,USHORT usStatut)
{
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassport ;
_PDEVIO_BOARD psBoard;
USHORT	usErreur;
_DEVIO_FILE_ATTRIBUTS sFile;

	psBoard =	&(sDevIODb[DEVIO_BOARD].sMem.psBoard[usCmp]);

	usErreur = DevIOGetPassport(psBoard->sHeader.aucName,
						psBoard->sHeader.hHandle,&sPassport);

	if(!usErreur)
	{
		if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
		{
			if((psBoard->sHeader.usEvenFamilly == DEVIO_ALWAY_EVENT) 
				||(psBoard->sHeader.usStatus != usStatut))
			{
				// on positionne le statut
				psBoard->sHeader.usStatus 
							= usStatut ;
				// le statut
				sValue.us = usStatut ;
				// l'horodatage
				DevIOGetTime(&sTime);
				psBoard->sHeader.sTime = sTime ;
				
				// traitement des event, clients...
				DevIOEventAndClients(&sPassport,sValue,
													NULL,	// daytime structure
													usStatut,sTime,(DOUBLE)usStatut,
													HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
			}
		}
		else
		{
			// S.M. 22/06/2004
			// le statut
			sValue.us = usStatut ;
			// l'horodatage
			DevIOGetTime(&sTime);
			sFile.ulSize = 0;
			// La board est inhibée mais on sauvegarde quand meme le changement
			DevIOSaveSuspendInfo(	sPassport.sId.hObjectHandle,
									sValue, sValue, sFile, usStatut, sTime );	
		}			
	}
}


// positionne le statut de l'interface canal
VOID DevIODbSetChannelInterfaceStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usCmp,USHORT usStatut)
{
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassport ;
_PDEVIO_CHANNEL_INTERFACE psChannelInterface ;
USHORT	usErreur;
_DEVIO_FILE_ATTRIBUTS sFile;

	psChannelInterface = &(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[usCmp]);

	usErreur = DevIOGetPassport(psChannelInterface->sHeader.aucName,
						psChannelInterface->sHeader.hHandle,&sPassport);


	if(!usErreur)
	{
		if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
		{
			if((psChannelInterface->sHeader.usEvenFamilly == DEVIO_ALWAY_EVENT) 
				|| (psChannelInterface->sHeader.usStatus != usStatut) )
			{
				// on positionne le statut
				psChannelInterface->sHeader.usStatus 	= usStatut ;
				// le statut
				sValue.us = usStatut ;
				// l'horodatage
				DevIOGetTime(&sTime);
				psChannelInterface->sHeader.sTime = sTime ;
				
				// traitement des event, clients...
				DevIOEventAndClients(&sPassport,sValue,
													NULL,	// daytime structure
													usStatut,sTime,(DOUBLE)usStatut,
													HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
			}
		}
		else
		{
			// S.M. 22/06/2004
			// le statut
			sValue.us = usStatut ;
			// l'horodatage
			DevIOGetTime(&sTime);
			sFile.ulSize = 0;
			// L'interface est inhibée mais on sauvegarde quand meme le changement
			DevIOSaveSuspendInfo(	sPassport.sId.hObjectHandle,
									sValue, sValue, sFile, usStatut, sTime );	
		}			
	}
}



// Positionne le statut du port

VOID DevIODbSetChannelStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER ulNumChannel,USHORT usStatut, PSZ pszCallAddress )
{
USHORT usErreur = DEVIO_NOT_FOUND;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassport ;
_PDEVIO_CHANNEL psChannel ;
_DEVIO_FILE_ATTRIBUTS sFile;
USHORT	usLastStatut;
time_t ullTime = 0;
	if(ulNumChannel == DEVIO_UNSIGNIFIANT)
	{
		// le numéro n'est pas connu :on connait par nom => le dico
	}
	else
	{
		usErreur = DEVIO_OK;
	}

	if(!usErreur)
	{
		psChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel]);

		usErreur = DevIOGetPassport(psChannel->sHeader.aucName,
							psChannel->sHeader.hHandle,&sPassport);


		if(!usErreur)
		{
			DEVIO_OBJECT_NUMBER usCmp;
			_PDEVIO_EQUIPMENT psEquipment;

			usLastStatut = psChannel->sHeader.usStatus;

			if (usStatut != DEVIO_OK)
			{
				// ED le 12/06/2005 
				// tout les équipements attachés à ce canal sont peut-être impactés par ce changement de 
				// statut
				for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmp++)
				{
					psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp]);

					if(psEquipment->usChannelNumberInUse ==	ulNumChannel)
					{
						if(psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S)
						{
							if((psEquipment->ausChannelNumber[psEquipment->usEquipmentChannelOffset] == psEquipment->usChannelNumberInUse)&&
							   (strcmp(pszCallAddress,psEquipment->aucCallAddress[psEquipment->usEquipmentChannelOffset])==0)	)
							{
									if ( usLastStatut != DEVIO_CONNECTION || usLastStatut != DEVIO_WARNING_SESSION_TIME )
										DevIODbSetEqChannelStatut("", usCmp, usStatut);
							}
						}
						else if( usLastStatut != DEVIO_CONNECTION || usLastStatut != DEVIO_WARNING_SESSION_TIME )
							DevIODbSetEqChannelStatut("", usCmp, usStatut);
#ifndef _DEVIO_V6_
						if(usStatut == DEVIO_DISCONNECTION))
						{
							// une erreur et l'équipement est sur ce canal..on le déconnecte...
								DevIODbSetEquipementStatut("", usCmp, DEVIO_DISCONNECTION);
						}
#endif
					}
				}
			}
			if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
			{
				// on positionne le statut

				if( (psChannel->sHeader.usEvenFamilly == DEVIO_ALWAY_EVENT) 
					||(psChannel->sHeader.usStatus != usStatut) )
				{
					struct timeb tmb;
					// on positionne le statut
					psChannel->sHeader.usStatus = usStatut ;
					// le statut
					sValue.us = usStatut ;
					// l'horodatage
					ftime(&tmb);
					sTime.ulTimeT = tmb.time;
					sTime.usMs = tmb.millitm;
					psChannel->sHeader.sTime = sTime ;
					
					// traitement des event, clients...
					DevIOEventAndClients(&sPassport,sValue,
													NULL,	// daytime structure
													usStatut,sTime,(DOUBLE)usStatut,
													HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
				
				}
			}
			else
			{
				// S.M. 22/06/2004
				// le statut
				sValue.us = usStatut ;
				// l'horodatage
				DevIOGetTime(&sTime);
				sFile.ulSize = 0;
				// Le canal est inhibé mais on sauvegarde quand meme le changement
				DevIOSaveSuspendInfo(	sPassport.sId.hObjectHandle,
										sValue, sValue, sFile, usStatut, sTime );	
			}		

			if ( usLastStatut != psChannel->sHeader.usStatus )
			{
				// trace dans le journal des connexions
				if( pszCallAddress && pszCallAddress[0] != '\0' )
					DevIOCnxLogMsg( DEVIO_CHANNEL, sPassport.sId.aucName, "%s->%s\tcall address: \"%s\"", DevIOStatus2Text( usLastStatut ), DevIOStatus2Text( psChannel->sHeader.usStatus ), pszCallAddress );
				else
					DevIOCnxLogMsg( DEVIO_CHANNEL, sPassport.sId.aucName, "%s->%s", DevIOStatus2Text( usLastStatut ), DevIOStatus2Text( psChannel->sHeader.usStatus ));
			}

			DevIOLogMsg("DevIODbSetChannelStatut", "%s: %s %s", sPassport.sId.aucName, DevIOStatus2Text( psChannel->sHeader.usStatus ), usLastStatut != psChannel->sHeader.usStatus ? "Changed" : "Not changed" );
		}
	}
}


VOID DevIODbSetInterfaceEqStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usCmp,USHORT usStatut)
{
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassport ;
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
USHORT	usErreur;
_DEVIO_FILE_ATTRIBUTS sFile;

	psEquipmentInterface =
				&(sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[usCmp]);

	usErreur = DevIOGetPassport(psEquipmentInterface->sHeader.aucName,
						psEquipmentInterface->sHeader.hHandle,&sPassport);


	if(!usErreur)
	{
		if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
		{
			if((psEquipmentInterface->sHeader.usEvenFamilly == DEVIO_ALWAY_EVENT) 
				|| (psEquipmentInterface->sHeader.usStatus	!= usStatut) )
			{
				DevIOLogMsg("DevIODbSetInterfaceEqStatut", "%s: %s", sPassport.sId.aucName, DevIOStatus2Text( usStatut ) );

				// on positionne le statut
				psEquipmentInterface->sHeader.usStatus 
							= usStatut ;
				// le statut
				sValue.us = usStatut ;
				// l'horodatage
				DevIOGetTime(&sTime);
				psEquipmentInterface->sHeader.sTime = sTime ;
				
				// traitement des event, clients...
				DevIOEventAndClients(&sPassport,sValue,
													NULL,	// daytime structure
													usStatut,sTime,(DOUBLE)usStatut,
													HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
			}
		}
		else
		{
			// S.M. 22/06/2004
			// le statut
			sValue.us = usStatut ;
			// l'horodatage
			DevIOGetTime(&sTime);
			sFile.ulSize = 0;
			// L'interface est inhibée mais on sauvegarde quand meme le changement
			DevIOSaveSuspendInfo(	sPassport.sId.hObjectHandle,
									sValue, sValue, sFile, usStatut, sTime );	
		}
	}
}

USHORT DevIODbSetIoState(_PDEVIO_PASSPORT	psPassport,
							_DEVIO_STATE usState,_DEVIO_TIME sTime)
{
USHORT usErreur =DEVIO_OK;
BOOL   bEvenement = FALSE ;
BOOL   bChange = FALSE ;
DOUBLE dValeur ; // pour la banalisation des valeurs (pour l'interpréteur..)

	if(DevIOStatePassportInibit(*psPassport) != DEVIO_INHIBITION)
	{
		// Si la famille d'événement est "toujours", c'est comme s'il y avait 
		// un changement
		if(psPassport->sMem.psHeader->usEvenFamilly == DEVIO_ALWAY_EVENT)
		{
			bChange = TRUE ;
		}

		// tester si l'état à évoluer : si oui mémoriser l'état EVENEMENT
		if(psPassport->sMem.psHeader->usStatus != usState )
		{
			// mise à jour de l'état / statut de la donnée.
			psPassport->sMem.psHeader->usStatus = usState ;
			// changement d'état donc on doit peut-être rafraichier des clients...
			bChange = TRUE ;
		}

		if(usState != DEVIO_NO_BD_REFRESH)
		{
			// mise à jour de l'heure/datede la donnée.
			psPassport->sMem.psHeader->sTime = sTime ;

			DevIoValue2Double(psPassport->sId.usObjectType,
								  psPassport->sMem.psData->sPhysicalValue,
								  &dValeur);

			if(bChange)
			{
				// traitement des event, clients...
				// ED05122005 DevIOEventAndClients(psPassport,sValue,
				DevIOEventAndClients(psPassport,psPassport->sMem.psData->sPhysicalValue,
									NULL,	// daytime structure
									usState,sTime,dValeur,
									HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
			}
			else
			{
				// pas de changement de valeur => mettre à jour OPC pour refléter la dernière datation
				DevIOEventAndClientsOpc(psPassport,psPassport->sMem.psData->sPhysicalValue,
									NULL,	// daytime structure
									usState,sTime,dValeur);

			}
		}
	}
	else
	{
		usErreur = DEVIO_INHIBITION;
	}
	
return(usErreur);
}



VOID DevIODbEquipmentHeritage(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumEq, USHORT usState)
{
	enum e_DEVIO_Objects	usObjectType;
	USHORT					usErreur;
	DEVIO_OBJECT_NUMBER usCptObject;
	_DEVIO_PASSPORT			sPassport;

	// On parcours la base des booléens aux chaînes de caractères
	for(usObjectType = DEVIO_DATA_BOOL; usObjectType<= DEVIO_DATA_STRING; usObjectType++)
	{
		for(usCptObject=0;usCptObject<sDevIODb[usObjectType].ulNumber;usCptObject++)
		{
			// Si handle significatif
			if(sDevIODb[usObjectType].sMem.psData[usCptObject].sHeader.aucName[0] != 0)
			{
				// L'objet doit être rattaché à l'équipement concerné
				if(sDevIODb[usObjectType].sMem.psData[usCptObject].sHeaderIO.ulEquipmentNumber == usNumEq)
				{
					// Si l'état doit changer
					if(sDevIODb[usObjectType].sMem.psData[usCptObject].sHeader.usStatus != usState)
					{
						//Prise en compte du nouvel état (sans modifier l'horodatage)

						usErreur = DevIOGetPassport(
							              sDevIODb[usObjectType].sMem.psData[usCptObject].sHeader.aucName,
										  sDevIODb[usObjectType].sMem.psData[usCptObject].sHeader.hHandle,
										  &sPassport);
						if(!usErreur)
						{
							// ED le 14/04/2006 ne pas toucher la valeur si elle n'a jamais été acquise
							// pour ne pas perdre la valeur "physique" pa rdéfaut..

							DevIODbSetIoState(&sPassport, usState,
										 sDevIODb[usObjectType].sMem.psData[usCptObject].sHeader.sTime);
						}
					}
				}
			}
		}
	}

	// On parcour la base des bloc
	for(usCptObject=0;usCptObject<sDevIODb[DEVIO_BLOC].ulNumber;usCptObject++)
	{
		// Si handle significatif
		if( sDevIODb[DEVIO_BLOC].sMem.psBloc[usCptObject].sHeader.aucName[0] != 0 )
		{
			// L'objet doit être rattaché à l'équipement concerné
			if( sDevIODb[DEVIO_BLOC].sMem.psBloc[usCptObject].sHeaderIO.ulEquipmentNumber == usNumEq )
			{
				// Si l'état doit changer
				if( sDevIODb[DEVIO_BLOC].sMem.psBloc[usCptObject].sHeader.usStatus != usState )
				{
					//Prise en compte du nouvel état (sans modifier la valeur et l'horodatage)
					usErreur = DevIOGetPassport( sDevIODb[DEVIO_BLOC].sMem.psBloc[usCptObject].sHeader.aucName,
												 sDevIODb[DEVIO_BLOC].sMem.psBloc[usCptObject].sHeader.hHandle,
									  &sPassport);
					if(!usErreur)
					{
						DevIODbSetBloc(&sPassport,
									   usState,
									    sDevIODb[DEVIO_BLOC].sMem.psBloc[usCptObject].sHeader.sTime );
					}
				}
			}
		}
	}

	// On parcour la base des historiques
	for(usCptObject=0;usCptObject<sDevIODb[DEVIO_DATA_HISTORICAL].ulNumber;usCptObject++)
	{
		// Si handle significatif
		if(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCptObject].sHeader.aucName[0] != 0)
		{
			// L'objet doit être rattaché à l'équipement concerné
			if(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCptObject].sHeaderIO.ulEquipmentNumber == usNumEq)
			{
				// Si l'état doit changer
				if(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCptObject].sHeader.usStatus != usState)
				{
					//Prise en compte du nouvel état (sans modifier la valeur et l'horodatage)

					usErreur = DevIOGetPassport(
							          sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCptObject].sHeader.aucName,
									  sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCptObject].sHeader.hHandle,
									  &sPassport);
					if(!usErreur)
					{
						DevIODbSetIoHistorical(&sPassport,
									           sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCptObject].sHistoAttributs,
									           usState,
									           sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[usCptObject].sHeader.sTime);
					}
				}
			}
		}
	}

	// On parcour la base des fichiers
	for(usCptObject=0;usCptObject<sDevIODb[DEVIO_DATA_FILE].ulNumber;usCptObject++)
	{
		// Si handle significatif
		if(sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usCptObject].sHeader.aucName[0] != 0)
		{
			// L'objet doit être rattaché à l'équipement concerné
			if(sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usCptObject].sHeaderIO.ulEquipmentNumber == usNumEq)
			{
				// Si l'état doit changer
				if(sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usCptObject].sHeader.usStatus != usState)
				{
					//Prise en compte du nouvel état (sans modifier la valeur et l'horodatage)

					usErreur = DevIOGetPassport(
							          sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usCptObject].sHeader.aucName,
									  sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usCptObject].sHeader.hHandle,
									  &sPassport);
					if(!usErreur)
					{
						DevIODbSetIoFile(&sPassport,
										 sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usCptObject].sFileAttributs,
										 usState,
										 sDevIODb[DEVIO_DATA_FILE].sMem.psFile[usCptObject].sHeader.sTime);
					}
				}
			}
		}
	}
	// On parcour la base des DateHeure
	for(usCptObject=0;usCptObject<sDevIODb[DEVIO_DATA_DAY_TIME].ulNumber;usCptObject++)
	{
		// Si handle significatif
		if(sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usCptObject].sHeader.aucName[0] != 0)
		{
			// L'objet doit être rattaché à l'équipement concerné
			if(sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usCptObject].sHeaderIO.ulEquipmentNumber == usNumEq)
			{
				// Si l'état doit changer
				if(sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usCptObject].sHeader.usStatus != usState)
				{
					//Prise en compte du nouvel état (sans modifier la valeur et l'horodatage)

					usErreur = DevIOGetPassport(
							          sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usCptObject].sHeader.aucName,
									  sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usCptObject].sHeader.hHandle,
									  &sPassport);
					if(!usErreur)
					{
						DevIODbSetIoTime( &sPassport,
										  sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usCptObject].sDayTime,
										  &usState,
										  sDevIODb[DEVIO_DATA_DAY_TIME].sMem.psDayTime[usCptObject].sHeader.sTime );
					}
				}
			}
		}
	}
}

VOID DevIODbSetEquipementStatut2(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumEq,USHORT usStatut,BOOL bNotFreeRequest)
{
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassport;
_PDEVIO_EQUIPMENT psEquipment ;
USHORT	usErreur;
_DEVIO_FILE_ATTRIBUTS sFile;
BOOL bChannel = FALSE ;
USHORT	usLastStatut;
USHORT	usIndex;
DEVIO_OBJECT_NUMBER	usChannel;
USHORT	usMaxChannel = DEVIO_MAX_CHANNEL_EQ;
S_MAPPING_CHANNEL_EQUIPMENT sMapping[DEVIO_MAX_CHANNEL_EQ];
CHAR	achLogChannel[DEVIO_MAX_CHANNEL_EQ * ( DEVIO_LEN_OBJECT_NAME + 1 + DEVIO_LEN_OBJECT_NAME ) + 1];

	memset( &sValue, 0, sizeof( _DEVIO_VALUE ));

	if (usNumEq >= sDevIODb[DEVIO_EQUIPMENT].ulNumber)
	{
		DevIOLogMsg("DevIODbSetEquipementStatut","ERROR - <%s> Invalid equipment number : %u - actual quantity : %u", auchName, usNumEq, sDevIODb[DEVIO_EQUIPMENT].ulNumber);
		return;
	}

	psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEq]);
	usErreur = DevIOGetPassport(psEquipment->sHeader.aucName,psEquipment->sHeader.hHandle,&sPassport);

	usLastStatut = psEquipment->usStateConnection;

	DevIOLogMsg("DevIODbSetEquipementStatut","Start Eq %s Status %s usStateConnection=%s",sPassport.sId.aucName,DevIOStatus2Text(usStatut),
																							DevIOStatus2Text(psEquipment->usStateConnection));

	if(!usErreur)
	{
		switch(usStatut)
		{
		// on filtre les status propres à la gestion des connections pour mémoriser
		// l'état de connexion dans lequel se trouve l'équipement..
		case DEVIO_BUSY:
		case DEVIO_PROCEEDING:
		case DEVIO_CONNECTION:
		case DEVIO_TEMPORIZE:
			psEquipment->usStateConnection = usStatut ;
			break;

		case DEVIO_EQUIPMENT_CONNECTION:
			psEquipment->usStateConnection = usStatut ;
			psEquipment->usNbCurrentServices = 0;
			break;
		case DEVIO_EQUIPMENT_DISCONNECTION:
			// ED CF 14112007 et Ed le 19052008
			// Si l'équipement s'est déconnecté physiquement avant la déconnexion (ou croisement connexion !!) protocole
			// ce qui prédomine est la déconnexion physique pour qu'à la prochaine
			// connexion, on redéclenche la connexion physique..
			if(psEquipment->usStateConnection != DEVIO_DISCONNECTION)
			{
				// la connexion suit son cours normale
				psEquipment->usStateConnection = usStatut ;
			}

			// ED le 14/12/2007: sécurité au cas ou un protocole ne répondrait pas à tous les services
			psEquipment->usNbCurrentServices = 0;
			break;

		case DEVIO_DISCONNECTION:
			if(!bNotFreeRequest)
			{
				DevIOFreeAllDiscoveryRequest( &sPassport );
				DevIOFreeAllIoctrlRequest( &sPassport );
				DevIOFreeAllPlanningRequest(&sPassport);
				DevIOFreeAllDncRequest(&sPassport);
				DevIOFreeAllControlRequest(&sPassport);
			}
			// l'équipement est déconnecté ...
			psEquipment->usStateConnection = DEVIO_DISCONNECTION ;
			psEquipment->usChannelNumberInUse = DEVIO_UNSIGNIFIANT ;
			break;
		}

		// CT 25/04/07 memo du statut dans la table de gestion des tache de connexion
		if (G_hMutexConnectionTask)
		{
			if (WaitForSingleObject (G_hMutexConnectionTask, INFINITE) != WAIT_FAILED)
			{
				// memo statut table interne
				// CF 14112007 on prend le stateConnection : psEquipment->usStateConnection remplace usStatut 
				psDevioEquipmentConnectionTask[usNumEq].usStatut = psEquipment->usStateConnection;

				if (usStatut == DEVIO_EQUIPMENT_CONNECTION)
				{
					// doit supprimer tout ce qui peut avoir rapport avec les taches
					DevIOReInitEquipmentCallConnectTask( usNumEq, usStatut );
				}
				else if ( usStatut == DEVIO_NOT_AVAILABLE && psDevioEquipmentConnectionTask[usNumEq].usAttempt > 0 )
				{
					psDevioEquipmentConnectionTask[usNumEq].usAttempt -= 1;
					DevIOLogMsg( "DevIODbSetEquipementStatut", "NOT_AVAILABLE : usAttempt -= 1 => %u",psDevioEquipmentConnectionTask[usNumEq].usAttempt );
				}
				else if ( usStatut != DEVIO_BUSY && usStatut != DEVIO_PROCEEDING && usStatut != DEVIO_CONNECTION &&
					psDevioEquipmentConnectionTask[usNumEq].usMaxRetry > 0 && psDevioEquipmentConnectionTask[usNumEq].usAttempt == psDevioEquipmentConnectionTask[usNumEq].usMaxRetry )
				{
					// doit supprimer tout ce qui peut avoir rapport avec les taches
					DevIOReInitEquipmentCallConnectTask( usNumEq, usStatut );
					DevIOLogMsg( "DevIODbSetEquipementStatut", "Task max retry reached - reinit task" );
				}
				else
				{
					// relache le flag pour redemander une connexion
					DevIOReleaseEquipmentCallConnectTask( usNumEq );
				}
				ReleaseMutex (G_hMutexConnectionTask);
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}
		}

		if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
		{
			if( (psEquipment->sHeader.usEvenFamilly == DEVIO_ALWAY_EVENT) 
				|| (psEquipment->sHeader.usStatus != usStatut)   )
			{
				// on positionne le statut
				psEquipment->sHeader.usStatus 	= usStatut ;
				// le statut
				sValue.us = usStatut ;
				// l'horodatage
				DevIOGetTime(&sTime);

				psEquipment->sHeader.sTime = sTime ;
				
				// traitement des event, clients...
				DevIOEventAndClients(&sPassport,sValue,
													NULL,	// daytime structure
													usStatut,sTime,(DOUBLE)usStatut,
													HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
			}
		}
		else
		{
			// S.M. 22/06/2004
			// le statut
			sValue.us = usStatut ;
			// l'horodatage
			DevIOGetTime(&sTime);
			sFile.ulSize = 0;
			// L'équipement est inhibé mais on sauvegarde quand meme le changement
			DevIOSaveSuspendInfo(	sPassport.sId.hObjectHandle,
									sValue, sValue, sFile, usStatut, sTime );	
		}

		memset( &sMapping, 0, DEVIO_MAX_CHANNEL_EQ * sizeof( S_MAPPING_CHANNEL_EQUIPMENT ));
		
		for( usIndex = 0; usIndex < usMaxChannel; usIndex++ )
		{
			usChannel = psEquipment->ausChannelNumber[usIndex];
			if( usChannel < sDevIODb[DEVIO_CHANNEL].ulNumber )
			{
				sMapping[usIndex].usStatus = sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usChannel].sHeader.usStatus;
				strcpy( sMapping[usIndex].achName, sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usChannel].sHeader.aucName );
			}
			else
			{
				// repositionne le nombre reel de canaux utilises par l'equipement
				usMaxChannel = usIndex;
				break;
			}
		}

		sprintf( achLogChannel, "\t%s:%s", sMapping[0].achName, DevIOStatus2Text( sMapping[0].usStatus ));

		for( usIndex = 1; usIndex < usMaxChannel; usIndex++ )
		{
			//DevIOCnxLogMsg( DEVIO_EQUIPMENT, sPassport.sId.aucName, "\t%s: %s", sMapping[usIndex].achName, DevIOStatus2Text( sMapping[usIndex].usStatus ));
			strcat( achLogChannel, "\t" );
			strncat( achLogChannel, sMapping[usIndex].achName, DEVIO_LEN_OBJECT_NAME );
			strcat( achLogChannel, ":" );
			strncat( achLogChannel, DevIOStatus2Text( sMapping[usIndex].usStatus ), DEVIO_LEN_OBJECT_NAME );
		}

		if ( usLastStatut != psEquipment->usStateConnection )
			DevIOCnxLogMsg( DEVIO_EQUIPMENT, sPassport.sId.aucName, "%s->%s%s", DevIOStatus2Text( usLastStatut ), DevIOStatus2Text( psEquipment->usStateConnection ), achLogChannel);

	}

	DevIOLogMsg("DevIODbSetEquipementStatut","Final Eq %s Status %s usStateConnection=%s",sPassport.sId.aucName,DevIOStatus2Text(usStatut),
																						DevIOStatus2Text(psEquipment->usStateConnection));
}

VOID DevIODbSetEquipementStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER ulNumEq, USHORT usStatut)
{
	DevIODbSetEquipementStatut2(auchName,ulNumEq,usStatut,FALSE);	
}

VOID DevIODbSetEqChannelStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumEq, USHORT usStatut)
{
_PDEVIO_EQUIPMENT psEquipment ;
_DEVIO_PASSPORT sPassportInfo;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
CHAR   pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
USHORT	usErreur;

	memset( &sValue, 0, sizeof( _DEVIO_VALUE ));
	DevIOGetTime(&sTime);
	sValue.us = usStatut;
	psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usNumEq]);
	
	// on indique la déconnexion..
	sprintf(pszObjectName,"%s:%s",psEquipment->sHeader.aucName,DEVIO_EQPT_CHANNEL_STATE);

	usErreur = DevIOGetPassport(pszObjectName,DEVIO_NO_HANDLE,&sPassportInfo);
	if(!usErreur)
	{
		USHORT usState = DEVIO_OK;
		DevIODbSetIo(&sPassportInfo, sValue, &usState, sTime );
	}

}

VOID DevIODbSetTaskStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumTask,USHORT usStatut)
{
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassport ;
_PDEVIO_TASK psTask ;
USHORT	usErreur;
_DEVIO_FILE_ATTRIBUTS sFile;

	psTask = &(sDevIODb[DEVIO_TASK].sMem.psTask[usNumTask]);

	usErreur = DevIOGetPassport(psTask->sHeader.aucName,
						psTask->sHeader.hHandle,&sPassport);

	if(!usErreur)
	{
		if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
		{
			if( (psTask->sHeader.usEvenFamilly == DEVIO_ALWAY_EVENT) 
				|| ((psTask->sHeader.usStatus != usStatut) 
					&& (psTask->sHeader.usEvenFamilly!=DEVIO_NO_EVENT)))
			{
				// on positionne le statut
				psTask->sHeader.usStatus 	= usStatut ;
				// le statut
				sValue.us = usStatut ;
				// l'horodatage
				DevIOGetTime(&sTime);
				psTask->sHeader.sTime = sTime ;

				// traitement des event, clients...
				DevIOEventAndClients(&sPassport,sValue,
													NULL,	// daytime structure
													usStatut,sTime,(DOUBLE)usStatut,
													HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
			}
		}
		else
		{
			// S.M. 22/06/2004
			// le statut
			sValue.us = usStatut ;
			// l'horodatage
			DevIOGetTime(&sTime);
			sFile.ulSize = 0;
			// La tache est inhibée mais on sauvegarde quand meme le changement
			DevIOSaveSuspendInfo(	sPassport.sId.hObjectHandle,
									sValue, sValue, sFile, usStatut, sTime );	
		}
	}
}

VOID DevIODbSetGroupContextStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumGroupContext,USHORT usStatut)
{
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassport ;
_PDEVIO_GROUP_CONTEXT psGroupContext ;
USHORT	usErreur;
_DEVIO_FILE_ATTRIBUTS sFile;

	psGroupContext = &(sDevIODb[DEVIO_GROUP_CONTEXT].sMem.psContext[usNumGroupContext]);

	usErreur = DevIOGetPassport(psGroupContext->sHeader.aucName,
						psGroupContext->sHeader.hHandle,&sPassport);

	if(!usErreur)
	{
		if(DevIOStatePassportInibit(sPassport) != DEVIO_INHIBITION)
		{
			if( (psGroupContext->sHeader.usEvenFamilly == DEVIO_ALWAY_EVENT) 
				|| ((psGroupContext->sHeader.usStatus != usStatut) 
					&& (psGroupContext->sHeader.usEvenFamilly!=DEVIO_NO_EVENT)))
			{
				// on positionne le statut
				psGroupContext->sHeader.usStatus 	= usStatut ;
				// le statut
				sValue.us = usStatut ;
				// l'horodatage
				DevIOGetTime(&sTime);
				psGroupContext->sHeader.sTime = sTime ;

				// traitement des event, clients...
				DevIOEventAndClients(&sPassport,sValue,
													NULL,	// daytime structure
													usStatut,sTime,(DOUBLE)usStatut,
													HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
			}
		}
		else
		{
			// S.M. 22/06/2004
			// le statut
			sValue.us = usStatut ;
			// l'horodatage
			DevIOGetTime(&sTime);
			sFile.ulSize = 0;
			// La tache est inhibée mais on sauvegarde quand meme le changement
			DevIOSaveSuspendInfo(	sPassport.sId.hObjectHandle,
									sValue, sValue, sFile, usStatut, sTime );	
		}
	}
}


FLOAT fAbsolue(FLOAT fFloat)
{
FLOAT fabs;

	if(fFloat < 0 )
	{
		fabs = fFloat * (FLOAT)(-1) ;
	}
	else
	{
		fabs = fFloat ;
	}

return(fabs);
}

DOUBLE dAbsolue(DOUBLE fDouble)
{
DOUBLE dabs;

	if(fDouble < 0 )
	{
		dabs = fDouble * -1.0 ;
	}
	else
	{
		dabs = fDouble ;
	}

return(dabs);
}

USHORT DevIODbSetBloc(_PDEVIO_PASSPORT	psPassport,
					  _DEVIO_STATE usState,_DEVIO_TIME sTime)
{
USHORT usErreur =DEVIO_OK;
BOOL   bEvenement = FALSE ;
BOOL   bChange = FALSE ;
DOUBLE dValeur ; // pour la banalisation des valeurs (pour l'interpréteur..)
_DEVIO_FILE_ATTRIBUTS sFile;
_DEVIO_VALUE sValue;

	if(DevIOStatePassportInibit(*psPassport) != DEVIO_INHIBITION)
	{
		// Si la famille d'événement est "toujours", c'est comme s'il y avait 
		// un changement
		if(psPassport->sMem.psHeader->usEvenFamilly == DEVIO_ALWAY_EVENT)
		{
			bChange = TRUE ;
		}

		// tester si l'état à évoluer : si oui mémoriser l'état EVENEMENT
		if(psPassport->sMem.psHeader->usStatus != usState )
		{
			// mise à jour de l'état / statut de la donnée.
			psPassport->sMem.psHeader->usStatus = usState ;
			// changement d'état donc on doit peut-être rafraichier des clients...
			bChange = TRUE ;
		}

		// mise à jour de l'heure/date de la donnée.
		psPassport->sMem.psHeader->sTime = sTime ;

		if(bChange)
		{
			// traitement des event, clients...
			dValeur		= (DOUBLE)usState ;
			sValue.us	= usState;
			DevIOEventAndClients(psPassport,sValue,
								 NULL,	// daytime structure
								 usState,sTime,dValeur,
								HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
		}
	}
	else
	{
		// La variable est inhibée mais on sauvegarde quand meme le changement
		usErreur = DEVIO_INHIBITION;
		sFile.ulSize = 0;
		sValue.us	= usState;
		DevIOSaveSuspendInfo(	psPassport->sId.hObjectHandle,
								sValue, sValue, sFile, usState, sTime);
	}
	
return(usErreur);
}

USHORT DevIODbSetIoHistorical(_PDEVIO_PASSPORT	psPassport,
					          _DEVIO_HISTORICAL_ATTRIBUTS sHisto,_DEVIO_STATE usState,_DEVIO_TIME sTime)
{
USHORT usErreur =DEVIO_OK;
BOOL   bEvenement = FALSE ;
_DEVIO_EVENT sReqEvent;
USHORT usCmp;
_DEVIO_VALUE			sValue;
_DEVIO_FILE_ATTRIBUTS	sFile;

	if(DevIOStatePassportInibit(*psPassport) != DEVIO_INHIBITION)
	{
		// mise à jour de l'état / statut de la donnée.
		psPassport->sMem.psHeader->usStatus = usState ;

		// mise à jour de l'heure/datede la donnée.
		psPassport->sMem.psHeader->sTime = sTime ;

		// mettre à jour la mémoire image
		psPassport->sMem.psHistorical->sHistoAttributs.usIoCtrl =  sHisto.usIoCtrl ;
		strcpy(psPassport->sMem.psHistorical->sHistoAttributs.aucDirFileEquipment,sHisto.aucDirFileEquipment) ;		
		strcpy(psPassport->sMem.psHistorical->sHistoAttributs.aucDirFileSource, sHisto.aucDirFileSource) ;

		// traitement des event, clients...
	
		// si EVENEMENT et la famille d'événement est Ok => EVENT, sinon EVENEMENT = FALSE 
		// DEVIO_ALWAY_EVENT
		// DEVIO_NO_EVENT   

		// si EVENEMENT => envoyer aux thread clients  qui mémorisent dans leur files internes
		// puis réveillent les EVENTS clients associé aux familles..
		if((psPassport->sMem.psHeader->usEvenFamilly == DEVIO_ALWAY_EVENT) || 
			(psPassport->sMem.psHeader->usEvenFamilly != DEVIO_NO_EVENT))
		{
			// il faut générer un événement

			// l'événement indique les caractéristiques du fichier
			sReqEvent.sId = psPassport->sId ;	// identité du fichier
			sReqEvent.usState = usState ;		// état
			sReqEvent.sTime = sTime ;			// datation à la source
	
			sReqEvent.uValue.sHistorical.usNumberOfElements = 0;
			sReqEvent.uValue.sHistorical.sFile = sHisto;

			sReqEvent.usEvenFamilly = psPassport->sMem.psHeader->usEvenFamilly ;

			// on doit signaler le changements aux clients applications 
			for(usCmp = 0 ; usCmp <sDevIOClientList.usNumber; usCmp++)
			{
				if(sDevIOClientList.sInformations[usCmp].abEventFamilly[psPassport->sMem.psHeader->usEvenFamilly])
				{
					// le client a activé l'abonnement aux changements d'états et valeurs de 
					// cette famille d'informtions
					usErreur = MbxSendL(sDevIOClientList.sInformations[usCmp].achEvent,
									DEVIO_RID_EVENT_HISTORICAL,&sReqEvent,
									sizeof(sReqEvent),
									// priorité haute, car demande application
									DEVIO_PRIORITY_LOW);

					if(usErreur)
						usErreur = DEVIO_NOT_FOUND ;
				}
			}
		}
	}
	else
	{
		usErreur = DEVIO_INHIBITION;

		// L'historique est inhibé mais on sauvegarde quand meme le changement
		sValue.b = 0;
		sFile.usIoCtrl = sHisto.usIoCtrl;
		strcpy(sFile.aucDirFileEquipment,sHisto.aucDirFileEquipment) ;		
		strcpy(sFile.aucDirFileSource, sHisto.aucDirFileSource) ;
		DevIOSaveSuspendInfo(	psPassport->sId.hObjectHandle,
								sValue, sValue, sFile, usState, sTime );	
	}

return(usErreur);
}


USHORT DevIODbSetIoFile(_PDEVIO_PASSPORT	psPassport,
					_DEVIO_FILE_ATTRIBUTS sFile,_DEVIO_STATE usState,_DEVIO_TIME sTime)
{
USHORT usErreur =DEVIO_OK;
BOOL   bEvenement = FALSE ;
BOOL   bChange = FALSE ;
_DEVIO_EVENT sReqEvent;
USHORT usCmp;
_DEVIO_VALUE sValue;

	if(DevIOStatePassportInibit(*psPassport) != DEVIO_INHIBITION)
	{
		// F.D 04/02/2003
		// Si la famille d'événement est "toujours", c'est comme s'il y avait 
		// un changement
		if(psPassport->sMem.psHeader->usEvenFamilly == DEVIO_ALWAY_EVENT)
		{
			bChange = TRUE ;
		}


		// tester si l'état à évoluer : si oui mémoriser l'état EVENEMENT
		if(psPassport->sMem.psHeader->usStatus != usState )
		{
			// mise à jour de l'état / statut de la donnée.
			psPassport->sMem.psHeader->usStatus = usState ;
			// changement d'état donc on doit peut-être rafraichier des clients...
			bChange = TRUE ;
		}

		// mise à jour de l'heure/datede la donnée.
		psPassport->sMem.psHeader->sTime = sTime ;

		// les attributs ont changés
		if( 
			( psPassport->sMem.psFile->sFileAttributs.usIoCtrl !=  sFile.usIoCtrl) ||
			(_stricmp(psPassport->sMem.psFile->sFileAttributs.aucDirFileEquipment,sFile.aucDirFileEquipment) != 0 )	||
			(_stricmp(psPassport->sMem.psFile->sFileAttributs.aucDirFileSource,
					 sFile.aucDirFileSource) != 0 )||
			(psPassport->sMem.psFile->sFileAttributs.ulSize != sFile.ulSize) ||
			(psPassport->sMem.psFile->sFileAttributs.ulLastAccessTime != sFile.ulLastAccessTime)
			)

		{
			bChange = TRUE ; 
		}

		// mettre à jour la mémoire image
		psPassport->sMem.psFile->sFileAttributs.usIoCtrl =  sFile.usIoCtrl ;
		strcpy(psPassport->sMem.psFile->sFileAttributs.aucDirFileEquipment,sFile.aucDirFileEquipment) ;		
		strcpy(psPassport->sMem.psFile->sFileAttributs.aucDirFileSource, sFile.aucDirFileSource) ;

		if(bChange)
		{
			// traitement des event, clients...
		
			// si EVENEMENT et la famille d'événement est Ok => EVENT, sinon EVENEMENT = FALSE 
			// DEVIO_ALWAY_EVENT
			// DEVIO_NO_EVENT   

			// si EVENEMENT => envoyer aux thread clients  qui mémorisent dans leur files internes
			// puis réveillent les EVENTS clients associé aux familles..
			if((psPassport->sMem.psHeader->usEvenFamilly == DEVIO_ALWAY_EVENT) || 
				(psPassport->sMem.psHeader->usEvenFamilly != DEVIO_NO_EVENT))
			{
				// il faut générer un événement

				// l'événement indique les caractéristiques du fichier
				sReqEvent.sId = psPassport->sId ;	// identité du fichier
				sReqEvent.usState = usState ;		// état
				sReqEvent.sTime = sTime ;			// datation à la source
		
				sReqEvent.uValue.sFile = sFile;

				sReqEvent.usEvenFamilly = psPassport->sMem.psHeader->usEvenFamilly ;

				// on doit signaler le changements aux clients applications 
				for(usCmp = 0 ; usCmp <sDevIOClientList.usNumber; usCmp++)
				{
					if(sDevIOClientList.sInformations[usCmp].abEventFamilly[psPassport->sMem.psHeader->usEvenFamilly])
					{
						// le client a activé l'abonnement aux changements d'états et valeurs de 
						// cette famille d'informtions
						usErreur = MbxSendL(sDevIOClientList.sInformations[usCmp].achEvent,
										DEVIO_RID_EVENT_FILE,&sReqEvent,
										sizeof(sReqEvent),
										// priorité haute, car demande application
										DEVIO_PRIORITY_LOW);

						if(usErreur)
							usErreur = DEVIO_NOT_FOUND ;
					}
				}
			}
		}
	}
	else
	{
		usErreur = DEVIO_INHIBITION;

		// S.M. 22/06/2004
		// Le fichier est inhibé mais on sauvegarde quand meme le changement
		sValue.b = 0;
		DevIOSaveSuspendInfo(	psPassport->sId.hObjectHandle,
								sValue, sValue, sFile, usState, sTime );	
	}

return(usErreur);
}

VOID DevIODbSetIoCtrlEquipment( UCHAR auchEquipmentName[], USHORT usValue )
{
USHORT usErreur;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassportInfo ;
CHAR   pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
BOOL   bAcqAlarms = FALSE;
BOOL   bInSyncEq = FALSE;
BOOL   bSyncEqTerminate = FALSE;
BOOL   bSyncEqContinue = FALSE;
BOOL   bNoPolling = FALSE;
BOOL   bIoCtrlEnded = FALSE;

	//ED le 18/9/2006 : ajout gestion des infos interne reflétant l'état de connexion
	DevIOGetTime(&sTime);
	memset(&sValue,0,sizeof(sValue));
	sValue.us = usValue ;
	
	// on indique la déconnexion..
	sprintf( pszObjectName, "%s:%s", auchEquipmentName, DEVIO_ENTITY_IOCTRL_STATE );
	usErreur = DevIOGetPassport( pszObjectName, DEVIO_NO_HANDLE, &sPassportInfo );

	if(!usErreur)
	{
		BOOL bDisconnect = FALSE;
		USHORT usState = DEVIO_OK;
		DevIODbSetIo( &sPassportInfo, sValue, &usState, sTime);

		if (sDevIOInitialisation.bOPCStoreForward)
			DevIOWriteCtrlStatusToArchives( auchEquipmentName, usValue, sTime );
		bIoCtrlEnded = DevIOIOCTRLEnded(auchEquipmentName, usValue);
		if(bIoCtrlEnded)
			DevIOServerEventControl(auchEquipmentName,usValue);

		bNoPolling = sDevIOInitialisation.bPollingInhibe;
		if (!bNoPolling)
		{
			PCHAR p = strstr( sPassportInfo.psEquipmentInterface->aucArguments, "-NOP" );
			if (p != 0 && (p[4] == '\0' || p[4] == ' '))
				bNoPolling = TRUE;
		}

		bAcqAlarms = sDevIOInitialisation.bCnxInReadHistoAlarm;
		if ( !bAcqAlarms && sDevIOInitialisation.bCnxInOptEq )
		{
			bAcqAlarms = strstr( sPassportInfo.psEquipment->aucParameters, "-IAA" ) != 0 ||
						strstr( sPassportInfo.psEquipmentInterface->aucArguments, "-IAA" ) != 0;

			bInSyncEq = strstr( sPassportInfo.psEquipment->aucParameters, "-ISE" ) != 0 ||
						strstr( sPassportInfo.psEquipmentInterface->aucArguments, "-ISE" ) != 0;
		}

		if ( bAcqAlarms )
		{
			sprintf( pszObjectName, "%s%c%s", auchEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_CNX_STATE_IN );
			usErreur = DevIOGetPassport(pszObjectName,DEVIO_NO_HANDLE,&sPassportInfo);
			if ( !usErreur )
			{
				BOOL bCnxInValue = sDevIODb[DEVIO_DATA_BOOL].sMem.psData[sPassportInfo.sId.ulObjectNumber].sPhysicalValue.b;

				//si parametre, declenchement de la lecture des historiques d'alarmes sur appel entrant
				if ( bCnxInValue && bIoCtrlEnded)
				{
					sprintf( pszObjectName, "%s%c%s", auchEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_CNX_COMMAND );
					sValue.b = FALSE;

					if ( DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL ) )
							DevIOLogMsg( "DevIODbSetCnxInfoEq", "Error write data for disconnect equipment");
					else
						bDisconnect = TRUE;
				}
			}
		}

		if ( sDevIOInitialisation.bCnxOutOptEq )
		{
			bSyncEqTerminate = strstr( sPassportInfo.psEquipment->aucParameters, "-OSET" ) != 0 ||
								strstr( sPassportInfo.psEquipmentInterface->aucArguments, "-OSET" ) != 0;

			bSyncEqContinue = !bSyncEqTerminate &&
								( strstr( sPassportInfo.psEquipment->aucParameters, "-OSEC" ) != 0 ||
									strstr( sPassportInfo.psEquipmentInterface->aucArguments, "-OSEC" ) != 0);
		}

		if ( bSyncEqTerminate && (sPassportInfo.psEquipment->sHeader.ulClients & DEVIO_OSET_DISABLED) == 0 )
		{
			sprintf( pszObjectName, "%s%c%s", auchEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_CNX_STATE_OUT );
			usErreur = DevIOGetPassport(pszObjectName,DEVIO_NO_HANDLE,&sPassportInfo);
			if ( !usErreur )
			{
				BOOL bCnxOutValue = sDevIODb[DEVIO_DATA_BOOL].sMem.psData[sPassportInfo.sId.ulObjectNumber].sPhysicalValue.b;

				//si parametre, declenchement de la lecture des historiques d'alarmes sur appel entrant
				if ( bCnxOutValue && bIoCtrlEnded)
				{
					sprintf( pszObjectName, "%s%c%s", auchEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_CNX_COMMAND );
					sValue.b = FALSE;

					if ( DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL ) )
						DevIOLogMsg( "DevIODbSetCnxInfoEq", "Error write data for disconnect equipment");
					else
						bDisconnect = TRUE;
				}
			}
		}

		if ( bSyncEqTerminate || bSyncEqContinue || bAcqAlarms || bInSyncEq )
		{
			if (!bNoPolling)
				DevIOActivePeriodic2( auchEquipmentName, DEVIO_NO_HANDLE, NULL );
			else
			{
				sprintf( pszObjectName, "%s%c%s", auchEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_POLLING_COMMAND );
				usErreur = DevIOGetPassport(pszObjectName,DEVIO_NO_HANDLE,&sPassportInfo);
				if ( !usErreur )
				{
					BOOL bPollingValue = sDevIODb[DEVIO_DATA_BOOL].sMem.psData[sPassportInfo.sId.ulObjectNumber].sPhysicalValue.b;
					if (bPollingValue)
					{
						DevIOActivePeriodic2( auchEquipmentName, DEVIO_NO_HANDLE, NULL );
					}
				}
			}
		}

		if ( !bDisconnect )
		{
			_PDEVIO_IOCTRL_EXTENSION psIoctrlExtension;

			if (sPassportInfo.psEquipment == 0)
			{
				usErreur = DevIOGetPassport(auchEquipmentName,DEVIO_NO_HANDLE,&sPassportInfo);
			}

			if (usErreur == DEVIO_OK && sPassportInfo.psEquipment != 0)
			{
				usErreur = DevIOGetExtension( DEVIO_NO_NAME,
									sPassportInfo.psEquipment->sHeader.hHandle,
									DEVIO_UNSIGNIFIANT_S, 
									DEVIO_REFERENCE_EXTENSION_IOCTRL, &psIoctrlExtension );
			}
			else
				usErreur = DEVIO_NOT_FOUND;

			if ( usErreur != DEVIO_NOT_FOUND && bIoCtrlEnded)
			{
				sprintf( pszObjectName, "%s%c%s", auchEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_CNX_COMMAND );
				sValue.b = FALSE;

				if ( DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL ) )
						DevIOLogMsg( "DevIODbSetCnxInfoEq", "Error write data for disconnect equipment");
				else
					bDisconnect = TRUE;

				DevIOResetExtension( DEVIO_NO_NAME,
								sPassportInfo.psEquipment->sHeader.hHandle,
								DEVIO_UNSIGNIFIANT_S, 
								DEVIO_REFERENCE_EXTENSION_IOCTRL, psIoctrlExtension );

				MemFree( (PVOID)psIoctrlExtension );
			}
		}

		if (usValue == DEVIO_OK) // Sur déconnexion
		{
			sprintf( pszObjectName, "%s:%s", auchEquipmentName, DEVIO_EQPT_IOCTRL_COMMAND );
			usErreur = DevIOGetPassport( pszObjectName, DEVIO_NO_HANDLE, &sPassportInfo );

			if(!usErreur)
			{
				USHORT usState = DEVIO_OK;
				DevIODbSetIo( &sPassportInfo, sValue, &usState, sTime );
			}

			usErreur = DEVIO_OK;
		}
	}
}


USHORT DevIODbSetIoCtrl(_DEVIO_CLIENT_HANDLE hClienthandle, _PDEVIO_PASSPORT	psPassport,
					_DEVIO_IOCTRL sIoCtrl,_DEVIO_STATE usState,_DEVIO_TIME sTime)
{
USHORT usErreur =DEVIO_OK;
BOOL   bEvenement = FALSE ;
BOOL   bChange = FALSE ;
_PDEVIO_EVENT psReqEvent;
ULONG ulTailleReqEvent = 0 ;
CHAR achEvent[LENMNEMO+1];
USHORT usCmpClient;

	// Les IO CTRL génères toujours un événement vers LE CLIENT s'ils sont en mode ASYNCHRONE

	if( (psPassport->psEquipment != NULL) || (psPassport->psEquipmentInterface != NULL) ||
		(psPassport->psBoard) || (psPassport->psChannelInterface) ||
			(psPassport->psChannel)  )
	{
		// mise à jour de l'état / statut de la donnée.
		psPassport->sMem.psHeader->usStatus = usState ;

		// mise à jour de l'heure/datede la donnée.
		psPassport->sMem.psHeader->sTime = sTime ;
	}

	// taille du message d'événement
	ulTailleReqEvent = sizeof(_DEVIO_EVENT) +  sIoCtrl.usInputLength + sIoCtrl.usOutputLength;
	psReqEvent = MemAlloc(ulTailleReqEvent);

	if(psReqEvent)
	{
		// traitement des event, clients...
		// il faut générer un événement
		// l'événement indique les caractéristiques de l'IO CTRL
		psReqEvent->sId = psPassport->sId ;	// identité de l'équiement ou de l'interface d'échange ou
											// canal
		psReqEvent->usState = usState ;		// état
		psReqEvent->sTime = sTime ;			// datation à la source

		psReqEvent->uValue.sIoCtrl = sIoCtrl;

		// données d'entrée derrière l'entête EVENT
		psReqEvent->uValue.sIoCtrl.pvInput = (PVOID)(psReqEvent+1);
		// données de sortie derrière les données d'entrée
		psReqEvent->uValue.sIoCtrl.pvOutput = (PVOID)((PCHAR)(psReqEvent+1)+sIoCtrl.usInputLength);

		// copie des données d'entrée
		memcpy(psReqEvent->uValue.sIoCtrl.pvInput,sIoCtrl.pvInput,sIoCtrl.usInputLength);
		// copie des données de sortie
		memcpy(psReqEvent->uValue.sIoCtrl.pvOutput,sIoCtrl.pvOutput,sIoCtrl.usOutputLength);

		psReqEvent->usEvenFamilly =  DEVIO_ALWAY_EVENT;

		// le client est ciblé : seul le client qui a délenché l'IOCTRL est alerté, en mode
		// acces ASYNCHRONE (cf DevIOIoControl)
		// cette famille d'informtions
		
		if(!hClienthandle)
		{
			// pas de client ciblé => non sollicité probablement.
			// on envoie vers tous les clients
			for(usCmpClient = 0 ; usCmpClient < sDevIOClientList.usNumber ; usCmpClient++)
			{
				usErreur = MbxSendL(sDevIOClientList.sInformations[usCmpClient].achEvent,
								DEVIO_RID_EVENT_IOCTRL,psReqEvent,
								ulTailleReqEvent,
								// priorité haute, car demande application
								DEVIO_PRIORITY_LOW);
			}
		}
		else
		{
			// on envoie l'événement vers le client qui est précisé dans la requête.
	//		usErreur = MbxSendL(sDevIOClientList.sInformations[hClienthandle].achEvent,
			sprintf(achEvent,"E%s%lx",DEVIO_NAME_CLIENT,hClienthandle);

			usErreur = MbxSendL(achEvent,
								DEVIO_RID_EVENT_IOCTRL,psReqEvent,
								ulTailleReqEvent,
								// priorité haute, car demande application
								DEVIO_PRIORITY_LOW);
		}
		MemFree(psReqEvent);

		if(usErreur)
			usErreur = DEVIO_NOT_FOUND ;
	}

return(usErreur);
}


USHORT DevIODbSetIoTime( _PDEVIO_PASSPORT psPassport, _DEVIO_DAY_TIME_VALUE sDayTime, _PDEVIO_STATE pusState,_DEVIO_TIME sTime)
{
USHORT usErreur =DEVIO_OK;
BOOL   bEvenement = FALSE ;
BOOL   bChange = FALSE ;
_DEVIO_VALUE sValue;
_DEVIO_FILE_ATTRIBUTS sFile;


	if(DevIOStatePassportInibit(*psPassport) != DEVIO_INHIBITION)
	{
		// F.D 04/02/2003
		// Si la famille d'événement est "toujours", c'est comme s'il y avait 
		// un changement
		if(psPassport->sMem.psHeader->usEvenFamilly == DEVIO_ALWAY_EVENT)
		{
			bChange = TRUE ;
		}

		// tester si l'état à évoluer : si oui mémoriser l'état EVENEMENT
		if(psPassport->sMem.psHeader->usStatus != *pusState )
		{
			// mise à jour de l'état / statut de la donnée.
			psPassport->sMem.psHeader->usStatus = *pusState ;
			// changement d'état donc on doit peut-être rafraichier des clients...
			bChange = TRUE ;
		}

		// mise à jour de l'heure/datede la donnée.
		psPassport->sMem.psHeader->sTime = sTime ;

		// les secondes ont changées...
		if( psPassport->sMem.psDayTime->sDayTime.sTime.ulTimeT !=  sDayTime.sTime.ulTimeT) 
		{
			bChange = TRUE ; 
		}

		// mettre à jour la mémoire image : y compris pour les milliseconde pour lesquelles on ne considère pas
		// de changements
		psPassport->sMem.psDayTime->sDayTime = sDayTime ;

		// traitement des event, clients...
		sValue.sTime.ulTimeT = sDayTime.sTime.ulTimeT ;
		sValue.sTime.usMs = sDayTime.sTime.usMs ;


		if(bChange)
		{
			DevIOEventAndClients(psPassport,sValue,&sDayTime,*pusState,sTime,
								(DOUBLE)sDayTime.sTime.ulTimeT,
								HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
		}
		else
		{

			// pas de changement de valeur => mettre à jour OPC pour refléter la dernière datation
			DevIOEventAndClientsOpc(psPassport,sValue,&sDayTime,*pusState,sTime,
								(DOUBLE)sDayTime.sTime.ulTimeT );

			// positionnement du statut de non changement de l'IO dans la requete mais pas en memoire
			*pusState = DEVIO_NO_BD_REFRESH;

		}
	}
	else
	{
		usErreur = DEVIO_INHIBITION;
		
		// S.M. 22/06/2004
		// traitement des event, clients...
		sValue.sTime.ulTimeT = sDayTime.sTime.ulTimeT ;
		sValue.sTime.usMs = sDayTime.sTime.usMs ;
		sFile.ulSize = 0;
		// Le timer est inhibé mais on sauvegarde quand meme le changement
		DevIOSaveSuspendInfo(	psPassport->sId.hObjectHandle,
								sValue, sValue, sFile, *pusState, sTime );	
	}

return(usErreur);
}

/*********************************************************************/
//
//   FONCTION: DevIODbSetIo	
//
//   COMMENTAIRES: 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
USHORT DevIODbSetIo2( _PDEVIO_PASSPORT psPassport, _DEVIO_VALUE sElectricalValue, _PDEVIO_STATE pusState, _DEVIO_TIME sTime, USHORT usTypeRecord, BOOL bHistory, BOOL bNoEvents )
{
USHORT usErreur =DEVIO_OK;
BOOL   bEvenement = FALSE ;
BOOL   bChange = FALSE ;
DOUBLE dValeur = 0 ; // pour la banalisation des valeurs (pour l'interpréteur..)
USHORT usCmp = 0;
_DEVIO_FILE_ATTRIBUTS sFile;
BOOL	bChangeAlgo = TRUE;
_DEVIO_VALUE sPhysicalValue;

	if ( DevIOStatePassportInibit( *psPassport ) != DEVIO_INHIBITION )
	{
		BOOL bAccepted;

		DevIOTestSubsampling(psPassport, &sTime, FALSE, &bAccepted);
		if (!bAccepted)
			return DEVIO_OK;

		if(( psPassport->sMem.psHeader->usEvenFamilly == DEVIO_ALWAY_EVENT ) || (sDevIOInitialisation.bLastReadPushEven))
		{
			bChange = TRUE ;
		}

		memset(&sPhysicalValue, 0, sizeof(sPhysicalValue));
		DevIOInputDataConvert(psPassport, &sElectricalValue, &sPhysicalValue);

		DevIOExecuteInfoAlgos( psPassport, &sPhysicalValue, pusState, &sTime, &bChangeAlgo );

		if(psPassport->sMem.psHeader->usStatus != *pusState )
		{
			psPassport->sMem.psHeader->usStatus = *pusState ;
			bChange = TRUE ;
		}

		if(*pusState != DEVIO_NO_BD_REFRESH)
		{
			psPassport->sMem.psHeader->sTime = sTime ;

			//! JR danger: on ne peut pas faire cela dans le cas des variables de type
			// tableau
			switch(psPassport->sId.usObjectType)
			{
			case DEVIO_DATA_BOOL :
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.b ;

				if(psPassport->sMem.psData->sElectricalValue.b != sElectricalValue.b )
				{
					bChange = TRUE ; 
				}

				psPassport->sMem.psData->sElectricalValue.b = sElectricalValue.b ;
				break ;

			case DEVIO_DATA_BYTE :
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.by ;

				if(abs(sElectricalValue.by - psPassport->sMem.psData->sReference.by) 
							> psPassport->sMem.psData->sDelta.by ) 

				{
					bChange = TRUE ; 
					psPassport->sMem.psData->sReference.by = sElectricalValue.by;
				}
				psPassport->sMem.psData->sElectricalValue.by = sElectricalValue.by ;
				break ;

			case DEVIO_DATA_UCHAR :
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.uc ;

				if(abs(sElectricalValue.uc - psPassport->sMem.psData->sReference.uc)
				 		> psPassport->sMem.psData->sDelta.uc ) 
				{
					bChange = TRUE ;
					psPassport->sMem.psData->sReference.uc = sElectricalValue.uc ;
				}
				psPassport->sMem.psData->sElectricalValue.uc = sElectricalValue.uc ;
				break ;

			case DEVIO_DATA_CHAR :
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.c ;

				if(abs(sElectricalValue.c - psPassport->sMem.psData->sReference.c)
				 			> psPassport->sMem.psData->sDelta.c ) 
				{
					bChange = TRUE ; 
					psPassport->sMem.psData->sReference.c = sElectricalValue.c ;
				}
				psPassport->sMem.psData->sElectricalValue.c = sElectricalValue.c ;
				break ;

			case DEVIO_DATA_USHORT : 
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.us ;
				if(abs(sElectricalValue.us - psPassport->sMem.psData->sReference.us )
							> psPassport->sMem.psData->sDelta.us) 
				{
					bChange = TRUE ; 
					psPassport->sMem.psData->sReference.us = sElectricalValue.us ;
				}
				psPassport->sMem.psData->sElectricalValue.us = sElectricalValue.us ;
				break ;

			case DEVIO_DATA_SHORT :       
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.s ;
				if(abs(sElectricalValue.s - psPassport->sMem.psData->sReference.s )
										>	psPassport->sMem.psData->sDelta.s ) 
				{
					bChange = TRUE ; 
					psPassport->sMem.psData->sReference.s = sElectricalValue.s ;
				}
				psPassport->sMem.psData->sElectricalValue.s = sElectricalValue.s ;
				break ;

			case DEVIO_DATA_UINT :
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.ui ;
				if(dAbsolue((DOUBLE)sElectricalValue.ui - (DOUBLE)psPassport->sMem.psData->sReference.ui )
				 			> (DOUBLE)psPassport->sMem.psData->sDelta.ui ) 
				{
					bChange = TRUE ; 
					psPassport->sMem.psData->sReference.ui = sElectricalValue.ui ;
				}
				psPassport->sMem.psData->sElectricalValue.ui = sElectricalValue.ui ;
				break ;

			case DEVIO_DATA_INT :
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.i ;

				if(abs(sElectricalValue.i - psPassport->sMem.psData->sReference.i)
					 	> psPassport->sMem.psData->sDelta.i )
				{
					bChange = TRUE ; 
					psPassport->sMem.psData->sReference.i = sElectricalValue.i ;
				}
				psPassport->sMem.psData->sElectricalValue.i = sElectricalValue.i ;
				break ;

			case DEVIO_DATA_ULONG :
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.ul ;

				if(dAbsolue((DOUBLE)sElectricalValue.ul - (DOUBLE)psPassport->sMem.psData->sReference.ul )
					> (DOUBLE)psPassport->sMem.psData->sDelta.ul )
				{
					bChange = TRUE ; 
					psPassport->sMem.psData->sReference.ul = sElectricalValue.ul ;
				}
				psPassport->sMem.psData->sElectricalValue.ul = sElectricalValue.ul ;
				break ;

			case DEVIO_DATA_LONG :
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.l ;

				if(abs(sElectricalValue.l - psPassport->sMem.psData->sReference.l )
				 			> psPassport->sMem.psData->sDelta.l ) 
				{
					bChange = TRUE ; 
					psPassport->sMem.psData->sReference.l = sElectricalValue.l ;
				}
				psPassport->sMem.psData->sElectricalValue.l = sElectricalValue.l ;
				break ;

			case DEVIO_DATA_FLOAT :
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.f ;

				if(fAbsolue(sElectricalValue.f - 	psPassport->sMem.psData->sReference.f )
				 			> psPassport->sMem.psData->sDelta.f ) 
				{
					bChange = TRUE ; 
					psPassport->sMem.psData->sReference.f = sElectricalValue.f ;
				}
				psPassport->sMem.psData->sElectricalValue.f = sElectricalValue.f ;
				break ;

			case DEVIO_DATA_DOUBLE :	
				psPassport->sMem.psData->sPhysicalValue = sPhysicalValue ;

				dValeur = (DOUBLE)sPhysicalValue.d ;

				if((sElectricalValue.d != psPassport->sMem.psData->sReference.d) &&
						(dAbsolue(sElectricalValue.d - psPassport->sMem.psData->sReference.d )
							> psPassport->sMem.psData->sDelta.d ) ) 
				{
					bChange = TRUE ; 
					psPassport->sMem.psData->sReference.d = sElectricalValue.d ;
				}
				psPassport->sMem.psData->sElectricalValue.d = sElectricalValue.d ;
				break;

			case DEVIO_DATA_ARRAY :
			case DEVIO_DATA_STRING :
			case DEVIO_DATA_STRUCTURE :
				if(bChange == FALSE && sElectricalValue.sBuffer.usLength != psPassport->sMem.psData->sElectricalValue.sBuffer.usLength)
				{
					bChange = TRUE ; 
				}
				else if (bChange == FALSE && sElectricalValue.sBuffer.pvData != psPassport->sMem.psData->sElectricalValue.sBuffer.pvData
						&& sElectricalValue.sBuffer.pvData != 0
						&& psPassport->sMem.psData->sElectricalValue.sBuffer.pvData != 0)
				{
					bChange = memcmp(sElectricalValue.sBuffer.pvData
									, psPassport->sMem.psData->sElectricalValue.sBuffer.pvData
									, sElectricalValue.sBuffer.usLength) != 0;
						}

				psPassport->sMem.psData->sPhysicalValue.sBuffer.usLength = sPhysicalValue.sBuffer.usLength;
				if(sPhysicalValue.sBuffer.usLength && 
					(sPhysicalValue.sBuffer.usLength <= psPassport->sMem.psData->sPhysicalValue.sBuffer.usLengthMax))
				{
					memcpy(psPassport->sMem.psData->sPhysicalValue.sBuffer.pvData,
								sPhysicalValue.sBuffer.pvData,sPhysicalValue.sBuffer.usLength);
				}


				psPassport->sMem.psData->sElectricalValue.sBuffer.usLength = sElectricalValue.sBuffer.usLength;
				if(sElectricalValue.sBuffer.usLength && 
					(sElectricalValue.sBuffer.usLength <= psPassport->sMem.psData->sElectricalValue.sBuffer.usLengthMax))
				{
					memcpy(psPassport->sMem.psData->sElectricalValue.sBuffer.pvData,
								sElectricalValue.sBuffer.pvData,sElectricalValue.sBuffer.usLength);
				}

				break ;

			default:
				// impossible normalement car testé dans les fonctions appelantes
				usErreur = DEVIO_BAD_OBJECT ;
				break;
			}

			if ( DevIOIsConvertedData( psPassport ) )
			{
				dValeur	 = sPhysicalValue.d ;
			}

			if ( !bNoEvents && bChange && bChangeAlgo )
			{
				DevIOEventAndClients( psPassport, sPhysicalValue,
										NULL,	// daytime structure
										*pusState, sTime, dValeur,
										usTypeRecord, bHistory );
			}
			else if ( !bNoEvents )
			{
				// !!! Le changement d'horodatage ne provoque pas la remonté de la valeur OPC vers les clients.
				//  Seuls les changements de valeur ou de qualité sont remontés.
				DevIOEventAndClientsOpc( psPassport, sPhysicalValue,
										NULL,	// daytime structure
										*pusState, sTime, dValeur );
				*pusState = DEVIO_NO_BD_REFRESH;
			}

			if(strncmp(psPassport->sMem.psHeader->aucName, DEVIO_EQPT_CHANNEL_NAME, strlen(DEVIO_EQPT_CHANNEL_NAME)) == 0)
			{
				char channelName[MAX_PATH + 1];
				sprintf(channelName,"empty");
				if(psPassport->sId.usObjectType == DEVIO_DATA_ARRAY)
				{
					_PDEVIO_BUFFER pbuffer = &psPassport->sMem.psData->sElectricalValue.sBuffer;
					if(pbuffer->usLength)
					{
						_snprintf(channelName, MAX_PATH + 1, "%*.*s", pbuffer->usLength, pbuffer->usLength, (char*)pbuffer->pvData);
					}
				}
				DevIOLogMsg("DevIODbSetIo", "%s: %s %s", psPassport->sId.aucName, channelName, bChange ? "Changed" : "Not changed" );
			}
			else if ( psPassport->sMem.psHeader->aucName[0] == '_' )
			{
				DevIOLogMsg("DevIODbSetIo", "%s: %g %s", psPassport->sId.aucName, dValeur, bChange ? "Changed" : "Not changed" );
			}
		}
	}
	else
	{
		usErreur = DEVIO_INHIBITION;
		sFile.ulSize = 0;
		DevIOSaveSuspendInfo(	psPassport->sId.hObjectHandle,
								sElectricalValue, sElectricalValue, sFile, *pusState, sTime);
	}
	
return(usErreur);
}

USHORT DevIODbSetIoStart(PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	USHORT usError = DEVIO_OK;
	if (!DevIOStartDataServerOPC(pszEquipmentName, pszBlocName))
		usError = DEVIO_NO_OK;
	return usError;
}

USHORT DevIODbSetIoStop()
{
	USHORT usError = DEVIO_OK;
	if (!DevIOStopDataServerOPC())
		usError = DEVIO_NO_OK;
	return usError;
}


USHORT DevIODbSetIo( _PDEVIO_PASSPORT psPassport, _DEVIO_VALUE sElectricalValue, _PDEVIO_STATE pusState, _DEVIO_TIME sTime )
{
	return DevIODbSetIo2( psPassport, sElectricalValue, pusState, sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE, FALSE );
}


/*********************************************************************/
//
//   FONCTION: DevIODbSetInterpretedIo	
//
//   COMMENTAIRES: 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/
USHORT DevIODbSetInterpretedIo(_PDEVIO_PASSPORT	psPassport,
					_DEVIO_VALUE sValue1,_DEVIO_VALUE sValue2,
					_DEVIO_STATE usState,_DEVIO_TIME sTime)
{
USHORT usErreur =DEVIO_OK;
BOOL   bEvenement = FALSE ;
BOOL   bChange = FALSE ;
DOUBLE dValeur =0; // pour la banalisation des valeurs (pour l'interpréteur..)
DOUBLE	*pdValue ;
USHORT usCmp;
_DEVIO_FILE_ATTRIBUTS sFile;
BOOL bChangeAlgo=TRUE;

	if(DevIOStatePassportInibit(*psPassport) != DEVIO_INHIBITION)
	{
		// F.D 04/02/2003
		// Si la famille d'événement est "toujours", c'est comme s'il y avait 
		// un changement
		if(psPassport->sMem.psHeader->usEvenFamilly == DEVIO_ALWAY_EVENT)
		{
			bChange = TRUE ;
		}

		// S.M. 07/01/2005
		if( psPassport->sId.usObjectType == DEVIO_DATA_LOGICAL
			|| psPassport->sId.usObjectType == DEVIO_DATA_ALARM
			|| psPassport->sId.usObjectType == DEVIO_DATA_PHYSICAL )
		{
			DevIOExecuteInfoAlgos( psPassport, &sValue1, &usState, &sTime, &bChangeAlgo );
		}

		// tester si l'état à évoluer : si oui mémoriser l'état EVENEMENT
		if(psPassport->sMem.psHeader->usStatus!= usState )
		{
			// mise à jour de l'état / statut de la donnée.
			psPassport->sMem.psHeader->usStatus = usState ;
			// changement d'état donc on doit peut-être rafraichier des clients...
			bChange = TRUE ;
		}

		// mise à jour de l'heure/datede la donnée.
		psPassport->sMem.psHeader->sTime = sTime ;


		// tester si la valeur à évoluer en fonction de la bande morte éventuelle
		// si oui mémoriser dans CHANGE
		switch(psPassport->sId.usObjectType)
		{
		case DEVIO_DATA_LOGICAL :
			// On doit peut-être rafraichir des clients...
			dValeur = (DOUBLE)sValue1.b ;

			if(psPassport->sMem.psLogical->bValue != sValue1.b )
			{
				bChange = TRUE ; 
			}
			// mise à jour de la DB mémoire.
			psPassport->sMem.psLogical->bValue = sValue1.b ;
			// pas de totalisateurs
			pdValue = NULL; 
			break ;
		case DEVIO_DATA_ALARM :
			// On doit peut-être rafraichir des clients...
			dValeur = (DOUBLE)sValue1.b ;

			if(psPassport->sMem.psAlarm->sLogical.bValue != sValue1.b )
			{
				bChange = TRUE ; 
			}
			// mise à jour de la DB mémoire.
			psPassport->sMem.psAlarm->sLogical.bValue = sValue1.b ;
			// pas de totalisateurs
			pdValue = NULL; 
			break ;
		case DEVIO_DATA_PHYSICAL :
			// On doit peut-être rafraichir des clients...
			dValeur = (DOUBLE)sValue1.d ;

			if((sValue1.d != psPassport->sMem.psPhysical->dValue)&&
				dAbsolue(sValue1.d - psPassport->sMem.psPhysical->dReference )
									 > psPassport->sMem.psPhysical->dDelta)
			{
				bChange = TRUE ; 
				psPassport->sMem.psPhysical->dReference = sValue1.d;
			}
			// mise à jour de la DB mémoire.
			psPassport->sMem.psPhysical->dValue = sValue1.d ;

			// pas de totalisateurs
			pdValue = NULL; 
			break;
		case DEVIO_DATA_CHRONOMETER :
			// démarrage et arrêts sur fronts montant.	

			// on vérifie si le chronomètre démarre 
			//if((psPassport->sMem.psChronometer->bEquationStartResult == FALSE )
			//											&&	(sValue1.b == TRUE) )
			if( ((psPassport->sMem.psChronometer->usStartFrontType == DEVIO_UP_FRONT) &&
				 (psPassport->sMem.psChronometer->bEquationStartResult == FALSE) &&
			     (sValue1.b == TRUE)) ||
			    ((psPassport->sMem.psChronometer->usStartFrontType == DEVIO_DOWN_FRONT ) &&
				 (psPassport->sMem.psChronometer->bEquationStartResult == TRUE ) &&
			     (sValue1.b == FALSE)) )
			{
				// le chronomètre démarre d'après sa formule de start
				bChange = TRUE ;
				psPassport->sMem.psChronometer->adValue[DEVIO_COURANT] = 0 ; // remise à zéro
				psPassport->sMem.psChronometer->bRun = TRUE ;
				// le THREAD ThreadChronometers incrémente les totalisateurs...et fait les RAZ
			}

			// on vérifie si le chronomètre  s'arrête
			//if((psPassport->sMem.psChronometer->bEquationStopResult == FALSE ) 
			//					&& (sValue2.b == TRUE) )
			if( ((psPassport->sMem.psChronometer->usStopFrontType == DEVIO_UP_FRONT) &&
				 (psPassport->sMem.psChronometer->bEquationStopResult == FALSE) &&
			     (sValue2.b == TRUE)) ||
			    ((psPassport->sMem.psChronometer->usStopFrontType == DEVIO_DOWN_FRONT ) &&
				 (psPassport->sMem.psChronometer->bEquationStopResult == TRUE ) &&
			     (sValue2.b == FALSE)) )
			{
				// le chronomètre s'arrête d'après sa formule de stop
				psPassport->sMem.psChronometer->bRun = FALSE ;
				bChange = TRUE ; 
			}
			// pour  founir les données aux evénements	
			pdValue =  psPassport->sMem.psChronometer->adValue ; 
			// pour cycle suivant et détection des fronts montant
			psPassport->sMem.psChronometer->bEquationStartResult = sValue1.b ;
			psPassport->sMem.psChronometer->bEquationStopResult = sValue2.b ;

			// On doit peut-être rafraichir des clients.. => valeur courante du chrobomètre
			sValue1 = psPassport->sMem.psChronometer->sValue ;
			dValeur = psPassport->sMem.psChronometer->adValue[DEVIO_COURANT] ;
			break ;
		case DEVIO_DATA_COUNTER :
			// comptage sur fronts montant ou descendant ou les deux
			//if((psPassport->sMem.psCounter->bEquationResult == FALSE ) && (sValue1.b == TRUE) )
			if(((psPassport->sMem.psCounter->usFrontType == DEVIO_UP_FRONT) && 
			    (psPassport->sMem.psCounter->bEquationResult == FALSE ) && 
			    (sValue1.b == TRUE) ) ||
			   ((psPassport->sMem.psCounter->usFrontType == DEVIO_DOWN_FRONT) && 
			    (psPassport->sMem.psCounter->bEquationResult == TRUE ) && 
			    (sValue1.b == FALSE) ) ||
			   ((psPassport->sMem.psCounter->usFrontType == DEVIO_UP_DOWN_FRONT) && 
			    (((psPassport->sMem.psCounter->bEquationResult == FALSE ) && 
			      (sValue1.b == TRUE)) ||
			     ((psPassport->sMem.psCounter->bEquationResult == TRUE ) && 
			      (sValue1.b == FALSE)))) )
			{
				// Une pulse
				// on incrémente les totalisateurs du compteur.
				for(usCmp = 0 ; usCmp < DEVIO_MAX_HOURS ; usCmp++)
					psPassport->sMem.psCounter->adValue[usCmp] += 1 ;

				// Pour chacun des totalisateurs
				for(usCmp = 0 ; usCmp < DEVIO_MAX_HOURS ; usCmp++)
				{
					// Si delta atteint
					if((psPassport->sMem.psCounter->adDelta[usCmp] >= 0) &&
					   (dAbsolue(psPassport->sMem.psCounter->adValue[usCmp] - 
						         psPassport->sMem.psCounter->adReference[usCmp])
							    		 > psPassport->sMem.psCounter->adDelta[usCmp]))
					{
						// Il y a changement et on mémorise la référence
						bChange = TRUE ;
						psPassport->sMem.psCounter->adReference[usCmp] = 
							             psPassport->sMem.psCounter->adValue[usCmp];
					}
				}
			}

			// pour  founir les données aux evénements	
			pdValue = psPassport->sMem.psCounter->adValue ;

			// pour cycle suivant et détection des fronts montant
			psPassport->sMem.psCounter->bEquationResult = sValue1.b ;

			// On doit peut-être rafraichir des clients.. => valeur courante du compteur
			sValue1 = psPassport->sMem.psCounter->sValue ;
			dValeur = psPassport->sMem.psCounter->adValue[DEVIO_COURANT] ;
			break ;
		default:
			// impossible normalement car testé dans les fonctions appelantes
			usErreur = DEVIO_BAD_OBJECT ;
			break;
		}

		// S.M. 07/01/2005
		if( psPassport->sId.usObjectType == DEVIO_DATA_CHRONOMETER
			|| psPassport->sId.usObjectType == DEVIO_DATA_COUNTER )
		{
			DevIOExecuteInfoAlgos( psPassport, &sValue1, &usState, &sTime, &bChangeAlgo );
		}

		if(bChange && bChangeAlgo)
		{
			// Pour un chrono, remontée uniquement si le rafraichissement cyclique
			// des totalisateurs est à faire
			if(psPassport->sId.usObjectType != DEVIO_DATA_CHRONOMETER 
			   || !sDevIOInitialisation.bNoRefreshTotByMinute)
			{
				// traitement des event, clients...
				DevIOEventAndClients(psPassport,sValue1,NULL,usState,sTime,dValeur,
													HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
			}
		}
	}
	else
	{
		usErreur = DEVIO_INHIBITION ;

		// S.M. 22/06/2004
		// La variable est inhibée mais on sauvegarde quand meme le changement
		sFile.ulSize = 0;
		DevIOSaveSuspendInfo(	psPassport->sId.hObjectHandle,
								sValue1, sValue2, sFile, usState, sTime );	
	}
	
return(usErreur);
}


/*********************************************************************/
//
//   FONCTION: DevIODbSetIoAllAttributs	
//
//   COMMENTAIRES: 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

USHORT DevIODbSetIoAllAttributs( _PDEVIO_PASSPORT psPassport,
								 _DEVIO_VALUE sValue,
								 _DEVIO_STATUS sStatut,
								 _PDEVIO_STATE pusState,
								 _DEVIO_TIME sTime )
{
USHORT usErreur = DEVIO_OK;

	// mise à jour des statuts

	// Statut du canal de communication
	if(psPassport->psBoard)
		DevIODbSetBoardStatut(psPassport->psBoard->sHeader.aucName,
								psPassport->ulNumBoard,sStatut.usBoard);

	if(psPassport->psChannelInterface)
		DevIODbSetChannelInterfaceStatut(psPassport->psChannelInterface->sHeader.aucName,
											psPassport->ulNumChannelInterface,sStatut.usBoard);
	if(psPassport->psChannel)
		DevIODbSetChannelStatut(psPassport->psChannel->sHeader.aucName,
									psPassport->ulNumChannel,sStatut.usChannel, "" );

	// statut de l'interface logiciel équipement.
	if(psPassport->psEquipmentInterface)
		DevIODbSetInterfaceEqStatut(psPassport->psEquipmentInterface->sHeader.aucName,
					psPassport->ulNumEquipmentInterface,sStatut.usEquipmentInterface);
	// statut de l'équipement
	if(psPassport->psEquipment)
		DevIODbSetEquipementStatut(psPassport->psEquipment->sHeader.aucName,
					psPassport->ulNumEquipment,sStatut.usEquipment);

	// on met à jour l'E/S
	DevIODbSetIo( psPassport, sValue, pusState, sTime );
		
return(usErreur);
}


/*********************************************************************/
//
//   FONCTION: DevIODbSetIOTimeAllAttributs	
//
//   COMMENTAIRES: 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

USHORT DevIODbSetIOTimeAllAttributs( _PDEVIO_PASSPORT psPassport,
									 _DEVIO_DAY_TIME_VALUE sDayTime,
									 _DEVIO_STATUS sStatut,
									 _PDEVIO_STATE pusState,
									 _DEVIO_TIME sTime )
{
USHORT usErreur = DEVIO_OK;

	// mise à jour des statuts

	// Statut du canal de communication
	if(psPassport->psBoard)
		DevIODbSetBoardStatut(psPassport->psBoard->sHeader.aucName,
								psPassport->ulNumBoard,sStatut.usBoard);

	if(psPassport->psChannelInterface)
		DevIODbSetChannelInterfaceStatut(psPassport->psChannelInterface->sHeader.aucName,
											psPassport->ulNumChannelInterface,sStatut.usBoard);
	if(psPassport->psChannel)
		DevIODbSetChannelStatut(psPassport->psChannel->sHeader.aucName,
									psPassport->ulNumChannel,sStatut.usChannel, "" );

	// statut de l'interface logiciel équipement.
	if(psPassport->psEquipmentInterface)
		DevIODbSetInterfaceEqStatut(psPassport->psEquipmentInterface->sHeader.aucName,
					psPassport->ulNumEquipmentInterface,sStatut.usEquipmentInterface);
	// statut de l'équipement
	if(psPassport->psEquipment)
		DevIODbSetEquipementStatut(psPassport->psEquipment->sHeader.aucName,
					psPassport->ulNumEquipment,sStatut.usEquipment);

	// on met à jour l'E/S
	DevIODbSetIoTime( psPassport, sDayTime, pusState, sTime );
		
return(usErreur);
}

USHORT DevIODbSetIOFileAllAttributs(_PDEVIO_PASSPORT	psPassport,
					_DEVIO_FILE_ATTRIBUTS sFileAttributs,_DEVIO_STATUS sStatut,_DEVIO_STATE usState,
					 _DEVIO_TIME sTime)
{
USHORT usErreur = DEVIO_OK;

	// mise à jour des statuts

	// Statut du canal de communication
	if(psPassport->psBoard)
		DevIODbSetBoardStatut(psPassport->psBoard->sHeader.aucName,
								psPassport->ulNumBoard,sStatut.usBoard);

	if(psPassport->psChannelInterface)
		DevIODbSetChannelInterfaceStatut(psPassport->psChannelInterface->sHeader.aucName,
											psPassport->ulNumChannelInterface,sStatut.usBoard);
	if(psPassport->psChannel)
		DevIODbSetChannelStatut(psPassport->psChannel->sHeader.aucName,
									psPassport->ulNumChannel,sStatut.usChannel, "" );

	// statut de l'interface logiciel équipement.
	if(psPassport->psEquipmentInterface)
		DevIODbSetInterfaceEqStatut(psPassport->psEquipmentInterface->sHeader.aucName,
					psPassport->ulNumEquipmentInterface,sStatut.usEquipmentInterface);
	// statut de l'équipement
	if(psPassport->psEquipment)
		DevIODbSetEquipementStatut(psPassport->psEquipment->sHeader.aucName,
					psPassport->ulNumEquipment,sStatut.usEquipment);

	// on met à jour l'E/S
	DevIODbSetIoFile(psPassport,sFileAttributs,usState,sTime);
		
return(usErreur);
}


USHORT DevIODbSetIOHistoAllAttributs(_PDEVIO_PASSPORT	psPassport,
					_DEVIO_HISTORICAL_ATTRIBUTS sHistoAttributs,_DEVIO_STATUS sStatut,_DEVIO_STATE usState,
					 _DEVIO_TIME sTime)
{
USHORT usErreur = DEVIO_OK;

	// mise à jour des statuts

	// Statut du canal de communication
	if(psPassport->psBoard)
		DevIODbSetBoardStatut(psPassport->psBoard->sHeader.aucName,
								psPassport->ulNumBoard,sStatut.usBoard);

	if(psPassport->psChannelInterface)
		DevIODbSetChannelInterfaceStatut(psPassport->psChannelInterface->sHeader.aucName,
											psPassport->ulNumChannelInterface,sStatut.usBoard);
	if(psPassport->psChannel)
		DevIODbSetChannelStatut(psPassport->psChannel->sHeader.aucName,
									psPassport->ulNumChannel,sStatut.usChannel, "" );

	// statut de l'interface logiciel équipement.
	if(psPassport->psEquipmentInterface)
		DevIODbSetInterfaceEqStatut(psPassport->psEquipmentInterface->sHeader.aucName,
					psPassport->ulNumEquipmentInterface,sStatut.usEquipmentInterface);
	// statut de l'équipement
	if(psPassport->psEquipment)
		DevIODbSetEquipementStatut(psPassport->psEquipment->sHeader.aucName,
					psPassport->ulNumEquipment,sStatut.usEquipment);

	// on met à jour l'E/S
	DevIODbSetIoHistorical(psPassport,sHistoAttributs,usState,sTime);
		
return(usErreur);
}

USHORT DevIODbSetIOCtrlAllAttributs(_DEVIO_CLIENT_HANDLE hClientHandle,
					_PDEVIO_PASSPORT	psPassport,
					_DEVIO_IOCTRL sIOCtrl,
					_DEVIO_STATUS sStatut,_DEVIO_STATE usState,
					 _DEVIO_TIME sTime)
{
USHORT usErreur = DEVIO_OK;

	// mise à jour des statuts

	if( (psPassport->psEquipment != NULL) || (psPassport->psEquipmentInterface != NULL) ||
		(psPassport->psBoard) || (psPassport->psChannelInterface) ||
			(psPassport->psChannel)  )
		
	{
		// Statut du canal de communication
		if(psPassport->psBoard)
			DevIODbSetBoardStatut(psPassport->psBoard->sHeader.aucName,
									psPassport->ulNumBoard,sStatut.usBoard);

		if(psPassport->psChannelInterface)
			DevIODbSetChannelInterfaceStatut(psPassport->psChannelInterface->sHeader.aucName,
												psPassport->ulNumChannelInterface,sStatut.usBoard);
		if(psPassport->psChannel)
			DevIODbSetChannelStatut(psPassport->psChannel->sHeader.aucName,
										psPassport->ulNumChannel,sStatut.usChannel, "" );

		// statut de l'interface logiciel équipement.
		if(psPassport->psEquipmentInterface)
			DevIODbSetInterfaceEqStatut(psPassport->psEquipmentInterface->sHeader.aucName,
						psPassport->ulNumEquipmentInterface,sStatut.usEquipmentInterface);
		// statut de l'équipement
		if(psPassport->psEquipment)
			DevIODbSetEquipementStatut(psPassport->psEquipment->sHeader.aucName,
						psPassport->ulNumEquipment,sStatut.usEquipment);
	}

	DevIODbSetIoCtrl(hClientHandle,psPassport,sIOCtrl,usState,sTime);
	
return(usErreur);
}

/*********************************************************************/
//
//   FONCTION: DevioInitAlgoData	
//
//   COMMENTAIRES: Initialisation de l'extension d'une info pour un algo
//
//   PARAMETRES: Handle de l'info
//				 Indice de l'algo
//				 Taille des paramètres
//				 Paramètres de l'algo
//
//   CODE DE RETOUR: Erreurs rencontrées.
//
//*********************************************************************/
USHORT DevioInitAlgoData( _DEVIO_OBJECT_HANDLE hHandle,
							USHORT	usAlgoID,
							PVOID	pvExtension)
{
USHORT		usErreur = DEVIO_OK;
_DEVIO_ID	sDevIOId;
PS_ALGO_EXT	psAlgoExt;

	// Récupération de l'identité de l'info
	usErreur = DevIOGetIdentity(NULL,hHandle,&sDevIOId);
	if( !usErreur )
	{
		psAlgoExt = MemAlloc( sizeof( S_ALGO_EXT ) );
		psAlgoExt->usIDAlgo = usAlgoID;
		psAlgoExt->pvParam = pvExtension;

		// Ajout des données en extension de l'information
		usErreur = DevIOAddExtension( NULL, hHandle, DEVIO_UNSIGNIFIANT_S, 
										DEVIO_REFERENCE_EXTENSION_ALGORITHM,
										(PVOID)psAlgoExt );
	}

return usErreur;
}


VOID DevIOSetEquipementIOCTRLState(_PDEVIO_EQUIPMENT psEquipment,
								   enum e_DEVIO_IOType usDevioObjectType,USHORT usState,USHORT usAcces)
{
BOOL bComplete = TRUE ;

	if(psEquipment)
	{
		switch(usState)
		{
		case DEVIO_NO_OK:
		case DEVIO_BUSY:
		case DEVIO_WAIT_INIT:
		case DEVIO_ERROR_LOAD:
		case DEVIO_NOT_SUPPORTED:
		case DEVIO_SYSTEM_ERROR:
		case DEVIO_ILLEGAL:
		case DEVIO_TOO_SMALL:
//ED le 15/01/2008	On considère que les Historiques ne sont pas en erreur, lorqu'il n'y en a pas...	case DEVIO_NO_DATA:
		case DEVIO_NOT_FOUND:
		case DEVIO_BAD_PARAMETERS:
		case DEVIO_BAD_OBJECT:
		case DEVIO_BAD_CONFIG:
		case DEVIO_DISCONNECTION:
		case DEVIO_CONNECTION:
		case DEVIO_MAX_ECHANGES:
		case DEVIO_TIMEOUT_SESSION:
		case DEVIO_TIMEOUT_ACTIVITY:
		case DEVIO_TIMEOUT_RESPONSE:
		case DEVIO_TIMEOUT_BYTE:
		case DEVIO_CHECKSUM_ERROR:
		case DEVIO_NO_BD_REFRESH:
		case DEVIO_EQUIPMENT_DISCONNECTION:		
		case DEVIO_JUNCTION:					
		case DEVIO_OVERRUN_ERROR:				
		case DEVIO_PARITY_ERROR:				
		case DEVIO_FRAMING_ERROR:				
		case DEVIO_DATA_ERROR:					
			bComplete = FALSE ;
			break;
		}

		if (usDevioObjectType == DEVIO_DATA_HISTORICAL)
		{
			if(usAcces != DEVIO_PERIODIC)
			{
				if(bComplete)
				{
					psEquipment->usNumberOfHistoricalsCompleteSinceLastIOCTRL += 1 ;
				}
				else
				{
					psEquipment->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL += 1 ;
				}
			}

			if (psEquipment->usNumberOfHistoricalsCompleteSinceLastIOCTRL != 0 ||
				psEquipment->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL != 0 ||
				psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL != 0)
			{
				DevIOLogMsg("DevIOSetEquipementIOCTRLState",
						"%s : Historicals CompleteSinceLastIOCTRL %lu UnCompleteSinceLastIOCTRL %lu InProcessSinceLastIOCTRL %lu",
											psEquipment->sHeader.aucName,
											psEquipment->usNumberOfHistoricalsCompleteSinceLastIOCTRL,
											psEquipment->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL,
											psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL );
			}

			if( (psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL ==
					(psEquipment->usNumberOfHistoricalsCompleteSinceLastIOCTRL +
					psEquipment->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL))&&
				 psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL != 0 )
			{
				// toute les demandes sont traitées..
				if(psEquipment->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL != 0)
				{
					DevIODbSetIoCtrlEquipment(psEquipment->sHeader.aucName,
										DEVIO_HISTORICAL_DATA_UNCOMPLETE);
				}
				else
				{
					DevIODbSetIoCtrlEquipment(psEquipment->sHeader.aucName,
										DEVIO_HISTORICAL_DATA_COMPLETE);
				}

				psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL  = 0 ;
				psEquipment->usNumberOfHistoricalsCompleteSinceLastIOCTRL   = 0 ;
				psEquipment->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL = 0 ;
			}
			else if(psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL != 0)
			{
				DevIODbSetIoCtrlEquipment(psEquipment->sHeader.aucName,
												DEVIO_BUSY);
			}
			else if(psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL == 0)
			{
				psEquipment->usNumberOfHistoricalsCompleteSinceLastIOCTRL   = 0 ;
				psEquipment->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL = 0 ;
			}

		}
		else if (usDevioObjectType >= DEVIO_BLOC && usDevioObjectType <= DEVIO_DATA_STRING )
		{
			if(usAcces != DEVIO_PERIODIC)
			{
				if(bComplete)
				{
					psEquipment->usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL += 1 ;
				}
				else
				{
					psEquipment->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL += 1 ;
				}
			}

			if (psEquipment->usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL != 0 ||
				psEquipment->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL != 0 ||
				psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL != 0)
			{
				DevIOLogMsg("DevIOSetEquipementIOCTRLState",
						"%s : RealTime CompleteSinceLastIOCTRL %lu UnCompleteSinceLastIOCTRL %lu InProcessSinceLastIOCTRL %lu",
											psEquipment->sHeader.aucName,
											psEquipment->usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL,
											psEquipment->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL,
											psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL );												
			}

			if(	(psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL ==
					(psEquipment->usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL +
					psEquipment->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL))&&
					psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL != 0 )
			{
				// toute les demandes sont traitées..
				if(psEquipment->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL)
				{
					DevIODbSetIoCtrlEquipment(psEquipment->sHeader.aucName,
										DEVIO_REALTIME_DATA_UNCOMPLETE);
				}
				else
				{
					DevIODbSetIoCtrlEquipment(psEquipment->sHeader.aucName,
										DEVIO_REALTIME_DATA_COMPLETE);
				}

				psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL  = 0 ;
				psEquipment->usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL   = 0 ;
				psEquipment->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL = 0 ;
			}
			else if(psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL != 0)
			{
				DevIODbSetIoCtrlEquipment(psEquipment->sHeader.aucName,	DEVIO_BUSY);
			}
			else
			{
				psEquipment->usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL   = 0 ;
				psEquipment->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL = 0 ;
			}
		}
	}
}
