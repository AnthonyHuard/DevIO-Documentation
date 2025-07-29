//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2008					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _H_DEVIOAPI_H_
#define _H_DEVIOAPI_H_
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIO.H		V7.0											 **/
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier interface applicative	pour VISUAL C++ Microsoft WINDOWS	     **/
/**																		     **/
/**   Le fichier doit être inclu dans le logiciel source qui intègre le      **/
/**   les appels aux fonctions	de l'API DEVIO							     **/
/**																		     **/
/**   Définition des données et fonctions relatives à l'intègration du       **/
/**   produit																 **/
/**																		     **/
/**   LIBRAIRY:																 **/
/**																			 **/
/**		WINDOWS NT:		DEVIOAPI.lib	DEVIOAPI.DLL						 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2000-2008			 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	11/1999 : V1.0 	Création après évolutions majeure des produits GCOM,     **/
/**					GCOMRIC,TELERIC. Fonctions à l'identiques de ces produits**/
/**					Introduction du gestionnaire de projets					 **/
/** 01/2000 : V2.0  OPC DA Server et DDE + langage							 **/
/** 06/2000 : V3.0  Refonte des couches canaux (TAPI - RAS - ETHERNET)		 **/
/**	01/2002 : V4.0	Objets de type fichiers									 **/
/**	01/2003 : V5.0  Intégration des inhbitions et du routage.				 **/																
/**				 	Archive XML - IO CTRL									 **/
/**				    Introduction des tâches plannifiées						 **/
/**				.8	(script, programmes, inhibitions..)	et groupe de contexte**/
/**	11/2005		.9	Introduction des noms longs								 **/
/**					Ajout de DevIOWriteAll									 **/	
/**					Arborescence OPC DA										 **/
/**					Equations sur les E/S									 **/
/** 11/2006   V6.0  Historiques TXT, ODBC, en DLL							 **/
/**					Révision des principes de connexions _CNX..				 **/		
/**					Tâches et trigger d'acquisition							 **/
/**					Planning de connexion									 **/
/** 08/2007   V7.0  Auto découverte + Import + Auto configuration	         **/
/**                 Ajout d'ITEM sur erreur									 **/		
/******************************************************************************/

#include <windows.h>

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

// Name of product. Use for protection.
#define	PRODUCT_NAME	"DEVIO"

#ifndef PDOUBLE
	#define PDOUBLE DOUBLE *
#endif

#define DEVIO_CURRENT_DB_VERSION	2L

enum{
	DEVIO_FRANCAIS,
	DEVIO_ENGLISH,
	DEVIO_MAX_LANGAGE
};

typedef					ULONG		DEVIO_OBJECT_NUMBER, *PDEVIO_OBJECT_NUMBER;

#define DEVIO_DEFAULT_PORT_IP_CMD_IN_LINE	10000	// Commands in lines TCP/IP
#define DEVIO_DEFAULT_PORT_IP_CHANNEL_SIMUL	10001	// Simulation

// data acquisition objects. Don't change it !!. (see internal DEVIO_DB init.c)
enum e_DEVIO_Objects		       
	{
	DEVIO_SERVER,			// server it self
	DEVIO_CHANNEL_INTERFACE,	// software who drive the channal
	DEVIO_CHANNEL_PARAMETERS,	// communication parameters
	DEVIO_BOARD,			// board for loading chanals and equipments interfaces 
	DEVIO_CHANNEL,			// hardware : channel (COMx...)
	DEVIO_EQUIPMENT_INTERFACE,	// sofware who drive echanges 
	DEVIO_EQUIPMENT,		// hardware : PLC, I/O boad...
	
	DEVIO_BLOC,				// blocs of I/O 
	
	DEVIO_DATA_BOOL,		
	DEVIO_DATA_BYTE,
	DEVIO_DATA_UCHAR,
	DEVIO_DATA_CHAR,
	DEVIO_DATA_USHORT,
	DEVIO_DATA_SHORT,       
	DEVIO_DATA_UINT,
	DEVIO_DATA_INT,
	DEVIO_DATA_ULONG,
	DEVIO_DATA_LONG,
	DEVIO_DATA_FLOAT,
	DEVIO_DATA_DOUBLE,	
	DEVIO_DATA_ARRAY,		// array of I/O with same type
	DEVIO_DATA_STRUCTURE,	// structures
	DEVIO_DATA_STRING,		// String 
	DEVIO_DATA_DAY_TIME,	// equipment time and day
	DEVIO_DATA_HISTORICAL,	// equipments historicals datas
	DEVIO_DATA_HISTORICALS_RECORDS,	
	DEVIO_DATA_FILE,		// files echange with equipments
	DEVIO_DATA_PHYSICAL,	// server internal Physicals datas = Function(I/O) 	or equipment variable (>= 5.9)	
	DEVIO_DATA_LOGICAL,		// server internal logicals datas = Function(I/O) 	or equipment variable (>= 5.9)	
	DEVIO_DATA_COUNTER,		// server internal counters datas = Function(I/O) 	or equipment variable (>= 5.9)	
	DEVIO_DATA_CHRONOMETER, // server internal chronometers datas = Function(I/O) or equipment variable (>= 5.9) 
	DEVIO_TASK,				// task with plannification (script, programs, inhibition...) 
	DEVIO_GROUP,			// 
	DEVIO_SCRIPT,
	DEVIO_GROUP_CONTEXT,	// Context group
	DEVIO_DATA_ALARM,

	DEVIO_CURVE_XY,			// Y=Fct(X)
	DEVIO_CURVE_XYZ,		// Y=Fct(X,Z)
	DEVIO_LINK_HISTORICAL,
	DEVIO_INSTANCE_ALARM,
	DEVIO_MAX_OBJECTS        
};

#define DEVIO_DATA_UNIT_MIN DEVIO_DATA_BOOL
#define DEVIO_DATA_UNIT_MAX DEVIO_DATA_DOUBLE

// I/O conversion : PhysicalValue = Function(ElectricalValue)
// Physical Values are always DOUBLE...
#define DEVIO_DATA_TYPE_2_DOUBLE		0xff00
#define	DEVIO_DATA_BOOL_2_DOUBLE		DEVIO_DATA_BOOL | DEVIO_DATA_TYPE_2_DOUBLE
#define	DEVIO_DATA_BYTE_2_DOUBLE		DEVIO_DATA_BYTE | DEVIO_DATA_TYPE_2_DOUBLE
#define	DEVIO_DATA_UCHAR_2_DOUBLE		DEVIO_DATA_UCHAR | DEVIO_DATA_TYPE_2_DOUBLE
#define	DEVIO_DATA_CHAR_2_DOUBLE		DEVIO_DATA_CHAR | DEVIO_DATA_TYPE_2_DOUBLE
#define	DEVIO_DATA_USHORT_2_DOUBLE		DEVIO_DATA_USHORT | DEVIO_DATA_TYPE_2_DOUBLE
#define	DEVIO_DATA_SHORT_2_DOUBLE		DEVIO_DATA_SHORT | DEVIO_DATA_TYPE_2_DOUBLE			
#define	DEVIO_DATA_UINT_2_DOUBLE		DEVIO_DATA_UINT | DEVIO_DATA_TYPE_2_DOUBLE
#define	DEVIO_DATA_INT_2_DOUBLE			DEVIO_DATA_INT | DEVIO_DATA_TYPE_2_DOUBLE
#define	DEVIO_DATA_ULONG_2_DOUBLE		DEVIO_DATA_ULONG | DEVIO_DATA_TYPE_2_DOUBLE	
#define	DEVIO_DATA_LONG_2_DOUBLE		DEVIO_DATA_LONG | DEVIO_DATA_TYPE_2_DOUBLE
#define	DEVIO_DATA_FLOAT_2_DOUBLE		DEVIO_DATA_FLOAT | DEVIO_DATA_TYPE_2_DOUBLE
#define	DEVIO_DATA_DOUBLE_2_DOUBLE		DEVIO_DATA_DOUBLE | DEVIO_DATA_TYPE_2_DOUBLE			
#define	DEVIO_DATA_ARRAY_2_DOUBLE		DEVIO_DATA_ARRAY | DEVIO_DATA_TYPE_2_DOUBLE
#define	DEVIO_DATA_STRING_2_DOUBLE		DEVIO_DATA_STRING | DEVIO_DATA_TYPE_2_DOUBLE

// Objects class
enum	e_DEVIO_ObjectsClass	 
	{
	DEVIO_OBJECTS_ANALOG = DEVIO_MAX_OBJECTS + 1,   // groups : BYTE.....DOUBLE, PHYSICAL,
	DEVIO_OBJECTS_LOGICAL,	// groups : BOOL.....LOGICAL,
	DEVIO_OBJECTS_ARRAY,
	DEVIO_OBJECTS_INTEGER,
	DEVIO_OBJECTS_REAL,
	DEVIO_MAX_OBJECTS_CLASS        
	}	;

// Objects acces
enum	e_DEVIO_Access	 
	{
	DEVIO_READ,
	DEVIO_WRITE,
	DEVIO_SYNCHRONE,
	DEVIO_ASYNCHRONE,
	DEVIO_MEMORY,
	DEVIO_PERIODIC,
	DEVIO_EVENT,
	DEVIO_IE_REQUEST,
	DEVIO_INTERNAL,
	DEVIO_REMEMBER_WRITE,
	DEVIO_MAX_ACCESS
	};

enum e_DEVIO_IOType{
	DEVIO_INPUT,
	DEVIO_OUTPUT,
	DEVIO_INPUT_OUTPUT,
	DEVIO_MAX_IOTYPE
};


enum	e_DEVIO_FRONT	 
	{
	DEVIO_UP_FRONT,
	DEVIO_DOWN_FRONT,
	DEVIO_UP_DOWN_FRONT,
	DEVIO_MAX_FRONT
	};


//
//	Event Familly object
//
#define	DEVIO_ALWAY_EVENT 255
#define	DEVIO_INTERNAL_EVENT 254
#define DEVIO_NO_EVENT    0


// I/O CONTROL, EQUIPMENT CONTROL, FILE CONTROL, HISTORICAL CONTROL....
enum e_DEVIO_IOCTRL{
	DEVIO_START,			// 0
	DEVIO_STOP,				// 1
	DEVIO_LOAD,				// 2
	DEVIO_UNLOAD,			// 3	
	DEVIO_STATUS,			// 4
	DEVIO_DEL,				// 5
	DEVIO_DIR,				// 6
	DEVIO_CHGDIR,			// 7
	DEVIO_CNX,				// 8
	DEVIO_DISCNX,			// 9	
	DEVIO_INITIALISATION,	// 10
	DEVIO_RUN,				// 11
	DEVIO_ABORT,			// 12
	DEVIO_CNX_UNSOLLICITED,	// 13
	DEVIO_DCNX_UNSOLLICITED,									// 14
	DEVIO_READ_ALL_HISTORICALS_DATA,							// 15
	DEVIO_READ_ALL_REALTIME_DATA,								// 16
	DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_DATA,				// 17
	DEVIO_READ_ALL_HISTORICALS_INCOMING_CALL_DATA,				// 18
	DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_INCOMING_CALL_DATA,	// 19

	DEVIO_READ_ALL_ALARMS_HISTORICALS,							// 20
	DEVIO_READ_ALL_REALTIME_AND_HISTORICAL_ALARMS,				// 21

	DEVIO_READ_ALL_NOT_ALARMS_HISTORICALS,						// 22
	DEVIO_READ_ALL_REALTIME_AND_NOT_HISTORICAL_ALARMS,			// 23

	DEVIO_CONNECT_READ_ALL_REALTIME_AND_HISTORICAL_DATA,		// 24

	DEVIO_STOP_AUTOCNX,											// 25
	DEVIO_RESTART_AUTOCNX,										// 26

	DEVIO_READ_PLANNINGS,										// 27

	DEVIO_STOP_OSET,											// 28
	DEVIO_RESTART_OSET,											// 29

	DEVIO_READ_REALTIME_DATA_GROUP_0,							// 30
	DEVIO_READ_REALTIME_DATA_GROUP_1,							// 31
	DEVIO_READ_REALTIME_DATA_GROUP_2,							// 32
	DEVIO_READ_REALTIME_DATA_GROUP_3,							// 33
	DEVIO_READ_REALTIME_DATA_GROUP_4,							// 34
	DEVIO_READ_REALTIME_DATA_GROUP_5,							// 35
	DEVIO_READ_REALTIME_DATA_GROUP_6,							// 36
	DEVIO_READ_REALTIME_DATA_GROUP_7,							// 37
	DEVIO_READ_REALTIME_DATA_GROUP_8,							// 38
	DEVIO_READ_REALTIME_DATA_GROUP_9,							// 39

	DEVIO_SET_CURRENT_TIME,										// 40
	DEVIO_EXTEND_SESSION_TIME,									// 41

	DEVIO_MAX_IO_CONTROL
};


// Equipment Files type
enum e_DEVIO_FILE_TYPE{
	DEVIO_TYPE_FILE_AXE_CALIBRATION,
	DEVIO_TYPE_FILE_MACROS,			
	DEVIO_TYPE_FILE_MACHINE_PARAMETERS,	
	DEVIO_TYPE_FILE_BIN_ASM,			
	DEVIO_TYPE_FILE_BIN_LADDER,			
	DEVIO_TYPE_FILE_C_LANGUAGE,			
	DEVIO_TYPE_FILE_TEXT,				
	DEVIO_TYPE_FILE_EEPROM,				
	DEVIO_TYPE_FILE_DNC_PASS,			
	DEVIO_TYPE_FILE_UTILITY,			
	DEVIO_TYPE_FILE_DNC_MEM,
	DEVIO_TYPE_FILE_DNC_STORAGE,
	DEVIO_MAX_TYPE_FILE	
};

