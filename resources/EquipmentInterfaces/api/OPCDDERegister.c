
/******************************************************************************/
//
// NOM DU FICHIER: init.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'initialisation de DEVIO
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

#include "DevIOlangage.h"

#include "DevIOOPCServer.h"
#include "DevIODDEServer.h"
//JR 08/09/2004
#include "CommandesEnLignes.h"
//JR 08/09/2004
extern _DEVIO_CMD_RESPONSE_LIGNE sDevIOCmdLineOPC;

extern USHORT DevIOOPCCmdRespEnLigne(POPCINFOVAR psDevioOPCServerData);
extern USHORT DevIOSetConstantBound(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
								   BOOL bLowerBound,
									double value, _PDEVIO_ID psDevIOId);

typedef int (*OPCINITSERVER)(OPCINIT sInit);
typedef int (*OPCCREATEVAR)(OPCINFOVAR sInfoVar, PULONG pulIndInfoVar);
typedef int (*OPCSTARTSERVER)();
typedef int (*OPCREMOVEVAR)(OPCINFOVAR sInfoVar);
typedef int (*OPCWRITEVAR)(OPCINFOVAR sInfoVar, ULONG ulIndice);
typedef int (*OPCSENDEVENT)(OPCEVENT sEvent, ULONG ulIndice);
typedef int (*OPCSTOPSERVER)();
typedef int (*OPCWRITEBLOC)(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName);

typedef enum {
	UNDEFINED,
	OPC_DA,
	OPC_UA,
	LERNE,
	THINGWORX,
	MQTT,
	IOTHUB,
	LUA,
	EVTHUB,
	SIA
} _OPC_TYPE;

typedef struct {
	_OPC_TYPE type;
	ULONGLONG mask;
	HANDLE hHandle;
	OPCINITSERVER opcInitServer;
	OPCCREATEVAR opcCreateVar;
	OPCSTARTSERVER opcStartServer;
	OPCREMOVEVAR opcRemoveVar;
	OPCWRITEVAR opcWriteVar;
	OPCSENDEVENT opcSendEvent;
	OPCSTOPSERVER opcStopServer;
	OPCWRITEBLOC opcWriteBloc;
} _OPC_FUNCTIONS, FAR *P_OPC_FUNCTIONS;

_OPC_FUNCTIONS sOpcFunctions;
P_OPC_FUNCTIONS pOpcFunctions;
USHORT usNumberOpcFunctions;

HANDLE DevIOLoadLibrary(LPSTR pszFunction, PSZ pszSourceFile);

VOID DevIOInitOpcFunctions()
{
HANDLE hHandleOPC, hHandleOPCEvent, hHandleLerne, hHandleThingworx, hHandleMQTT, hHandleIOTHUB, hHandleLUA, hHandleEVTHUB, hHandleSIA;
USHORT usCmp;

	usNumberOpcFunctions =0;
	hHandleOPC = 0;
	hHandleLerne =	0;
	hHandleThingworx =	0;
	hHandleMQTT =	0;
	hHandleIOTHUB =	0;
	hHandleLUA =	0;
	hHandleEVTHUB =	0;
	hHandleSIA = 0;
	hHandleOPCEvent = 0;

	if(sDevIOInitialisation.bThingworx)
	{
		DevIOLogMsg("DevIOInitOpcFunctions", "Loading DevioThingworxServer.dll");
		hHandleThingworx = DevIOLoadLibrary("DevIOInitOpcFunctions", "DevioThingworxServer.dll");
		if (hHandleThingworx == 0)
		{
			DWORD err = GetLastError();
			DevIOLogMsg( "DevIOInitOpcFunctions", "Error loading DevioThingworxServer.dll : %ld", GetLastError() );
		//	abort();
		}
	}

	if(sDevIOInitialisation.bMQTT)
	{
		DevIOLogMsg("DevIOInitOpcFunctions", "Loading DevIOMqttServer.dll");
		hHandleMQTT = DevIOLoadLibrary("DevIOInitOpcFunctions", "DevIOMqttServer.dll");
		if (hHandleMQTT == 0)
		{
			DWORD err = GetLastError();
			DevIOLogMsg( "DevIOInitOpcFunctions", "Error loading DevIOMqttServer.dll : %ld", GetLastError() );
		//	abort();
		}
	}

	if(sDevIOInitialisation.bIOTHUB)
	{
		DevIOLogMsg("DevIOInitOpcFunctions", "Loading DevIOIoTHubServer.dll");
		hHandleIOTHUB = DevIOLoadLibrary("DevIOInitOpcFunctions", "DevIOIoTHubServer.dll");
		if (hHandleIOTHUB == 0)
		{
			DWORD err = GetLastError();
			DevIOLogMsg( "DevIOInitOpcFunctions", "Error loading DevIOIoTHubServer.dll : %ld", GetLastError() );
		//	abort();
		}
	}

	if(sDevIOInitialisation.bLUA)
	{
		DevIOLogMsg("DevIOInitOpcFunctions", "Loading DevIOLuaServer.dll");
		hHandleLUA = DevIOLoadLibrary("DevIOInitOpcFunctions", "DevIOLuaServer.dll");
		if (hHandleLUA == 0)
		{
			DWORD err = GetLastError();
			DevIOLogMsg( "DevIOInitOpcFunctions", "Error loading DevIOLuaServer.dll : %ld", GetLastError() );
		//	abort();
		}
	}

	if(sDevIOInitialisation.bEVTHUB)
	{
		DevIOLogMsg("DevIOInitOpcFunctions", "Loading DevIOEventHubServer.dll");
		hHandleEVTHUB = DevIOLoadLibrary("DevIOInitOpcFunctions", "DevIOEventHubServer.dll");
		if (hHandleEVTHUB == 0)
		{
			DWORD err = GetLastError();
			DevIOLogMsg( "DevIOInitOpcFunctions", "Error loading DevIOEventHubServer.dll : %ld", GetLastError() );
		//	abort();
		}
	}

	if(sDevIOInitialisation.bSIA)
	{
		DevIOLogMsg("DevIOInitOpcFunctions", "Loading DevIOSiaServer.dll");
		hHandleSIA = DevIOLoadLibrary("DevIOInitOpcFunctions", "DevIOSiaServer.dll");
		if (hHandleSIA == 0)
		{
			DWORD err = GetLastError();
			DevIOLogMsg( "DevIOInitOpcFunctions", "Error loading DevIOSiaServer.dll : %ld", GetLastError() );
		//	abort();
		}
	}

	if( (sDevIOInitialisation.achOpcUaServerAddress[0] == '\0' &&
			sDevIOInitialisation.achOpcUaServerModule[0] == '\0' &&
			!sDevIOInitialisation.bIOTHUB &&
			!sDevIOInitialisation.bMQTT &&
			!sDevIOInitialisation.bLUA &&
			!sDevIOInitialisation.bEVTHUB &&
			!sDevIOInitialisation.bSIA &&
			!sDevIOInitialisation.bThingworx &&
			!sDevIOInitialisation.bOPCUA) ||
		sDevIOInitialisation.bOpcDA )
	{
		DevIOLogMsg("DevIOInitOpcFunctions", "Loading DevioOPCClassicServer.dll");
		// OPC Classic uniquement
		hHandleOPC = DevIOLoadLibrary("DevIOInitOpcFunctions", "DevioOPCClassicServer.dll");
	}

	if (sDevIOInitialisation.bOPCUAEvent || sDevIOInitialisation.bOPCUA)
	{
		// OPC UA est utilisé uniquement pour les événements
		DevIOLogMsg("DevIOInitOpcFunctions", "Loading DevioOPCUAServer.dll");
		hHandleOPCEvent = DevIOLoadLibrary("DevIOInitOpcFunctions", "DevioOPCUAServer.dll");
	}

	if (sDevIOInitialisation.bLerneFront)
	{
		DevIOLogMsg("DevIOInitOpcFunctions", "Loading DevioLerneFront.dll");
		hHandleLerne = DevIOLoadLibrary("DevIOInitOpcFunctions", "DevioLerneFront.dll");
	}


	if(hHandleOPC) usNumberOpcFunctions++;
	if(hHandleOPCEvent) usNumberOpcFunctions++;
	if(hHandleLerne) usNumberOpcFunctions++;
	if(hHandleThingworx) usNumberOpcFunctions++;
	if(hHandleMQTT) usNumberOpcFunctions++;
	if(hHandleIOTHUB) usNumberOpcFunctions++;
	if(hHandleLUA) usNumberOpcFunctions++;
	if(hHandleEVTHUB) usNumberOpcFunctions++;
	if(hHandleSIA) usNumberOpcFunctions++;

	 pOpcFunctions = (P_OPC_FUNCTIONS) MemAlloc(sizeof(_OPC_FUNCTIONS)*usNumberOpcFunctions);

	if(pOpcFunctions)
	{
		for(usCmp = 0; usCmp < usNumberOpcFunctions;usCmp++)
		{
			if(hHandleOPC)
			{
				pOpcFunctions[usCmp].hHandle = hHandleOPC; 
				pOpcFunctions[usCmp].type = sDevIOInitialisation.bOPCUA ? OPC_UA : OPC_DA;
				pOpcFunctions[usCmp].mask = sDevIOInitialisation.bOPCUA ? DEVIO_IA_OPCUA : DEVIO_IA_OPCDA;
				hHandleOPC = 0;
			}
			else if(hHandleOPCEvent)
			{
				pOpcFunctions[usCmp].hHandle = hHandleOPCEvent; 
				pOpcFunctions[usCmp].type = OPC_UA; 
				pOpcFunctions[usCmp].mask = DEVIO_IA_OPCUA;
				hHandleOPCEvent = 0;
			}
			else if(hHandleLerne)
			{
				pOpcFunctions[usCmp].hHandle = hHandleLerne; 
				pOpcFunctions[usCmp].type = LERNE;
				pOpcFunctions[usCmp].mask = DEVIO_IA_LERNE;
				hHandleLerne = 0;
			}
			else if(hHandleThingworx)
			{
				pOpcFunctions[usCmp].hHandle = hHandleThingworx; 
				pOpcFunctions[usCmp].type = THINGWORX; 
				pOpcFunctions[usCmp].mask = DEVIO_IA_THINGWORX;
				hHandleThingworx = 0;
			}
			else if(hHandleMQTT)
			{
				pOpcFunctions[usCmp].hHandle = hHandleMQTT; 
				pOpcFunctions[usCmp].type = MQTT; 
				pOpcFunctions[usCmp].mask = DEVIO_IA_MQTT;
				hHandleMQTT = 0;
			}
			else if(hHandleIOTHUB)
			{
				pOpcFunctions[usCmp].hHandle = hHandleIOTHUB; 
				pOpcFunctions[usCmp].type = IOTHUB; 
				pOpcFunctions[usCmp].mask = DEVIO_IA_IOTHUB;
				hHandleIOTHUB = 0;
			}
			else if(hHandleLUA)
			{
				pOpcFunctions[usCmp].hHandle = hHandleLUA; 
				pOpcFunctions[usCmp].type = LUA; 
				pOpcFunctions[usCmp].mask = DEVIO_IA_LUA;
				hHandleLUA = 0;
			}
			else if(hHandleEVTHUB)
			{
				pOpcFunctions[usCmp].hHandle = hHandleEVTHUB; 
				pOpcFunctions[usCmp].type = EVTHUB; 
				pOpcFunctions[usCmp].mask = DEVIO_IA_EVTHUB;
				hHandleEVTHUB = 0;
			}
			else if(hHandleSIA)
			{
				pOpcFunctions[usCmp].hHandle = hHandleSIA; 
				pOpcFunctions[usCmp].type = SIA; 
				pOpcFunctions[usCmp].mask = DEVIO_IA_SIA;
				hHandleSIA = 0;
			}

			if (pOpcFunctions[usCmp].hHandle != 0)
			{
				pOpcFunctions[usCmp].opcInitServer = (OPCINITSERVER)GetProcAddress(pOpcFunctions[usCmp].hHandle, "OPCInitServer");
				pOpcFunctions[usCmp].opcCreateVar = (OPCCREATEVAR)GetProcAddress(pOpcFunctions[usCmp].hHandle, "OPCCreateVar");
				pOpcFunctions[usCmp].opcStartServer = (OPCSTARTSERVER)GetProcAddress(pOpcFunctions[usCmp].hHandle, "OPCStartServer");
				pOpcFunctions[usCmp].opcRemoveVar = (OPCREMOVEVAR)GetProcAddress(pOpcFunctions[usCmp].hHandle, "OPCRemoveVar");
				pOpcFunctions[usCmp].opcWriteVar = (OPCWRITEVAR)GetProcAddress(pOpcFunctions[usCmp].hHandle, "OPCWriteVar");
				pOpcFunctions[usCmp].opcSendEvent = (OPCSENDEVENT)GetProcAddress(pOpcFunctions[usCmp].hHandle, "OPCSendEvent");
				pOpcFunctions[usCmp].opcStopServer = (OPCSTOPSERVER)GetProcAddress(pOpcFunctions[usCmp].hHandle, "OPCStopServer");
				pOpcFunctions[usCmp].opcWriteBloc = (OPCWRITEBLOC)GetProcAddress(pOpcFunctions[usCmp].hHandle, "OPCWriteBloc");
			}
			else
			{
				DevIOLogMsg( "DevIOInitOpcFunctions", "Error opening OPC or another library (%d)", usCmp );
			}
		}
	}
	else
	{
		DevIOLogMsg( "DevIOInitOpcFunctions", "Error alloc library context" );
	}
}

