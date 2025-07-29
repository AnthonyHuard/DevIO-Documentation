 //-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2007					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _H_DEVIOAPIDB_H_
#define _H_DEVIOAPIDB_H_
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIODBMANAGEMENT.H		V 7								 **/
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier interface applicative	pour VISUAL C++ Microsoft WINDOWS	     **/
/**																		     **/
/**   Le fichier doit être inclu dans le logiciel source qui intègre le      **/
/**   les appels aux fonctions	de l'API DEVIO							     **/
/**																		     **/
/**   Définition des données et fonctions relatives à la création,			 **/
/**   modification et mise à jour de la base de données,
/**																		     **/
/**   LIBRAIRY:																 **/
/**																			 **/
/**		WINDOWS NT:		DEVIOAPI.lib	DEVIOAPI.DLL						 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2000-2007			 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	10/2003 : V5.6  Introduction des tâches plannifiées						 **/
/**					(script, programmes, inhibitions..)						 **/
/** 21/2007 : V 7    Extension à l'ensemble des entités.					 **/
/**					 Introduction des DLL d'auto découverte, d'import et	 **/	
/**					 d'auto configuration									 **/
/******************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

#ifdef WIN32
    #if !defined(_DEVIO_API_)
		#define 	DEVIO_API  _declspec(dllimport) /* Fonctions importées */
    #else
		#define 	DEVIO_API  _declspec(dllexport) /* Fonctions exportées */
    #endif
#else
	#define 		DEVIO_API
#endif


#pragma pack(1)

typedef struct s_DEVIO_DB_OBJECT_HEADER{
	// RAZ and Clients OPC,DDE informations 
	ULONG					ulClients;
	// familly for even (0-255)
    USHORT					usEvenFamilly;		
	// communication status or state, initial
	USHORT					usStatus;
}_DEVIO_DB_OBJECT_HEADER, *_PDEVIO_DB_OBJECT_HEADER ;

typedef struct s_DEVIO_OBJECT_IO_HEADER{
	// Board
	_DEVIO_ID				sIdBoard;
	// Equipment interface
	_DEVIO_ID				sIdEquipmentInterface;
	// Equipment
	_DEVIO_ID				sIdEquipment;
	// For I/O : Bloc in equipment , for FILE : Associate BLOC
	_DEVIO_ID				sIdBloc;
	// Primay Address
	UCHAR					aucAddress[DEVIO_LEN_ADDRESS+1];
	// parameters, specifics, information..
	UCHAR					aucParameters[DEVIO_LEN_OBJECT_PARAMETERS+1];
	//	Type of I/O : input, input/output, output
    USHORT					usIOType;
	// R/W Périodicity 
	ULONG					ulPeriodicity;
}_DEVIO_DB_OBJECT_IO_HEADER, *_PDEVIO_DB_OBJECT_IO_HEADER ;


typedef struct s_DEVIO_DB_TASK{
	// common object informations
	_DEVIO_DB_OBJECT_HEADER sHeader;
	// task type : script, program, inhibition
	enum e_DEVIO_TASK_TYPE	usType;	 // enum e_DEVIO_TASK_TYPE : task type : script, program..
	// task file : DEVIO script , WINDOWS programs, Inhibition..
	UCHAR					aucDirFile[MAX_PATH+1];
	UCHAR					aucArguments[MAX_PATH+1];
	// Task Control : start, stop, périodic, one shot...
	ULONG					ulControl;
	// task plannification
	_DEVIO_DAY_TIME_VALUE	sDayTimeStart;
	_DEVIO_DAY_TIME_VALUE	sDayTimeStop;
}_DEVIO_DB_TASK, *_PDEVIO_DB_TASK;

typedef struct s_DEVIO_DB_GROUP{
	// common object informations
	_DEVIO_DB_OBJECT_HEADER sHeader;
}_DEVIO_DB_GROUP,*_PDEVIO_DB_GROUP;

typedef struct s_DEVIO_DB_FILTER{
	CHAR pszBoardName[DEVIO_LEN_OBJECT_NAME+1];
	CHAR pszInterfaceEquipmentName[DEVIO_LEN_OBJECT_NAME+1];
	CHAR pszEquipmentName[DEVIO_LEN_OBJECT_NAME+1];
	CHAR pszBlocName[DEVIO_LEN_OBJECT_NAME+1];
	CHAR pszTaskName[DEVIO_LEN_OBJECT_NAME+1];
}_DEVIO_DB_FILTER,*_PDEVIO_DB_FILTER;


