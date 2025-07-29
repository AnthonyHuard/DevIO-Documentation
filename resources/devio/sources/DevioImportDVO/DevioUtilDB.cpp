#define _DEVIOIMPORTDVO_

#include <windows.h>
#include <stdio.h>
#include <string.h>

#include "DevIoKit.h"

#include "DevioImportDvo.h"
#include "DevioDefineDB.h"


#pragma warning( push )
#pragma warning( disable : 4146 )
#import "..\..\Vendors\Microsoft\redist\ado\msado15.tlb" \
	no_namespace rename("EOF","ADOEOF")
#pragma warning( pop )


extern S_DEVIO_DICO_MDB sDicoMDB;
extern S_DEVIO_DICO_TYPE sDicoType[DEVIO_MAX_OBJECTS];
extern S_DEVIO_ICPC sDevioICPC;
extern S_IMPORTDVO_CONTEXT sContext;


VOID DevioImportReport( PSZ pszLog )
{
CHAR	achLog[MAX_PATH + 1];

	if( sReportDvo.pFile )
	{
		sprintf( achLog, "%s\n", pszLog );
		fwrite( achLog, strlen( achLog ), 1, sReportDvo.pFile );
	}

}

BOOL DevioEntityParameters( e_DEVIO_IMPORT_DVO_ORDER usOrder, PS_ENTITY_PARAMETERS psEntityParameters )
{
BOOL	bSuccess = TRUE;

	memset( psEntityParameters, 0, sizeof( S_ENTITY_PARAMETERS ));
	psEntityParameters->usOrder = usOrder;
	
	// en general
	psEntityParameters->bTruncate = TRUE;
	psEntityParameters->bEraseTable = FALSE;
	psEntityParameters->bDictionnary = TRUE;

	switch( usOrder )
	{
	case ORDER_BOARD:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_BOARD );
		psEntityParameters->usType = DEVIO_BOARD;
		strcpy( psEntityParameters->achTable, TABLE_CARTES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_BOARD );
		break;

	case ORDER_IC:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_CHANNEL_INTERFACE );
		psEntityParameters->usType = DEVIO_CHANNEL_INTERFACE;
		strcpy( psEntityParameters->achTable, TABLE_INTERFCANAL );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_CHANNEL_INTERFACE );
		break;

	case ORDER_IE:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_EQUIPMENT_INTERFACE );
		psEntityParameters->usType = DEVIO_EQUIPMENT_INTERFACE;
		strcpy( psEntityParameters->achTable, TABLE_INTERFEQ );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_EQUIPMENT_INTERFACE );
		break;

	case ORDER_PC:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_CHANNEL_PARAMETERS );
		psEntityParameters->usType = DEVIO_CHANNEL_PARAMETERS;
		strcpy( psEntityParameters->achTable, TABLE_PARAMCANAL );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_CHANNEL_PARAMETERS );
		break;

	case ORDER_CHANNEL:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_CHANNEL );
		psEntityParameters->usType = DEVIO_CHANNEL;
		strcpy( psEntityParameters->achTable, TABLE_CANAL );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_CHANNEL );
		break;

	case ORDER_PC_2:
		if( sDevioICPC.pusICIndexMDB )
		{
			strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_CHANNEL_PARAMETERS );
			psEntityParameters->usType = DEVIO_CHANNEL_PARAMETERS;
			strcpy( psEntityParameters->achTable, TABLE_PARAMCANAL );
			psEntityParameters->usSizeofStruct = sizeof( _DEVIO_CHANNEL_PARAMETERS );
			psEntityParameters->bEraseTable = TRUE;
		}
		else
		{
			bSuccess = FALSE;
		}
		break;

	case ORDER_EQUIPMENT:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_EQUIPMENT );
		psEntityParameters->usType = DEVIO_EQUIPMENT;
		strcpy( psEntityParameters->achTable, TABLE_EQ );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_EQUIPMENT );
		break;

	case ORDER_BLOC:
		strcpy( psEntityParameters->achFileName, DEVIO_FILE_BLOCSINGLE );
		psEntityParameters->usType = DEVIO_BLOC;
		strcpy( psEntityParameters->achTable, TABLE_BLOCS );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_BLOC );
		break;

	case ORDER_BOOL:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_BOOL );
		psEntityParameters->usType = DEVIO_DATA_BOOL;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		break;

	case ORDER_BYTE:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_BYTE );
		psEntityParameters->usType = DEVIO_DATA_BYTE;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_UCHAR:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_UCHAR );
		psEntityParameters->usType = DEVIO_DATA_UCHAR;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_CHAR:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_CHAR );
		psEntityParameters->usType = DEVIO_DATA_CHAR;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_USHORT:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_USHORT );
		psEntityParameters->usType = DEVIO_DATA_USHORT;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_SHORT:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_SHORT );
		psEntityParameters->usType = DEVIO_DATA_SHORT;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_UINT:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_UINT );
		psEntityParameters->usType = DEVIO_DATA_UINT;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_INT:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_INT );
		psEntityParameters->usType = DEVIO_DATA_INT;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_ULONG:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_ULONG );
		psEntityParameters->usType = DEVIO_DATA_ULONG;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_LONG:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_LONG );
		psEntityParameters->usType = DEVIO_DATA_LONG;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_FLOAT:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_FLOAT );
		psEntityParameters->usType = DEVIO_DATA_FLOAT;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_DOUBLE:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_DOUBLE );
		psEntityParameters->usType = DEVIO_DATA_DOUBLE;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_ARRAY:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_ARRAY );
		psEntityParameters->usType = DEVIO_DATA_ARRAY;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_STRING:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_STRING );
		psEntityParameters->usType = DEVIO_DATA_STRING;
		strcpy( psEntityParameters->achTable, TABLE_DONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DATA );
		psEntityParameters->bTruncate = FALSE;
		break;

	case ORDER_DAY_TIME:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_DAY_TIME );
		psEntityParameters->usType = DEVIO_DATA_DAY_TIME;
		strcpy( psEntityParameters->achTable, TABLE_DATATION );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_DAY_TIME_DATA );
		break;

	case ORDER_FILE:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_FILE );
		psEntityParameters->usType = DEVIO_DATA_FILE;
		strcpy( psEntityParameters->achTable, TABLE_FICHIERS );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_FILE_DATA );
		break;

	case ORDER_HISTORICAL:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_HISTORICAL );
		psEntityParameters->usType = DEVIO_DATA_HISTORICAL;
		strcpy( psEntityParameters->achTable, TABLE_HISTO );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_HISTORICAL_DATA );
		break;

	case ORDER_LINK_HISTORICAL:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_HISTOLINK );
		psEntityParameters->usType = DEVIO_MAX_OBJECTS;
		strcpy( psEntityParameters->achTable, TABLE_LNKHISTO );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_OBJECTHISTO_LINK );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_PHYSICAL:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_PHYSICAL );
		psEntityParameters->usType = DEVIO_DATA_PHYSICAL;
		strcpy( psEntityParameters->achTable, TABLE_VARPHYSI );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_PHYSICAL_DATA );
		break;

	case ORDER_LOGICAL:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_LOGICAL );
		psEntityParameters->usType = DEVIO_DATA_LOGICAL;
		strcpy( psEntityParameters->achTable, TABLE_VARLOG );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_LOGICAL_DATA );
		break;

	case ORDER_ALARM:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_ALARM );
		psEntityParameters->usType = DEVIO_DATA_ALARM;
		strcpy( psEntityParameters->achTable, TABLE_VARALARM );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_ALARM_DATA );
		break;

	case ORDER_COUNTER:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_COUNTER );
		psEntityParameters->usType = DEVIO_DATA_COUNTER;
		strcpy( psEntityParameters->achTable, TABLE_VARCOMPTEUR );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_COUNTERS_DATA );
		break;

	case ORDER_CHRONOMETER:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_DATA_CHRONOMETER );
		psEntityParameters->usType = DEVIO_DATA_CHRONOMETER;
		strcpy( psEntityParameters->achTable, TABLE_VARCHRONO );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_CHRONOMETERS_DATA );
		break;

	case ORDER_GROUP:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_GROUP );
		psEntityParameters->usType = DEVIO_GROUP;
		strcpy( psEntityParameters->achTable, TABLE_UF );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_GROUP );
		break;

	case ORDER_LINK_GROUP:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_GROUPLINK );
		psEntityParameters->usType = DEVIO_MAX_OBJECTS;
		strcpy( psEntityParameters->achTable, TABLE_LNKUF );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_OBJECTGROUP_LINK );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_CONTEXT:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_CONTEXT );
		psEntityParameters->usType = DEVIO_GROUP_CONTEXT;
		strcpy( psEntityParameters->achTable, TABLE_CONTEXTE );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_GROUP_CONTEXT );
		break;

	case ORDER_LINK_CONTEXT:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_CONTEXTLINK );
		psEntityParameters->usType = DEVIO_MAX_OBJECTS;
		strcpy( psEntityParameters->achTable, TABLE_LNKCONTEXTE );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_OBJECTGROUP_LINK );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_TASK:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_TASK );
		psEntityParameters->usType = DEVIO_TASK;
		strcpy( psEntityParameters->achTable, TABLE_TACHES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_TASK );
		break;

	case ORDER_CONNECTION:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_TRIGGER_CONNECTION );
		psEntityParameters->usType = DEVIO_MAX_OBJECTS;
		strcpy( psEntityParameters->achTable, TABLE_CONNECTION );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_LINK_CONNECTION );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_ACQUISITION:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_TRIGGER_READ );
		psEntityParameters->usType = DEVIO_MAX_OBJECTS;
		strcpy( psEntityParameters->achTable, TABLE_ACQUISITION );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_OBJECT_LINK );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_TRIGGER:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_TASKLINK );
		psEntityParameters->usType = DEVIO_MAX_OBJECTS;
		strcpy( psEntityParameters->achTable, TABLE_TRIGGER );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_OBJECT_LINK );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_INHIB:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_INHIBITION );
		psEntityParameters->usType = DEVIO_MAX_OBJECTS;
		strcpy( psEntityParameters->achTable, TABLE_INHIBE );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_OBJECT_LINK );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_ROUTE_DATA:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_OUTPUTLINK );
		psEntityParameters->usType = DEVIO_MAX_OBJECTS;
		strcpy( psEntityParameters->achTable, TABLE_ROUTDONNEES );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_OBJECT_LINK );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_ROUTE_FILE:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_OUTPUTLINK );
		psEntityParameters->usType = DEVIO_SERVER;
		strcpy( psEntityParameters->achTable, TABLE_ROUTFICHIERS );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_OBJECT_LINK );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_ROUTE_LOG:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_OUTPUTLINK );
		psEntityParameters->usType = DEVIO_SERVER;
		strcpy( psEntityParameters->achTable, TABLE_ROUTVARLOG );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_OBJECT_LINK );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_ROUTE_ANA:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_OUTPUTLINK );
		psEntityParameters->usType = DEVIO_SERVER;
		strcpy( psEntityParameters->achTable, TABLE_ROUTVARPHY );
		psEntityParameters->usSizeofStruct = sizeof( _DEVIO_OBJECT_LINK );
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_SNMP:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_FICSNMP );
		psEntityParameters->usType = DEVIO_SERVER;
		strcpy( psEntityParameters->achTable, TABLE_SNMP );
		psEntityParameters->usSizeofStruct = 0;
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_OPTION:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_STARTARG );
		psEntityParameters->usType = DEVIO_SERVER;
		strcpy( psEntityParameters->achTable, TDB_EXP_OPTION );
		psEntityParameters->usSizeofStruct = 0;
		psEntityParameters->bDictionnary = FALSE;
		break;

	case ORDER_ARG:
		strcpy( psEntityParameters->achFileName, DEVIO_DB_FILE_STARTARG );
		psEntityParameters->usType = DEVIO_SERVER;
		strcpy( psEntityParameters->achTable, TDB_EXP_SERVER );
		psEntityParameters->usSizeofStruct = 0;
		psEntityParameters->bDictionnary = FALSE;
		break;

	default:
		bSuccess = FALSE;
		break;
	}