int OPCInitServer(OPCINIT sInit)
{
	USHORT usCmp, usError = DEVIO_ERROR_LOAD;

	//Sleep(30000);
	for(usCmp = 0; usCmp < usNumberOpcFunctions; usCmp++)
	{
		if (pOpcFunctions[usCmp].type == OPC_UA)
		{
			// Ajout pour module OPC UA
			strncpy(sInit.achServerModule, sDevIOInitialisation.achOpcUaServerModule, sizeof(sInit.achServerModule)-1);
			strncpy(sInit.achServerAddress, sDevIOInitialisation.achOpcUaServerAddress, sizeof(sInit.achServerAddress)-1);
			sInit.iServerIpPort = sDevIOInitialisation.iOpcUaServerIpPort;			
			sInit.bHisto = sDevIOInitialisation.bOPCUAHisto;
		}
		else if (pOpcFunctions[usCmp].type == MQTT)
		{
			// Ajout pour module MQTT Server
			strncpy(sInit.achServerModule, sDevIOInitialisation.achMqttServerModule, sizeof(sInit.achServerModule)-1);
			strncpy(sInit.achServerAddress, sDevIOInitialisation.achMqttServerAddress, sizeof(sInit.achServerAddress)-1);
			sInit.iServerIpPort = sDevIOInitialisation.iMqttServerIpPort;			
			sInit.bHisto = sDevIOInitialisation.bMqttWebsockets;
		}
		else if (pOpcFunctions[usCmp].type == THINGWORX)
		{
			// Ajout pour module THINGWORX Server
			strncpy(sInit.achServerModule, sDevIOInitialisation.achThwxServerModule, sizeof(sInit.achServerModule)-1);
			strncpy(sInit.achServerAddress, sDevIOInitialisation.achThwxServerAddress, sizeof(sInit.achServerAddress)-1);
			sInit.iServerIpPort = sDevIOInitialisation.iThwxServerIpPort;			
			sInit.bHisto = sDevIOInitialisation.bThwxEncryption;
		}

		usError = pOpcFunctions[usCmp].opcInitServer(sInit);
		if(usError) 
			DevIOLogMsg( "OPCInitServer", "OPCInitServer library (%d) return (%d)", usCmp, usError);
	}
	return usError;
}

int OPCStartServer()
{
	USHORT usCmp;

	for(usCmp = 0; usCmp < usNumberOpcFunctions; ++usCmp)
	{
		USHORT usError = pOpcFunctions[usCmp].opcStartServer();
		if (usError)
		{
			USHORT usCmp2;
			DevIOLogMsg( "OPCStartServer", "OPCStartServer library (%d) return (%d)", usCmp, usError);

			for (usCmp2 = 0; usCmp2 < usCmp; ++usCmp2)
				OPCStopServer();

			return usError;
		}
	}
	return DEVIO_OK;
}

int OPCStopServer()
{
	USHORT usCmp,usError = DEVIO_OK;

	DevIOLogMsg( "OPCStopServer", "begin" );
	for(usCmp=0;usCmp<usNumberOpcFunctions;usCmp++)
	{
		usError = pOpcFunctions[usCmp].opcStopServer();
		if(usError) 
			DevIOLogMsg( "OPCStopServer", "OPCStopServer library (%d) return (%d)", usCmp, usError);
	}
	DevIOLogMsg( "OPCStopServer", "end" );
	return usError;
}

int OPCCreateVar2(ULONGLONG iaModules, OPCINFOVAR sInfoVar, PULONG pulIndInfoVar)
{
	USHORT usCmp,usError = DEVIO_OK;

	for(usCmp=0;usCmp<usNumberOpcFunctions;usCmp++)
	{
		if ((pOpcFunctions[usCmp].mask & iaModules) == 0)
			continue;
		usError = pOpcFunctions[usCmp].opcCreateVar(sInfoVar, pulIndInfoVar);
		if(usError) 
			DevIOLogMsg( "OPCCreateVar", "OPCCreateVar library (%d) return (%d)", usCmp, usError);
	}

	return usError;
}

int OPCRemoveVar2(ULONGLONG iaModules, OPCINFOVAR sInfoVar)
{
	USHORT usCmp,usError = DEVIO_OK;

	for(usCmp=0;usCmp<usNumberOpcFunctions;usCmp++)
	{
		if ((pOpcFunctions[usCmp].mask & iaModules) == 0)
			continue;
		usError = pOpcFunctions[usCmp].opcRemoveVar(sInfoVar);
		if(usError) 
			DevIOLogMsg( "OPCRemoveVar", "OPCRemoveVar library (%d) return (%d)", usCmp, usError);
	}
	return usError;
}

int OPCWriteVar2(ULONGLONG iaModules, OPCINFOVAR sInfoVar, ULONG ulIndice)
{
	USHORT usCmp,usError = DEVIO_OK;

	for(usCmp=0;usCmp<usNumberOpcFunctions;usCmp++)
	{
		if ((pOpcFunctions[usCmp].mask & iaModules) == 0)
			continue;
		usError = pOpcFunctions[usCmp].opcWriteVar(sInfoVar, ulIndice);
		if(usError) 
			DevIOLogMsg( "OPCWriteVar", "OPCWriteVar library (%d) return (%d)", usCmp, usError);
	}
	return usError;
}

int OPCWriteBloc2(ULONGLONG iaModules, BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	USHORT usCmp;

	for (usCmp = 0; usCmp < usNumberOpcFunctions; ++usCmp)
	{
		USHORT usError;
		if (pOpcFunctions[usCmp].opcWriteBloc == 0 || (pOpcFunctions[usCmp].mask & iaModules) == 0)
			continue;
		usError = pOpcFunctions[usCmp].opcWriteBloc(end, pszEquipmentName, pszBlocName);
		if (usError)
		{
			DevIOLogMsg("OPCWriteBloc", "OPCWriteBloc library (%d) return (%d)", usCmp, usError);
		}
	}
	return DEVIO_OK;
}

int OPCSendEvent2(ULONGLONG iaModules, OPCEVENT sEvent, ULONG ulIndice)
{
	USHORT usCmp,usError = DEVIO_OK;

	for(usCmp=0;usCmp<usNumberOpcFunctions;usCmp++)
	{
		if (pOpcFunctions[usCmp].opcWriteBloc == 0)
			continue;
		usError = pOpcFunctions[usCmp].opcSendEvent(sEvent, ulIndice);
		if(usError) 
			DevIOLogMsg( "OPCSendEvent", "OPCSendEvent library (%d) return (%d)", usCmp, usError);
	}
	return usError;
}

VOID DevioState2OPCState(enum	e_DEVIO_Status usDevioStatus,
								PUSHORT pusOPCState)
{
	switch(usDevioStatus)
	{
	case DEVIO_OK:
	case DEVIO_CONNECTION:
	case DEVIO_NO_BD_REFRESH:
		*pusOPCState = OPCDEVIO_QUALITY_GOOD;      
		break;
	case DEVIO_NO_OK:
		*pusOPCState = OPCDEVIO_QUALITY_BAD;
		break;
	case DEVIO_BAD_CONFIG:
		*pusOPCState = OPCDEVIO_QUALITY_CONFIG_ERROR;
		break;
	case DEVIO_DISCONNECTION:
		*pusOPCState = OPCDEVIO_QUALITY_NOT_CONNECTED;
		break;
	case DEVIO_TIMEOUT_SESSION:
	case DEVIO_TIMEOUT_BYTE:
	case DEVIO_CHECKSUM_ERROR:
		*pusOPCState = OPCDEVIO_QUALITY_COMM_FAILURE;
		break;
	case DEVIO_BUSY:
	case DEVIO_WAIT_INIT:
	case DEVIO_ERROR_LOAD :
	case DEVIO_NOT_SUPPORTED :
	case DEVIO_SYSTEM_ERROR:
	case DEVIO_TOO_SMALL:
	case DEVIO_NOT_FOUND:
	case DEVIO_BAD_PARAMETERS:
	case DEVIO_BAD_OBJECT:
		*pusOPCState = OPCDEVIO_QUALITY_OUT_OF_SERVICE;
		break;
	case DEVIO_TEMPORIZE:
	case DEVIO_MAX_ECHANGES:
	case DEVIO_TIMEOUT_RESPONSE:
		*pusOPCState = OPCDEVIO_QUALITY_LAST_USABLE;
		break;
/*
		*pusOPCState = OPCDEVIO_QUALITY_DEVICE_FAILURE;
		break;
	case 
		*pusOPCState = OPCDEVIO_QUALITY_SENSOR_FAILURE;
		break;
	case 
		*pusOPCState = OPCDEVIO_QUALITY_LAST_KNOWN;
		break;
	case 
		*pusOPCState = OPCDEVIO_QUALITY_SENSOR_CAL;
		break;
	case 
		*pusOPCState = OPCDEVIO_QUALITY_EGU_EXCEEDED;
		break;
	case 
		*pusOPCState = OPCDEVIO_QUALITY_SUB_NORMAL;   
		break;
	case ; 
		*pusOPCState = OPCDEVIO_QUALITY_LOCAL_OVERRIDE;  
		break;

*/
	default: 
		*pusOPCState = OPCDEVIO_QUALITY_UNCERTAIN;  
		break;
	}
}

VOID DevioState2DDEState(enum	e_DEVIO_Status usDevioStatus,
								PUSHORT pusDDEState)
{
	switch(usDevioStatus)
	{
	case DEVIO_OK:
	case DEVIO_CONNECTION:
	case DEVIO_NO_BD_REFRESH:
		*pusDDEState = DDEDEVIO_QUALITY_GOOD;      
		break;
	case DEVIO_NO_OK:
	case DEVIO_DISCONNECTION:
		*pusDDEState = DDEDEVIO_QUALITY_BAD;
		break;
	case DEVIO_BAD_CONFIG:
	case DEVIO_MAX_ECHANGES:
	case DEVIO_TIMEOUT_RESPONSE:
		*pusDDEState = DDEDEVIO_QUALITY_BAD;
		break;
	case DEVIO_TIMEOUT_SESSION:
	case DEVIO_TIMEOUT_BYTE:
	case DEVIO_CHECKSUM_ERROR:
		*pusDDEState = DDEDEVIO_QUALITY_BAD;
		break;
	case DEVIO_BUSY:
	case DEVIO_WAIT_INIT:
	case DEVIO_ERROR_LOAD :
	case DEVIO_NOT_SUPPORTED :
	case DEVIO_SYSTEM_ERROR:
	case DEVIO_ILLEGAL:
	case DEVIO_TOO_SMALL:
	case DEVIO_NO_DATA:
	case DEVIO_NOT_FOUND:
	case DEVIO_BAD_PARAMETERS:
	case DEVIO_BAD_OBJECT:
		*pusDDEState = DDEDEVIO_QUALITY_BAD;
		break;
/*
	case 
		*pusOPCState = OPCDEVIO_QUALITY_SENSOR_FAILURE;
		break;
	case 
		*pusOPCState = OPCDEVIO_QUALITY_LAST_KNOWN;
		break;
	case 
		*pusOPCState = OPCDEVIO_QUALITY_LAST_USABLE;
		break;
	case 
		*pusOPCState = OPCDEVIO_QUALITY_SENSOR_CAL;
		break;
	case 
		*pusOPCState = OPCDEVIO_QUALITY_EGU_EXCEEDED;
		break;
	case 
		*pusOPCState = OPCDEVIO_QUALITY_SUB_NORMAL;   
		break;
	case ; 
		*pusOPCState = OPCDEVIO_QUALITY_LOCAL_OVERRIDE;  
		break;

*/
	default: 
		*pusDDEState = OPCDEVIO_QUALITY_BAD;  
		break;
	}
}


USHORT DevioTypeOPC2ObjectType(USHORT usOPCFormat, PUSHORT pusDevioObjectType)
{
USHORT usErreur = DEVIO_OK;

	switch(usOPCFormat)
	{
	case OPCDEVIO_DATA_BOOL:
		*pusDevioObjectType = DEVIO_DATA_BOOL;
		break;
	case OPCDEVIO_DATA_BYTE:
		*pusDevioObjectType = DEVIO_DATA_BYTE;
		break;
	case OPCDEVIO_DATA_CHAR:
		*pusDevioObjectType = DEVIO_DATA_CHAR;
		break;
	case OPCDEVIO_DATA_USHORT:
		*pusDevioObjectType = DEVIO_DATA_USHORT;
		break;
	case OPCDEVIO_DATA_SHORT:
		*pusDevioObjectType = DEVIO_DATA_SHORT;
		break;
	case OPCDEVIO_DATA_INT:
		*pusDevioObjectType = DEVIO_DATA_INT;
		break;
	case OPCDEVIO_DATA_UINT:
		*pusDevioObjectType = DEVIO_DATA_UINT;
		break;
	case OPCDEVIO_DATA_ULONG:
		*pusDevioObjectType = DEVIO_DATA_ULONG;
		break;
	case OPCDEVIO_DATA_LONG:
		*pusDevioObjectType = DEVIO_DATA_LONG;
		break;
	case OPCDEVIO_DATA_FLOAT:
		*pusDevioObjectType = DEVIO_DATA_FLOAT;
		break;
	case OPCDEVIO_DATA_DOUBLE:
		*pusDevioObjectType = DEVIO_DATA_DOUBLE;
		break;
	default:
		usErreur = DEVIO_NO_OK;
		break;
	}

	return usErreur;
}


