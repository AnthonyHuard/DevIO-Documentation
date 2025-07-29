/////////////////////////////////////////////////////////////////////////////////
// NOM DU FICHIER: DevIOIEHarwellG64.c
//								
//   COMMENTAIRES:				
//
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) LabsElectronic
//
/////////////////////////////////////////////////////////////////////////////////
#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>
#include <sys/timeb.h>

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIEHarwellG64.h"


//Varibles globales
DEVIO_CONTEXT DevIoContext;		// contexte de l'interface.
BOOL		  bInitReception = FALSE;
HANDLE	G_hThreadReception = NULL;
DWORD	G_dwThreadReception;
BYTE    bMessageNumber=0;

PDEVIO_CHANNEL_G64 pCtxChannelG64;  //contexte des voix de communication
USHORT		G_NumberOfChannelG64;	//nombre de contexte par voix

extern VOID DevIOG64DepileAllRequest(PDEVIO_CHANNEL_G64       pCtxChG64);

extern VOID	InitAutomates(USHORT	usCmp );


VOID MyAutomateAMoi(PDEVIO_CHANNEL_G64 psContextChannel, INT iEvt)
{
	CHAR	szNomMutexAutomate[MAX_PATH];
	

	// POUR PROTEGER L'AUTOMATE D'UN contexte

	// Creation d'un Mutex de protection si pas déjà fait;
	if(psContextChannel->hMutexAutomate==0)
	{
		sprintf(szNomMutexAutomate,"MUTEX_AUTOMATE_%s_%s",psContextChannel->aucChannelAddress,psContextChannel->aucEquipmentCallAddress);
		psContextChannel->hMutexAutomate = CreateMutex(NULL,FALSE,szNomMutexAutomate);
	}

	// Attente bloquante du MUTEX
	WaitForSingleObject(psContextChannel->hMutexAutomate,INFINITE );

	// Appel de l'automate
	DevIOStateMachineRun(&(psContextChannel->hStateMachine),iEvt);

	// Relache du MUTEX
	ReleaseMutex(psContextChannel->hMutexAutomate);



	
}



USHORT FoundCtxChannelG64(PSZ pszChannelAddress,PSZ pszEquipmentCallAddress,PUSHORT pusIndex)
{
	USHORT usErreur = DEVIO_NOT_FOUND;
	USHORT usCmp;
	for(usCmp=0;usCmp<G_NumberOfChannelG64;usCmp++)
	{
		if(	(strcmp(pCtxChannelG64[usCmp].aucChannelAddress,pszChannelAddress)==0)&&
			(strcmp(pCtxChannelG64[usCmp].aucEquipmentCallAddress,pszEquipmentCallAddress)==0)	)
		{	
					usErreur = DEVIO_OK;
					break;
		}
	}
	*pusIndex = usCmp;

	return(usErreur);
}

VOID G64HandlerTimer(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
	//timeout de reception
	PDEVIO_CHANNEL_G64 pCtxChG64;

	pCtxChG64 = (PDEVIO_CHANNEL_G64) pvCtxtTimer;
	
	pCtxChG64->usRetry++;

	DevIOScreenMsg(DEVIO_SCR_RED,"TIMEOUT");

	if(pCtxChG64->usRetry <= pCtxChG64->usMaxRetry)
	{
		//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_TIMEOUT_RESPONSE);
		MyAutomateAMoi(pCtxChG64,EVT_TIMEOUT_RESPONSE);
	}
	else
	{
		pCtxChG64->usErrorReceive =  DEVIO_TIMEOUT_RESPONSE;
		//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_MAX_REPRISE);
		MyAutomateAMoi(pCtxChG64,EVT_MAX_REPRISE);
	}


}


USHORT GetCrc(PUCHAR pszBuffer,INT count)
{
	USHORT code;
	USHORT crc;

	crc = 0;
	while(count--)
	{
		code = (crc >> 8) &0xff;
		code ^= (*pszBuffer++ & 0xff);

		code ^= code >> 4;

		crc <<= 8;

		crc ^= code;
		code <<= 5;
		crc ^= code;
		code <<= 7;
		crc ^= code;

	}
	return crc;
}