return( bSuccess );
}


BOOL DevioTruncateTable( PSZ pszTable, BOOL bErase )
{
BOOL	bSuccess;
CHAR	achRequest[MAX_PATH + 1];

	if( bErase )
	{
		sprintf( achRequest, REQUEST_TABLE_DELETE_ALL, pszTable );
		//sprintf( achRequest, REQUEST_TRUNCATE_TABLE, pszTable );
		bSuccess = DevioDBExecute( achRequest, adCmdText );
	}
	else
	{
		bSuccess = TRUE;
	}

	if( !bSuccess )
		printf( "\nError delete table %s", pszTable );

return (bSuccess);
}


VOID DevioGetClientFlags( ULONG ulClient, PS_CLIENT_FLAGS psClientFlags )
{

	if( ulClient & DEVIO_OPC )
		psClientFlags->bOPC = TRUE;
	else
		psClientFlags->bOPC = FALSE;

	if( ulClient & DEVIO_ARCHIVES_REALTIME )
		psClientFlags->bDDE = TRUE;
	else
		psClientFlags->bDDE = FALSE;

	if( ulClient & DEVIO_SNMP )
		psClientFlags->bSNMP = TRUE;
	else
		psClientFlags->bSNMP = FALSE;

	if( ulClient & DEVIO_EXCEL )
		psClientFlags->bLOG = TRUE;
	else
		psClientFlags->bLOG = FALSE;

	psClientFlags->ucStartType = TYPESTART_HOT;
	if( ulClient & DEVIO_COLD_START )
		psClientFlags->ucStartType = TYPESTART_COLD;
	if( ulClient & DEVIO_DEFAULT_START )
		psClientFlags->ucStartType = TYPESTART_VALUE;

}


