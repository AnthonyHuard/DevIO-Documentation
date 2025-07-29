/******************************************************************************/
//
// NOM DU FICHIER: InterfaceServeur.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'échanges avec le serveur DevIO. utilses aux protocoles
// et liaisons.
//	//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/11/2001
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

#define NOM_PRODUIT				"DEVIO" // nom du produit pour clé de protection soft

BOOL bVersionDemo = TRUE ;	// pour gestion de la clé.

// pour la fonction SetConsoleCtrlHandler dans DevIOOpen
BOOL bCtrlHandler = FALSE;

UCHAR aucDevIOInternalName[DEVIO_NAME_LAYER+1] ; // Nom de l'interface 
UCHAR aucDevIOucMbxEventName[DEVIO_NAME_LAYER+1] ; // Nom de la Mbx Event de l'interface 


UCHAR pszDevIONameServeurKit[DEVIO_NAME_LAYER+1];
/******************************************************************************/
/**									     
/** FONCTION:  DevIO();			
/**						
/**		    
/**   COMMENTAIRES:						
/**
/**   Allocation de la m‚moire pour les variables de type tableau.	   
/**									    
/**   PARAMETRES: aucun 				
/**									    
/**   CODE DE RETOUR:					
/**									    
/**									     
/******************************************************************************/
DEVIO_KIT USHORT  DevIoSecure(VOID)
{
USHORT usError = DEVIO_OK;

	// on fixe le nom du produit
	usError = SecureFixeNomProduit(NOM_PRODUIT);

	if (usError == SECURE_OK)
		{
		SecureSilenceMB (TRUE); // Pour ne pas afficher une dialogbox
		// on vérifie l'état de sécurité
		usError = SecureVerifState();

		switch (usError) 
			{
			case SECURE_STATE_OK :
				// c'est OK
				usError = DEVIO_OK;
				break;
			case SECURE_STATE_DEMO :
				// On est en version de démo
				bVersionDemo = TRUE;
				usError = DEVIO_OK;
				break;
			case SECURE_STATE_NOT_OK :
				// L'installation n'a pas été faite correctement
				usError = DEVIO_ILLEGAL;
				break;
			default :
				usError = DEVIO_ILLEGAL;
				break;
			}
		}
	else
		{
			usError = DEVIO_NO_OK;
		}

return(usError);
}


DEVIO_KIT USHORT DevIOTranslateErreur(USHORT usDevioErreur)
{
USHORT usErreur = DEVIO_SYSTEM_ERROR ;

	switch(usDevioErreur)
	{
	case PROC_NO_OK:						/* fonction incorrecte					*/
		usErreur = DEVIO_NO_OK ;
		break ;
	case PROC_ALREADY:						/* fonction deja effectuee				*/
	case PROC_ILLEGAL:						/* fonction ne pouvant etre appelee.	*/
			DEVIO_ILLEGAL ;
		break ;	
	case PROC_BAD_PARAM:					/* fonction ne pouvant etre appelee.	*/
			DEVIO_BAD_PARAMETERS ;
		break ;
	case PROC_BAD_FCT:						/* fonction ne pouvant etre appelee.	*/
			DEVIO_NOT_SUPPORTED ;
		break ;	
	case PROC_TOO_MANY:						/* fonction ne pouvant etre appelee.	*/
			DEVIO_TOO_SMALL;
		break ;	
	case PROC_NO_DATA:						/* fonction ne pouvant etre appelee.	*/
			DEVIO_NO_DATA;
		break ;	
	case PROC_INIT_NOK:						/* echec de l'initialisation du module  */
			DEVIO_WAIT_INIT ;
		break ;
	default :
			DEVIO_SYSTEM_ERROR;
		break ;
	}

return(usErreur);
}

BOOL InitHandlerRoutine(DWORD dwCtrlType)
	{
	switch(dwCtrlType)
		{
		case CTRL_C_EVENT:
			break;
		case CTRL_BREAK_EVENT:
			break;
		case CTRL_CLOSE_EVENT:
			break;
		case CTRL_LOGOFF_EVENT:
			break;
		case CTRL_SHUTDOWN_EVENT:
			break;
		default:
			break;
		}
	return(TRUE);
	}


