//----------------------------------------------------------------------------
//    NOM DU FICHIER :
//       DevioDDEServer.h
//
//    DESCRIPTION :
//			Fichier entete du serveur DDE
//
//    REFERENCES  :
//       Technilog Gif-sur-Yvette.
//          B.Greco - 04/07/2002 Création.
//----------------------------------------------------------------------------

#ifdef SERVDDE_EXPORTS
#define INTERFSERVDDE extern __declspec(dllexport)
#else
#define INTERFSERVDDE  __declspec(dllimport)
#endif
/*
#define DDEDEVIO_LEN_OBJECT_NAME 50
#define MAX_CAR_STRING 256
#define CHAINE_VIDE ""
//----------------------------------------------------------------------------
// Enum 
//----------------------------------------------------------------------------
enum CodeRetourDDE
{
	DDE_OK,
	DDE_ERR_MEM,
	DDE_ERR_TYPE,
	DDE_ERR_ACCES,
	DDE_ERR_FORMAT,
	DDE_ERR_VAR_NON_CONFIG,
	DDE_ERR_LNGNOMVAR,
	DDE_ERR_VAREXISTE,
	DDE_ERR_LNGSTRING,
	DDE_ERR_MNEMOETAT,
	DDE_ERR_VERSION,
	DDE_ERR_DESCRIPTION,
	DDE_ERR_NOMSERVEUR,
	DDE_ERR_FCTINIT,
	DDE_ERR_FCTREGISTER,
	DDE_ERR_START,
	DDE_ERR_END
};

enum DDEDEVIO_Objects		       
	{
	DDEDEVIO_DATA_BOOL,		
	DDEDEVIO_DATA_BYTE,
	DDEDEVIO_DATA_CHAR,
	DDEDEVIO_DATA_USHORT,
	DDEDEVIO_DATA_SHORT,       
	DDEDEVIO_DATA_INT,
	DDEDEVIO_DATA_UINT,
	DDEDEVIO_DATA_ULONG,
	DDEDEVIO_DATA_LONG,
	DDEDEVIO_DATA_FLOAT,
	DDEDEVIO_DATA_DOUBLE,	
	DDEDEVIO_DATA_STRING,	
	DDEDEVIO_DATA_DAY_TIME,	// equipment time and day
	DDEDEVIO_MAX_OBJECTS        
};
// Objects acces
enum	e_DDEDEVIO_Access	 
	{
	DDEDEVIO_SYNCHRONE,
	DDEDEVIO_MAX_ACCESS
	};

enum e_DDEDEVIO_IOType{
	DDEDEVIO_INPUT,
	DDEDEVIO_OUTPUT,
	DDEDEVIO_INPUT_OUTPUT,
	DDEDEVIO_MAX_IOTYPE
};


typedef struct s_DDEDevIoBuffer{
	// communication object type, in buffer : CHAR,INT..STRUCTURE
	USHORT	usObjectType;
	USHORT	usLengthMax;
	USHORT	usLength;
	PVOID	pvData;		
}_DDEDEVIO_BUFFER, *_PDDEDEVIO_BUFFER;


#pragma pack(1)
typedef union u_DDEDEVIO_VALUE{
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
	CHAR			ch[MAX_CAR_STRING];
	FILETIME		fTime;
	_DDEDEVIO_BUFFER	sBuffer;	// For structures, array and file name...
}_DDEDEVIO_VALUE,	*_PDDEDEVIO_VALUE	;
#pragma pack()

typedef	 struct	  s_DDEINFOVAR{			
	int		iType ;		    // type d'acces (R,W,RW)
	int		iAcces;			// synchrone assynchrone etc.....
	int		iFormat;		// type de var (bool, int .....;)
	CHAR	aucNomVar[OPCDEVIO_LEN_OBJECT_NAME+1]; // nom de la var Max 50 caract.
	DWORD   dwIntName;		// ID de la var au sens Softing
	ULONG	ulHandle;		// ID de la var fourni par le prog qui utilise ServOPC
    _OPCDEVIO_VALUE  Valeur;			// valeur de la var
	USHORT	usEtat;		// Etat de la var
	FILETIME fTime;

}DDEINFOVAR,	FAR *PDDEINFOVAR;

typedef USHORT    (*PFCTECRDDE)	 (ULONG ulIndice);  
  
typedef	 struct	  s_DDEINIT{			
	CHAR	achNomServeur[MAX_PATH]; // nom du serveur
	CHAR	achVersion[MAX_PATH]; // version
	CHAR	achDescription[MAX_PATH]; // description
	PFCTECROPC	pFctEcrOPC;			// nom de la fct appele en callback par la DLL 
}DDEINIT,	FAR *PDDEINIT;

//----------------------------------------------------------------------------
// Fonctions Exportees
//----------------------------------------------------------------------------
INTERFSERVDDE int DDEInitServer(DDEINIT sInit);
INTERFSERVDDE int DDECreateVar(DDEINFOVAR sInfoVar, PULONG pulIndInfoVar);

INTERFSERVDDE int DDEStartServer();
//INTERFSERVDDE int OPCRemoveAllVar();
INTERFSERVDDE int DDEReadVar(PDDEINFOVAR psVar, ULONG ulIndice);
INTERFSERVDDE int DDEWriteVar(DDEINFOVAR sInfoVar, ULONG ulIndice);
//INTERFSERVDDE int OPCStopServer();
*/