VOID G64AnalyseTrame(PDEVIO_CHANNEL_G64 psContextChannel)
{
//USHORT usCRC;

	//DevIOTimerStop(psContextChannel->usIdxTimer);
		
	if(psContextChannel->usLenTrameReceive >= MIN_CAR_TRAME)
	{
		if(	(	strncmp(&psContextChannel->aucTrameReceive[OFFSET_SOURCE],psContextChannel->aucDestin,4)==0)||
			(	strncmp(&psContextChannel->aucTrameReceive[OFFSET_SOURCE],ADD_RESP_DEFAULT,4)			==0)		)
		{
			if(	strncmp(&psContextChannel->aucTrameReceive[OFFSET_DESTIN],psContextChannel->aucSource,4)==0)
			{
				//la trame est pour nous!
				if(psContextChannel->aucTrameReceive[OFFSET_MNO] == (psContextChannel->byMNo))
				{
					//c'est la reponse à notre question
					/*usCRC = (USHORT) ((psContextChannel->aucTrameReceive[(psContextChannel->usLenTrameReceive-3)] * 256)+psContextChannel->aucTrameReceive[(psContextChannel->usLenTrameReceive-2)]);
					if(usCRC == GetCrc(psContextChannel->aucTrameReceive,(psContextChannel->usLenTrameReceive-3)))
					{*/
						psContextChannel->usErrorReceive =  DEVIO_OK;
						//DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVT_RESPONSE);
						MyAutomateAMoi(psContextChannel,EVT_RESPONSE);

					/*}
					else
					{
						//checksum error
						// mémoriser cette erreur si aucune erreur précédente durant la session de com
						psContextChannel->usErrorReceive =  DEVIO_CHECKSUM_ERROR;
						DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVT_MAX_REPRISE);
					}*/
				}
				else
				{
					// ce n'est pas le bon message
					// mémoriser cette erreur si aucune erreur précédente durant la session de com
					psContextChannel->usErrorReceive =  DEVIO_FRAMING_ERROR;
					//DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVT_MAX_REPRISE);
					//MyAutomateAMoi(psContextChannel,EVT_MAX_REPRISE);
					psContextChannel->usRetry++;
					if(psContextChannel->usRetry <= psContextChannel->usMaxRetry)
					{
						//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_TIMEOUT_RESPONSE);
						MyAutomateAMoi(psContextChannel,EVT_TIMEOUT_RESPONSE);
					}
					else
					{
						//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_MAX_REPRISE);
						MyAutomateAMoi(psContextChannel,EVT_MAX_REPRISE);
					}
				}

			}
			else
			{
				// c'est pas pour nous
				// mémoriser cette erreur si aucune erreur précédente durant la session de com
				psContextChannel->usErrorReceive =  DEVIO_AUTHENTICATION_FAILURE;
				//DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVT_MAX_REPRISE);
				//MyAutomateAMoi(psContextChannel,EVT_MAX_REPRISE);
				psContextChannel->usRetry++;
				if(psContextChannel->usRetry <= psContextChannel->usMaxRetry)
				{
					//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_TIMEOUT_RESPONSE);
					MyAutomateAMoi(psContextChannel,EVT_TIMEOUT_RESPONSE);
				}
				else
				{
					//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_MAX_REPRISE);
					MyAutomateAMoi(psContextChannel,EVT_MAX_REPRISE);
				}
			}
		}
		else
		{
			// C'est pas pour nous
			// mémoriser cette erreur si aucune erreur précédente durant la session de com
			psContextChannel->usErrorReceive =  DEVIO_AUTHENTICATION_FAILURE;
			//DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVT_MAX_REPRISE);
			//MyAutomateAMoi(psContextChannel,EVT_MAX_REPRISE);
			psContextChannel->usRetry++;
			if(psContextChannel->usRetry <= psContextChannel->usMaxRetry)
			{
				//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_TIMEOUT_RESPONSE);
				MyAutomateAMoi(psContextChannel,EVT_TIMEOUT_RESPONSE);
			}
			else
			{
				//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_MAX_REPRISE);
				MyAutomateAMoi(psContextChannel,EVT_MAX_REPRISE);
			}
		}

	}
	else
	{
		// Caractére incorrect
		// mémoriser cette erreur si aucune erreur précédente durant la session de com
		psContextChannel->usErrorReceive =  DEVIO_TOO_SMALL;
		//DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVT_MAX_REPRISE);
		//MyAutomateAMoi(psContextChannel,EVT_MAX_REPRISE);
		psContextChannel->usRetry++;
		if(psContextChannel->usRetry <= psContextChannel->usMaxRetry)
		{
			//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_TIMEOUT_RESPONSE);
			MyAutomateAMoi(psContextChannel,EVT_TIMEOUT_RESPONSE);
		}
		else
		{
			//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_MAX_REPRISE);
			MyAutomateAMoi(psContextChannel,EVT_MAX_REPRISE);
		}
	}

}
//analyse de la trame en reception
VOID G64ProcessReceiveData(PDEVIO_CHANNEL_G64 psContextChannel,PDEVIO_SRV_SEND psReceiveData)
{
	USHORT usCRC;
	ULONG ulCmp=0;
	//  reception de carractère	
	while(  ulCmp < psReceiveData->ulNumberOfByte )
	{
		if(psContextChannel->usLenTrameReceive == 0)
		{
			switch(psReceiveData->abyFrame[ulCmp])
			{
				case ST:
					
					psContextChannel->aucTrameReceive[psContextChannel->usLenTrameReceive] = 
					psReceiveData->abyFrame[ulCmp];
					psContextChannel->usLenTrameReceive++;
				break;
			}
		}
		else if(psContextChannel->usLenTrameReceive)
		{
			psContextChannel->aucTrameReceive[psContextChannel->usLenTrameReceive] = 
			psReceiveData->abyFrame[ulCmp];
			psContextChannel->usLenTrameReceive++;
			switch(psReceiveData->abyFrame[ulCmp])
			{
				case END:
					if(psContextChannel->usLenTrameReceive >= MIN_CAR_TRAME)
					{
						//on a bien la fin de trame?
						usCRC = (USHORT) ((psContextChannel->aucTrameReceive[(psContextChannel->usLenTrameReceive-3)] * 256)+psContextChannel->aucTrameReceive[(psContextChannel->usLenTrameReceive-2)]);
						if(usCRC == GetCrc(psContextChannel->aucTrameReceive,(psContextChannel->usLenTrameReceive-3)))
						{
							G64AnalyseTrame(psContextChannel);
						}
					}
				break;
			}

		}
		ulCmp++;
	}
}

