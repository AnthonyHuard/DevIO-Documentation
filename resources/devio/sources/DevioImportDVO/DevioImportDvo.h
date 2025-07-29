

#ifndef _DEVIOIMPORTDVO_H
	#define _DEVIOIMPORTDVO_H

#if !defined(_DEVIOIMPORTDVO_)
	#ifdef _DEVIOIMPORTDVO_DLL
		#define DEVIOIMPORTDVO
	#else
		#define DEVIOIMPORTDVO __declspec(dllimport) /* Fonctions importées */
	#endif
#else
    #define 	DEVIOIMPORTDVO __declspec(dllexport) /* Fonctions exportées */
#endif



//#define CONNECTION_STRING "Provider=Microsoft.Jet.OLEDB.4.0;Data Source=%s\\%s;"
#define CONNECTION_STRING "Provider=Microsoft.Jet.OLEDB.4.0;Data Source=%s\\%s;User Id=admin;Password=;"

#define MNEMO_DEL_DICO	"##"
#define ID_MDB_IC_NULL	1

#define ID_NULL_ENTITY_DVO	0

#define LEN_EQUATION 3096 // comme le compilateur

#define LEN_TABLENAME	20
#define LEN_FIELDNAME	20

#define TYPESTART_HOT	0
#define TYPESTART_COLD	1
#define TYPESTART_VALUE	2


#define REQUEST_TABLE_DELETE_ALL	"DELETE * FROM %s"
#define REQUEST_TRUNCATE_TABLE		"TRUNCATE TABLE %s"

#define DEVIO_IMPORT_REPORT_FILE "DevioImportDvo.log"

enum e_BOUND_COMPARISON
{
	EQUAL,
	DIFFERENT,
	INFORSUP_STRICT,
	INFORSUP_EQUAL
};

typedef struct _DevioImportDvoContext
{
	BOOL	bPtrConnection;
	BOOL	bPtrRecordset;
	BOOL	bDBConnect;
	BOOL	bRecordsetOpen;
	CHAR	achPathDB[MAX_PATH + 1];
} S_IMPORTDVO_CONTEXT, *PS_IMPORTDVO_CONTEXT;

typedef struct _DevioImportDvoReport
{
	FILE*	pFile;
	CHAR	achFile[MAX_PATH + 1];
	CHAR	achMessage[2 * MAX_PATH + 1];
} S_DEVIO_IMPORT_REPORT, *PS_DEVIO_IMPORT_REPORT;

extern S_DEVIO_IMPORT_REPORT sReportDvo;


enum e_DEVIO_IMPORT_DVO_ORDER
{
	ORDER_FIRST,
	ORDER_BOARD,
	ORDER_IC,
	ORDER_IE,
	ORDER_PC,
	ORDER_CHANNEL,
	ORDER_PC_2, // PC avec lien IC
	ORDER_EQUIPMENT,
	ORDER_BLOC,
	ORDER_BOOL,
	ORDER_BYTE,
	ORDER_UCHAR,
	ORDER_CHAR,
	ORDER_USHORT,
	ORDER_SHORT,
	ORDER_UINT,
	ORDER_INT,
	ORDER_ULONG,
	ORDER_LONG,
	ORDER_FLOAT,
	ORDER_DOUBLE,
	ORDER_ARRAY,
	ORDER_STRING,
	ORDER_DAY_TIME,
	ORDER_FILE,
	ORDER_HISTORICAL,
	ORDER_LINK_HISTORICAL,
	ORDER_PHYSICAL,
	ORDER_LOGICAL,
	ORDER_COUNTER,
	ORDER_CHRONOMETER,
	ORDER_GROUP,
	ORDER_LINK_GROUP,
	ORDER_CONTEXT,
	ORDER_LINK_CONTEXT,
	ORDER_TASK,
	ORDER_CONNECTION,
	ORDER_ACQUISITION,
	ORDER_TRIGGER,
	ORDER_INHIB,
	ORDER_ALARM,
	ORDER_ROUTE_DATA,
	ORDER_ROUTE_FILE,
	ORDER_ROUTE_LOG,
	ORDER_ROUTE_ANA,
	ORDER_ROUTE_ALARM,
	ORDER_SNMP,
	ORDER_OPTION,
	ORDER_ARG,
	ORDER_MAX
};

