/******************************************************************************/
//
// NOM DU FICHIER: CONNECTIONV6.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de CONNECTION / DECONNECTION avec les qéuipements; recherche
//   des voies de communication en fonction des critères "paramètres de liaison" 
// indiqué en configuration.
// Version ++, boostée par le domaine de la télégestion RTC, ETHERNET, multiclients, avec
//	possibilité de planning de connexion et collecte automatique.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			2/10/2006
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

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"
#include "DevIO_srv.h"

extern VOID DevIODbSetEqChannelStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumEq,USHORT usStatut);
extern USHORT DevIoDBTryLock( PSZ pszUser, LONG lTimeOut );
extern CHAR achUserDBLock[];

VOID DevIORemoveAllEvents(PVOID *ppPeriodicAcces, DEVIO_OBJECT_NUMBER usNumEq, BOOL bLock);

USHORT	DevIOStatusConnectAllEq(CHAR aucCallAddress[], DEVIO_OBJECT_NUMBER usNumChannel, USHORT usCnxStatus);
USHORT DevIOConnectChannelAndEquipment( _PDEVIO_PASSPORT psPassport, enum e_DEVIO_Access usAcces, BOOL bCreateSem,
							 USHORT usDevIORetryNumber, USHORT usDevIONbAvailable, ULONG ulDevIOSessionTime,
							  ULONG ulDevIOInactivityDelay, _PDEVIO_STATUS psStatut,
							  PUSHORT pusChannelIndexCaroussel, PSZ pszConnectionName, BOOL bCallback, ULONG ulContext );
USHORT	DevIOConnectEquipment(	_PDEVIO_EQUIPMENT psEquipment,
								DEVIO_OBJECT_NUMBER usNumChannel,
								USHORT usRid,
								enum e_DEVIO_Access usAcces,
								BOOL bCreateSem,
								PCHAR pszDefaultCallAddress,
								BOOL bCallback );

USHORT DevIOServerEventEquipmentDisconnection(UCHAR aucName[],
								 PDEVIO_SRV_IOCTRL_EQUIPMENT psReqIOCtrlEquipment, BOOL bUnsollicited);

USHORT DevIOConnect2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
						enum e_DEVIO_Access usAcces,
						USHORT usDevIORetryNumber,ULONG ulDevIOSessionTime,
						ULONG  ulDevIOInactivityDelay,
						  _PDEVIO_STATUS psStatus,_PDEVIO_STATE pusObjectState,
						  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
						 PSZ pszConnectionName);

USHORT DevIODisConnectChannel(_PDEVIO_PASSPORT psPassportEquipment, DEVIO_OBJECT_NUMBER usNumChannel,
										  USHORT usAcces, BOOL bCallback, PUCHAR pucCallAddress);

USHORT	DevIOConnectAllEqTemporize(CHAR aucCallAddress[], DEVIO_OBJECT_NUMBER usNumChannel, USHORT usRid, enum e_DEVIO_Access usAcces, BOOL bCreateSem, BOOL bCallback);

USHORT DevIOIndexRequest(PDEVIO_SRV_HEADER psRequest, USHORT usRid, LPCSTR pchName);

VOID DevIOSetSrvEquipment(PDEVIO_SRV_EQUIPMENT psSrvEquipment, _PDEVIO_EQUIPMENT psEquipment, PSZ pszCallAddress, BOOL bCallback);

										// indice dans les tableaux usChannelParametersNumber[] et
#define DEVIO_FIRST_CHANNEL_POSSIBILITY DEVIO_MAX_CHANNEL_EQ // usChannelNumber[] des équipements.


extern _PDEVIO_CHANNEL_CNX psDevIoChannelCnx;

extern HANDLE G_hMutexConnectionTask;

DEVIO_OBJECT_NUMBER DevioGetNumberOfConnectedEquipmentsOn(DEVIO_OBJECT_NUMBER usNumCanal)
{
	DEVIO_OBJECT_NUMBER usCmpCanal,usCmpEq;

	usCmpCanal = 0;

	for(usCmpEq = 0 ; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmpEq++)
	{
		if((sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usChannelNumberInUse == usNumCanal) &&
			(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usStateConnection == DEVIO_EQUIPMENT_CONNECTION))
			usCmpCanal += 1;
	}

return(usCmpCanal);
}

DEVIO_OBJECT_NUMBER DevioGetNumberOfConnectEquipmentsWithSameCallAdd(_PDEVIO_EQUIPMENT psEquipment)
{
DEVIO_OBJECT_NUMBER usNumber;
DEVIO_OBJECT_NUMBER usCmpEq;

	usNumber = 0;

	// s'il n'y a pas de call address
	if (psEquipment->usEquipmentChannelOffset == DEVIO_UNSIGNIFIANT_S ||
		psEquipment->aucCallAddress[psEquipment->usEquipmentChannelOffset][0] == '\0')
		return usNumber;

	for(usCmpEq = 0 ; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmpEq++)
	{
		if((sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usChannelNumberInUse == psEquipment->usChannelNumberInUse) &&
			(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usStateConnection == DEVIO_EQUIPMENT_CONNECTION))
		{
			USHORT usDbChannelOffset = sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].usEquipmentChannelOffset;
			
			if(	(usDbChannelOffset != DEVIO_UNSIGNIFIANT_S)&&
				(psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S)	)
			{
				if(strcmp(psEquipment->aucCallAddress[psEquipment->usEquipmentChannelOffset],
						  sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq].aucCallAddress[usDbChannelOffset])==0)
					usNumber += 1;
			}
		}
	}

return usNumber;
}

USHORT DevIOReleaseEquipmentCallConnectTask (DEVIO_OBJECT_NUMBER usEquipmentNumber)
{
USHORT usErreur = DEVIO_OK;

	if ( G_hMutexConnectionTask )
	{
		if (WaitForSingleObject (G_hMutexConnectionTask, INFINITE) != WAIT_FAILED)
		{
			// Si la connexion a été déclenchée par une tâche...
			psDevioEquipmentConnectionTask[usEquipmentNumber].bCallConnectTask = FALSE;
						
			ReleaseMutex (G_hMutexConnectionTask);
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR;
		}
	}

return usErreur;
}


USHORT DevIOCnxInAcqAlarmWIT( UCHAR auchEquipmentName[], _DEVIO_TIME sTime )
{
USHORT				usError = DEVIO_OK;
CHAR				pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME + 1];
_DEVIO_PASSPORT		sPassport;
_DEVIO_VALUE		sValue;
USHORT				ausValue[] = L"D12345";

	sprintf( pszObjectName, "%s%c%s", auchEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, "GROUPE_EVT" );

	// cherche si la variable d'acquittement automatique WIT existe
	// si elle existe, l'equipement est un WIT; on positionne la variable
	// si elle existe pas, l'equipement n'est surement pas un WIT, en tout cas, l'acquittement ne pourra pas etre fait
	if( DevIOGetPassport( pszObjectName, DEVIO_NO_HANDLE, &sPassport ) == DEVIO_OK )
	{
		sValue.sBuffer.usObjectType = DEVIO_DATA_STRING;
		sValue.sBuffer.usLength = (USHORT)(wcslen( ausValue ) * sizeof( USHORT ));
		//sValue.sBuffer.usLengthMax = 128;
		sValue.sBuffer.pvData = ausValue;

		//usError = DevIOSetDataServerOPC( pszObjectName, &sPassport, DEVIO_DATA_STRING, sValue, DEVIO_OK, sTime );
		usError = DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL );

		if( usError )
			DevIOLogMsg( "DevIOCnxInAcqAlarmWIT", "Error write data GROUPE_EVT for WIT automatic acquit alarms");

	}

return( usError );
}


VOID DevIODbSetIoCnxChannel( UCHAR auchEquipmentName[], USHORT usValue)
{
USHORT usErreur;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassportInfo,sEquipmentPassport;
_PDEVIO_CHANNEL psFindChannel ;
CHAR   pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
USHORT usState;

	// Obtenir le passport sur l'équipement
	usErreur = DevIOGetPassport(auchEquipmentName,
								DEVIO_NO_HANDLE,
								&sEquipmentPassport );
	if(!usErreur)
	{

		DevIOGetTime(&sTime);
		memset(&sValue,0,sizeof(sValue));
		sValue.us = usValue ;
		
		sprintf( pszObjectName, "%s:%s", auchEquipmentName, DEVIO_CNX_CHANNEL );
		usErreur = DevIOGetPassport( pszObjectName, DEVIO_NO_HANDLE, &sPassportInfo );

		if(!usErreur)
		{
			usState = DEVIO_OK;
			DevIODbSetIo( &sPassportInfo, sValue, &usState, sTime );
		}
		if(usValue == DEVIO_UNSIGNIFIANT_S)
			DevIODbSetEqChannelStatut("",sEquipmentPassport.ulNumEquipment,DEVIO_DISCONNECTION);

		memset(&sValue,0,sizeof(sValue));
		memset(pszObjectName,0,DEVIO_LEN_OBJECT_LONG_NAME+1);
		sprintf( pszObjectName, "%s:%s", auchEquipmentName, DEVIO_EQPT_CHANNEL_NAME );
		usErreur = DevIOGetPassport( pszObjectName, DEVIO_NO_HANDLE, &sPassportInfo );
		if(!usErreur)
		{
			sValue.sBuffer.usLengthMax = DEVIO_LEN_OBJECT_NAME;
			if(usValue != DEVIO_UNSIGNIFIANT_S && usValue < DEVIO_MAX_CHANNEL_EQ)
			{				 
				psFindChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ sEquipmentPassport.psEquipment->ausChannelNumber[usValue]]);
				sValue.sBuffer.usObjectType = DEVIO_DATA_UCHAR;
				sValue.sBuffer.usLength = (USHORT)(strlen(psFindChannel->sHeader.aucName)) ;
				sValue.sBuffer.pvData = (PBYTE) psFindChannel->sHeader.aucName;
			}
			else
			{
				sValue.sBuffer.usObjectType = DEVIO_DATA_UCHAR;
				sValue.sBuffer.usLength = 0;
			}
			usState = DEVIO_OK;
			DevIODbSetIo( &sPassportInfo, sValue, &usState, sTime );
		}
	}
}


VOID DevIODbSetCnxInfoEq(UCHAR auchEquipmentName[], PSZ pszInfoName, BOOL bValue)
{
USHORT usErreur;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_PASSPORT sPassportInfo ;
CHAR   pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
BOOL   bAcqAlarms = FALSE;
BOOL   bSyncEq = FALSE;
USHORT usIoctrlIn = DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_ALARMS;
USHORT usIoctrlOut = DEVIO_READ_ALL_HISTORICALS_DATA;

	//ED le 18/9/2006 : ajout gestion des infos interne reflétant l'état de connexion
	DevIOGetTime(&sTime);
	sValue.b = bValue ;
	
	// on indique la déconnexion..
	sprintf(pszObjectName,"%s:%s",auchEquipmentName,pszInfoName);

	usErreur = DevIOGetPassport(pszObjectName, DEVIO_NO_HANDLE, &sPassportInfo);

	if(!usErreur)
	{
		USHORT usState = DEVIO_OK;
		DevIODbSetIo( &sPassportInfo, sValue, &usState, sTime );
	}
	else
		return;

	//si parametre, declenchement de la lecture des historiques d'alarmes sur appel entrant
	if ( bValue && _stricmp( pszInfoName, DEVIO_CNX_STATE_IN ) == 0 )
	{
		if ( sDevIOInitialisation.usIoctrlHistoAlarms != 0 )
			usIoctrlIn = sDevIOInitialisation.usIoctrlHistoAlarms;

		bAcqAlarms = sDevIOInitialisation.bCnxInReadHistoAlarm;
		if ( !bAcqAlarms && sDevIOInitialisation.bCnxInOptEq )
		{
			PCHAR p = strstr( sPassportInfo.psEquipment->aucParameters, "-IAA" );
			if (p == 0)
				p = strstr( sPassportInfo.psEquipment->aucParameters, "-ISE" ); // Input Sync Eq (and Continue)
			if (p != 0)
			{
				p += strlen( "-IAA" );
				while (*p == ' ')
					++p;
				if (*p >= '0' && *p <= '9')
					usIoctrlIn = atoi( p );

				bAcqAlarms = TRUE;
			}

			if (!bAcqAlarms)
			{
				p = strstr( sPassportInfo.psEquipmentInterface->aucArguments, "-IAA" );
				if (p == 0)
					p = strstr( sPassportInfo.psEquipmentInterface->aucArguments, "-ISE" );
				if (p != 0)
				{
					p += strlen( "-IAA" );
					while (*p == ' ')
						++p;
					if (*p >= '0' && *p <= '9')
						usIoctrlIn = atoi( p );

					bAcqAlarms = TRUE;
				}
			}
		}

		if ( bAcqAlarms )
		{
			// Valeur par défaut est DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_ALARMS
			if ( (usIoctrlIn < DEVIO_READ_ALL_HISTORICALS_DATA || usIoctrlIn > DEVIO_READ_ALL_REALTIME_AND_NOT_HISTORICAL_ALARMS) &&
				(usIoctrlIn < DEVIO_READ_REALTIME_DATA_GROUP_0 || usIoctrlIn > DEVIO_READ_REALTIME_DATA_GROUP_9) )
				usIoctrlIn = DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_ALARMS;

			// positionne une eventuelle variable d'acquittement automatique WIT
			if(sDevIOInitialisation.bWitSetGrpEvt)
				DevIOCnxInAcqAlarmWIT( auchEquipmentName, sTime );
			
			DevIODesactivePeriodic2(auchEquipmentName, DEVIO_NO_HANDLE, NULL);

			sprintf( pszObjectName, "%s%c%s", auchEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_ENTITY_IOCTRL );
			sValue.us = usIoctrlIn;

			// L'accès à _IOCTRL doit être protégé (pour les pollings) => DevIOWrite utilise DbLock, DevIOWrite2 non
			if( DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL ))
				DevIOLogMsg( "DevIODbSetCnxInfoEq", "Error write data for reading historical alarms");
		}
	}

	//si parametre, declenchement de la lecture des historiques d'alarmes sur appel entrant
	if ( bValue && _stricmp( pszInfoName, DEVIO_CNX_STATE_OUT ) == 0 )
	{
		if ( sDevIOInitialisation.bCnxOutOptEq )
		{
			PCHAR p = strstr( sPassportInfo.psEquipment->aucParameters, "-OSET" ); // Output Sync Eq and Terminate
			if (p == 0)
				p = strstr( sPassportInfo.psEquipment->aucParameters, "-OSEC" ); // Output Sync Eq and Continue
			if (p != 0)
			{
				p += strlen( "-OSET" );
				while (*p == ' ')
					++p;
				if (*p >= '0' && *p <= '9')
					usIoctrlOut = atoi( p );

				bSyncEq = TRUE;
			}

			if (!bSyncEq)
			{
				p = strstr( sPassportInfo.psEquipmentInterface->aucArguments, "-OSET" );
				if (p == 0)
					p = strstr( sPassportInfo.psEquipmentInterface->aucArguments, "-OSEC" );
				if (p != 0)
				{
					p += strlen( "-OSET" );
					while (*p == ' ')
						++p;
					if (*p >= '0' && *p <= '9')
						usIoctrlOut = atoi( p );

					bSyncEq = TRUE;
				}
			}
		}

		if ( bSyncEq )
		{
			// Valeur par défaut est DEVIO_READ_ALL_HISTORICALS_DATA
			if ( (usIoctrlOut < DEVIO_READ_ALL_HISTORICALS_DATA || usIoctrlOut > DEVIO_READ_ALL_REALTIME_AND_NOT_HISTORICAL_ALARMS) &&
				(usIoctrlOut < DEVIO_READ_REALTIME_DATA_GROUP_0 || usIoctrlOut > DEVIO_READ_REALTIME_DATA_GROUP_9) )
				usIoctrlOut = DEVIO_READ_ALL_HISTORICALS_DATA;

			DevIODesactivePeriodic2(auchEquipmentName, DEVIO_NO_HANDLE, NULL);

			sprintf( pszObjectName, "%s%c%s", auchEquipmentName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_ENTITY_IOCTRL );
			sValue.us = usIoctrlOut;

			// L'accès à _IOCTRL doit être protégé (pour les pollings) => DevIOWrite utilise DbLock, DevIOWrite2 non
			if( DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL ))
				DevIOLogMsg( "DevIODbSetCnxInfoEq", "Error write data for syncing equipment");
		}
	}
}

USHORT DevIOGetNumberOfChannel(_PDEVIO_PASSPORT psPassport,PUSHORT pusNumberOfChannels)
{
USHORT usErreur = DEVIO_NO_DATA ;
USHORT usChannelIndex;

	*pusNumberOfChannels = 0 ;

	// prendre le premier canal déclaré et significatif
	for(usChannelIndex = 0 ; usChannelIndex < DEVIO_MAX_CHANNEL_EQ ; usChannelIndex++) 
	{
		if(psPassport->psEquipment->ausChannelNumber[usChannelIndex] != DEVIO_UNSIGNIFIANT)
		{
			*pusNumberOfChannels += 1 ;
			usErreur = DEVIO_OK;
		}
	}

return usErreur;
}