#define DDEDEVIO_LEN_OBJECT_NAME 50
#define MAX_CAR_STRING 256
#define CHAINE_VIDE ""

enum CodeEtatDDE
{
	DDEDEVIO_QUALITY_GOOD,      
	DDEDEVIO_QUALITY_BAD
};

// Objects acces
enum	e_DDEDEVIO_Access	 
	{
	DDEDEVIO_SYNCHRONE,
	DDEDEVIO_MAX_ACCESS
	};

enum e_DDEDEVIO_IOType{
	DDEDEVIO_INPUT_OUTPUT,
	DDEDEVIO_MAX_IOTYPE
};

enum CodeRetourDDE
{
	DDE_OK,
	DDE_ERR_MEM,
	DDE_ERR_TYPE,
	DDE_ERR_ACCES,
	DDE_ERR_FORMAT,
	DDE_ERR_VAR_NON_CONFIG,
	DDE_ERR_LNGNOMVAR,
	DDE_ERR_VAREXISTE,
	DDE_ERR_LNGSTRING,
	DDE_ERR_MNEMOETAT,
	DDE_ERR_VERSION,
	DDE_ERR_DESCRIPTION,
	DDE_ERR_NOMSERVEUR,
	DDE_ERR_FCTINIT,
	DDE_ERR_FCTREGISTER,
	DDE_ERR_START,
	DDE_ERR_END,
	DDE_ERR_WRITEVAR
};

enum DDEDEVIO_Objects		       
	{
	DDEDEVIO_DATA_BOOL,		
	DDEDEVIO_DATA_BYTE,
	DDEDEVIO_DATA_CHAR,
	DDEDEVIO_DATA_USHORT,
	DDEDEVIO_DATA_SHORT,       
	DDEDEVIO_DATA_INT,
	DDEDEVIO_DATA_UINT,
	DDEDEVIO_DATA_ULONG,
	DDEDEVIO_DATA_LONG,
	DDEDEVIO_DATA_FLOAT,
	DDEDEVIO_DATA_DOUBLE,	
	DDEDEVIO_DATA_STRING,	
	DDEDEVIO_DATA_DAY_TIME,	// equipment time and day
	DDEDEVIO_MAX_OBJECTS        
};

#pragma pack(1)
typedef union u_DDEDEVIO_VALUE{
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
	CHAR			ch[MAX_CAR_STRING];
	FILETIME		fTime;
}_DDEDEVIO_VALUE,	*_PDDEDEVIO_VALUE	;
#pragma pack()

typedef	 struct	  s_DDEINFOVAR{			
	int		iType ;		    // type d'acces (R,W,RW)
	int		iAcces;			// synchrone assynchrone etc.....
	int		iFormat;		// type de var (bool, int .....;)
	CHAR	aucNomVar[DDEDEVIO_LEN_OBJECT_NAME+1]; // nom de la var Max 50 caract.
	ULONG	ulHandle;		// ID de la var fourni par le prog qui utilise ServDDE
	ULONG   ulIndDevioDDEServer;
    _DDEDEVIO_VALUE  Valeur;			// valeur de la var
	USHORT	usEtat;		// Etat de la var
	FILETIME fTime;
}DDEINFOVAR,	FAR *PDDEINFOVAR;

typedef USHORT    (*PFCTECRDDE)	 (ULONG ulIndice);  

typedef	 struct	  s_DDEINIT{			
	CHAR	achNomServeur[MAX_PATH]; // nom du serveur
	CHAR	achTopic[MAX_PATH]; // Topic
	PFCTECRDDE	pFctEcrDDE;			// nom de la fct appele en callback par la DLL 
}DDEINIT,	FAR *PDDEINIT;

INTERFSERVDDE USHORT DDEInitServer(DDEINIT sInit);
INTERFSERVDDE USHORT DDECreateVar(DDEINFOVAR stInfoDDE, PULONG pulIndDDE );
INTERFSERVDDE USHORT DDEStartServer(DWORD *pIdThread);
INTERFSERVDDE USHORT DDEWriteVar(DDEINFOVAR stInfoDDE, ULONG ulIndice, DWORD IdThread);
INTERFSERVDDE USHORT DDEReadVar(PDDEINFOVAR pstInfoDDE, ULONG ulIndice);