#define DEVIO_COLD_START			0x00000001	 	// ask RAZ value for this data then DB start.
#define DEVIO_DEFAULT_START			0x00000002		// ask default value for this data then DB start.
#define DEVIO_LANGUAGE				0x00000004		// data use in langage (physical, logicals datas...)
#define DEVIO_DDE					0x00000008		// A rendre obsolete bientot
#define DEVIO_OPC					0x00000010		// for data routage inside servers OPC
#define DEVIO_TCPIP					0x00000020		// for data routage under TCP/IP sockets
#define DEVIO_EXCEL					0x00000040		// for excel file / archive
#define DEVIO_TRIGGER_INHIBITION	0x00000080		// for inhibition			
#define DEVIO_SUSPEND				0x00000100		// data is suspended (periodic R/W)
#define DEVIO_OPC_UA				0x00000200		// Abonnement spécifique UA
#define DEVIO_HAS_HISTORICAL		0x00000400		// A un lien historique
#define DEVIO_PERIODIC_READ			0x00000800		// data is read  periodic 

#define DEVIO_FIRST_ACCESS			0x00002000		// data first access for equipment interface 
#define DEVIO_TRIGGER_WRITE			0x00004000		// for write			
#define DEVIO_TRIGGER_SCRIPT		0x00008000		// for script
#define DEVIO_TRIGGER_TASK			0x00010000		// for trigger task
#define DEVIO_SNMP					0x00020000		// for SNMP
#define DEVIO_TRIGGER_CONTEXT		0x00040000		// It's a triger for a capture of Contexts
#define DEVIO_DATA_CONTEXT			0x00080000		// Data is in a capture 
#define DEVIO_LINK_OUTPUT_INHIBIT	0x00100000		// Data links with output is inhibit
#define DEVIO_WRITE_PROCESS			0x00200000		// Un cycle d'écriture est en cours sur la donnée
													// les lectures éventuelles sont inhibées durant
#define DEVIO_TRIGGER_READ			0x00400000		// la donnée est un trigger de lecture
#define DEVIO_ARCHIVES_REALTIME		0x00800000		// pour le traitement des valeurs temps réel
												    // dans les Dlls DevioArchives***.dll
#define DEVIO_TRIGGER_CONNECT		0x01000000		// trigger for equipment connection
#define DEVIO_ACTIVE_PERIODE		0x02000000		// Active - desactive Read/Write periodic

#define DEVIO_OSET_DISABLED			0x04000000		// set if -OSET se comporte comme -OSEC
#define DEVIO_AUTOCNX_MASK			0x08000000		// set if autoconnect is disabled

#define DEVIO_WRITE_PENDING			0x10000000		// permet de signaler la modification d'une donnée par une application cliente à l'IE.  



#define DEVIO_IA_OPCDA				0x0000000000000001
#define DEVIO_IA_OPCUA				0x0000000000000002
#define DEVIO_IA_LERNE				0x0000000000000004
#define DEVIO_IA_THINGWORX			0x0000000000000008
#define DEVIO_IA_MQTT				0x0000000000000010
#define DEVIO_IA_IOTHUB				0x0000000000000020
#define DEVIO_IA_LUA				0x0000000000000040
#define DEVIO_IA_EVTHUB				0x0000000000000080
#define DEVIO_IA_ODBC				0x0000000000000100
#define DEVIO_IA_ADO				0x0000000000000200
#define DEVIO_IA_PCVUE				0x0000000000000400
#define DEVIO_IA_SCP				0x0000000000000800
#define DEVIO_IA_CSV				0x0000000000001000
#define DEVIO_IA_FLUKS				0x0000000000002000
#define DEVIO_IA_WEBIO				0x0000000000004000
#define DEVIO_IA_KAFKA				0x0000000000008000
#define DEVIO_IA_WEBHDFS			0x0000000000010000
#define DEVIO_IA_ARIOTH				0x0000000000020000
#define DEVIO_IA_MONGODB			0x0000000000040000
#define DEVIO_IA_SIA				0x0000000000080000
#define DEVIO_IA_ALL				0xFFFFFFFFFFFFFFFF
#define DEVIO_IA_ALL_OPC			(DEVIO_IA_OPCDA|DEVIO_IA_OPCUA|DEVIO_IA_LERNE|DEVIO_IA_THINGWORX|DEVIO_IA_MQTT|DEVIO_IA_IOTHUB|DEVIO_IA_LUA|DEVIO_IA_EVTHUB|DEVIO_IA_SIA)
#define DEVIO_IA_ALL_ARCHIVES		(DEVIO_IA_ODBC|DEVIO_IA_ADO|DEVIO_IA_PCVUE|DEVIO_IA_SCP|DEVIO_IA_CSV|DEVIO_IA_FLUKS|DEVIO_IA_WEBIO|DEVIO_IA_KAFKA|DEVIO_IA_WEBHDFS|DEVIO_IA_ARIOTH|DEVIO_IA_MONGODB)

// type of DB initialisation

#define DEVIO_START_HOT						0x01 // no RAZ value or default value then start DB 
#define DEVIO_START_COLD					0x02 // global RAZ value in DB 
#define DEVIO_START_DEFAULT					0x03 // global initialisation whith default value in DB 
#define DEVIO_START_CONFIGURATION			0x04 // initialisation using choise making in configuration (cold,hot,default value)
	

#define DEVIO_INTERNAL_OBJECT_NAME			"Internal"

//
// Data Base File name
//
//--------------------------------------------------------------------------------
#define DEVIO_DB_NO_NAME					""
#define DEVIO_DB_FILE_VERSION_DB			"Version.dvo"
#define DEVIO_DB_FILE_DICTIONNARY			"Dictionnary.dvo"
#define DEVIO_DB_FILE_DESCRIPTION			"Description.dvo"
#define DEVIO_DB_FILE_DICTIONNARY			"Dictionnary.dvo"
#define DEVIO_DB_FILE_CHANNEL_INTERFACE		"CanalInterface.dvo"		
#define	DEVIO_DB_FILE_CHANNEL_PARAMETERS	"CanalParameters.dvo"
#define	DEVIO_DB_FILE_BOARD					"Board.dvo"	
#define	DEVIO_DB_FILE_CHANNEL				"Canal.dvo"
#define	DEVIO_DB_FILE_EQUIPMENT_INTERFACE	"EquipmentInterface.dvo"
#define	DEVIO_DB_FILE_EQUIPMENT				"Equipment.dvo"	
#define	DEVIO_DB_FILE_BLOCK					"Block.dvo"
#define	DEVIO_DB_FILE_DATA_BOOL				"DataBool.dvo"
#define DEVIO_DB_FILE_DATA_BYTE				"DataByte.dvo"			
#define	DEVIO_DB_FILE_DATA_UCHAR			"DataUnsignedChar.dvo"			
#define DEVIO_DB_FILE_DATA_CHAR				"DataChar.dvo"
#define	DEVIO_DB_FILE_DATA_USHORT			"DataUnsignedShort.dvo"		
#define	DEVIO_DB_FILE_DATA_SHORT			"DataShort.dvo"
#define	DEVIO_DB_FILE_DATA_UINT				"DataUnsignedInt.dvo" 			
#define	DEVIO_DB_FILE_DATA_INT				"DataInt.dvo"
#define	DEVIO_DB_FILE_DATA_ULONG			"DataUnsignedLong.dvo"
#define	DEVIO_DB_FILE_DATA_LONG				"DataLong.dvo"
#define DEVIO_DB_FILE_DATA_FLOAT			"DataFloat.dvo" 			
#define	DEVIO_DB_FILE_DATA_DOUBLE			"DataDouble.dvo"
#define	DEVIO_DB_FILE_DATA_DAY_TIME			"DataDayTime.dvo"
#define	DEVIO_DB_FILE_DATA_ARRAY			"DataArray.dvo"	
#define	DEVIO_DB_FILE_DATA_STRING			"DataString.dvo"			
#define	DEVIO_DB_FILE_DATA_STRUCTURE		"DataStructure.dvo"
#define	DEVIO_DB_FILE_DATA_HISTORICAL		"DataHistorical.dvo"		
#define	DEVIO_DB_FILE_DATA_FILE				"DataFile.dvo"
#define	DEVIO_DB_FILE_DATA_PHYSICAL			"DataPhysical.dvo"				
#define DEVIO_DB_FILE_DATA_LOGICAL			"DataLogical.dvo"					
#define DEVIO_DB_FILE_DATA_ALARM			"DataAlarm.dvo"
#define DEVIO_DB_FILE_DATA_ALARM_INSTANCE	"DataAlarmInstance.dvo"					
#define DEVIO_DB_FILE_DATA_COUNTER			"DataCounters.dvo"					
#define DEVIO_DB_FILE_DATA_CHRONOMETER		"DataChronometers.dvo"
#define DEVIO_DB_FILE_OUTPUTLINK			"OutputLink.dvo"
#define DEVIO_DB_FILE_INHIBITION			"Inhibition.dvo"
#define DEVIO_DB_FILE_TRIGGER_READ			"TriggerRead.dvo"
#define DEVIO_DB_FILE_TRIGGER_CONNECTION	"TriggerConnection.dvo"
#define DEVIO_DB_FILE_EQLINK				"EquationLink.dvo"
#define DEVIO_DB_FILE_TASK					"Task.dvo"
#define DEVIO_DB_FILE_GROUP					"Group.dvo"
#define DEVIO_DB_FILE_GROUPLINK				"Grouplink.dvo"
#define DEVIO_DB_FILE_SCRIPT				"Script.dvo"
#define DEVIO_DB_FILE_TASKLINK				"TaskLink.dvo"

#define DEVIO_DB_FILE_HISTOLINK				"HistoLink.dvo"
#define DEVIO_DB_FILE_CONTEXT				"Context.dvo"
#define DEVIO_DB_FILE_CONTEXTLINK			"ContextLink.dvo"	
#define DEVIO_DB_FILE_INTERPOLATION			"Interpole.dvo"
#define DEVIO_DB_FILE_ABAQUE				"Abaque.dvo"
#define DEVIO_DB_FILE_ALGO					"Algorithm.dvo"

#define DEVIO_DB_FILE_VERSION				"VersionDBTime.txt"
#define DEVIO_DB_FILE_DICTIONNARY_EQUATION	"DictionnaryEq.dvo"

#define DEVIO_DB_NAME_CLOSE					"DB_Close"


#define DEVIO_PATH_ARCHIVE					"history"
#define DEVIO_PATH_ARCHIVE_CONTEXT			"context"
#define DEVIO_PATH_TEMP						"temp"
#define DEVIO_PATH_PSEUDO					"pseudo"
#define DEVIO_PATH_TASK						"task"
#define DEVIO_PATH_LOG						"log"
#define DEVIO_FILE_PSEUDO_EXT				"psd"
#define DEVIO_FILE_PSEUDO_START				"start"
#define DEVIO_FILE_PSEUDO_STOP				"stop"
#define DEVIO_FILE_GROUP_CONTEXT			"ctx"

#define DEVIO_FILE_LOG_ROOT_RD				"DevioLogRD"
#define DEVIO_FILE_LOG_ROOT_CNX				"DevioLogCNX"
#define DEVIO_FILE_LOG_EXT					".log"
#define DEVIO_FILE_INTERFACE_EXT			".exe"

enum e_DevioReservedHandle
{
    RESERVED_HANDLE_NULL_IC,
    RESERVED_HANDLE_NULL_PC,
    RESERVED_HANDLE_NULL_BOARD,
    RESERVED_HANDLE_NULL_IE,
    RESERVED_HANDLE_NULL_CHANNEL,
    RESERVED_HANDLE_FIRST_FREE
};


//
//  Objects structures
//----------------------------------------------------------------------------
typedef  struct   s_DEVIO_OBJECT_HEADER			_DEVIO_OBJECT_HEADER,			FAR *_PDEVIO_OBJECT_HEADER;
typedef  struct   s_DEVIO_OBJECT_HEADER_IO		_DEVIO_OBJECT_HEADER_IO,		FAR *_PDEVIO_OBJECT_HEADER_IO;
typedef  struct   s_DEVIO_OBJECT_GLOBAL_HEADER_IO	_DEVIO_OBJECT_GLOBAL_HEADER_IO,	FAR *_PDEVIO_OBJECT_GLOBAL_HEADER_IO;

typedef  struct   s_DEVIO_VERSION_DB			_DEVIO_VERSION_DB, FAR *_PDEVIO_VERSION_DB;
typedef  struct   s_DEVIO_CHANNEL_INTERFACE		_DEVIO_CHANNEL_INTERFACE,			FAR *_PDEVIO_CHANNEL_INTERFACE;
typedef  struct   s_DEVIO_CHANNEL_PARAMETERS		_DEVIO_CHANNEL_PARAMETERS,		FAR *_PDEVIO_CHANNEL_PARAMETERS;
typedef  struct   s_DEVIO_BOARD					_DEVIO_BOARD,					FAR *_PDEVIO_BOARD;
typedef  struct   s_DEVIO_CHANNEL					_DEVIO_CHANNEL,					FAR *_PDEVIO_CHANNEL;
typedef  struct   s_DEVIO_EQUIPMENT_INTERFACE	_DEVIO_EQUIPMENT_INTERFACE,		FAR *_PDEVIO_EQUIPMENT_INTERFACE;
typedef  struct   s_DEVIO_EQUIPMENT				_DEVIO_EQUIPMENT,				FAR *_PDEVIO_EQUIPMENT;
typedef  struct   s_DEVIO_BLOCK					_DEVIO_BLOC,					FAR *_PDEVIO_BLOC;
typedef  struct   s_DEVIO_DATA					_DEVIO_DATA,					FAR *_PDEVIO_DATA;
typedef  struct   s_DEVIO_DAY_TIME_DATA			_DEVIO_DAY_TIME_DATA,			FAR *_PDEVIO_DAY_TIME_DATA;
typedef  struct   s_DEVIO_FILE_DATA				_DEVIO_FILE_DATA,				FAR *_PDEVIO_FILE_DATA;
typedef  struct   s_DEVIO_HISTORICAL_DATA		_DEVIO_HISTORICAL_DATA,			FAR *_PDEVIO_HISTORICAL_DATA;
typedef  struct   s_DEVIO_PHYSICAL_DATA			_DEVIO_PHYSICAL_DATA,			FAR *_PDEVIO_PHYSICAL_DATA;
typedef  struct   s_DEVIO_LOGICAL_DATA			_DEVIO_LOGICAL_DATA,			FAR *_PDEVIO_LOGICAL_DATA;
typedef  struct   s_DEVIO_ALARM_DATA			_DEVIO_ALARM_DATA,				FAR *_PDEVIO_ALARM_DATA;
typedef  struct	  s_DEVIO_COUNTERS_DATA			_DEVIO_COUNTERS_DATA,			FAR *_PDEVIO_COUNTERS_DATA;
typedef  struct	  s_DEVIO_CHRONOMETERS_DATA		_DEVIO_CHRONOMETERS_DATA,		FAR *_PDEVIO_CHRONOMETERS_DATA;
typedef  struct	  s_DEVIO_TASK					_DEVIO_TASK,					FAR *_PDEVIO_TASK;
typedef  struct	  s_DEVIO_GROUP					_DEVIO_GROUP,					FAR *_PDEVIO_GROUP;
typedef  struct	  s_DEVIO_SCRIPT				_DEVIO_SCRIPT,					FAR *_PDEVIO_SCRIPT;
typedef  struct   s_DEVIO_GROUP_CONTEXT			_DEVIO_GROUP_CONTEXT,			FAR *_PDEVIO_GROUP_CONTEXT;
typedef  struct   s_DEVIO_HISTORICAL_LINK		_DEVIO_HISTORICAL_LINK,			FAR *_PDEVIO_HISTORICAL_LINK;