VOID DevioFindChannelEquipment(_PDEVIO_PASSPORT psPassport, PUSHORT pusChannelIndexCaroussel)
{
USHORT usCmp;

	for ( usCmp = 0; usCmp < DEVIO_MAX_CHANNEL_EQ; ++usCmp )
	{
		*pusChannelIndexCaroussel += 1 ;
		if ( *pusChannelIndexCaroussel >= DEVIO_MAX_CHANNEL_EQ )
			*pusChannelIndexCaroussel = 0;
		if ( psPassport->psEquipment->ausChannelNumber[*pusChannelIndexCaroussel] != DEVIO_UNSIGNIFIANT )
			break;
	}
	DevIOLogMsg("DevioFindChannelEquipment","*pusChannelIndexCaroussel = %u - usCmp = %u", *pusChannelIndexCaroussel, usCmp );
	if ( psPassport->psEquipment->ausChannelNumber[*pusChannelIndexCaroussel] == 0 ||
		psPassport->psEquipment->ausChannelNumber[*pusChannelIndexCaroussel] == DEVIO_UNSIGNIFIANT)
	{
		DevIOLogMsg("DevioFindChannelEquipment","*pusChannelIndexCaroussel <- DEVIO_UNSIGNIFIANT" );
		*pusChannelIndexCaroussel = DEVIO_UNSIGNIFIANT_S;
	}
}
		

DEVIO_API BOOL DevIOStateConnection( PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle,
									 _PDEVIO_STATUS psStatut, PUSHORT pusObjectState,
									 _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId,
									 PSZ pszConnectionName )
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version
_DEVIO_PASSPORT sPassport ;
BOOL bConnect = FALSE; // Retourner une valeur connue si on n'a pas un équipement

	// par défaut : les statuts sont insignifints
	DevIOUnsignifiant(psStatut,NULL,NULL);
	
	if(pszConnectionName)
	{
		strcpy(pszConnectionName,"null channel");
	}

	// on demande la CONNECTION d'un équipement.
	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			if(psDevIOId)
			{
				// retourner les informations
				*psDevIOId = sPassport.sId ;  
			}

			switch(sPassport.sId.usObjectType)
			{
			case DEVIO_BOARD:
				//on demande la CONNECTION d'une carte.
					break;
			case DEVIO_CHANNEL:
				// on demande la CONNECTION d'un CHANNEL
					break ;
			case DEVIO_EQUIPMENT:
				{
					// on teste la connection d'un équipement.

					if(sPassport.psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION) // car forcément connecté physiquement
					{
						bConnect = TRUE ;

						if((pszConnectionName) && 
							(sPassport.psEquipment->usChannelNumberInUse
														!= DEVIO_UNSIGNIFIANT))
						{
							strcpy(pszConnectionName,
								sDevIODb[DEVIO_CHANNEL].sMem.psChannel[sPassport.psEquipment->usChannelNumberInUse].sHeader.aucName);
						}
					}
					else
					{
						bConnect = FALSE ;
					}

					if(psStatut)
					{
						// Statut de la carte
						psStatut->usBoard = sPassport.psBoard->sHeader.usStatus;

						if(psStatut->usChannel != DEVIO_UNSIGNIFIANT_S)
						{
							// Statut du canal
							psStatut->usChannel = sPassport.psChannel->sHeader.usStatus ;
						}
						// Statut de l'interface de l'équipement
						psStatut->usEquipmentInterface = 
										sPassport.psEquipmentInterface->sHeader.usStatus ;
						psStatut->usEquipment = sPassport.psEquipment->sHeader.usStatus ;
					}

					if(pusObjectState)
						*pusObjectState = sPassport.psEquipment->sHeader.usStatus ;
				}	
				break ;
			default :
				// type d'object incorrect.
				usErreur = DEVIO_BAD_PARAMETERS ;
				break;
			}
		}
		else
		{
			if(pusObjectState)
				*pusObjectState = usErreur ;
		}
	}

return(bConnect);
}
// Le serveur autoconnecte les équipements en fonction d'un argument de lancement
// 
USHORT DevIOEquipmentAutoConnection(USHORT usAutoCnx,_PDEVIO_EQUIPMENT psEquipment)
{
USHORT usErreurReturn = DEVIO_OK ;
USHORT usErreur = DEVIO_OK;
_DEVIO_STATUS sStatus;
_DEVIO_STATE usObjectState;
_DEVIO_TIME sTime;
_DEVIO_ID sDevIOId;
CHAR acConnectionName[DEVIO_LEN_OBJECT_LONG_NAME+1];
_PDEVIO_CHANNEL pChannel ;
_PDEVIO_CHANNEL_INTERFACE pChannelInterface;
USHORT usCmpChannel;
BOOL bConnectDirect  = FALSE;
BOOL bConnectCommute = FALSE;

	switch(usAutoCnx)
	{
	case DEVIO_AUTOCNX_ALL :

		// Y -a-til un canal LD, ETHERNET, LS...
		for(usCmpChannel = 0 ; usCmpChannel < DEVIO_MAX_CHANNEL_EQ ; usCmpChannel++)
		{
			// structure canal	
			if((psEquipment->ausChannelNumber[usCmpChannel] != DEVIO_UNSIGNIFIANT) 
				&& (psEquipment->ausChannelNumber[usCmpChannel] != 0) ) // indexe du NULL CHANNEL
			{
				pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psEquipment->ausChannelNumber[usCmpChannel]]) ;						

				if(pChannel->usChannelInterfaceNumber != 0) // il a -t il une interface autre que NULL INTERFACE
				{
				// interface .exe associéeau canal (COMx..socket..)				
					// un exe peut gérer plusieurs CANAUX !!
					pChannelInterface =
						&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[pChannel->usChannelInterfaceNumber]) ;

					switch(pChannelInterface->usType)
					{
					case DEVIO_LNK_DIRECT		:
					case DEVIO_LNK_LS:			
					case DEVIO_LNK_ETHERNET: //ED le 03/04/2007 : on considère en ligne directe
						{
						bConnectDirect = TRUE ;
						// on ne cherche qu'à faire une connexion parmi les N voies.
						// attention le caroussel risque de sélectionner une voie RTC ou RNIS
						// et dans ce cas, ce n'est pa judicieux : ce cas reste à voir...
						break;
					case DEVIO_LNK_ISDN:
					case DEVIO_LNK_RTC:
						// connexion commutée supportée par l'équipement
						bConnectCommute = TRUE ;
						break;
						}
					}
				}
			}

		}	

		// en fonction des types des différents canaux possibles, on connecte ou non..

		// interface sur support permanent : on les connectes automatiquement...
		// dans le cas d'une perte de connexion, le serveur procèdera à une reconnexion 
		// automatique. > 5.9
		if((bConnectDirect && !bConnectCommute) 
			|| (!bConnectDirect && !bConnectCommute) ) // cas des NULL canaux ou interfaces
		{
			usErreur =  DevIOConnect2(DEVIO_NO_NAME,psEquipment->sHeader.hHandle,
										DEVIO_ASYNCHRONE,
										0,0,0,
										&sStatus,&usObjectState,&sTime,&sDevIOId,
										acConnectionName);

			if(usErreur)
			{
				// mémoriser la dernière erreur.
				usErreurReturn = usErreur ;
			}
		}
	break;
	}

return(usErreurReturn);
}


USHORT DevIOAutoConnection(USHORT usAutoCnx)
{
USHORT usErreurReturn = DEVIO_OK ;
USHORT usErreur = DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmpEq;
_PDEVIO_EQUIPMENT psEquipment;

	switch(usAutoCnx)
	{
	case DEVIO_AUTOCNX_ALL :
		// Autoconnexion de tous les équipements qui sont sur un pilote DIRECT, ETHERNET...
		for(usCmpEq = 0 ; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmpEq++)
		{
			psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq]);

			// est-ce un équipement (et pas un trou)
			if (psEquipment->sHeader.aucName[0])
				DevIOEquipmentAutoConnection(usAutoCnx,psEquipment);
			
		}
		break;
	}

return(usErreurReturn);
}

typedef struct s_DevIOAutoConnect {
	time_t ulLastConnect;
	USHORT usCountShortCycle;
} _DEVIO_AUTO_CONNECT, *_PDEVIO_AUTO_CONNECT;

_PDEVIO_AUTO_CONNECT psAutoConnect = 0;
ULONG ulAutoConnectSize = 0;

DWORD WINAPI DevIOThreadAutoCnx (LPVOID unused)
{
DEVIO_OBJECT_NUMBER usCmpEq;
_PDEVIO_EQUIPMENT psEquipment;
ULONG nbSeconds = sDevIOInitialisation.ulAutoCNXDelay;
BOOL bOldMask = sDevIOInitialisation.bAutoCNXMask;

	while(!sDevIOClient.bStop && !sDevIOInitialisation.bNoAutomaticConnection)
	{
		BOOL bWaitInit = FALSE;

		if (sDevIOInitialisation.bAutoCNXMask)
		{
			if (bOldMask != sDevIOInitialisation.bAutoCNXMask && sDevIOInitialisation.bAutoCNXBeep)
			{
				bOldMask = sDevIOInitialisation.bAutoCNXMask;
				Beep(220,150);
			}
			Sleep(1000);
			continue;
		}
		else if (bOldMask != sDevIOInitialisation.bAutoCNXMask && sDevIOInitialisation.bAutoCNXBeep)
		{
			bOldMask = sDevIOInitialisation.bAutoCNXMask;
			Beep(1760,150);
		}

		if (nbSeconds != 0)
		{
			if (sDevIOInitialisation.bAutoCNXBeep) Beep(440,50);
			Sleep(1000);
			nbSeconds -= 1;
			continue;
		}

		if (sDevIOInitialisation.bAutoCNXBeep) Beep(880,50);
		if(!DevIoDBTryLock("DevIOThreadAutoCnx", 1000))
		{
			time_t ulNow;
			time(&ulNow);

			strcpy( achUserDBLock, "DevIOThreadAutoCnx" );

			if (ulAutoConnectSize < sDevIODb[DEVIO_EQUIPMENT].ulNumber)
			{
				psAutoConnect = (_PDEVIO_AUTO_CONNECT)(psAutoConnect == 0 ? MemAlloc(sizeof(_DEVIO_AUTO_CONNECT) * sDevIODb[DEVIO_EQUIPMENT].ulNumber ) : 
																			MemRealloc(psAutoConnect, sizeof(_DEVIO_AUTO_CONNECT) * sDevIODb[DEVIO_EQUIPMENT].ulNumber ));
				memset(&psAutoConnect[ulAutoConnectSize], 0, (sDevIODb[DEVIO_EQUIPMENT].ulNumber - ulAutoConnectSize) * sizeof(_DEVIO_AUTO_CONNECT));
				ulAutoConnectSize = sDevIODb[DEVIO_EQUIPMENT].ulNumber;
			}

			for(usCmpEq = 0 ; usCmpEq < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmpEq++)
			{
				psEquipment = &(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmpEq]);

				if ((psEquipment->sHeader.ulClients & DEVIO_AUTOCNX_MASK) == 0 &&
					psEquipment->sHeader.aucName[0] != '\0' &&
					psEquipment->usStateConnection == DEVIO_DISCONNECTION &&
					strstr(psEquipment->aucParameters, "-AUTOCNX") != 0 &&
					strcmp(psEquipment->aucAddress, "??") != 0)
				{
					_PDEVIO_AUTO_CONNECT psACEq = &psAutoConnect[usCmpEq];

					if ((ulNow - psACEq->ulLastConnect) < (sDevIOInitialisation.ulAutoCNXPeriod == 0 ? 50 : sDevIOInitialisation.ulAutoCNXPeriod * 5))
						psACEq->usCountShortCycle += 1;
					else
						psACEq->usCountShortCycle = 0;

					if (sDevIOInitialisation.usMonitorAutoConnect == 0 || (psACEq->ulLastConnect == 0 || psACEq->usCountShortCycle <= sDevIOInitialisation.usMonitorAutoConnect))
					{
						_DEVIO_STATUS sStatus;
						_DEVIO_STATE usObjectState;
						_DEVIO_TIME sTime;
						_DEVIO_ID sDevIOId;
						CHAR acConnectionName[DEVIO_LEN_OBJECT_LONG_NAME+1];

						DevIOLogMsg("DevIOThreadAutoCnx", "Connecting equipment <%s>", psEquipment->sHeader.aucName);

						if (DevIOConnect2(DEVIO_NO_NAME, psEquipment->sHeader.hHandle,
													DEVIO_ASYNCHRONE,
													0,0,0,
													&sStatus, &usObjectState, &sTime, &sDevIOId,
													acConnectionName) == DEVIO_WAIT_INIT)
						{
							bWaitInit = TRUE;
							nbSeconds = 5;
						}
						else
							psACEq->ulLastConnect = ulNow;
					}
					else
					{
						DevIOLogMsg("DevIOThreadAutoCnx", "Too many disconnects in a short period. Stopping automatic connection of equipment <%s> - IOCTRL 26 to restart autoconnect", psEquipment->sHeader.aucName);

						psEquipment->sHeader.ulClients |= DEVIO_AUTOCNX_MASK;
						psACEq->usCountShortCycle = 0;
						psACEq->ulLastConnect = 0;
					}
				}
			}

			DevIoDBUnLock("DevIOThreadAutoCnx");
		}

		if (!bWaitInit)
			nbSeconds = (sDevIOInitialisation.ulAutoCNXPeriod == 0 ? 10 : sDevIOInitialisation.ulAutoCNXPeriod);

		//Sleep(bWaitInit ? 5000 : sDevIOInitialisation.ulAutoCNXPeriod == 0 ? 10000 : sDevIOInitialisation.ulAutoCNXPeriod * 1000);
	}
	return 0;
}

USHORT DevIOStopAutoConnect(_PDEVIO_PASSPORT psPassport)
{
_DEVIO_STATUS	sStatus;
_DEVIO_STATE	usObjectState;
_DEVIO_TIME		sTime;
_DEVIO_ID		sDevIOId;
CHAR			achConnectionName[DEVIO_LEN_OBJECT_NAME+1];

	psPassport->psEquipment->sHeader.ulClients |= DEVIO_AUTOCNX_MASK;

	DevIODisconnect2(psPassport->psEquipment->sHeader.aucName, psPassport->psEquipment->sHeader.hHandle,
								DEVIO_ASYNCHRONE, &sStatus, &usObjectState,
								&sTime, &sDevIOId, achConnectionName);		

	return DEVIO_OK;
}

USHORT DevIORestartAutoConnect(_PDEVIO_PASSPORT psPassport)
{
	psPassport->psEquipment->sHeader.ulClients &= ~DEVIO_AUTOCNX_MASK;

	return DEVIO_OK;
}

USHORT DevIOStopOSET(_PDEVIO_PASSPORT psPassport)
{
_DEVIO_STATUS	sStatus;
_DEVIO_STATE	usObjectState;
_DEVIO_TIME		sTime;
_DEVIO_ID		sDevIOId;
CHAR			achConnectionName[DEVIO_LEN_OBJECT_NAME+1];

	psPassport->psEquipment->sHeader.ulClients |= DEVIO_OSET_DISABLED;

	DevIODisconnect2(psPassport->psEquipment->sHeader.aucName, psPassport->psEquipment->sHeader.hHandle,
								DEVIO_ASYNCHRONE, &sStatus, &usObjectState,
								&sTime, &sDevIOId, achConnectionName);		

	return DEVIO_OK;
}

USHORT DevIORestartOSET(_PDEVIO_PASSPORT psPassport)
{
	psPassport->psEquipment->sHeader.ulClients &= ~DEVIO_OSET_DISABLED;

	return DEVIO_OK;
}


USHORT DevIOChannelExtendedConnection(	DEVIO_OBJECT_NUMBER usNumChannelInterface,
								DEVIO_OBJECT_NUMBER usNumChannel, DEVIO_OBJECT_NUMBER usNumParameters,
								_PDEVIO_PASSPORT psPassport,
								PCHAR pchCallAddress,
								USHORT usRetryNumber,
								USHORT usNbAvailable,
								ULONG ulDevIOSessionTime,
								ULONG ulDevIOInactivityDelay )
{
USHORT usErreur = DEVIO_OK  ;
_PDEVIO_CHANNEL_PARAMETERS pChannelParameters ;
_PDEVIO_CHANNEL pChannel ;
_PDEVIO_CHANNEL_INTERFACE pChannelInterface;
DEVIO_SRV_EXTEND_CNX sExtendCnx;
CHAR  achApiricName[LENMNEMO+1];


	pChannelInterface = &(	sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[usNumChannelInterface]);
	pChannel = &(	sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel]);
	if(usNumParameters != DEVIO_UNSIGNIFIANT)
	{
		pChannelParameters = &(sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[usNumParameters]);
		// si la liaison est de type série, elle est pourvue des paramètres COM
		sExtendCnx.sChannelParameters = *pChannelParameters ;
	}
	// information sur le canal sélectionné
	sExtendCnx.sChannelInterface = *pChannelInterface ;
	sExtendCnx.sChannel = *pChannel ;

	// on a precisé le nombre à l'appel de DevIOConnect2()....
	sExtendCnx.usRetryNumber = usRetryNumber;
	sExtendCnx.usNbAvailable = usNbAvailable;
	sExtendCnx.iCallback = 0;
 
	// Les paramêtres de controle de ligne, pour sécurité : soit passés en paramètres
	// soit  laissé par défaut comme dans la base..
	if(ulDevIOSessionTime)
	{
		sExtendCnx.sChannelParameters.ulTimeOutSession = ulDevIOSessionTime;
	}
   
	if(ulDevIOInactivityDelay)
	{
		sExtendCnx.sChannelParameters.ulInactivityDetectionDelay =	ulDevIOInactivityDelay ;
	}

	// Nom de l'interface équipement qui devra recevoir les données entrante sur le canal
	sprintf(sExtendCnx.aucEquipmentInterfaceName,"%s%s",
					pszDevIONameServeur,
					psPassport->psEquipmentInterface->sHeader.aucName);

	// Le nom de l'équipement:
	strcpy(sExtendCnx.aucEquipmentName,psPassport->psEquipment->sHeader.aucName);

	// L'adresse de l'équipement: (au sens protocole en générale)
	strcpy(sExtendCnx.aucEquipmentAddress,psPassport->psEquipment->aucAddress);
	// Les paramètres de l'équipement:
	strcpy(sExtendCnx.aucEquipmentParameters,psPassport->psEquipment->aucParameters);

	// L'adresse d'appel : numéro de téléphone ou autre... :
	strcpy( sExtendCnx.aucEquipmentCallAddress, pchCallAddress );

	// Id dynamique associé à la question pour association avec la réponse.
	sExtendCnx.sHeader.usClientRid = DevIOGetRid();
	
	// nom du canal
	strcpy(sExtendCnx.sHeader.aucChannelInterface,pChannel->sHeader.aucName);
	// passport de l'équipement
	sExtendCnx.sHeader.sPassport = *psPassport ;
	// type d'accès synchrone ou asynchrone.
	sExtendCnx.sHeader.usAcces = DEVIO_ASYNCHRONE ;
	
	sExtendCnx.sHeader.hClientHandle =  (_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID();

	DevIOLogMsg("DevIOChannelExtendedConnection","Send request connect on channel %s for %s / %s",pChannel->sHeader.aucName,
						sExtendCnx.aucEquipmentInterfaceName,sExtendCnx.aucEquipmentName);

	// envoyer la demande..
	sprintf(achApiricName,"%s%s",pszDevIONameServeur,pChannel->sHeader.aucName);

	DevIOIndexRequest(&sExtendCnx.sHeader, DEVIO_RID_EXTENDED_CONNECTION, achApiricName);

	usErreur  = MbxSendL(achApiricName,
							//pChannel->sHeader.aucName,
							DEVIO_RID_EXTENDED_CONNECTION,
								&sExtendCnx,sizeof(sExtendCnx), DEVIO_PRIORITY_HIGHT);

	if(usErreur)
	{
		
		//  on n'a pas trouvé l'interface Canal
		DevIODbSetChannelStatut("", usNumChannel,DEVIO_NOT_FOUND, sExtendCnx.aucEquipmentCallAddress );
		// on n'a pas trouvé le mutex..
		usErreur =  DEVIO_SYSTEM_ERROR ;
		
	}


return usErreur;
}

