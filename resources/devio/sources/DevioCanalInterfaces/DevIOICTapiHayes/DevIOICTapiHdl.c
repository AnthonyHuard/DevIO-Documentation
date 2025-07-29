
/******************************************************************************/
//
// NOM DU FICHIER: DevIOICTapiHdl.C			
//								
//   COMMENTAIRES:				
//
//	Interface Canal TAPI DEVIO
//
//	Gestion des messages d'indications issus de TAPI
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	DevIOApi, DevIOKit, ServNT
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette - E.DECKE - 03/06/03
//	Produit déposé APP
//
/******************************************************************************/
#include <windows.h>	      
#include <tapi.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOICTapi.h"

VOID TapiGetCallNumber(DWORD       hDevice)
{
	LPLINECALLINFO lpCallInfo;
	LONG lRet;
	DWORD dwNeededSize;
	
	lpCallInfo = (LPLINECALLINFO)DevIOMemAlloc(sizeof(LINECALLINFO)); 
	if(lpCallInfo)
	{
		memset(lpCallInfo,0,sizeof(LINECALLINFO));
		lpCallInfo->dwTotalSize = sizeof(LINECALLINFO);

		do
		{
			lRet = lineGetCallInfo(hDevice, lpCallInfo);
			
			// Si LINEERR_STRUCTURETOOSMALL c'est qu'on n'a pas alloué assez
			// pour pouvoir recevoir la taille définitive
			if ( ( lRet == LINEERR_STRUCTURETOOSMALL || lRet == NO_ERROR ) && lpCallInfo->dwNeededSize > lpCallInfo->dwUsedSize )
			{
				lRet = LINEERR_STRUCTURETOOSMALL;
				dwNeededSize = lpCallInfo->dwNeededSize;

				lpCallInfo = (LPLINECALLINFO)DevIOMemReAlloc(lpCallInfo, dwNeededSize) ;
		
				if(lpCallInfo)
				{
					lpCallInfo->dwTotalSize = dwNeededSize;
				}
				else
				{
					DevIOAnalyserMsg("lineGetCallInfo To late !! %lu",dwNeededSize);
					break;
				}
			}

		}while((lRet == LINEERR_STRUCTURETOOSMALL)||(lpCallInfo == 0));

		if(lRet == NO_ERROR)
		{
			PBYTE pbCallInfo;
			pbCallInfo = (PCHAR) lpCallInfo;
			if ( lpCallInfo->dwCallerIDSize )
			{
				DevIOAnalyserMsg("TapiGetCallNumber Phone Number : %s", &pbCallInfo[lpCallInfo->dwCallerIDOffset]);
				_snprintf( sDevIoContext.sCnx.aucEquipmentCallAddress,
							sizeof sDevIoContext.sCnx.aucEquipmentCallAddress - 1,
							"-PSTN %s", &pbCallInfo[lpCallInfo->dwCallerIDOffset] );
			}

		}
		if(lpCallInfo)
			DevIOMemFree( (PCHAR) lpCallInfo);

	}	

    

}