typedef struct _DevioEntityParameters
{
	USHORT	usOrder;
	USHORT	usType;
	USHORT	usSizeofStruct;
	ULONG	ulElements;
	BOOL	bTruncate;
	BOOL	bEraseTable;
	BOOL	bDictionnary;
	CHAR	achTable[LEN_TABLENAME + 1];
	CHAR	achFileName[MAX_PATH + 1];
} S_ENTITY_PARAMETERS, *PS_ENTITY_PARAMETERS, S_DEVIO_DVO_DB, *PS_DEVIO_DVO_DB;

typedef struct _DevioDicoLink
{
	ULONG	ulInternalID;
	USHORT	usEquipment;
	USHORT	usBloc;
	BOOL	bSNMP;
	BOOL	bDone;
} S_DEVIO_DICO_LINK, *PS_DEVIO_DICO_LINK;

typedef struct _DevioDescription
{
	CHAR	achDescription[DEVIO_LEN_OBJECT_DESCRIPTION];
} S_DEVIO_DESCRIPTION, *PS_DEVIO_DESCRIPTION;

typedef struct _DevioDicoMDB
{
	ULONG						ulNumRecords;
	_PDEVIO_RECORD_DICTIONNARY	psDicoDvo;
	PS_DEVIO_DICO_LINK			psDicoLink;
	PS_DEVIO_DESCRIPTION		psDicoDescription;
	_PDEVIO_ID					psDevioID;
} S_DEVIO_DICO_MDB, *PS_DEVIO_DICO_MDB;

typedef struct _DevioDicoType
{
	ULONG	ulNumRecords;
	PULONG	pulHandle;
} S_DEVIO_DICO_TYPE, *PS_DEVIO_DICO_TYPE;

typedef struct _DevioListIndex
{
	BOOL	bMultiple;
	ULONG	ulIndex;
} S_DEVIO_LIST_INDEX, *PS_DEVIO_LIST_INDEX;

typedef struct _DevioICIndexPC
{
	ULONG	ulNumRecords;
	PUSHORT	pusICIndexMDB;
} S_DEVIO_ICPC, *PS_DEVIO_ICPC;

typedef struct _DevioClientFlags
{
	BOOL	bOPC;
	BOOL	bDDE;
	BOOL	bSNMP;
	BOOL	bLOG;
	UCHAR	ucStartType;
} S_CLIENT_FLAGS, *PS_CLIENT_FLAGS;

typedef struct _DevioObjectLinkMDB
{
	CHAR	achSourceType[LEN_FIELDNAME + 1];
	CHAR	achSourceID[LEN_FIELDNAME + 1];
	CHAR	achDestinationType[LEN_FIELDNAME + 1];
	CHAR	achDestinationID[LEN_FIELDNAME + 1];
	CHAR	achTableID[LEN_FIELDNAME + 1];
	CHAR	achSourceMnemo[LEN_FIELDNAME + 1];
	CHAR	achDestinationMnemo[LEN_FIELDNAME + 1];
} S_DEVIO_OBJECT_LINK_MDB, *PS_DEVIO_OBJECT_LINK_MDB;


#define DEVIO_DB_FILE_STARTARG	"ServerStartArg.txt"
#define DEVIO_DB_FILE_FICSNMP	"ficsnmp.txt"

#define CLE_MIB_OID				"MIB_OID="
#define CLE_OBJECT_OID			"OBJECT_OID="
#define CLE_OBJECT_VAL			"OBJECT_VAL="
#define CLE_OBJECT_TYPE			"OBJECT_TYPE="
#define CLE_OBJECT_DESC			"OBJECT_DESC="
#define DEF_OID_ROOT			".1.3.6.1.4.1"

#define SEP_SNMP_ADDRESS	"."
#define CHAR_OBJECT_MNEMO_START	'['
#define CHAR_OBJECT_MNEMO_END	']'