DEVIO_KIT USHORT DevIOOpen2(UCHAR aucInternalName[],UCHAR aucServeurName[], USHORT usMbxKind)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
DWORD			dwLevel,dwFlags;
_DEVIO_VERSION sDevIOVersion;
CHAR			aucTitle[256];

	if(aucServeurName != NULL)
	{
		// Lire la version de DEVIO
		DevIOGetVersion(&sDevIOVersion);

		// mettre un titre à l'exe... pour faire joli et pratique
		sprintf(aucTitle,"%s %s %s V%u.%02u Pack[%s]",aucInternalName,
				sDevIOVersion.achId,sDevIOVersion.achName,
				sDevIOVersion.usVersion,sDevIOVersion.usRevision,sDevIOVersion.achPackNumber);

		DevIOScreenTTY(DEVIO_SCREEN_COLONNES,DEVIO_SCREEN_LIGNES,DEVIO_SCR_BACKGROUND,aucTitle);

		// c'est le OPEN pour le lanceent de l'interface equipeent ou canal..

		// vérifier la clé DevIO
		usErreur = DevIoSecure() ;
		
		if(!usErreur)
			// clé présente, on déclare le processus
			usErreur = ProcDeclare(aucInternalName);
		
		if(usErreur)
		{
			// erreur APIRIC : on convertit en code DevIO
			usErreur = DevIOTranslateErreur(usErreur);
		}
		else
		{
			// mémoriser pour les foonctions du KIT qui émettent des messages
			// en interne à cette interface.
			strcpy(aucDevIOInternalName,aucInternalName);
			// création de la BAL du module pour réception des demandes
			// serveur
			usErreur = MbxCreate(aucInternalName,usMbxKind);

			if(usErreur)
			{
				// erreur APIRIC : on convertit en code DevIO
				usErreur = DevIOTranslateErreur(usErreur);
			}
			else
			{
				// création de la boite de réception couche basse et EVENT
				//  on modifie le aucInternalName pour le dérivé
				// avec un _ en premier caractère
				strcpy(aucDevIOucMbxEventName,aucInternalName);
				aucDevIOucMbxEventName[0] = '_';
				usErreur = MbxCreate(aucDevIOucMbxEventName,MBX_PRIO);

				if(usErreur)
				{
					// erreur APIRIC : on convertit en code DevIO
					usErreur = DevIOTranslateErreur(usErreur);
				}
				else
				{
					// ouverture de la boite du serveur : elle est créer par le premier client lancé
					usErreur = MbxOpen(aucServeurName);

					// sauvegarde du nom du serveur
					strcpy(pszDevIONameServeurKit, aucServeurName);

					if(usErreur)
					{
						// erreur APIRIC : on convertit en code DevIO
						usErreur = DevIOTranslateErreur(usErreur);
					}
				}
			}
		}
	}
	else
	{
		// c'est une ouverture d'une bôite aux lettres d'une autre interface.
		// ouverture de la boite du serveur : elle est créer par le premier client lancé
		usErreur = MbxOpen(aucInternalName);

		if(usErreur)
		{
			// erreur APIRIC : on convertit en code DevIO
			usErreur = DevIOTranslateErreur(usErreur);
		}
	}

	// inhiber les arrêts du module sur fermeture session.

	// CT 24/08/05 il faut le faire qu'une seule fois !
	// SetConsoleCtrlHandler((PFNSIGHANDLER)InitHandlerRoutine,TRUE);
	if (bCtrlHandler == FALSE)
	{
		bCtrlHandler = SetConsoleCtrlHandler((PFNSIGHANDLER)InitHandlerRoutine,TRUE);
	}

	GetProcessShutdownParameters(&dwLevel,&dwFlags);
	SetProcessShutdownParameters(dwLevel,SHUTDOWN_NORETRY);


return(usErreur);
}

DEVIO_KIT USHORT DevIOOpen(UCHAR aucInternalName[],UCHAR aucServeurName[])
{
	return DevIOOpen2(aucInternalName, aucServeurName, MBX_PRIO);
}

DEVIO_KIT USHORT DevIOReqWait(PSZ aucInternalName,
									 PSZ pszSource,PUSHORT pusRid,
									 PUSHORT pusLength,PUSHORT pusPriority,
									 PULONG pulId,USHORT usWaitMode)
{
	ULONG ulLength = 0;
	USHORT erreur = DevIOReqWaitL(aucInternalName,pszSource,pusRid,&ulLength,pusPriority,pulId,usWaitMode);
	if ( !erreur && ulLength >= 0x10000 )
		erreur = DEVIO_TOO_SMALL;
	else
		*pusLength = (USHORT)ulLength;
	return erreur;
}