USHORT DevioTypeObject2OPCType(enum e_DEVIO_IOType usDevioObjectType,PUSHORT pusOPCFormat,
							   _DEVIO_VALUE sDefaultValue,
							   _POPCDEVIO_VALUE psOPCValue)
{
USHORT usErreur = DEVIO_OK;

	switch(usDevioObjectType)
	{
	case DEVIO_SERVER:
	case DEVIO_CHANNEL_INTERFACE :
	case DEVIO_CHANNEL_PARAMETERS :
	case DEVIO_BOARD :
	case DEVIO_CHANNEL :
	case DEVIO_EQUIPMENT_INTERFACE :
	case DEVIO_EQUIPMENT :
	case DEVIO_BLOC :
	case DEVIO_DATA_HISTORICAL :
	case DEVIO_DATA_FILE :
		// ce sont les statuts de ces informations (statuts ou état) qui sont remontés
		*pusOPCFormat = OPCDEVIO_DATA_USHORT ;
		if(psOPCValue)
		{
			if(sDefaultValue.us == DEVIO_CONNECTION)
				psOPCValue->us = DEVIO_OK;
			else
				psOPCValue->us = sDefaultValue.us;
		}
		break;
	case DEVIO_DATA_BOOL :
		*pusOPCFormat = OPCDEVIO_DATA_BOOL ;
		if(psOPCValue)
			psOPCValue->b = sDefaultValue.b ;
		break;
	case DEVIO_DATA_BYTE :
		*pusOPCFormat = OPCDEVIO_DATA_BYTE ;
		if(psOPCValue)
			psOPCValue->by = sDefaultValue.by ;
		break;
	case DEVIO_DATA_UCHAR :
		//@@ question bruno
		*pusOPCFormat = OPCDEVIO_DATA_CHAR ;
		if(psOPCValue)
			psOPCValue->c = sDefaultValue.c ;
		break;
	case DEVIO_DATA_CHAR :
		*pusOPCFormat= OPCDEVIO_DATA_CHAR ;
		if(psOPCValue)
			psOPCValue->c = sDefaultValue.c ;
		break;
	case DEVIO_DATA_USHORT : 
		*pusOPCFormat = OPCDEVIO_DATA_USHORT ;
		if(psOPCValue)
			psOPCValue->us = sDefaultValue.us ;
		break;
	case DEVIO_DATA_SHORT :       
		*pusOPCFormat = OPCDEVIO_DATA_SHORT ;
		if(psOPCValue)
			psOPCValue->s = sDefaultValue.s ;
		break;
	case DEVIO_DATA_UINT :
		*pusOPCFormat = OPCDEVIO_DATA_UINT ;
		if(psOPCValue)
			psOPCValue->ui = sDefaultValue.ui ;
		break;
	case DEVIO_DATA_INT :
		*pusOPCFormat = OPCDEVIO_DATA_INT ;
		if(psOPCValue)
			psOPCValue->i = sDefaultValue.i ;
		break;
	case DEVIO_DATA_ULONG :
		*pusOPCFormat = OPCDEVIO_DATA_ULONG ;
		if(psOPCValue)
			psOPCValue->ul = sDefaultValue.ul ;
		break;
	case DEVIO_DATA_LONG :
		*pusOPCFormat = OPCDEVIO_DATA_LONG ;
		if(psOPCValue)
			psOPCValue->l = sDefaultValue.l ;
		break;
	case DEVIO_DATA_FLOAT :
		*pusOPCFormat = OPCDEVIO_DATA_FLOAT ;
		if(psOPCValue)
			psOPCValue->f = sDefaultValue.f ;
		break;
	case DEVIO_DATA_DOUBLE :	
		*pusOPCFormat = OPCDEVIO_DATA_DOUBLE ;
		if(psOPCValue)
			psOPCValue->d = sDefaultValue.d ;
		break;
// @@ BG modif 06/07/2006 modif pour prise en compte des tableaux
//	case DEVIO_DATA_ARRAY :
//		*pusOPCFormat = OPCDEVIO_DATA_ARRAY ;
//		break;
	case DEVIO_DATA_ARRAY :
		*pusOPCFormat = OPCDEVIO_DATA_ARRAY ;

		// @@ 28 10 2002 Modif B.GRECO pour init de la lng etc ...... de la var DATA String 
		if(psOPCValue)
		{
			psOPCValue->sBuffer.usLengthMax  = sDefaultValue.sBuffer.usLengthMax ;
			psOPCValue->sBuffer.usLength = sDefaultValue.sBuffer.usLength;
			psOPCValue->sBuffer.pvData  = sDefaultValue.sBuffer.pvData ;
			psOPCValue->sBuffer.usObjectType = sDefaultValue.sBuffer.usObjectType;
		}
		break;
//	case DEVIO_DATA_STRUCTURE :
//		sInfoVar.iFormat = OPCDEVIO_DATA_USHORT ;
//		break;
	case DEVIO_DATA_STRING :
		*pusOPCFormat  = OPCDEVIO_DATA_STRING ;

		// @@ 28 10 2002 Modif B.GRECO pour init de la lng etc ...... de la var DATA String 
		if(psOPCValue)
		{
			psOPCValue->sBuffer.usLengthMax  = sDefaultValue.sBuffer.usLengthMax ;
			psOPCValue->sBuffer.usLength = sDefaultValue.sBuffer.usLength;
			psOPCValue->sBuffer.pvData  = sDefaultValue.sBuffer.pvData ;
			psOPCValue->sBuffer.usObjectType = sDefaultValue.sBuffer.usObjectType;
		}

		break;

	case DEVIO_DATA_PHYSICAL:
		*pusOPCFormat = OPCDEVIO_DATA_DOUBLE ;
		if(psOPCValue)
			psOPCValue->d = sDefaultValue.d ;
		break;
	case DEVIO_DATA_LOGICAL:
	case DEVIO_DATA_ALARM:
		*pusOPCFormat = OPCDEVIO_DATA_BOOL ;
		if(psOPCValue)
			psOPCValue->b = sDefaultValue.b ;
		break;
	case DEVIO_DATA_COUNTER:
		*pusOPCFormat = OPCDEVIO_DATA_DOUBLE ;
		if(psOPCValue)
			psOPCValue->d = sDefaultValue.d ;
		break;
	case DEVIO_DATA_CHRONOMETER:
		*pusOPCFormat = OPCDEVIO_DATA_DOUBLE ;
		if(psOPCValue)
			psOPCValue->d = sDefaultValue.d ;
		break;
	case DEVIO_DATA_DAY_TIME:
		//*pusOPCFormat = OPCDEVIO_DATA_ULONG ;
		//if(psOPCValue)
		//	psOPCValue->ul = sDefaultValue.sTime.ulTimeT ;
		*pusOPCFormat = OPCDEVIO_DATA_DAY_TIME;
		if(psOPCValue)
		{
			
			SYSTEMTIME SystemTime  ;
			struct tm *ptime;
			time_t ullTime = sDefaultValue.sTime.ulTimeT;

			if(sDevIOInitialisation.bOPCLocalTime)
				ptime = localtime( &(ullTime));
			else
				ptime = gmtime( &(ullTime));

			if(ptime)
			{
				memset(&SystemTime,0,sizeof(SYSTEMTIME));
				SystemTime.wYear = ptime->tm_year + 1900;
				SystemTime.wMonth = ptime->tm_mon + 1;
				SystemTime.wDay = ptime->tm_mday;
				SystemTime.wHour = ptime->tm_hour;
				SystemTime.wMinute = ptime->tm_min;
				SystemTime.wSecond = ptime->tm_sec;
				SystemTime.wMilliseconds = sDefaultValue.sTime.usMs;
				SystemTimeToFileTime(&SystemTime,&psOPCValue->fTime);
			}
		}
		break;
	default:
		usErreur = DEVIO_BAD_OBJECT ;
		break;
	}

return(usErreur);
}