USHORT DevIOExtendConnectionTime(_PDEVIO_PASSPORT psPassport)
{
DEVIO_OBJECT_NUMBER usNumChannel, usNumChannelInterface, usNumParameters, usErreur = DEVIO_OK;
UCHAR	aucCallAddress[DEVIO_LEN_CALL_ADDRESS + 1];

	if (psPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION && psPassport->psEquipment->usChannelNumberInUse != DEVIO_UNSIGNIFIANT)
	{
		// sur quel canal est l'équipement ?
		usNumChannel = psPassport->psEquipment->usChannelNumberInUse;

		if (usNumChannel < sDevIODb[DEVIO_CHANNEL].ulNumber)
		{
			psPassport->psChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel]);

			usNumChannelInterface = psPassport->ulNumChannelInterface =
				psPassport->psChannel->usChannelInterfaceNumber;

			psPassport->psChannelInterface =
				&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[usNumChannelInterface]);

			memset(aucCallAddress, 0, DEVIO_LEN_CALL_ADDRESS + 1);
			usNumParameters = DEVIO_UNSIGNIFIANT;

			if (psPassport->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S)
			{
				strcpy(aucCallAddress, psPassport->psEquipment->aucCallAddress[psPassport->psEquipment->usEquipmentChannelOffset]);
				usNumParameters = psPassport->psEquipment->ausChannelParametersNumber[psPassport->psEquipment->usEquipmentChannelOffset];
			}

			// on tente avec cette configuration de réinitialiser le timer session du canal.
			DevIOChannelExtendedConnection(usNumChannelInterface,
				usNumChannel,
				usNumParameters,
				psPassport,
				aucCallAddress,
				0, 0, 0,
				0);

			// ré-indiquer  la connexion.
			// l'équipement est connecté physiquement et logiquement
			//A VERIFIER ******** DevIODbSetEquipementStatut("", psPassport->usNumEquipment, DEVIO_EQUIPMENT_CONNECTION);

			usErreur = DEVIO_OK;
		}
	}

	return usErreur;
}


extern USHORT DevIOSetCnxToArchives2( PVOID pvData, USHORT usRid, PSZ pszSource );


USHORT DevIOChannelConnection(DEVIO_OBJECT_NUMBER usNumChannelInterface,
								DEVIO_OBJECT_NUMBER usNumChannel, DEVIO_OBJECT_NUMBER usNumParameters,
								_PDEVIO_PASSPORT psPassport,
								PCHAR pchCallAddress,
								enum e_DEVIO_Access usAcces,
								BOOL bCreateSem,
								USHORT usRetryNumber,
								USHORT usNbAvailable,
								ULONG ulDevIOSessionTime,
								ULONG ulDevIOInactivityDelay,
								BOOL bCallback,
								ULONG ulContextCallback )
{
USHORT usErreur = DEVIO_OK  ;
_PDEVIO_CHANNEL_PARAMETERS pChannelParameters ;
_PDEVIO_CHANNEL pChannel ;
_PDEVIO_CHANNEL_INTERFACE pChannelInterface;
DEVIO_SRV_CNX	sCnx;
HANDLE hDevioSrvSynchrone ; // pour synchronisation avec la réception d'événements.
CHAR  achApiricName[LENMNEMO+1];

	memset( &sCnx, 0, sizeof sCnx );

	pChannelInterface = &(	sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[usNumChannelInterface]);
	pChannel = &(	sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel]);
	pChannelParameters = &(sDevIODb[DEVIO_CHANNEL_PARAMETERS].sMem.psChannelParameters[usNumParameters]);

	// si la liaison est de type série, elle est pourvue des paramètres COM
	sCnx.sChannelParameters = *pChannelParameters ;
	// information sur le canal sélectionné
	sCnx.sChannelInterface = *pChannelInterface ;
	sCnx.sChannel = *pChannel ;

	// on a precisé le nombre à l'appel de DevIOConnect2()....
	sCnx.usRetryNumber = usRetryNumber;
	sCnx.usNbAvailable = usNbAvailable;
	sCnx.iCallback = bCallback ? 1 : 0;
	sCnx.ulContext = ulContextCallback;
 
	// Les paramêtres de controle de ligne, pour sécurité : soit passés en paramètres
	// soit  laissé par défaut comme dans la base..
	if(ulDevIOSessionTime)
	{
		sCnx.sChannelParameters.ulTimeOutSession = ulDevIOSessionTime;
	}
   
	if(ulDevIOInactivityDelay)
	{
		sCnx.sChannelParameters.ulInactivityDetectionDelay =	ulDevIOInactivityDelay ;
	}

	// Nom de l'interface équipement qui devra recevoir les données entrante sur le canal
	sprintf(sCnx.aucEquipmentInterfaceName,"%s%s",
					pszDevIONameServeur,
					psPassport->psEquipmentInterface->sHeader.aucName);

	// Le nom de l'équipement:
	strcpy(sCnx.aucEquipmentName,psPassport->psEquipment->sHeader.aucName);

	// L'adresse de l'équipement: (au sens protocole en générale)
	strcpy(sCnx.aucEquipmentAddress,psPassport->psEquipment->aucAddress);
	// Les paramètres de l'équipement:
	strcpy(sCnx.aucEquipmentParameters, psPassport->psEquipment->aucParameters);
	strcpy(sCnx.aucEquipmentUser, psPassport->psEquipment->aucUser);
	strcpy(sCnx.aucEquipmentPassword, psPassport->psEquipment->aucPassword);

	// L'adresse d'appel : numéro de téléphone ou autre... :
	strcpy( sCnx.aucEquipmentCallAddress, pchCallAddress );

	// Id dynamique associé à la question pour association avec la réponse.
	sCnx.sHeader.usClientRid = DevIOGetRid();
	
	// nom du canal
	strcpy(sCnx.sHeader.aucChannelInterface,pChannel->sHeader.aucName);
	// passport de l'équipement
	sCnx.sHeader.sPassport = *psPassport ;
	// type d'accès synchrone ou asynchrone.
	sCnx.sHeader.usAcces = usAcces ;
	
	sCnx.sHeader.hClientHandle =  (_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID();


	DevIOLogMsg("DevIOChannelConnection","Send request connect on channel %s for %s / %s",pChannel->sHeader.aucName,
						sCnx.aucEquipmentInterfaceName,sCnx.aucEquipmentName);

	if(bCreateSem && (usAcces == DEVIO_SYNCHRONE) )
	{
		// initialiser le HANDLE du mutex d'attente synchrone . ce dernier sera
		// positionné par le thread d'attente (EVENT)
		// positionner le Mutex
		// créer un sémaphore pour attente blocante du retour synchrone.
		// le sémaphore sera positionner par le tread SERVEUR de réception des messages
		usErreur = DevIOSetSynchronous(&hDevioSrvSynchrone, sCnx.sHeader.hClientHandle);
		
		if(usErreur)
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}		

	if(!usErreur)
	{
		// demande en cours sur le canal
		DevIODbSetChannelStatut("", usNumChannel,DEVIO_BUSY, sCnx.aucEquipmentCallAddress );	
		// on indique l'ensemble des équipements de même adresse suivant les types d'IC,
		// comme busy sur ce canal
		DevIOStatusConnectAllEq(sCnx.aucEquipmentCallAddress,usNumChannel, DEVIO_BUSY);

		// envoyer la demande..
		sprintf(achApiricName,"%s%s",pszDevIONameServeur,pChannel->sHeader.aucName);

		DevIOIndexRequest(&sCnx.sHeader, DEVIO_RID_CONNECTION, achApiricName);

		usErreur  = MbxSendL(achApiricName,
							//pChannel->sHeader.aucName,
							DEVIO_RID_CONNECTION,
								&sCnx,sizeof(sCnx), DEVIO_PRIORITY_HIGHT);

		if(!usErreur)
		{
			DevIOSetCnxToArchives2( &sCnx, DEVIO_RID_CONNECTION, pszDevIONameServeur );
			// on a trouver l'interface 
			if(bCreateSem && (usAcces == DEVIO_SYNCHRONE))
			{
				// se placer en attente du retour mutex
				
				// !!!!! normalement on pourra utiliser ulTimeAttenteReponse pour
				// rendre non blocantes les applications en cas de problèmes...
				usErreur = DevIOWaitSynchronous(hDevioSrvSynchrone, SEM_INDEFINITE_WAIT);
				
				if(usErreur)
				{
					//  on n'a pas trouvé le sémaphore d'accès synchrone.
					DevIODbSetChannelStatut("", usNumChannel,DEVIO_SYSTEM_ERROR, sCnx.aucEquipmentCallAddress );
					// on n'a pas trouvé le mutex..
					usErreur = DEVIO_SYSTEM_ERROR ;
				}
			}
		}
		else
		{
			//  on n'a pas trouvé l'interface Canal
			DevIODbSetChannelStatut("", usNumChannel,DEVIO_NOT_FOUND, sCnx.aucEquipmentCallAddress );
			// on n'a pas trouvé le mutex..
			usErreur =  DEVIO_SYSTEM_ERROR ;
		}
	}
	else
	{
		// On attend le retour d'initialisation : on est en cours d'init
		DevIODbSetChannelStatut("", usNumChannel,DEVIO_SYSTEM_ERROR, sCnx.aucEquipmentCallAddress );
		usErreur =  DEVIO_NOT_FOUND ;
	}

return usErreur;
}