DEVIO_KIT USHORT DevIOReqWaitL(PSZ aucInternalName,
									 PSZ pszSource,PUSHORT pusRid,
									 PULONG pulLength,PUSHORT pusPriority,
									 PULONG pulId,USHORT usWaitMode)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	usErreur = MbxPeekInfoL(aucInternalName,pszSource,pusRid,pulLength,pusPriority,
									pulId,usWaitMode);

	if(usErreur)
		// erreur APIRIC : on convertit en code DevIO
		usErreur = DevIOTranslateErreur(usErreur);

return(usErreur);
}

DEVIO_KIT USHORT DevIOReqReceiveId
							(PSZ pszInternalName,
							PSZ pszSource,PUSHORT pusRid,PVOID pRequest,
							PUSHORT pusLength,PUSHORT pusPriority,ULONG ulId)
{
	ULONG ulLength = 0;
	USHORT erreur;
	erreur = DevIOReqReceiveIdL(pszInternalName,pszSource,pusRid,pRequest,
							&ulLength,pusPriority,ulId);
	if ( !erreur && ulLength >= 0x10000 )
		erreur = DEVIO_TOO_SMALL;
	else
		*pusLength = (USHORT)ulLength;
	return erreur;
}

DEVIO_KIT USHORT DevIOReqReceiveIdL
							(PSZ pszInternalName,
							PSZ pszSource,PUSHORT pusRid,PVOID pRequest,
							PULONG pulLength,PUSHORT pusPriority,ULONG ulId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;


	usErreur = MbxGetIdL(pszInternalName,pszSource,pusRid,
							pRequest,pulLength,pusPriority,ulId);

	if(usErreur)
		// erreur APIRIC : on convertit en code DevIO
		usErreur = DevIOTranslateErreur(usErreur);

	if(!usErreur)
	{
		// pour:
		// - requêtes de lectures ou écriture. Ces requêtes peuvent contenir des
		//   objets de type ARRAY ou STRUCTURE pour lesquelles il faut initialiser les
		//    pointeurs sur les zones de données allouées dans la requêtes elle-même qui est
		//     auto-porteuse.
		DevIOReqSetPointers(*pusRid,pRequest);
	}

return(usErreur);
}
 

DEVIO_KIT USHORT DevIOReqSend(PSZ pszInternalName,USHORT usRid,
									 PVOID pRequest,USHORT usLength,
									 USHORT usPriority)
{
	return DevIOReqSendL(pszInternalName,usRid,pRequest,usLength,usPriority);
}

DEVIO_KIT USHORT DevIOReqSendL(PSZ pszInternalName,USHORT usRid,
									 PVOID pRequest,ULONG ulLength,
									 USHORT usPriority)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	usErreur =  MbxSendL(pszInternalName,usRid,pRequest,ulLength,usPriority);

	if(usErreur)
	{
		// Il se peut depuis la V6 que l'on fait des reprises à chaud... le desti est peut-être
		// disparu puis relancé par le serveur..
		
		// => on ferme, on ouvre et on retente..
		//
		usErreur = MbxClose(pszInternalName);

		if(!usErreur)
		{
			usErreur = MbxOpen(pszInternalName);

			if(!usErreur)
			{
				usErreur =  MbxSendL(pszInternalName,usRid,pRequest,ulLength,usPriority);
			}
		}

		// erreur APIRIC : on convertit en code DevIO
		if(usErreur)
			usErreur = DevIOTranslateErreur(usErreur);
	}

return(usErreur);
}


DEVIO_KIT PCHAR	DevIOMemAlloc(SIZE_T ulLength)
{
PCHAR pRequest = NULL ;

	pRequest = MemAlloc(ulLength);

return(pRequest);
}

DEVIO_KIT PCHAR	DevIOMemReAlloc(PVOID pMem, SIZE_T ulLength)
{
PCHAR pRequest = NULL ;

	pRequest = MemRealloc(pMem,ulLength);

return(pRequest);
}


DEVIO_KIT USHORT	DevIOMemFree(PCHAR pcMemory)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	usErreur = MemFree(pcMemory);

	if(usErreur)
		// erreur APIRIC : on convertit en code DevIO
		usErreur = DevIOTranslateErreur(usErreur);

return(usErreur);
}


