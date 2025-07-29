//----------------------------------------------------------------------------
//    NOM DU FICHIER :
//       DevioOPCServer.h
//
//    DESCRIPTION :
//			Fichier entete du source ServOpc.cpp
//
//    REFERENCES  :
//       Technilog Gif-sur-Yvette.
//          B.Greco - 23/05/2002 Création.
//----------------------------------------------------------------------------

#ifndef _H_DEVIOOPCSERVER_H_
#define _H_DEVIOOPCSERVER_H_

#ifdef SERVOPC_EXPORTS
#define INTERFSERVOPC extern "C" __declspec(dllexport)
#else
#define INTERFSERVOPC // __declspec(dllimport)
#endif

#include "DevIO.h"

#define OPCDEVIO_LEN_OBJECT_NAME 50
#define MAX_CAR_STRING 256
#define CHAINE_VIDE ""
//Modif CF 25/10/04
#define OPC_COMMON_NAME "OPCServer"
#define MEMSHAREOPC	"SHAREOPC"
//----------------------------------------------------------------------------
// Enum 
//----------------------------------------------------------------------------
enum CodeRetour
{
	OPC_OK,
	OPC_ERR_MEM,
	OPC_ERR_TYPE,
	OPC_ERR_ACCES,
	OPC_ERR_FORMAT,
	OPC_ERR_VAR_NON_CONFIG,
	OPC_ERR_LNGNOMVAR,
	OPC_ERR_VAREXISTE,
	OPC_ERR_LNGSTRING,
	OPC_ERR_MNEMOETAT,
	OPC_ERR_VERSION,
	OPC_ERR_DESCRIPTION,
	OPC_ERR_NOMSERVEUR,
	OPC_ERR_FCTINIT,
	OPC_ERR_FCTREGISTER,
	OPC_ERR_START,
	OPC_ERR_SYSTEM,
	OPC_ERR_CNX,
	OPC_ERR_LOAD,
	OPC_ERR_END
};

enum CodeEtat
{
	OPCDEVIO_QUALITY_BAD,
	OPCDEVIO_QUALITY_UNCERTAIN,
	OPCDEVIO_QUALITY_GOOD,      
	OPCDEVIO_QUALITY_CONFIG_ERROR,
	OPCDEVIO_QUALITY_NOT_CONNECTED,
	OPCDEVIO_QUALITY_DEVICE_FAILURE,
	OPCDEVIO_QUALITY_SENSOR_FAILURE,
	OPCDEVIO_QUALITY_LAST_KNOWN,
	OPCDEVIO_QUALITY_COMM_FAILURE,
	OPCDEVIO_QUALITY_OUT_OF_SERVICE,
	OPCDEVIO_QUALITY_LAST_USABLE,
	OPCDEVIO_QUALITY_SENSOR_CAL,
	OPCDEVIO_QUALITY_EGU_EXCEEDED,
	OPCDEVIO_QUALITY_SUB_NORMAL,   
	OPCDEVIO_QUALITY_LOCAL_OVERRIDE  
};
enum OPCDEVIO_Objects		       
	{
	OPCDEVIO_DATA_BOOL,		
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
	OPCDEVIO_MAX_OBJECTS        
};
// Objects acces
enum	e_OPCDEVIO_Access	 
	{
	OPCDEVIO_SYNCHRONE,
	OPCDEVIO_MAX_ACCESS
	};

enum e_OPCDEVIO_IOType{
	OPCDEVIO_INPUT,
	OPCDEVIO_OUTPUT,
	OPCDEVIO_INPUT_OUTPUT,
	OPCDEVIO_MAX_IOTYPE
};

enum e_OPCDEVIO_Event_Severity{
	OPCDEVIO_SEVERITY_MIN = 1,
	OPCDEVIO_SEVERITY_LOW = 100,
	OPCDEVIO_SEVERITY_MEDIUM_LOW = 300,
	OPCDEVIO_SEVERITY_MEDIUM = 500,
	OPCDEVIO_SEVERITY_MEDIUM_HIGH = 700,
	OPCDEVIO_SEVERITY_HIGH = 900,
	OPCDEVIO_SEVERITY_MAX = 1000
};

