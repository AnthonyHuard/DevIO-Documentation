//----------------------------------------------------------------------------
//    NOM DU FICHIER :
//       CltOpc.h
//
//    DESCRIPTION :
//			Fichier entete du source CltOpc.cpp
//
//    REFERENCES  :
//      
//----------------------------------------------------------------------------

#ifdef CLTOPC_EXPORTS
#define INTERFCLTOPC extern "C" __declspec(dllexport)
#else
#define INTERFCLTOPC  __declspec(dllimport)
#endif

// server type
#define SOCLT_BROWSE_SERVER_REG_DA10A	0x01
#define SOCLT_BROWSE_SERVER_CAT_DA10A	0x02
#define SOCLT_BROWSE_SERVER_CAT_DA20	0x04

#define SOCLT_BROWSE_SERVER_LOCAL_REMOTE_V10A ( SOCLT_BROWSE_SERVER_REG_DA10A | SOCLT_BROWSE_SERVER_CAT_DA10A )
#define SOCLT_BROWSE_SERVER_LOCAL_REMOTE_V20  ( SOCLT_BROWSE_SERVER_CAT_DA20 )
#define SOCLT_BROWSE_SERVER_LOCAL_REMOTE_ALL  ( SOCLT_BROWSE_SERVER_CAT_DA20 | SOCLT_BROWSE_SERVER_REG_DA10A )	

//_CAT_ : Local & Remote Srv


enum CodeRetour
{
	OPC_OK,
	OPC_ERR_READ,
	OPC_ERR_WRITE,
	OPC_ERR_GROUP,
	OPC_ERR_SERVER,
	OPC_ERR_CONNECT,
	OPC_ERR_BROWSE_SERVER,
	OPC_ERR_BROWSE_ITEM,
	OPC_ERR_FCTINIT,
	OPC_ERR_START,
	OPC_ERR_TYPEIO,
	OPC_ERR_STARTDATA
};


enum CodeState
{
	OPC_QUALITY_OK,
	OPC_QUALITY_ERR_OCCURRED,
	OPC_QUALITY_PARAM_INVALID,
	OPC_QUALITY_MEMORY,
	OPC_QUALITY_ITEM_NOTCONNECT,
	OPC_QUALITY_BAD_CONNECTION
};


enum OPCDEVIO_TypeIO
{
	OPCDEVIO_READ = 1,
	OPCDEVIO_WRITE,
	OPCDEVIO_READ_WRITE
};


enum OPCDEVIO_Objects		       
	{
	OPCDEVIO_DATA_BOOL = 1,		
	OPCDEVIO_DATA_BYTE,
	OPCDEVIO_DATA_CHAR,
	OPCDEVIO_DATA_USHORT,
	OPCDEVIO_DATA_SHORT,       
	OPCDEVIO_DATA_INT,
	OPCDEVIO_DATA_UINT,
	OPCDEVIO_DATA_ULONG,
	OPCDEVIO_DATA_LONG,
	OPCDEVIO_DATA_FLOAT,
	OPCDEVIO_DATA_DOUBLE,	
	OPCDEVIO_DATA_STRING,	
	OPCDEVIO_DATA_DAY_TIME,	// equipment time and day
	OPCDEVIO_DATA_ARRAY,		// array of I/O with same type
	OPCDEVIO_MAX_OBJECTS,
	OPCDEVIO_DATA_NULL
};


typedef struct s_OPCDevIoBuffer{
	// communication object type, in buffer : CHAR,INT..STRUCTURE
	USHORT	usObjectType;
	USHORT	usLengthMax;
	USHORT	usLength;
	PVOID	pvData;		
}_OPCDEVIO_BUFFER, *_POPCDEVIO_BUFFER;


typedef union u_OPCDEVIO_VALUE{
	BOOL			b;
	BYTE			by;
	CHAR			c;
	USHORT			us;
	SHORT			s;
	INT				i;
	UINT			ui;
	ULONG			ul;
	LONG			l;
	FLOAT			f;
	DOUBLE			d;
	FILETIME		fTime;
	_OPCDEVIO_BUFFER	sBuffer;	// For structures, array and file name...
}_OPCDEVIO_VALUE,	*_POPCDEVIO_VALUE;