typedef struct s_DEVIO_DB_FILE_ATTRIBUTS{
	// File Command see DEVIO_FILE_COMMAND
	enum e_DEVIO_IOCTRL	usIoCtrl ;
	UCHAR				aucDirFileSource[MAX_PATH+1];
	UCHAR				aucDirFileEquipment[MAX_PATH+1];
	ULONG				ulSize;
	ULONG				ulLastAccessTime;
	ULONG				ulPositionLow;
	ULONG				ulPositionHigh;
}_DEVIO_DB_FILE_ATTRIBUTS, *_PDEVIO_DB_FILE_ATTRIBUTS;


struct s_DEVIO_DB_FILE_DATA {
	// common object informations
	_DEVIO_DB_OBJECT_HEADER		sHeader;
	// common object IO informations
	_DEVIO_DB_OBJECT_IO_HEADER	sHeaderIO;
	// file attributs
	_DEVIO_DB_FILE_ATTRIBUTS	sFileAttributs;
};

typedef struct s_PDEVIO_DB_INFOS{
	USHORT	usMaxSizeArray;	
}_DEVIO_DB_INFOS , *_PDEVIO_DB_INFOS;

typedef struct {
	USHORT	usObjectType;
	DEVIO_OBJECT_NUMBER	ulObjectNumber;
	_DEVIO_OBJECT_HANDLE	hHandle;
	DEVIO_OBJECT_NUMBER	ulBlocNumber;
	CHAR	achName[DEVIO_LEN_OBJECT_NAME+1];
}_DEVIO_DB_EQ_DATA, *_PDEVIO_DB_EQ_DATA;

#pragma pack()


enum e_DEVIO_DB_STATUS
{
	DBSTATUS_START,
	DBSTATUS_BIN_LOADED,
	DBSTATUS_EXTENDED_OK
};

// DB data structures management
extern DEVIO_API USHORT DevIoDBRequest( PSZ pszCall );
extern DEVIO_API USHORT DevIoDBRelease( PSZ pszCall ,USHORT usDllError);

extern USHORT DEVIO_API DevIoDBCreate(PSZ pszName, 
							  enum e_DEVIO_Objects usObjectType, 
							   PVOID		psDBStruct,	
							 _PDEVIO_ID psDevIOId);

extern USHORT DEVIO_API DevIoDBUpdate(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle, 
							   PVOID psDBStruct, _PDEVIO_ID psDevIOId, USHORT usTypeInitialisation);	

extern USHORT DEVIO_API DevIoDBSelect(PSZ pszName,  // nom de l'entité (entrée)
							   _DEVIO_OBJECT_HANDLE	hDevIOHandle, //handle (entrée)
							   PVOID		psDBStruct,		 // données de configuration
							   _PDEVIO_ID psDevIOId);	  // retour : identité complète	
 

extern USHORT DEVIO_API DevIoDBSuppress(PSZ pszName,  // nom de l'entité (entrée)
							   _DEVIO_OBJECT_HANDLE	hDevIOHandle, //handle (entrée)
							   _PDEVIO_ID psDevIOId,		  // retour : identité complète	
							   BOOL	bForced); // retrait forcé, on supprime l'entité et ses liens

extern USHORT DEVIO_API DevIoDBGetGeneralInfos(_PDEVIO_DB_INFOS psDevIOInfos); // informations diverses sur la DB

extern DEVIO_API USHORT DevioDBSetServerVersionOPC (PUSHORT pusVersion);