USHORT DevioTypeObject2DDEType(enum e_DEVIO_IOType usDevioObjectType,PUSHORT pusDDEFormat,
							   _DEVIO_VALUE sDefaultValue,
							   _PDDEDEVIO_VALUE psDDEValue)
{
USHORT usErreur = DEVIO_OK;

	switch(usDevioObjectType)
	{
	case DEVIO_SERVER:
	case DEVIO_CHANNEL_INTERFACE :
	case DEVIO_CHANNEL_PARAMETERS :
	case DEVIO_BOARD :
	case DEVIO_CHANNEL :
	case DEVIO_EQUIPMENT_INTERFACE :
	case DEVIO_EQUIPMENT :
	case DEVIO_BLOC :
	case DEVIO_DATA_HISTORICAL :
	case DEVIO_DATA_FILE :
		// ce sont les statuts de ces informations (statuts ou état) qui sont remontés
		*pusDDEFormat = DDEDEVIO_DATA_USHORT ;
		if(psDDEValue)
			psDDEValue->us = sDefaultValue.us ;
		break;
	case DEVIO_DATA_BOOL :
		*pusDDEFormat = DDEDEVIO_DATA_BOOL ;
		if(psDDEValue)
			psDDEValue->b = sDefaultValue.b ;
		break;
	case DEVIO_DATA_BYTE :
		*pusDDEFormat = DDEDEVIO_DATA_BYTE ;
		if(psDDEValue)
			psDDEValue->by = sDefaultValue.by ;
		break;
	case DEVIO_DATA_UCHAR :
		//@@ question bruno
		*pusDDEFormat = DDEDEVIO_DATA_CHAR ;
		if(psDDEValue)
			psDDEValue->c = sDefaultValue.c ;
		break;
	case DEVIO_DATA_CHAR :
		*pusDDEFormat= DDEDEVIO_DATA_CHAR ;
		if(psDDEValue)
			psDDEValue->c = sDefaultValue.c ;
		break;
	case DEVIO_DATA_USHORT : 
		*pusDDEFormat = DDEDEVIO_DATA_USHORT ;
		if(psDDEValue)
			psDDEValue->us = sDefaultValue.us ;
		break;
	case DEVIO_DATA_SHORT :       
		*pusDDEFormat = DDEDEVIO_DATA_SHORT ;
		if(psDDEValue)
			psDDEValue->s = sDefaultValue.s ;
		break;
	case DEVIO_DATA_UINT :
		*pusDDEFormat = DDEDEVIO_DATA_UINT ;
		if(psDDEValue)
			psDDEValue->ui = sDefaultValue.ui ;
		break;
	case DEVIO_DATA_INT :
		*pusDDEFormat = DDEDEVIO_DATA_INT ;
		if(psDDEValue)
			psDDEValue->i = sDefaultValue.i ;
		break;
	case DEVIO_DATA_ULONG :
		*pusDDEFormat = DDEDEVIO_DATA_ULONG ;
		if(psDDEValue)
			psDDEValue->ul = sDefaultValue.ul ;
		break;
	case DEVIO_DATA_LONG :
		*pusDDEFormat = DDEDEVIO_DATA_LONG ;
		if(psDDEValue)
			psDDEValue->l = sDefaultValue.l ;
		break;
	case DEVIO_DATA_FLOAT :
		*pusDDEFormat = DDEDEVIO_DATA_FLOAT ;
		if(psDDEValue)
			psDDEValue->f = sDefaultValue.f ;
		break;
	case DEVIO_DATA_DOUBLE :	
		*pusDDEFormat = DDEDEVIO_DATA_DOUBLE ;
		if(psDDEValue)
			psDDEValue->d = sDefaultValue.d ;
		break;
//	case DEVIO_DATA_ARRAY :
//		*pusDDEFormat = DDEDEVIO_DATA_ARRAY ;
//		break;
//		case DEVIO_DATA_STRUCTURE :
//			sInfoVar.iFormat = DDEDEVIO_DATA_USHORT ;
//			break;
//	case DEVIO_DATA_STRING :
//		*pusDDEFormat = DDEDEVIO_DATA_STRING ;
//		break;
//	case DEVIO_DATA_STRUCTURE :
//		sInfoVar.iFormat = DDEDEVIO_DATA_USHORT ;
//		break;
	case DEVIO_DATA_PHYSICAL:
		*pusDDEFormat = DDEDEVIO_DATA_DOUBLE ;
		if(psDDEValue)
			psDDEValue->d = sDefaultValue.d ;
		break;
	case DEVIO_DATA_LOGICAL:	
	case DEVIO_DATA_ALARM:	
		*pusDDEFormat = DDEDEVIO_DATA_BOOL ;
		if(psDDEValue)
			psDDEValue->b = sDefaultValue.b ;
		break;
	case DEVIO_DATA_COUNTER:
		*pusDDEFormat = DDEDEVIO_DATA_DOUBLE ;
		if(psDDEValue)
			psDDEValue->d = sDefaultValue.d ;
		break;	
	case DEVIO_DATA_CHRONOMETER:
		*pusDDEFormat = DDEDEVIO_DATA_DOUBLE ;
		if(psDDEValue)
			psDDEValue->d = sDefaultValue.d ;
		break;
	case DEVIO_DATA_DAY_TIME:
		*pusDDEFormat = DDEDEVIO_DATA_ULONG ;
		if(psDDEValue)
			psDDEValue->ul = sDefaultValue.ul ;
	default:
		usErreur = DEVIO_BAD_OBJECT ;
		break;
	}

return(usErreur);
}
//JR ajout des groupes OPC
//
DEVIO_API USHORT DevIOFindGroupServerOPC(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,enum e_DEVIO_IOType usDevioObjectType,PSZ pszGroupeOpc,PSZ pszNameChange)
{
	USHORT usErreur = DEVIO_OK;
	_DEVIO_PASSPORT sPassport;
	CHAR pszNameTotalisateur[DEVIO_LEN_OBJECT_LONG_NAME+1];
	BOOL bConvert = FALSE ;

	memset(pszGroupeOpc,0,MAX_PATH);
	*pszNameChange = 0; 

	if(!sDevIOInitialisation.bOPCInhibe)
	{
		if(	strcmp(pszName,DEVIO_CLIENT_WATCHDOG) == 0 ||
			strcmp(pszName,DEVIO_CMD_LINE) == 0 ||
			strcmp(pszName,DEVIO_RESP_LINE) == 0 ||
			strcmp(pszName,DEVIO_ERROR) == 0 ||		
			strcmp(pszName,DEVIO_MSG_SYSTEM) == 0 ||	
			strcmp(pszName,DEVIO_UNKNOWN_CNX) == 0 	||		
			strcmp(pszName,DEVIO_REDUNDANCY_IOCTRL) == 0  ||			
			strcmp(pszName,DEVIO_REDUNDANCY_STATE) == 0 	 ||	
			strcmp(pszName,DEVIO_SERVER_WATCHDOG) == 0  ||
			strcmp(pszName,DEVIO_VERSION_DB) == 0  ||
			strcmp(pszName,DEVIO_PATH_BASE) == 0  ||
			strcmp(pszName,DEVIO_HISTO_PENDING) == 0 ||
			strcmp(pszName,DEVIO_DATA_UPDATED) == 0 ||
			strcmp(pszName,DEVIO_AUTOCNX_DISABLED) == 0 )
		{
			sprintf(pszGroupeOpc,"%s",G_OPC_SERVER);

			if(strcmp(pszName,DEVIO_CMD_LINE)==0)
				sprintf(pszNameChange,"_%s",DEVIO_CMD_LINE);
			if(strcmp(pszName,DEVIO_RESP_LINE)==0)
				sprintf(pszNameChange,"_%s",DEVIO_RESP_LINE);
		}
		else if (strncmp(pszName, DEVIO_VOLUMES_PFX, strlen(DEVIO_VOLUMES_PFX)) == 0)
		{
			strcpy(pszGroupeOpc, G_OPC_SERVER ":" G_OPC_VOLUMES);
			strcpy(pszNameChange, pszName + strlen(DEVIO_VOLUMES_PFX));
		}
		else
		{
			if((usDevioObjectType != DEVIO_DATA_CHRONOMETER) && 
							(usDevioObjectType != DEVIO_DATA_COUNTER))
			{
					usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;
					
					bConvert = DevIOIsConvertedData(&sPassport);
			}
			else
			{
					strcpy(pszNameTotalisateur,pszName);
					// mettre le /0 avant le prefixe de tranche horaiare _XX
					pszNameTotalisateur[strlen(pszName)-DEVIO_MAX_HOUR2TEXTE] = 0 ;
					usErreur = DevIOGetPassport(pszNameTotalisateur,hDevIOHandle,&sPassport) ;
			}

			if (!usErreur)
			{
				switch(usDevioObjectType)
				{	
					case DEVIO_BOARD :
						sprintf(pszGroupeOpc,"%s:%s",G_OPC_Cards,pszName);
						sprintf(pszNameChange,"_State");

						break;
					case DEVIO_CHANNEL_INTERFACE :
						sprintf(pszGroupeOpc,"%s:%s",G_OPC_IC,pszName);
						sprintf(pszNameChange,"_State");
						break;

					case DEVIO_CHANNEL :
						if(!sDevIOInitialisation.bOPCShortName)
						{
							sprintf(pszGroupeOpc,"%s:%s:%s:%s",
									G_OPC_IC,
									sPassport.psChannelInterface->sHeader.aucName,
									G_OPC_Channels,
									pszName);
						}
						else
						{
							sprintf(pszGroupeOpc,"%s:%s", G_OPC_Channels, pszName);
						}

						sprintf(pszNameChange,"_State");
						break;

					case DEVIO_EQUIPMENT_INTERFACE :
						sprintf(pszGroupeOpc,"%s:%s",G_OPC_IE,pszName);
						sprintf(pszNameChange,"_State");
						break;
					case DEVIO_EQUIPMENT :
						sprintf(pszGroupeOpc,"%s",
								pszName);
						sprintf(pszNameChange,"_State");
						break;
					case DEVIO_BLOC	:
						sprintf(pszGroupeOpc,"%s:%s:%s",
								sPassport.psEquipment->sHeader.aucName,
								G_OPC_Blocks,pszName);
						sprintf(pszNameChange,"_State");
						break;	
					case DEVIO_DATA_BOOL:		
					case DEVIO_DATA_BYTE:			
					case DEVIO_DATA_UCHAR:	
					case DEVIO_DATA_CHAR:		
					case DEVIO_DATA_USHORT:	
					case DEVIO_DATA_SHORT:	
					case DEVIO_DATA_UINT:		
					case DEVIO_DATA_INT:	
					case DEVIO_DATA_ULONG:	
					case DEVIO_DATA_LONG:		
					case DEVIO_DATA_FLOAT:	
					case DEVIO_DATA_DOUBLE:	
					case DEVIO_DATA_ARRAY:	
					case DEVIO_DATA_STRUCTURE:
					case DEVIO_DATA_STRING:
						// ED CF le 5/10/2006 : possibiilté d'arborescence courte dans OPC (modèles
						// multi-équipeement différents, vus d'un SCADA..
						if(!sDevIOInitialisation.bOPCShortName)
						{
							if(sPassport.psBloc)
							{
								switch(sPassport.sMem.psData->sHeaderIO.usIOType)
								{
									case DEVIO_INPUT:
										sprintf(pszGroupeOpc,"%s:%s:%s:%s",
										sPassport.psEquipment->sHeader.aucName,
										G_OPC_Blocks,
										sPassport.psBloc->sHeader.aucName,G_OPC_Input);
									break;
									case DEVIO_OUTPUT:
										sprintf(pszGroupeOpc,"%s:%s:%s:%s",
										sPassport.psEquipment->sHeader.aucName,
										G_OPC_Blocks,
										sPassport.psBloc->sHeader.aucName,G_OPC_Output);
									break;
									case DEVIO_INPUT_OUTPUT:
										sprintf(pszGroupeOpc,"%s:%s:%s:%s",
										sPassport.psEquipment->sHeader.aucName,
										G_OPC_Blocks,
										sPassport.psBloc->sHeader.aucName,G_OPC_IO);
									break;
									default:
										usErreur = DEVIO_BAD_OBJECT;
									break;
								}
							}
							else
							{
								switch(sPassport.sMem.psData->sHeaderIO.usIOType)
								{
									case DEVIO_INPUT:
										sprintf(pszGroupeOpc,"%s:%s:%s",
										sPassport.psEquipment->sHeader.aucName,
										G_OPC_Data,G_OPC_Input);
									break;
									case DEVIO_OUTPUT:
										sprintf(pszGroupeOpc,"%s:%s:%s",
										sPassport.psEquipment->sHeader.aucName,
										G_OPC_Data,G_OPC_Output);
									break;
									case DEVIO_INPUT_OUTPUT:
										sprintf(pszGroupeOpc,"%s:%s:%s",
										sPassport.psEquipment->sHeader.aucName,
										G_OPC_Data,G_OPC_IO);
									break;
									default:
										usErreur = DEVIO_BAD_OBJECT;
									break;
								}

							}
						}
						else
						{
							sprintf(pszGroupeOpc,"%s",sPassport.psEquipment->sHeader.aucName);
						}
					break;
					case DEVIO_DATA_DAY_TIME:
						if(!sDevIOInitialisation.bOPCShortName)
						{
							sprintf(pszGroupeOpc,"%s:%s",
									sPassport.psEquipment->sHeader.aucName,
									G_OPC_TimestampClocks);
						}
						else
						{
							sprintf(pszGroupeOpc,"%s",
									sPassport.psEquipment->sHeader.aucName);
						}
					break;
					case DEVIO_DATA_HISTORICALS_RECORDS:
						break;
					case DEVIO_DATA_HISTORICAL:
						if(!sDevIOInitialisation.bOPCShortName)
						{
							sprintf(pszGroupeOpc,"%s:%s:%s",
								sPassport.psEquipment->sHeader.aucName,
								G_OPC_Logs, pszName);
						}
						else
						{
							sprintf(pszGroupeOpc,"%s:%s",
								sPassport.psEquipment->sHeader.aucName,
								pszName);
						}
						sprintf(pszNameChange,"_State");
					break;
					case DEVIO_DATA_FILE:
						if(!sDevIOInitialisation.bOPCShortName)
						{
							sprintf(pszGroupeOpc,"%s:%s:%s",
									sPassport.psEquipment->sHeader.aucName,
									G_OPC_Files, pszName);
						}
						else
						{
							sprintf(pszGroupeOpc,"%s:%s",
									sPassport.psEquipment->sHeader.aucName,
									pszName);
						}
						sprintf(pszNameChange,"_State");
					break;

					case DEVIO_DATA_PHYSICAL:
						if( sPassport.psEquipment )
						{
							if( !sDevIOInitialisation.bOPCShortName )
								sprintf( pszGroupeOpc, "%s:%s:%s", sPassport.psEquipment->sHeader.aucName,
										 G_OPC_Variables, G_OPC_PhysicalVariables );
							else
								sprintf( pszGroupeOpc, "%s", sPassport.psEquipment->sHeader.aucName );
						}
						else
							sprintf( pszGroupeOpc, "%s:%s", G_OPC_Variables, G_OPC_PhysicalVariables );
					break;

					case DEVIO_DATA_LOGICAL:
						if( sPassport.psEquipment )
						{
							if( !sDevIOInitialisation.bOPCShortName )
								sprintf( pszGroupeOpc, "%s:%s:%s", sPassport.psEquipment->sHeader.aucName,
										 G_OPC_Variables, G_OPC_LogicVariables );
							else
								sprintf( pszGroupeOpc, "%s", sPassport.psEquipment->sHeader.aucName );
						}
						else
							sprintf( pszGroupeOpc, "%s:%s", G_OPC_Variables, G_OPC_LogicVariables );
					break;

					case DEVIO_DATA_ALARM:
						if( sPassport.psEquipment )
						{
							if( !sDevIOInitialisation.bOPCShortName )
								sprintf( pszGroupeOpc, "%s:%s:%s", sPassport.psEquipment->sHeader.aucName,
										 G_OPC_Variables, G_OPC_AlarmVariables );
							else
								sprintf( pszGroupeOpc, "%s", sPassport.psEquipment->sHeader.aucName );
						}
						else
							sprintf( pszGroupeOpc, "%s:%s", G_OPC_Variables, G_OPC_AlarmVariables );
					break;

					case DEVIO_DATA_COUNTER:
						if( sPassport.psEquipment )
						{
							if( !sDevIOInitialisation.bOPCShortName )
								sprintf( pszGroupeOpc, "%s:%s:%s", sPassport.psEquipment->sHeader.aucName,
										 G_OPC_Variables, G_OPC_CounterVariables );
							else
								sprintf( pszGroupeOpc, "%s", sPassport.psEquipment->sHeader.aucName );
						}
						else
							sprintf( pszGroupeOpc, "%s:%s", G_OPC_Variables, G_OPC_CounterVariables );
					break;

					case DEVIO_DATA_CHRONOMETER:
						if( sPassport.psEquipment )
						{
							if( !sDevIOInitialisation.bOPCShortName )
								sprintf( pszGroupeOpc, "%s:%s:%s", sPassport.psEquipment->sHeader.aucName,
										 G_OPC_Variables, G_OPC_TimerVariables );
							else
								sprintf( pszGroupeOpc, "%s", sPassport.psEquipment->sHeader.aucName );
						}
						else
							sprintf( pszGroupeOpc, "%s:%s", G_OPC_Variables, G_OPC_TimerVariables );
					break;

					case DEVIO_TASK:
							sprintf(pszGroupeOpc,"%s",
								G_OPC_Tasks);
					break;
					case DEVIO_SCRIPT:
							sprintf(pszGroupeOpc,"%s",
								G_OPC_Scripts);
					break;
					break;
					case DEVIO_GROUP:
					case DEVIO_GROUP_CONTEXT:
						sprintf(pszGroupeOpc,"%s",
								G_OPC_Contexts);
					break;
					case DEVIO_CURVE_XY:	
					case DEVIO_CURVE_XYZ:
						sprintf(pszGroupeOpc,"%s:%s",
								G_OPC_Algorithms,G_OPC_StraighLineInterpolations);
					break;
					default:
						usErreur = DEVIO_NOT_SUPPORTED;
					break;

				}
			}
		}
	}
	return(usErreur);
}