_DEVIO_OBJECT_HANDLE DevioMDBCommonParameters( USHORT usType, ULONG ulIndex, _PDEVIO_PSTRUCT psEntity, PS_CLIENT_FLAGS psClientFlags )
{
_DEVIO_OBJECT_HANDLE	hHandle = DEVIO_NO_HANDLE;
ULONG	ulClient;

	switch( usType )
	{
	case DEVIO_BOARD:
		hHandle = ((_PDEVIO_BOARD)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_BOARD)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_CHANNEL_INTERFACE:
		hHandle = ((_PDEVIO_CHANNEL_INTERFACE)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_CHANNEL_INTERFACE)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_CHANNEL_PARAMETERS:
		hHandle = ((_PDEVIO_CHANNEL_PARAMETERS)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_CHANNEL_PARAMETERS)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_CHANNEL:
		hHandle = ((_PDEVIO_CHANNEL)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_CHANNEL)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_EQUIPMENT_INTERFACE:
		hHandle = ((_PDEVIO_EQUIPMENT_INTERFACE)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_EQUIPMENT_INTERFACE)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_EQUIPMENT:
		hHandle = ((_PDEVIO_EQUIPMENT)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_EQUIPMENT)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_BLOC:
		hHandle = ((_PDEVIO_BLOC)psEntity)[0].sHeader.hHandle;
		ulClient = ((_PDEVIO_BLOC)psEntity)[0].sHeader.ulClients;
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
	case DEVIO_DATA_STRING:
		hHandle = ((_PDEVIO_DATA)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_DATA)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_DATA_DAY_TIME:
		hHandle = ((_PDEVIO_DAY_TIME_DATA)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_DAY_TIME_DATA)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_DATA_FILE:
		hHandle = ((_PDEVIO_FILE_DATA)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_FILE_DATA)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_DATA_HISTORICAL:
		hHandle = ((_PDEVIO_HISTORICAL_DATA)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_HISTORICAL_DATA)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_DATA_PHYSICAL:
		hHandle = ((_PDEVIO_PHYSICAL_DATA)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_PHYSICAL_DATA)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_DATA_LOGICAL:
		hHandle = ((_PDEVIO_LOGICAL_DATA)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_LOGICAL_DATA)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_DATA_ALARM:
		hHandle = ((_PDEVIO_ALARM_DATA)psEntity)[ulIndex].sLogical.sHeader.hHandle;
		ulClient = ((_PDEVIO_ALARM_DATA)psEntity)[ulIndex].sLogical.sHeader.ulClients;
		break;

	case DEVIO_DATA_COUNTER:
		hHandle = ((_PDEVIO_COUNTERS_DATA)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_COUNTERS_DATA)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_DATA_CHRONOMETER:
		hHandle = ((_PDEVIO_CHRONOMETERS_DATA)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_CHRONOMETERS_DATA)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_GROUP:
		hHandle = ((_PDEVIO_GROUP)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_GROUP)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_GROUP_CONTEXT:
		hHandle = ((_PDEVIO_GROUP_CONTEXT)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_GROUP_CONTEXT)psEntity)[ulIndex].sHeader.ulClients;
		break;

	case DEVIO_TASK:
		hHandle = ((_PDEVIO_TASK)psEntity)[ulIndex].sHeader.hHandle;
		ulClient = ((_PDEVIO_TASK)psEntity)[ulIndex].sHeader.ulClients;
		break;

	default:
		break;

	}

	if( hHandle < sDicoMDB.ulNumRecords )
		DevioGetClientFlags( ulClient, psClientFlags );
	else
		DevioGetClientFlags( 0, psClientFlags );