VOID TapiMessageCallState(LINEMESSAGE sTapiMessage)
{
ULONG   ulRet;
LINECALLINFO sCallInfo;

	switch(sTapiMessage.dwParam3)
    {
		case DEVIO_OK:
			break;

		case LINECALLPRIVILEGE_OWNER:
			DevIOAnalyserMsg(" TapiMessageCallState LINECALLPRIVILEGE_OWNER");
			break;

		case LINECALLPRIVILEGE_NONE:
			DevIOAnalyserMsg(" TapiMessageCallState LINECALLPRIVILEGE_NONE");
			break;

		case LINECALLPRIVILEGE_MONITOR:
			DevIOAnalyserMsg(" TapiMessageCallState LINECALLPRIVILEGE_MONITOR");
			break;
		default :
			DevIOAnalyserMsg(" TapiMessageCallState parameter 3 ? <%u>", sTapiMessage.dwParam3);
			break;
   	}

    switch(sTapiMessage.dwParam1)
	{
		case LINECALLSTATE_IDLE:		//libre
			DevIOAnalyserMsg("LINECALLSTATE_IDLE             ");

			if ( sDevIoContext.bIncomingCall && !sDevIoContext.bDcnxSrvRequest && sDevIoContext.bOpenError )
			{
				_DEVIO_ID sObjectId;
				memset( &sObjectId, 0, sizeof sObjectId );
				sObjectId.hObjectHandle	= sDevIoContext.sChannelInit.sChannel.sHeader.hHandle;
				sObjectId.usObjectType = DEVIO_CHANNEL ;
				strcpy( sObjectId.aucName, sDevIoContext.sChannelInit.sChannel.sHeader.aucName );

				DevIOAnalyserMsg("DevIOIncomingConnectionError( sDevIoContext.aucServerName, &sObjectId, %s, <%s> )",DevIOStatus2Text(sDevIoContext.usStatusConnection),sDevIoContext.sCnx.aucEquipmentCallAddress);
				DevIOIncomingConnectionError( sDevIoContext.aucServerName, &sObjectId, sDevIoContext.usStatusConnection, sDevIoContext.sCnx.aucEquipmentCallAddress );
			}

			sDevIoContext.usStatusConnection = DevIOTapiIdleDetected();
			strcpy( sDevIoContext.sCnx.aucEquipmentCallAddress, "" );
			DevIOTapiNotifyStatus(DEVIO_DISCONNECTION);
			sDevIoContext.bIncomingCall = FALSE;
			break;

		case LINECALLSTATE_CONNECTED:	//connecté

			// Mettre à jour le hCall qui peut être le même que celui obtenu en 
			// connexion sortante LineMakeCall ou communiqué à cet instant car la communication
			// est entante (donc pas de linemakecall)
			sDevIoContext.hCall = (HCALL)sTapiMessage.hDevice;
			// convertir le HANDLE de connexion TAPI en HANDLE de port com WINDOWS (write,read)
			sDevIoContext.hPortCom = (HANDLE)DevIOTapihCall2hPortComm((HCALL)sTapiMessage.hDevice);

			memset(&sCallInfo,0,sizeof(LINECALLINFO));
			sCallInfo.dwTotalSize = sizeof(LINECALLINFO);
			ulRet = lineGetCallInfo(sDevIoContext.hCall, &sCallInfo);
			if ( ulRet == NO_ERROR )
			{
				DevIOAnalyserMsg("LINECALLSTATE_CONNECTED rate: %lu",sCallInfo.dwRate);
			}
			else
			{
				DevIOAnalyserMsg("LINECALLSTATE_CONNECTED");
			}

			// traitement de la connexion (entrane ou sortante)
			sDevIoContext.usStatusConnection = DevIOTapiConnectionDetected();
			break;

		case LINECALLSTATE_PROCEEDING:	//appel en cours
			DevIOAnalyserMsg("LINECALLSTATE_PROCEEDING");
			sDevIoContext.usStatusConnection = DEVIO_PROCEEDING;
			break;

		case LINECALLSTATE_OFFERING: //appel entrant
			sDevIoContext.usStatusConnection = DEVIO_INCOMING_CALL;
			sDevIoContext.bCallInProcess = TRUE ;
			sDevIoContext.bIncomingCall = TRUE;
			strcpy( sDevIoContext.sCnx.aucEquipmentCallAddress, "" );

			//on repond si l'on a un destinataire pour les appels entrants
			if(sDevIoContext.psIncomingCallDestination && 
				sDevIoContext.psIncomingCallDestination->usNumberOfEquipmentInterface)
			{
				// Ensuite on attend d'etre connecté
				ulRet = lineAnswer((HCALL)sTapiMessage.hDevice,NULL,0);

				if(ulRet > 0)
				{
					DevIOAnalyserMsg("LINECALLSTATE_OFFERING lineAnswer %lu Incoming call for <%s>", 
									ulRet,&sDevIoContext.psIncomingCallDestination->aucEquipmentInterface[0][0]);
				}
				else
				{
					DevIOAnalyserMsg("LINECALLSTATE_OFFERING lineAnswer error %lu Incoming call for <%s>", 
									ulRet,&sDevIoContext.psIncomingCallDestination->aucEquipmentInterface[0][0]);
				}
			}
			else
			{
				DevIOAnalyserMsg("LINECALLSTATE_OFFERING no lineAnswer, no destination... "	);
			}
			break;

		case LINECALLSTATE_ACCEPTED:  //appel accepté		
			DevIOAnalyserMsg("LINECALLSTATE_ACCEPTED             ");
			sDevIoContext.usStatusConnection = DEVIO_DIALING;
			break;

		case LINECALLSTATE_DIALTONE: //présence de tonalité
			DevIOAnalyserMsg("LINECALLSTATE_DIALTONE");
			sDevIoContext.usStatusConnection = DEVIO_DIAL_TONE;
			break;

		case LINECALLSTATE_DIALING: //numéro en cours de composition
			DevIOAnalyserMsg("LINECALLSTATE_DIALING");
			sDevIoContext.usStatusConnection = DEVIO_DIALING;
			break;

		case LINECALLSTATE_BUSY: //correspondant occupé
			DevIOAnalyserMsg("LINECALLSTATE_BUSY");
			sDevIoContext.usStatusConnection = DEVIO_LINE_BUSY;

			// on débloque le sémaphore de synchronisation des appels sortants.. Attention ce peut
			// être un appel entrant, et donc pas de sémaphore.
			if(sDevIoContext.hCnxSynchrone)
				DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			break;

		case LINECALLSTATE_DISCONNECTED: //pas de connexion
			{
			DevIOAnalyserMsg("LINECALLSTATE_DISCONNECTED");
			sDevIoContext.usStatusConnection = DEVIO_DISCONNECTION;
			switch(sTapiMessage.dwParam2)
				{	
				case LINEDISCONNECTMODE_NORMAL: //normal
					DevIOAnalyserMsg("LINEDISCONNECTMODE_NORMAL             ");
					break;

				case LINEDISCONNECTMODE_UNKNOWN: //raison inconnue
					DevIOAnalyserMsg("LINEDISCONNECTMODE_UNKNOWN             ");
					break;

				case LINEDISCONNECTMODE_REJECT: //appel non accepté
					DevIOAnalyserMsg("LINEDISCONNECTMODE_REJECT             ");
					break;

				case LINEDISCONNECTMODE_PICKUP:
					DevIOAnalyserMsg("LINEDISCONNECTMODE_PICKUP             ");
					break;

				case LINEDISCONNECTMODE_FORWARDED:
					DevIOAnalyserMsg("LINEDISCONNECTMODE_FORWARDED             ");
					break;

				case LINEDISCONNECTMODE_BUSY: //occupé
					DevIOAnalyserMsg("LINEDISCONNECTMODE_BUSY             ");
					sDevIoContext.usStatusConnection =DEVIO_LINE_BUSY;
					break;

				case LINEDISCONNECTMODE_NOANSWER: //aucune réponse
					DevIOAnalyserMsg("LINEDISCONNECTMODE_NOANSWER             ");
					sDevIoContext.usStatusConnection =DEVIO_NO_ANSWER;
					break;

				case LINEDISCONNECTMODE_BADADDRESS: //mauvais numéro
					DevIOAnalyserMsg("LINEDISCONNECTMODE_BADADDRESS             ");
					break;

				case LINEDISCONNECTMODE_UNREACHABLE: //injoignable
					DevIOAnalyserMsg("LINEDISCONNECTMODE_UNREACHABLE             ");
					break;

				case LINEDISCONNECTMODE_CONGESTION: //ligne saturée
					DevIOAnalyserMsg("LINEDISCONNECTMODE_CONGESTION             ");
					break;

				case LINEDISCONNECTMODE_INCOMPATIBLE:
					DevIOAnalyserMsg("LINEDISCONNECTMODE_INCOMPATIBLE             ");
					break;

				case LINEDISCONNECTMODE_UNAVAIL: //indisponible
					DevIOAnalyserMsg("LINEDISCONNECTMODE_UNAVAIL             ");

					sDevIoContext.usStatusConnection = DEVIO_NOT_AVAILABLE;
					break;

				case LINEDISCONNECTMODE_NODIALTONE: //aucune tonalité
					DevIOAnalyserMsg("LINEDISCONNECTMODE_NODIALTONE             ");
					sDevIoContext.usStatusConnection = DEVIO_NO_DIAL_TONE;
					break;
				default:
					break;
				}
			DevIOTapiDisconnectionDetected();
			}
			break;
		default:
			DevIOAnalyserMsg(" TapiMessageCallState parameter1 <%u> ", sTapiMessage.dwParam1);
			sDevIoContext.usStatusConnection = DEVIO_BAD_PARAMETERS;
			break;
	}
}