VOID ReceiveAnswerChannel(PSZ pszChannelInterfaceName,PDEVIO_SRV_SEND psReceiveData)
{
USHORT usCarTrame = 0;
USHORT usErreur;
USHORT usIndex;	

DEVIO_SRV_STATUS sSrvStatus;
//DEVIO_SRV_CNX sReqCnxDcnx;

	usErreur = FoundCtxChannelG64(psReceiveData->aucChannelAddress,psReceiveData->aucEquipmentCallAddress,&usIndex);
	if(!usErreur)
	{
			if(psReceiveData->sStatus.usEquipment == DEVIO_DISCONNECTION)
			{

				pCtxChannelG64[usIndex].bLogon = FALSE;
				DevIOG64DepileAllRequest(&pCtxChannelG64[usIndex]);
				/*memset(&sReqCnxDcnx,0,sizeof(sReqCnxDcnx));

				strcpy(sReqCnxDcnx.sChannelInterface.sHeader.aucName,pszChannelInterfaceName);
				strcpy(sReqCnxDcnx.sChannel.sHeader.aucName,psReceiveData->aucChannelAddress);
				sReqCnxDcnx.hEquipmentHandle = pCtxChannelG64[usIndex].hEquipmentHandle;
				strcpy(sReqCnxDcnx.aucEquipmentCallAddress,psReceiveData->aucEquipmentCallAddress);*/

				pCtxChannelG64[usIndex].pUnsolDcnx->sIoCtrl.usFunction = DEVIO_DCNX_UNSOLLICITED;
				pCtxChannelG64[usIndex].pUnsolDcnx->sHeader.sStatus.usChannel = psReceiveData->sStatus.usChannel;
				pCtxChannelG64[usIndex].pUnsolDcnx->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
				//sReqCnxDcnx.sHeader.sStatus.usChannel = psReceiveData->sStatus.usChannel;
				//sReqCnxDcnx.sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;

				usErreur = DevIOReqSend(DevIoContext.aucServerName,DEVIO_RID_EQUIPMENT,pCtxChannelG64[usIndex].pUnsolDcnx,sizeof(*(pCtxChannelG64[usIndex].pUnsolDcnx)),
							DEVIO_PRIORITY_HIGHT);
			
		
				// identité de l'objet pour le serveur
				sSrvStatus.sObjectId.hObjectHandle	= pCtxChannelG64[usIndex].hEquipmentHandle;
				sSrvStatus.sObjectId.usObjectType	= DEVIO_EQUIPMENT ;

				strcpy(sSrvStatus.sObjectId.aucName,""); //	strcpy(sSrvStatus.sObjectId.aucName,pszNameEquipment);
	
				sSrvStatus.sStatus.usEquipment = DEVIO_DISCONNECTION ;
				// acquittement du service 
				DevIOReqSend(DevIoContext.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_HIGHT);
			}
			else
			{
				switch(psReceiveData->sStatus.usChannel)
				{
				case DEVIO_OK:
						// on a reçu des données.. attention ! c'est asynchrone, la trame n'est
						// pas forcément complète, comme il peut y avoir des "parasite" en modem...
						G64ProcessReceiveData(&pCtxChannelG64[usIndex],psReceiveData);
						break;
					case DEVIO_OVERRUN_ERROR ://LNK_OVERRUN_ERROR	:
						pCtxChannelG64[usIndex].usErrorReceive = DEVIO_OVERRUN_ERROR;

						//DevIOStateMachineRun(&(pCtxChannelG64[usIndex].hStateMachine),EVT_MAX_REPRISE);
						//MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_MAX_REPRISE);
						pCtxChannelG64[usIndex].usRetry++;
						if(pCtxChannelG64[usIndex].usRetry <= pCtxChannelG64[usIndex].usMaxRetry)
						{
							//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_TIMEOUT_RESPONSE);
							MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_TIMEOUT_RESPONSE);
						}
						else
						{
							//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_MAX_REPRISE);
							MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_MAX_REPRISE);
						}
						// Scc saturé en réception
						break;
					case DEVIO_PARITY_ERROR  ://LNK_PARITY_ERROR   :
						// Erreur de parité
						pCtxChannelG64[usIndex].usErrorReceive = DEVIO_PARITY_ERROR ;
						
						//DevIOStateMachineRun(&(pCtxChannelG64[usIndex].hStateMachine),EVT_MAX_REPRISE);
						//MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_MAX_REPRISE);
						pCtxChannelG64[usIndex].usRetry++;
						if(pCtxChannelG64[usIndex].usRetry <= pCtxChannelG64[usIndex].usMaxRetry)
						{
							//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_TIMEOUT_RESPONSE);
							MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_TIMEOUT_RESPONSE);
						}
						else
						{
							//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_MAX_REPRISE);
							MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_MAX_REPRISE);
						}
						break;
					case DEVIO_FRAMING_ERROR ://LNK_FRAMING_ERROR	:
						// Caractére incorrect
						// mémoriser cette erreur si aucune erreur précédente durant la session de com
						pCtxChannelG64[usIndex].usErrorReceive =  DEVIO_FRAMING_ERROR;

						//DevIOStateMachineRun(&(pCtxChannelG64[usIndex].hStateMachine),EVT_MAX_REPRISE);
						//MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_MAX_REPRISE);
						pCtxChannelG64[usIndex].usRetry++;
						if(pCtxChannelG64[usIndex].usRetry <= pCtxChannelG64[usIndex].usMaxRetry)
						{
							//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_TIMEOUT_RESPONSE);
							MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_TIMEOUT_RESPONSE);
						}
						else
						{
							//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_MAX_REPRISE);
							MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_MAX_REPRISE);
						}
						break;
					case  DEVIO_CONNECTION   ://LNK_CONNECT:
						//connexion sortante
						// on signale la connexion
						break;
					case  DEVIO_EQUIPMENT_CONNECTION://LNK_CONNECT_IN:
						//connexion entrante
						// on signale la connexion
						break;
					case DEVIO_DISCONNECTION:
							DevIOG64DepileAllRequest(&pCtxChannelG64[usIndex]);
							DevIOReqUnsollicitedCall(    DevIoContext.aucServerName,
										 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										 pszChannelInterfaceName,
										 psReceiveData->aucChannelAddress,
										 psReceiveData->aucEquipmentCallAddress);
						break;
						
					case DEVIO_ACCES_DENIED:
					case DEVIO_NO_CARRIER:
					case DEVIO_LINE_BUSY:
					case DEVIO_NOT_READY:
					case DEVIO_HARDWARE_FAILURE :
							// erreur de connexion.
							pCtxChannelG64[usIndex].usErrorReceive =  DEVIO_EQUIPMENT_DISCONNECTION;
				
							//DevIOStateMachineRun(&(pCtxChannelG64[usIndex].hStateMachine),EVT_MAX_REPRISE);
							//MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_MAX_REPRISE);
							pCtxChannelG64[usIndex].usRetry++;
						if(pCtxChannelG64[usIndex].usRetry <= pCtxChannelG64[usIndex].usMaxRetry)
						{
							//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_TIMEOUT_RESPONSE);
							MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_TIMEOUT_RESPONSE);
						}
						else
						{
							//DevIOStateMachineRun(&(pCtxChG64->hStateMachine),EVT_MAX_REPRISE);
							MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_MAX_REPRISE);
						}
						break;
					default :            
						
						break;
				}
			}
	}