enum eDevioKeyObjectSNMP
{
	KEY_SNMP_MNEMO,
	KEY_SNMP_OID,
	KEY_SNMP_ASN,
	KEY_SNMP_VAL,
	KEY_SNMP_DESC,
	KEY_SNMP_SEP,
	KEY_SNMP_MAX
};

typedef struct _DevioObjectSnmp
{
	CHAR	achOID[MAX_PATH + 1];
	CHAR	achMnemo[DEVIO_LEN_OBJECT_NAME + 1];
	USHORT	usType;
	CHAR	achAddress[MAX_PATH + 1];
	CHAR	achAddressEquipment[MAX_PATH + 1];
	ULONG	ulIndexEquipent;
} S_DEVIO_OBJECT_SNMP, *PS_DEVIO_OBJECT_SNMP;

typedef struct _DevioTableSNMP
{
	ULONG					ulRecords;
	PS_DEVIO_OBJECT_SNMP	psObjectSNMP;
} S_DEVIO_TABLE_SNMP, *PS_DEVIO_TABLE_SNMP;


enum eDevioArgID
{
    ARGID_NO_DDE = 1,
    ARGID_NO_SNMP,
    ARGID_NO_ARCHIVE,
    ARGID_NO_OPC,
    ARGID_NO_GROUP_OPC,
    ARGID_OPCSH,
    ARGID_LONGNAME,
    ARGID_SIMUL,
    ARGID_WD,
    ARGID_IEFLUX,
    ARGID_DBSAVE,
    ARGID_NO_PERIODIC,
    ARGID_ALL_PERIODIC,
    ARGID_SINGLEWRITE,
    ARGID_NO_INTERPRETER,
    ARGID_NO_ITPALLMIN,
    ARGID_NO_TOTMIN,
    ARGID_CHRONO,
    ARGID_CNXALL,
	ARGIG_PORTCMD,
	ARGID_MAX
};

#define ARGID_FIRST ARGID_NO_DDE
#define SEP_ARGUMENT	" "
#define LEN_ARGUMENT	255

#define DEVIO_ARG_HOT			"-DEVIO_START_HOT"
#define DEVIO_ARG_COLD			"-DEVIO_START_COLD"
#define DEVIO_ARG_DEFAULT		"-DEVIO_START_DEFAULT"
#define DEVIO_ARG_CONFIG		"-DEVIO_START_CONFIGURATION"
#define DEVIO_ARG_SERVER		"-Server"
#define DEVIO_ARG_SERVICE_ALL	"-S"
#define DEVIO_ARG_SERVICE_ONE	"-s"

enum eDevioStart
{
	START_HOT = 1,
	START_COLD,
	START_DEFAULT,
	START_CONFIG
};


typedef struct _DevioArgOptions
{
	CHAR	achArgument[LEN_ARGUMENT + 1];
	BOOL	bUsed;
} S_DEVIO_ARG_OPTIONS, *PS_DEVIO_ARG_OPTIONS;

typedef struct _DevioStartArg
{
	USHORT	usRecords;
	PS_DEVIO_ARG_OPTIONS psOption;	
} S_DEVIO_START_ARG, *PS_DEVIO_START_ARG;

typedef struct _DevioExploitOption
{
	USHORT		usArgID;
	CHAR		achArg[DEVIO_LEN_OBJECT_NAME + 1];
	BOOL		bLogic;
	BOOL		bCheck;
	USHORT		usParam;
	CHAR		achValue[DEVIO_LEN_OBJECT_NAME + 1];
} S_DEVIO_EXPLOIT_OPTION, *PS_DEVIO_EXPLOIT_OPTION;

typedef struct _DevioExploitServer
{
	USHORT	usStart;
	CHAR	achArguments[DEVIO_LEN_ARGUMENTS + 1];
	CHAR	achServer[DEVIO_NAME_LAYER + 1];
	CHAR	achMibOID[DEVIO_LEN_ARGUMENTS + 1];
	ULONG	ulCountSnmp;
	USHORT	usService;
	CHAR	achInterface[DEVIO_LEN_ARGUMENTS + 1];
} S_DEVIO_EXPLOIT_SERVER, *PS_DEVIO_EXPLOIT_SERVER;