return( hHandle );
}


BOOL DevioAllocDicoExtension( ULONG ulNumRecords )
{
BOOL	bSuccess = FALSE;

	sDicoMDB.psDicoLink = (PS_DEVIO_DICO_LINK)DevIOMemAlloc( ulNumRecords * sizeof( S_DEVIO_DICO_LINK ));

	if( sDicoMDB.psDicoLink )
	{
		memset( sDicoMDB.psDicoLink, 0, ulNumRecords * sizeof( S_DEVIO_DICO_LINK ));

		sDicoMDB.psDicoDescription = (PS_DEVIO_DESCRIPTION)DevIOMemAlloc( ulNumRecords * sizeof( S_DEVIO_DESCRIPTION ));
		if( sDicoMDB.psDicoLink )
		{
			memset( sDicoMDB.psDicoDescription, 0, ulNumRecords * sizeof( S_DEVIO_DESCRIPTION ));
			bSuccess = TRUE;
		}
	}

return( bSuccess );
}


BOOL DevioControlExistence( USHORT usType, USHORT usNumType, BOOL bUnsignifiant )
{
BOOL					bExist = FALSE;
_DEVIO_OBJECT_HANDLE	hHandle;

	if( usNumType != DEVIO_UNSIGNIFIANT )
	{
		if( usNumType < sDicoType[usType].ulNumRecords )
		{
			hHandle = sDicoType[usType].pulHandle[usNumType];

			if( sDicoMDB.psDicoLink[hHandle].bDone == TRUE )
			{
				bExist = TRUE;
			}
		}
	}
	else
	{
		if( bUnsignifiant )
		{
			bExist = TRUE;
		}
	}

	if( !bExist )
	{
		//sprintf( sReportDvo.achMessage, "Entité type %u n° %u inexistante", usType, usNumType );
		//DevioImportReport( sReportDvo.achMessage );
		printf( "\nEntity type %u number %u does not exist", usType, usNumType );
	}

return( bExist );
}


VOID DevioObjectLinkParameters( PS_ENTITY_PARAMETERS psEntityParameters, PS_DEVIO_OBJECT_LINK_MDB psObjectLink)
{

	memset( psObjectLink, 0, sizeof( PS_DEVIO_OBJECT_LINK_MDB ));

	switch( psEntityParameters->usOrder )
	{
	case ORDER_LINK_GROUP:
		strncpy( psObjectLink->achSourceType, COL_TYPESOURCE_LNKUF, LEN_FIELDNAME );
		strncpy( psObjectLink->achSourceID, COL_IDSOURCE_LNKUF, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationType, COL_TYPEDESTI_LNKUF, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationID, COL_IDDESTI_LNKUF, LEN_FIELDNAME );
		strncpy( psObjectLink->achTableID, "", LEN_FIELDNAME );
		strncpy( psObjectLink->achSourceMnemo, "", LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationMnemo, COL_MNEMODESTI_LNKUF, LEN_FIELDNAME );
		break;

	case ORDER_LINK_CONTEXT:
		strncpy( psObjectLink->achSourceType, COL_TYPESOURCE_LNKCONTEXTE, LEN_FIELDNAME );
		strncpy( psObjectLink->achSourceID, COL_IDSOURCE_LNKCONTEXTE, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationType, COL_TYPEDESTI_LNKCONTEXTE, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationID, COL_IDDESTI_LNKCONTEXTE, LEN_FIELDNAME );
		strncpy( psObjectLink->achTableID, "", LEN_FIELDNAME );
		strncpy( psObjectLink->achSourceMnemo, "", LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationMnemo, COL_MNEMODESTI_LNKCONTEXTE, LEN_FIELDNAME );
		break;

	case ORDER_ACQUISITION:
		strncpy( psObjectLink->achSourceType, COL_TYPESOURCE_ACQUISITION, LEN_FIELDNAME );
		strncpy( psObjectLink->achSourceID, COL_IDSOURCE_ACQUISITION, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationType, COL_TYPEDESTI_ACQUISITION, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationID, COL_IDDESTI_ACQUISITION, LEN_FIELDNAME );
		strncpy( psObjectLink->achTableID, COL_ID_ACQUISITION, LEN_FIELDNAME );
		strncpy( psObjectLink->achSourceMnemo, COL_MNEMOSOURCE_ACQUISITION, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationMnemo, COL_MNEMODESTI_ACQUISITION, LEN_FIELDNAME );
		break;

	case ORDER_TRIGGER:
		strncpy( psObjectLink->achSourceType, COL_TYPESOURCE_TRIGGER, LEN_FIELDNAME );
		strncpy( psObjectLink->achSourceID, COL_IDSOURCE_TRIGGER, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationType, COL_TYPEDESTI_TRIGGER, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationID, COL_IDDESTI_TRIGGER, LEN_FIELDNAME );
		strncpy( psObjectLink->achTableID, "", LEN_FIELDNAME );
		strncpy( psObjectLink->achSourceMnemo, COL_MNEMOSOURCE_TRIGGER, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationMnemo, COL_MNEMODESTI_TRIGGER, LEN_FIELDNAME );
		break;

	case ORDER_INHIB:
		strncpy( psObjectLink->achSourceType, COL_TYPESOURCE_INHIBE, LEN_FIELDNAME );
		strncpy( psObjectLink->achSourceID, COL_IDSOURCE_INHIBE, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationType, COL_TYPEDESTI_INHIBE, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationID, COL_IDDESTI_INHIBE, LEN_FIELDNAME );
		strncpy( psObjectLink->achTableID, COL_ID_INHIBE, LEN_FIELDNAME );
		strncpy( psObjectLink->achSourceMnemo, COL_MNEMOSOURCE_INHIBE, LEN_FIELDNAME );
		strncpy( psObjectLink->achDestinationMnemo, COL_MNEMODESTI_INHIBE, LEN_FIELDNAME );
		break;

	default:
		break;
	}
}