USHORT	DevIOServerEventCnx( PSZ pszSource, PDEVIO_SRV_CNX psCnx, USHORT usRid, BOOL bChannelConnected )
{
USHORT usErreur = DEVIO_OK  ;
_DEVIO_ID sDevIOId;
DEVIO_OBJECT_NUMBER usChannelInterfaceNumber;
_DEVIO_PASSPORT sEquipmentPassport;

	if ( psCnx->sHeader.sPassport.ulNumChannel != DEVIO_UNSIGNIFIANT )
	{
		usErreur =  DevIOGetIdentity(	psCnx->sHeader.aucChannelInterface,
										psCnx->sChannel.sHeader.hHandle,
										&sDevIOId);
		if(!usErreur)
		{
			// c'est le canal qui se connecte : connection entrante ou sur demande
			DevIODbSetChannelStatut(	psCnx->sHeader.aucChannelInterface,
										sDevIOId.ulObjectNumber,
										psCnx->sHeader.sStatus.usChannel,
										psCnx->aucEquipmentCallAddress );

			DevIOLogMsg("DevIOServerEventCnx","ChannelInterface %s Channel Status %s Retry %u Avail %u",psCnx->sHeader.aucChannelInterface,
												DevIOStatus2Text(psCnx->sHeader.sStatus.usChannel),psCnx->usRetryNumber, psCnx->usNbAvailable );
		}
	}

	if(!usErreur)
	{
		// JR ça plante, on peut ne pas avoir de pointeur psEquipement, si on n'a pas d'equipement
		// de précisé		
		if(psCnx->sHeader.sPassport.ulNumEquipment != DEVIO_UNSIGNIFIANT)
		{
			// Obtenir le passport sur l'équipement
			DevIOGetPassport(	DEVIO_NO_NAME,
								psCnx->sHeader.sPassport.psEquipment->sHeader.hHandle,
								&sEquipmentPassport );
		}

		// y a t-il un passport d'équipement
		if(psCnx->sHeader.sPassport.ulNumEquipment != DEVIO_UNSIGNIFIANT)
		{
			// c'est donc une CONNECTION sur demande du serveur
			// l'équipement  est connecté ou non.

			if(psCnx->sHeader.sPassport.psEquipment)
			{
				// ED le 23/4/2008 : timeout-inactivité en Autodécouverte et autoconf...
				if(psCnx->sHeader.sPassport.ulNumChannel != DEVIO_UNSIGNIFIANT)
				{
					// indice du canal concerné
					usChannelInterfaceNumber = 
						sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psCnx->sHeader.sPassport. \
												  ulNumChannel].usChannelInterfaceNumber;

					if ( psCnx->sHeader.sStatus.usChannel == DEVIO_CONNECTION )
					{
						// Pour une interface canal de type Ethernet (plusieurs cnx simultanément 
						// possibles), l'équipement n'est pas forcément connecté physiquement, même
						// si le canal l'est. Exemple : le canal est déjà connecté à deux équipements,
						// mais la connexion à un troisième n'est pas possible. Le status remonté
						// pour l'équipement par la couche canal est donc "déconnecté" alors que celui 
						// pour le canal est "connecté" (à cause des deux autres connexions).
						// Pour un canal de type Ethernet, il faut donc contrôler le status remonté 
						// pour l'équipement.

						if(	sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.
							  psChannelInterface[usChannelInterfaceNumber].usType != DEVIO_LNK_ETHERNET
						   || psCnx->sHeader.sStatus.usEquipment == DEVIO_CONNECTION )
						{
							//JRIT le 01/04/2020
							// on mémorise le passport de l'équipement (dans le cas du RTC, RNIS, RSxxx,
							// comme il n'y a qu'une connexion physique pour un seul équipement à la fois,
							// c'est donc le passport de l'équipement à la source de la connexion...)
						

							//JRIT le 01/04/2020 C'est pas vrai en ETHERNET et malheureusement l'ETHERNET passe ici depuis longtemps quand psCnx->sHeader.sStatus.usEquipment == DEVIO_CONNECTION  
							//IF pour eviter de mémoriser un passport PassportEquipmentFirstCnx qui ne veut rien dire pour un canal multi connexion comme TCPIP)
							if(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.
								psChannelInterface[usChannelInterfaceNumber].usType != DEVIO_LNK_ETHERNET)
									psDevIoChannelCnx[psCnx->sHeader.sPassport.ulNumChannel].sPassportEquipmentFirstCnx =
										sEquipmentPassport ;

							DevIODbSetEquipementStatut("",sEquipmentPassport.ulNumEquipment,DEVIO_CONNECTION);
		
							
							if(usRid == DEVIO_RID_CONNECTION)
							{
								// C'est un acquittement d'une connexion "physique sortante" => on connecte l'équipement
								// sujet à la connexion, au sens de l'IE..
								// au sens du protocole, on ne connecte que l'équipement qui est soumis à la connection de l'application
								DevIOConnectEquipment(	psCnx->sHeader.sPassport.psEquipment,
														psCnx->sHeader.sPassport.ulNumChannel,
														usRid,
														psCnx->sHeader.usAcces,
														FALSE,
														psCnx->aucEquipmentCallAddress,
														psCnx->iCallback == 1 );
							}
							else if(usRid == DEVIO_RID_UNSOLLICITED_CONNECTION)
							{
								// Vérifier d'où vient la connexion non sollicitée : équipement ou canal ?
								if ( bChannelConnected && sDevIOInitialisation.bCnxChannel )
								{
									DEVIO_OBJECT_NUMBER ulNumParameters, ulNumChannel = DEVIO_UNSIGNIFIANT, i;
									for ( i = 0; i < DEVIO_MAX_CHANNEL_EQ; ++i )
									{
										ulNumParameters = psCnx->sHeader.sPassport.psEquipment->ausChannelParametersNumber[i];
										ulNumChannel = psCnx->sHeader.sPassport.psEquipment->ausChannelNumber[i];
										if ( ulNumChannel == DEVIO_UNSIGNIFIANT || ulNumChannel == psCnx->sHeader.sPassport.ulNumChannel )
											break;
									}
									if ( i == DEVIO_MAX_CHANNEL_EQ )
										ulNumParameters = DEVIO_UNSIGNIFIANT;

									DevIOChannelConnection(	usChannelInterfaceNumber,
															psCnx->sHeader.sPassport.ulNumChannel,
															ulNumParameters,
															&psCnx->sHeader.sPassport,
															psCnx->aucEquipmentCallAddress,
															DEVIO_ASYNCHRONE,
															FALSE,
															1, 1,
															psCnx->sChannelParameters.ulTimeOutSession,
															psCnx->sChannelParameters.ulInactivityDetectionDelay,
															psCnx->iCallback == 1,
															psCnx->ulContext );
								}
								else if ( !bChannelConnected )
								{
									// C'est une indication de connexion non sollicitée : l'IE associée aux appels
									// entrants de l'IC à en charge d'identifier l'équipement appelant.

									// Suite à une identification d'un équipement entrant,
									// on déclenche la connexion auprès de l'IE pour que cette dernière reçoivent toute
									// les données propres à l'équipement.
									DevIOConnectEquipment(	psCnx->sHeader.sPassport.psEquipment,
															psCnx->sHeader.sPassport.ulNumChannel,
															usRid,
															DEVIO_ASYNCHRONE,
															FALSE,
															"null",
															psCnx->iCallback == 1);
								}
							}
							if ( psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S )
							{
								DevIOConnectAllEqTemporize(	psCnx->sHeader.sPassport.psEquipment->aucCallAddress[psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset],
															psCnx->sHeader.sPassport.ulNumChannel,
															usRid,
															DEVIO_ASYNCHRONE, FALSE, psCnx->iCallback == 1);

								// mettre à jour le statut de l'équipement + événements
								// tout les équipements de même adresse d'appel sont donc implicitement 
								// connectés physiquement "sur le même fil".
								DevIOStatusConnectAllEq(psCnx->sHeader.sPassport.psEquipment->aucCallAddress[psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset],
															psCnx->sHeader.sPassport.ulNumChannel,
															DEVIO_CONNECTION);
							}

							// si mode SYNCHRONE, l'application sera débloqué aprés retour de la demande de connexion équipement.
							// on ne fait donc rien sur le sémaphore
						}
						else if(psCnx->sHeader.sStatus.usEquipment == DEVIO_PROCEEDING)
						{
							// Dans le cas d'une cnx Ethernet serveur, le canal 
							// peut déjà être connecté alors que la connexion demandée est en cours.
							// Il faut donc prendre en compte le status de connexion de l'équipement (en cours).
							// tout les équipements de même adresse d'appel sont donc implicitement 
							// connectés "sur le même fil".
							if ( psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S )
							{
								DevIOStatusConnectAllEq(psCnx->sHeader.sPassport.psEquipment->aucCallAddress[psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset],
												  psCnx->sHeader.sPassport.ulNumChannel,
												  DEVIO_PROCEEDING);
							}
						}
						else if(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem. \
							  psChannelInterface[usChannelInterfaceNumber].usType == DEVIO_LNK_ETHERNET
						   && psCnx->sHeader.sStatus.usEquipment == DEVIO_CONNECTION) //JR je pense que c'est un ET logique!
						{
							// les couches IC ETHERNET supporte plusieurs connexion simultanées..
							// mettre à jour le statut de l'équipement + événements
							// tout les équipements de même adresse d'appel sont donc implicitement 
							// connectés physiquement "sur le même fil".
							if ( psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S )
							{
								DevIOStatusConnectAllEq(psCnx->sHeader.sPassport.psEquipment->aucCallAddress[psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset],
												  psCnx->sHeader.sPassport.ulNumChannel,
												  DEVIO_CONNECTION);
							}
							if(usRid == DEVIO_RID_CONNECTION)
							{
								// C'est un acquittement d'une connexion "physique sortante" => on connecte l'équipement
								// sujet à la connexion, au sens de l'IE..
								// au sens du protocole, on ne connecte que l'équipement qui est soumis à la connection de l'application
								DevIOConnectEquipment(psCnx->sHeader.sPassport.psEquipment,
														psCnx->sHeader.sPassport.ulNumChannel, usRid,
														psCnx->sHeader.usAcces, FALSE, "null", psCnx->iCallback == 1 );
							}
							else if(usRid == DEVIO_RID_UNSOLLICITED_CONNECTION)
							{
								// c'est une indication de connexion non sollicitée : l'IE associée aux appels
								// entrants de l'IC à en charge d'identifier l'équipement appelant.
								
								// Suite à une identificatin d'un équipement entrant,
								// on décenche la connexion auprès de l'IE pour que cette dernière reçoivent toute
								// les données propres à l'équipement.
								DevIOConnectEquipment(psCnx->sHeader.sPassport.psEquipment,
														psCnx->sHeader.sPassport.ulNumChannel,
														usRid,
														DEVIO_ASYNCHRONE,FALSE, "null", psCnx->iCallback == 1);
							}

							// si mode SYNCHRONE, l'application sera débloqué aprés retour de la demande de connexion équipement.
							// on ne fait donc rien sur le sémaphore
						}
						else
						{
							if ( psCnx->sHeader.sStatus.usChannel == DEVIO_NOT_AVAILABLE )
								psCnx->usNbAvailable -= 1 ;

							//JR ETHERNET la connexion n'a pas abouti mais le canal est connecté pour un autre equipement.

							// la CONNECTION n'a pas abouti sur ce canal.
							// on passe au canal suivant pour l'équipement source de la connexion
							if(psCnx->usRetryNumber)
							{
								//JR Attention je touche au connexion!
								DEVIO_OBJECT_NUMBER usSaveChannelNumberInUse;
								// une tentative en moins
								psCnx->usRetryNumber -= 1 ;

								usSaveChannelNumberInUse = sEquipmentPassport.psEquipment->usChannelNumberInUse;
								// plus de canal en cours pour cet équipement..
								DevIOLogMsg("DevIOServerEventCnx","(1) %s usChannelNumberInUse <- DEVIO_UNSIGNIFIANT",sEquipmentPassport.psEquipment->sHeader.aucName);
								sEquipmentPassport.psEquipment->usChannelNumberInUse = DEVIO_UNSIGNIFIANT;

								usErreur = DevIOConnectChannelAndEquipment(&sEquipmentPassport,
											psCnx->sHeader.usAcces,FALSE, // a ce stade si synchrone, le sémaphore est créé
											psCnx->usRetryNumber, psCnx->usNbAvailable, psCnx->sChannelParameters.ulTimeOutSession,
											psCnx->sChannelParameters.ulInactivityDetectionDelay,
											NULL,
											&sEquipmentPassport.psEquipment->usEquipmentChannelOffset,NULL, psCnx->iCallback == 1, psCnx->ulContext );

								//CT 120607: sur erreur, relache le flag pour redemander une connexion (tache)
								if (usErreur)
								{
									//JR Attention je touche au connexion!
									// On a loupé le retry sur un autre canal, on recupère notre contexte canal
									sEquipmentPassport.psEquipment->usChannelNumberInUse = usSaveChannelNumberInUse; 

									DevIOReleaseEquipmentCallConnectTask(sEquipmentPassport.ulNumEquipment);
								}

							}
							else
							{
								usErreur = DEVIO_MAX_ECHANGES;
								if ( psCnx->usNbAvailable == 0 )
									usErreur = DEVIO_NOT_AVAILABLE;
								DevIODbSetEquipementStatut("",sEquipmentPassport.ulNumEquipment,usErreur);
								DevIODbSetIoCnxChannel( sEquipmentPassport.psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );

								DevIOReleaseEquipmentCallConnectTask(sEquipmentPassport.ulNumEquipment);
							}

							if(usErreur)
							{
								// plus de tentatives possible ou erreur => on libère si SYNCHRONE..
								// synchrone ou asynchrone ?
								if(sEquipmentPassport.psEquipment->usChannelNumberInUse != DEVIO_UNSIGNIFIANT &&
										psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S )
								{
									// on indique la déconnexion pour tout les équipements en relation avec celui la..

									DevIOStatusConnectAllEq(psCnx->sHeader.sPassport.psEquipment->aucCallAddress[psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset],
															sEquipmentPassport.psEquipment->usChannelNumberInUse,
															DEVIO_DISCONNECTION);
								}

								if(psCnx->sHeader.usAcces == DEVIO_SYNCHRONE)
								{
									// terminé.. on libère le client qui est en attente sur sémaphore
									// créer un sémaphore pour attente blocante du retour synchrone.
									DevIOEndSynchronous(psCnx->sHeader.hClientHandle);
								}
							}
						}
					}
					else if(psCnx->sHeader.sStatus.usChannel == DEVIO_PROCEEDING)
					{
						//   Ce cas est utile pour les cnx ethernet
						//	 de type serveur: après une demande de connexion, le canal
						//	 est en attente sur une socket d'écoute. Pour pouvoir débloquer
						//   le canal avant qu'un client ne se soit connecté, il faut pouvoir
						//   faire une demande de déconnexion. Ceci n'est possible qu'en modifiant
						//   le status de l'équipement (autre que DEVIO_DISCONNECTION)
						//
						// La connexion est en cours

						// Si c'est un canal Ethernet, l'équipement doit avoir le même status
						if ( ( sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[usChannelInterfaceNumber].usType != DEVIO_LNK_ETHERNET ||
							psCnx->sHeader.sStatus.usEquipment == DEVIO_PROCEEDING ) &&
							psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S )
						{
							// mettre à jour le statut de l'équipement + événements
							// tout les équipements de même adresse d'appel sont donc implicitement 
							// connectés "sur le même fil".
							DevIOStatusConnectAllEq(psCnx->sHeader.sPassport.psEquipment->aucCallAddress[psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset],
											  psCnx->sHeader.sPassport.ulNumChannel,
											  DEVIO_PROCEEDING);
						}
					}
					else
					{
						// ED le 22/02/2008 : Attention, il se peut que l'équipement se soit connecté en appel entrant, sur un autre canal, durant le
						// temps de connexion sortante.
						// JR le 3//03/2008 : on test si on a eu une connexion logique|| ou une connexion physique (sur
						// un appel entrant en cour)
						if(	!DevIOStateConnection(DEVIO_NO_NAME,psCnx->sHeader.sPassport.psEquipment->sHeader.hHandle,NULL,NULL,NULL,NULL,NULL) &&
							psCnx->sHeader.sPassport.psEquipment->usStateConnection != DEVIO_CONNECTION )
						{
							if ( psCnx->sHeader.sStatus.usChannel == DEVIO_NOT_AVAILABLE )
								psCnx->usNbAvailable -= 1 ;

							// la CONNECTION n'a pas abouti sur ce canal.
							// on passe au canal suivant pour l'équipement source de la connexion
							if(psCnx->usRetryNumber)
							{
								DEVIO_OBJECT_NUMBER usSaveChannelInUse;
								USHORT usSaveChannelOffSet;
								// une tentative en moins
								psCnx->usRetryNumber -= 1 ;

								usSaveChannelInUse = sEquipmentPassport.psEquipment->usChannelNumberInUse;
								usSaveChannelOffSet = sEquipmentPassport.psEquipment->usEquipmentChannelOffset;
								// plus de canal en cours pour cet équipement..
								DevIOLogMsg("DevIOServerEventCnx","(2) %s usChannelNumberInUse <- DEVIO_UNSIGNIFIANT",sEquipmentPassport.psEquipment->sHeader.aucName);
								sEquipmentPassport.psEquipment->usChannelNumberInUse = DEVIO_UNSIGNIFIANT;

								usErreur = DevIOConnectChannelAndEquipment(&sEquipmentPassport,
											psCnx->sHeader.usAcces,FALSE, // a ce stade si synchrone, le sémaphore est créé
											psCnx->usRetryNumber, psCnx->usNbAvailable, psCnx->sChannelParameters.ulTimeOutSession,
											psCnx->sChannelParameters.ulInactivityDetectionDelay,
											NULL,
											&sEquipmentPassport.psEquipment->usEquipmentChannelOffset, NULL, psCnx->iCallback == 1, psCnx->ulContext);

								//CT 120607: sur erreur, relache le flag pour redemander une connexion (tache)
								if (usErreur)
								{
									//JR attention je touche au code!!!!
									// si on loupe le retry, on reste sur notre canal
									sEquipmentPassport.psEquipment->usChannelNumberInUse = usSaveChannelInUse;
									sEquipmentPassport.psEquipment->usEquipmentChannelOffset = usSaveChannelOffSet;

									DevIOReleaseEquipmentCallConnectTask(sEquipmentPassport.ulNumEquipment);
								}
							}
							else
							{
								usErreur = DEVIO_MAX_ECHANGES;
								if ( psCnx->usNbAvailable == 0 )
									usErreur = DEVIO_NOT_AVAILABLE;
								DevIOLogMsg("DevIOServerEventCnx","usErreur %s",DevIOStatus2Text(psCnx->sHeader.sStatus.usChannel));
								DevIODbSetEquipementStatut("",sEquipmentPassport.ulNumEquipment,usErreur);
								DevIODbSetIoCnxChannel( sEquipmentPassport.psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S);

								DevIOReleaseEquipmentCallConnectTask(sEquipmentPassport.ulNumEquipment);
							}

							if(usErreur)
							{
								// plus de tentatives possible ou erreur => on libère si SYNCHRONE..
								// synchrone ou asynchrone ?
								if ( sEquipmentPassport.psEquipment->usChannelNumberInUse != DEVIO_UNSIGNIFIANT &&
										psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S )
								{
									// on indique la déconnexion pour tout les équipements en relation avec celui la..
									DevIOStatusConnectAllEq(psCnx->sHeader.sPassport.psEquipment->aucCallAddress[psCnx->sHeader.sPassport.psEquipment->usEquipmentChannelOffset],
															sEquipmentPassport.psEquipment->usChannelNumberInUse,
															DEVIO_DISCONNECTION);
								}

								if(psCnx->sHeader.usAcces == DEVIO_SYNCHRONE)
								{
									// terminé.. on libère le client qui est en attente sur sémaphore
									// créer un sémaphore pour attente blocante du retour synchrone.
									DevIOEndSynchronous(psCnx->sHeader.hClientHandle);
								}
							}
						}
						else
						{
							// l'équipement s'est connecté sur un autre port, en entrant..
							if(psCnx->sHeader.usAcces == DEVIO_SYNCHRONE)
							{
								// terminé.. on libère le client qui est en attente sur sémaphore
								// créer un sémaphore pour attente blocante du retour synchrone.
								DevIOEndSynchronous(psCnx->sHeader.hClientHandle);
							}
						}
					}
				}
				else // psCnx->sHeader.sPassport.usNumChannel == DEVIO_UNSIGNIFIANT
				{
					// la déconnexion a déjà été faite...

					// MM Je crois (j'espère) qu'il s'agit plutot du cas d'un équipement sans canal
					if ( usRid == DEVIO_RID_UNSOLLICITED_CONNECTION && !bChannelConnected )
					{
						if ( psCnx->sHeader.sStatus.usEquipment == DEVIO_CONNECTION )
						{
							DevIODbSetEquipementStatut("",sEquipmentPassport.ulNumEquipment,DEVIO_CONNECTION);

							// C'est une indication de connexion non sollicitée : l'IE associée aux appels
							// entrants de l'IC à en charge d'identifier l'équipement appelant.

							// Suite à une identification d'un équipement entrant,
							// on déclenche la connexion auprès de l'IE pour que cette dernière reçoivent toute
							// les données propres à l'équipement.
							DevIOConnectEquipment(	psCnx->sHeader.sPassport.psEquipment,
													DEVIO_UNSIGNIFIANT,
													usRid,
													DEVIO_ASYNCHRONE,
													FALSE,
													"null",
													psCnx->iCallback == 1 );
						}
					}
				}
			}
		}
		else
		{
			// pas de passport d'équipement : s'il s'agit d'une CONNECTION RTC ou RNIS non sollicité,
			// on ne sait pas quel est l'équipement ou les équipements en réseau.. donc ne rien faire
			// par contre, si le canal est un canal PERMANENT (RSxxx), on connait tous les 
			// équipements qui lui sont attachés : tous ces équipements sont alors connectés.
			if(psCnx->sHeader.sStatus.usChannel == DEVIO_CONNECTION) 
			{
				// tout les équipements de même adresse d'appel sont donc implicitement connectés.
				DevIOStatusConnectAllEq("",psCnx->sHeader.sPassport.ulNumChannel, DEVIO_CONNECTION);
			}
		}
	}
	
return usErreur;

}


USHORT	DevIOServerEventCnxCallback( PSZ pszSource, PDEVIO_SRV_CNX psCnx, BOOL bImmediate )
{
USHORT usErreur = DEVIO_OK ;

	if (psCnx->sHeader.sPassport.ulNumChannel != DEVIO_UNSIGNIFIANT)
		DevIOLogMsg("DevIOServerEventCnxCallback", "Channel: <%s> - iCallback = %d", sDevIODb[DEVIO_CHANNEL].sMem.psChannel[psCnx->sHeader.sPassport.ulNumChannel].sHeader.aucName, psCnx->iCallback);
	else
		DevIOLogMsg("DevIOServerEventCnxCallback", "Channel: <> - iCallback = %d", psCnx->iCallback);

	if (bImmediate)
	{
		_DEVIO_STATUS usStatus;
		_DEVIO_STATE usObjectState;
		_DEVIO_ID sDevIOId;
		_DEVIO_TIME sTime;

		DevIOLogMsg("DevIOServerEventCnxCallback", "Calling back %s", psCnx->aucEquipmentName);
		DevIOConnect3(psCnx->aucEquipmentName, DEVIO_NO_HANDLE,
			DEVIO_ASYNCHRONE,
			0, 0, 0,
			&usStatus, &usObjectState,
			&sTime, &sDevIOId, NULL, TRUE, psCnx->sChannel.sHeader.aucName, psCnx->aucEquipmentCallAddress, psCnx->ulContext);
	}
	else
	{
		DevIOLogMsg("DevIOServerEventCnxCallback","Set equipment <%s> status to INCOMING_CALL", psCnx->aucEquipmentName);

		DevIODbSetEquipementStatut("", psCnx->sHeader.sPassport.ulNumEquipment, DEVIO_INCOMING_CALL);
	}

	return DEVIO_OK;
}