// Kind of Links
enum	e_DEVIO_Links
	{
	DEVIO_LNK_DIRECT,			// RS232, RS485, RS422... multi points communication 
	DEVIO_LNK_ETHERNET,			// Net	ETHERNET...
	DEVIO_LNK_ISDN,				// RNIS (ISDN) with modems
	DEVIO_LNK_RTC,				// PSTN with modems
	DEVIO_LNK_LS,				// LS Spécifics Lignes
	DEVIO_LNK_NO_INTERFACE,		// Channels Interfaces on boards, no interface
	DEVIO_MAX_LNK
	};

// Kind of board
enum	e_DEVIO_Board
	{
	DEVIO_UC,
	DEVIO_ARTIC_IBM,
	DEVIO_NO_BOARD,		// Channels Interfaces on boards, no interface
	DEVIO_MAX_BOARD
	};

// Kind of Channel
enum	e_DEVIO_Channel
	{
	DEVIO_SERIAL,
	DEVIO_NO_CHANNEL,		// Channels Interfaces on boards, no interface
	DEVIO_MAX_CHANNEL
	};

// Constantes 
#define  DEVIO_LEN_USER						64	// Equipment Sécurity access
#define  DEVIO_LEN_PASSWORD					128	// Equipment Sécurity access
#define  DEVIO_NAME_LAYER					64	// Layer name.
#define  DEVIO_LEN_OBJECT_NAME				60	// data's names in configuration
#define  DEVIO_LEN_OBJECT_LONG_NAME			(3*DEVIO_LEN_OBJECT_NAME)+2	// data's long names
#define  DEVIO_LEN_OBJECT_DESCRIPTION		255	// object description
#define  DEVIO_LEN_ADDRESS_EQUIPMENT		100	// len of adresses (DATA_EQUIPMENT)
#define  DEVIO_LEN_ADDRESS					250	// len of adresses (DATA_BIT,...)
#define  DEVIO_LEN_OBJECT_PARAMETERS		200	// len of objects parameters
#define  DEVIO_LEN_CALL_ADDRESS				60	//	len of call adress : ex : phone number
#define  DEVIO_MAX_CHANNEL_EQ					16	 //	max channel use for an equipment	
#define  DEVIO_MAX_INCOMING_CALL_DESTINATION	8	 // max equipement interface destination for incoming call
#define  DEVIO_LEN_PARAMETERS			    128  // List of Parameters for Channels and protocols
#define  DEVIO_LEN_ARGUMENTS				255	// size of arguments (IE,IC)
#define  DEVIO_MAX_IO_LINK					5	 // maximum OutputLink for an IO

#define  DEVIO_MAX_EVEN_FAMILY				256  // Event's family number
#define  DEVIO_MAX_CLIENTS					50	 // maximum of client application 
#define  DEVIO_FAMILY_NO_EVENTS				0	 // no event on change value or state
#define  DEVIO_FAMILY_ALWAYS_EVENTS			255	 // always an event on change value or state
#define  DEVIO_MAX_OBJECTS_BY_TYPE			DEVIO_MAX_ENREG_DICO_LOAD

#define  DEVIO_UNSIGNIFIANT_S				((USHORT)0xffff) // 
#define  DEVIO_UNSIGNIFIANT					0xffffffffUL
#define  DEVIO_NO_HANDLE					0xffffffffUL
#define  DEVIO_NO_NAME						""

#define  DEVIO_LONG_NAME_SEPARATION_CHAR	':'

// Equipment Communication Status , objects states...
// 0xffff : DEVIO_UNSIGNIFIANT . See up..
typedef  USHORT _DEVIO_STATE , *_PDEVIO_STATE ; // data state or communication status

enum	e_DEVIO_Status 
	{ 
	DEVIO_OK,							// 0
	DEVIO_NO_OK,						// 1
										
	DEVIO_BUSY,							// 2
	DEVIO_WAIT_INIT,					// 3
	DEVIO_ERROR_LOAD,					// 4 
										
	DEVIO_NOT_SUPPORTED,				// 5
										
	DEVIO_SYSTEM_ERROR,					// 6
	DEVIO_ILLEGAL,						// 7
	DEVIO_TOO_SMALL,					// 8
										
	DEVIO_NO_DATA,						// 9
	DEVIO_NOT_FOUND,					// 10
	DEVIO_BAD_PARAMETERS,				// 11	
	DEVIO_BAD_OBJECT,					// 12
	DEVIO_BAD_CONFIG,					// 13
										
	DEVIO_DISCONNECTION,				// 14	
	DEVIO_CONNECTION,					// 15
	DEVIO_MAX_ECHANGES,					// 16
	DEVIO_TIMEOUT_SESSION,				// 17	
	DEVIO_TIMEOUT_ACTIVITY,				// 18
	DEVIO_TIMEOUT_RESPONSE,				// 19
	DEVIO_TIMEOUT_BYTE,					// 20
	DEVIO_CHECKSUM_ERROR,				// 21
										
	DEVIO_NO_BD_REFRESH,				// 22
	DEVIO_INHIBITION,					// 23
	DEVIO_INHIBITION_ON,				// 24
	DEVIO_INHIBITION_OFF,				// 25
										
	DEVIO_ALREADY,						// 26

	DEVIO_FIRST_ERROR_CNX,				// 27
	DEVIO_ERROR_OPEN,					// 28
	DEVIO_HARDWARE_FAILURE,				// 29
	DEVIO_ACCES_DENIED,					// 30
	DEVIO_NOT_AVAILABLE,				// 31
	DEVIO_NOT_READY,					// 32
	DEVIO_LINE_BUSY,					// 33
	DEVIO_VOICE_ANSWER,					// 34
	DEVIO_NO_ANSWER,					// 35
	DEVIO_TEMPORIZE,					// 36
	DEVIO_NO_CARRIER,					// 37
	DEVIO_NO_DIAL_TONE,					// 38 
	DEVIO_AUTHENTICATION_FAILURE,		// 39
	DEVIO_LAST_ERROR_CNX,				// 40
										
	DEVIO_EQUIPMENT_DISCONNECTION,		// 41	
	DEVIO_EQUIPMENT_CONNECTION,			// 42
	DEVIO_PROCESS_EQUIPMENT_CONNECTION,	// 43

	DEVIO_JUNCTION,						// 44
	DEVIO_OVERRUN_ERROR,				// 45
	DEVIO_PARITY_ERROR,					// 46
	DEVIO_FRAMING_ERROR,				// 47
										
										
	// these status are not errors		
	DEVIO_DIAL_TONE,					// 48
	DEVIO_DIALING,						// 49
	DEVIO_RING_INDICATION,				// 50
	DEVIO_PROCEEDING,					// 51
	DEVIO_INCOMING_CALL,				// 52
										
	DEVIO_TASK_START,					// 53
	DEVIO_TASK_STOP,					// 54
	DEVIO_TASK_RUN,						// 55
										
	DEVIO_TASK_INHIBITION_ON,			// 56	
	DEVIO_TASK_INHIBITION_OFF,			// 57		
	DEVIO_TRIGGER_INHIBITION_ON,		// 58		
	DEVIO_TRIGGER_INHIBITION_OFF,		// 59
										
	DEVIO_GROUP_OBJECT_EXIST,			// 60
										
	DEVIO_OPERAND_INHIBITION,			// 61
	DEVIO_OPERAND_INHIBITION_ON,		// 62
	DEVIO_OPERAND_INHIBITION_OFF,		// 63
										
	DEVIO_DATA_ERROR,					// 64

	DEVIO_DISCOVERY_START,				// 65
	DEVIO_DISCOVERY_STOP,				// 66
	DEVIO_IMPORT_START,					// 67
	DEVIO_IMPORT_STOP,					// 68
	DEVIO_DB_UPDATE_START,				// 69
	DEVIO_DB_UPDATE_STOP,				// 70

	DEVIO_HISTORICAL_DATA_COMPLETE,		// 71
	DEVIO_HISTORICAL_DATA_UNCOMPLETE,   // 72
	DEVIO_REALTIME_DATA_COMPLETE,		// 73
	DEVIO_REALTIME_DATA_UNCOMPLETE,		// 74

	// This is an error
	DEVIO_DB_FULL,						// 75
	DEVIO_CONTROL_START,				// 76
	DEVIO_CONTROL_STOP,					// 77
	DEVIO_WARNING_SESSION_TIME,		// 78
	DEVIO_WARNING_INACTIVITY_TIME,     // 79
	DEVIO_UNSOLICITED_DISCONNECTION, //80

	DEVIO_MAX_STATUS				
	};


//  Date and time of the value													
//----------------------------------------------------------------------------
#pragma pack(1)
typedef	 struct	  s_DEVIO_TIME{			
	time_t  ulTimeT	   ;    // Time T Langage C			   // 32 => 64					
    USHORT usMs 	   ;    // Milliseconds									
}_DEVIO_TIME,	FAR *_PDEVIO_TIME ;
#pragma pack()


// DEVIO data base in memory
typedef union u_DEVIO_PSTRUCT{
	PVOID						pVoid;
	PCHAR						pChar;
	_PDEVIO_OBJECT_HEADER		psHeader;
	_PDEVIO_OBJECT_GLOBAL_HEADER_IO	psHeaderGlobalIO;
	_PDEVIO_CHANNEL_INTERFACE		psChannelInterface;
	_PDEVIO_CHANNEL_PARAMETERS	psChannelParameters;
	_PDEVIO_BOARD				psBoard;
	_PDEVIO_CHANNEL				psChannel;
	_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
	_PDEVIO_EQUIPMENT			psEquipment;
	_PDEVIO_BLOC				psBloc;
	_PDEVIO_DATA				psData;
	_PDEVIO_DAY_TIME_DATA		psDayTime;
	_PDEVIO_FILE_DATA			psFile;
	_PDEVIO_HISTORICAL_DATA		psHistorical;
	_PDEVIO_PHYSICAL_DATA		psPhysical;
	_PDEVIO_LOGICAL_DATA		psLogical;	
	_PDEVIO_ALARM_DATA			psAlarm;	
	_PDEVIO_COUNTERS_DATA		psCounter;
	_PDEVIO_CHRONOMETERS_DATA	psChronometer;
	_PDEVIO_TASK				psTask;
	_PDEVIO_GROUP				psGroup;
	_PDEVIO_GROUP_CONTEXT		psContext;
	_PDEVIO_HISTORICAL_LINK		psHistoricalLink;
	_PDEVIO_VERSION_DB			psVersionDb;
}_DEVIO_PSTRUCT, *_PDEVIO_PSTRUCT;


// offset for DEVIO_COUNTERS, CHRONOMETERS.. datas.
#define DEVIO_MAX_HOUR2TEXTE 3 // len of associated texte "_XX" => ObjectName_XX
enum e_DEVIO_HOURS{
	DEVIO_COURANT,
	DEVIO_SECOND,
	DEVIO_MINUTE,
	DEVIO_HOUR,
	DEVIO_DAY,
	DEVIO_WEEK,
	DEVIO_MONTH,
	DEVIO_YEAR,
	DEVIO_INFINITE,
	DEVIO_MAX_HOURS
};

enum e_DEVIO_FirstLastAcces{
	DEVIO_ACCES_FIRST,
	DEVIO_ACCES_N,
	DEVIO_ACCES_LAST
};

// time mode
enum	e_DEVIO_MODE_TIME 
	{ 
	DEVIO_GM_TIME,				// 0
	DEVIO_LOCAL_TIME,			// 1
	DEVIO_MAX_MODE_TIME
	};

// Handle of Objects in DB
typedef ULONG _DEVIO_OBJECT_HANDLE, *_PDEVIO_OBJECT_HANDLE ;
// Handle for client 
typedef ULONG _DEVIO_CLIENT_OBJECT_HANDLE, *_PDEVIO_CLIENT_OBJECT_HANDLE;
// 
typedef USHORT _DEVIO_CLIENT_HANDLE, *_PDEVIO_CLIENT_HANDLE ;

// Handle in discovery requests-responses 
typedef PVOID DEVIO_DISCOVERY_OBJECT_HANDLE	;
typedef DEVIO_DISCOVERY_OBJECT_HANDLE *PDEVIO_DISCOVERY_OBJECT_HANDLE;