BOOL DevioCheckElementBlocExist( _PDEVIO_ELT_BLOC psElement)
{
BOOL bSuccess = FALSE;

	if( DevioControlExistence( psElement->usObjectType, psElement->usObjectNumber, TRUE ))
	{
		bSuccess = TRUE;
	}

return( bSuccess );
}


USHORT DevioIndexICPC( USHORT usNumTypePC )
{
USHORT usIC = ID_MDB_IC_NULL;

	// Param_Null peut figurer partout, mais il doit etre liee a l'IC Null
	if( (sDevioICPC.pusICIndexMDB) && (usNumTypePC != 0) )
	{
		usIC = sDevioICPC.pusICIndexMDB[usNumTypePC];
	}

return( usIC );
}

VOID DevioStringReplace( PCHAR pString, PSZ pszReplace )
{
	if( !strlen( pString ))
	{
		strcpy( pString, MNEMO_DEL_DICO );
	}
}


VOID DevioStringReplace( PUCHAR pString, PSZ pszReplace )
{
	if( !strlen( (PCHAR)pString ))
	{
		strcpy( (PCHAR)pString, MNEMO_DEL_DICO );
	}
}


BOOL DevioGetEquipmentName( USHORT usEquipment, PSZ pszEquipment )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
_DEVIO_EQUIPMENT sEquipment;

	memset( pszEquipment, 0, DEVIO_LEN_OBJECT_NAME + 1 );

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_EQUIPMENT );
	hFile = fopen( achFile, "rb" );
	if( hFile )
	{
		if( fseek( hFile, usEquipment * sizeof( _DEVIO_EQUIPMENT ), SEEK_SET ) == 0 )
		{
			memset( &sEquipment, 0, sizeof( _DEVIO_EQUIPMENT ));
			fread( &sEquipment, sizeof( _DEVIO_EQUIPMENT ), 1, hFile );

			strcpy( pszEquipment, (PCHAR)sEquipment.sHeader.aucName );
		}
		else
			bOK = FALSE;

		fclose( hFile );
	}
	else
		bOK = FALSE;

return bOK;
}

BOOL DevioUpdateDictionnaryEquationEquipment( USHORT usEquipment, PUCHAR pucEntityName, PCHAR pchName )
{
BOOL bOK = TRUE;
CHAR achEquipment[DEVIO_LEN_OBJECT_NAME + 1];

	memset( pchName, 0, DEVIO_LEN_OBJECT_LONG_NAME + 1 );

	// si entité existante
	if( pucEntityName[0] )
	{
		// les variables n'appartiennent pas forcement à un équipement
		if( usEquipment < DEVIO_UNSIGNIFIANT )
		{
			if( bOK = DevioGetEquipmentName( usEquipment, achEquipment ))
				sprintf( pchName,"%s%c%s", achEquipment, DEVIO_LONG_NAME_SEPARATION_CHAR, pucEntityName );

		}
		else
			strcpy( pchName, (PCHAR)pucEntityName );
	}

return bOK;
}

BOOL DevioUpdateDictionnaryEquationData( unsigned long index, PCHAR pchDataFile, PCHAR pchName )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
_DEVIO_DATA sData;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, pchDataFile );
	hFile = fopen( achFile, "rb" );
	if( hFile )
	{
		if( fseek( hFile, sDicoMDB.psDicoDvo[index].usObjectNumber * sizeof( _DEVIO_DATA ), SEEK_SET ) == 0 )
		{
			memset( &sData, 0, sizeof( _DEVIO_DATA ));
			fread( &sData, sizeof( _DEVIO_DATA ), 1, hFile );

			bOK = DevioUpdateDictionnaryEquationEquipment( sData.sHeaderIO.usEquipmentNumber, sData.sHeader.aucName, pchName );
		}
		else
			bOK = FALSE;

		fclose( hFile );
	}
	else
		bOK = FALSE;

return bOK;
}

BOOL DevioUpdateDictionnaryEquationDayTime( unsigned long index, PCHAR pchName )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
_DEVIO_DAY_TIME_DATA sData;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DATA_DAY_TIME );
	hFile = fopen( achFile, "rb" );
	if( hFile )
	{
		if( fseek( hFile, sDicoMDB.psDicoDvo[index].usObjectNumber * sizeof( _DEVIO_DAY_TIME_DATA ), SEEK_SET ) == 0 )
		{
			memset( &sData, 0, sizeof( _DEVIO_DAY_TIME_DATA ));
			fread( &sData, sizeof( _DEVIO_DAY_TIME_DATA ), 1, hFile );

			bOK = DevioUpdateDictionnaryEquationEquipment( sData.sHeaderIO.usEquipmentNumber, sData.sHeader.aucName, pchName );
		}
		else
			bOK = FALSE;

		fclose( hFile );
	}
	else
		bOK = FALSE;

return bOK;
}

