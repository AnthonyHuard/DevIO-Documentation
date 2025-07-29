/***E0***********************************************************************
*																			*
*	TECHNILOG																*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: XXXX									*
*	Nom du fichier					: X.c									*
*	Numero de version				: 0.00									*
*	Date de derniere modification	: XX/XX/20XX							*
*																			*
****E2***********************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/XX/20XX   |   0.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/

#define _OPCClient_IHM_


/****************************************************************************
	Liste des includes
****************************************************************************/

#include <windows.h>
#include <windef.h>

// includes C
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <search.h>

// include DevI/O
#include "devio.h"

#include "DevIOCreateThread.h"

// includes général à l'application
#include "DevIOOPCClient.h"

// includes propres à l'application
#include "DevIOIEOPCClient_IHM.h"


USHORT usDevioBloc = DEVIO_BLOC;
USHORT usDevioMaxIOType = DEVIO_MAX_IOTYPE;
USHORT usOPCDevioDataNull = OPCDEVIO_DATA_NULL;



VOID pfCBRead(OPCINFOVAR sInfoVar)
{
}

/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
USHORT OPCClientInitIHM ()
{
USHORT	usReturn;

	usReturn = OPCClientInit (pfCBRead);

	return (usReturn);
}

// Appel VB
USHORT __stdcall OPCClientInitIHMVB ()
{
	__try
	{
		return (OPCClientInitIHM ());
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
OPCClient_IHM USHORT OPCClientInitIHMC ()
{
	return (OPCClientInitIHM ());
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
USHORT OPCClientBrowseServerIHM ( OPCSERVER sOpcServer, PUSHORT pusNbrOPCSERVER, SAFEARRAY **ppsaServer )
{
	return( OPCClientBrowseServer( sOpcServer, pusNbrOPCSERVER, ppsaServer ));
}

short __stdcall OPCClientBrowseServerIHMVB( PS_SERVER_OPC psServerOPC, short *pshNumber, SAFEARRAY **ppsaServer )
{
short shError;
USHORT usReturn;
OPCSERVER OpcServer;
USHORT usNbrServerOPC = 0;

	__try
	{
		memset( &OpcServer, 0, sizeof( OPCSERVER ));

		// changement de structure
		OpcServer.ulServerVersion = psServerOPC->ulServerVersion;
		OpcServer.ulTimeRefresh = psServerOPC->ulTimeRefresh;
		strncpy( OpcServer.acRemoteAdr, (PCHAR)psServerOPC->acRemoteAdr, MAX_PATH );
		strncpy( OpcServer.acNameServer2Connect, (PCHAR)psServerOPC->acNameServer2Connect, MAX_PATH );
		strncpy( OpcServer.acNameGroup, (PCHAR)psServerOPC->acNameGroup, MAX_PATH );

		usReturn = OPCClientBrowseServerIHM( OpcServer, &usNbrServerOPC, ppsaServer );
		shError = (short)usReturn;

		if( usReturn == OPC_OK )
			*pshNumber = (short)usNbrServerOPC;
		else
			*pshNumber = 0;

		return( shError );
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;

}

/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
BOOL OPCClientServerIsConnectIHM (PSZ pszServerName)
{
BOOL bReturn;

	bReturn = OPCClientServerIsConnect (pszServerName);

	return (bReturn);
}

// Appel VB
BOOL __stdcall OPCClientServerIsConnectIHMVB (PSZ pszServerName)
{
	__try
	{
		return(OPCClientServerIsConnectIHM (pszServerName));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
OPCClient_IHM BOOL OPCClientServerIsConnectIHMC (PSZ pszServerName)
{
	return (OPCClientServerIsConnectIHM (pszServerName));
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
USHORT OPCClientConnectIHM (OPCSERVER sOpcServer)
{
USHORT	usReturn;

	usReturn = OPCClientConnect (sOpcServer);

	return (usReturn);
}

// Appel VB
USHORT __stdcall OPCClientConnectIHMVB (PS_SERVER_OPC psServerOPC)
{
OPCSERVER sOpcServer;

	__try
	{
		memset (&sOpcServer, 0, sizeof (OPCSERVER));

		// changement de structure
		sOpcServer.ulServerVersion = psServerOPC->ulServerVersion;
		sOpcServer.ulTimeRefresh = psServerOPC->ulTimeRefresh;

		strncpy( sOpcServer.acRemoteAdr, (PCHAR)psServerOPC->acRemoteAdr, MAX_PATH );
		strncpy( sOpcServer.acNameServer2Connect, (PCHAR)psServerOPC->acNameServer2Connect, MAX_PATH );
		strncpy( sOpcServer.acNameGroup, (PCHAR)psServerOPC->acNameGroup, MAX_PATH );

		return (OPCClientConnectIHM (sOpcServer));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
OPCClient_IHM USHORT OPCClientConnectIHMC (OPCSERVER sOpcServer)
{
	return (OPCClientConnectIHM (sOpcServer));
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
VOID OPCClientDisconnectIHM ()
{
	OPCClientDisconnect ();
}

// Appel VB
BOOL __stdcall OPCClientDisconnectIHMVB ()
{
	__try
	{
		OPCClientDisconnectIHM ();

		return (FALSE);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
OPCClient_IHM BOOL OPCClientDisconnectIHMC ()
{
	OPCClientDisconnectIHM ();

	return (FALSE);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
USHORT OPCClientGetDevIOType (USHORT usFormat)
{
USHORT usDevIOType = DEVIO_MAX_OBJECTS;

	switch(usFormat)
	{
	case OPCDEVIO_DATA_BOOL:
		usDevIOType = DEVIO_DATA_BOOL;
		break;
	case OPCDEVIO_DATA_BYTE:
		usDevIOType = DEVIO_DATA_BYTE;
		break;
	case OPCDEVIO_DATA_CHAR:
		usDevIOType = DEVIO_DATA_CHAR;
		break;
	case OPCDEVIO_DATA_USHORT:
		usDevIOType = DEVIO_DATA_USHORT;
		break;
	case OPCDEVIO_DATA_SHORT:
		usDevIOType = DEVIO_DATA_SHORT;
		break;
	case OPCDEVIO_DATA_INT:
		usDevIOType = DEVIO_DATA_INT;
		break;
	case OPCDEVIO_DATA_UINT:
		usDevIOType = DEVIO_DATA_UINT;
		break;
	case OPCDEVIO_DATA_ULONG:
		usDevIOType = DEVIO_DATA_ULONG;
		break;
	case OPCDEVIO_DATA_LONG:
		usDevIOType = DEVIO_DATA_LONG;
		break;
	case OPCDEVIO_DATA_FLOAT:
		usDevIOType = DEVIO_DATA_FLOAT;
		break;
	case OPCDEVIO_DATA_DOUBLE:
		usDevIOType = DEVIO_DATA_DOUBLE;
		break;
	case OPCDEVIO_DATA_STRING:
		usDevIOType = DEVIO_DATA_STRING;
		break;
	case OPCDEVIO_DATA_DAY_TIME:
		usDevIOType = DEVIO_DATA_DAY_TIME;
		break;
	case OPCDEVIO_DATA_ARRAY:
		usDevIOType = DEVIO_DATA_ARRAY;
		break;
	default:
		usDevIOType = DEVIO_MAX_OBJECTS;
		break;
	}

return usDevIOType;
}


USHORT OPCClientBrowseItemIHM (PCHAR pacNameOpcGroups[], PCHAR pacNameOpcItems[], PUSHORT pusMaxGroups, PUSHORT pusMaxItems)
{
USHORT usReturn;

	usReturn = OPCClientBrowseItem (pacNameOpcGroups, pacNameOpcItems, pusMaxGroups, pusMaxGroups);

	return (usReturn);
}

// Appel VB
USHORT __stdcall OPCClientBrowseItemIHMVB (PS_BROWSE psBrowseGroups, PS_BROWSE psBrowseItems, PS_ITEM_TYPE psItemType)
{
USHORT		usReturn;
USHORT		usRead;
USHORT		usIndex;
PCHAR		pacNameOpcGroups[MAX_NAME] = {NULL};
PCHAR		pacNameOpcItems[MAX_NAME] = {NULL};

OPCITEM		sOPCVar;
OPCINFOVAR	sOPCInfoVar;
USHORT		usMaxGroups = MAX_NAME;
USHORT		usMaxItems = MAX_NAME;
	
	__try
	{
		memset (psBrowseGroups, 0, sizeof(S_BROWSE));
		memset (psBrowseItems, 0, sizeof(S_BROWSE));
		memset (psItemType, 0, sizeof(S_ITEM_TYPE));

		
		usReturn = OPCClientBrowseItemIHM (pacNameOpcGroups, pacNameOpcItems, &usMaxGroups, &usMaxItems);


		if (usReturn == OPC_OK)
		{
			// recup des nom pour VB
			usIndex = 0;
			while (pacNameOpcGroups[usIndex] != NULL )
			{
				psBrowseGroups->pszName[usIndex] = pacNameOpcGroups[usIndex];
				usIndex++;
			}
			psBrowseGroups->usNumber = usIndex;

			// si recup du nombre maxi autorise, c'est qu'il y en a plus 
			if (usIndex == MAX_NAME)
			{
				// reporte le nombre reel
				psBrowseGroups->usNumber = usMaxGroups;
			}

			usIndex = 0;
			while (pacNameOpcItems[usIndex] != NULL )
			{
				psBrowseItems->pszName[usIndex] = pacNameOpcItems[usIndex];


				//recup du type
				strncpy( sOPCVar.acNameItem2ReadWrite, pacNameOpcItems[usIndex], MAX_PATH );
				memset (&sOPCInfoVar, 0, sizeof (OPCINFOVAR));

				usRead = OPCClientGetIdentity (sOPCVar, &sOPCInfoVar);
				if (usRead == OPC_OK)
				{
					//psItemType->usType[usIndex] = OPCClientGetDevIOType (sOPCInfoVar.usFormat);
					psItemType->usType[usIndex] = sOPCInfoVar.usFormat;

					psItemType->usTypeIO[usIndex] = sOPCInfoVar.usTypeES;

					/*
					if (sOPCInfoVar.usFormat == OPCDEVIO_DATA_STRING)
					{
						psItemType->usLengthMax[usIndex] = sOPCInfoVar.sValueRead.sBuffer.usLengthMax;
					}
					else
					{
						psItemType->usLengthMax[usIndex] = 1;
					}
					*/
				}
				else
				{
					//psItemType->usType[usIndex] = DEVIO_MAX_OBJECTS;
					psItemType->usType[usIndex] = OPCDEVIO_DATA_NULL;
					psItemType->usTypeIO[usIndex] = DEVIO_INPUT_OUTPUT;
				}
				
				
				usIndex++;
			}
			psBrowseItems->usNumber = usIndex;

			// si recup du nombre maxi autorise, c'est qu'il y en a plus 
			if (usIndex == MAX_NAME)
			{
				// reporte le nombre reel
				psBrowseItems->usNumber = usMaxItems;
			}
		}


		return (usReturn);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

// Appel C
OPCClient_IHM USHORT OPCClientBrowseItemIHMC (PCHAR pacNameOpcGroups[], PCHAR pacNameOpcItems[])
{
USHORT		usMaxGroups = MAX_NAME;
USHORT		usMaxItems = MAX_NAME;

	return (OPCClientBrowseItemIHM (pacNameOpcGroups, pacNameOpcItems, &usMaxGroups, &usMaxItems));
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
USHORT OPCClientBrowseIHM( P_OPC_BROWSE psOpcBrowse, PSZ pszSeparator, PUSHORT pusMaxGrpsItems,
						   SAFEARRAY **ppsaPath, SAFEARRAY **ppsaName, SAFEARRAY **ppsaItem, SAFEARRAY **ppsaParam )
{
	return( OPCClientBrowse( psOpcBrowse, pusMaxGrpsItems, pszSeparator, ppsaPath, ppsaName, ppsaItem, ppsaParam ));
}

short __stdcall OPCClientBrowseIHMVB( PS_BROWSE_OPC psBrowseOPC, LPSTR pszSeparator, long *plMaxGrpsItems,
									  SAFEARRAY  **ppsaPath, SAFEARRAY **ppsaName, SAFEARRAY **ppsaItem, SAFEARRAY **ppsaParam, SAFEARRAY **ppsaType, SAFEARRAY **ppsaIO )
{
USHORT		usReturn;
//USHORT		usMaxGrpsItems = MAX_NAME;
USHORT		usMaxGrpsItems = 0;
USHORT		usRead;
long		lIndex;
OPCITEM		sOPCVar;
OPCINFOVAR	sOPCInfoVar;
OPC_BROWSE	sOpcBrowse;

	__try
	{
		memset( &sOpcBrowse, 0, sizeof( OPC_BROWSE ));

		// init de la 1ere structure
		strncpy( sOpcBrowse.acNameToBrowse, (PCHAR)psBrowseOPC->achName, MAX_PATH );
		strncpy( sOpcBrowse.acPath, (PCHAR)psBrowseOPC->achPath, MAX_PATH );
		sOpcBrowse.lParam = psBrowseOPC->lParam;
		
		usReturn = OPCClientBrowseIHM( &sOpcBrowse, pszSeparator, &usMaxGrpsItems, ppsaPath, ppsaName, ppsaItem, ppsaParam );

		if (usReturn == OPC_OK)
		{
			if( usMaxGrpsItems )
			{
				SHORT shVal;
				BSTR bstrVal;
				SAFEARRAYBOUND dim = { (ULONG)usMaxGrpsItems, 0 };

				SafeArrayRedim( *ppsaType, &dim );
				SafeArrayRedim( *ppsaIO, &dim );

				// recup du nombre reel
				*plMaxGrpsItems = usMaxGrpsItems;

				for (lIndex = 0; lIndex < (*plMaxGrpsItems); lIndex++)
				{
					// si item: recup des caracteristiques
					SafeArrayGetElement( *ppsaItem, &lIndex, &shVal );
					if( shVal != 0 )
					{
						//recup du type
						SafeArrayGetElement( *ppsaPath, &lIndex, &bstrVal );
						memset( &sOPCVar, 0, sizeof( OPCITEM ));
						strncpy( sOPCVar.acNameItem2ReadWrite, (PCHAR)bstrVal, MAX_PATH );
						memset( &sOPCInfoVar, 0, sizeof( OPCINFOVAR ));

						usRead = OPCClientGetIdentity (sOPCVar, &sOPCInfoVar);
						
						if (usRead == OPC_OK)
						{
							SafeArrayPutElement( *ppsaType, &lIndex, &sOPCInfoVar.usFormat );
							SafeArrayPutElement( *ppsaIO, &lIndex, &sOPCInfoVar.usTypeES );
						}
						else
						{
							SafeArrayPutElement( *ppsaType, &lIndex, &usOPCDevioDataNull );
							SafeArrayPutElement( *ppsaIO, &lIndex, &usDevioMaxIOType );
						}	
					}
					else
					{
						SafeArrayPutElement( *ppsaType, &lIndex, &usDevioBloc );
						SafeArrayPutElement( *ppsaIO, &lIndex, &usDevioMaxIOType );
					}
				}
			}
		}

		return( (short)usReturn);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}