USHORT DevIOServerEventEquipmentConnection( UCHAR aucName[], PDEVIO_SRV_IOCTRL_EQUIPMENT psReqIOCtrlEquipment )
{
USHORT usErreur = DEVIO_OK ;
PDEVIO_DISCOVERY_EXTENSION psDiscoveryExtension;
PDEVIO_PLANNING_EXTENSION psPlanningExtension;
PDEVIO_DNC_EXTENSION psDncExtension;
PDEVIO_PLANNING_EXTENSION psControlExtension;
_PDEVIO_IOCTRL_EXTENSION psIoctrlExtension;
_DEVIO_PASSPORT sPassportEquipment;
DEVIO_OBJECT_NUMBER usNumChannel;
DEVIO_OBJECT_NUMBER usNetworkedEq;
BOOL bFindExtension = FALSE;

	// Un équipement en plus sur le canal ??
	//
	if(psReqIOCtrlEquipment->sEquipment[0].sStatus.usEquipment == DEVIO_EQUIPMENT_CONNECTION)
	{
		if(psReqIOCtrlEquipment->sHeader.sPassport.psChannel)
		{
			// l'équipement est attaché à un canal et est connecté...
			psDevIoChannelCnx[psReqIOCtrlEquipment->sHeader.sPassport.ulNumChannel].usNumberOfEquipementsConnected += 1 ;

			DevIOLogMsg("DevIOServerEventEquipmentConnection","%s Eq %s on Channel %s => usNumberOfEquipementsConnected = %u (?=%u)",
											aucName,
											psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
											psReqIOCtrlEquipment->sHeader.sPassport.psChannel->sHeader.aucName,
											psDevIoChannelCnx[ psReqIOCtrlEquipment->sHeader.sPassport.ulNumChannel ].usNumberOfEquipementsConnected,
											DevioGetNumberOfConnectedEquipmentsOn( psReqIOCtrlEquipment->sHeader.sPassport.ulNumChannel ) );

		}

		DevIODbSetIoStart(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName, "");

		// Mise à jour des entrées équipements reflétant l'état de connexion
		DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
							DEVIO_CNX_STATE,TRUE);
		if ( psReqIOCtrlEquipment->sEquipment[0].bCallback )
		{
			DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
								DEVIO_CNX_STATE_OUT,FALSE);
			DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
								DEVIO_CNX_STATE_IN,TRUE);
		}
		else
		{
			DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
								DEVIO_CNX_STATE_IN,FALSE);
			DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
								DEVIO_CNX_STATE_OUT,TRUE);
		}

		DevIODbSetIoStop();

		// ED le 24/8/2007 : on vérifie si l'on doit faire de l'auto découverte de cet équipement.
		// on vérifie s'il y a au moins une extension de client quelconque
		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.hHandle,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_CONTROL,&psControlExtension);

		if(usErreur != DEVIO_NOT_FOUND)
		{
			DevIOSendInterfaceEquipmentControlRequest(&(psReqIOCtrlEquipment->sHeader.sPassport),
														psControlExtension);
			bFindExtension = TRUE;
		}
		else
		{
			usErreur = DEVIO_OK;
		}


		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.hHandle,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_PLANNING,&psPlanningExtension);

		if(usErreur != DEVIO_NOT_FOUND)
		{
			usErreur = DevIOSendInterfaceEquipmentPlanningRequest(&(psReqIOCtrlEquipment->sHeader.sPassport),
														psPlanningExtension);

			if (usErreur != DEVIO_OK)
			{
				DevIOFreeAllPlanningRequest(&psReqIOCtrlEquipment->sHeader.sPassport);
			}
			bFindExtension = TRUE;
		}
		else
		{
			usErreur = DEVIO_OK;
		}

		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.hHandle,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_DNC,&psDncExtension);

		if(usErreur != DEVIO_NOT_FOUND)
		{
			DevIOSendInterfaceEquipmentDncRequest(&(psReqIOCtrlEquipment->sHeader.sPassport),
														psDncExtension);
		}
		else
		{
			usErreur = DEVIO_OK;
		}

		usErreur = DevIOGetExtension(DEVIO_NO_NAME,
							psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.hHandle,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_DISCOVERY,&psDiscoveryExtension);

		if(usErreur != DEVIO_NOT_FOUND)
		{
			DevIOSendInterfaceEquipmentDiscoveryRequest(&(psReqIOCtrlEquipment->sHeader.sPassport),
														psDiscoveryExtension);
			bFindExtension = TRUE;
		}
		else
		{
			usErreur = DEVIO_OK;
		}

		usErreur = DevIOGetExtension( DEVIO_NO_NAME,
							psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.hHandle,
							DEVIO_UNSIGNIFIANT_S, 
							DEVIO_REFERENCE_EXTENSION_IOCTRL, &psIoctrlExtension);

		if ( usErreur != DEVIO_NOT_FOUND )
		{
			CHAR pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
			_DEVIO_VALUE sValue;
			_DEVIO_TIME sTime;

			bFindExtension = TRUE;

			DevIOGetTime(&sTime);
			sValue.ul = 0;

			// positionne une eventuelle variable d'acquittement automatique WIT
			if(sDevIOInitialisation.bWitSetGrpEvt)
				DevIOCnxInAcqAlarmWIT( psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName, sTime );

			sprintf( pszObjectName, "%s%c%s", psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_ENTITY_IOCTRL );
			sValue.us = psIoctrlExtension->usIoctrlFunction;

			// L'accès à _IOCTRL doit être protégé (pour les pollings) => DevIOWrite utilise DbLock, DevIOWrite2 non
			if( DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL ))
					DevIOLogMsg( "DevIODbSetCnxInfoEq", "Error write data for ioctrl %u", psIoctrlExtension->usIoctrlFunction);
		}
		else
		{
			usErreur = DEVIO_OK;
		}
		if(	bFindExtension == TRUE && sDevIOInitialisation.bPollingInhibe )
		{
			CHAR pszObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
			_DEVIO_VALUE sValue;
			sprintf( pszObjectName, "%s%c%s", psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName, DEVIO_LONG_NAME_SEPARATION_CHAR, DEVIO_POLLING_COMMAND );
			sValue.b = FALSE;

			if( DevIOWrite2( pszObjectName, DEVIO_NO_HANDLE, DEVIO_MEMORY, &sValue, NULL, NULL, NULL, NULL ))
				DevIOLogMsg( "DevIODbSetCnxInfoEq", "Error write data for disable polling");
		}
	}
	else if(psReqIOCtrlEquipment->sEquipment[0].sStatus.usEquipment == DEVIO_EQUIPMENT_DISCONNECTION)
	{
		// pour synchro déterministe: RAZ des IOCTRL
		DevIODbSetIoCtrlEquipment(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
															DEVIO_OK);

		// l'équipement n'a pas pu être connecté.
		// Mise à jour des entrées équipements reflétant l'état de connexion
		DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
							DEVIO_CNX_COMMAND,FALSE);

		DevIORemoveAllEvents(&psReqIOCtrlEquipment->sHeader.sPassport.psEquipmentInterface->pPeriodicAcces,
							psReqIOCtrlEquipment->sHeader.sPassport.ulNumEquipment,
							psReqIOCtrlEquipment->sHeader.usAcces != DEVIO_SYNCHRONE);

		// on acquitte les Clients a l'initiative des demandes de Découverte.
		DevIOFreeAllDiscoveryRequest( &psReqIOCtrlEquipment->sHeader.sPassport );
		DevIOFreeAllIoctrlRequest( &psReqIOCtrlEquipment->sHeader.sPassport );
		DevIOFreeAllPlanningRequest(&psReqIOCtrlEquipment->sHeader.sPassport);
		DevIOFreeAllDncRequest(&psReqIOCtrlEquipment->sHeader.sPassport);
		DevIOFreeAllControlRequest(&psReqIOCtrlEquipment->sHeader.sPassport);

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqIOCtrlEquipment->sEquipment[0].hHandle,&sPassportEquipment);
		usNumChannel = sPassportEquipment.psEquipment->usChannelNumberInUse;

		if(usNumChannel != DEVIO_UNSIGNIFIANT)
		{
			_PDEVIO_CHANNEL pChannel;
			_PDEVIO_CHANNEL_INTERFACE pChannelInterface;

			pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel]);
			pChannelInterface =
				&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[pChannel->usChannelInterfaceNumber]);

			DevIOLogMsg("DevIOServerEventEquipmentConnection2","Equip = <%s> release %s => usNumberOfEquipementsConnected=%u (?=%u)",
				sPassportEquipment.sId.aucName,
				sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName,
				psDevIoChannelCnx[usNumChannel].usNumberOfEquipementsConnected,
				DevioGetNumberOfConnectedEquipmentsOn(usNumChannel));


			// deux cas de figure : les IC "multi-connexions destinataires" (exemple TCP-IP ETHERNET) 
			// et les IC mono-connexion-destinataires (RSxxx, RAS, TAPI).
			switch(pChannelInterface->usType )
			{
				case DEVIO_LNK_DIRECT		:
				case DEVIO_LNK_LS:			
				case DEVIO_LNK_ISDN:
				case DEVIO_LNK_RTC:
					// interfaces mono connexion..
 					if((psDevIoChannelCnx[usNumChannel].usNumberOfEquipementsConnected == 0) ||
						(DevioGetNumberOfConnectedEquipmentsOn(usNumChannel) == 0))
					{
						DevIOLogMsg("DevIOServerEventEquipmentConnection3","Equip = <%s> last connected (usNumberOfEquipementsConnected =%u) => Disconnect Channel",
									sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName,
									psDevIoChannelCnx[usNumChannel].usNumberOfEquipementsConnected);

						psDevIoChannelCnx[usNumChannel].usNumberOfEquipementsConnected = 0;


						// plus d'équipements connectés au sens de l'IE, sur ce canal...
						// => on déconnecte le canal.. : on lui redonne le passport de l'équipement à l'origine
						// de la "connexion physique" (Première connexion équipement sur le canal)
						DevIOGetPassport(DEVIO_NO_NAME,psDevIoChannelCnx[usNumChannel].sPassportEquipmentFirstCnx.sId.hObjectHandle,
													&(psDevIoChannelCnx[usNumChannel].sPassportEquipmentFirstCnx));
						if(psDevIoChannelCnx[usNumChannel].sPassportEquipmentFirstCnx.psEquipment)
						{
							DevIODisConnectChannel(&psDevIoChannelCnx[usNumChannel].sPassportEquipmentFirstCnx,
									usNumChannel, DEVIO_ASYNCHRONE, FALSE, psReqIOCtrlEquipment->sEquipment[0].aucEquipmentCallAddress);
						}
						// 2) le passport de l'équipement courant..
						else
						{
							DevIODisConnectChannel(&sPassportEquipment, usNumChannel, DEVIO_ASYNCHRONE, FALSE, psReqIOCtrlEquipment->sEquipment[0].aucEquipmentCallAddress);
						}
					}
					else
					{
						DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE,FALSE);
						DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE_OUT,FALSE);
						DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE_IN,FALSE);
					}
					break;
				case DEVIO_LNK_ETHERNET:
					usNetworkedEq = DevioGetNumberOfConnectEquipmentsWithSameCallAdd(sPassportEquipment.psEquipment);
					DevIOLogMsg("DevIOServerEventEquipmentConnection4","Equip = <%s> release %s => Networked connected Equipment number = %u)",
									sPassportEquipment.sId.aucName,
									sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName,
									usNetworkedEq);
					// interface multi-connexion : on déconnecte les équipements un à un..
					if(usNetworkedEq == 0) // sauf si il y a encore des équipements connectés avec cette Call Address
					{
						DevIOLogMsg("DevIOServerEventEquipmentConnection5","Equip = <%s> release %s  =>Networked connected Equipment number = %u => Disconnect Channel)",
									sPassportEquipment.sId.aucName,
									sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName,
									usNetworkedEq);
						DevIODisConnectChannel(&sPassportEquipment,
									usNumChannel, DEVIO_ASYNCHRONE, FALSE, psReqIOCtrlEquipment->sEquipment[0].aucEquipmentCallAddress);
					}
					else
					{
						DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE,FALSE);
						DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE_OUT,FALSE);
						DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
											DEVIO_CNX_STATE_IN,FALSE);
					}
					break;
			}
		}
		else
		{
			DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
								DEVIO_CNX_STATE,FALSE);
			DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
								DEVIO_CNX_STATE_OUT,FALSE);
			DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
								DEVIO_CNX_STATE_IN,FALSE);
			DevIODbSetEquipementStatut("",
									psReqIOCtrlEquipment->sHeader.sPassport.sId.ulObjectNumber,
									DEVIO_DISCONNECTION);
		}
	}

	if(psReqIOCtrlEquipment->sHeader.usAcces == DEVIO_SYNCHRONE)
	{
		// terminé.. on libère le client qui est en attente sur sémaphore
		// créer un sémaphore pour attente blocante du retour synchrone.
		DevIOEndSynchronous(psReqIOCtrlEquipment->sHeader.hClientHandle);
	}

return usErreur;
}

USHORT DevIOServerEventEquipmentUnsollicitedConnection(UCHAR aucName[],
								 PDEVIO_SRV_IOCTRL_EQUIPMENT psReqIOCtrlEquipment)
{
USHORT usErreur = DEVIO_OK ;
DEVIO_OBJECT_NUMBER usCmpChannel;
_DEVIO_PASSPORT sPassportEquipment;
DEVIO_OBJECT_NUMBER usNumChannel;
USHORT usNetworkedEq;
/*
_DEVIO_PASSPORT sPassport;

	usErreur = DevIOGetPassport(psEquipment->sHeader.aucName,
								DEVIO_NO_HANDLE,&sPassport) ;
*/
	DevIOLogMsg("DevIOServerEventEquipmentUnsollicitedConnection","Eq %s Status %s",
				psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
				DevIOStatus2Text(psReqIOCtrlEquipment->sEquipment[0].sStatus.usEquipment));


	// Un équipement en plus sur le canal ??
	if(psReqIOCtrlEquipment->sEquipment[0].sStatus.usEquipment == DEVIO_EQUIPMENT_CONNECTION)
	{
/*		if(psReqIOCtrlEquipment->sHeader.sPassport.psChannel)
		{
			DevIOLogMsg("DevIOServerEventEquipmentUnsollicitedConnection1","Eq %s Channel %u Cmp=%u",
				psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
				psReqIOCtrlEquipment->sHeader.sPassport.usNumChannel,
				psDevIoChannelCnx[psReqIOCtrlEquipment->sHeader.sPassport.usNumChannel].usNumberOfEquipementsConnected);

			// l'équipement est attaché à un canal et est connecté...
			psDevIoChannelCnx[psReqIOCtrlEquipment->sHeader.sPassport.usNumChannel].usNumberOfEquipementsConnected += 1 ;
		}
		else
		{
*/			DevIOLogMsg("DevIOServerEventEquipmentUnsollicitedConnection2","Eq %s @Canal=<%s> IC=<%s>",
				psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,psReqIOCtrlEquipment->sHeader.aucChannelAddress,
				psReqIOCtrlEquipment->sHeader.aucChannelInterface);

			// ED le 12 Avril : ajout de ce else {} pour traiter les appels entrants sur des ports autres que ceux 
			// affectés à l'équipement en sortant..

			// pas de passport équipement : c'est peut-être un appel entrant sur un canal autre que 
			// ceux affectés en sortant.. On recherche ce canal...
			for(usCmpChannel = 0 ; usCmpChannel < sDevIODb[DEVIO_CHANNEL].ulNumber ; usCmpChannel++)
			{
				if(_stricmp(psReqIOCtrlEquipment->sHeader.aucChannelAddress,
							sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmpChannel].aucAddress) == 0)
				{
					// c'est la même adresse : est-ce la même interface = nom du canal
					if(_stricmp(&psReqIOCtrlEquipment->sHeader.aucChannelInterface[strlen(pszDevIONameServeur)],
						sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmpChannel].sHeader.aucName) == 0)
					{
						// c'est la bonne....l'équipement est donc en communication sur ce canal.
						psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->usChannelNumberInUse = usCmpChannel;

						// ajout CF 12/11/07 un équipement est connecté sur à un canal
						psDevIoChannelCnx[usCmpChannel].usNumberOfEquipementsConnected += 1 ;

						DevIOLogMsg("DevIOServerEventEquipmentUnsollicitedConnection3","Eq %s Channel %s usNumberOfEquipementsConnected=%u (?=%u)",
							psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
							sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usCmpChannel].sHeader.aucName,
							psDevIoChannelCnx[usCmpChannel].usNumberOfEquipementsConnected,
							DevioGetNumberOfConnectedEquipmentsOn(usCmpChannel));
						break;
					}
				}
			}