// Data Base (DB) memory
typedef struct s_DEVIO_MEMORY{
	UCHAR			aucName[DEVIO_LEN_OBJECT_NAME+1];
	UCHAR			aucMemShrName[DEVIO_LEN_OBJECT_NAME+1];
	USHORT			usType;
	SIZE_T			usSizeofStruct;
	BOOL			bFileMapped;
	DEVIO_OBJECT_NUMBER	ulNumber;
	ULONG			ulCapacity;
	HANDLE			hMappedFile;
	HANDLE			hFileMapping;
	_DEVIO_PSTRUCT	sMem;
	}_DEVIO_MEMORY, *_PDEVIO_MEMORY;

//																		      
//  Dictionnary & DATA	HANDLE		 												      
//----------------------------------------------------------------------------
#define DEVIO_INTERNAL_DEBUG	0x01

typedef struct s_DevIOIdentity{
	UCHAR					aucName[DEVIO_LEN_OBJECT_LONG_NAME+1]; // Name
	_DEVIO_OBJECT_HANDLE	hObjectHandle;			// devio Handle
	USHORT					usObjectType;			// Type
	DEVIO_OBJECT_NUMBER		ulObjectNumber;			// Number in Type
	USHORT					usObjectType2Double;	// Type qui tient compte de la conversion ou non
	USHORT					usBufferObjectType;		// Type of objects in array
	USHORT					usBufferLengthMax;		// Length in bytes
}_DEVIO_ID, *_PDEVIO_ID;

typedef struct s_DevIODico{
	UCHAR					aucName[DEVIO_LEN_OBJECT_NAME+1]; // Name
	_DEVIO_OBJECT_HANDLE	hObjectHandle;			// devio Handle
	USHORT					usObjectType;			// Type
	DEVIO_OBJECT_NUMBER		ulObjectNumber;			// Number in Type
	USHORT					usInternalState;		// reserved
	USHORT					usBufferObjectType;		// Type of objects in array
	USHORT					usBufferLengthMax;		// Length in bytes
}_DEVIO_RECORD_DICTIONNARY,*_PDEVIO_RECORD_DICTIONNARY;

typedef struct s_DevIOOtherIdentity{
	_DEVIO_OBJECT_HANDLE	hOPCHandle;			// OPC Handle
	_DEVIO_OBJECT_HANDLE	hDDEHandle;			// DDE Handle
	_DEVIO_OBJECT_HANDLE	hClientHandle;		// C SOFWARE Handle
}_DEVIO_OTHER_ID, *_PDEVIO_OTHER_ID;

typedef struct s_DevIOAddress{
	UCHAR aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR aucBlocAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR aucIOAddress[DEVIO_LEN_ADDRESS+1];
}_DEVIO_ADDRESS, *_PDEVIO_ADDRESS;


#pragma pack(1)
typedef struct s_DEVIO_DATA_PASSPORT{
	USHORT				usDBVersion;
	// identity, according dictionnary
	_DEVIO_ID			sId ;				
   	// board there is the interface, 
	// or DEVIO_UNSIGNIFIANT
	DEVIO_OBJECT_NUMBER	ulNumBoard;	
	_PDEVIO_BOARD		psBoard    ;
	// Num channel we use to do echange
	// for this data, or DEVIO_UNSIGNIFIANT
	DEVIO_OBJECT_NUMBER	ulNumChannel ;
	_PDEVIO_CHANNEL		psChannel	;
	// Num channel interface in the board
	// we use for this data
	DEVIO_OBJECT_NUMBER	ulNumChannelInterface ;
	_PDEVIO_CHANNEL_INTERFACE	psChannelInterface ;
	// Number of equipement interface we use
	// to do the echange, or DEVIO_UNSIGNIFIANT
	DEVIO_OBJECT_NUMBER	ulNumEquipmentInterface;
	_PDEVIO_EQUIPMENT_INTERFACE	psEquipmentInterface;
	// Number of equipement who drive the data,
	// or DEVIO_UNSIGNIFIANT
	DEVIO_OBJECT_NUMBER	ulNumEquipment;
	_PDEVIO_EQUIPMENT	psEquipment ;
	// Number of the Bloc or DEVIO_UNSIGNIFIANT
	DEVIO_OBJECT_NUMBER	ulNumBloc;
	_PDEVIO_BLOC		psBloc;
	// DB structure adress, according object type
	_DEVIO_PSTRUCT		sMem;
}_DEVIO_PASSPORT, *_PDEVIO_PASSPORT;
#pragma pack()


//
// End initialisation conditions
//
typedef struct s_DevIOEndInitialisation{
	USHORT usNumInterfaceEquipment ;
	USHORT usNumInterfaceChannel ;
	USHORT usNumOfInitialWrite ;
	USHORT usNumOfInitialRead ;
}_DEVIO_END_INITIALISATION, *_PDEVIO_END_INITIALISATION ;
			
// Object value
//----------------------------------------------------------------------------
typedef struct s_DevIOBuffer{
	// communication object type, in buffer : CHAR,INT..
	USHORT	usObjectType;
	USHORT	usLengthMax;
	USHORT	usLength;
	PVOID	pvData;		
}_DEVIO_BUFFER, *_PDEVIO_BUFFER;


#pragma pack(1)
typedef union u_DEVIO_VALUE{
	BOOL			b;
	BYTE			by;
	UCHAR			uc;
	CHAR			c;
	USHORT			us;
	SHORT			s;
	UINT			ui;
	INT				i;
	ULONG			ul;
	LONG			l;
	ULONG64			ull;
	LONG64			ll;
	FLOAT			f;
	DOUBLE			d;
	_DEVIO_TIME		sTime;
	_DEVIO_BUFFER	sBuffer;	// For structures, array ,string...
}_DEVIO_VALUE,	*_PDEVIO_VALUE	;
#pragma pack()

//
//	Status Board, equipment, Channel
//
//----------------------------------------------------------------------------
typedef struct s_DevIOStatus{
	USHORT	usBoard ;
	USHORT	usChannelInterface;
	USHORT	usChannel ;
	USHORT	usEquipmentInterface;
	USHORT	usEquipment;
	INT		iFreeCodification;
}_DEVIO_STATUS , *_PDEVIO_STATUS ;


// Clients free Extension 
//----------------------------------------------------------------------------
#define DEVIO_EXTENSION_FLAG_LAST_GET 0x01

#pragma pack(1)
typedef struct s_DEVIO_Extension{
   _DEVIO_CLIENT_HANDLE	hDevIOClient ;      // owner : <DEVIO_UNSIGNIFIANT> = DEVIO SERVER,
											//		   <1-> N> : Your applications
   ULONG			ulReference ;			// Handle, reference, .... 
   PVOID			pNext;					// Next extension 
   PVOID			pData;					// data 
   USHORT			usFlags;				// FIRST, NEXT..
}_DEVIO_EXTENSION, *_PDEVIO_EXTENSION;
#pragma pack()


//
// Event
//------------------------------------------------------------------------------
typedef struct s_DevIOEvent _DEVIO_EVENT,*_PDEVIO_EVENT;

//
// call back functions, call on event
//
typedef USHORT (*_PDEVIO_FCT_CALL_BACK) (_DEVIO_OBJECT_HANDLE hDevIOHandle,
										 _DEVIO_CLIENT_HANDLE hClientHandle,
										 _PDEVIO_EVENT,_PDEVIO_EXTENSION);

typedef struct s_DEVIO_Call_Back _DEVIO_CALL_BACK,*_PDEVIO_CALL_BACK ;
//
// Multipe Call Back Functions on event
//
struct s_DEVIO_Call_Back{
	_DEVIO_CLIENT_HANDLE	hDevIOClient ;
	_PDEVIO_FCT_CALL_BACK	pFctCallBack;
	_PDEVIO_CALL_BACK		pNext;
};


//
//	link between data
//--------------------------------------------------------------------------------
typedef struct _DevOutputLink{
		BOOL					bInhibition;
		_DEVIO_OBJECT_HANDLE	hHandleOutput;
		}_DEVIO_OUTPUT_LINK,*_PDEVIO_OUTPUT_LINK;

typedef struct s_DEVIO_IO_LINK{
	USHORT				usNumberOfOutput;
	_DEVIO_OUTPUT_LINK	asOutputLink[DEVIO_MAX_IO_LINK];
}_DEVIO_IO_LINK, *_PDEVIO_IO_LINK;

//
// For events and clients
//----------------------------------------------------------------------------
#pragma pack(1)
struct s_DEVIO_OBJECT_HEADER{
	UCHAR					aucName[DEVIO_LEN_OBJECT_NAME+1];
		// handle
	_DEVIO_OBJECT_HANDLE	hHandle;								
	// RAZ and Clients OPC,DDE informations 
	ULONG64					ulClients;
	ULONG64					ulClientsEx;
	ULONG64					ulArchiveClients;
	// familly for even (0-255)
    USHORT					usEvenFamilly;
	// Free Application Extension
	_PDEVIO_EXTENSION		pExtension;						
    //
	_PDEVIO_CALL_BACK		psFctCallBack ;
	// communication status or state
	USHORT					usStatus;
	// time 
	_DEVIO_TIME				sTime;
	// routages information 
	_PDEVIO_IO_LINK			psOutputLink;
};
#pragma pack()

#pragma pack(1)
struct s_DEVIO_OBJECT_HEADER_IO{
	// Equipment
	DEVIO_OBJECT_NUMBER	ulEquipmentNumber;
	// Bloc in equipment 
	DEVIO_OBJECT_NUMBER	ulBlocNumber;
	// Pimay Address
	UCHAR				aucAddress[DEVIO_LEN_ADDRESS+1];
	// parameters, specifics, information..
	UCHAR				aucParameters[DEVIO_LEN_OBJECT_PARAMETERS+1];
	//	Type of I/O : input, input/output, output
    USHORT				usIOType;
	// R/W Périodicity 
	ULONG				ulPeriodicity;
};
#pragma pack()

#pragma pack(1)
struct s_DEVIO_OBJECT_GLOBAL_HEADER_IO{
	_DEVIO_OBJECT_HEADER	sHeader;
	_DEVIO_OBJECT_HEADER_IO	sHeaderIO;
};
#pragma pack()

#pragma pack(1)
struct s_DEVIO_VERSION_DB {
	ULONG ulVersionDb;
};
#pragma pack()

//
//	Channel interface (modems, internet, RS485...
//----------------------------------------------------------------------------
#pragma pack(1)
struct s_DEVIO_CHANNEL_INTERFACE {
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// Driver name (file)
    UCHAR					aucDirFile[MAX_PATH+1]; 
	// Windows NT handle : DLL Handle....
	HANDLE					hWntHandle ;
	// specifics arguments (debuf
    UCHAR					aucArguments[DEVIO_LEN_ARGUMENTS+1];	
	// Channel Type  : enum	DEVIO_Links
    USHORT					usType;
	// Display screen
	BOOL					bScreen;
	};
#pragma pack()

#pragma pack(1)
struct s_DEVIO_BOARD {
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// board adress
    UCHAR				aucAddress[DEVIO_LEN_ADDRESS+1];
	// specifics parameters (adresse..)
    UCHAR				aucParameters[DEVIO_LEN_PARAMETERS+1];	
	// board Type  : UC, ARTIC...
    USHORT				usType;
	};
#pragma pack()

//
//	CHANNEL PARAMETERS
//----------------------------------------------------------------------------

#define DEVIO_PARITY_NO		0
#define DEVIO_PARITY_ODD	1
#define DEVIO_PARITY_EVEN	2
#define DEVIO_PARITY_MARK	3
#define DEVIO_PARITY_SPACE	4

#define DEVIO_STOPBITS_1	0
#define DEVIO_STOPBITS_1_5	1
#define DEVIO_STOPBITS_2	2

#define DEVIO_DTR_CONTROL_DISABLE		0
#define DEVIO_DTR_CONTROL_ENABLE		1
#define DEVIO_DTR_CONTROL_HANDSHAKE     2

#define DEVIO_RTS_CONTROL_DISABLE		0
#define DEVIO_RTS_CONTROL_ENABLE		1
#define DEVIO_RTS_CONTROL_HANDSHAKE     2
#define DEVIO_RTS_CONTROL_TOGGLE		3