/*	psContextChannel = UTWGetContextChannel(pszChannelInterfaceName,
									psReceiveData->aucChannelAddress);

	if(psContextChannel)
	{
		usErreur = DosSemRequest(psContextChannel->hSemSynchroSendReceive,
									WAIT_MUTEX_INFINI);
		if(!usErreur)
		{
			switch(psReceiveData->sStatus.usChannel)
			{
			case DEVIO_OK:
					// on a reçu des données.. attention ! c'est asynchrone, la trame n'est
					// pas forcément complète, comme il peut y avoir des "parasite" en modem...
					UTWProcessReceiveData(psContextChannel,psReceiveData);
					break;
				case DEVIO_OVERRUN_ERROR ://LNK_OVERRUN_ERROR	:
					DEVIO_OVERRUN_ERROR;
					UTWComError(psContextChannel, DEVIO_OVERRUN_ERROR) ;

					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_LPDU_ERROR);
					// Scc saturé en réception
					break;
				case DEVIO_PARITY_ERROR  ://LNK_PARITY_ERROR   :
					// Erreur de parité
					DEVIO_PARITY_ERROR ;
					// mémoriser cette erreur si aucune erreur précédente durant la session de com
					UTWComError(psContextChannel, DEVIO_PARITY_ERROR) ;

					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_LPDU_ERROR);
					break;
				case DEVIO_FRAMING_ERROR ://LNK_FRAMING_ERROR	:
					// Caractére incorrect
					// mémoriser cette erreur si aucune erreur précédente durant la session de com
					UTWComError(psContextChannel, DEVIO_FRAMING_ERROR) ;

					DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_LPDU_ERROR);
					break;
				case  DEVIO_CONNECTION   ://LNK_CONNECT:
					//connexion sortante
					// on signale la connexion
					break;
				case  DEVIO_EQUIPMENT_CONNECTION://LNK_CONNECT_IN:
					//connexion entrante
					// on signale la connexion
					break;
					
				case DEVIO_ACCES_DENIED:
				case DEVIO_NO_CARRIER:
				case DEVIO_DISCONNECTION:
				case DEVIO_LINE_BUSY:
				case DEVIO_NOT_READY:
				case DEVIO_HARDWARE_FAILURE :
						// erreur de connexion.
						UTWComError(psContextChannel, DEVIO_EQUIPMENT_DISCONNECTION );
			
						DevIOStateMachineRun(&(psContextChannel->hStateMachine),EVTS_DISCONNECT);
					break;
				default :            
					
					break;
			}
		
		DosSemClear(psContextChannel->hSemSynchroSendReceive);
		}
	}*/
}