/*		}*/

		// Mise à jour des entrées équipements reflétant l'état de connexion
		DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
							DEVIO_CNX_STATE,TRUE);
		DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
							DEVIO_CNX_STATE_OUT,FALSE);
		DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
							DEVIO_CNX_STATE_IN,TRUE);
	}
	else if(psReqIOCtrlEquipment->sEquipment[0].sStatus.usEquipment == DEVIO_EQUIPMENT_DISCONNECTION)
	{
		// pour synchro déterministe: RAZ des IOCTRL
		DevIODbSetIoCtrlEquipment(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
															DEVIO_OK);

		// l'équipement n'a pas pu être connecté.
		// Mise à jour des entrées équipements reflétant l'état de connexion
		DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
							DEVIO_CNX_STATE,FALSE);
		DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
							DEVIO_CNX_STATE_OUT,FALSE);
		DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
							DEVIO_CNX_STATE_IN,FALSE);
		DevIODbSetCnxInfoEq(psReqIOCtrlEquipment->sHeader.sPassport.psEquipment->sHeader.aucName,
							DEVIO_CNX_COMMAND,FALSE);

		DevIORemoveAllEvents(&psReqIOCtrlEquipment->sHeader.sPassport.psEquipmentInterface->pPeriodicAcces,
							psReqIOCtrlEquipment->sHeader.sPassport.ulNumEquipment,
							psReqIOCtrlEquipment->sHeader.usAcces != DEVIO_SYNCHRONE);

		// on acquitte les Clients a l'initiative des demandes de Découverte.
		DevIOFreeAllDiscoveryRequest( &psReqIOCtrlEquipment->sHeader.sPassport );
		DevIOFreeAllIoctrlRequest( &psReqIOCtrlEquipment->sHeader.sPassport );
		DevIOFreeAllPlanningRequest(&psReqIOCtrlEquipment->sHeader.sPassport);
		DevIOFreeAllDncRequest(&psReqIOCtrlEquipment->sHeader.sPassport);
		DevIOFreeAllControlRequest(&psReqIOCtrlEquipment->sHeader.sPassport);

		usErreur = DevIOGetPassport(DEVIO_NO_NAME,psReqIOCtrlEquipment->sEquipment[0].hHandle,&sPassportEquipment);
		usNumChannel = sPassportEquipment.psEquipment->usChannelNumberInUse;

		if(usNumChannel != DEVIO_UNSIGNIFIANT)
		{
			_PDEVIO_CHANNEL pChannel;
			_PDEVIO_CHANNEL_INTERFACE pChannelInterface;

			pChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel]);
			pChannelInterface =
				&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[pChannel->usChannelInterfaceNumber]);

			DevIOLogMsg("DevIOServerEventEquipmentUnsollicitedConnection4","Equip = <%s> release %s => usNumberOfEquipementsConnected=%u (?=%u)",
				sPassportEquipment.sId.aucName,
				sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName,
				psDevIoChannelCnx[usNumChannel].usNumberOfEquipementsConnected,
				DevioGetNumberOfConnectedEquipmentsOn(usNumChannel));


			// deux cas de figure : les IC "multi-connexions destinataires" (exemple TCP-IP ETHERNET) 
			// et les IC mono-connexion-destinataires (RSxxx, RAS, TAPI).
			switch(pChannelInterface->usType )
			{
				case DEVIO_LNK_DIRECT		:
				case DEVIO_LNK_LS:			
				case DEVIO_LNK_ISDN:
				case DEVIO_LNK_RTC:
					// interfaces mono connexion..
 					if((psDevIoChannelCnx[usNumChannel].usNumberOfEquipementsConnected == 0) ||
						(DevioGetNumberOfConnectedEquipmentsOn(usNumChannel) == 0))
					{
						DevIOLogMsg("DevIOServerEventEquipmentUnsollicitedConnection5","Equip = <%s> last connected (usNumberOfEquipementsConnected =%u) => Disconnect Channel",
									sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName,
									psDevIoChannelCnx[usNumChannel].usNumberOfEquipementsConnected);

						psDevIoChannelCnx[usNumChannel].usNumberOfEquipementsConnected = 0;


						// plus d'équipements connectés au sens de l'IE, sur ce canal...
						// => on déconnecte le canal.. : on lui redonne le passport de l'équipement à l'origine
						// de la "connexion physique" (Première connexion équipement sur le canal)
						DevIOGetPassport(DEVIO_NO_NAME,psDevIoChannelCnx[usNumChannel].sPassportEquipmentFirstCnx.sId.hObjectHandle,
													&(psDevIoChannelCnx[usNumChannel].sPassportEquipmentFirstCnx));
						if(psDevIoChannelCnx[usNumChannel].sPassportEquipmentFirstCnx.psEquipment)
						{
							DevIODisConnectChannel(&psDevIoChannelCnx[usNumChannel].sPassportEquipmentFirstCnx,
									usNumChannel, DEVIO_ASYNCHRONE, FALSE, psReqIOCtrlEquipment->sEquipment[0].aucEquipmentCallAddress);
						}
						// 2) le passport de l'équipement courant..
						else
						{
							DevIODisConnectChannel(&sPassportEquipment, usNumChannel, DEVIO_ASYNCHRONE, FALSE, psReqIOCtrlEquipment->sEquipment[0].aucEquipmentCallAddress);
						}
					}
					break;
				case DEVIO_LNK_ETHERNET:
					usNetworkedEq = DevioGetNumberOfConnectEquipmentsWithSameCallAdd(sPassportEquipment.psEquipment);
					DevIOLogMsg("DevIOServerEventEquipmentUnsollicitedConnection6","Equip = <%s> release %s => Networked connected Equipment number = %u)",
									sPassportEquipment.sId.aucName,
									sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName,
									usNetworkedEq);
					// interface multi-connexion : on déconnecte les équipements un à un..
					if(usNetworkedEq == 0) // sauf si il y a encore des équipements connectés avec cette Call Address
					{
						DevIOLogMsg("DevIOServerEventEquipmentUnsollicitedConnection7","Equip = <%s> release %s  =>Networked connected Equipment number = %u => Disconnect Channel)",
									sPassportEquipment.sId.aucName,
									sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName,
									usNetworkedEq);
						DevIODisConnectChannel(&sPassportEquipment,
									usNumChannel, DEVIO_ASYNCHRONE, FALSE, psReqIOCtrlEquipment->sEquipment[0].aucEquipmentCallAddress);
					}
					break;
			}
		}
		else
		{
			DevIODbSetEquipementStatut("",
									psReqIOCtrlEquipment->sHeader.sPassport.sId.ulObjectNumber,
									DEVIO_DISCONNECTION);
		}
	}

return usErreur;
}

USHORT DevIOServerEventEquipment(UCHAR aucName[],
								 PDEVIO_SRV_IOCTRL_EQUIPMENT psReqIOCtrlEquipment)
{
USHORT usErreur = DEVIO_OK ;


	switch(psReqIOCtrlEquipment->sIoCtrl.usFunction)
	{
	case DEVIO_CNX :
		DevIOLogMsg("DevIOServerEventEquipment","Name %s Function DEVIO_CNX",aucName);

		// acquittement de la connexion équipement
		// mettre à jour le statut : un seul équipement par requête IOCTRL de CNX/DCNX
		DevIODbSetEquipementStatut(NULL,
								psReqIOCtrlEquipment->sHeader.sPassport.sId.ulObjectNumber,
								psReqIOCtrlEquipment->sEquipment[0].sStatus.usEquipment);

		DevIOServerEventEquipmentConnection(aucName,psReqIOCtrlEquipment);
		break;
	case DEVIO_CNX_UNSOLLICITED :
		DevIOLogMsg("DevIOServerEventEquipment","Name %s Function DEVIO_CNX_UNSOLLICITED",aucName);

		// mettre à jour le statut : un seul équipement par requête IOCTRL de CNX/DCNX, connection "IE"
		DevIODbSetEquipementStatut(NULL,
								psReqIOCtrlEquipment->sHeader.sPassport.sId.ulObjectNumber,
								psReqIOCtrlEquipment->sEquipment[0].sStatus.usEquipment);

		DevIOServerEventEquipmentUnsollicitedConnection(aucName,psReqIOCtrlEquipment);
		break;
	case DEVIO_DISCNX :
	case DEVIO_DCNX_UNSOLLICITED :
		DevIOLogMsg("DevIOServerEventEquipment","Name %s Function DEVIO_DCNX%s", aucName, psReqIOCtrlEquipment->sIoCtrl.usFunction == DEVIO_DCNX_UNSOLLICITED ? " (UNSOLLICITED)" : "");

		// acquittement de la déconnexion équipement
		DevIOServerEventEquipmentDisconnection(aucName, psReqIOCtrlEquipment, psReqIOCtrlEquipment->sIoCtrl.usFunction == DEVIO_DCNX_UNSOLLICITED);
		break;
	}

return usErreur;
}




USHORT	DevIOStatusConnectAllEq(CHAR aucCallAddress[], DEVIO_OBJECT_NUMBER usNumChannel, USHORT usCnxStatus)
{
USHORT usErreur =DEVIO_OK;
USHORT usCmpChannel;
DEVIO_OBJECT_NUMBER usCmp;
DEVIO_OBJECT_NUMBER usChannelInterfaceNumber;
USHORT usOffset;

	// le numéro ou l'adresse d'appel CallAddress vient d'être connecté sur le canal usNumChannel.
	// tout les équipements de même CallAddress sont donc automatiquement connectés "physiquement"

	// Récupération du numéro de l'interface canal
	usChannelInterfaceNumber = 	sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].usChannelInterfaceNumber;

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmp++)
	{
		// C'est le type de l'interface canal qu'il faut tester
		// Le type lnk de l'équipement ne peut être utilisé. En effet, plusieurs
		// canaux de type différents peuvent être utilisés pour un même équipement.
		// switch(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].usLinkType)
		switch(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[usChannelInterfaceNumber].usType)
		{
		case DEVIO_LNK_RTC :
		case DEVIO_LNK_ISDN :
		case DEVIO_LNK_ETHERNET :  
			for(usOffset = 0 ; usOffset < DEVIO_MAX_CHANNEL_EQ ; usOffset++)
			{
				if((sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].ausChannelNumber[usOffset] == usNumChannel)
					&&
					(_stricmp(aucCallAddress,
					sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].aucCallAddress[usOffset])==0)) 
				{
					DevIOLogMsg("DevIOStatusConnectAllEq","%s idem %s => Channel = %s",
							aucCallAddress,sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].sHeader.aucName,
							sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName );

				
					sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].usChannelNumberInUse = usNumChannel;
					// L'équipement prend ce status
					DevIODbSetEquipementStatut("",usCmp,usCnxStatus);			
					break;
				}
			}
			break ;

		case DEVIO_LNK_DIRECT:
		case DEVIO_LNK_LS :
			for(usCmpChannel = 0 ; usCmpChannel < DEVIO_MAX_CHANNEL_EQ ; usCmpChannel++)
			{
				if(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].ausChannelNumber[usCmpChannel] == 
						usNumChannel )
				{
					// l'équipement est connecté à ce canal : ne pas oublier qu'un équipement peut
					// être connecté par plusieurs ports dans le cas de redondance
					
					sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].usChannelNumberInUse =
																		usNumChannel;
					// statut de l'équipement
					DevIODbSetEquipementStatut("",usCmp,usCnxStatus);			
				}
			}

			break;

		default :
			break ;
		}
	}

return usErreur;
}

USHORT	DevIOConnectEquipment(	_PDEVIO_EQUIPMENT psEquipment,
								DEVIO_OBJECT_NUMBER usNumChannel,
								USHORT usRid,
								enum e_DEVIO_Access usAcces,
								BOOL bCreateSem,
								PCHAR pszDefaultCallAddress,
								BOOL bCallback )
{
USHORT usErreur =DEVIO_OK;
DEVIO_SRV_IOCTRL_EQUIPMENT sSrvEquipment;
_DEVIO_PASSPORT sPassport;
DEVIO_OBJECT_NUMBER usChannelInterfaceNumber;
UCHAR  achApiricName[LENMNEMO+1];
HANDLE hDevioSrvSynchrone ; // pour synchronisation avec la réception d'événements.
USHORT usCmpCanal;

	usErreur = DevIOGetPassport(psEquipment->sHeader.aucName,
								DEVIO_NO_HANDLE,&sPassport) ;

	if(usErreur != DEVIO_NOT_FOUND)
	{
		//DevIODbSetEquipementStatut("",sPassport.usNumEquipment,DEVIO_BUSY);
		if(sPassport.psEquipmentInterface)
		{
			// equipement non interne
			memset(&sSrvEquipment,0,sizeof(sSrvEquipment));

			// Id dynamique associé à la question pour association avec la réponse.
			sSrvEquipment.sHeader.usClientRid = DevIOGetRid();
			
			if(usNumChannel != DEVIO_UNSIGNIFIANT)
			{
				sPassport.psEquipment->usChannelNumberInUse = usNumChannel;
				// numéro de l'interface
				usChannelInterfaceNumber = 
					sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].usChannelInterfaceNumber;

				// nom du canal et de l'interface canal
				sprintf(sSrvEquipment.sHeader.aucChannelInterface,"%s%s",
						pszDevIONameServeur,
						sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName);
				strcpy(sSrvEquipment.sHeader.aucChannelAddress,
					sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].aucAddress);

				DevIOLogMsg("DevIOConnectEquipment","Send request connect %s on channel %s / %s",sPassport.sId.aucName,
					sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName,
					sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].aucAddress);

			}
			else
			{
				DevIOLogMsg("DevIOConnectEquipment","Send request connect %s  usNumChannel == DEVIO_UNSIGNIFIANT",sPassport.sId.aucName);
			}

			// passport de l'équipement
			sSrvEquipment.sHeader.sPassport = sPassport ;

			sSrvEquipment.sIoCtrl.usClass = DEVIO_CNX ;	
			// @@ BG 30/06/06
			// si appel non sollicite
			if(bCallback == TRUE || usRid == DEVIO_RID_UNSOLLICITED_CONNECTION)
			{
				sSrvEquipment.sIoCtrl.usFunction = DEVIO_CNX_UNSOLLICITED ;				
			}
			else
			{
				sSrvEquipment.sIoCtrl.usFunction = DEVIO_CNX ;				
			}
			sSrvEquipment.usNumberOfEquipment = 1 ; // un équipement
			// les statuts seront retournés par l'interface.

/* ED 10/4/2007, suite.... */
			if(sPassport.psEquipment->usChannelNumberInUse != DEVIO_UNSIGNIFIANT)
			{
				// Attention: le canal entrant peut ne pas être référencé dans l'équipement. Ne pas effacer la call address existante.

				// un canal => un CALL @
				usCmpCanal = sPassport.psEquipment->usEquipmentChannelOffset;
				if (usCmpCanal == DEVIO_UNSIGNIFIANT_S)
				{
					for (usCmpCanal = 0; usCmpCanal < DEVIO_MAX_CHANNEL_EQ; usCmpCanal++)
					{
						if (sPassport.psEquipment->ausChannelNumber[usCmpCanal] == sPassport.psEquipment->usChannelNumberInUse)
						{
							sPassport.psEquipment->usEquipmentChannelOffset = usCmpCanal;
							break;
						}
					}
				}
				if (usCmpCanal < DEVIO_MAX_CHANNEL_EQ)
					DevIOSetSrvEquipment(&sSrvEquipment.sEquipment[0], psEquipment, sPassport.psEquipment->aucCallAddress[usCmpCanal], bCallback);
				else
					DevIOSetSrvEquipment(&sSrvEquipment.sEquipment[0], psEquipment, pszDefaultCallAddress, bCallback);

				DevIODbSetIoCnxChannel(sPassport.psEquipment->sHeader.aucName,usCmpCanal);
			}
			else
			{
				// pas de canal => première call @
				DevIOSetSrvEquipment(&sSrvEquipment.sEquipment[0], psEquipment, sPassport.psEquipment->aucCallAddress[0], bCallback);

				memcpy(&sSrvEquipment.sEquipment[0].aucCallAddress, &sPassport.psEquipment->aucCallAddress, sizeof(sPassport.psEquipment->aucCallAddress));
				memcpy(&sSrvEquipment.sEquipment[0].ausChannelNumber, &sPassport.psEquipment->ausChannelNumber, sizeof(sPassport.psEquipment->ausChannelNumber));
				memcpy(&sSrvEquipment.sEquipment[0].ausChannelParametersNumber, &sPassport.psEquipment->ausChannelParametersNumber, sizeof(sPassport.psEquipment->ausChannelParametersNumber));
			}

/* ED 10/4/2007, fin.... */

			sPassport.psEquipment->usNumberOfHistoricalsInProcessSinceLastIOCTRL = 0;
			sPassport.psEquipment->usNumberOfHistoricalsCompleteSinceLastIOCTRL = 0 ;
			sPassport.psEquipment->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL = 0;
			sPassport.psEquipment->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL =0;
			sPassport.psEquipment->usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL  =0;
			sPassport.psEquipment->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL=0;

			// type d'accès asynchrone.
			sSrvEquipment.sHeader.usAcces = usAcces ;
	
			sSrvEquipment.sHeader.hClientHandle = (_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID() ;
			
			if(bCreateSem && (usAcces == DEVIO_SYNCHRONE) )
			{
				// on doit créer l sémaphore d'attente blocante de confirmation de connexion/déconnexion
				// équipement.
				// le sémaphore sera positionner par le tread SERVEUR de réception des messages
				usErreur = DevIOSetSynchronous(&hDevioSrvSynchrone, sSrvEquipment.sHeader.hClientHandle);

				if(usErreur)
				{
					usErreur = DEVIO_SYSTEM_ERROR ;
				}
			}

			//ED30112005 : pour permettre un même nom sur une même machine (multiserveur)
			sprintf(achApiricName,"%s%s",pszDevIONameServeur,sPassport.psEquipmentInterface->sHeader.aucName);

			DevIOIndexRequest(&sSrvEquipment.sHeader, DEVIO_RID_EQUIPMENT, achApiricName);

			// emettre la demande vers l'interface
			usErreur  = MbxSendL(achApiricName,
								//sPassport.psEquipmentInterface->sHeader.aucName,
										DEVIO_RID_EQUIPMENT,
										&sSrvEquipment,sizeof(sSrvEquipment), 
										DEVIO_PRIORITY_MIDLE_HIGHT);

			if(bCreateSem && (usAcces == DEVIO_SYNCHRONE))
			{
				// se placer en attente du retour mutex
				
				// !!!!! normalement on pourra utiliser ulTimeAttenteReponse pour
				// rendre non blocantes les applications en cas de problèmes...
				usErreur = DevIOWaitSynchronous(hDevioSrvSynchrone, SEM_INDEFINITE_WAIT);
				
				if(usErreur)
				{
					//  on n'a pas trouvé le sémaphore d'accès synchrone.
					// on n'a pas trouvé le mutex..
					usErreur = DEVIO_SYSTEM_ERROR ;
				}
			}
		}
		else
		{
			// ED le 12/06/2005
			// pas de protocole : connexion implicite
			DevIODbSetEquipementStatut("",sPassport.ulNumEquipment,DEVIO_EQUIPMENT_CONNECTION);
		}
	}