VOID TapiMessageReply(LINEMESSAGE sTapiMessage)
{
	sDevIoContext.usStatusConnection = DEVIO_NO_OK;

	switch (sTapiMessage.dwParam2 )
	{
		case DEVIO_OK:
			DevIOAnalyserMsg(" TapiMessageReply OK");
			break;
		case LINEERR_ADDRESSBLOCKED:
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_ADDRESSBLOCKED");
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break;
		case LINEERR_INVALLINEHANDLE: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALLINEHANDLE");
			sDevIoContext.usStatusConnection = DEVIO_BAD_OBJECT;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break;
		case LINEERR_BEARERMODEUNAVAIL: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_BEARERMODEUNAVAIL");
			break;
		case LINEERR_INVALLINESTATE: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALLINESTATE");
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break;
		case LINEERR_CALLUNAVAIL: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_CALLUNAVAIL");
			sDevIoContext.usStatusConnection = DEVIO_NOT_AVAILABLE;
			// on débloque le sémaphore de synchronisation des appels sortants.. Attention ce peut
			// être un appel entrant, et donc pas de sémaphore.
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break;
		case LINEERR_INVALMEDIAMODE: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALMEDIAMODE");
			sDevIoContext.usStatusConnection = DEVIO_BAD_OBJECT;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_DIALBILLING: 
			DevIOAnalyserMsg(" TapiMessageReply LINECALLPRIVILEGE_OWNER");
			break; 
		case LINEERR_INVALPARAM: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALPARAM");
			sDevIoContext.usStatusConnection = DEVIO_BAD_PARAMETERS;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_DIALDIALTONE: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_DIALDIALTONE");
			break; 
		case LINEERR_INVALPOINTER: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALPOINTER");
			sDevIoContext.usStatusConnection = DEVIO_BAD_OBJECT;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_DIALPROMPT: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_DIALPROMPT");
			break;
		case LINEERR_INVALRATE: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALRATE");
			sDevIoContext.usStatusConnection = DEVIO_BAD_PARAMETERS;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_DIALQUIET: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_DIALQUIET");
			break; 
		case LINEERR_NOMEM: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_NOMEM");
			sDevIoContext.usStatusConnection = DEVIO_BAD_OBJECT;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_INUSE: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INUSE");
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_OPERATIONFAILED: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_OPERATIONFAILED");
			// On rentre ici (par exemple!!) lorsque le modem est déclaré au niveau drivers
			// Mais qu'il n'est pas allumé ou branché et qu'il y a une
			// Tentative de connexion...
			sDevIoContext.usStatusConnection = DEVIO_ERROR_OPEN;
			sDevIoContext.bOpenError = TRUE;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_INVALADDRESS: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALADDRESS");
			// débloquer au cas ou une demande issue du serveur était en attente.
			sDevIoContext.usStatusConnection = DEVIO_BAD_CONFIG;
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_OPERATIONUNAVAIL: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_OPERATIONUNAVAIL");
			sDevIoContext.usStatusConnection = DEVIO_NOT_AVAILABLE;
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_INVALADDRESSID: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALADDRESSID");
			sDevIoContext.usStatusConnection = DEVIO_BAD_PARAMETERS;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_RATEUNAVAIL: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_RATEUNAVAIL");
			sDevIoContext.usStatusConnection = DEVIO_BAD_PARAMETERS;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_INVALADDRESSMODE: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALADDRESSMODE");
			sDevIoContext.usStatusConnection = DEVIO_BAD_PARAMETERS;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break; 
		case LINEERR_RESOURCEUNAVAIL: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_RESOURCEUNAVAIL");
			break; 
		case LINEERR_INVALBEARERMODE: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALBEARERMODE");
			sDevIoContext.usStatusConnection = DEVIO_BAD_PARAMETERS;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break;
		case LINEERR_STRUCTURETOOSMALL: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_STRUCTURETOOSMALL");
			sDevIoContext.usStatusConnection = DEVIO_TOO_SMALL;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break;
		case LINEERR_INVALCALLPARAMS: 
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALCALLPARAMS");
			sDevIoContext.usStatusConnection = DEVIO_BAD_PARAMETERS;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break;
		case LINEERR_INVALCALLSTATE:
			//DDM3029
			DevIOAnalyserMsg(" TapiMessageReply LINEERR_INVALCALLSTATE");
			sDevIoContext.usStatusConnection = DEVIO_ERROR_OPEN;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			//DDM3029 cas d'un appel entrant:
			//on n'aura pas de message LINE_CALLSTATE ou de LINECLOSE pour debloquer la situation,
			//on tente un nouveau line open.
			DevIOTimerStart(sDevIoContext.usIndexTimerReStartLineOpen,FALSE,10000);
			break;
		default : 
			DevIOAnalyserMsg(" TapiMessageReply parameter 2 <%u>",sTapiMessage.dwParam2 );
			sDevIoContext.usStatusConnection = DEVIO_BAD_PARAMETERS;
			// débloquer au cas ou une demande issue du serveur était en attente.
			DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
			break;
	}
}