BOOL DevioUpdateDictionnaryEquationFile( unsigned long index, PCHAR pchName )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
_DEVIO_FILE_DATA sData;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DATA_FILE );
	hFile = fopen( achFile, "rb" );
	if( hFile )
	{
		if( fseek( hFile, sDicoMDB.psDicoDvo[index].usObjectNumber * sizeof( _DEVIO_FILE_DATA ), SEEK_SET ) == 0 )
		{
			memset( &sData, 0, sizeof( _DEVIO_FILE_DATA ));
			fread( &sData, sizeof( _DEVIO_FILE_DATA ), 1, hFile );

			bOK = DevioUpdateDictionnaryEquationEquipment( sData.sHeaderIO.usEquipmentNumber, sData.sHeader.aucName, pchName );
		}
		else
			bOK = FALSE;

		fclose( hFile );
	}
	else
		bOK = FALSE;

return bOK;
}

BOOL DevioUpdateDictionnaryEquationHistorical( unsigned long index, PCHAR pchName )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
_DEVIO_HISTORICAL_DATA sData;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DATA_HISTORICAL );
	hFile = fopen( achFile, "rb" );
	if( hFile )
	{
		if( fseek( hFile, sDicoMDB.psDicoDvo[index].usObjectNumber * sizeof( _DEVIO_HISTORICAL_DATA ), SEEK_SET ) == 0 )
		{
			memset( &sData, 0, sizeof( _DEVIO_HISTORICAL_DATA ));
			fread( &sData, sizeof( _DEVIO_HISTORICAL_DATA ), 1, hFile );

			bOK = DevioUpdateDictionnaryEquationEquipment( sData.sHeaderIO.usEquipmentNumber, sData.sHeader.aucName, pchName );
		}
		else
			bOK = FALSE;

		fclose( hFile );
	}
	else
		bOK = FALSE;

return bOK;
}

BOOL DevioUpdateDictionnaryEquationPhysical( unsigned long index, PCHAR pchName )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
_DEVIO_PHYSICAL_DATA sData;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DATA_PHYSICAL );
	hFile = fopen( achFile, "rb" );
	if( hFile )
	{
		if( fseek( hFile, sDicoMDB.psDicoDvo[index].usObjectNumber * sizeof( _DEVIO_PHYSICAL_DATA ), SEEK_SET ) == 0 )
		{
			memset( &sData, 0, sizeof( _DEVIO_PHYSICAL_DATA ));
			fread( &sData, sizeof( _DEVIO_PHYSICAL_DATA ), 1, hFile );

			bOK = DevioUpdateDictionnaryEquationEquipment( sData.usEquipmentNumber, sData.sHeader.aucName, pchName );
		}
		else
			bOK = FALSE;

		fclose( hFile );
	}
	else
		bOK = FALSE;

return bOK;
}

BOOL DevioUpdateDictionnaryEquationLogical( unsigned long index, PCHAR pchName )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
_DEVIO_LOGICAL_DATA sData;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DATA_LOGICAL );
	hFile = fopen( achFile, "rb" );
	if( hFile )
	{
		if( fseek( hFile, sDicoMDB.psDicoDvo[index].usObjectNumber * sizeof( _DEVIO_LOGICAL_DATA ), SEEK_SET ) == 0 )
		{
			memset( &sData, 0, sizeof( _DEVIO_LOGICAL_DATA ));
			fread( &sData, sizeof( _DEVIO_LOGICAL_DATA ), 1, hFile );

			bOK = DevioUpdateDictionnaryEquationEquipment( sData.usEquipmentNumber, sData.sHeader.aucName, pchName );
		}
		else
			bOK = FALSE;

		fclose( hFile );
	}
	else
		bOK = FALSE;

return bOK;
}

BOOL DevioUpdateDictionnaryEquationAlarm( unsigned long index, PCHAR pchName )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
_DEVIO_ALARM_DATA sData;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DATA_ALARM );
	hFile = fopen( achFile, "rb" );
	if( hFile )
	{
		if( fseek( hFile, sDicoMDB.psDicoDvo[index].usObjectNumber * sizeof( _DEVIO_ALARM_DATA ), SEEK_SET ) == 0 )
		{
			memset( &sData, 0, sizeof( _DEVIO_ALARM_DATA ));
			fread( &sData, sizeof( _DEVIO_ALARM_DATA ), 1, hFile );

			bOK = DevioUpdateDictionnaryEquationEquipment( sData.sLogical.usEquipmentNumber, sData.sLogical.sHeader.aucName, pchName );
		}
		else
			bOK = FALSE;

		fclose( hFile );
	}
	else
		bOK = FALSE;

return bOK;
}

BOOL DevioUpdateDictionnaryEquationCounter( unsigned long index, PCHAR pchName )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
_DEVIO_COUNTERS_DATA sData;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DATA_COUNTER );
	hFile = fopen( achFile, "rb" );
	if( hFile )
	{
		if( fseek( hFile, sDicoMDB.psDicoDvo[index].usObjectNumber * sizeof( _DEVIO_COUNTERS_DATA ), SEEK_SET ) == 0 )
		{
			memset( &sData, 0, sizeof( _DEVIO_COUNTERS_DATA ));
			fread( &sData, sizeof( _DEVIO_COUNTERS_DATA ), 1, hFile );

			bOK = DevioUpdateDictionnaryEquationEquipment( sData.usEquipmentNumber, sData.sHeader.aucName, pchName );
		}
		else
			bOK = FALSE;

		fclose( hFile );
	}
	else
		bOK = FALSE;

return bOK;
}