DEVIO_API USHORT DevIORegisterServerOPC(PSZ pszName,
										_DEVIO_OBJECT_HANDLE hDevIOHandle,
										enum e_DEVIO_Objects usDevioObjectType,
										enum e_DEVIO_IOType usDevioIOType,
										_DEVIO_VALUE sDefaultValue,
										_DEVIO_STATE usObjectState,
										_DEVIO_TIME  sTime,
										_PDEVIO_OBJECT_HANDLE phOPCHandle,
										PSZ pszGroup,PSZ pszNameChange)
{
USHORT usErreur = DEVIO_OK;
OPCINFOVAR sDevioOPCServerData;
SYSTEMTIME SystemTime  ;
_DEVIO_PASSPORT sPassport;
CHAR pszNameTotalisateur[DEVIO_LEN_OBJECT_LONG_NAME+1];
BOOL bConvert = FALSE ;
struct tm *ptime;
time_t ullTime = 0;

	if(!sDevIOInitialisation.bOPCInhibe)
	{
		// OPC non inhibé cf fonction devIOArgument -NO_OPC

		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		if(phOPCHandle == NULL)
		{
			// les infos sont dans le DICO (confguration)
			if((usDevioObjectType != DEVIO_DATA_CHRONOMETER) && 
						(usDevioObjectType != DEVIO_DATA_COUNTER))
			{
				usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;
				
				bConvert = DevIOIsConvertedData(&sPassport);
			}
			else
			{
				strcpy(pszNameTotalisateur,pszName);
				// mettre le /0 avant le prefixe de tranche horaiare _XX
				pszNameTotalisateur[strlen(pszName)-DEVIO_MAX_HOUR2TEXTE] = 0 ;
				usErreur = DevIOGetPassport(pszNameTotalisateur,hDevIOHandle,&sPassport) ;
			}
		}
		else
		{
			// création d'niformations internes au serveur, non référencé dans le DICO
			// exemple : commandes / réponses en ligne...
			usErreur = DEVIO_OK ;
			// le HANDLE est en paramétres de la fonction
		}

		if(!usErreur)
		{
			sDevioOPCServerData.iFormat = 0 ;

			if(!bConvert )		
			{
				// format des données pour OPC
				usErreur = DevioTypeObject2OPCType(usDevioObjectType,
												(PUSHORT)(&sDevioOPCServerData.iFormat),
												sDefaultValue,
												&sDevioOPCServerData.Valeur);
			}
			else
			{
				// format des données pour OPC = DOUBLE pour les données convertie
				usErreur = DevioTypeObject2OPCType(DEVIO_DATA_DOUBLE,
												(PUSHORT)(&sDevioOPCServerData.iFormat),
												sDefaultValue,
												&sDevioOPCServerData.Valeur);
			}
			sDevioOPCServerData.iTypeDevIO = usDevioObjectType;

			if(!usErreur)
			{
				// type ENTREE/SORTIE
				switch(usDevioIOType)
				{
				case DEVIO_INPUT:
					if(!sDevIOInitialisation.bSimulation)
					{
						sDevioOPCServerData.iType = OPCDEVIO_INPUT;
					}
					else
					{
						// base simulée, donc inversée
						sDevioOPCServerData.iType = OPCDEVIO_OUTPUT;
					}
					break;
				case DEVIO_OUTPUT:
					if(!sDevIOInitialisation.bSimulation)
					{
						sDevioOPCServerData.iType = OPCDEVIO_INPUT_OUTPUT; // CF 07/03/07 OPCDEVIO_INPUT_OUTPUT remplace OPCDEVIO_OUTPUT 
																		   // pour visibilité en client OPC des sorties
					}
					else
					{
						// base simulée, donc inversée
						sDevioOPCServerData.iType = OPCDEVIO_INPUT_OUTPUT; // CF 07/03/07 OPCDEVIO_INPUT_OUTPUT remplace OPCDEVIO_INPUT
					}
					break;
				case DEVIO_INPUT_OUTPUT:
					sDevioOPCServerData.iType = OPCDEVIO_INPUT_OUTPUT;
					break;
				default:
					usErreur = DEVIO_BAD_OBJECT ;
					break;
				}
			
				// Acces Synchrone
				sDevioOPCServerData.iAcces = OPCDEVIO_SYNCHRONE;
				
				if((sDevioOPCServerData.iFormat == OPCDEVIO_DATA_ARRAY) ||
					(sDevioOPCServerData.iFormat == OPCDEVIO_DATA_STRING) )
				{
					// sous type des élément du tableau
					usErreur = DevioTypeObject2OPCType(sDefaultValue.sBuffer.usObjectType ,
											&(sDevioOPCServerData.Valeur.sBuffer.usObjectType),
												sDefaultValue,NULL);
					sDevioOPCServerData.Valeur.sBuffer.usLengthMax = sDefaultValue.sBuffer.usLengthMax;
				}

				if(!usErreur)
				{
					// nom de la variable
					strcpy(sDevioOPCServerData.aucNomVar,pszName);

					// handle de la donneé, pour le serveur
					if(phOPCHandle == NULL)
					{
						// handle dans la conf = DICO
						sDevioOPCServerData.ulHandle = sPassport.sId.hObjectHandle ;
					}
					else
					{
						// HANDLE hors conf, passer en paramètre
						sDevioOPCServerData.ulHandle = *phOPCHandle ;
					}

					// état par défaut
					DevioState2OPCState(usObjectState,&sDevioOPCServerData.usEtat) ;

					//DEB init du FileTime
					//if(sTime.ulTimeT != 0)
					//{
					//JR 09/05/2007
					ullTime = sTime.ulTimeT;

					if(sDevIOInitialisation.bOPCLocalTime)
						ptime = localtime( &(ullTime));
					else
						ptime = gmtime( &(ullTime));

					if(ptime)
					{
							memset(&SystemTime,0,sizeof(SYSTEMTIME));
							SystemTime.wYear = ptime->tm_year + 1900;
							SystemTime.wMonth = ptime->tm_mon + 1;
							SystemTime.wDay = ptime->tm_mday;
							SystemTime.wHour = ptime->tm_hour;
							SystemTime.wMinute = ptime->tm_min;
							SystemTime.wSecond = ptime->tm_sec;
							SystemTime.wMilliseconds = sTime.usMs;
							SystemTimeToFileTime(&SystemTime,&sDevioOPCServerData.fTime);
					}
					//}
					// Modif CF 05/03/07 Fait dans l'init
					/*else
					{
						GetSystemTime( &SystemTime);
						SystemTimeToFileTime(&SystemTime, &sDevioOPCServerData.fTime);
					}
					*/
					//FIN init du FileTime
					if(*pszNameChange != 0)
					{					
						memset(sDevioOPCServerData.aucNomVar,0,OPCDEVIO_LEN_OBJECT_NAME+1);
						memcpy(sDevioOPCServerData.aucNomVar,pszNameChange,min(strlen(pszNameChange),OPCDEVIO_LEN_OBJECT_NAME+1));
					}
						

					memset(sDevioOPCServerData.aucChemin,0,MAX_PATH+1);
					strncpy(sDevioOPCServerData.aucChemin,pszGroup,MAX_PATH+1);

					sDevioOPCServerData.bHisto = FALSE;
					sDevioOPCServerData.ulPeriodicity = DEVIO_UNSIGNIFIANT;
					sDevioOPCServerData.dAlarmLowerBound = 0.0;
					sDevioOPCServerData.dAlarmUpperBound = 0.0;
					sDevioOPCServerData.bAlarmLB = FALSE;
					sDevioOPCServerData.bAlarmUB = FALSE;
					sDevioOPCServerData.usTypeRecord = HISTO_RECORD_TYPE_MAX;
					sDevioOPCServerData.usFamily = phOPCHandle == 0 ? sPassport.sMem.psHeader->usEvenFamilly : 254;
					sDevioOPCServerData.bHistoValue = FALSE;

					if (phOPCHandle != NULL)
					{
						strcpy( sDevioOPCServerData.aucEquipmentAddress, "" );
						strcpy( sDevioOPCServerData.aucEquipmentParameters, "" );
						strcpy( sDevioOPCServerData.aucAddress, "" );
						strcpy(sDevioOPCServerData.aucParameters, "");
					}
					else if (sPassport.sId.usObjectType == DEVIO_EQUIPMENT)
					{
						strncpy( sDevioOPCServerData.aucEquipmentAddress, sPassport.psEquipment->aucAddress, sizeof sDevioOPCServerData.aucEquipmentAddress - 1 );
						strncpy( sDevioOPCServerData.aucEquipmentParameters,sPassport.psEquipment->aucParameters, sizeof sDevioOPCServerData.aucEquipmentParameters - 1);
						strncpy( sDevioOPCServerData.aucAddress, sPassport.psEquipment->aucAddress, sizeof sDevioOPCServerData.aucAddress - 1 );
						strcpy(	sDevioOPCServerData.aucParameters, "");
					}
					else if (sPassport.sId.usObjectType >= DEVIO_BLOC && sPassport.sId.usObjectType <= DEVIO_DATA_FILE)
					{
						strncpy( sDevioOPCServerData.aucEquipmentAddress, sPassport.psEquipment->aucAddress, sizeof sDevioOPCServerData.aucEquipmentAddress - 1 );
						strncpy( sDevioOPCServerData.aucEquipmentParameters, sPassport.psEquipment->aucParameters, sizeof sDevioOPCServerData.aucEquipmentParameters - 1 );
						strncpy( sDevioOPCServerData.aucAddress, sPassport.sMem.psHeaderGlobalIO->sHeaderIO.aucAddress, sizeof sDevioOPCServerData.aucAddress - 1 );			
						strncpy( sDevioOPCServerData.aucParameters, sPassport.sMem.psHeaderGlobalIO->sHeaderIO.aucParameters, sizeof sDevioOPCServerData.aucParameters - 1);
						
						sDevioOPCServerData.bHisto = (sPassport.sMem.psHeader->ulClients & DEVIO_HAS_HISTORICAL) ? TRUE : FALSE;
						sDevioOPCServerData.ulClients = sPassport.sMem.psHeader->ulClients;
						if (sPassport.sId.usObjectType == DEVIO_BLOC || sPassport.sMem.psHeaderGlobalIO->sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT)
							sDevioOPCServerData.ulPeriodicity = sPassport.sMem.psHeaderGlobalIO->sHeaderIO.ulPeriodicity;
					}
					else if (sPassport.sId.usObjectType == DEVIO_DATA_ALARM)
					{
						if (sPassport.psEquipment != 0)
						{
							strncpy( sDevioOPCServerData.aucEquipmentAddress, sPassport.psEquipment->aucAddress, sizeof sDevioOPCServerData.aucEquipmentAddress - 1 );
							strncpy( sDevioOPCServerData.aucEquipmentParameters,sPassport.psEquipment->aucParameters, sizeof sDevioOPCServerData.aucEquipmentParameters - 1);	
						}
						else
						{
							strcpy( sDevioOPCServerData.aucEquipmentAddress, "" );
							strcpy( sDevioOPCServerData.aucEquipmentParameters, "" );
						}
						strcpy( sDevioOPCServerData.aucAddress, "" );
						strcpy(sDevioOPCServerData.aucParameters, "");
						if (sPassport.sMem.psAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE && sPassport.sMem.psAlarm->sBoundInferior.shSignCompare != 0)
						{
							sDevioOPCServerData.bAlarmLB = TRUE;
							sDevioOPCServerData.dAlarmLowerBound = sPassport.sMem.psAlarm->sBoundInferior.dValue;
						}
						if (sPassport.sMem.psAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE && sPassport.sMem.psAlarm->sBoundSuperior.shSignCompare != 0)
						{
							sDevioOPCServerData.bAlarmUB = TRUE;
							sDevioOPCServerData.dAlarmUpperBound = sPassport.sMem.psAlarm->sBoundSuperior.dValue;
						}
					}
					else
					{
						strcpy( sDevioOPCServerData.aucEquipmentAddress, "" );
						strcpy( sDevioOPCServerData.aucEquipmentParameters, "" );
						strcpy( sDevioOPCServerData.aucAddress, "" );
						strcpy(sDevioOPCServerData.aucParameters, "");
					}
				
					// créer et récupérer le HANDLE OPC (attention pour les totalisateurs,
					// MAX_HOURS handle => le HANDLE est le dernier donc, du champ INFINITE

					if(phOPCHandle == NULL)
					{
						// le HANDLE est dans le dico
						usErreur = OPCCreateVar(sDevioOPCServerData,
									&(psDevIOOtherId[sPassport.sId.hObjectHandle].hOPCHandle));
					}
					else
					{
						// Donnée système. On efface le type DevIO
						sDevioOPCServerData.iTypeDevIO = DEVIO_SERVER;

						// le HANDLE est purement interne : OPC redonne son handle
						usErreur = OPCCreateVar(sDevioOPCServerData,phOPCHandle);
					}
				}
			}
		}
	}
	else
	{
		// OPC inhibé cf fonction DevIOArgument -NO_OPC
		// OPC inhibé !!
		usErreur = DEVIO_OK;
	}

return(usErreur);	
}

DEVIO_API USHORT DevIOEndRegisterOPC()
{
	OPCINFOVAR sDevioOPCServerData;
	memset(&sDevioOPCServerData, 0, sizeof sDevioOPCServerData);
	return OPCCreateVar(sDevioOPCServerData, 0);
}

DEVIO_API USHORT DevIOUnRegisterServerOPC( PSZ pszName, _PDEVIO_ID psDevioID )
{
USHORT		usError = DEVIO_OK;
OPCINFOVAR	sDevioOPCServerData;
CHAR		achGroupOPC[MAX_PATH + 1];
CHAR		achNameChange[MAX_PATH + 1];

	if( !sDevIOInitialisation.bOPCInhibe )
	{
		DevIOFindGroupServerOPC( pszName, psDevioID->hObjectHandle, psDevioID->usObjectType, achGroupOPC, achNameChange );

		sDevioOPCServerData.ulHandle = psDevioID->hObjectHandle ;

		memset( sDevioOPCServerData.aucChemin, 0, MAX_PATH + 1 );
		memcpy( sDevioOPCServerData.aucChemin, achGroupOPC, min( strlen( achGroupOPC ), MAX_PATH + 1 ) );

		if (strlen(achNameChange) != 0)
		{
			memset(sDevioOPCServerData.aucNomVar, 0, OPCDEVIO_LEN_OBJECT_NAME + 1);
			memcpy(sDevioOPCServerData.aucNomVar, achNameChange, min(strlen(achNameChange), OPCDEVIO_LEN_OBJECT_NAME + 1));
		}
		else
			strcpy( sDevioOPCServerData.aucNomVar, pszName);

		if( OPCRemoveVar( sDevioOPCServerData ))
		{
			DevIOLogMsg( "DevIOUnRegisterServerOPC", "Error unregister OPC entity: %s:%s (%s)", achGroupOPC, pszName, achNameChange );
			usError = DEVIO_NOT_FOUND;
		}
	}

return( usError );	
}