return usErreur;
}

USHORT	DevIOConnectAllEqTemporize(CHAR aucCallAddress[], DEVIO_OBJECT_NUMBER usNumChannel,USHORT usRid,enum e_DEVIO_Access usAcces,BOOL bCreateSem, BOOL bCallback)
{
USHORT usErreur =DEVIO_OK;
DEVIO_OBJECT_NUMBER usCmp;
DEVIO_OBJECT_NUMBER usChannelInterfaceNumber;
USHORT usOffset;

	// le numéro ou l'adresse d'appel CallAddress vient d'être connecté sur le canal usNumChannel.
	// tout les équipements de même CallAddress sont donc automatiquement connectés "physiquement"

	// Récupération du numéro de l'interface canal
	usChannelInterfaceNumber = 	sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].usChannelInterfaceNumber;

	for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_EQUIPMENT].ulNumber ; usCmp++)
	{
		// C'est le type de l'interface canal qu'il faut tester
		// Le type lnk de l'équipement ne peut être utilisé. En effet, plusieurs
		// canaux de type différents peuvent être utilisés pour un même équipement.
		// switch(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].usLinkType)
		switch(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[usChannelInterfaceNumber].usType)
		{
		case DEVIO_LNK_RTC :
		case DEVIO_LNK_ISDN :
		case DEVIO_LNK_ETHERNET :  
			for(usOffset = 0 ; usOffset < DEVIO_MAX_CHANNEL_EQ ; usOffset++)
			{
				if( sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].ausChannelNumber[usOffset] == usNumChannel &&
					_stricmp(aucCallAddress, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].aucCallAddress[usOffset]) == 0 &&
					sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].usStateConnection == DEVIO_TEMPORIZE) 
				{
					DevIOLogMsg("DevIOConnectAllEqTemporize","%s idem %s => Channel = %s",
							aucCallAddress,sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].sHeader.aucName,
							sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel].sHeader.aucName );

				
					sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp].usChannelNumberInUse = usNumChannel;

					DevIOConnectEquipment(&(sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usCmp]), usNumChannel,
											usRid, usAcces, bCreateSem, "null", bCallback);
						
					break;
				}
			}
			break ;

		default :
			break ;
		}
	}

return usErreur;
}


USHORT DevIOConnectChannelAndEquipment(_PDEVIO_PASSPORT psPassport,
									   enum e_DEVIO_Access usAcces,BOOL bCreateSem,
							 USHORT usDevIORetryNumber, USHORT usDevIONbAvailable, ULONG ulDevIOSessionTime,
							  ULONG ulDevIOInactivityDelay,_PDEVIO_STATUS psStatut,
							  PUSHORT pusChannelIndexCaroussel, PSZ pszConnectionName, BOOL bCallback, ULONG ulContext)
{
USHORT	usErreur = DEVIO_NOT_SUPPORTED ;
DEVIO_OBJECT_NUMBER  usNumParameters,usNumChannel, usNumChannelInterface ;
_PDEVIO_CHANNEL psFindChannel ;
USHORT usCountFindchannel;
BOOL bLastCheckOk;

	if(psPassport->psEquipment->usChannelNumberInUse == DEVIO_UNSIGNIFIANT)
	{
		// CONNECTION en cours...
		DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_BUSY);

		// on recherche un canal qui peut être utilisé, en fonction de la configuration
		// possible pour l'équipement cible : attention ce canal est soit :
		// - non connecté...
		// - soit en cours de connexion, pour un autre équipement (connexion asynchrone)...
		usCountFindchannel = 0;
		do
		{
			DevioFindChannelEquipment(psPassport, pusChannelIndexCaroussel);

			if(*pusChannelIndexCaroussel == DEVIO_UNSIGNIFIANT_S)
				break;//DDM5942

			bLastCheckOk = TRUE;

			psFindChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ psPassport->psEquipment->ausChannelNumber[*pusChannelIndexCaroussel]]);
			if( ( (psFindChannel->sHeader.usStatus != DEVIO_BUSY)&&
				  (psFindChannel->sHeader.usStatus != DEVIO_PROCEEDING)&&
				  (psFindChannel->sHeader.usStatus != DEVIO_TASK_STOP)&&
				  (psFindChannel->sHeader.usStatus != DEVIO_NOT_FOUND)&&
				  (psFindChannel->sHeader.usStatus != DEVIO_WAIT_INIT)&&
				  (psFindChannel->sHeader.usStatus != DEVIO_DIALING) )||
				(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[psFindChannel->usChannelInterfaceNumber].usType == DEVIO_LNK_ETHERNET)	) //DDM6703 
				break; //le canal n'est pas en cours de connexion!

			bLastCheckOk = FALSE;

			if (usDevIONbAvailable != 0)
				usDevIONbAvailable -= 1;

			if (usDevIORetryNumber != 0) // Retirer un essai 
				usDevIORetryNumber -= 1;
			else if(usDevIONbAvailable == 0)
				*pusChannelIndexCaroussel = DEVIO_NOT_AVAILABLE;
			else
				*pusChannelIndexCaroussel = DEVIO_MAX_ECHANGES;

			DevIOLogMsg("DevIOConnectChannelAndEquipment", "found channel: %s ,@: %s, with status %s => get next channel",
				psFindChannel->sHeader.aucName,
				psFindChannel->aucAddress,
				DevIOStatus2Text( psFindChannel->sHeader.usStatus ));
			usCountFindchannel++;
			if(usCountFindchannel >= DEVIO_MAX_CHANNEL_EQ)
				*pusChannelIndexCaroussel = DEVIO_NOT_AVAILABLE;
				

		}while ( *pusChannelIndexCaroussel != DEVIO_UNSIGNIFIANT_S &&
				 *pusChannelIndexCaroussel != DEVIO_NOT_AVAILABLE &&
				 *pusChannelIndexCaroussel != DEVIO_MAX_ECHANGES	);

		// attention, il peut n'y avoir aucun canal attaché à l'équipement => NON SIGNIFIANT
		if( *pusChannelIndexCaroussel < DEVIO_MAX_CHANNEL_EQ && 
			*pusChannelIndexCaroussel != DEVIO_UNSIGNIFIANT_S &&
			bLastCheckOk)
		{
			DevIODbSetIoCnxChannel( psPassport->psEquipment->sHeader.aucName, *pusChannelIndexCaroussel );

			// prendre le jeu "canal / parametre de canal" configuré pour l'équipement
			// Numéro du canal (COMx...socket)
			// mettre à jour le passport de l'équipement
			usNumChannel = psPassport->ulNumChannel = 
					psPassport->psEquipment->usChannelNumberInUse = 
					psPassport->psEquipment->ausChannelNumber[*pusChannelIndexCaroussel];

			psPassport->psChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel]);

			// interface .exe associéeau canal (COMx..socket..)				
			// un exe peut gérer plusieurs CANAUX !!
			usNumChannelInterface = psPassport->ulNumChannelInterface =
						psPassport->psChannel->usChannelInterfaceNumber;

			psPassport->psChannelInterface = 
				&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[usNumChannelInterface]);

			usNumParameters = 
				psPassport->psEquipment->ausChannelParametersNumber[*pusChannelIndexCaroussel];

			// on tente avec cette configuration de réaliser la connexion du canal.
			usErreur = DevIOChannelConnection(	usNumChannelInterface,
												usNumChannel,
												usNumParameters,
												psPassport,
												psPassport->psEquipment->aucCallAddress[*pusChannelIndexCaroussel],
												usAcces,
												bCreateSem,
												usDevIORetryNumber, usDevIONbAvailable, ulDevIOSessionTime,
												ulDevIOInactivityDelay,
												bCallback,
												ulContext );

			if (usErreur != DEVIO_OK)
			{
				DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,usErreur);
				DevIODbSetEquipementStatut2("",psPassport->ulNumEquipment,DEVIO_DISCONNECTION,TRUE);
			}
		}
		else if(*pusChannelIndexCaroussel == DEVIO_MAX_ECHANGES)
		{
			// cas d'un équipement qui n'a pas son dernier canal de disponible ,mais qui a tenter une connexion sur au moins un autre de ces canaux
			DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_MAX_ECHANGES);
			DevIODbSetEquipementStatut2("",psPassport->ulNumEquipment,DEVIO_DISCONNECTION,TRUE);
			usErreur = DEVIO_MAX_ECHANGES;
		}
		else if(*pusChannelIndexCaroussel == DEVIO_NOT_AVAILABLE)
		{
			// cas d'un équipement qui n'a aucun canal disponible
			DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_NOT_AVAILABLE);
			DevIODbSetEquipementStatut2("",psPassport->ulNumEquipment,DEVIO_DISCONNECTION,TRUE);
			usErreur = DEVIO_NOT_AVAILABLE;
		}
		else if(*pusChannelIndexCaroussel != DEVIO_UNSIGNIFIANT_S )
		{
			// pas de combinaisons "canal / paramètres" déclarée !! on ne peut rien faire
			DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_BAD_CONFIG);
			DevIODbSetEquipementStatut2("",psPassport->ulNumEquipment,DEVIO_DISCONNECTION,TRUE);
			DevIODbSetIoCnxChannel( psPassport->psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
			usErreur = DEVIO_BAD_CONFIG ;
		}
		else
		{
			if(*pusChannelIndexCaroussel == DEVIO_NOT_AVAILABLE)
			{
				// cas d'un équipement qui n'a aucun canal disponible
				DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_NOT_AVAILABLE);
				DevIODbSetEquipementStatut2("",psPassport->ulNumEquipment,DEVIO_DISCONNECTION,TRUE);
				usErreur = DEVIO_NOT_AVAILABLE;
			}
			else if(*pusChannelIndexCaroussel != DEVIO_UNSIGNIFIANT_S )
			{
				// pas de combinaisons "canal / paramètres" déclarée !! on ne peut rien faire
				DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_BAD_CONFIG);
				DevIODbSetEquipementStatut2("",psPassport->ulNumEquipment,DEVIO_DISCONNECTION,TRUE);
				DevIODbSetIoCnxChannel( psPassport->psEquipment->sHeader.aucName, DEVIO_UNSIGNIFIANT_S );
				usErreur = DEVIO_BAD_CONFIG ;
			}
			else
			{
				// cas d'un équipement sans canal
				DevIOLogMsg("DevIOConnectChannelAndEquipment","%s usChannelNumberInUse <- DEVIO_UNSIGNIFIANT",psPassport->psEquipment->sHeader.aucName);
				psPassport->psEquipment->usChannelNumberInUse = DEVIO_UNSIGNIFIANT ;
				DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_CONNECTION);
			
				// on demande la connexion de l'équipement à l'IE..
				DevIOConnectEquipment(psPassport->psEquipment, 
										psPassport->psEquipment->usChannelNumberInUse,
										DEVIO_RID_CONNECTION, usAcces, bCreateSem, "null", bCallback );
				usErreur = DEVIO_OK ;
			}
		}
	}
	else
	{
		// Bug !! impossible, il fut connecter et l'équipement est dit connecté..
		// faire attention avec les CONNECTIONs entrantes asynchrones...
		DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_CONNECTION);
		if(pszConnectionName)
			strcpy(pszConnectionName,"???");
		usErreur = DEVIO_ILLEGAL ;
	}


return usErreur;
}