#pragma pack(1)
struct s_DEVIO_CHANNEL_PARAMETERS{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
    UCHAR					aucParameters[DEVIO_LEN_PARAMETERS+1];	
	// speed : 19200,9600, 4800..Parity
    ULONG					ulSpeed;
	// Parity : 0 : no, 1 : odd, 2 : even
    USHORT					usParity;		
	// stop bits : 0:1  1:1,5  2:2
    USHORT					usStopBits;
	// Data 5,7,8
	USHORT					usData;
	// time according for no activity détection
    ULONG					ulInactivityDetectionDelay;
	// max time session
    ULONG					ulTimeOutSession;
	// RTS (request-to-send) flow control. 
	// This member can be one of the following values:
	// RTS_CONTROL_DISABLE Disables the RTS line when the device is opened 
	//						and leaves it disabled. 
	// RTS_CONTROL_ENABLE Enables the RTS line 	when the device is opened 
	//						and leaves it on. 
	// RTS_CONTROL_HANDSHAKE Enables RTS handshaking. The driver raises the RTS 
	//				line when the "type-ahead" (input) buffer is less than 
	//				one-half full and lowers the RTS line when the buffer is more 
	//				than three-quarters full. 
	BYTE					byRtsFlowControl;
	// Indicates whether the CTS (clear-to-send) signal is monitored for output 
	// flow control. 
	// If this member is TRUE and CTS is turned off, output is suspended until 
	// CTS is sent again. 
	BOOL					bCtsFlowControl;
	// Indicates whether the DSR (data-set-ready) signal is monitored for output 
	// flow control.
	// If this member is TRUE and DSR is turned off, output is suspended until 
	// DSR is sent again.	
	BOOL					bDsrFlowControl;
	// DTR (data-terminal-ready) flow control. This member can be one of the 
	// following values
	// DTR_CONTROL_DISABLE Disables the DTR line when the device is opened 
	//						and leaves it disabled. 
	// DTR_CONTROL_ENABLE Enables the DTR line when the device is 
	//						opened and leaves it on. 
	// DTR_CONTROL_HANDSHAKE Enables DTR handshaking.  
	BYTE					byDtrFlowControl;
	// Indicates whether the communications driver is sensitive to the state 
	// of the DSR signal. If this member is TRUE, the driver ignores any bytes 
	// received, unless the DSR modem input line is high. 
	BOOL					bDsrSensitivity;
	// Not used
	BOOL					TXContinueOnXoff ;
	// Indicates whether XON/XOFF flow control is used during transmission. 
	// If this member is TRUE, transmission stops when the XoffChar character is 
	// received and starts again when the XonChar character is received. 
	BOOL					bOutXonXoff ;
	// Indicates whether XON/XOFF flow control is used during reception. 
	// If this member is TRUE, the XoffChar character is sent when the input buffer 
	// comes within XoffLim bytes of being full, and the XonChar character is sent 
	// when the input buffer comes within XonLim bytes of being empty. 
	BOOL					bInXonXoff ;
	// Not used
	BOOL					bErrorChar ;
	BOOL					bNull;
	// Minimum number of bytes allowed in the input buffer before flow control is 
	// activated to inhibit the sender.
	// Note that the sender may transmit characters after the flow control signal 
	// has been activated, so this value should never be zero. 
	// This assumes that either XON/XOFF, RTS, or DTR input flow control is 
	// specified in bInXonXoff, bRtsFlowControl, or bDtrFlowControl. 
	USHORT					usXonLimit;
	// Maximum number of bytes allowed in the input buffer before flow control is 
	// activated to allow transmission by the sender. This assumes that either 
	// XON/XOFF, RTS, or DTR input flow control is specified in bInXonXoff,
	// bRtsFlowControl, or bDtrFlowControl.
	// The maximum number of bytes allowed is calculated by subtracting 
	// this value from the size, in bytes, of the input buffer. 
	USHORT					usXoffLimit;
	// Value of the XON character for both transmission and reception
	BYTE					byXonChar;
	// Value of the XOFF character for both transmission and reception. 
	BYTE					byXoffChar;
	// not used : Value of the character used to replace bytes received with a parity error. 
	BYTE					byErrorChar ;
	//  not used :Value of the character used to signal the end of data. 
	BYTE					byEofChar ;
	// not used : Value of the character used to signal an event. 
	BYTE					byEvtChar ;
	};

#pragma pack()

//
// CHANNEL.
//-------------------------------------------------------------------------
#pragma pack(1)
struct s_DEVIO_CHANNEL{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// see s_DEVIO_CHANNEL_INTERFACE 
	DEVIO_OBJECT_NUMBER		usChannelInterfaceNumber;
	// Windows NT handle : COM1 Handle....
	HANDLE					hWntHandle ;
		// Display screen
	BOOL					bScreen;
	// specifics arguments for driver interface
    UCHAR					aucArguments[DEVIO_LEN_ARGUMENTS+1];	
	// s_DEVIO_BORAD
	DEVIO_OBJECT_NUMBER		usBoardNumber ;
	// default s_DEVIO_CHANNEL_PARAMETERS
    DEVIO_OBJECT_NUMBER		usChannelParametersNumber;
	// if phone : prefix (0,..)
    UCHAR					aucParameters[DEVIO_LEN_PARAMETERS+1] ; 
	// Channel adress : COM1, COM2 or ...
    UCHAR					aucAddress[DEVIO_LEN_ADDRESS+1];
	// Call adress if RTC, ISDN... in use
    UCHAR					aucCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; 
	// Association :  equipment interface for incomming calls
	DEVIO_OBJECT_NUMBER		ausEquipmentInterfaceNumber[DEVIO_MAX_INCOMING_CALL_DESTINATION];
	UCHAR					aucEquipmentInterfaceParameters[DEVIO_MAX_INCOMING_CALL_DESTINATION][DEVIO_LEN_PARAMETERS+1]; 
    };
#pragma pack()

/*																		  */
/* entité de type protocole												  */
/*----------------------------------------------------------------------------*/
#pragma pack(1)
struct s_DEVIO_EQUIPMENT_INTERFACE{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
    UCHAR					aucDirFile[MAX_PATH+1]; 
	// Display screen
	BOOL					bScreen;
	// Windows NT handle
	HANDLE					hWntHandle ;
	// BOARD
	DEVIO_OBJECT_NUMBER		usBoardNumber ;
	// specifics arguments (debug
    UCHAR					aucArguments[DEVIO_LEN_ARGUMENTS+1];	
	// Maximum services in queue.
	USHORT					usNbMaxServices;
	// Number of services currently in queue.
	USHORT					usNbCurrentServices;
	// queues for periodic Read & write
	PVOID					pPeriodicAcces ;
	// if PC is slave: slaves adress (one or several)
    UCHAR					aucSlaves[DEVIO_LEN_PARAMETERS+1];
	// Time out in millisecond (default)
	ULONG					ulTimeOut;
	// 
	USHORT					usMaxRetry;				
    };
#pragma pack()


//
// EQUIPMENT
//--------------------------------------------------------------------------
#pragma pack(1)
struct s_DEVIO_EQUIPMENT {
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	 // Equipment Interface
	DEVIO_OBJECT_NUMBER	ulEquipmentInterfaceNumber;
	// Channel Type  : enum	DEVIO_Links
    USHORT				usLinkType;
	// Time out in millisecond 
	ULONG				ulTimeOut;
	//
	USHORT				usMaxRetry;				
	// adress of the equipment.
	UCHAR				aucAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	// parameters
    UCHAR				aucParameters[DEVIO_LEN_PARAMETERS+1] ; 
	// Security access
	UCHAR				aucUser[DEVIO_LEN_USER+1];
	UCHAR				aucPassword[DEVIO_LEN_PASSWORD+1];
	// Call adress if RTC, ISDN...
    UCHAR				aucCallAddress[DEVIO_MAX_CHANNEL_EQ][DEVIO_LEN_CALL_ADDRESS + 1]; 
	// parameters (index in s_DEVIO_CHANNEL_PARAMETERS) for eatch channel
    DEVIO_OBJECT_NUMBER	ausChannelParametersNumber[DEVIO_MAX_CHANNEL_EQ];
	// Channel (index in s_DEVIO_CHANNEL..) if no, DEVIO_UNSIGNIFIANT.
	DEVIO_OBJECT_NUMBER	ausChannelNumber[DEVIO_MAX_CHANNEL_EQ];
	// channel COM1=0, COM2=1...in use : 0xffff : Non connecté.
    DEVIO_OBJECT_NUMBER	usChannelNumberInUse;
	// offset in aucCallAddress, ausChannelNumber, ausChannelNumber
    USHORT				usEquipmentChannelOffset;
	// Connection state DEVIO_BUSY, DEVIO_CONNECT, DEVIO_DISCONNECT
	USHORT				usStateConnection ;
	// IOCTRL control
	USHORT				usNumberOfHistoricalsInProcessSinceLastIOCTRL;
	USHORT				usNumberOfHistoricalsCompleteSinceLastIOCTRL;
	USHORT				usNumberOfHistoricalsUnCompleteSinceLastIOCTRL;
	USHORT				usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL;
	USHORT				usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL;
	USHORT				usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL;
	ULONG				ulContextChannel;
	// IE histo informations
    UCHAR				aucHistoContext[DEVIO_LEN_PARAMETERS+1] ; 
	_DEVIO_TIME			sHistoStartTime;	
	_DEVIO_TIME			sHistoEndTime;	
	// champs de contrôle internes
	USHORT usNbMaxServices;
	USHORT usNbCurrentServices;
	};
#pragma pack()

/*																		  */
/*  En tête d'une structure de type bloc                                      */
/*----------------------------------------------------------------------------*/
#pragma pack(1)
typedef struct s_DEVIO_ELT_BLOCK{ 		
	// Object Type
	USHORT				usObjectType ;
	// Object number in type
	DEVIO_OBJECT_NUMBER	ulObjectNumber ;
	// Object DB Address 
	_DEVIO_PSTRUCT		sMem;
   }_DEVIO_ELT_BLOC, *_PDEVIO_ELT_BLOC;							

struct s_DEVIO_BLOCK {
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// common object informations for I/O
	_DEVIO_OBJECT_HEADER_IO	sHeaderIO;
	// number of object un the bloc.
	DEVIO_OBJECT_NUMBER	usNumberOfObjects;

	_PDEVIO_ELT_BLOC psIdElt; // pointeur sur les éléments du bloc
	_DEVIO_ELT_BLOC asIdElt[1]; // tableau des éléments du bloc (utilisé pour l'AC)
   };
#pragma pack()
//
//	Objet
//-------------------------------------------------------------------------------

#pragma pack(1)
struct s_DEVIO_DATA_1 {
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// common object informations for I/O
	_DEVIO_OBJECT_HEADER_IO	sHeaderIO;
	// value ( readed in the equipment) 
	_DEVIO_VALUE				sElectricalValue;
	// INPUT :  sPhysicalValue = pcEquationBinElec2Phys(sElectricalValue),
	// OUTPUT : sElectricalValue = pcEquationBinPhys2Elec(sPhysicalValue),
	_DEVIO_VALUE				sPhysicalValue;
	// delta for change
	_DEVIO_VALUE		sDelta;
	// reference for change
	_DEVIO_VALUE		sReference;
	// Value for initiaisation seeHeaer usClient.
	_DEVIO_VALUE		sDefaultValue;
	// Elaboration function instructions (>= 5.09)
	PCHAR				pcEquationBinPhys2Elec;
	PCHAR				pcEquationBinElec2Phys;
};
#pragma pack()

#pragma pack(1)
struct s_DEVIO_DATA {
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// common object informations for I/O
	_DEVIO_OBJECT_HEADER_IO	sHeaderIO;
	// value ( readed in the equipment) 
	_DEVIO_VALUE				sElectricalValue;
	// INPUT :  sPhysicalValue = pcEquationBinElec2Phys(sElectricalValue),
	// OUTPUT : sElectricalValue = pcEquationBinPhys2Elec(sPhysicalValue),
	_DEVIO_VALUE				sPhysicalValue;
	// delta for change
	_DEVIO_VALUE		sDelta;
	// reference for change
	_DEVIO_VALUE		sReference;
	// Value for initiaisation seeHeaer usClient.
	_DEVIO_VALUE		sDefaultValue;
	// Elaboration function instructions (>= 5.09)
	PCHAR				pcEquationBinPhys2Elec;
	PCHAR				pcEquationBinElec2Phys;
	USHORT				usSubsamplingRate; // Lsb : 1, 2, 3, 4, 5+, 6, 8*, 10+, 12, 15+, 20+, 24*, 30+, 60+ (*:heures uniquement, +:heures exceptées
										   // Msb : 0=secondes, 1=minutes, 2=heures, 3=jours
	USHORT				usSubsamplingTimeOffsetMin; // en minutes
	_DEVIO_TIME			sHistoSubsamplingTime;
	DOUBLE				dInputScalingFactor; // Electrical => Physical
	DOUBLE				dInputScalingOffset;
};
#pragma pack()

#pragma pack(1)
struct s_DEVIO_PHYSICAL_DATA{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// Equipment
	DEVIO_OBJECT_NUMBER	ulEquipmentNumber;
	// Elaboration function instructions
	PCHAR				pcEquationBin;
	// Value
	DOUBLE				dValue;
	// reference for change
	DOUBLE				dReference;
	// delta for change
	DOUBLE				dDelta;
	// Value for initiaisation seeHeaer usClient.
	DOUBLE				dDefaultValue;
};

struct s_DEVIO_LOGICAL_DATA{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// Equipment
	DEVIO_OBJECT_NUMBER	ulEquipmentNumber;
	// Elaboration function instructions
	PCHAR				pcEquationBin;
	// Value
	BOOL				bValue;
	// reference for change
	BOOL				bReference;
	// Value for initiaisation seeHeaer usClient.
	BOOL				bDefaultValue;
};

typedef struct S_DEVIO_ALARM_BOUND {
	SHORT shSignCompare; // 0= aucun, 1= egal, 2= different, 3= strict (< borne inf, > borne sup), 4= strict ou egal (<= borne inf, >= borne sup)
	DOUBLE dValue; // dans le cas d'une borne constante
	_DEVIO_OBJECT_HANDLE	hHandle; // dans le cas d'une borne variable
} _DEVIO_ALARM_BOUND, *_PDEVIO_ALARM_BOUND;

typedef struct S_DEVIO_ALARM_DATA_INSTANCE {
	DEVIO_OBJECT_NUMBER usNumAlarm;
    USHORT usNumInstance;
    USHORT usState;
    _DEVIO_TIME timeActivation;
    _DEVIO_TIME timeChangeLastState;
    DOUBLE dValueSource;
    _DEVIO_TIME timeSource;
} _DEVIO_ALARM_DATA_INSTANCE, *_PDEVIO_ALARM_DATA_INSTANCE;

struct s_DEVIO_ALARM_DATA {
	_DEVIO_LOGICAL_DATA sLogical;
	USHORT usSourceType;
	DEVIO_OBJECT_NUMBER usSourceID;
	ULONG ulSourceHandle;
	SHORT shOnStateAlarm; // 0= etat 0, 1= etat 1, -1= pas alarme sur etat
	BOOL bPulseFront; // True = front montant
	BOOL bPulseBack; // True = front descendant
	SHORT shAcknowledgement; // 0= non, 1= oui, -1= sans interet
	SHORT shEndIntervention; // 0= non, 1= oui, -1= sans interet
	_DEVIO_ALARM_BOUND sBoundInferior;
	_DEVIO_ALARM_BOUND sBoundSuperior;
	USHORT usLogicalOperator;
	USHORT usMaskType;
	DEVIO_OBJECT_NUMBER usMaskID;
	ULONG ulMaskHandle;
	ULONG ulDelayAlarmActivation;
	ULONG ulDelayAlarmDeactivation;
	CHAR achAlarmMessageActive[MAX_PATH + 1];
	CHAR achAlarmMessageUnactive[MAX_PATH + 1];
	BOOL bResetInstances;
};