BOOL DevioUpdateDictionnaryEquationChronometer( unsigned long index, PCHAR pchName )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;
_DEVIO_CHRONOMETERS_DATA sData;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DATA_CHRONOMETER );
	hFile = fopen( achFile, "rb" );
	if( hFile )
	{
		if( fseek( hFile, sDicoMDB.psDicoDvo[index].usObjectNumber * sizeof( _DEVIO_CHRONOMETERS_DATA ), SEEK_SET ) == 0 )
		{
			memset( &sData, 0, sizeof( _DEVIO_CHRONOMETERS_DATA ));
			fread( &sData, sizeof( _DEVIO_CHRONOMETERS_DATA ), 1, hFile );

			bOK = DevioUpdateDictionnaryEquationEquipment( sData.usEquipmentNumber, sData.sHeader.aucName, pchName );
		}
		else
			bOK = FALSE;

		fclose( hFile );
	}
	else
		bOK = FALSE;

return bOK;
}

BOOL DevioDictionnaryGetLongName( )
{
BOOL bOK = TRUE;
CHAR achLongName[DEVIO_LEN_OBJECT_LONG_NAME + 1];

	for( unsigned long index = 0; index < sDicoMDB.ulNumRecords; index++ )
	{
		memset( &sDicoMDB.psDevioID[index], 0, sizeof( _DEVIO_ID ));
		memset( achLongName, 0, DEVIO_LEN_OBJECT_LONG_NAME + 1 );

		// si entite existante
		if( sDicoMDB.psDicoDvo[index].aucName[0] )
		{
			switch( sDicoMDB.psDicoDvo[index].usObjectType )
			{
			case DEVIO_DATA_BOOL:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_BOOL, achLongName );
				break;
			case DEVIO_DATA_BYTE:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_BYTE, achLongName );
				break;
			case DEVIO_DATA_UCHAR:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_UCHAR, achLongName );
				break;
			case DEVIO_DATA_CHAR:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_CHAR, achLongName );
				break;
			case DEVIO_DATA_USHORT:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_USHORT, achLongName );
				break;
			case DEVIO_DATA_SHORT:       
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_SHORT, achLongName );
				break;
			case DEVIO_DATA_UINT:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_UINT, achLongName );
				break;
			case DEVIO_DATA_INT:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_INT, achLongName );
				break;
			case DEVIO_DATA_ULONG:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_ULONG, achLongName );
				break;
			case DEVIO_DATA_LONG:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_LONG, achLongName );
				break;
			case DEVIO_DATA_FLOAT:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_FLOAT, achLongName );
				break;
			case DEVIO_DATA_DOUBLE:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_DOUBLE, achLongName );
				break;
			case DEVIO_DATA_ARRAY:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_ARRAY, achLongName );
				break;
			case DEVIO_DATA_STRING:
				bOK = DevioUpdateDictionnaryEquationData( index, DEVIO_DB_FILE_DATA_STRING, achLongName );
				break;
			case DEVIO_DATA_DAY_TIME:
				bOK = DevioUpdateDictionnaryEquationDayTime( index, achLongName );
				break;
			case DEVIO_DATA_FILE:
				bOK = DevioUpdateDictionnaryEquationFile( index, achLongName );
				break;
			case DEVIO_DATA_HISTORICAL:
				bOK = DevioUpdateDictionnaryEquationHistorical( index, achLongName );
				break;
			case DEVIO_DATA_PHYSICAL:
				bOK = DevioUpdateDictionnaryEquationPhysical( index, achLongName );
				break;
			case DEVIO_DATA_LOGICAL:
				bOK = DevioUpdateDictionnaryEquationLogical( index, achLongName );
				break;
			case DEVIO_DATA_ALARM:
				bOK = DevioUpdateDictionnaryEquationAlarm( index, achLongName );
				break;
			case DEVIO_DATA_COUNTER:
				bOK = DevioUpdateDictionnaryEquationCounter( index, achLongName );
				break;
			case DEVIO_DATA_CHRONOMETER:
				bOK = DevioUpdateDictionnaryEquationChronometer( index, achLongName );
				break;
			default:
				// entité ne pouvant appartenir à un equipement
				bOK = TRUE;
				strcpy( achLongName, (PCHAR)sDicoMDB.psDicoDvo[index].aucName );
				break;
			}

			if( achLongName[0] )
			{
				strcpy( (PCHAR)sDicoMDB.psDevioID[index].aucName, achLongName );
			}
		}
	}

return( bOK );
}

BOOL DevioUpdateDictionnaryEquation( )
{
BOOL bOK = TRUE;
CHAR achFile[MAX_PATH + 1];
FILE *hFile;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DICTIONNARY_EQUATION );
	hFile = fopen( achFile, "wb" );
	if( hFile )
	{
		for( unsigned long index = 0; index < sDicoMDB.ulNumRecords; index++ )
		{
			// si entite existante
			if( sDicoMDB.psDicoDvo[index].aucName[0] )
			{
				sDicoMDB.psDevioID[index].hObjectHandle = sDicoMDB.psDicoDvo[index].hObjectHandle;
				sDicoMDB.psDevioID[index].usObjectType = sDicoMDB.psDicoDvo[index].usObjectType;
				sDicoMDB.psDevioID[index].usObjectNumber = sDicoMDB.psDicoDvo[index].usObjectNumber;
			}

			if( bOK )
				fwrite( &sDicoMDB.psDevioID[index], sizeof( _DEVIO_ID ), 1, hFile );
			else
				break;
		}

		fclose( hFile );
	}
	else
		bOK = FALSE;

return( bOK );
}