// entree de la DLL
extern DEVIOIMPORTDVO LONG CDevioImportDvoMain( PSZ pszPathDB, PSZ pszFileDB, BOOL bReport );
extern long DevioImportDvoMain( PSZ pszPathDB, PSZ pszFileDB, BOOL bReport );


// DevioReadDvo
extern BOOL DevioReadDvoDictionnary( VOID );
extern BOOL DevioReadDvoDescription( VOID );
extern BOOL DevioReadDvoEntity( PS_ENTITY_PARAMETERS psEntityParameters );
extern BOOL DevioReadDvoBloc( PS_ENTITY_PARAMETERS psEntityParameters );
extern BOOL DevioReadDvoBlocElements( VOID );
extern BOOL DevioReadPsdEquation( PSZ pszEquation, PUCHAR pucEquipment, PUCHAR pucMnemo, PSZ pszTypeIO );
extern BOOL DevioReadPsdEquation( PSZ pszEquation, PCHAR pchEquipment, PUCHAR pucMnemo, PSZ pszTypeIO );
extern BOOL DevioReadFicSNMP( PSZ pszMibOid, PULONG pulOidMax );
extern BOOL DevioReadStartArg( PS_DEVIO_EXPLOIT_SERVER psExploitServer );

// DevioUtilDB
extern VOID DevioGetClientFlags( ULONG ulClient, PS_CLIENT_FLAGS psClientFlags );
extern _DEVIO_OBJECT_HANDLE DevioMDBCommonParameters( USHORT usType, ULONG ulIndex, _PDEVIO_PSTRUCT psEntity, PS_CLIENT_FLAGS psClientFlags );
extern BOOL DevioControlExistence( USHORT usType, USHORT usNumType, BOOL bUnsignifiant );
extern BOOL DevioCheckElementBlocExist( _PDEVIO_ELT_BLOC psElement);
extern USHORT DevioIndexICPC( USHORT usPC );
extern VOID DevioObjectLinkParameters( PS_ENTITY_PARAMETERS psEntityParameters, PS_DEVIO_OBJECT_LINK_MDB psObjectLink);
extern VOID DevioImportReport( PSZ pszLog );
extern BOOL DevioTruncateTable( PSZ pszTable, BOOL bErase );
extern BOOL DevioEntityParameters( e_DEVIO_IMPORT_DVO_ORDER usOrder, PS_ENTITY_PARAMETERS psEntityParameters );
extern BOOL DevioAllocDicoExtension( ULONG ulNumber );
extern VOID DevioStringReplace( PCHAR pString, PSZ pszReplace );
extern VOID DevioStringReplace( PUCHAR pString, PSZ pszReplace );
extern BOOL DevioDictionnaryGetLongName( );
extern BOOL DevioUpdateDictionnaryEquation( );
extern VOID DevioVarAlarmEquationReconstitution( PSZ pszEquation, _PDEVIO_ALARM_DATA psAlarm );

// DevioManageDB
extern BOOL DevioDBExecute (PSZ pszRequest, LONG Options);
extern BOOL DevioDBInitialise( PSZ pszPathDB, PSZ pszFileDB );
extern VOID DevioDBUninitialise( VOID );

// DevioUpdateMDB
extern BOOL DevioMDBUpdateEntity( PS_ENTITY_PARAMETERS psEntityParameters, ULONG ulIndex, _PDEVIO_PSTRUCT psEntity );
extern BOOL DevioMDBUpdateSnmp( ULONG ulIndexSnmp, PS_DEVIO_TABLE_SNMP psTableSnmp);
extern BOOL DevioMDBUpdateExploitOption( eDevioArgID eArgID, PS_DEVIO_START_ARG sStartArg );
extern BOOL DevioMDBUpdateExploitServer( PS_DEVIO_EXPLOIT_SERVER psExploitServer );


#endif