struct s_DEVIO_COUNTERS_DATA{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// Equipment
	DEVIO_OBJECT_NUMBER	ulEquipmentNumber;
	// last equation result
	BOOL				bEquationResult ;
	// Elaboration function instructions
	PCHAR				pcEquationBin;
	// Front Type (UP, Down or UP and Down)
	USHORT				usFrontType;
	// value
	_DEVIO_VALUE		sValue;
	DOUBLE				adValue[DEVIO_MAX_HOURS];
	// reference for change
	DOUBLE				adReference[DEVIO_MAX_HOURS];
	// delta for change
	DOUBLE				adDelta[DEVIO_MAX_HOURS];
	// Value for initiaisation seeHeaer usClient.
	DOUBLE				adDefaultValue[DEVIO_MAX_HOURS];
};

struct s_DEVIO_CHRONOMETERS_DATA{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// Equipment
	DEVIO_OBJECT_NUMBER	ulEquipmentNumber;
	// last start equation result
	BOOL				bEquationStartResult ;
	// Elaboration function instructions start
	PCHAR				pcEquationStartBin;
	// Stop Front Type (UP, Down or UP and Down)
	USHORT				usStartFrontType;
	// last stop equation result
	BOOL				bEquationStopResult ;
	// Elaboration function instructions stop
	PCHAR				pcEquationStopBin;
	// Stop Front Type (UP, Down or UP and Down)
	USHORT				usStopFrontType;
	// Values
	BOOL				bRun ;
	// value
	_DEVIO_VALUE		sValue;
	DOUBLE				adValue[DEVIO_MAX_HOURS];
	// reference for change
	DOUBLE				adReference[DEVIO_MAX_HOURS];
	// delta for change
	DOUBLE				adDelta[DEVIO_MAX_HOURS];
	// Value for initiaisation seeHeaer usClient.
	DOUBLE				adDefaultValue[DEVIO_MAX_HOURS];
};

// Clients Script C function extention.
typedef VOID (*_PDEVIO_SCRIPT_EXTENSION)(PSZ pszScriptName[],PSZ pszDataName[],
						 _DEVIO_VALUE sValue,_DEVIO_TIME sDateTime,_DEVIO_STATE usState);
						 

#pragma pack()

#pragma pack(1)
typedef struct s_DevIO_File_Attributs{
	// File Command see DEVIO_FILE_COMMAND
	enum e_DEVIO_IOCTRL	usIoCtrl ;
	// Value
	UCHAR				aucDirFileSource[MAX_PATH+1];
	UCHAR				aucDirFileEquipment[MAX_PATH+1];
	ULONG				ulSize;
	ULONG				ulLastAccessTime;
	ULONG				ulPositionLow;
	ULONG				ulPositionHigh;
}_DEVIO_FILE_ATTRIBUTS, *_PDEVIO_FILE_ATTRIBUTS;


struct s_DEVIO_FILE_DATA {
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// common object informations for I/O
	_DEVIO_OBJECT_HEADER_IO	sHeaderIO;
	// file attributs
	_DEVIO_FILE_ATTRIBUTS	sFileAttributs;
};

#pragma pack()

// Equipment historicals datas

// Historical Link
typedef  struct   s_DEVIO_HISTORICAL_LINK{
	BOOL		bLongName;
	UCHAR		aucName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	DEVIO_DISCOVERY_OBJECT_HANDLE	hData;
	UCHAR		aucBlocAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR		aucDataAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR		aucLinkAddress[DEVIO_LEN_ADDRESS+1];
}_DEVIO_HISTORICAL_LINK, *_PDEVIO_HISTORICAL_LINK;


#pragma pack(1)
typedef struct s_DevIO_historical_Attributs{
	// File Command see DEVIO_FILE_COMMAND
	enum e_DEVIO_IOCTRL	usIoCtrl ;
	// Value
	UCHAR				aucDirFileSource[MAX_PATH+1];
	UCHAR				aucDirFileEquipment[MAX_PATH+1];
	_DEVIO_TIME			sStartTime;	
	_DEVIO_TIME			sEndTime;	
	CHAR				achIEContext[DEVIO_LEN_PARAMETERS+1];
}_DEVIO_HISTORICAL_ATTRIBUTS, *_PDEVIO_HISTORICAL_ATTRIBUTS;

struct s_DEVIO_HISTORICAL_DATA {
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// common object informations for I/O
	_DEVIO_OBJECT_HEADER_IO	sHeaderIO;
	_DEVIO_HISTORICAL_ATTRIBUTS		sHistoAttributs;
};
#pragma pack()


//
// Object: Day Time
//----------------------------------------------------------------------------
#pragma pack(1)

typedef struct s_DevIO_Day_Time_Values{
	_DEVIO_TIME			sTime ;
	USHORT				usDay ;
	USHORT				usMonth ;
	USHORT				usYear ;
	USHORT				usHour ;
	USHORT				usMinute ;
	USHORT				usSecond ;
	USHORT				usNumDayInWeek ;
	USHORT				usNumWeekInYear ;
}_DEVIO_DAY_TIME_VALUE, *_PDEVIO_DAY_TIME_VALUE ;