// Inhibition trigger management
extern DEVIO_API USHORT DevIOAddTriggerSuspendResume(
		PSZ pszTriggerName,_DEVIO_OBJECT_HANDLE	hDevIOTriggerHandle,
		PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,USHORT usInitialState,
		BOOL bExclusively,
		_PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOSuppressTriggerSuspendResume(
		PSZ pszTriggerName,_DEVIO_OBJECT_HANDLE	hDevIOTriggerHandle,
		PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,USHORT usInitialState,
		_PDEVIO_ID psDevIOId);


// Select with links Filters...
extern DEVIO_API USHORT DevIoGetObjectListEx(_DEVIO_DB_FILTER	sFilter,
							enum e_DEVIO_Objects usObjectType,
							enum e_DEVIO_IOType usIOType,
							PULONG pulNumberOfObject,
							PCHAR	*pacListOfObjectName);


// Inhibitions management
extern DEVIO_API PVOID DevIOFindFirstInhibitionLink(_DEVIO_OBJECT_HANDLE hInhibitedObject,
									_PDEVIO_OBJECT_HANDLE phInhibitingObject);

extern DEVIO_API USHORT DevIOFindNextInhibitionLink(PVOID pvLinkContext,
									_PDEVIO_OBJECT_HANDLE phInhibitingObject);

extern DEVIO_API USHORT DevIOFindCloseInhibitionLink(PVOID pvLinkContext);

extern DEVIO_API USHORT DevIoDBGetParentLink(enum e_DEVIO_Objects usObjectTypeLookFor, // type d'entité recherché
								_DEVIO_OBJECT_HANDLE hChildObjectHandle,
								_PDEVIO_OBJECT_HANDLE phParentObjectHandle);

extern DEVIO_API USHORT DevIODBEnumerateEquipment(DEVIO_OBJECT_NUMBER usEquipmentNumber, _PDEVIO_DB_EQ_DATA* ppsEquipmentData, PULONG pulNumber );



// Gestion de l'auto découverte, des imports de fichiers et de l'auto configuration
#define DEVIO_DISCOVERY_DLL_TYPE_NAME	 "DevIODiscovery"
#define DEVIO_IMPORT_DLL_TYPE_NAME		 "DevIOFileImport"
#define DEVIO_UPDATE_DLL_TYPE_NAME		 "DevIODbUpdate"
#define DEVIO_DELETE_DLL_TYPE_NAME		 "DevIODbDelete"
#define DEVIO_CONTROL_DLL_TYPE_NAME		 "DevIOControl"
#define DEVIO_APPLICATION_DLL_TYPE_NAME	 "DevIOApplication"

#define DEVIO_TIMEZONE_DLL_NAME			 "DevIOApplicationTimeZone"
#define DEVIO_DNC_DLL_NAME				 "DevIOApplicationDnc"


// Fonction interne à une DLL d'auto découverte.
#define DEVIODISCOVERYDLLFUNCTIONSETUPNAME	 "DevIODllPlugInSetup" // Setup de la DLL suite activation DevIO	
#define DEVIODISCOVERYDLLFUNCTIONCLOSENAME	 "DevIODllPlugInClose" // arrêt de DevIO
#define DEVIODISCOVERYDLLFUNCTIONSTOPNAME	 "DevIODiscoveryStop" // arrêt de l'auto découverte d'un équipement
#define DEVIODISCOVERYDLLFUNCTIONOBJECTNAME	 "DevIODiscoveryObject" // découverte d'un objet DevI/O (équipement, E/S, histo, fichier)
#define DEVIODISCOVERYDLLFUNCTIONGETIMPORTFILENAME	 "DevIODiscoveryGetImportFile" // arrêt de l'auto découverte d'un équipement

#ifdef WIN32
    #if defined(_DEVIO_DISCOVERY_SETUP_IMPORT_)
		#define 	DEVIO_DISCOVERY  _declspec(dllimport) 
		#define 	DEVIO_SETUP  _declspec(dllimport) 
		#define 	DEVIO_IMPORT  _declspec(dllimport) 
    #else
		#define 	DEVIO_DISCOVERY  _declspec(dllexport) 
		#define 	DEVIO_SETUP  _declspec(dllexport) 
		#define 	DEVIO_IMPORT  _declspec(dllexport) 
    #endif
#else
	#define 		DEVIO_DISCOVERY
	#define 		DEVIO_SETUP
	#define 		DEVIO_IMPORT
#endif

// paramètres des fonctions de Setup des librairies dynamiques d'auto découvertes spécifiques
// aux applications.
//
typedef struct DevIODiscoveryDllSetup{
	HANDLE hDiscoveryDLL;					// Indexe de la DLL dans sDevIODiscoveryContext.sDll[]
	CHAR achDllName[MAX_PATH+1];			// nom de la DLL : DevIODiscoveryXXXX.dll
	CHAR pszDevIONameServeur[DEVIO_NAME_LAYER+1];   // nom du serveur DevIO
	INT iArgc;								// arguments de lancement du serveur DevI/O
	CHAR  (*ppcArgv)[MAX_PATH+1];
	CHAR achRepBin[MAX_PATH+1];				// répertoires des executables de DevIO
	CHAR achDataBase[MAX_PATH+1];			// répertoire de la base courante
	USHORT usInitialisationType;			// type d'initialisation (à chaud, froid..)
}DEVIO_DISCOVERY_DLL_SETUP_PARAMETERS, *PDEVIO_DISCOVERY_DLL_SETUP_PARAMETERS;

// Structure d'extention des entités DevIO, associée à l'auto découverte
typedef struct DevIODiscoveryExtension{
	HANDLE hDiscoveryDll;	// handle de la DLL d'auto découverte
	HANDLE hHandleRequest;	// handle de la demande d'auto découverte interne à la DLL d'auto découverte
}DEVIO_DISCOVERY_EXTENSION, DEVIO_PLANNING_EXTENSION ,DEVIO_DNC_EXTENSION, DEVIO_CONTROL_EXTENSION, *PDEVIO_PLANNING_EXTENSION, *PDEVIO_DNC_EXTENSION, *PDEVIO_DISCOVERY_EXTENSION, *PDEVIO_CONTROL_EXTENSION;


typedef DEVIO_DISCOVERY USHORT (*DEVIODISCOVERYDLLFUNCTIONSETUP) (DEVIO_DISCOVERY_DLL_SETUP_PARAMETERS psParameters,PSZ pszErrorMsg);
typedef DEVIO_DISCOVERY USHORT (*DEVIODISCOVERYDLLFUNCTIONCLOSE) (PSZ pszErrorMsg);

typedef DEVIO_DISCOVERY USHORT (*DEVIODISCOVERYDLLFUNCTIONSTOP) (HANDLE psHandle,
													 _DEVIO_EQUIPMENT sDevioEquipment,
													 USHORT usStatus);

typedef DEVIO_DISCOVERY USHORT (*DEVIODISCOVERYDLLFUNCTIONOBJECT) (HANDLE psHandle, // Handle du contexte de découverte
																   PSZ    pszEquipmentInterface,
																   USHORT usStartStop, // début ou fin de découverte de l'objet (ex un bloc)
																   USHORT usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
																   PVOID  psDBStruct, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
																   USHORT usNumberOfOthersParameters,
																   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
																   USHORT usStatus,
																   ULONG  ulInfoFlags); // status OK ou non de la découverte..

typedef DEVIO_DISCOVERY USHORT (*DEVIODISCOVERYDLLFUNCTIONGETIMPORTFILE) (HANDLE psHandle, // Handle du contexte de découverte
																			PSZ    pszDiscoveryArguments); // argument supplémentaire d'Auto-découverte


extern DEVIO_API USHORT DevIODBStartEquipmentDiscovery(HANDLE hDiscoveryDLL,
													   HANDLE psHandle, // Handle du contexte de découverte
													   _DEVIO_EQUIPMENT sDevioEquipment,PSZ pszErrorMsg);

extern DEVIO_API USHORT DevIODBStartEquipmentPlanning(HANDLE hDiscoveryDLL,
													   HANDLE psHandleRequest,
													   _DEVIO_EQUIPMENT sDevioEquipment);

extern DEVIO_API USHORT DevIODBStartEquipmentDnc(HANDLE hDiscoveryDLL,
													   HANDLE psHandleRequest,
													   _DEVIO_EQUIPMENT sDevioEquipment);

extern DEVIO_API USHORT DevIODBStartEquipmentControl(HANDLE hDiscoveryDLL,
													   HANDLE psHandleRequest,
													   _DEVIO_EQUIPMENT sDevioEquipment);

extern DEVIO_API USHORT DevIODBStartEntityDelete( PSZ pszLongName, _PDEVIO_ID psDevioID );


#ifdef __cplusplus
}
#endif

#endif