VOID TapiMessageDeviceState(LINEMESSAGE sTapiMessage)
{
	sDevIoContext.usStatusConnection = DEVIO_PROCEEDING ;

    switch(sTapiMessage.dwParam1) 
    { 
    case LINEDEVSTATE_RINGING: //sonnerie
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_RINGING");
		sDevIoContext.usStatusConnection = DEVIO_RING_INDICATION ;
		break; 

    case LINEDEVSTATE_REINIT: 
		{
		switch(sTapiMessage.dwParam2) 
            { 
			case LINE_CREATE: 
					DevIOAnalyserMsg("LINEDEVSTATE_REINIT  LINE_CREATE");
				break; 
			 case LINE_LINEDEVSTATE: 
					DevIOAnalyserMsg("LINEDEVSTATE_REINIT  LINE_LINEDEVSTATE");
				break; 
			default: 
					DevIOAnalyserMsg("LINEDEVSTATE_REINIT  LINECALLPRIVILEGE_OWNER");
				break; 
            } 
		}
        break; 

    case LINEDEVSTATE_OUTOFSERVICE: //hors service
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_OUTOFSERVICE");
        break; 
    case LINEDEVSTATE_DISCONNECTED: //déconnexion de la ligne sollicitée
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_DISCONNECTED");
        break; 
    case LINEDEVSTATE_MAINTENANCE: //ligne en cours de maintenance
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_MAINTENANCE");
        break; 
    case LINEDEVSTATE_REMOVED: //un composant a été retiré
		sDevIoContext.usStatusConnection = DEVIO_NO_OK ;
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_REMOVED");
        break; 
	case LINEDEVSTATE_BATTERY :
		sDevIoContext.usStatusConnection = DEVIO_NO_OK ;
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_BATTERY");
		break;
	case LINEDEVSTATE_CAPSCHANGE :
		sDevIoContext.usStatusConnection = DEVIO_NO_OK ;
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_CAPSCHANGE");
		break;
	case LINEDEVSTATE_CLOSE :   
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_CLOSE");
		break;
	case LINEDEVSTATE_CONFIGCHANGE  :
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_CONFIGCHANGE");
		break;
	case LINEDEVSTATE_COMPLCANCEL :
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_COMPLCANCEL");
		break;
	case LINEDEVSTATE_CONNECTED :  
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_CONNECTED");
		break;
	case LINEDEVSTATE_DEVSPECIFIC :
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_DEVSPECIFIC");
		break;
	case LINEDEVSTATE_INSERVICE : 
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_INSERVICE");
		break;
	case LINEDEVSTATE_LOCK :  
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_LOCK");
		break;
	case LINEDEVSTATE_MSGWAITOFF :
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_MSGWAITOFF");
		break;
	case LINEDEVSTATE_MSGWAITON :   
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_MSGWAITON");
		break;
	case LINEDEVSTATE_NUMCALLS :   
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_NUMCALLS");
		break;
	case LINEDEVSTATE_NUMCOMPLETIONS :
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_NUMCOMPLETIONS");
		break;
	case LINEDEVSTATE_OPEN :
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_OPEN");
		break;
	case LINEDEVSTATE_OTHER :         
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_OTHER");
		break;
	case LINEDEVSTATE_ROAMMODE :
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_ROAMMODE");
		break;
	case LINEDEVSTATE_SIGNAL :
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_SIGNAL");
		break;
	case LINEDEVSTATE_TERMINALS  :
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_TERMINALS");
		break;
	case LINEDEVSTATE_TRANSLATECHANGE :
		DevIOAnalyserMsg(" TapiMessageDeviceState LINEDEVSTATE_TRANSLATECHANGE");
		break;
	default: 
		DevIOAnalyserMsg(" TapiMessageDeviceState parameter 1 ? <%u>",sTapiMessage.dwParam1);
		break;
        }             

	// faire suivre le status vers le serveur
	DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);
}