USHORT DevIoGetDataServerOPC(POPCINFOVAR psDevioOPCServerData, BOOL bNoEvents)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_ID sDevIOId;
_DEVIO_STATUS sDevIOStatus;
_DEVIO_TIME sDevIOTime;
_DEVIO_VALUE sDevIOValue;
_DEVIO_DAY_TIME_VALUE sDayTimeValue;
USHORT usDevIOState;
USHORT usDevIOAcces;
USHORT usObjectType;
DEVIO_OBJECT_NUMBER usObjectNumber;
_PDEVIO_BLOC psBloc;
DEVIO_OBJECT_NUMBER usEquipmentNumber;
_DEVIO_PASSPORT sPassport ;

	if(psDevioOPCServerData->ulHandle < DEVIO_MIN_RESERVED_HANDLE)
	{
		usErreur = DevIoDBLock("DevIoGetDataServerOPC");

		if(!usErreur)
		{
			DevIOLogMsg("DevIoGetDataServerOPC","Handle=%lu",psDevioOPCServerData->ulHandle);

			usObjectNumber = psDevIODico[psDevioOPCServerData->ulHandle].ulObjectNumber ;
			usObjectType = psDevIODico[psDevioOPCServerData->ulHandle].usObjectType ;

			// identité (Handle, type, num...
			usErreur = DevIOGetPassport(DEVIO_NO_NAME,psDevioOPCServerData->ulHandle,&sPassport) ;
			if(usErreur)
			{
				DevIOLogMsg("DevIoGetDataServerOPC" ,"Handle=%lu DevIOGetPassport error= %u",psDevioOPCServerData->ulHandle,usErreur);
				DevioState2OPCState(usErreur,&usErreur);
				DevIoDBUnLock("DevIoGetDataServerOPC");
				return(usErreur);
			}

			DevIOLogMsg("DevIoGetDataServerOPC","%s",sPassport.sId.aucName);

			if(DevIOIsConvertedData(&sPassport) )
			{
				// type de l'objet = DOUBLE
	//			usObjectType = psDevIODico[psDevioOPCServerData->ulHandle].usObjectType | DEVIO_DATA_TYPE_2_DOUBLE ;

				sDevIOValue.d = psDevioOPCServerData->Valeur.d ;
				//Ajout CF 02/05/06 pour les écritures unitaires
				usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

				psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

				if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
									psBloc))		
				{	

					usDevIOAcces = 
						(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
						DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
				}
				else
				{
					usDevIOAcces = DEVIO_ASYNCHRONE  ;
				}
			}
			else
			{
				// traiter les écritures CACHE ; SYNCHRONE et ASYNCHRONE.

				switch(usObjectType)
				{
				case DEVIO_BLOC :
					// mode synchrone équipement : les données sont supposées être en mémoire
					usDevIOAcces = DEVIO_ASYNCHRONE ;
					// pas de valeur
					break;
				case DEVIO_DATA_BOOL :
					DevIOLogMsg("DevIoGetDataServerOPC","%s=%u",sPassport.sId.aucName,psDevioOPCServerData->Valeur.b);

					if(psDevioOPCServerData->Valeur.b == 0)
						sDevIOValue.b = psDevioOPCServerData->Valeur.b ;
					else
						sDevIOValue.b = 1 ;

					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	
						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					DevIOLogMsg("DevIoGetDataServerOPC","%s acces %u",sPassport.sId.aucName,usDevIOAcces);

					break;
				case DEVIO_DATA_BYTE :
					sDevIOValue.by = psDevioOPCServerData->Valeur.by ;
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_UCHAR :
					sDevIOValue.uc = psDevioOPCServerData->Valeur.c ;
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	
						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_CHAR :
					sDevIOValue.c = psDevioOPCServerData->Valeur.c ;
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_USHORT : 
					sDevIOValue.us = psDevioOPCServerData->Valeur.us ;
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_SHORT :       
					sDevIOValue.s = psDevioOPCServerData->Valeur.s ;
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_UINT :
					sDevIOValue.ui = psDevioOPCServerData->Valeur.ui ;
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_INT :
					sDevIOValue.i = psDevioOPCServerData->Valeur.i ;
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_ULONG :
					sDevIOValue.ul = psDevioOPCServerData->Valeur.ul ;
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_LONG :
					sDevIOValue.l = psDevioOPCServerData->Valeur.l ;
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_FLOAT :
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					sDevIOValue.f = psDevioOPCServerData->Valeur.f ;
					break;
				case DEVIO_DATA_DOUBLE :
					sDevIOValue.d = psDevioOPCServerData->Valeur.d ;
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_STRING :
					//Ajout CF 02/05/06 pour les écritures unitaires
					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					DevioTypeOPC2ObjectType(psDevioOPCServerData->Valeur.sBuffer.usObjectType, &sDevIOValue.sBuffer.usObjectType);
					sDevIOValue.sBuffer.usLength = psDevioOPCServerData->Valeur.sBuffer.usLength;
					sDevIOValue.sBuffer.usLengthMax = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sPhysicalValue.sBuffer.usLengthMax;
					sDevIOValue.sBuffer.pvData = psDevioOPCServerData->Valeur.sBuffer.pvData;
					break;
				case DEVIO_DATA_DAY_TIME :
					{
						SYSTEMTIME SystemTime;
						struct tm horoDate;
						time_t t;
						FileTimeToSystemTime(&psDevioOPCServerData->Valeur.fTime,&SystemTime);
						memset(&horoDate,0,sizeof(struct tm));
						horoDate.tm_year = SystemTime.wYear-1900;
						horoDate.tm_mon = SystemTime.wMonth-1;
						horoDate.tm_mday = SystemTime.wDay;
						horoDate.tm_wday = SystemTime.wDayOfWeek;
						horoDate.tm_hour = SystemTime.wHour;
						horoDate.tm_min = SystemTime.wMinute;
						horoDate.tm_sec = SystemTime.wSecond;
						if ((t = mktime(&horoDate)) != (time_t)-1)
						{
							sDevIOValue.sTime.ulTimeT = t;
							sDevIOValue.sTime.usMs = SystemTime.wMilliseconds;

							if (!sDevIOInitialisation.bOPCLocalTime)
								sDevIOValue.sTime.ulTimeT -= _timezone;

							sDayTimeValue.sTime = sDevIOValue.sTime;
							sDayTimeValue.usDay = SystemTime.wDay;
							sDayTimeValue.usMonth = SystemTime.wMonth;
							sDayTimeValue.usYear = SystemTime.wYear;
							sDayTimeValue.usHour = SystemTime.wHour;
							sDayTimeValue.usMinute = SystemTime.wMinute;
							sDayTimeValue.usSecond = SystemTime.wSecond;
							sDayTimeValue.usNumDayInWeek = SystemTime.wDayOfWeek;
							sDayTimeValue.usNumWeekInYear = 0;
						}
						else
							usErreur = DEVIO_NO_OK;
					}

					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{	

						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					break;
				case DEVIO_DATA_ARRAY:

					usEquipmentNumber = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulEquipmentNumber ;

					psBloc = DevioGetBlocHeader_NoLoop(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber);

					if(!DevioGetFlagSingleWrite(&sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usEquipmentNumber],
										psBloc))		
					{
						usDevIOAcces = 
							(sDevIODb[usObjectType].sMem.psData[usObjectNumber].sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT) ?
							DEVIO_ASYNCHRONE : DEVIO_MEMORY ;
					}
					else
					{
						usDevIOAcces = DEVIO_ASYNCHRONE  ;
					}

					DevioTypeOPC2ObjectType(psDevioOPCServerData->Valeur.sBuffer.usObjectType, &sDevIOValue.sBuffer.usObjectType);
					sDevIOValue.sBuffer.usLength = psDevioOPCServerData->Valeur.sBuffer.usLength;
					sDevIOValue.sBuffer.usLengthMax = sDevIODb[usObjectType].sMem.psData[usObjectNumber].sPhysicalValue.sBuffer.usLengthMax;
					sDevIOValue.sBuffer.pvData = psDevioOPCServerData->Valeur.sBuffer.pvData;
					break;



				case DEVIO_DATA_STRUCTURE :
					usErreur = DEVIO_NOT_SUPPORTED ;
					break;
				case DEVIO_DATA_PHYSICAL:
					sDevIOValue.b = psDevioOPCServerData->Valeur.b ;
					usDevIOAcces = DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_LOGICAL:
				case DEVIO_DATA_ALARM:
					sDevIOValue.b = psDevioOPCServerData->Valeur.b ;
					usDevIOAcces = DEVIO_MEMORY ;
					break;
				case DEVIO_DATA_COUNTER:
				case DEVIO_DATA_CHRONOMETER:
					usErreur = DEVIO_NOT_SUPPORTED ;
					break;
				case DEVIO_DATA_HISTORICAL:
					break;
				default:
					usErreur = DEVIO_NOT_SUPPORTED ;
					break;
				}
			}

			if(!usErreur)
			{
				DevIOLogMsg("DevIoGetDataServerOPC","start write %s",sPassport.sId.aucName);

				// L'horodatage est initialisée à l'heure courante
				DevIOGetTime(&sDevIOTime);

				if (usObjectType == DEVIO_DATA_DAY_TIME)
				{
					usErreur = DevIOWriteDayTime2("", psDevioOPCServerData->ulHandle,
											usDevIOAcces, &sDayTimeValue,
											&sDevIOStatus, &usDevIOState, &sDevIOTime,
											&sDevIOId);
				}
				else
				{
					// écriture d'un bloc : il est émis en synchrone équipement : les données
					// sont supposée être mise en mémoire au préalable
					usErreur = DevIOWrite3("",psDevioOPCServerData->ulHandle,
											usDevIOAcces,&sDevIOValue,
											&sDevIOStatus,&usDevIOState,&sDevIOTime,
											&sDevIOId, bNoEvents, NULL);
				}

				DevIOLogMsg("DevIoGetDataServerOPC","stop write %s",sPassport.sId.aucName);

				// convertir le code erreur en erreur OPC
				DevioState2OPCState(usErreur,&usErreur);
			}
		
			DevIoDBUnLock("DevIoGetDataServerOPC");
		}
	}
	else
	{
		switch(psDevioOPCServerData->ulHandle)
		{
		case DEVIO_CMD_LINE_RESERVED_HANDLE:
			{
			// positionnement via OPC DA d'une donnée interne au Serveur (exemple :
			// les commandes / réponses en ligne)
			DevIOOPCCmdRespEnLigne(psDevioOPCServerData);
			}
			break;

		case DEVIO_OPC_AUTOCNX_DISABLED_HANDLE:
			sDevIOInitialisation.bAutoCNXMask = psDevioOPCServerData->Valeur.b;
			break;

		case DEVIO_OPC_CLIENT_WATCHDOG_HANDLE:
			// le client OPC écrit dans le WATCHDOG de surveillance.
			sDevIOInfoServeur.sValue.lClientWatchdog = psDevioOPCServerData->Valeur.l;

			if(sDevIOInfoServeur.sValue.lClientWatchdog == DEVIO_CLIENT_WATCHDOG_VALUE_EXIT)
			{
				// Le client se déconnecte => on raccroche tous les équipements;
				// déconnexion de tous les équipements.
				DevIODisconnectAllEq();
			}
			else if(sDevIOInfoServeur.sValue.lClientWatchdog == DEVIO_CLIENT_WATCHDOG_VALUE_STOPDEVIO)
			{
				DevIOStop2((_DEVIO_OBJECT_HANDLE)0, FALSE, FALSE);
			}
			else if(sDevIOInfoServeur.sValue.lClientWatchdog == DEVIO_CLIENT_WATCHDOG_VALUE_STOPEXITDEVIO)
			{
				DevIOStop2((_DEVIO_OBJECT_HANDLE)0, FALSE, TRUE);
				exit(DEVIO_CLIENT_WATCHDOG_VALUE_STOPEXITDEVIO);
			}

			break;

		default:
			usErreur = DEVIO_NOT_SUPPORTED;
			break;
		}

		// convertir le code erreur en erreur OPC
		DevioState2OPCState(usErreur,&usErreur);
	}

return(usErreur);
}

USHORT DevIoGetPollingServerOPC(POPCINFOVAR psDevioOPCServerData, ULONG periodicity)
{
USHORT usErreur = DEVIO_NO_OK;
_DEVIO_ID sDevIOId;

	if(psDevioOPCServerData->ulHandle < DEVIO_MIN_RESERVED_HANDLE)
	{
		DevIOLogMsg("DevIoGetPollingServerOPC", "Handle=%lu Periodicity=%lu",psDevioOPCServerData->ulHandle, periodicity);

		usErreur = DevIOReadPeriodic(DEVIO_NO_NAME, psDevioOPCServerData->ulHandle,
										periodicity == 0 ? DEVIO_STOP : DEVIO_START,
										periodicity, &sDevIOId);

		DevIOLogMsg("DevIoGetPollingServerOPC","%s",sDevIOId.aucName);
	}

	DevioState2OPCState(usErreur,&usErreur);
return(usErreur);
}

USHORT DevIoGetBoundServerOPC(POPCINFOVAR psDevioOPCServerData, BOOL bLowerBound, DOUBLE dValue)
{
USHORT usErreur = DEVIO_NO_OK;
_DEVIO_ID sDevIOId;

	if(psDevioOPCServerData->ulHandle < DEVIO_MIN_RESERVED_HANDLE)
	{
		DevIOLogMsg("DevIoGetBoundServerOPC", "Handle=%lu LowerBound=% Value=%g",psDevioOPCServerData->ulHandle, bLowerBound, dValue);

		usErreur = DevIOSetConstantBound(DEVIO_NO_NAME, psDevioOPCServerData->ulHandle, bLowerBound, dValue, &sDevIOId);

		DevIOLogMsg("DevIoGetBoundServerOPC","%s",sDevIOId.aucName);
	}

	DevioState2OPCState(usErreur,&usErreur);
return(usErreur);
}

DEVIO_API USHORT DevIOStartDataServerOPC(PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	return OPCWriteBloc(FALSE, pszEquipmentName, pszBlocName);
}

DEVIO_API USHORT DevIOStopDataServerOPC()
{
	return OPCWriteBloc(TRUE, NULL, NULL);
}