USHORT DevIOProcessConnectChannelAndEquipment(_PDEVIO_PASSPORT psPassport, enum e_DEVIO_Access usAcces,
							 USHORT usDevIORetryNumber, ULONG ulDevIOSessionTime,
							  ULONG ulDevIOInactivityDelay, _PDEVIO_STATUS psStatut,
							  _PDEVIO_STATE pusObjectState,
							  PSZ pszConnectionName, BOOL bCallback,
						 PSZ pszRequiredChannel, PSZ pszRequiredCallAddress, ULONG ulContext)
{
USHORT	usErreur = DEVIO_NOT_SUPPORTED ;
DEVIO_OBJECT_NUMBER	ulNumChannel ;
DEVIO_OBJECT_NUMBER  ulNumChannelInterface;
DEVIO_OBJECT_NUMBER  ulNumParameters;
UCHAR	aucCallAddress[DEVIO_LEN_CALL_ADDRESS+1];


	// tous les équipements subissent une phase de CONNECTION qui peut être
	// "automatique" lorsque ces derniers sont sur support RSxxx, LS.. (-CNXALL)
	// S'ils sont avec un NULL_CHANNEL, ils sont automatiqument connecté (sauf perte de 
	// la carte...)
	//
	// Les équipements peuvent être en réseau derrière un unique modem. dans ce cas
	// dès CONNECTION PHYSIQUE d'un équipement, tout les équipements de même adresse d'appel
	// se trouvent connectés (ou déconnectés) physiquement. 
	//
	//
	// les connexions logiques (protocole) ne sont déclenchées que sur ordre issus de l'application
	//
	// les canaux et les Equipements peuvent se connecter automatiquement, sur appels entrants.	
	//
	// Cf le fichier DBset qui suit les statuts de connexion équipements...

	// par défaut, inconnu..
	if(pszConnectionName)
		strcpy(pszConnectionName,"null channel");

	DevIOLogMsg("DevIOProcessConnectChannelAndEquipment","Eq %s usStateConnection %s",psPassport->sId.aucName,
						DevIOStatus2Text(psPassport->psEquipment->usStateConnection));


	// on vérifie l'état de CONNEXION de l'équipement.
	if(psPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_CONNECTION)
	{
		// l'équipement est connecté, au sens du canal et au sens du protocole donc pas de problème.
		// on indique le canal de la CONNEXION.
		switch(psPassport->psEquipment->usChannelNumberInUse)
		{
			case DEVIO_UNSIGNIFIANT :
				{
				// CONNECTION sur un port non significatif : équipement sans canal
				if(pszConnectionName)
					strcpy(pszConnectionName,"null channel");

				// ré-indiquer  la connexion.
				// l'équipement est connecté physiquement et logiquement
				DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_EQUIPMENT_CONNECTION);
				
				usErreur = DEVIO_OK ;
				}
				break ;
			default :
				// sur quel canal est l'équipement ?
				ulNumChannel = psPassport->psEquipment->usChannelNumberInUse;

				if (bCallback == FALSE && ulNumChannel < sDevIODb[DEVIO_CHANNEL].ulNumber)
				{


					psPassport->psChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel]);


					ulNumChannelInterface = psPassport->ulNumChannelInterface =
						psPassport->psChannel->usChannelInterfaceNumber;

					psPassport->psChannelInterface =
						&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[ulNumChannelInterface]);

					memset(aucCallAddress, 0, DEVIO_LEN_CALL_ADDRESS + 1);
					ulNumParameters = DEVIO_UNSIGNIFIANT;

					if (psPassport->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S)
					{
						strcpy(aucCallAddress, psPassport->psEquipment->aucCallAddress[psPassport->psEquipment->usEquipmentChannelOffset]);
						ulNumParameters = psPassport->psEquipment->ausChannelParametersNumber[psPassport->psEquipment->usEquipmentChannelOffset];
					}

					// on tente avec cette configuration de réinitialiser le timer session du canal.
					DevIOChannelExtendedConnection(ulNumChannelInterface,
						ulNumChannel,
						ulNumParameters,
						psPassport,
						aucCallAddress,
						usDevIORetryNumber, usDevIORetryNumber, ulDevIOSessionTime,
						ulDevIOInactivityDelay);
					// numéro de canal ok avec le nom connu de la base
					if (pszConnectionName)
					{
						strcpy(pszConnectionName,
							sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel].sHeader.aucName);
					}
					// ré-indiquer  la connexion.
					// l'équipement est connecté physiquement et logiquement
					DevIODbSetEquipementStatut("", psPassport->ulNumEquipment, DEVIO_EQUIPMENT_CONNECTION);

					usErreur = DEVIO_OK;
				}
				else if (bCallback == TRUE)
				{
					DevIOConnectEquipment(psPassport->psEquipment,
						ulNumChannel,
						DEVIO_RID_UNSOLLICITED_CONNECTION,
						usAcces,
						FALSE,
						pszRequiredCallAddress,
						bCallback);
				}
				else
				{
					// Bug !!! impossible
					DevIODbSetEquipementStatut("", psPassport->ulNumEquipment, DEVIO_SYSTEM_ERROR);
					usErreur = DEVIO_SYSTEM_ERROR;
				}
				break ;
			}
	}
	else if(psPassport->psEquipment->usStateConnection == DEVIO_CONNECTION)
	{
		// l'équipement est connecté uniquement au niveau "physique",
		// on indique le canal de la CONNECTION.
		switch(psPassport->psEquipment->usChannelNumberInUse)
		{
			case DEVIO_UNSIGNIFIANT :
				{
				// CONNECTION sur un port non significatif : équipement sans canal
				if(pszConnectionName)
					strcpy(pszConnectionName,"null channel");

				DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_CONNECTION);
				
				// on déclenche la connexion logique (protocole) auprès de l'interface équipement;
				// Rq : un équipement interne es forcément toujours en EQUIPMENT_CONNECTION
				//
				DevIOConnectEquipment(psPassport->psEquipment,
									psPassport->psEquipment->usChannelNumberInUse,
									DEVIO_RID_CONNECTION, usAcces, TRUE, "null", bCallback);
				usErreur = DEVIO_OK ;
				}
				break ;
			default :
				// sur quel canal est l'équipement ?
				ulNumChannel = psPassport->psEquipment->usChannelNumberInUse ;

				// Demande de connection supplémentaire d'un équipement, sur un canal déja connecté
				// a un ou des équipements..
				if(ulNumChannel < sDevIODb[DEVIO_CHANNEL].ulNumber)
				{
					psPassport->psChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel]);

					ulNumChannelInterface = psPassport->ulNumChannelInterface =
								psPassport->psChannel->usChannelInterfaceNumber;

					psPassport->psChannelInterface = 
						&(sDevIODb[DEVIO_CHANNEL_INTERFACE].sMem.psChannelInterface[ulNumChannelInterface]);

					memset(aucCallAddress,0,DEVIO_LEN_CALL_ADDRESS+1);
					ulNumParameters = DEVIO_UNSIGNIFIANT;
					
					if(psPassport->psEquipment->usEquipmentChannelOffset != DEVIO_UNSIGNIFIANT_S)
					{
						strcpy(aucCallAddress,psPassport->psEquipment->aucCallAddress[psPassport->psEquipment->usEquipmentChannelOffset]);
						ulNumParameters = psPassport->psEquipment->ausChannelParametersNumber[psPassport->psEquipment->usEquipmentChannelOffset];
					}

					// on tente avec cette configuration de réinitialiser le timer session du canal.
					DevIOChannelExtendedConnection(	ulNumChannelInterface,
														ulNumChannel,
														ulNumParameters,
														psPassport,
														aucCallAddress,
														usDevIORetryNumber, usDevIORetryNumber, ulDevIOSessionTime,
														ulDevIOInactivityDelay );
					//ED280906 Ajout du comptage de connexion physique sur chaque canal : table en parallèle
					// pour ne pas modifier la base.
					// on incrémente dès le début de la connexion, afin d'être sûr de ne pas déconnecter le canal connecté
					// si on déconnecte un équipement déjà connecté... durant l'attente de la présente
					// connexion, si asynchrone...

					// numéro de canal ok avec le nombre connu de la base
					if(pszConnectionName)
					{
						strcpy(pszConnectionName,
								sDevIODb[DEVIO_CHANNEL].sMem.psChannel[ulNumChannel].sHeader.aucName);
					}
					// ré-indiquer  la connexion effective pour l'équipement.
					DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_CONNECTION);

					// on déclenche la connexion logique auprès de l'interface équipement;
					//
					DevIOConnectEquipment(psPassport->psEquipment,
										  psPassport->psEquipment->usChannelNumberInUse,
										  DEVIO_RID_CONNECTION, usAcces, TRUE, "null", bCallback);

					usErreur = DEVIO_OK;
				}
				else
				{
					// Bug !!! impossible
					DevIOLogMsg("DevIOProcessConnectChannelAndEquipment","%s usChannelNumberInUse <- DEVIO_UNSIGNIFIANT",psPassport->psEquipment->sHeader.aucName);
					psPassport->psEquipment->usStateConnection = DEVIO_DISCONNECTION ;
					psPassport->psEquipment->usChannelNumberInUse = DEVIO_UNSIGNIFIANT ;

					DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_ILLEGAL);
					usErreur = DEVIO_ILLEGAL ;
				}
				break ;
			}
	}
	else if(psPassport->psEquipment->usStateConnection == DEVIO_DISCONNECTION)
	{
		CHAR *p;
		USHORT usNbAvailable = usDevIORetryNumber;
		if ( usDevIORetryNumber == 0 )
		{
			// pas de reprises spécifiées => on essaie sur tous les modems déclarés pour l'Eq
			DevIOGetNumberOfChannel( psPassport, &usDevIORetryNumber );
			usNbAvailable = usDevIORetryNumber;
			if ( usDevIORetryNumber != 0 )
				usDevIORetryNumber -= 1;
		}

		if (pszRequiredChannel != 0 && pszRequiredChannel[0] != 0)
		{
			USHORT usCmp;
			psPassport->psEquipment->usEquipmentChannelOffset = DEVIO_FIRST_CHANNEL_POSSIBILITY;

			for ( usCmp = 0; usCmp < DEVIO_MAX_CHANNEL_EQ; ++usCmp )
			{
				DEVIO_OBJECT_NUMBER usNumChannel;
				_PDEVIO_CHANNEL psChannel;

				if ( psPassport->psEquipment->ausChannelNumber[usCmp] == DEVIO_UNSIGNIFIANT )
				{
					break;
				}

				usNumChannel = psPassport->psEquipment->ausChannelNumber[usCmp];

				psChannel = &(sDevIODb[DEVIO_CHANNEL].sMem.psChannel[usNumChannel]);

				if(_stricmp(psChannel->sHeader.aucName, pszRequiredChannel) != 0 )
					continue;

				if (pszRequiredCallAddress == 0 || pszRequiredCallAddress[0] == 0 ||
					_stricmp( psPassport->psEquipment->aucCallAddress[usCmp], pszRequiredCallAddress ) == 0)
				{
					psPassport->psEquipment->usEquipmentChannelOffset = usCmp - 1;
					break;
				}
			}
		}
		// on démarre sur le premier canal configuré comme "possible" pour cet
		// équipement => DEVIO_FIRST_CHANNEL_POSSIBILITY
		// en liaison permanente, on permet d'avoir plusieurs canaux différents pour accéder
		// à un même équipement (cas des réseaux bouclés sur deux ports pour sécurité).
		else if ( ( p = strstr( psPassport->psEquipment->aucParameters, "-CYCNX" ) ) == 0 || ( p[6] != '\0' && p[6] != ' ' ) )
			psPassport->psEquipment->usEquipmentChannelOffset = DEVIO_FIRST_CHANNEL_POSSIBILITY;

		usErreur = DevIOConnectChannelAndEquipment( psPassport, usAcces, TRUE, // TRUE = création du sémaphore si synchrone 
										usDevIORetryNumber, usNbAvailable, ulDevIOSessionTime,
										ulDevIOInactivityDelay, psStatut,
										&psPassport->psEquipment->usEquipmentChannelOffset,
										pszConnectionName, bCallback, ulContext );
	}
	// on vérifie l'état de CONNECTION de l'équipement.
	else if(psPassport->psEquipment->usStateConnection == DEVIO_BUSY)
	{
		// en cours de CONNECTION...ou déconnexion
		// JR on a une demande de connexion à cet equipement ou a un autre equipement ayant
		// la même calladress , le canal est occupé donc on temporize cette demande.
		DevIODbSetEquipementStatut("",psPassport->ulNumEquipment,DEVIO_TEMPORIZE);
		usErreur = DEVIO_BUSY;
	}
	else if(psPassport->psEquipment->usStateConnection == DEVIO_TEMPORIZE)
	{
		// on temporize déja une demande de connexion 
		usErreur = DEVIO_BUSY;
	}
	else if(psPassport->psEquipment->usStateConnection == DEVIO_EQUIPMENT_DISCONNECTION)
	{
		// l'équipement a etait connecté physiquement mais déconnecté au sens du protocole =>
		// normalement il est toujours connecté physiquement (car sinon son statut = DEVIO_DISCONNECTION)
		usErreur = DevIOConnectEquipment(psPassport->psEquipment,
							  psPassport->psEquipment->usChannelNumberInUse,
							  DEVIO_RID_CONNECTION, usAcces, TRUE, "null", bCallback);

	}

	if(psStatut)
	{
		// Statut de la carte
		psStatut->usBoard = psPassport->psBoard->sHeader.usStatus;

		if(psStatut->usChannel != DEVIO_UNSIGNIFIANT_S)
		{
			// Statut du canal
			psStatut->usChannel = psPassport->psChannel->sHeader.usStatus ;
		}
		// Statut de l'interface de l'équipement
		if(psPassport->psEquipmentInterface)
		{
			psStatut->usEquipmentInterface = 
							psPassport->psEquipmentInterface->sHeader.usStatus ;
		}

		psStatut->usEquipment = psPassport->psEquipment->sHeader.usStatus ;
	}

	if(pusObjectState)
		*pusObjectState = psPassport->psEquipment->sHeader.usStatus ;

return usErreur;
}

USHORT DevIOConnect2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
						enum e_DEVIO_Access usAcces,
						USHORT usDevIORetryNumber,ULONG ulDevIOSessionTime,
						ULONG  ulDevIOInactivityDelay,
						  _PDEVIO_STATUS psStatus,_PDEVIO_STATE pusObjectState,
						  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
						 PSZ pszConnectionName)
{
	return DevIOConnect3( pszName, hDevIOHandle, usAcces, usDevIORetryNumber, ulDevIOSessionTime,
							ulDevIOInactivityDelay, psStatus, pusObjectState, psTime, psDevIOId, pszConnectionName, FALSE, "", "", DEVIO_UNSIGNIFIANT );
}

USHORT DevIOConnect3( PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
						enum e_DEVIO_Access usAcces,
						USHORT usDevIORetryNumber,ULONG ulDevIOSessionTime,
						ULONG  ulDevIOInactivityDelay,
						  _PDEVIO_STATUS psStatus,_PDEVIO_STATE pusObjectState,
						  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
						 PSZ pszConnectionName, BOOL bCallback,
						 PSZ pszRequiredChannel, PSZ pszRequiredCallAddress, ULONG ulContext )
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version
_DEVIO_PASSPORT sPassport ;

	// par défaut : les statuts sont insignifiants
	DevIOUnsignifiant(psStatus,NULL,NULL);

	// on demande la CONNECTION d'un équipement.
	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			DevIOLogMsg("DevIOConnect3","Start Connect %s",sPassport.sId.aucName);

			if(psDevIOId)
			{
				// retourner les informations
				*psDevIOId = sPassport.sId ;  
			}

			switch(sPassport.sId.usObjectType)
			{
			case DEVIO_EQUIPMENT:
				// on demande la connection d'un équipement.

				sPassport.psEquipment->sHeader.ulClients &= ~DEVIO_AUTOCNX_MASK;

				// l'équipement est-il rattaché à une interface équipement (il peutêtre interne..)
				if(sPassport.ulNumEquipmentInterface != DEVIO_UNSIGNIFIANT)
				{
					if (sPassport.psEquipmentInterface->sHeader.usStatus == DEVIO_OK)
						usErreur = DevIOProcessConnectChannelAndEquipment(&sPassport,usAcces,
										usDevIORetryNumber,ulDevIOSessionTime,
										ulDevIOInactivityDelay,psStatus,pusObjectState,
										pszConnectionName, bCallback, pszRequiredChannel, pszRequiredCallAddress, ulContext);
					else
						usErreur = sPassport.psEquipmentInterface->sHeader.usStatus;
				}
				else
				{
					// on connecte en interne et on indique la connection.
					// d'abord physique
					DevIODbSetEquipementStatut("",sPassport.ulNumEquipment,DEVIO_CONNECTION);
					// puis protocole
					DevIODbSetEquipementStatut("",sPassport.ulNumEquipment,DEVIO_EQUIPMENT_CONNECTION);
					if(pszConnectionName)
						strcpy(pszConnectionName,DEVIO_INTERNAL_OBJECT_NAME);
					
					// positionner la structure psStatus, la datation
					DevIOSetStatusInternalEquipment(DEVIO_CONNECTION,psStatus ,pusObjectState,psTime);
				}

				break ;
			default :
				// type d'object incorrect.
				usErreur = DEVIO_BAD_PARAMETERS ;
				break;
			}

			DevIOLogMsg("DevIOConnect3","Stop Connect %s : %s",sPassport.sId.aucName, DevIOStatus2Text(usErreur));

		}
		else
		{
			if(pusObjectState)
				*pusObjectState = usErreur ;
		}
	}

return usErreur;
}

DEVIO_API USHORT DevIOConnect(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
						enum e_DEVIO_Access usAcces,
						USHORT usDevIORetryNumber,ULONG ulDevIOSessionTime,
						ULONG  ulDevIOInactivityDelay,
						  _PDEVIO_STATUS psStatus,_PDEVIO_STATE pusObjectState,
						  _PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
						 PSZ pszConnectionName)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version
DEVIO_OBJECT_NUMBER usCmp;

	usErreur = DevIoDBLock("DevIOConnect");

	if(!usErreur)
	{
		// ED le 24/4/2009 Par sécurité, la base ayant pu évoluer...on recale le tableau des connexion en court..
		// pour chaque canal, le passport des équipements connectés est mémorisés dans un tableau. On en profite pour les recaler
		// car ils vont être manipulés lors des connexions déconnections à venir
		for(usCmp = 0 ; usCmp < sDevIODb[DEVIO_CHANNEL].ulNumber ; usCmp++)
		{
			if(psDevIoChannelCnx[usCmp].usNumberOfEquipementsConnected)
			{
				DevIOGetPassport(DEVIO_NO_NAME,psDevIoChannelCnx[usCmp].sPassportEquipmentFirstCnx.sId.hObjectHandle,
												&(psDevIoChannelCnx[usCmp].sPassportEquipmentFirstCnx));
			}
		}

		usErreur = DevIOConnect2(pszName,hDevIOHandle, usAcces,
								 usDevIORetryNumber, ulDevIOSessionTime, ulDevIOInactivityDelay,
								   psStatus, pusObjectState, psTime, psDevIOId,
								  pszConnectionName);

		DevIoDBUnLock("DevIOConnect");
	}

return usErreur;
}

USHORT DevIOConnectAndReadAll( _DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess, _PDEVIO_VALUE psPhysicalValue,
					  _PDEVIO_STATUS pusStatus, _PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId, PBOOL pbInternalCmd )
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
_PDEVIO_IOCTRL_EXTENSION psIoctrlExtension = 0;
_DEVIO_PASSPORT sEquipmentPassport ;

	usErreur = DevIOGetPassport( sPassport.sId.aucName, DEVIO_NO_HANDLE, &sEquipmentPassport );
	if ( usErreur )
		return usErreur;


	usErreur = DevIOGetExtension(DEVIO_NO_NAME,
						sEquipmentPassport.sId.hObjectHandle,
						DEVIO_UNSIGNIFIANT_S, 
						DEVIO_REFERENCE_EXTENSION_IOCTRL,
						&psIoctrlExtension);

	if ( usErreur == DEVIO_NOT_FOUND )
	{
		// L'équipement est-il en connexion ?
		if ( DevIOStateConnection( DEVIO_NO_NAME, sEquipmentPassport.sId.hObjectHandle, NULL, NULL, NULL, NULL, NULL ) )
		{
			DevIOLogMsg( "DevIOConnectAndReadAll", "%s already connected", sEquipmentPassport.sId.aucName );

			// Faire le boulot directement
			return DEVIO_CONNECTION;
		}
		else
		{
			DevIOLogMsg( "DevIOConnectAndReadAll", "%s not connected", sEquipmentPassport.sId.aucName );

			psIoctrlExtension = (_PDEVIO_IOCTRL_EXTENSION)MemAlloc( sizeof( _DEVIO_IOCTRL_EXTENSION ) );
			psIoctrlExtension->usIoctrlFunction = DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_DATA;

			// Enregistrer la demande et connecter l'équipement
			usErreur = DevIOSetExtension( DEVIO_NO_NAME, sEquipmentPassport.sId.hObjectHandle, 
										DEVIO_UNSIGNIFIANT_S, 
										DEVIO_REFERENCE_EXTENSION_IOCTRL,
										psIoctrlExtension );

			if ( !usErreur )
			{
				_DEVIO_ID sDevIOId;

				// la connexion est en cours.;;
				// On connecte l'équipement au préalable. Après connexion positive (cf ConnexionV6.c),
				// la demande sera transmise à l'interface IE
				// connexion de l'équipement.
				usErreur = DevIOConnect2( DEVIO_NO_NAME, sEquipmentPassport.sId.hObjectHandle,
										DEVIO_ASYNCHRONE ,
										0, 0, 0,
										NULL, NULL, NULL, &sDevIOId, NULL );

				DevIOLogMsg("DevIOConnectAndReadAll","DevIOConnect2 %s = %u...", sEquipmentPassport.sId.aucName, usErreur );

				if ( usErreur == DEVIO_BUSY )
				{
					// connexion en cours..
					usErreur = DEVIO_OK;
				}

				if (usErreur)
				{
					DevIOFreeAllIoctrlRequest( &sEquipmentPassport );
				}
			}
		}
	}
	else
	{
		DevIOLogMsg( "DevIOConnectAndReadAll","error %s : another request pending... ", sEquipmentPassport.sId.aucName );
		usErreur = DEVIO_NO_OK;
	}

return usErreur;
}

USHORT DevIOFreeAllIoctrlRequest( _PDEVIO_PASSPORT psEquipmentPassport )
{
USHORT usErreur;
_PDEVIO_IOCTRL_EXTENSION psIoctrlExtension;

	usErreur = DevIOGetFirstExtension( DEVIO_NO_NAME,
						psEquipmentPassport->psEquipment->sHeader.hHandle,
						DEVIO_UNSIGNIFIANT_S, 
						DEVIO_REFERENCE_EXTENSION_IOCTRL, &psIoctrlExtension );
	
	if ( usErreur != DEVIO_NOT_FOUND )
	{
		do {
			DevIOResetExtension( DEVIO_NO_NAME, psEquipmentPassport->psEquipment->sHeader.hHandle, 
										DEVIO_UNSIGNIFIANT_S, 
										DEVIO_REFERENCE_EXTENSION_IOCTRL,
										psIoctrlExtension );

			MemFree( (PVOID)psIoctrlExtension );

			// Comme la fonction précédente à supprimé l'élément courant, il faut recommencer depuis le début
			usErreur = DevIOGetFirstExtension( DEVIO_NO_NAME,
						psEquipmentPassport->psEquipment->sHeader.hHandle,
						DEVIO_UNSIGNIFIANT_S, 
						DEVIO_REFERENCE_EXTENSION_IOCTRL, &psIoctrlExtension );

		} while ( usErreur != DEVIO_NOT_FOUND );
	}
	else
	{
		usErreur = DEVIO_OK;
	}
	return usErreur;
}