DEVIO_KIT USHORT	DevIOClose(VOID)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

	usErreur = ProcEnd();

return(usErreur);
}


DEVIO_KIT  PSZ DevIOGetNameMbxEvent(PSZ pszInternalName)
{

	// les noms de boîtes des EVENT sont les noms des interfaces dont la première lettre
	// devient _
	if(strcmp(pszInternalName,"") != 0 )
	{
		strcpy(aucDevIOucMbxEventName,pszInternalName);
		aucDevIOucMbxEventName[0] = '_';
	}
	else
		// pas de nom  !!
		aucDevIOucMbxEventName[0] = 0;

return(aucDevIOucMbxEventName);
}


DEVIO_KIT USHORT DevIOSecure(PSZ pszProductName)
{
USHORT usError = DEVIO_OK;

	// on fixe le nom du produit
	usError = SecureFixeNomProduit(pszProductName);

	if (usError == SECURE_OK)
		{
		// on vérifie l'état de sécurité
		usError = SecureVerifState();

		switch (usError) 
			{
			case SECURE_STATE_OK :
				// c'est OK
				usError = DEVIO_OK;
				break;
			case SECURE_STATE_DEMO :
				// On est en version de démo
				usError = DEVIO_TEMPORIZE;
				break;
			case SECURE_STATE_NOT_OK :
				// L'installation n'a pas été faite correctement
				usError = DEVIO_ILLEGAL;
				break;
			default :
				usError = DEVIO_ILLEGAL;
				break;
			}
		}
	else
		{
			usError = DEVIO_NO_OK;
		}

return(usError);
}


DEVIO_KIT USHORT DevIOIncomingConnectionError( PSZ pszServerName, _PDEVIO_ID psDevIOId, USHORT usStatus, PSZ pszEquipmentCallAddress )
{
DEVIO_SRV_STATUS sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	sSrvStatus.sObjectId = *psDevIOId;
	strcpy( sSrvStatus.aucEquipmentCallAddress, pszEquipmentCallAddress );
	
	sSrvStatus.sStatus.usChannel = usStatus;

	DevIOGetTime(&sSrvStatus.sHeader.sTimeResponse);

	return DevIOReqSend( pszServerName, DEVIO_RID_INCOMING_CONNECTION_ERROR, &sSrvStatus, sizeof sSrvStatus, DEVIO_PRIORITY_MIDDLE_LOW );
}


USHORT DevIOReqUnsollicitedCall3(PSZ pszServerName,
										  USHORT usRid, PSZ pszChannelInterface,
										  PSZ pszChannelAddress, PSZ pszEquipmentAddress,
										  PSZ pszEquipmentCallAddress,
										  PSZ pszIEName,
										  INT iCallback )
{
USHORT usErreur = DEVIO_OK ;
DEVIO_SRV_CNX sReqCnxDcnx;

	memset(&sReqCnxDcnx,0,sizeof(sReqCnxDcnx));

	strcpy(sReqCnxDcnx.sChannelInterface.sHeader.aucName,pszChannelInterface);
	strcpy(sReqCnxDcnx.sChannel.aucAddress,pszChannelAddress);
	strcpy(sReqCnxDcnx.aucEquipmentAddress,pszEquipmentAddress);
	strcpy(sReqCnxDcnx.aucEquipmentCallAddress,pszEquipmentCallAddress);
	strcpy(sReqCnxDcnx.aucEquipmentInterfaceName,pszIEName);

	switch(usRid)
	{
		case DEVIO_RID_UNSOLLICITED_CONNECTION:
			sReqCnxDcnx.sHeader.sStatus.usChannel = DEVIO_CONNECTION;
			sReqCnxDcnx.sHeader.sStatus.usEquipment = DEVIO_CONNECTION;
			sReqCnxDcnx.iCallback = iCallback;
			break;
		case DEVIO_RID_UNSOLLICITED_DISCONNECTION:
			sReqCnxDcnx.sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
			break;
		case DEVIO_RID_REQUEST_DISCONNECTION:
			usRid = DEVIO_RID_UNSOLLICITED_DISCONNECTION;
			sReqCnxDcnx.sHeader.sStatus.usChannel = DEVIO_OK; // => no change
			break;
		default:
			usErreur = DEVIO_BAD_PARAMETERS;
			break;
	}

	if(!usErreur)
	{
		DevIOGetTime(&sReqCnxDcnx.sHeader.sTimeResponse);
		usErreur = DevIOReqSend(pszServerName,usRid,&sReqCnxDcnx,sizeof(sReqCnxDcnx),
							DEVIO_PRIORITY_HIGH);
	}

return usErreur;
}