VOID DevioVarAlarmEquationReconstitutionAnaMember( PSZ pszSign, _DEVIO_ALARM_BOUND sBound, PSZ pszMember )
{
CHAR achEquipment[DEVIO_LEN_OBJECT_NAME + 1];

	if( sBound.hHandle == DEVIO_NO_HANDLE )
		sprintf( pszMember, "%s %g", pszSign, sBound.dValue );
	else
	{
		// attention aux n° d'équipements: ce sont des ID mdb
		if( sDicoMDB.psDicoLink[sBound.hHandle].usEquipment == 0 )
			sprintf( pszMember, "%s %s", pszSign, sDicoMDB.psDicoDvo[sBound.hHandle].aucName );
		else
		{
			if( DevioGetEquipmentName( sDicoMDB.psDicoLink[sBound.hHandle].usEquipment - 1, achEquipment ))
				sprintf( pszMember, "%s %s%c%s", pszSign, achEquipment, DEVIO_LONG_NAME_SEPARATION_CHAR, sDicoMDB.psDicoDvo[sBound.hHandle].aucName );
		}

		// prendre le totalisateur "infinite" pour les compteurs/chrono
		if( sDicoMDB.psDicoDvo[sBound.hHandle].usObjectType == DEVIO_DATA_COUNTER ||
			sDicoMDB.psDicoDvo[sBound.hHandle].usObjectType == DEVIO_DATA_CHRONOMETER )
			strcat( pszMember, ".infinite" );

	}

}

VOID DevioVarAlarmEquationReconstitution( PSZ pszEquation, _PDEVIO_ALARM_DATA psAlarm )
{
CHAR achSource[DEVIO_LEN_OBJECT_LONG_NAME + 1];
CHAR achEquipment[DEVIO_LEN_OBJECT_NAME + 1];

	memset( pszEquation, 0, LEN_EQUATION + 1 );
	memset( &achSource, 0, DEVIO_LEN_OBJECT_LONG_NAME + 1);

	// attention aux n° d'équipements: ce sont des ID mdb
	if( sDicoMDB.psDicoLink[psAlarm->ulSourceHandle].usEquipment == 0 )
		sprintf( achSource, "%s", sDicoMDB.psDicoDvo[psAlarm->ulSourceHandle].aucName );
	else
	{
		if( DevioGetEquipmentName( sDicoMDB.psDicoLink[psAlarm->ulSourceHandle].usEquipment - 1, achEquipment ))
			sprintf( achSource, "%s%c%s", achEquipment, DEVIO_LONG_NAME_SEPARATION_CHAR, sDicoMDB.psDicoDvo[psAlarm->ulSourceHandle].aucName );
	}

	// prendre le totalisateur "infinite" pour les compteurs/chrono
	if( sDicoMDB.psDicoDvo[psAlarm->ulSourceHandle].usObjectType == DEVIO_DATA_COUNTER || 
		sDicoMDB.psDicoDvo[psAlarm->ulSourceHandle].usObjectType == DEVIO_DATA_CHRONOMETER )
		strcat( achSource, ".infinite" );

	if( psAlarm->sBoundInferior.shSignCompare == 0 && psAlarm->sBoundSuperior.shSignCompare == 0 )
	{
		// pas de bornes => source logique
		if( psAlarm->shOnStateAlarm == 0 )
			sprintf( pszEquation, "= NOT %s", achSource );
		else
			sprintf( pszEquation, "= %s", achSource );
	}
	else
	{
		CHAR achInferior[LEN_EQUATION + 1];
		CHAR achSuperior[LEN_EQUATION + 1];
		
		memset( &achInferior, 0, LEN_EQUATION + 1 );
		
		switch( psAlarm->sBoundInferior.shSignCompare )
		{
		case EQUAL:
			DevioVarAlarmEquationReconstitutionAnaMember( "==", psAlarm->sBoundInferior, achInferior );
			break;
		case DIFFERENT:
			DevioVarAlarmEquationReconstitutionAnaMember( "<>", psAlarm->sBoundInferior, achInferior );
			break;
		case INFORSUP_STRICT:
			DevioVarAlarmEquationReconstitutionAnaMember( "<", psAlarm->sBoundInferior, achInferior );
			break;
		case INFORSUP_EQUAL:
			DevioVarAlarmEquationReconstitutionAnaMember( "<=", psAlarm->sBoundInferior, achInferior );
			break;
		default:
			break;
		}

		memset( &achSuperior, 0, LEN_EQUATION + 1 );

		switch( psAlarm->sBoundSuperior.shSignCompare )
		{
		case EQUAL:
			DevioVarAlarmEquationReconstitutionAnaMember( "==", psAlarm->sBoundSuperior, achSuperior );
			break;
		case DIFFERENT:
			DevioVarAlarmEquationReconstitutionAnaMember( "<>", psAlarm->sBoundSuperior, achSuperior );
			break;
		case INFORSUP_STRICT:
			DevioVarAlarmEquationReconstitutionAnaMember( ">", psAlarm->sBoundSuperior, achSuperior );
			break;
		case INFORSUP_EQUAL:
			DevioVarAlarmEquationReconstitutionAnaMember( ">=", psAlarm->sBoundSuperior, achSuperior );
			break;
		default:
			break;
		}


		if( achInferior[0] != 0 && achSuperior[0] != 0 )
		{
			// 2 bornes analogiques
			CHAR achOperator[] = "AND"; // par defaut, le plus long
			if( psAlarm->usLogicalOperator == 2 )
			{
				strcpy( achOperator, "OR" );
				achOperator[2] = 0;
			}

			sprintf( pszEquation, "IF ( %s %s %s %s %s", achSource, achInferior, achOperator , achSource, achSuperior );
		}
		else if( achInferior[0] != 0 )
		{
			// 1 borne inférieure
			sprintf( pszEquation, "IF ( %s %s", achSource, achInferior );
		}
		else if( achSuperior[0] != 0 )
		{
			// 1 borne supérieure
			sprintf( pszEquation, "IF ( %s %s", achSource, achSuperior );
		}

		if( pszEquation[0] != 0 )
			strcat( pszEquation, " ) THEN = TRUE ELSE = FALSE ENDIF" );

	}
}