VOID DevIOG64CanalReceive()
{
BOOL bFin = FALSE;
USHORT usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
USHORT usRid;							// identifiant de la requête.
USHORT usLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
ULONG  ulId	;							// Identifiant unique de la requete.	
PVOID  pRequest;						// pointeur sur les requêtes reçues.
PSZ pszName = NULL;						// Nom de la boite d'attente de la reponse du CI

	do
	{
		pszName = DevIOGetNameMbxEvent(DevIoContext.aucInternalName);
		usError = DevIOReqWait(pszName,pszSource,&usRid,&usLength,&usPriority,&ulId,
								DEVIO_REQUEST_WAIT);

		if (usError == DEVIO_OK)
		{					
			// on alloue la taille
			pRequest = DevIOMemAlloc((ULONG)usLength);

			if(pRequest)
			{
				// une requête reçue: on la lit
				usError = DevIOReqReceiveId(pszName,pszSource,&usRid,pRequest,
													&usLength,&usPriority,ulId);						
				if(!usError)
				{
					// on traite la demande.
					switch(usRid)
					{
						case DEVIO_RID_EVENT_CHANNEL :
							//  réception
							ReceiveAnswerChannel(pszSource,pRequest);
							break;

						default:

							break;
					
					}
				}
				DevIOMemFree(pRequest);
			}
		}

	}while( !bFin );
}





USHORT DevIOReadData(USHORT usRid,PDEVIO_SRV_WRITE pReadWriteData,USHORT usLength,USHORT usPriority)
{
USHORT usErreur = DEVIO_OK;
USHORT usIndex;
USHORT usCmp;
struct _timeb sTimePtr ;


	
	usErreur = FoundCtxChannelG64(pReadWriteData->sHeader.aucChannelAddress,pReadWriteData->aucEquipmentCallAddress,&usIndex);
	if(!usErreur)
	{
		pCtxChannelG64[usIndex].pTempRequest = pReadWriteData;
		pCtxChannelG64[usIndex].usTempRid = usRid;
		pCtxChannelG64[usIndex].usTempPriority = usPriority;
		pCtxChannelG64[usIndex].usTempLength = usLength;

	

		//evenement commande Write.
		//DevIOStateMachineRun(&(pCtxChannelG64[usIndex].hStateMachine),EVT_CMD_READ);
		MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_CMD_READ);

	}
	else
	{
		_ftime( &sTimePtr );
		for(usCmp = 0; usCmp < pReadWriteData->usNumberOfData;usCmp++ )
		{
			pReadWriteData->sObject[usCmp].usState = DEVIO_SYSTEM_ERROR;
			// Datation courante			
			pReadWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
			pReadWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
		}
		usErreur = DevIOReqSend(DevIoContext.aucServerName ,usRid,
								pReadWriteData,usLength,DEVIO_PRIORITY_MIDLE_HIGHT);
		// dump de la réponse
		DevIOScreenReq(DEVIO_RESPONSE, usRid,pReadWriteData);
		DevIOMemFree((PCHAR) pReadWriteData);
	}	