DEVIO_KIT USHORT DevIOReqUnsollicitedCallback(PSZ pszServerName,
										  PSZ pszChannelInterface,
										  PSZ pszChannelAddress, PSZ pszEquipmentAddress,
										  PSZ pszEquipmentCallAddress,
										  BOOL bImmediate )
{
	return DevIOReqUnsollicitedCall3(pszServerName, DEVIO_RID_UNSOLLICITED_CONNECTION, pszChannelInterface,
										  pszChannelAddress, pszEquipmentAddress,
										  pszEquipmentCallAddress, "", bImmediate ? 1 : 2 );
}

DEVIO_KIT USHORT DevIOReqUnsollicitedCall2(PSZ pszServerName,
										  USHORT usRid, PSZ pszChannelInterface,
										  PSZ pszChannelAddress, PSZ pszEquipmentAddress,
										  PSZ pszEquipmentCallAddress,
										  PSZ pszIEName)
{
	return DevIOReqUnsollicitedCall3(pszServerName, usRid, pszChannelInterface,
										  pszChannelAddress, pszEquipmentAddress,
										  pszEquipmentCallAddress, pszIEName, FALSE );
}

DEVIO_KIT USHORT DevIOReqUnsollicitedCall(PSZ pszServerName,
										  USHORT usRid, PSZ pszChannelInterface,
										  PSZ pszChannelAddress, PSZ pszEquipmentAddress,
										  PSZ pszEquipmentCallAddress)
{
	return DevIOReqUnsollicitedCall3(pszServerName,usRid,pszChannelInterface,pszChannelAddress,pszEquipmentAddress,pszEquipmentCallAddress,"",FALSE);
}