typedef	 struct	  s_OPCINFOVAR{			
	USHORT  usAcces;					// synchrone assynchrone etc.....
	USHORT	usFormat;					// type de var (bool, int .....;)
	USHORT  usTypeES;

	CHAR	aucNomVar[MAX_PATH + 1];	//nom de la var
	CHAR	acNameGroup[MAX_PATH + 1];	//nom du grp
	CHAR	acNameServer[MAX_PATH + 1];		//nom du serveur

	DWORD   dwIntName;					// ID de la var au sens Softing
	ULONG	ulHandle;					// ID de la var fourni par le prog qui utilise ServOPC
    _OPCDEVIO_VALUE  sValueRead;		// valeur de la var
	USHORT	usState;					// Etat de la var (enum code etat)
	FILETIME fTime;

}OPCINFOVAR, *POPCINFOVAR;


typedef struct s_OPC_SERVER{
	CHAR	acRemoteAdr[MAX_PATH + 1];				//ADr de la machine distante
	ULONG	ulServerVersion;					//version du srv pour recherche (envoi)
	CHAR	acNameServer2Connect[MAX_PATH + 1];		//Nom du srv a connecter (envoi)
	ULONG	ulTimeRefresh;						//tmps du rafraichissement (envoi)
	CHAR	acNameGroup[MAX_PATH + 1];				//Nom du group 
}OPCSERVER;


typedef struct s_OPC_ITEM{
	CHAR acNameItem2ReadWrite[MAX_PATH + 1];	//Nom de l'item a lire & ecrire	
	CHAR acValueItem2Write[MAX_PATH + 1];		//Valeur de l'item pour ecriture
	_OPCDEVIO_VALUE  sValue2Write;
}OPCITEM, *POPCITEM;


typedef	 struct	  s_OPCINIT{			
	CHAR	acNameClient[MAX_PATH + 1];		// nom du client
}OPCINIT;

// struture d'informations pour le serveur OPC
typedef struct _OPCEquipContext
{
	_DEVIO_OBJECT_HANDLE hHandle;
	BOOL   bConnect;
	CHAR acNameServer2Connect[MAX_PATH + 1];
}OPC_EQUIP_CONTEXT,*P_OPC_EQUIP_CONTEXT;

typedef struct s_OPCBROWSE{
   CHAR	    acNameToBrowse[MAX_PATH + 1];
   CHAR	    acPath[MAX_PATH + 1];
   BOOL		bItem;
   LPARAM   lParam;
}OPC_BROWSE, *P_OPC_BROWSE;

// Proto de la fct CallBack
typedef VOID (*POPCREADCALLBACK) (OPCINFOVAR sOPCInfoVar);

//----------------------------------------------------------------------------
// Fonctions Exportees
//----------------------------------------------------------------------------

INTERFCLTOPC USHORT OPCClientInit(POPCREADCALLBACK pfctReadCallBack);
INTERFCLTOPC USHORT OPCClientBrowseServer( OPCSERVER sOPCSERVER, PUSHORT pusNbrOPCSERVER, SAFEARRAY **ppsaServer );
INTERFCLTOPC BOOL OPCClientServerIsConnect(CHAR acServerIsConnect[]);
INTERFCLTOPC USHORT OPCClientConnect(OPCSERVER sOpcServer);
//INTERFCLTOPC VOID RemoteServer(PCHAR pcAdrEqui);
INTERFCLTOPC USHORT OPCClientBrowseItem(PCHAR pacNameOpcGroups[], PCHAR pacNameOpcItems[], PUSHORT pusMaxSizeGroups, PUSHORT pusMaxSizeItems);
INTERFCLTOPC USHORT OPCClientBrowse(P_OPC_BROWSE pstOpcBrowse, PUSHORT pusMaxGrpsItems, PCHAR pcSepar, SAFEARRAY  **ppsaPath, SAFEARRAY **ppsaName, SAFEARRAY **ppsaItem, SAFEARRAY **ppsaParam );
INTERFCLTOPC USHORT OPCClientRead(OPCITEM sOpcItem, POPCINFOVAR sOpcInfoVar);
INTERFCLTOPC USHORT OPCClientWrite(OPCITEM sOpcItem, POPCINFOVAR psOpcInfoVar);
INTERFCLTOPC VOID OPCClientDisconnect();
INTERFCLTOPC VOID OPCClientClose();
INTERFCLTOPC USHORT OPCClientGetIdentity (OPCITEM sOpcItem, POPCINFOVAR psOpcInfoVar);