struct s_DEVIO_DAY_TIME_DATA{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// common object informations for I/O
	_DEVIO_OBJECT_HEADER_IO	sHeaderIO;
	// Address
	UCHAR				aucDayAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucMonthAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucYearAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucHourAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucMinuteAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucSecondAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucNumDayInWeek[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucNumWeekAddress[DEVIO_LEN_ADDRESS+1];
	// Values
	_DEVIO_DAY_TIME_VALUE	sDayTime ;
	// delta for change
	_DEVIO_VALUE		sDelta;
	//	Type of I/O
    USHORT				usIOType;
	ULONG				ulPeriodicity;
	USHORT				usPriority;
    };
#pragma pack()


//
// Object : Historical Data.
//----------------------------------------------------------------------------
typedef struct _DEVIO_CONTEXT_RECORD{
	// Object States
    USHORT				usState;
	//
	_DEVIO_TIME			sTime;
	// Value
	_DEVIO_VALUE		sValue;
	// delta for change
}_DEVIO_CONTEXT_RECORD,*_PDEVIO_CONTEXT_RECORD;


enum e_DEVIO_HistoricalRecordType{
	HISTO_RECORD_TYPE_MEASURE_STATE_ALARM,	//	0: Historique de type Mesures/états et alarmes
	HISTO_RECORD_TYPE_MEASURE_STATE,		//	1: Historique de type Mesures/états
	HISTO_RECORD_TYPE_ALARM,				//	2: Historique de type Alarmes
	HISTO_RECORD_TYPE_EQUIPMENT_CNX,
	HISTO_RECORD_TYPE_EQUIPMENT_DCNX,
	HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN,
	HISTO_RECORD_TYPE_UNKNOWN,
	HISTO_RECORD_TYPE_MAX,
	HISTO_RECORD_TYPE_SUBSAMPLING = 0x8000
};

typedef struct _DEVIO_HISTORICALS_RECORD{
	// data Address in equipement
	UCHAR				aucDataAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucBlocAddress[DEVIO_LEN_ADDRESS+1];
	USHORT				usObjectType;
	// Object States
    USHORT				usState;
	USHORT				usFreeState;
	//
	_DEVIO_TIME			sTime;
	// Value
	_DEVIO_VALUE		sValue;
	USHORT				usRecordType;
	// delta for change
}_DEVIO_HISTO_RECORD,*_PDEVIO_HISTO_RECORD;


typedef struct s_DEVIO_HISTO_QUEUE{
	_DEVIO_HISTORICAL_ATTRIBUTS	sFile;
	DEVIO_OBJECT_NUMBER	usNumberOfElements;		// Number of record (struct) in queue
	_DEVIO_HISTO_RECORD  sRecord[1];		
   }_DEVIO_HISTO_QUEUE,*_PDEVIO_HISTO_QUEUE;

// Io Ctrl for free request, files...
typedef struct s_DevIOIOCrtl{
	USHORT	usClass;			// IO Ctrl class
	USHORT	usFunction;			// IO Ctrl function in class
	ULONG	usInputLength ;		// In bytes
	PVOID	pvInput ;		// spécifif data, set by applications
	USHORT	usOutputLength ;		// In bytes
	PVOID	pvOutput ;		// spécifif data, set by interfaces	
}_DEVIO_IOCTRL, *_PDEVIO_IOCTRL;


enum e_DEVIO_IO_CTRL_CLASS{ //  CLASS IO CTRL reserved 65000 -> 65535 : dont'use them
	DEVIO_RID = 65000,		
	DEVIO_IOCTRL_CLASS_SET,		
	DEVIO_IOCTRL_CLASS_GET,		
};

enum e_DEVIO_IO_CTRL_FUNCTION{ //  Functions for IOCTRL reserved 65000 -> 65535 
	DEVIO_IOCTRL_FUNCTION_INITIALISATION = 1		,
	DEVIO_IOCTRL_FUNCTION_SEND_MSG		
};


enum e_DEVIO_EVENT_TYPE{
	DEVIO_EVENT_UNDEFINE,
	DEVIO_EVENT_DATA,
	DEVIO_EVENT_HISTORICAL,
	DEVIO_EVENT_DAYTIME,
	DEVIO_EVENT_FILE,
	DEVIO_EVENT_IOCTRL,
	DEVIO_EVENT_TYPE_MAX
};

// Event
typedef struct s_DevIOEvent{
	enum e_DEVIO_EVENT_TYPE	usEventType;				// DATA, HISTORICAL, IOCTRL, FILE
														// see e_DEVIO_EVENT_TYPE;
	// handle					
	_DEVIO_ID				sId;								
	// state 
	_DEVIO_STATE			usState ;
	// time
	_DEVIO_TIME				sTime;
	// familly
	USHORT					usEvenFamilly ;
	union {
		// Value
		_DEVIO_VALUE			sData;					// for single data, array and chrono and counter
		_DEVIO_HISTO_QUEUE		sHistorical;			// for historicals data
		_DEVIO_DAY_TIME_VALUE	sDayTime;				// for equipment day and time 
		_DEVIO_FILE_ATTRIBUTS	sFile;					// for files
		_DEVIO_IOCTRL			sIoCtrl;				// for I/O control	
	}uValue;
}_DEVIO_EVENT,*_PDEVIO_EVENT;



// link between 2 objects 
typedef struct s_DevIOObjectLink{
	USHORT				usOriginObjectType;			// Type
	DEVIO_OBJECT_NUMBER	ulOriginObjectNumber;		// Number in Type
	USHORT				usDestinationObjectType;	// Type
	DEVIO_OBJECT_NUMBER	ulDestinationObjectNumber;	// Number in Type
}_DEVIO_OBJECT_LINK,*_PDEVIO_OBJECT_LINK;

// link between 2 objects 
typedef struct s_DevIOObjectLink2{
	_DEVIO_OBJECT_HANDLE	hOriginObjectHandle; // Handle
	USHORT					usOriginObjectType;			// Type
	DEVIO_OBJECT_NUMBER		ulOriginObjectNumber;		// Number in Type
	USHORT					usDestinationObjectType;	// Type
	DEVIO_OBJECT_NUMBER		ulDestinationObjectNumber;	// Number in Type
	_DEVIO_OBJECT_HANDLE	hDestinationObjectHandle; // Handle
}_DEVIO_OBJECT_LINK2,*_PDEVIO_OBJECT_LINK2;

// link group
typedef struct s_DevIOObjectGroupLink{
	DEVIO_OBJECT_NUMBER	usGroupNumber;
	USHORT				usObjectType;	// Type
	DEVIO_OBJECT_NUMBER	ulObjectNumber;	// Number in Type
}_DEVIO_OBJECTGROUP_LINK,*_PDEVIO_OBJECTGROUP_LINK;

// CT 16.04.07: ajout Link pour tache de connection d'equipement
typedef struct s_DevIOLinkConnection {
	_DEVIO_OBJECT_LINK	sObjectLink;
	USHORT				usMaxRetry;					// Number of try
	ULONG				ulInterval;					// Interval between try
}_DEVIO_LINK_CONNECTION,*_PDEVIO_LINK_CONNECTION;

// @@ BG modif 06 05 2005 Histo Lnk
// link histo
#pragma pack(1)
typedef struct s_DevIOObjectHistoLink{
	DEVIO_OBJECT_NUMBER	ulHistoNumber;
	USHORT		usDataType;	// Type
	DEVIO_OBJECT_NUMBER	usDataNumber;	// Number in Type
	UCHAR		aucBlocAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR		aucDataAddress[DEVIO_LEN_ADDRESS+1];
}_DEVIO_OBJECTHISTO_LINK,*_PDEVIO_OBJECTHISTO_LINK;
#pragma pack()

// version and software informations

typedef struct s_DevIOVersion{
	USHORT usVersion ;
	USHORT usRevision;
	UCHAR  achName[DEVIO_LEN_OBJECT_NAME+1];
	UCHAR  achId[MAX_PATH+1];
	UCHAR  achPackNumber[DEVIO_LEN_OBJECT_NAME+1];
	UCHAR  achDataBaseVersion[DEVIO_LEN_OBJECT_NAME+1];
}_DEVIO_VERSION, *_PDEVIO_VERSION;




#pragma pack(1)

enum e_DEVIO_TASK_TYPE{
	DEVIO_TASK_WINDOWS_PROGRAM = 1,	// windows programs : .exe, .bat...
	DEVIO_TASK_SCRIPT,				// DevI/O scripts (cf DEV/IO langage )
	DEVIO_TASK_INHIBITION,			// inhibition with planification
	DEVIO_TASK_READ,				// read with planification
	DEVIO_TASK_CONNECTION,			// equipment connection
	DEVIO_MAX_TYPE_TASK
};

// Task control flags
#define DEVIO_TASK_CTRL_START			0x01	// 0 = STOP
#define DEVIO_TASK_CTRL_APERIODIC		0x02	// Run once

struct s_DEVIO_TASK{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	enum e_DEVIO_TASK_TYPE	usType;	 // enum e_DEVIO_TASK_TYPE : task type : script, program..
	// task file : DEVIO script , WINDOWS programs, Inhibition..
	UCHAR					aucDirFile[MAX_PATH+1];
	UCHAR					aucArguments[MAX_PATH+1];
	UCHAR					aucWorkingPath[MAX_PATH+1];
	// Task courant Control and state : start, stop, périodic, one shot...
	ULONG					ulControl;
	BOOL	bSynchrone;
	// task planification
	_DEVIO_DAY_TIME_VALUE	sDayTimeStart;
	_DEVIO_DAY_TIME_VALUE	sDayTimeStop;
	// Windows NT handle :  Process...
	HANDLE					hWntHandle ;
	// Exit code
	//DOUBLE					dExitCode;
	BOOL	bPeriodic;
	UCHAR	ucTimeZone;
};

#pragma pack()

struct s_DEVIO_GROUP{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	// Equipment
	DEVIO_OBJECT_NUMBER	usEquipmentNumber;
};

struct s_DEVIO_SCRIPT{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
};

struct s_DEVIO_FUNCTION{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	CHAR					pszLibrary[MAX_PATH+1];	 // DLL
	CHAR					pszFunction[MAX_PATH+1]; // Function in DLL
	PVOID					pFunction;				 // function pointer
};

struct   s_DEVIO_GROUP_CONTEXT{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	ULONG			ulTimeBefore;		// before trigger
	ULONG			ulTimeAfter;		// after trigger
	USHORT			usTriggerType;		// object type (BOOL, LOGICAL)
	DEVIO_OBJECT_NUMBER	usTriggerNumber;	// object number in type
	ULONG			ulTimeTriggerSet;	// time of last trigger set
};

typedef struct s_DevIODot{
	DOUBLE dX ;
	DOUBLE dY ;
}_DEVIO_CURVE_DOT, *_PDEVIO_CURVE_DOT;

typedef struct s_DEVIO_CURVE_XY{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	USHORT					usNumberOfDots ;	// number of dots (X,Y)
	_DEVIO_CURVE_DOT		sDots[1];			// array of dots (X,Y) Y=FCT(X)
}_DEVIO_CURVE_XY, *_PDEVIO_CURVE_XY;

typedef struct s_DEVIO_CURVE_Z{
	UCHAR					aucCurveName[DEVIO_LEN_OBJECT_NAME+1]; // Name of the curve
	_DEVIO_OBJECT_HANDLE	hCurveHandle;		// Handle of the a curves  Y'=FCT(X)						
	DOUBLE					dZ;					// associate value Z	   Y=Fct(X,Z);
}_DEVIO_CURVE_Z, *_PDEVIO_CURVE_Z;

typedef struct s_DEVIO_CURVE_XYZ{
	// common object informations
	_DEVIO_OBJECT_HEADER	sHeader;
	USHORT					usNumberOfCurves ;	// number of curves
	_DEVIO_CURVE_Z			sCurve[1];			// array of Curves + Z
}_DEVIO_CURVE_XYZ, *_PDEVIO_CURVE_XYZ;;

// Discovery
typedef struct s_DevIOSrvEquipmentDiscoveryObjectOthersParameters{
	enum e_DevioIdParameters	usID;			// Identifiant numérique du paramètres, "normalisé" dans DevI/O ..(cf enum)
	PCSTR						pszValue;		// Valeur du paramètre, codée en ASCII, terminée par '/0'
}DEVIO_DISCOVERY_OTHERS_PARAMETERS,*PDEVIO_DISCOVERY_OTHERS_PARAMETERS ;


//
// Commandes in line
//-----------------------------------------------------------------------------
#define DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER	"?"
#define DEVIO_CMD_IN_LINE_TCPIP_START			'{'
#define DEVIO_CMD_IN_LINE_TCPIP_END				'}'

#define DEVIO_CMD_IN_LINE_OPTIONS			"OPTIONS"		// Options
#define DEVIO_CMD_IN_LINE_DEBUG				"DEBUG"			// Debug on / off et autre
#define DEVIO_CMD_IN_LINE_CNX				"CNX"			// DevIOConnect
//CMD  = CNX<IdCmd> <Name> [<Handle> <Acces> <RetryNumber> <SessionTime> <InactivityDelay>]
//RESP = CNX<IdCmd> <Error> [<Name> <Handle> <TimeT> <Ms> <BoardStatus> <ChannelInterfaceStatus> <EquipmentInterfaceStatus> <ChannelStatus> <EquipmentStatus> <ChannelName>]
#define DEVIO_CMD_IN_LINE_DCNX				"DCNX"			// DevIODisconnect
// DCNX<IdCmd> <EquipmentName> [<EquipmentHandle> <Acces>]
#define DEVIO_CMD_IN_LINE_VER				"VERSION"		// DevIOVersion	
#define DEVIO_CMD_IN_LINE_SUSPEND			"SUSPEND"		// DevIOSuspend
#define DEVIO_CMD_IN_LINE_RESUME			"RESUME"		// DevIOResume
#define DEVIO_CMD_IN_LINE_EVENT_START		"EVTSTART"		// DevIOEvent start
#define DEVIO_CMD_IN_LINE_EVENT_STOP		"EVTSTOP"		// DevIOEvent stop
#define DEVIO_CMD_IN_LINE_EVENT				"EVENT"			// DevIOEvent 
#define DEVIO_CMD_IN_LINE_READ				"READ"			// DevIORead
#define DEVIO_CMD_IN_LINE_WRITE				"WRITE"			// DevIOWrite
#define DEVIO_CMD_IN_LINE_FILE				"FILE"			// DevIOFile
#define DEVIO_CMD_IN_LINE_HISTO				"HISTO"			// DevIOHistorical
#define DEVIO_CMD_IN_LINE_READ_DAYTIME		"READ_DTIME"	// DevIOReadDayTime
#define DEVIO_CMD_IN_LINE_WRITE_DAYTIME		"WRITE_DTIME"	// DevIOWriteDayTime
#define DEVIO_CMD_IN_LINE_READ_PERIODIC		"PERIOD_READ"	// DevIOReadPeriodical
//#define DEVIO_CMD_IN_LINE_WRITE_PERIODIC	"PERIOD_WRITE"	// DevIOWritePeriodical
#define DEVIO_CMD_IN_LINE_ARCHIVE			"ARCHIVE"		// DevIOArchive
#define DEVIO_CMD_IN_LINE_STOP				"STOP"			// DevIOStop

// options in lines
#define DEVIO_CMD_IN_LINE_OPTION_ON			"ON"			// Option ON
#define DEVIO_CMD_IN_LINE_OPTION_OFF		"OFF"			// Option OFF
#define DEVIO_CMD_IN_LINE_OPTION_TEXT		"TEXT"			// Status and states in Text mode
#define DEVIO_CMD_IN_LINE_OPTION_STATUS		"STATUS"		// Status are in responses
#define DEVIO_CMD_IN_LINE_OPTION_DTIME		"DTIME"			// datations are in responses
#define DEVIO_CMD_IN_LINE_OPTION_IDENT		"IDENT"			// Object Identity is in responses
#define DEVIO_CMD_IN_LINE_OPTION_ETEXT		"ETEXT"			// Error code in text


//
// Structures internes à DevI/O pour la gestion des algorithmes
//-----------------------------------------------------------------------------
typedef struct s_ALGO_EXT{
	// Algorithm ID
	USHORT	usIDAlgo;
	// Algorithm parameter
	PVOID	pvParam;
	// Next algorithm
	PVOID	pNext;
}S_ALGO_EXT,*PS_ALGO_EXT;

typedef struct s_ALGO_EXT_LIST{
	// Number of algorithms
	USHORT			usAlgoNb;
	// Algorithms list
	PS_ALGO_EXT		psAlgoExt;
}S_ALGO_EXT_LIST,*PS_ALGO_EXT_LIST;

typedef struct s_DEVIO_ALGO{
	// Loaded DLL ID
	HANDLE		hIDDll;
	// Algo Name
	UCHAR		aucAlgoName[MAX_PATH+1];
	// DLL Name
	UCHAR		aucDllName[MAX_PATH+1];
	// DLL init function
	UCHAR		aucFctInit[MAX_PATH+1];
	// DLL main function
	UCHAR		aucFctMain[MAX_PATH+1];
	// DLL get state of algo function
	UCHAR		aucFctEtat[MAX_PATH+1];
	// DLL Parameter file name
	UCHAR		aucParamFileName[MAX_PATH+1];
	// Pointeur sur les données de paramètres de l'algo
	PVOID		pvParamFile;
	// Taille des paramètres
	ULONG		ulSize;
}_DEVIO_ALGO, *_PDEVIO_ALGO;

// API TCPIP Command in line 
typedef struct _sDevIOCmdInLineOptions{
	unsigned FlagTime:1 ;	
	unsigned FlagStatus:1 ;	
	unsigned FlagId:1 ;	
	unsigned FlagModeText:1 ;	
	unsigned FlagErrorText:1 ;	
}_DEVIO_CMD_RESPONSE_LIGNE_OPTIONS,*_PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS;


typedef VOID (*PDEVIO_APICMDTCPIP_CALLBACK)(PSZ pszCmd, USHORT usOrderNumber,
											PSZ pszParametersOut);

typedef struct{
	USHORT usClientNumber;
	SOCKET sSocketService;
	PDEVIO_APICMDTCPIP_CALLBACK	pDevioApiTcpipCallBack;
	HANDLE	hThread;
	DWORD	dwThreadID;
	BYTE    byLastCmd;
	_DEVIO_CMD_RESPONSE_LIGNE_OPTIONS sOptions;
}DEVIO_APICMDTCPIP_HANDLE, *PDEVIO_APICMDTCPIP_HANDLE; 

typedef struct _TelyoXmlPlanningRequest{
	CHAR achRepFileTimeZoneDll[MAX_PATH+1];
	CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	CHAR achDevIOFileLongName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	_DEVIO_FILE_ATTRIBUTS sFileAttributs;
	BOOL bConnect;
}TELYO_XML_PLANNING_REQUEST, *PTELYO_XML_PLANNING_REQUEST;

typedef struct _TelyoXmlDncRequest{
	CHAR achRepFileDncDll[MAX_PATH+1];
	CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	CHAR achDevIOFileLongName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	CHAR achDevIOObjectName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	_DEVIO_FILE_ATTRIBUTS sFileAttributs;
	BOOL bConnect;
	INT fileType;
}TELYO_XML_DNC_REQUEST, *PTELYO_XML_DNC_REQUEST;

typedef struct _TelyoXmlControlRequest{
	CHAR achRepFileControlDll[MAX_PATH+1];
	CHAR achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	USHORT usIoctrlFunction;
	USHORT usIoctrlResult;
	BOOL bConnect;
	BOOL bDisconnectOnExit;
	BOOL bExitOnError;
	USHORT usChannelState;
	CHAR achChannelName[DEVIO_LEN_OBJECT_LONG_NAME+1];
}TELYO_XML_CONTROL_REQUEST, *PTELYO_XML_CONTROL_REQUEST;

//
// A.P.I Functions
//------------------------------------------------------------------------------

extern DEVIO_API VOID DevIOProcKill (PSZ pszServerName, PSZ pszOwnName);
extern DEVIO_API VOID DevIOProcKillDumpServer (PSZ pszServerName, PSZ pszOwnName, BOOL dumpServer);

extern DEVIO_API USHORT DevioSetGetPathSameLevel (PSZ pszPathLevel, PSZ pszFolder, PSZ pszPathFolder);

extern DEVIO_API USHORT DevIOStart(PSZ pszDataBase, USHORT usInitialisationType,
								   _PDEVIO_CLIENT_HANDLE phDevIOClient);
extern DEVIO_API VOID	DevIOArgument(INT  iArgc,CHAR	  *pcArgv[]);
extern DEVIO_API USHORT DevIOGetVersion(_PDEVIO_VERSION pDevIOVersion);

extern DEVIO_API USHORT DevIOGetIdentity(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										 _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIONumType2Handle(USHORT usObjectType,DEVIO_OBJECT_NUMBER usObjectNumber,
												_PDEVIO_OBJECT_HANDLE psHandle);

extern DEVIO_API USHORT DevioTypeDouble2Type(USHORT usObjectType2Double);

extern DEVIO_API USHORT DevIOAddress2Identity(UCHAR aucEquipmentInterfaceName[],
										 _DEVIO_ADDRESS sDevIOAddress,
										 PSZ pszName,_PDEVIO_OBJECT_HANDLE	phDevIOHandle,
										 _PDEVIO_ID psDevIOId);

extern DEVIO_API VOID DevIOSetDataBasePath(PSZ pszDataBase);


extern DEVIO_API USHORT DevIOGetDescription(PSZ pszName,
							_DEVIO_OBJECT_HANDLE hDevIOHandle, PSZ pszDescription);

extern DEVIO_API USHORT DevIOSetDescription(PSZ pszName,
							_DEVIO_OBJECT_HANDLE hDevIOHandle, PSZ pszDescription);

extern DEVIO_API USHORT	DevIOGetMemoryObjectInDataBase (PVOID	pStartAddress, USHORT usObjectType, 
												        DEVIO_OBJECT_NUMBER usObjectNum,  PVOID *ppAddressObject);

extern DEVIO_API USHORT DevIOSetExtension(PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle, 
										  _DEVIO_CLIENT_HANDLE hDevIOClient, 
										  ULONG ulRefExtension, PVOID pDataExtension);

extern DEVIO_API USHORT DevIOGetExtension(PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle, 
										  _DEVIO_CLIENT_HANDLE hDevIOClient, 
							              ULONG ulRefExtension, PVOID *ppDataExtension);

extern DEVIO_API USHORT DevIOGetFirstExtension(PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle, 
										  _DEVIO_CLIENT_HANDLE hDevIOClient, 
							              ULONG ulRefExtension, PVOID *ppDataExtension);

extern DEVIO_API USHORT DevIOResetExtension(PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle,
							       _DEVIO_CLIENT_HANDLE hDevIOClient, 
							       ULONG ulRefExtension, PVOID pDataExtension);


extern DEVIO_API USHORT DevIOGetNextExtension(PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle, 
										  _DEVIO_CLIENT_HANDLE hDevIOClient, 
							              ULONG ulRefExtension, PVOID *ppDataExtension);

extern DEVIO_API USHORT DevIOSuspend(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									 _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOResume(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									_PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOStateInhibit(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
													_PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT	DevIOInterfaceEquipmentConnectLogicEq(PUCHAR pszEquipmentName);

extern DEVIO_API USHORT DevIOConnect(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									 enum e_DEVIO_Access usAcces,
									 USHORT usDevIORetryNumber,ULONG ulDevIOSessionTime,
									 ULONG  ulDevIOInactivityDelay,
									 _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
									 _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId,
									 PSZ pszConnectionName);

extern DEVIO_API BOOL DevIOStateConnection(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									 _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
									 _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId,
									   PSZ pszConnectionName);

extern DEVIO_API USHORT DevIODisconnect(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										enum e_DEVIO_Access usAcces,
										_PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
										_PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
										 PSZ pszConnectionName);

extern DEVIO_API USHORT DevIORead(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psValue,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOReadDayTime(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_DAY_TIME_VALUE psDayTimeValue,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOWrite(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psValue,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOWriteAllOutput(PSZ pszEquipment,_DEVIO_OBJECT_HANDLE hEquipmentHandle);

extern DEVIO_API USHORT DevIOWriteDayTime(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_DAY_TIME_VALUE psDayTimeValue,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOFile(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_FILE_ATTRIBUTS psFileAttributs,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOHistorical(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_HISTORICAL_ATTRIBUTS psFileAttributs,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOIoControl(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
								enum e_DEVIO_Access usAccess,  _PDEVIO_IOCTRL psIoCtrl,
									_PDEVIO_STATUS pStatus,PUSHORT pusObjectState,
									_PDEVIO_TIME psTime,
									_PDEVIO_ID psDevIOId);


extern DEVIO_API USHORT DevIOActivePeriodic(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
											_PDEVIO_ID psDevIOId);
extern DEVIO_API USHORT DevIODesactivePeriodic(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
											   _PDEVIO_ID psDevIOId);


extern DEVIO_API USHORT DevIOReadPeriodic(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										   enum e_DEVIO_IOCTRL usStartStop,
											ULONG ulPeriodicity,_PDEVIO_ID psDevIOId);

//extern DEVIO_API USHORT DevIOWritePeriodic(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
//										    enum e_DEVIO_IOCTRL usStartStop,
//											ULONG ulPeriodicity,_PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOArchive(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
										   enum e_DEVIO_IOCTRL usStartStop,
										   _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOOutputLinkInhibit(PSZ pszName, _DEVIO_OBJECT_HANDLE	hDevIOHandle, BOOL bInhibit);


extern DEVIO_API USHORT DevIOSetScrip(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									  PSZ pszNameScript,
									  _PDEVIO_OBJECT_HANDLE	hDevIOSriptHandle );

extern DEVIO_API USHORT DevIOSetExtensionScrip(PSZ pszNameScript,
											   _DEVIO_OBJECT_HANDLE	hDevIOSriptHandle,
											   _PDEVIO_SCRIPT_EXTENSION pFunction);

extern DEVIO_API VOID DevIOStartEvent(USHORT usFamillyNumber);

extern DEVIO_API VOID DevIOStopEvent(USHORT usFamillyNumber);

extern DEVIO_API USHORT DevIOWaitEvent(PUSHORT pusNbEventFamilly, PUSHORT *pausFamilly);

extern DEVIO_API USHORT DevIOGetEvent(USHORT usFamilly,PUSHORT pusNumberOfEvent,
															_PDEVIO_EVENT *ppsEventList[],
															PVOID *ppId);

extern DEVIO_API USHORT DevIOFreeEvent(USHORT usNumberOfEvent,_PDEVIO_EVENT psEvent[],
									   PVOID pId);

extern DEVIO_API USHORT DevIOLongName2ShortName(	PSZ pszLongName,
										PSZ pszEquipmentName,
										PSZ pszLevel1Name, PSZ pszLevel0Name);

extern DEVIO_API USHORT DevIOApiCmdTcpIpStart(PSZ pszHost, INT iTcpIpPort,
									   PDEVIO_APICMDTCPIP_CALLBACK pCallBackFunction, 
									   PDEVIO_APICMDTCPIP_HANDLE psDevioCmdHandle);

extern DEVIO_API USHORT DevIOApiCmdTcpIpSend(PDEVIO_APICMDTCPIP_HANDLE psDevioCmdHandle,
										  PSZ Cmd,PSZ pszParametersIn,
										  PUSHORT pusOrderNumber);

extern DEVIO_API USHORT DevIOApiCmdTcpIpStop(PDEVIO_APICMDTCPIP_HANDLE psDevioCmdHandle);


extern DEVIO_API USHORT	DevIoDouble2Value(enum e_DEVIO_IOType usObjectType,DOUBLE dValeur, 
											_PDEVIO_VALUE psData);

extern DEVIO_API USHORT DevIoValue2Double( enum e_DEVIO_IOType usObjectType,
										  _DEVIO_VALUE sData,PDOUBLE pdValeur);

extern DEVIO_API USHORT DevIONumberOfValueInBuffer(_PDEVIO_VALUE psValue);
extern DEVIO_API USHORT DevIOMaxNumberOfValueInBuffer(_PDEVIO_VALUE psValue);
extern DEVIO_API PSZ DevIOTxtValueInBuffer(_PDEVIO_VALUE psValue,USHORT usCmpData);
extern DEVIO_API USHORT DevIoGetSizeType(USHORT usObjectType);

extern DEVIO_API PVOID DevIOAddressOfValueInBuffer(_PDEVIO_VALUE psValue,USHORT usCmpData);

extern DEVIO_API USHORT DevIOReqSetPointers(USHORT usRid,PVOID pRequest);

extern DEVIO_API PSZ DevIOState2Text(enum	e_DEVIO_Status usState);

extern DEVIO_API PSZ DevIOStatus2Text(enum	e_DEVIO_Status usStatus);

extern DEVIO_API PSZ DevIOStructStatus2Text(_DEVIO_STATUS sDevIOStatus);

extern DEVIO_API PSZ DevIOObjectType2Text(enum e_DEVIO_Objects usObjectType);

extern DEVIO_API PSZ DevIORecordType2Text(USHORT usTypeRecord);
extern DEVIO_API PSZ DevIORecordFamily2Text(USHORT usTypeRecord);

extern DEVIO_API PSZ DevIOBoardType2Text(enum e_DEVIO_Board usBoardType);

extern DEVIO_API PSZ DevIOLinkType2Text(enum e_DEVIO_Links usLinkType);

extern DEVIO_API PSZ DevIOAcces2Text(enum e_DEVIO_Access usAccesType);

extern DEVIO_API PSZ DevIOIoType2Text(enum e_DEVIO_IOType usIOType);

extern DEVIO_API PSZ DevIOIoCtrl2Text(enum e_DEVIO_IOCTRL usIoCtrl);

extern DEVIO_API PSZ DevIOValue2Text(enum e_DEVIO_Objects usObjectType,_DEVIO_VALUE sValue);

extern DEVIO_API PSZ DevIODecimalValue2Text(enum e_DEVIO_Objects usObjectType,_DEVIO_VALUE sValue);

extern DEVIO_API PSZ DevIoStopBits2Text(USHORT usStopBits);

extern DEVIO_API PSZ DevIoParity2Text(USHORT usParity);

extern DEVIO_API PSZ DevIOHour2Text(enum e_DEVIO_HOURS usIndex);

extern DEVIO_API PSZ DevIOFirstNLast2Text(enum e_DEVIO_FirstLastAcces usFirtsNLastAcces);

extern DEVIO_API BOOL DevIOChannelStatusIsError(enum e_DEVIO_Status usStatus);

extern DEVIO_API USHORT DevIODebug(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
								   USHORT usControl);

extern DEVIO_API USHORT DevIOStop(_DEVIO_CLIENT_HANDLE hDevIOClient);
extern DEVIO_API USHORT DevIOStop2(_DEVIO_CLIENT_HANDLE hDevIOClient, BOOL cleanStop, BOOL stopOPC);

extern DEVIO_API USHORT DevIOSetArchiveLife(ULONG ulNumberOfDay);
extern DEVIO_API PSZ DevIOSetGetArchivePath(PSZ pszArchivePath);
extern DEVIO_API PSZ DevIOSetGetBinPath(PSZ pszRepBin);
extern DEVIO_API PSZ DevIOSetGetServerName(PSZ pszServerName);

extern DEVIO_API USHORT DevIOSetErrorTags(INT iError,PSZ pszErrorMsg);

extern DEVIO_API USHORT DevIoGetObjectList(	PSZ pszBoardName,
							PSZ pszInterfaceEquipmentName,
							PSZ pszEquipmentName,
							PSZ pszBlocName,
							enum e_DEVIO_Objects usObjectType,
							enum e_DEVIO_IOType usIOType,
							PULONG pulNumberOfObject,
							PCHAR	*pacListOfObjectName);

extern BOOL DevIOIsInhibitionLink(PSZ pszObjectName1,_DEVIO_OBJECT_HANDLE hObjectHandle1,
						PSZ pszObjectName2, _DEVIO_OBJECT_HANDLE hObjectHandle2);


extern DEVIO_API USHORT DevIoFreeObjectList(PCHAR acListOfObjectName);

// Data base mémory access
extern DEVIO_API USHORT DevIOGetObjectHeader(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
                                                  _PDEVIO_OBJECT_HEADER psObjectHeader,
                                                  _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT  DevIOSetGetIpPortCmdInLine(PUSHORT pusPort);

extern DEVIO_API USHORT DevIOAddExtension(PSZ pszName, _DEVIO_OBJECT_HANDLE hDevIOHandle, 
							       _DEVIO_CLIENT_HANDLE hDevIOClient, 
							       ULONG ulRefExtension, PVOID pDataExtension);

extern DEVIO_API USHORT DevIOLoadFile(	PUCHAR   pszNameShrMemory,
						PUCHAR   pucPathName,			 
		      			PCHAR    *ppvAdr, 			     
		      			SIZE_T   *pulTailleFile);

extern DEVIO_API VOID DevIOStopAllProcess(VOID);

extern DEVIO_API BOOL 	DevIOSetIdentityLongName(BOOL bLongName);

extern DEVIO_API VOID DevIOReadOnly(VOID);

extern DEVIO_API USHORT DevIOLog(BOOL bOn, BOOL bHistory);
extern DEVIO_API USHORT DevIOLogMsg(PSZ pszFunction,PSZ pszFormat,...);

extern DEVIO_API USHORT DevIODBCopyConnections(DEVIO_OBJECT_NUMBER usSource, DEVIO_OBJECT_NUMBER usDestination);

/* Archives function import from an archive DLL (ODBC, TEXT, XML..) */
#ifdef __cplusplus
# define EXTERN_C extern "C"
#endif

#ifdef WIN32
    #if !defined(_DEVIO_ARCHIVES_DB_)
		#define 	DEVIO_ARCHIVES_DB  EXTERN_C _declspec(dllimport) /* Fonctions importées */
    #else
		#define 	DEVIO_ARCHIVES_DB  EXTERN_C _declspec(dllexport) /* Fonctions exportées */
    #endif
#else
	#define 		DEVIO_ARCHIVES_DB
#endif

// Functions in archives DLL
//
#define	DEVIOFUNCTIONARCHIVESDBOPEN		"DevIOArchivesDBOpen"
#define	DEVIOFUNCTIONARCHIVESDBCLOSE	"DevIOArchivesDBClose"
#define	DEVIOFUNCTIONARCHIVESDBEVENT	"DevIOArchivesDBEvent"
#define	DEVIOFUNCTIONARCHIVESDBRECORD	"DevIOArchivesDBRecord"

typedef USHORT  (*PDEVIOFUNCTIONARCHIVESDBOPEN)(PSZ pszPathFileDevIOBin, 
												PSZ pszPathFileDevIODataBaseDvo,
												CHAR acDBArchivesArguments[]);

typedef USHORT  (*PDEVIOFUNCTIONARCHIVESDBCLOSE)(VOID);

typedef USHORT  (*PDEVIOFUNCTIONARCHIVESDBEVENTASCII)(CHAR achArchives[], struct tm* psTime);

typedef USHORT  (*PDEVIOFUNCTIONARCHIVESDBRECORD)(
							_DEVIO_HISTORICAL_ATTRIBUTS psHistorical,
							_DEVIO_TIME sDevioTime,
							_DEVIO_OBJECT_HANDLE ulObjectHandle,
							PSZ pszObjectName,PSZ pszObjectDescription,
							_DEVIO_VALUE sObjectValue, USHORT usObjectState,USHORT usObjectType, 
							PSZ pszOthersAttributs, USHORT usRecordType);

typedef USHORT  (*PDEVIOFUCTIONNARCHIVESDBREALTIME)(
							_DEVIO_TIME sDevioTime,
							_DEVIO_OBJECT_HANDLE ulObjectHandle,
							PSZ pszObjectName,PSZ pszObjectDescription,
							_DEVIO_VALUE sObjectValue, USHORT usObjectState,USHORT usObjectType, 
							PSZ pszOthersAttributs);

// Function for Error and System Messages 
//
DEVIO_API VOID DevIOSetServerError(USHORT usStatus);
DEVIO_API VOID DevIOSetServerMsgError(USHORT usStatus,PSZ pszFunction,PSZ pszSubFunction,USHORT usIdMsg,PSZ pszFormat,...);
DEVIO_API VOID DevIOSetServerMsgSystem(PSZ pszFunction,PSZ pszSubFunction,USHORT usIdMsg,PSZ pszFormat,...);

DEVIO_API VOID DevIOApplicationSetEquipementStatut(UCHAR auchName[],_DEVIO_OBJECT_HANDLE hDevIOEquipmentHandle,USHORT usStatus);

#ifdef __cplusplus
}
#endif

#endif /* _DEVIO_H_ */