return(usErreur);
}
USHORT DevIOWriteData(USHORT usRid,PDEVIO_SRV_WRITE pReadWriteData,USHORT usLength,USHORT usPriority)
{
USHORT usErreur = DEVIO_OK;
USHORT usIndex;
USHORT usCmp;
struct _timeb sTimePtr ;

	

	usErreur = FoundCtxChannelG64(pReadWriteData->sHeader.aucChannelAddress,pReadWriteData->aucEquipmentCallAddress,&usIndex);
	if(!usErreur)
	{
		if(pReadWriteData->sHeader.usAcces == DEVIO_PERIODIC)
			usErreur = DEVIO_NO_BD_REFRESH;

		if(!usErreur)
		{
			pCtxChannelG64[usIndex].pTempRequest = pReadWriteData;
			pCtxChannelG64[usIndex].usTempRid = usRid;
			pCtxChannelG64[usIndex].usTempPriority = usPriority;
			pCtxChannelG64[usIndex].usTempLength = usLength;

		
			//evenement commande Write.
			//DevIOStateMachineRun(&(pCtxChannelG64[usIndex].hStateMachine),EVT_CMD_WRITE);
			MyAutomateAMoi(&pCtxChannelG64[usIndex],EVT_CMD_WRITE);
		}
		else
		{
			pReadWriteData->sHeader.sStatus.usEquipment = pCtxChannelG64[usIndex].usErreurCom;
		}
	}
	else
	{
			usErreur = DEVIO_SYSTEM_ERROR;
	}
	
	
	if(usErreur)
	{
		 
		_ftime( &sTimePtr );
		for(usCmp = 0; usCmp < pReadWriteData->usNumberOfData;usCmp++ )
		{
			pReadWriteData->sObject[usCmp].usState = usErreur;
			// Datation courante			
			pReadWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
			pReadWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
		}
		usErreur = DevIOReqSend(DevIoContext.aucServerName ,usRid,
								pReadWriteData,usLength,DEVIO_PRIORITY_MIDLE_HIGHT);
		// dump de la réponse
		DevIOScreenReq(DEVIO_RESPONSE, usRid,pReadWriteData);
		DevIOMemFree((PCHAR) pReadWriteData);
	}

return(usErreur);
}
/*{

USHORT usErreur = DEVIO_OK;
DWORD  dwError;
INT i;
_DEVIO_TIME  Horo;
CHAR    aucTrame[256];
USHORT	usIndice = 0;
USHORT  usCRC;

	

	

	memset(aucTrame, '\0', 256);
	//On encode la trame
		aucTrame[0] = ST;
		memcpy(&aucTrame[1],SOURCE,4);
		memcpy(&aucTrame[5],DESTIN,4);
		aucTrame[9] = bMessageNumber;
		bMessageNumber++;
		aucTrame[10] = 1;
		aucTrame[11] = 0x08;
		aucTrame[12] = 0x00;
		usCRC = GetCrc(&aucTrame[0],13);
		aucTrame[13] = usCRC/256;
		aucTrame[14] = usCRC%256;
		aucTrame[15] = END;



	usErreur = DevIOLnkSend(pReadWriteData->sHeader.aucChannelInterface, 
						   pReadWriteData->sHeader.aucChannelAddress,
						   "",
						   DEVIO_RID_SEND_WITH_NO_ACK, 16,
						   aucTrame,0L);


	//Le mutex a été débloquer par un etat final de l'automate
	usErreur = DevIOReqSend(DevIoContext.aucServerName ,usRid,
							pReadWriteData,usLength,DEVIO_PRIORITY_MIDLE_HIGHT);
	// dump de la réponse
	DevIOScreenReq(DEVIO_RESPONSE, usRid,pReadWriteData);
	DevIOMemFree((PCHAR) pReadWriteData);
	

return(usErreur);
}
*/
/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIONovella									*
*	 Nom Fonction			: DevIOInterfaceEquipmentInitialisation()		*
*																			*
*****************************************************************************
*																			*
*	 Description  : Initialisation du protocole								*
*																			*
*	 Valeurs de retour :													*
*			Statut : - PROC_OK												*
*	       - DEVIO_ILLEGAL													*
*																			*
*	 paramètres d'appel :                                                   *
*																			*
*	Technilog - Gif Sur Yvette -											*
*																			*
*****F1**********************************************************************
*																			*
*	 Pseudo code de la fonction :											*
*																			*
*****F2*********************************************************************/
USHORT	DevIOInterfaceEquipmentInitialisation(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT usErreur = DEVIO_OK;

	// initialisation du thread de reception
	if(bInitReception == FALSE)
	{
		
		G_hThreadReception = CreateThread( (LPSECURITY_ATTRIBUTES) NULL,
							0, 
							(LPTHREAD_START_ROUTINE)DevIOG64CanalReceive,
							NULL,				// paramètres du thread
							0,	
							&G_dwThreadReception);
		if(G_hThreadReception)
			bInitReception = TRUE;
	}
	// initialisation des statuts en retour
	pInit->sHeader.sStatus.usBoard = DEVIO_OK;
	pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	//On sauvegarde le numéro de l'interface pour les retoure non-sollissité
	DevIoContext.usNumEquipmentInterface = pInit->sHeader.sPassport.usNumEquipmentInterface;






return(usErreur);
}
//
// Fonction de connexion/déconnexion des equipements
//
USHORT DevIOReqCnxDcnx(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment,USHORT usLength)
{
USHORT usErreur = DEVIO_OK ;
USHORT usCmp;
PSZ pszParam;

BOOL   bFound=FALSE;


	// transmettre la demande de connexion / déconnexion à la couche inféreure
	//
	switch(psReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX:
		if(pCtxChannelG64)
		{
			for(usCmp=0;usCmp<G_NumberOfChannelG64;usCmp++)
			{
				if(	(strcmp(pCtxChannelG64[usCmp].aucChannelAddress,psReqEquipment->sHeader.aucChannelAddress)==0)&&
					(strcmp(pCtxChannelG64[usCmp].aucEquipmentCallAddress,psReqEquipment->sEquipment[0].aucEquipmentCallAddress)==0)	)
				{	
					bFound=TRUE;
					pCtxChannelG64[usCmp].bLogon = TRUE;
					break;
				}
			}
		}
		if(bFound == FALSE)
		{
			if(G_NumberOfChannelG64==0)
			{
				G_NumberOfChannelG64++;
				pCtxChannelG64 = (PDEVIO_CHANNEL_G64) DevIOMemAlloc(sizeof(DEVIO_CHANNEL_G64)*MAX_NUMBER_EQUIPEMENT);
				

			}
			else if(G_NumberOfChannelG64<MAX_NUMBER_EQUIPEMENT)
			{
				G_NumberOfChannelG64++;
				//pCtxChannelG64 = (PDEVIO_CHANNEL_G64) DevIOMemReAlloc(pCtxChannelG64,sizeof(DEVIO_CHANNEL_G64)*G_NumberOfChannelG64);			
			}
			else 
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}

			if(!usErreur)
			{
				usCmp = G_NumberOfChannelG64-1;
				memset(&pCtxChannelG64[usCmp],0,sizeof(DEVIO_CHANNEL_G64));
				

				pCtxChannelG64[usCmp].pUnsolDcnx = (PDEVIO_SRV_IOCTRL_EQUIPMENT) DevIOMemAlloc(usLength);
				if(pCtxChannelG64[usCmp].pUnsolDcnx)
					memcpy(pCtxChannelG64[usCmp].pUnsolDcnx,psReqEquipment,usLength),


				pCtxChannelG64[usCmp].hEquipmentHandle = psReqEquipment->sEquipment[0].hHandle;

				sprintf(pCtxChannelG64[usCmp].aucChannelAddress,"%s",
						psReqEquipment->sHeader.aucChannelAddress);	
				sprintf(pCtxChannelG64[usCmp].aucEquipmentCallAddress,"%s",
						psReqEquipment->sEquipment[0].aucEquipmentCallAddress);	

				DevIOListAlloc(&(pCtxChannelG64[usCmp].ulPile),DEVIO_LIST_FIFO);
			
				pCtxChannelG64[usCmp].usMaxRetry = psReqEquipment->sEquipment[0].usMaxRetry;
				pCtxChannelG64[usCmp].ulTimeOut  = psReqEquipment->sEquipment[0].ulTimeOut;
				if(pCtxChannelG64[usCmp].ulTimeOut == 0)
					pCtxChannelG64[usCmp].ulTimeOut = 5000;

				pszParam = strstr(psReqEquipment->sEquipment[0].aucParameters,STR_INTER_SEND);
				if(pszParam)
					pCtxChannelG64[usCmp].iInterSend = atoi(&pszParam[strlen(STR_INTER_SEND)]);
				else
					pCtxChannelG64[usCmp].iInterSend = 0;

				// version B
				// par defaut, sonde de type A
				pCtxChannelG64[usCmp].cSondeType = PROBE_TYPE_A;

				pszParam = strstr (psReqEquipment->sEquipment[0].aucParameters, STR_PROBE_TYPE);
				if (pszParam)
				{
					if (pszParam[strlen(STR_PROBE_TYPE)] == PROBE_TYPE_A)
						pCtxChannelG64[usCmp].cSondeType = PROBE_TYPE_A;
					else if (pszParam[strlen(STR_PROBE_TYPE)] == PROBE_TYPE_B)
						pCtxChannelG64[usCmp].cSondeType = PROBE_TYPE_B;
				}


				// créer un timer pour le timeout de reception
				usErreur = DevIOTimerAlloc(G64HandlerTimer, // fonction appelée sur expiration
								&pCtxChannelG64[usCmp].usIdxTimer, // numéro de timer alloué
								G64_RESOLUTION_TIMER,
								&pCtxChannelG64[usCmp]); // context rappelé lors de l'appel à UTWHandlerTimer

				pCtxChannelG64[usCmp].bLogon = TRUE;

				InitAutomates(usCmp);
			}
	
		}

		if(!usErreur)
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		else
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_SYSTEM_ERROR;

		break;
	case DEVIO_DISCNX:
		for(usCmp=0;usCmp<G_NumberOfChannelG64;usCmp++)
		{
			if(	(strcmp(pCtxChannelG64[usCmp].aucChannelAddress,psReqEquipment->sHeader.aucChannelAddress)==0)&&
					(strcmp(pCtxChannelG64[usCmp].aucEquipmentCallAddress,psReqEquipment->sEquipment[0].aucEquipmentCallAddress)==0)	)
			{	
				bFound=TRUE;
				break;
			}
		}
		if(bFound)
		{
			pCtxChannelG64[usCmp].bLogon = FALSE;
			DevIOG64DepileAllRequest(&pCtxChannelG64[usCmp]);
		}
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

		break;
	}

