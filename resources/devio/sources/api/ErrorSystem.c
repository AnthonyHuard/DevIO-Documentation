/******************************************************************************/
//
// NOM DU FICHIER: ErrorSystem.c			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de suivi de fonctionnement du serveur DevIO
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			08/10/2007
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

// Protection réentrance trace.
BOOL				bSectionCritiqueError;
CRITICAL_SECTION	sTraceSectionError;

VOID DevIOEnterCriticalError(VOID)
{
	if(!bSectionCritiqueError)
	{
		InitializeCriticalSection(&sTraceSectionError);
		bSectionCritiqueError = TRUE;
	}

	// Protection réentrance.
	EnterCriticalSection(&sTraceSectionError);
}

VOID DevIOLeaveCriticalError(VOID)
{
	// Protection réentrance.
	LeaveCriticalSection(&sTraceSectionError);
}

DEVIO_API DevIOStatus2MessageText(USHORT usStatus,PCHAR achMsg)
{
	// provisoire, en attendant d'aller chercher les textes dans une ressource dépendant de la langue)
	strcpy(achMsg,DevIOStatus2Text(usStatus));
}

DEVIO_API DevIOIdMessage2Text(USHORT usIdMsg)
{

}

DEVIO_API VOID DevIOSetServerError(USHORT usStatus)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
_DEVIO_PASSPORT sPassport;

	DevIOEnterCriticalError();

	memset(&sPassport,0,sizeof(sPassport)); 

	// mettre à jour la donnée OPC associée 
	sValue.us = sDevIOInfoServeur.sValue.usError = usStatus;
	// datation
	DevIOGetTime(&sTime);
	// 
	DevIOFindGroupServerOPC(DEVIO_ERROR,DEVIO_NO_HANDLE,DEVIO_DATA_USHORT,aucGroupOPC,aucNameChange);

	// on transmet le reflet via OPC
	// Handle de la réponse
	sPassport.sId.usObjectType = DEVIO_SERVER;
	sPassport.sId.hObjectHandle = DEVIO_OPC_ERROR_HANDLE;
	// valeur de l'information réponse

	usErreur = DevIOSetDataServerOPC(DEVIO_ERROR,
							&sPassport,// il ne sera pas utilisé !!
							DEVIO_DATA_USHORT,
							sValue ,
							DEVIO_OK,
							sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);

	DevIOLeaveCriticalError();
}

DEVIO_API VOID DevIOSetServerMsgSystem(PSZ pszFunction,PSZ pszSubFunction,USHORT usIdMsg,PSZ pszFormat,...)
{
va_list argp;
USHORT usErreur = DEVIO_OK ;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
_DEVIO_PASSPORT sPassport;

	DevIOEnterCriticalError();

	va_start(argp,pszFormat);

	sprintf(sDevIOInfoServeur.sValue.achMsgSystem,"%20.20s|%20.20s|", 
					pszFunction, pszSubFunction);

	if(usIdMsg)
	{
		sprintf(&sDevIOInfoServeur.sValue.achMsgSystem[strlen(sDevIOInfoServeur.sValue.achMsgSystem)],
				"%s|",DevIOIdMessage2Text(usIdMsg));
	}

	vsprintf(&(sDevIOInfoServeur.sValue.achMsgSystem[strlen(sDevIOInfoServeur.sValue.achMsgSystem)]),
				pszFormat,argp);

	memset(&sPassport,0,sizeof(sPassport)); 

	// mettre à jour la donnée OPC associée 
	sValue.sBuffer.usLength = (USHORT)(strlen(sDevIOInfoServeur.sValue.achMsgSystem));
	sValue.sBuffer.usLengthMax = DEVIO_LEN_MSG_SYSTEM;
	sValue.sBuffer.pvData = sDevIOInfoServeur.sValue.achMsgSystem;

	// datation
	DevIOGetTime(&sTime);
	// 
	DevIOFindGroupServerOPC(DEVIO_MSG_SYSTEM,DEVIO_NO_HANDLE,DEVIO_DATA_ARRAY,aucGroupOPC,aucNameChange);

	// on transmet le reflet via OPC
	// Handle de la réponse
	sPassport.sId.usObjectType = DEVIO_SERVER;
	sPassport.sId.hObjectHandle = DEVIO_OPC_MSG_SYSTEM_HANDLE;
	// valeur de l'information réponse

	usErreur = DevIOSetDataServerOPC(DEVIO_MSG_SYSTEM,
							&sPassport,// il ne sera pas utilisé !!
							DEVIO_DATA_ARRAY,
							sValue ,
							DEVIO_OK,
							sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);

	DevIOLeaveCriticalError();
}

DEVIO_API VOID DevIOSetServerMsgError(USHORT usStatus,
									  PSZ pszFunction,PSZ pszSubFunction,USHORT usIdMsg,PSZ pszFormat,...)
{
va_list argp;
CHAR achMsg[DEVIO_LEN_MSG_SYSTEM+1];

	va_start(argp,pszFormat);

	DevIOStatus2MessageText(usStatus,achMsg);

	vsprintf(&achMsg[strlen(achMsg)],pszFormat,argp);
	
	// mettre à jour l'erreur.

	DevIOSetServerError(usStatus);
	// mettre à jour le message système

	DevIOSetServerMsgSystem(pszFunction,pszSubFunction,usIdMsg,"%s",achMsg);
}