DEVIO_API USHORT DevIOSetDataServerOPC(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_Objects usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime, USHORT usTypeRecord, BOOL bHistory)
{
USHORT usErreur = DEVIO_OK;
OPCINFOVAR sDevioOPCServerData;
SYSTEMTIME SystemTime  ;
USHORT usCmp;
UCHAR  aucNomTotalisateur[DEVIO_LEN_OBJECT_LONG_NAME+3]; // 1 + Longueur prefixe totalisateur
													// sur deux caractères (CR, SC, MN, HR..			
struct tm *ptime;


/* POUR TESTER LES EVENEMENTS EN OPCUA ***********************************************************************************

static int Cpt1 = 0;
static int Cpt2 = 0;
OPCEVENT evt[3];
int indexEvt;
int i,j;
_OPCDEVIO_VALUE valeurs[10];
BYTE formats[10];



	if (Cpt1++ == 5)
	{
		for(j=0; j<3;j++)
			memset(&evt[j], 0, sizeof(evt[j]));

		indexEvt = 0;

		Cpt1 = 0;
		Cpt2++;

		strcpy(evt[indexEvt].aucNomVar, "ESSAI_1");
		strcpy(evt[indexEvt].aucChemin, "");
		evt[indexEvt].ulHandle = 10;

		ptime = gmtime( &(sTime.ulTimeT));
		memset(&SystemTime,0,sizeof(SYSTEMTIME));
		SystemTime.wYear = ptime->tm_year + 1900;
		SystemTime.wMonth = ptime->tm_mon + 1;
		SystemTime.wDay = ptime->tm_mday;
		SystemTime.wHour = ptime->tm_hour;
		SystemTime.wMinute = ptime->tm_min;
		SystemTime.wSecond = ptime->tm_sec;
		SystemTime.wMilliseconds = sTime.usMs;
		SystemTimeToFileTime(&SystemTime,&evt[indexEvt].fTime);


		if (Cpt2 % 2 == 0)
			evt[indexEvt].Severity = OPCDEVIO_SEVERITY_LOW;
		else
			evt[indexEvt].Severity = OPCDEVIO_SEVERITY_HIGH;
		evt[indexEvt].pcMessage = malloc(500);
		sprintf(evt[indexEvt].pcMessage, "Avertissement {0} : b = {1} - us = {2} - ul = {3} - f = {4} - d = {5} - str = {6} - array[int] = {7}");


		evt[indexEvt].iNbValeurs = 8;

		formats[0] = OPCDEVIO_DATA_INT;
		valeurs[0].i = Cpt2;

		formats[1] = OPCDEVIO_DATA_BOOL;
		valeurs[1].b = 1;

		formats[2] = OPCDEVIO_DATA_USHORT;
		valeurs[2].us = 25;

		formats[3] = OPCDEVIO_DATA_ULONG;
		valeurs[3].ul = 2014;

		formats[4] = OPCDEVIO_DATA_FLOAT;
		valeurs[4].f = (float)25.2014;

		formats[5] = OPCDEVIO_DATA_DOUBLE;
		valeurs[5].d = 25.2014;

		formats[6] = OPCDEVIO_DATA_STRING;
		valeurs[6].sBuffer.pvData = malloc(12);
		valeurs[6].sBuffer.usLengthMax = 12;
		valeurs[6].sBuffer.usLength = 12;
		valeurs[6].sBuffer.usObjectType = OPCDEVIO_DATA_USHORT;
		((CHAR*)valeurs[6].sBuffer.pvData)[0] = 'H';
		((CHAR*)valeurs[6].sBuffer.pvData)[1] =  0;
		((CHAR*)valeurs[6].sBuffer.pvData)[2] = 'E';
		((CHAR*)valeurs[6].sBuffer.pvData)[3] =  0;
		((CHAR*)valeurs[6].sBuffer.pvData)[4] = 'L';
		((CHAR*)valeurs[6].sBuffer.pvData)[5] =  0;
		((CHAR*)valeurs[6].sBuffer.pvData)[6] = 'L';
		((CHAR*)valeurs[6].sBuffer.pvData)[7] =  0;
		((CHAR*)valeurs[6].sBuffer.pvData)[8] = 'O';
		((CHAR*)valeurs[6].sBuffer.pvData)[9] =  0;
		((CHAR*)valeurs[6].sBuffer.pvData)[10] = 0;
		((CHAR*)valeurs[6].sBuffer.pvData)[11] = 0;

		formats[7] = OPCDEVIO_DATA_ARRAY;
		valeurs[7].sBuffer.pvData = malloc(6);
		valeurs[7].sBuffer.usLengthMax = 6;
		valeurs[7].sBuffer.usLength = 6;
		valeurs[7].sBuffer.usObjectType = OPCDEVIO_DATA_USHORT;
		((USHORT*)valeurs[7].sBuffer.pvData)[0] = 26;
		((USHORT*)valeurs[7].sBuffer.pvData)[1] = 27;
		((USHORT*)valeurs[7].sBuffer.pvData)[2] = 28;

		evt[indexEvt].pbyFormats = formats;
		evt[indexEvt].pValeurs = valeurs;


		OPCSendEvent(evt[indexEvt], 10);


		if((Cpt2 % 3) == 0)
		{
			indexEvt = 1;
			evt[indexEvt] = evt[0];

			strcpy(evt[indexEvt].aucNomVar, "ESSAI_2");
			strcpy(evt[indexEvt].aucChemin, "");
			evt[indexEvt].ulHandle = 11;

			evt[indexEvt].pcMessage = malloc(500);
			sprintf(evt[indexEvt].pcMessage, "ESSAI_2 {0} : b = {1} - us = {2} - ul = {3} - f = {4} - d = {5} - str = {6} - array[int] = {7}");

			OPCSendEvent(evt[indexEvt], 11);
		}

		if((Cpt2 % 10) == 5)
		{
			indexEvt = 2;
			evt[indexEvt] = evt[0];

			strcpy(evt[indexEvt].aucNomVar, "Model_TEX");
			strcpy(evt[indexEvt].aucChemin, "");
			evt[indexEvt].ulHandle = 9;

			evt[indexEvt].pcMessage = malloc(500);
			sprintf(evt[indexEvt].pcMessage, "Model_TEX {0} : b = {1} - us = {2} - ul = {3} - f = {4} - d = {5} - str = {6} - array[int] = {7}");


			OPCSendEvent(evt[indexEvt], 9);
		}



		for(j=0; j<3; j++)
		{
			if(evt[j].pcMessage)
				free(evt[j].pcMessage);
		}

		for(j=0; j<3; j++)
		{
			for (i = 0; i<evt[j].iNbValeurs; i++)
			{
				if ((evt[j].pbyFormats[i] == OPCDEVIO_DATA_STRING ||
					evt[j].pbyFormats[i] == OPCDEVIO_DATA_ARRAY) &&
					evt[j].pValeurs[i].sBuffer.pvData)
				{
					free(evt[j].pValeurs[i].sBuffer.pvData);
					evt[j].pValeurs[i].sBuffer.pvData = 0;
				}
			}
		}
	}
/*************************************************************************************************/



	memset(&sDevioOPCServerData,0,sizeof(OPCINFOVAR));

	if(!sDevIOInitialisation.bOPCInhibe)
	{
		// OPC non inhibé cf fonction devIOArgument -NO_OPC

		// pas besoin en écriture
		sDevioOPCServerData.iType = 0  ;
		sDevioOPCServerData.iAcces = 0;
			
		// format des données pour OPC
//JR    initialisation du champs à 0 pour caster USHORT->INT;
		sDevioOPCServerData.iFormat = 0;

		if(!DevIOIsConvertedData(psPassport) )		
		{
			usErreur = DevioTypeObject2OPCType(usDevioObjectType,
											(PUSHORT)(&sDevioOPCServerData.iFormat),
											sValue,
											&sDevioOPCServerData.Valeur);
		}
		else
		{
			usErreur = DevioTypeObject2OPCType(DEVIO_DATA_DOUBLE,
											(PUSHORT)(&sDevioOPCServerData.iFormat),
											sValue,
											&sDevioOPCServerData.Valeur);
		}

		if((sDevioOPCServerData.iFormat == OPCDEVIO_DATA_ARRAY) ||
			(sDevioOPCServerData.iFormat == OPCDEVIO_DATA_STRING) )
		{
			// sous type des élément du tableau
			usErreur = DevioTypeObject2OPCType(sValue.sBuffer.usObjectType ,
									&(sDevioOPCServerData.Valeur.sBuffer.usObjectType),
										sValue,NULL);
		}

		if(!usErreur)
		{
			// nom de la variable
			strncpy(sDevioOPCServerData.aucNomVar, pszName, MAX_PATH);

			// état par défaut
			switch(usDevioObjectType)
			{
				case DEVIO_EQUIPMENT :
				case DEVIO_EQUIPMENT_INTERFACE :
				case DEVIO_CHANNEL:
				case DEVIO_CHANNEL_INTERFACE :
					DevioState2OPCState(DEVIO_OK,&sDevioOPCServerData.usEtat) ;
					break;
				default:
					DevioState2OPCState(usObjectState,&sDevioOPCServerData.usEtat) ;
					break;
			}
			if(sTime.ulTimeT != 0)
			{
				time_t ullTime = sTime.ulTimeT;

				if(sDevIOInitialisation.bOPCLocalTime)
					ptime = localtime( &(ullTime));
				else
					ptime = gmtime( &(ullTime));
				if(ptime)
				{
					memset(&SystemTime,0,sizeof(SYSTEMTIME));
					SystemTime.wYear = ptime->tm_year + 1900;
					SystemTime.wMonth = ptime->tm_mon + 1;
					SystemTime.wDay = ptime->tm_mday;
					SystemTime.wHour = ptime->tm_hour;
					SystemTime.wMinute = ptime->tm_min;
					SystemTime.wSecond = ptime->tm_sec;
					SystemTime.wMilliseconds = sTime.usMs;
					SystemTimeToFileTime(&SystemTime,&sDevioOPCServerData.fTime);
				}
			}
			else
			{ //heure non renseigner au niveau du protocole
				if(sDevIOInitialisation.bOPCLocalTime)
					GetLocalTime( &SystemTime);
				else
					GetSystemTime( &SystemTime);

				SystemTimeToFileTime(&SystemTime, &sDevioOPCServerData.fTime);
			}
			// init du FileTime
			//GetSystemTime( &SystemTime);
			//SystemTimeToFileTime(&SystemTime, &sDevioOPCServerData.fTime);

			sDevioOPCServerData.bHisto = FALSE;
			sDevioOPCServerData.bAlarmLB = FALSE;
			sDevioOPCServerData.bAlarmUB = FALSE;
			sDevioOPCServerData.ulPeriodicity = DEVIO_UNSIGNIFIANT;
			sDevioOPCServerData.dAlarmLowerBound = 0.0;
			sDevioOPCServerData.dAlarmUpperBound = 0.0;

			sDevioOPCServerData.usTypeRecord = usTypeRecord;
			sDevioOPCServerData.usFamily = psPassport->sId.hObjectHandle < DEVIO_MIN_RESERVED_HANDLE ? psPassport->sMem.psHeader->usEvenFamilly : 254;
			sDevioOPCServerData.bHistoValue = bHistory;

			if (psPassport->sId.usObjectType == DEVIO_EQUIPMENT)
			{
				strncpy( sDevioOPCServerData.aucEquipmentAddress, psPassport->psEquipment->aucAddress, sizeof sDevioOPCServerData.aucEquipmentAddress - 1 );
				strncpy( sDevioOPCServerData.aucEquipmentParameters, psPassport->psEquipment->aucParameters, sizeof sDevioOPCServerData.aucEquipmentParameters - 1 );	
			}
			else if (psPassport->sId.usObjectType >= DEVIO_BLOC && psPassport->sId.usObjectType <= DEVIO_DATA_FILE)
			{
				strncpy( sDevioOPCServerData.aucEquipmentParameters, psPassport->psEquipment->aucParameters, sizeof sDevioOPCServerData.aucEquipmentParameters - 1 );	
				strncpy( sDevioOPCServerData.aucAddress, psPassport->sMem.psHeaderGlobalIO->sHeaderIO.aucAddress, sizeof sDevioOPCServerData.aucAddress - 1 );
				strncpy(sDevioOPCServerData.aucParameters, psPassport->sMem.psHeaderGlobalIO->sHeaderIO.aucParameters, sizeof sDevioOPCServerData.aucParameters - 1);

				sDevioOPCServerData.bHisto = (psPassport->sMem.psHeader->ulClients & DEVIO_HAS_HISTORICAL) ? TRUE : FALSE;
				sDevioOPCServerData.ulClients = psPassport->sMem.psHeader->ulClients;
				if (psPassport->sId.usObjectType == DEVIO_BLOC || psPassport->sMem.psHeaderGlobalIO->sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT)
					sDevioOPCServerData.ulPeriodicity = psPassport->sMem.psHeaderGlobalIO->sHeaderIO.ulPeriodicity;
			}
			else if (psPassport->sId.usObjectType == DEVIO_DATA_ALARM)
			{
				strcpy( sDevioOPCServerData.aucAddress, "" );
				strcpy(sDevioOPCServerData.aucParameters, "");
				if (psPassport->sMem.psAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE && psPassport->sMem.psAlarm->sBoundInferior.shSignCompare != 0)
				{
					sDevioOPCServerData.bAlarmLB = TRUE;
					sDevioOPCServerData.dAlarmLowerBound = psPassport->sMem.psAlarm->sBoundInferior.dValue;
				}
				if (psPassport->sMem.psAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE && psPassport->sMem.psAlarm->sBoundSuperior.shSignCompare != 0)
				{
					sDevioOPCServerData.bAlarmUB = TRUE;
					sDevioOPCServerData.dAlarmUpperBound = psPassport->sMem.psAlarm->sBoundSuperior.dValue;
				}
			}
			else
			{
				strcpy(sDevioOPCServerData.aucAddress, "");
				strcpy(sDevioOPCServerData.aucParameters, "");
			}
				

			if((usDevioObjectType != DEVIO_DATA_CHRONOMETER) && 
				(usDevioObjectType != DEVIO_DATA_COUNTER))
			{
				// On renseigne le Handle de la variable
				sDevioOPCServerData.ulHandle = psPassport->sId.hObjectHandle;
				
				if(psPassport->sId.hObjectHandle < DEVIO_MIN_RESERVED_HANDLE)
				{
					// donnée de configuration DevIO Studio
					usErreur = OPCWriteVar(sDevioOPCServerData,
							psDevIOOtherId[psPassport->sId.hObjectHandle].hOPCHandle);
				}
				else
				{
					// donnée interne au serveur : le HANDLE n'est pas dans le dico
					//JR 
					//ED le 22032007 : !!! il peut y avoir d'autres infos internes...
					// le HANDLE est donc suivant la donnée considérée
					switch(psPassport->sId.hObjectHandle)
					{
					case DEVIO_CMD_LINE_RESERVED_HANDLE :
						psPassport->sId.hObjectHandle = sDevIOCmdLineOPC.hCommandHandleOPC;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOCmdLineOPC.hCommandHandleOPC);
						break;
					case DEVIO_RESP_LINE_RESERVED_HANDLE :
						psPassport->sId.hObjectHandle = sDevIOCmdLineOPC.hResponseHandleOPC;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOCmdLineOPC.hResponseHandleOPC);
						break;
					case DEVIO_OPC_CLIENT_WATCHDOG_HANDLE :
						psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCClientWatchdog;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOInfoServeur.sHandle.hOPCClientWatchdog);
						break;
					case DEVIO_OPC_SERVER_WATCHDOG_HANDLE :
						psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCServerWatchdog;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOInfoServeur.sHandle.hOPCServerWatchdog);
						break;
					case  DEVIO_OPC_ERROR_HANDLE:
						psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCError;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOInfoServeur.sHandle.hOPCError);
						break;
					case  DEVIO_OPC_MSG_SYSTEM_HANDLE:	
						psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCMsgSystem;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOInfoServeur.sHandle.hOPCMsgSystem);
						break;
					case  DEVIO_OPC_UNKNOWN_CNX_HANDLE:
						psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCMsgUnKnownCnx;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOInfoServeur.sHandle.hOPCMsgUnKnownCnx);
						break;
					case  DEVIO_OPC_VERSION_DB:
						psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCVersionDB;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOInfoServeur.sHandle.hOPCVersionDB);
						break;
					case  DEVIO_OPC_PATH_BASE:
						psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCPathBase;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOInfoServeur.sHandle.hOPCPathBase);
						break;
					case DEVIO_OPC_HISTO_PENDING_HANDLE :
						psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCHistoPending;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOInfoServeur.sHandle.hOPCHistoPending);
						break;
					case DEVIO_OPC_DATA_UPDATED_HANDLE :
						psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCDataUpdated;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOInfoServeur.sHandle.hOPCDataUpdated);
						break;
					case DEVIO_OPC_AUTOCNX_DISABLED_HANDLE:
						psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCAutocnxDisabled;
						usErreur = OPCWriteVar(sDevioOPCServerData,	sDevIOInfoServeur.sHandle.hOPCAutocnxDisabled);
						break;
					default:
						if (psPassport->sId.hObjectHandle >= DEVIO_OPC_VOLUME_SERVER && psPassport->sId.hObjectHandle <= DEVIO_OPC_VOLUME_TOTAL)
						{
							psPassport->sId.hObjectHandle = sDevIOInfoServeur.sHandle.hOPCVolumes[psPassport->sId.hObjectHandle - DEVIO_OPC_VOLUME_SERVER];
							usErreur = OPCWriteVar(sDevioOPCServerData,	psPassport->sId.hObjectHandle);
						}
						else
							usErreur = DEVIO_BAD_CONFIG;
					}
				}
			}
			else
			{
				// pour chaque valeur du totalisateur
				for(usCmp = 0 ; usCmp < DEVIO_MAX_HOURS ; usCmp++)
				{
					sprintf(aucNomTotalisateur,"%s_%s",pszName,DevIOHour2Text(usCmp) );
					sDevioOPCServerData.Valeur.d = 
//										adTotalisateur[usCmp];
										((PDOUBLE)(sValue.sBuffer.pvData))[usCmp];		

					// les totalisateurs sont explosés en MAX_HOURS variables => ? Handle
					// sachant que celui mémorisé est celui du INFINITE.
					usErreur = OPCWriteVar(sDevioOPCServerData,
							psDevIOOtherId[psPassport->sId.hObjectHandle].hOPCHandle
							- DEVIO_MAX_HOURS +1+(ULONG)usCmp ); // les handle se suivent..
							
				}
				
			}

		}
	}
	else
	{
		// OPC inhibé cf fonction DevIOArgument -NO_OPC
		// OPC inhibé !!
		usErreur = DEVIO_OK;
	}