return(usErreur);
}
//----------------------------------------------------------------------------
//    FONCTION :
//       main
//
//    DESCRIPTION : point d'entrée du programme
//
//    PARAMETRES: argument reçue nom du module ,nom du seveur..
//
//    CODE DE RETOUR :
//
//
//  Technilog Gif-sur-Yvette :
//----------------------------------------------------------------------------
VOID main(INT Argc,CHAR *Argv[] )
{
USHORT usCmp =0 ;
USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : simul pas d'arguments
UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
USHORT usRid;							// identifiant de la requête.
USHORT usLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
ULONG  ulId	;							// Identifiant unique de la requete.	
PVOID  pRequest;						// pointeur sur les requêtes reçues.
// Version de l'IE BALLUFF
PSZ pszUTWVersion = "V5.09.a"; 
BOOL	bInit =FALSE;

	

	DevIOScreenSet(TRUE); // à l'init on force l'affichage
	// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
	// client (qui est généralement le serveur OPC/DDE).
	//Beep(500,10000);
	while(usCmp < Argc)
	{
		if(stricmp(Argv[usCmp],"-SERVER")==0)
		{
			// les interfaces reçoivent en argument le nom du serveur
			// Ce nom doit être mémorisé.
			strcpy(DevIoContext.aucServerName,Argv[usCmp+1]);
			

			usCmp += 1 ;
			//Beep(200,1000);
		}

		if(stricmp(Argv[usCmp],"-NAME")==0)
		{
			// les interfaces reçoivent en argument leur nom (spécifié dans la DB
			// en configuration par l'utilisateur).
			// Ce nom doit être mémorisé.
			strcpy(DevIoContext.aucInternalName,Argv[usCmp+1]);

			// il faut s'enregistre dans DEVIO.
			usError = DevIOOpen(DevIoContext.aucInternalName,DevIoContext.aucServerName);
			
			usCmp += 1 ;
			//Beep(200,1000);
		}

		if(stricmp(Argv[usCmp],"-HANDLE")==0)
		{
			// les interfaces reçoivent en argument leur handle, pour information
			// Mémorisation facultative
			DevIoContext.hHandle = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
			//Beep(200,1000);
		}

		if(stricmp(Argv[usCmp],"-NUMBER")==0)
		{
			// les interfaces reçoivent en argument leur indexe dans le type 
			// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
			DevIoContext.usInterfaceNumber = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
			//Beep(200,1000);
		}
	usCmp += 1 ;	
	}

 	//  version 
	DevIOScreenMsg(DEVIO_SCR_RED,"(c) TECHNILOG 1999-2004 HARWELL G64 %s",pszUTWVersion);
 	DevIOScreenMsg(DEVIO_SCR_RED,"\n <%s> - H(%lu) Server DevIO Connection %s \n",
						DevIoContext.aucInternalName,
						DevIoContext.hHandle,DevIOStatus2Text(usError));

	
	if(!usError)
	{

		do{
				
			// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
			usError = DevIOReqWait(DevIoContext.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
			if(usError == DEVIO_OK)
			{
				// on alloue la taille
				pRequest = DevIOMemAlloc((ULONG)usLength);

				if(pRequest)
				{
					// une requête reçue: on la lit
					usError = DevIOReqReceiveId(DevIoContext.aucInternalName,
														pszSource,&usRid,pRequest,
														&usLength,&usPriority,ulId);
				
					if(!usError)
					{
						// on traite la demande.
						switch(usRid)
						{
						case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
							// initialisation de l'interface equipement
							DevIOInterfaceEquipmentInitialisation(pRequest);
							// l'initialisation est séquentielle : on émet le compte rendu
							DevIOReqSend(DevIoContext.aucServerName,usRid,pRequest,
											usLength,usPriority);
							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
							DevIOMemFree(pRequest);
							//on a eu l'initialisation de l'automate
							bInit = TRUE;

							break;
						case DEVIO_RID_EQUIPMENT:	// commande de connexion logique équipement
							//cnx automatique de l'équipement dans le serveur
							
							DevIOReqCnxDcnx(pRequest,usLength);
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
							DevIOReqSend(DevIoContext.aucServerName,//cf RID_READ ??
											usRid,pRequest,usLength,usPriority);
							DevIOMemFree(pRequest);
							break;
						case DEVIO_RID_READ :
							
							DevIOReadData(usRid,pRequest,usLength,usPriority);
							break ;
						case DEVIO_RID_WRITE :
							DevIOScreenReq(DEVIO_REQUEST,usRid,pRequest);
							DevIOWriteData(usRid,pRequest,usLength,usPriority);
							break ;
						case DEVIO_RID_FILE:			
							break ;	
						case DEVIO_RID_STOP :
							// arret de DevIO
							usError = DEVIO_NO_OK;
							// On émet le compte rendu en retournant la requête complète
							DevIOReqSend(DevIoContext.aucServerName,
											usRid,pRequest,usLength,usPriority);
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
							DevIOMemFree(pRequest);
							break;

						default :
							// la demande est inconnue : on signale l'erreur dans le statut
							break;
						}

					
					}
					
					
				}
			}

		}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

		// on se désenregistre de DEVIO.
		DevIOClose();
	}
}