#pragma pack(1)
typedef struct s_OPCDevIoBuffer{
	// communication object type, in buffer : CHAR,INT..STRUCTURE
	USHORT	usObjectType;
	USHORT	usLengthMax;
	USHORT	usLength;
	PVOID	pvData;		
}_OPCDEVIO_BUFFER, *_POPCDEVIO_BUFFER;
#pragma pack()


#pragma pack(1)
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
	//CHAR			ch[MAX_CAR_STRING];
	FILETIME		fTime;
	_OPCDEVIO_BUFFER	sBuffer;	// For structures, array and file name...
}_OPCDEVIO_VALUE,	*_POPCDEVIO_VALUE	;
#pragma pack()

typedef	 struct	  s_OPCEVENT{			
	CHAR	aucNomVar[MAX_PATH+1]; // nom de la var sur laquelle l'événement est rattaché
	CHAR	aucChemin[MAX_PATH+1]; // chemin complet de la var 
									// Ex : <Equipment:Eq1:Bloc:Bloc1>.
	ULONG	ulHandle;		// ID de la var fourni par le prog qui utilise ServOPC
	FILETIME fTime;
	enum e_OPCDEVIO_Event_Severity severity;
	CHAR	*pcMessage;
	int		iNbValeurs;				// Nombre de valeurs associées à l'événement
	BYTE	*pbyFormats;				// les types des différentes valeurs associées à l'événement (bool, int .....;)
    _OPCDEVIO_VALUE  *pValeurs;		// les valeurs associées à l'événement
}OPCEVENT,	FAR *POPCEVENT;

typedef	 struct	  s_OPCINFOVAR{			
	int		iType ;		    // type d'acces (R,W,RW)
	int		iAcces;			// synchrone assynchrone etc.....
	int		iFormat;		// type de var (bool, int .....;)
	int		iTypeDevIO;

	CHAR	aucNomVar[MAX_PATH+1]; // nom de la var
	DWORD   dwIntName;		// ID de la var au sens Softing
	ULONG	ulHandle;		// ID de la var fourni par le prog qui utilise ServOPC
    _OPCDEVIO_VALUE  Valeur;			// valeur de la var
	USHORT	usEtat;		// Etat de la var
	FILETIME fTime;
	CHAR	aucChemin[MAX_PATH+1]; // chemin complet de la var 
									// Ex : <Equipment:Eq1:Bloc:Bloc1>.
	BOOL	bHisto;
	BOOL	bAlarmLB;
	BOOL	bAlarmUB;
	union {
		UCHAR aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
		UCHAR aucAddress[DEVIO_LEN_ADDRESS+1];
	};
	UCHAR	aucEquipmentParameters[DEVIO_LEN_PARAMETERS + 1];
	UCHAR	aucParameters[DEVIO_LEN_OBJECT_PARAMETERS + 1];
	ULONG64 ulClients;
	BOOL	bTypeArrayChar;
	ULONG	ulPeriodicity;
	double  dAlarmLowerBound;
	double	dAlarmUpperBound;
	USHORT	usTypeRecord;
	USHORT	usFamily;
	BOOL	bHistoValue;
}OPCINFOVAR,	FAR *POPCINFOVAR;

//@@@ typedef USHORT    (*PFCTECROPC)	 (ULONG ulIndice);  
typedef USHORT    (*PFCTECROPC)	 (POPCINFOVAR pInfoVar, BOOL bNoEvents);  
typedef USHORT    (*PFCTSETPOLLINGOPC)	 (POPCINFOVAR pInfoVar, ULONG ulPeriodicity);
typedef USHORT    (*PFCTSETBOUNDOPC)	 (POPCINFOVAR pInfoVar, BOOL bLowerBound, DOUBLE dValue);

typedef	 struct	  s_OPCINIT{			
	CHAR	achNomServeur[MAX_PATH]; // nom du serveur
	CHAR	achVersion[MAX_PATH]; // version
	CHAR	achDescription[MAX_PATH]; // description
	PFCTECROPC	pFctEcrOPC;			// nom de la fct appele en callback par la DLL 
	PFCTSETPOLLINGOPC pFctSetPollingOpc;
	PFCTSETBOUNDOPC pFctSetBoundOpc;
	BOOL	bWriteSameValue; // Ajout CF 30/05/07  pour forcer l'écriture OPC des valeurs identiques d'une donnée
							 // Exemple : un niveau qui ne bouge pas pendant toute d'une journée et que le serveur acquiert toutes les heures
							 // le serveur va forcer l'écriture en OPC, chaque heure, en jouant sur la qualité de la donnée (Flip/flop OPC_QUALITY_GOOD/OPC_QUALITY_GOOD
	USHORT	usGUIDIndex;
	BOOL	bPolling;
	CHAR	achPathBin[MAX_PATH];
	CHAR	achServerModule[MAX_PATH];
	CHAR	achServerAddress[MAX_PATH];
	CHAR    achOpcService[MAX_PATH];
	INT		iServerIpPort;
	CHAR	achPathBase[MAX_PATH+1];
	BOOL	bOPCLocalTime;
	BOOL	bHisto;
	BOOL	bQueuedHisto;
	USHORT	usLogging;
	USHORT	usOPCStop;
}OPCINIT,	FAR *POPCINIT;