DWORD WINAPI TapiThreadHandlerMessage( LPVOID lpParameter )
{
LONG lRet = WAIT_TIMEOUT;
LINEMESSAGE sTapiMessage ;
	
	do
	{
		// attente des messages TAPI destinés à l'application
		lRet = lineGetMessage(sDevIoContext.hLineApp,&sTapiMessage,INFINITE);

		switch(lRet )	
		{
			case NO_ERROR : 
			{
				switch(sTapiMessage.dwMessageID)
				{
				case LINE_CALLSTATE: //indique l'état de la ligne
					TapiMessageCallState(sTapiMessage);					
					break; 
			
				case LINE_REPLY: //réponse du correspondant
					TapiMessageReply(sTapiMessage);
					break;

				case LINE_CLOSE: //fermeture de la ligne
					DevIOAnalyserMsg(" TapiThreadHandlerMessage LINE_CLOSE");
					sDevIoContext.usStatusConnection = DEVIO_ERROR_OPEN;
					sDevIoContext.bOpenError = TRUE;
					// faire suivre le status vers le serveur
					DevIOTapiNotifyStatus(sDevIoContext.usStatusConnection);

					//DDM 978 retry dans 10 s
					DevIOAnalyserMsg("Open Line error => error waiting Incoming Call..");
					DevIOTimerStart(sDevIoContext.usIndexTimerReStartLineOpen,FALSE,10000);
					break;

				case LINE_CREATE: //création d'un nouveau device sur la ligne
					break;
				case LINE_LINEDEVSTATE: //indique l'état du composant 
					TapiMessageDeviceState(sTapiMessage);
					break; 
				case LINE_REMOVE: //supression d'une ligne
					break; 
				case LINE_ADDRESSSTATE :
					break; 
				case LINE_APPNEWCALL :
					break; 
				case LINE_CALLINFO :
					TapiGetCallNumber(sTapiMessage.hDevice);
					break; 
				case LINE_DEVSPECIFIC :
					break; 
				case LINE_DEVSPECIFICFEATURE :
					break; 
				case LINE_GATHERDIGITS :
				   break; 
				case LINE_GENERATE :
					break; 
				case LINE_MONITORDIGITS :
					break; 
				case LINE_MONITORMEDIA :
					break; 
				case LINE_MONITORTONE :
				   break; 
				case LINE_REQUEST :
				   break; 
				default: 
					break; 
					}//fin du switch  
			}
			break;
		
			case LINEERR_INVALAPPHANDLE : 
				break;
			default :
				break;	
		}

		DevIOAnalyserTiming(NULL,sDevIoContext.usIdCnx);
		
	}while ( lRet != LINEERR_INVALAPPHANDLE);

return(DEVIO_OK);
}