DEVIO_KIT USHORT DevIOReqUnsollicitedEvent(PSZ pszServerName, PSZ pszEquipmentAddress, PSZ pszEquipmentCallAddress, 
										   _PDEVIO_TIME psTime, USHORT usSeverity, USHORT usNbData, ... )
{
USHORT usErreur = DEVIO_OK ;
PDEVIO_SRV_EVENT psReqEvent;
ULONG ulMsgSize = sizeof(DEVIO_SRV_EVENT) + (usNbData > 0 ? ( usNbData - 1 ) * sizeof( DEVIO_SRV_EVENT_DATA ) : 0 );
va_list argp;
USHORT i;
PVOID pvValues;
BOOL hasMessage = FALSE;

	psReqEvent = (PDEVIO_SRV_EVENT)DevIOMemAlloc( ulMsgSize );
	memset(psReqEvent, 0, ulMsgSize);

	va_start(argp, usNbData);
	for (i = 0; i < usNbData; ++i)
	{
		USHORT type = va_arg(argp, USHORT);

		psReqEvent->sData[i].usType = type;
		switch(type)
		{
		case DEVIO_DATA_BOOL:	psReqEvent->sData[i].sValue.b = va_arg(argp, BOOL); break;
		case DEVIO_DATA_BYTE:	psReqEvent->sData[i].sValue.by = va_arg(argp, BYTE); break;
		case DEVIO_DATA_CHAR:	psReqEvent->sData[i].sValue.c = va_arg(argp, CHAR); break;
		case DEVIO_DATA_DOUBLE:	psReqEvent->sData[i].sValue.d = va_arg(argp, double); break;
		case DEVIO_DATA_FLOAT:	psReqEvent->sData[i].sValue.f = va_arg(argp, float); break;
		case DEVIO_DATA_INT:	psReqEvent->sData[i].sValue.i = va_arg(argp, INT); break;
		case DEVIO_DATA_LONG:	psReqEvent->sData[i].sValue.l = va_arg(argp, LONG); break;
		case DEVIO_DATA_SHORT:	psReqEvent->sData[i].sValue.s = va_arg(argp, SHORT); break;
		case DEVIO_DATA_UCHAR:	psReqEvent->sData[i].sValue.uc = va_arg(argp, UCHAR); break;
		case DEVIO_DATA_UINT:	psReqEvent->sData[i].sValue.ui = va_arg(argp, UINT); break;
		case DEVIO_DATA_ULONG:	psReqEvent->sData[i].sValue.ul = va_arg(argp, ULONG); break;
		case DEVIO_DATA_USHORT:	psReqEvent->sData[i].sValue.us = va_arg(argp, USHORT); break;
		case DEVIO_DATA_STRING:
			psReqEvent->sData[i].sValue.sBuffer.pvData = va_arg(argp, USHORT *);
			psReqEvent->sData[i].sValue.sBuffer.usObjectType = va_arg(argp, USHORT);
			psReqEvent->sData[i].sValue.sBuffer.usLength = (USHORT)(wcslen((USHORT*)psReqEvent->sData[i].sValue.sBuffer.pvData) * 2);
			psReqEvent->sData[i].sValue.sBuffer.usLengthMax = psReqEvent->sData[i].sValue.sBuffer.usLength;
			if (i == 0)
				hasMessage = TRUE;

			ulMsgSize += psReqEvent->sData[i].sValue.sBuffer.usLengthMax;
			break;
		case DEVIO_DATA_ARRAY:
			psReqEvent->sData[i].sValue.sBuffer.usObjectType = va_arg(argp, USHORT);
			psReqEvent->sData[i].sValue.sBuffer.usLength = va_arg(argp, USHORT);
			psReqEvent->sData[i].sValue.sBuffer.usLengthMax = psReqEvent->sData[i].sValue.sBuffer.usLength;
			if (psReqEvent->sData[i].sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)
				psReqEvent->sData[i].sValue.sBuffer.pvData = va_arg(argp, char*);
			else
				return DEVIO_NOT_SUPPORTED;

			if (i == 0)
				hasMessage = TRUE;

			ulMsgSize += psReqEvent->sData[i].sValue.sBuffer.usLengthMax;
			break;

		default:
			return DEVIO_NOT_SUPPORTED;
		}
	}

	if (!hasMessage)
		return DEVIO_NO_OK;

	psReqEvent = (PDEVIO_SRV_EVENT)DevIOMemReAlloc( psReqEvent, ulMsgSize );
	pvValues = &psReqEvent->sData[usNbData];
	for (i = 0; i < usNbData; ++i)
	{
		switch(psReqEvent->sData[i].usType)
		{
		case DEVIO_DATA_STRING:
		case DEVIO_DATA_ARRAY:
			memcpy(pvValues, psReqEvent->sData[i].sValue.sBuffer.pvData, psReqEvent->sData[i].sValue.sBuffer.usLengthMax);
			psReqEvent->sData[i].sValue.sBuffer.pvData = pvValues;
			pvValues = ((PCHAR)pvValues) + psReqEvent->sData[i].sValue.sBuffer.usLengthMax;
			break;
		}
	}

	strcpy(psReqEvent->aucEquipmentAddress, pszEquipmentAddress);
	strcpy(psReqEvent->aucEquipmentCallAddress, pszEquipmentCallAddress);

	psReqEvent->sTime = *psTime;
	psReqEvent->usState = usSeverity;
	psReqEvent->usNbData = usNbData;

	if(!usErreur)
	{
		DevIOGetTime(&psReqEvent->sHeader.sTimeResponse);
		usErreur = DevIOReqSendL(pszServerName, DEVIO_RID_EVENT, psReqEvent, ulMsgSize, DEVIO_PRIORITY_HIGH);
	}

	MemFree( psReqEvent );

return usErreur;
}

DEVIO_KIT USHORT DevIOReqUnsollicitedIoCtrl( PSZ pszServerName, PSZ pszEquipmentAddress ,_DEVIO_OBJECT_HANDLE hEquipmentHandle, USHORT usIoCtrl )
{
DEVIO_SRV_INCOMING_IOCTRL sSrvIncomingIoCtrl;

	memset(&sSrvIncomingIoCtrl,0,sizeof(sSrvIncomingIoCtrl));
	strcpy( sSrvIncomingIoCtrl.aucEquipmentAddress, pszEquipmentAddress );
	sSrvIncomingIoCtrl.usIoCtrl = usIoCtrl;
	sSrvIncomingIoCtrl.hEquipmentHandle = hEquipmentHandle;
	DevIOGetTime(&sSrvIncomingIoCtrl.sHeader.sTimeResponse);

	return DevIOReqSend( pszServerName, DEVIO_RID_INCOMING_IOCTRL, &sSrvIncomingIoCtrl, sizeof sSrvIncomingIoCtrl, DEVIO_PRIORITY_HIGH );
}