return(usErreur);	
}

DEVIO_API USHORT DevIOSetVolumesServerOPC(enum e_DEVIO_Objects usDevioObjectType)
{
USHORT	usErreur;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];
_DEVIO_PASSPORT sPassport;

	DevIOGetTime(&sTime);

	sValue.ul = sDevIOInfoServeur.aulVolumes[DEVIO_MAX_OBJECTS];
	DevIOFindGroupServerOPC(DEVIO_VOLUMES_PFX DEVIO_VOLUMES_TOTAL, DEVIO_NO_HANDLE, DEVIO_DATA_ULONG, aucGroupOPC, aucNameChange);

	sPassport.sId.usObjectType = DEVIO_SERVER;
	sPassport.sId.hObjectHandle = DEVIO_OPC_VOLUME_TOTAL;

	usErreur = DevIOSetDataServerOPC(DEVIO_VOLUMES_TOTAL,
							&sPassport,// il ne sera pas utilisé !!
							DEVIO_DATA_ULONG,
							sValue ,
							DEVIO_OK,
							sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);

	if (usErreur == DEVIO_OK)
	{
		CHAR achVolumeName[MAX_PATH];
		size_t i;

		sprintf( achVolumeName, DEVIO_VOLUMES_PFX "_%s", DevIOObjectType2Text(usDevioObjectType) );
		for (i = 0; i < (int)strlen(achVolumeName); ++i)
		{
			achVolumeName[i] = toupper(achVolumeName[i]);
			if (achVolumeName[i] == ' ')
				achVolumeName[i] = '_';
		}

		sValue.ul = sDevIOInfoServeur.aulVolumes[usDevioObjectType];
		DevIOFindGroupServerOPC(DEVIO_VOLUMES_PFX DEVIO_VOLUMES_TOTAL, DEVIO_NO_HANDLE, DEVIO_DATA_ULONG, aucGroupOPC, aucNameChange);

		sPassport.sId.usObjectType = DEVIO_SERVER;
		sPassport.sId.hObjectHandle = DEVIO_OPC_VOLUME_SERVER + usDevioObjectType;

		usErreur = DevIOSetDataServerOPC(aucNameChange,
								&sPassport,// il ne sera pas utilisé !!
								DEVIO_DATA_ULONG,
								sValue ,
								DEVIO_OK,
								sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
	}

	return usErreur;
}


DEVIO_API USHORT DevIOSendEventServerOPC(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_Objects usDevioObjectType,
									_DEVIO_TIME  sTime,
									USHORT usSeverity,
									USHORT usNbData,
									PDEVIO_SRV_EVENT_DATA psData)
{
OPCEVENT event;
SYSTEMTIME systemTime;
struct tm *ptime;
USHORT i, usFirst = 1, usErreur;
time_t ulTime = 0;

	if(sDevIOInitialisation.bOPCInhibe)
		return DEVIO_OK;

	strcpy(event.aucNomVar, pszName);
	strcpy(event.aucChemin, "");
	event.ulHandle = psPassport->sId.hObjectHandle;

	ulTime = sTime.ulTimeT;
	ptime = gmtime( &ulTime );
	memset(&systemTime, 0, sizeof(SYSTEMTIME));
	systemTime.wYear = ptime->tm_year + 1900;
	systemTime.wMonth = ptime->tm_mon + 1;
	systemTime.wDay = ptime->tm_mday;
	systemTime.wHour = ptime->tm_hour;
	systemTime.wMinute = ptime->tm_min;
	systemTime.wSecond = ptime->tm_sec;
	systemTime.wMilliseconds = sTime.usMs;
	SystemTimeToFileTime(&systemTime, &event.fTime);

	event.severity = usSeverity;

	if (usNbData == 0)
	{
		event.pcMessage = MemAlloc( strlen("No text") + 1 );
		strcpy(event.pcMessage, "No text");
		usNbData += 1;
	}
	else if (psData[0].usType == DEVIO_DATA_STRING)
	{
		size_t sz = wcstombs(0, psData[0].sValue.sBuffer.pvData, 0);
		event.pcMessage = MemAlloc( sz + 1 );
		wcstombs(event.pcMessage, psData[0].sValue.sBuffer.pvData, sz + 1);
	}
	else if ( psData[0].usType == DEVIO_DATA_ARRAY && psData[0].sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR )
	{
		event.pcMessage = MemAlloc(psData[0].sValue.sBuffer.usLength + 1);
		sprintf( event.pcMessage, "%*.*s", psData[0].sValue.sBuffer.usLength, psData[0].sValue.sBuffer.usLength, (char*)psData[0].sValue.sBuffer.pvData );
	}
	else
	{
		event.pcMessage = MemAlloc( strlen("No text") + 1 );
		strcpy(event.pcMessage, "No text");
		usNbData += 1;
		usFirst = 0;
	}

	event.iNbValeurs = usNbData - 1;
	event.pbyFormats = MemAlloc( (usNbData - 1) * sizeof(BYTE));
    event.pValeurs = MemAlloc( (usNbData - 1) * sizeof(_OPCDEVIO_VALUE));

	for (i = usFirst; i < usNbData; ++i)
	{
		USHORT usFormat;
		DevioTypeObject2OPCType(psData[i].usType,
								&usFormat,
								psData[i].sValue,
								&event.pValeurs[i - usFirst]);
		event.pbyFormats[i - usFirst] = (BYTE)usFormat;
	}

	usErreur = OPCSendEvent(event, psDevIOOtherId[psPassport->sId.hObjectHandle].hOPCHandle);

	MemFree( event.pcMessage );
	MemFree( event.pbyFormats );
	MemFree( event.pValeurs );

	return usErreur;
}

DEVIO_API USHORT DevIORegisterServerDDE(PSZ pszName,
											enum e_DEVIO_Objects usDevioObjectType,
											enum e_DEVIO_IOType usDevioIOType,
											_DEVIO_VALUE sDefaultValue,
											_DEVIO_STATE usObjectState,
											_DEVIO_TIME  sTime)
{
USHORT usErreur = DEVIO_OK;
DDEINFOVAR sDevioDDEServerData;
SYSTEMTIME SystemTime  ;
_DEVIO_PASSPORT sPassport;
CHAR pszNameTotalisateur[DEVIO_LEN_OBJECT_LONG_NAME+1];
BOOL bConvert = FALSE ;

	if(!sDevIOInitialisation.bDDEInhibe)
	{
		// DDE non inhibé cf fonction devIOArgument -NO_DDE

		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		if((usDevioObjectType != DEVIO_DATA_CHRONOMETER) && 
					(usDevioObjectType != DEVIO_DATA_COUNTER))
		{
			usErreur = DevIOGetPassport(pszName,DEVIO_NO_HANDLE,&sPassport) ;

			bConvert = DevIOIsConvertedData(&sPassport);
		}
		else
		{
			strcpy(pszNameTotalisateur,pszName);
			// mettre le /0 avant le prefixe de tranche horaiare _XX
			pszNameTotalisateur[strlen(pszName)-DEVIO_MAX_HOUR2TEXTE] = 0 ;
			usErreur = DevIOGetPassport(pszNameTotalisateur,DEVIO_NO_HANDLE,&sPassport) ;
		}

		if(usErreur != DEVIO_NOT_FOUND)
		{
			sDevioDDEServerData.iFormat = 0 ;
			// format des données pour DDE


			if(!bConvert)		
			{
				usErreur = DevioTypeObject2DDEType(usDevioObjectType,
												(PUSHORT)(&sDevioDDEServerData.iFormat),
												sDefaultValue,
												&sDevioDDEServerData.Valeur);
			}
			else
			{
				// les E/S convertie sont en format DOUBLE...
				usErreur = DevioTypeObject2DDEType(DEVIO_DATA_DOUBLE,
												(PUSHORT)(&sDevioDDEServerData.iFormat),
												sDefaultValue,
												&sDevioDDEServerData.Valeur);
			}


			if(!usErreur)
			{
				sDevioDDEServerData.iType = DDEDEVIO_INPUT_OUTPUT;
			
				// Acces Synchrone
				sDevioDDEServerData.iAcces = DDEDEVIO_SYNCHRONE;
				
				if((sPassport.sId.usObjectType == DEVIO_DATA_ARRAY) ||
						(sPassport.sId.usObjectType == DEVIO_DATA_STRING) )
				{
					// sous type des élément du tableau
					usErreur = DEVIO_NOT_SUPPORTED ;
/*
					usErreur = DevioTypeObject2DDEType(sDefaultValue.sBuffer.usObjectType ,
											&(sDevioDDEServerData.Valeur.sBuffer.usObjectType),
												sDefaultValue,NULL);
*/
				}

				if(!usErreur)
				{
					// nom de la variable
					strcpy(sDevioDDEServerData.aucNomVar,pszName);
					// état par défaut
					DevioState2DDEState(usObjectState,&sDevioDDEServerData.usEtat) ;

					// init du FileTime
					GetSystemTime( &SystemTime);
					SystemTimeToFileTime(&SystemTime, &sDevioDDEServerData.fTime);

					// créer et récupérer le HANDLE DDE (attention pour les totalisateurs,
					// MAX_HOURS handle => le HANDLE est le dernier donc, du champ INFINITE
					usErreur = DDECreateVar(sDevioDDEServerData,
									&(psDevIOOtherId[sPassport.sId.hObjectHandle].hDDEHandle));
				}
			}
		}
	}
	else
	{
		// DDE inhibé cf fonction DevIOArgument -NO_DDE
		// DDE inhibé !!
		usErreur = DEVIO_OK;
	}

return(usErreur);
}

DEVIO_API USHORT DevIOSetDataServerDDE(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_IOType usDevioObjectType,
									_DEVIO_VALUE sValue,
//									DOUBLE adTotalisateur[],
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime)
{
USHORT usErreur = DEVIO_OK;
DDEINFOVAR sDevioDDEServerData;
SYSTEMTIME SystemTime  ;
USHORT usCmp;
UCHAR  aucNomTotalisateur[DEVIO_LEN_OBJECT_LONG_NAME+3]; // 1 + Longueur prefixe totalisateur
													// sur deux caractères (CR, SC, MN, HR..			
	if(!sDevIOInitialisation.bDDEInhibe)
	{
		// DDE non inhibé cf fonction devIOArgument -NO_DDE
		// pas besoin en écriture
		sDevioDDEServerData.iType = 0  ;
		sDevioDDEServerData.iAcces = 0;
			
		// format des données pour DDE
		if(!DevIOIsConvertedData(psPassport) )
		{
			usErreur = DevioTypeObject2DDEType(usDevioObjectType,
											(PUSHORT)(&sDevioDDEServerData.iFormat),
											sValue,
											&sDevioDDEServerData.Valeur);
		}
		else
		{
			// les E/S convertie sont en format DOUBLE...
			usErreur = DevioTypeObject2DDEType(DEVIO_DATA_DOUBLE,
											(PUSHORT)(&sDevioDDEServerData.iFormat),
											sValue,
											&sDevioDDEServerData.Valeur);
		}
		
		if((psPassport->sId.usObjectType == DEVIO_DATA_ARRAY) ||
			(psPassport->sId.usObjectType == DEVIO_DATA_STRING) )
		{
			// sous type des élément du tableau
			usErreur = DEVIO_NOT_SUPPORTED ;
	/*
			usErreur = DevioTypeObject2DDEType(sValue.sBuffer.usObjectType ,
									&(sDevioDDEServerData.Valeur.sBuffer.usObjectType),
										sValue,NULL);
	*/
		}

		if(!usErreur)
		{
			// nom de la variable
			strcpy(sDevioDDEServerData.aucNomVar,pszName);
			// handle de la donneé, pour le serevur
			sDevioDDEServerData.ulHandle = psPassport->sId.hObjectHandle ;

			// état par défaut
			DevioState2DDEState(usObjectState,&sDevioDDEServerData.usEtat) ;

			// init du FileTime
			GetSystemTime( &SystemTime);
			SystemTimeToFileTime(&SystemTime, &sDevioDDEServerData.fTime);

			if((usDevioObjectType != DEVIO_DATA_CHRONOMETER) && 
				(usDevioObjectType != DEVIO_DATA_COUNTER))
			{
				// un handle pour cette variable
				usErreur = DDEWriteVar(sDevioDDEServerData,
							psDevIOOtherId[psPassport->sId.hObjectHandle].hDDEHandle,
							DevIOIdThreadDDE);
			}
			else
			{
				// pour chaque valeur du totalisateur
				for(usCmp = 0 ; usCmp < DEVIO_MAX_HOURS ; usCmp++)
				{
					sprintf(aucNomTotalisateur,"%s_%s",pszName,DevIOHour2Text(usCmp) );
					sDevioDDEServerData.Valeur.d = 
//										adTotalisateur[usCmp];
										((PDOUBLE)(sValue.sBuffer.pvData))[usCmp];		

					// les totalisateurs sont explosés en MAX_HOURS variables => ? Handle
					// sachant que celui mémorisé est celui du INFINITE.
					usErreur = DDEWriteVar(sDevioDDEServerData,
							psDevIOOtherId[psPassport->sId.hObjectHandle].hDDEHandle
												- DEVIO_MAX_HOURS +1+(ULONG)usCmp , // les handle se suivent..
							DevIOIdThreadDDE);
				}
				
			}
		}

	}
	else
	{
		// DDE inhibé cf fonction DevIOArgument -NO_DDE
		// DDE inhibé !!
		usErreur = DEVIO_OK;
	}


return(usErreur);	
}