/*
typedef struct _CmpInit{
	PFCTECROPC	pFctEcrOPC;
	}CMPINIT,*PCMPINIT;
*/

#define OPC_PROP_FIRST_PROPERTY		5001
typedef enum e_OPC_PROPERTY_ID {
	OPC_PROP_ADDRESS = OPC_PROP_FIRST_PROPERTY,
	OPC_PROP_IS_HISTORY,
	OPC_PROP_PERIODICITY,
	OPC_PROP_ALARM_LOWER_BOUND,
	OPC_PROP_ALARM_UPPER_BOUND,
	OPC_PROP_LAST_PROPERTY
} OPC_PROPERTY_ID;

#define SEM_DEVIO_OPC_SERVER "SemDevioOPCServer"

typedef struct
	{
	USHORT		   usNbrOPCStart;
	}OPCSTARTED, *POPCSTARTED;

#define CH_SEPARATEUR_NOEUD ":"
//----------------------------------------------------------------------------
// Fonctions Exportees
//----------------------------------------------------------------------------
#ifdef SERVOPC_EXPORTS
INTERFSERVOPC int OPCInitServer(OPCINIT sInit);
INTERFSERVOPC int OPCCreateVar(OPCINFOVAR sInfoVar, PULONG pulIndInfoVar);
INTERFSERVOPC int OPCRemoveVar(OPCINFOVAR sInfoVar);
INTERFSERVOPC int OPCStartServer();
INTERFSERVOPC int OPCRemoveAllVar();
INTERFSERVOPC int OPCWriteVar(OPCINFOVAR sInfoVar, ULONG ulIndice);
INTERFSERVOPC int OPCWriteBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName);
INTERFSERVOPC int OPCSendEvent(OPCEVENT sEvent, ULONG ulIndice);
INTERFSERVOPC int OPCStopServer();
#else
INTERFSERVOPC int OPCInitServer(OPCINIT sInit);
INTERFSERVOPC int OPCCreateVar2(ULONGLONG iaModules, OPCINFOVAR sInfoVar, PULONG pulIndInfoVar);
INTERFSERVOPC int OPCRemoveVar2(ULONGLONG iaModules, OPCINFOVAR sInfoVar);
INTERFSERVOPC int OPCStartServer();
INTERFSERVOPC int OPCRemoveAllVar();
INTERFSERVOPC int OPCWriteVar2(ULONGLONG iaModules, OPCINFOVAR sInfoVar, ULONG ulIndice);
INTERFSERVOPC int OPCWriteBloc2(ULONGLONG iaModules, BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName);
INTERFSERVOPC int OPCSendEvent2(ULONGLONG iaModules, OPCEVENT sEvent, ULONG ulIndice);
INTERFSERVOPC int OPCStopServer();

#define OPCCreateVar(sInfoVar, pulIndInfoVar) OPCCreateVar2(DEVIO_IA_ALL, sInfoVar, pulIndInfoVar)
#define OPCRemoveVar(sInfoVar) OPCRemoveVar2(DEVIO_IA_ALL, sInfoVar)
#define OPCWriteVar(sInfoVar, ulIndice) OPCWriteVar2(DEVIO_IA_ALL, sInfoVar, ulIndice)
#define OPCWriteBloc(end, pszEquipmentName, pszBlocName) OPCWriteBloc2(DEVIO_IA_ALL, end, pszEquipmentName, pszBlocName)
#define OPCSendEvent(sEvent, ulIndice) OPCSendEvent2(DEVIO_IA_ALL, sEvent, ulIndice)
#endif

#endif // _H_DEVIOOPCSERVER_H_
