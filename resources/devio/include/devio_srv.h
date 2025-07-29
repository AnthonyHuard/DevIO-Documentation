#ifndef _H_DEVIOSRV_H_
#define _H_DEVIOSRV_H_
/******************************************************************************/
/**																		     **/
/** NOM DU FICHIER: DEVIO_SRV.H		V1.0									 **/
/**																		     **/
/**   COMMENTAIRES:														     **/
/**																		     **/
/**   Fichier interface interne pour VISUAL C++ Microsoft WINDOWS			 **/
/**																		     **/
/**   Le fichier doit être inclu dans le logiciel source du sreveur et		 **/
/**   librairies															 **/
/**																		     **/
/**   Définition des données et fonctions relatives à l'intègration du       **/
/**   produit																 **/
/**																		     **/
/**   LIBRAIRIE:															 **/
/**																			 **/
/**		WINDOWS NT:		DEVIOAPI.lib	DEVIOAPI.DLL						 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2001-2002			 **/
/**--------------------------------------------------------------------------**/	
/**	Historique des évolutions de l'API :									 **/
/**	11/2001 : V1.0 	Création après refonte de GCOM/GCOMRIC et TELERIC		 **/	
/**--------------------------------------------------------------------------**/	
/** Propriété de TECHNILOG. Produit déposé APP								 **/
/******************************************************************************/

#ifdef WIN32
    #if !defined(_DEVIO_SRV_)
		#define 	DEVIO_SRV  _declspec(dllimport) /* Fonctions importées */
    #else
		#define 	DEVIO_SRV  _declspec(dllexport) /* Fonctions exportées */
    #endif
#else
	#define 		DEVIO_SRV
#endif

#include <DevioDBManagement.h>

#define MAX_LEN_NAME_SEM 20 // nom des sémaphores
#define DEVIO_HSEM_SYNC		"DIOSYNC"					// pour gestion des acces synchrones
#define DEVIO_HSEM_EVENT	"DIOEVEN"					// pour gestion des acces synchrones
#define DEVIO_HSEM_PUBLIC	"DIOPUBSEM"					// pour gestion des acces réentrants
#define DEVIO_NAME_CLIENT	"DVO"

#define SEP_SEMAPHORE_PROJECT_BACKSLASH '|'

#define DEVIO_SERVER_VAR_NAME "DEVIO"
#define DEVIO_CMD_LINE					"CMD_LINE_"	// pour création des noms OPC des commandes / réponses en ligne
#define DEVIO_RESP_LINE					"RESP_LINE_"	// pour création des noms OPC des commandes / réponses en ligne

#define DEVIO_ERROR						"_ERROR_"		// Pour création des statuts d'erreur reflétant l'évolution du serveur
#define DEVIO_MSG_SYSTEM				"_MSG_SYS_"	// Pour création des messages d'erreur reflétant l'évolution du serveur
#define DEVIO_UNKNOWN_CNX				"_UNKNOW_CNX_"	// Pour création des messages d'erreur reflétant l'évolution du serveur
#define DEVIO_REDUNDANCY_IOCTRL			"_REDUNDANCY_IOCTRL_"	// Pour pilotage externe de la redondance (cf enum e_DEVIO_Redundancy)

#define DEVIO_REDUNDANCY_STATE			"_REDUNDANCY_STATE_"	// reflet de l'état Pour pilotage externe de la redondance

#define DEVIO_SERVER_WATCHDOG			"_SERVER_WATCHDOG"	// pour création des noms OPC WATCHDOG

#define DEVIO_CLIENT_WATCHDOG			"_CLIENT_WATCHDOG"	// pour création des noms OPC WATCHDOG

#define DEVIO_VERSION_DB				"_VERSION_DB"
#define DEVIO_PATH_BASE					"_PATH_BASE"

#define DEVIO_HISTO_PENDING				"_HISTO_PENDING"
#define DEVIO_DATA_UPDATED				"_DATA_UPDATED"
#define DEVIO_AUTOCNX_DISABLED			"_AUTOCNX_DISABLED"
#define DEVIO_VOLUMES_PFX				"_VOLUMES"
#define DEVIO_VOLUMES_TOTAL				"_TOTAL"

#define DEVIO_CNX_COMMAND				"_CNX_CMD"	// Booléen de pilotage des demandes de CNX/DCNX
#define DEVIO_CNX_STATE_PREFIXE			"_CNX"		// booléen reflétant l'état de connexion de l'équipement (entrante ou sortante)
#define DEVIO_CNX_STATE					DEVIO_CNX_STATE_PREFIXE	// booléen reflétant l'état de connexion de l'équipement (entrante ou sortante)
#define DEVIO_CNX_STATE_OUT				"_CNX_OUT"	// booléen reflétant la demande de connexion sortante établie	
#define DEVIO_CNX_STATE_IN				"_CNX_IN"		// booléen reflétant la connexion entrante établie	
#define DEVIO_CNX_CHANNEL				"_CNX_CHANNEL"	// indice du canal utilisé
#define DEVIO_POLLING_COMMAND			"_Polling"	// booleen de commande de scrutation
#define DEVIO_ENTITY_IOCTRL				"_IOCTRL"	// valeur de commande d'operation sur une entite de type fichier ou historique
#define DEVIO_EQPT_IOCTRL_COMMAND		DEVIO_ENTITY_IOCTRL		// valeur de commande d'operation sur une entite de type fichier ou historique
#define DEVIO_ENTITY_IOCTRL_STATE		"_IOCTRL_STATE"	// valeur de commande d'operation sur une entite de type fichier ou historique, ou équipement
#define DEVIO_EQPT_IOCTRL_STATE			DEVIO_ENTITY_IOCTRL_STATE	// valeur de commande d'operation sur une entite de type fichier ou historique
#define DEVIO_ENTITY_IOCTRL_STATE_H		"_IOCTRL_STATE_H"	// valeur de commande d'operation sur une entite de type fichier ou historique, ou équipement (historise pour S/F)
#define DEVIO_ENTITY_INTERNAL_PREFIXE	"_"			// prefixe dex commandes internes
#define DEVIO_LOCAL_PATH				"_LPath"	// chaine pour les chemins locaux (histo + fichier)
#define DEVIO_REMOTE_PATH				"_RPath"	// chaine pour les chemins distants (fichier)
#define DEVIO_HISTO_BEGIN_DATE			"_BDate"	// UL heure de debut (niveau histo)
#define DEVIO_HISTO_END_DATE			"_EDate"	// UL heure de fin (niveau histo)
#define DEVIO_EQPT_BEGIN_DATE			"_HistoBDate" // UL heure de debut (niveau eqpt)
#define DEVIO_EQPT_END_DATE				"_HistoEDate" // UL heure de fin (niveau eqpt)
#define DEVIO_EQPT_CHANNEL_STATE        "_ChannelState" // Etat du channel en cours d'utilisation
#define DEVIO_EQPT_CHANNEL_NAME         "_ChannelName"// Chaine pour le canal en cours d'utilisation, 

#define DEVIO_SINGLE_WRITE			  "-SINGLEWRITE"	

//GROUPE OPC
#define G_OPC_Status					"_State"

#define G_OPC_SERVER					"Server"
#define G_OPC_VOLUMES					"Volumes"
#define G_OPC_Cards						"Cards"
#define G_OPC_IC						"ChannelInterfaces"
	#define	G_OPC_Channels				"Channels"
#define G_OPC_IE						"ExchangeInterfaces"
	#define G_OPC_Devices				"devices"
	#define	G_OPC_Blocks				"Blocks"
	#define	G_OPC_Data					"Data"
		#define	G_OPC_Input				"Input"
		#define	G_OPC_Output			"Output"
		#define G_OPC_IO				"IO"
	#define G_OPC_EquipmentVariable		"EquipmentVariable"
	#define	G_OPC_Logs					"Logs"
	#define	G_OPC_Files					"Files"
	#define	G_OPC_TimestampClocks		"TimestampClocks"
#define G_OPC_Variables					"Variables"
	#define G_OPC_LogicVariables		"LogicVariables"
	#define G_OPC_AlarmVariables		"AlarmVariables"
	#define G_OPC_TimerVariables		"TimerVariables"
	#define G_OPC_CounterVariables		"CounterVariables"
	#define G_OPC_PhysicalVariables		"PhysicalVariables"
#define G_OPC_Algorithms				"Algorithms"
	#define G_OPC_StraighLineInterpolations	"StraighLineInterpolations"
	#define G_OPC_Abacus					"Abacus"
#define G_OPC_Scripts					"Scripts"
#define G_OPC_Tasks						"Tasks"
#define G_OPC_Contexts					"Contexts"
#define G_OPC_FunctionalUnits			"FunctionalUnits"
	 


#define DEVIO_WAIT_MUTEX_INFINI			(-1L)
#define DEVIO_MAX_TIME_START_PROCESSUS	30000	// dix secodes maximum entre le lancement 

#define DEVIO_MAX_ENREG_DICO_LOAD	1050000// nombre d'enregistrement du dictionnaire par FREAD
										  //	d'un procesus et l'appel à DevIoOpen() = MAX HANDLE


#define DEVIO_MAX_DLL_ARCHIVES		10		// 10 DLL différente d'arhivage simultanément!!

#define INTERFEQ_NULL		"INTERFEQ_NULL"
#define CANAL_NULL			"CANAL_NULL"
#define INTERF_CANAL_NULL	"INTERF_CANAL_NULL"

#define ID_NULL_ENTITY		0
#define NB_NULL_HANDLE		RESERVED_HANDLE_FIRST_FREE

enum _DevIOAutoCnx{
	DEVIO_AUTOCNX_ALL = 1,
	MAX_DEVIO_AUTOCNX
};

enum _DevIOReferenceExtension{
	DEVIO_REFERENCE_EXTENSION_CONTEXTE,
	DEVIO_REFERENCE_EXTENSION_ALGORITHM,
	DEVIO_REFERENCE_EXTENSION_DISCOVERY,
	DEVIO_REFERENCE_EXTENSION_IOCTRL,
	DEVIO_REFERENCE_EXTENSION_PLANNING,
	DEVIO_REFERENCE_EXTENSION_DNC,
	DEVIO_REFERENCE_EXTENSION_CONTROL,
	MAX_DEVIO_REFERENCE_EXTENSION
};

#define DEVIO_CLIENT_WATCHDOG_PERIOD			10	// surveillance périodique de 10 s

#define DEVIO_CLIENT_WATCHDOG_VALUE_STOPEXITDEVIO	-4	// si le client écrit -4 dans le WATCHDOG,
													// DevIO arrete ses interface et s'arrête..	

#define DEVIO_CLIENT_WATCHDOG_VALUE_STOPDEVIO	-3	// si le client écrit -3 dans le WATCHDOG,
													// DevIO arrête ses interfaces..	

#define DEVIO_CLIENT_WATCHDOG_VALUE_EXIT		-2	// si le client écrit -2 dans le WATCHDOG,
													// toutes les connexions en cours sont interrompues..	

#define DEVIO_CLIENT_WATCHDOG_VALUE_NO_WATCHDOG	-1	// si le client écrit -1 dans le WATCHDOG,
													// la surveillance est interrompue.


enum _DevIOReserveHandle{
	DEVIO_MIN_RESERVED_HANDLE = DEVIO_MAX_ENREG_DICO_LOAD*10 + 1,
	DEVIO_CMD_LINE_RESERVED_HANDLE,
	DEVIO_RESP_LINE_RESERVED_HANDLE,
	DEVIO_OPC_CLIENT_WATCHDOG_HANDLE ,
	DEVIO_OPC_ERROR_HANDLE,			
	DEVIO_OPC_MSG_SYSTEM_HANDLE,		
	DEVIO_OPC_UNKNOWN_CNX_HANDLE,	
	DEVIO_OPC_REDUNDANCY_IOCTRL_HANDLE,
	DEVIO_OPC_REDUNDANCY_STATE_HANDLE,
	DEVIO_OPC_SERVER_WATCHDOG_HANDLE,
	DEVIO_OPC_VERSION_DB,
	DEVIO_OPC_PATH_BASE,
	DEVIO_OPC_HISTO_PENDING_HANDLE,
	DEVIO_OPC_DATA_UPDATED_HANDLE,
	DEVIO_OPC_AUTOCNX_DISABLED_HANDLE,
	DEVIO_OPC_VOLUME_SERVER = DEVIO_OPC_DATA_UPDATED_HANDLE + 1,
	DEVIO_OPC_VOLUME_TOTAL = DEVIO_OPC_VOLUME_SERVER + DEVIO_MAX_OBJECTS,
	DEVIO_MAX_RESERVED_HANDLE
};

// Clients applications 
//-------------------------------------------------------------------------------

typedef struct s_DevIOEventBuffer{	// buffer de structure d'événements, pour chaque famille
							// d'événement de chaque clients.
	USHORT			usMaxNumberEvent;	// nombre maximum de pointeurs d'événements
	USHORT			usNumberEvent;		// nombre de pointeurs d'événements alloués...
	_PDEVIO_EVENT	pEventList[1];		// liste de pointeurs sur les requêtes evénements reçues 
	}DEVIO_EVENT_BUFFER, *PDEVIO_EVENT_BUFFER ;

typedef struct s_DevIOClientList{
	USHORT		usNumber;		// number of applications clients
	struct {				// internal request.
		CHAR		achName[DEVIO_LEN_OBJECT_NAME+1];	// BAL for request
		CHAR        achEvent[DEVIO_LEN_OBJECT_NAME+1];  // BAL for event
		BOOL		abEventFamilly[DEVIO_MAX_EVEN_FAMILY]; // Start Event familly 0 -> 255 
		USHORT		ausFamilly[DEVIO_MAX_EVEN_FAMILY];		// event appear for this  Event familly   
		PDEVIO_EVENT_BUFFER psEventBuffer[DEVIO_MAX_EVEN_FAMILY]; // liste des événements par famille
		}sInformations[DEVIO_MAX_CLIENTS];
} _DEVIO_CLIENTS_LIST, *_PDEVIO_CLIENTS_LIST ;

typedef struct s_Devio_Client{
	// définition du client courant  
	_DEVIO_CLIENT_HANDLE hHandle ;// numéro du client courant dans la list partagée 
	// indicteur de l'arrêt DevIO par le client cf : DevIOStop()
	BOOL	bStop ;			      // utile pour les threads clients : cf evenement.c
	USHORT  usNumberOfThreads;    // nombre de thread lancés par DevIoStartpour le client
}_DEVIO_CLIENT,*PDEVIO_CLIENT ;

extern _DEVIO_CLIENTS_LIST sDevIOClientList ;	// informations partagées sur tous les clients
extern _DEVIO_CLIENT sDevIOClient;				// client courant


typedef struct _DevIOOutpLink{
	ULONG			   ulNumber;					
	_PDEVIO_OBJECT_LINK psOutpLinks;	// table de routage. utilisée au chargement puis libérée
}_DEVIO_OUTPUTLINK,*_PDEVIO_OUTPUTLINK;


typedef struct _DevIOInhibition{
	ULONG			   ulNumber;					
	_PDEVIO_OBJECT_LINK psInhibition;//table des inhibitions
}_DEVIO_INHIBITION,*_PDEVIO_INHIBITION;

typedef struct _DevIOTriggerRead{
	ULONG			   ulNumber;					
	_PDEVIO_OBJECT_LINK psLink;//table des acquisitions
}_DEVIO_TRIGGER_READ,*_PDEVIO_TRIGGER_READ;

typedef struct _DevIOTriggerConnection{
	ULONG					ulNumber;
	ULONG					ulCapacity;					
	_PDEVIO_LINK_CONNECTION	psLink;//table des connexions automatiques
}_DEVIO_TRIGGER_CONNECTION,*_PDEVIO_TRIGGER_CONNECTION;

typedef struct _DevioAlarmInstance {
	ULONG ulNumber;
	_PDEVIO_ALARM_DATA_INSTANCE psInstance;
} _DEVIO_ALARM_INSTANCE, *_PDEVIO_ALARM_INSTANCE;

// @@ BG 28 04
typedef struct _DevIOTaskLink{
	ULONG			   ulNumber;					
	_PDEVIO_OBJECT_LINK psTaskLink;//table des inhibitions
}_DEVIO_TASKLINK,*_PDEVIO_TASKLINK;

typedef struct _DevIOGroupLink{
	ULONG			   ulNumber;					
	_PDEVIO_OBJECTGROUP_LINK psGroupLink;//table des liaisons
}_DEVIO_GROUPLINK,*_PDEVIO_GROUPLINK;

typedef struct _DevIOEquationLink{
	ULONG					ulNumber;					
	_PDEVIO_OBJECT_LINK2	psEquationLink;// Equations Link Table
}_DEVIO_EQUATIONLINK,*_PDEVIO_EQUATIONLINK;


typedef struct _DevIOContexteLink{
	ULONG			   ulNumber;					
	_PDEVIO_OBJECTGROUP_LINK psGroupLink;//table des inhibitions
}_DEVIO_CONTEXTLINK,*_PDEVIO_CONTEXTLINK;

// @@ BG 10/09/2005 Histo Lnk
typedef struct _DevIOHistoLink{
	ULONG				ulNumber;
	ULONG				ulCapacity;
	HANDLE				hMappedFile;
	HANDLE				hFileMapping;
	_PDEVIO_OBJECTHISTO_LINK psHistoLink;//table des inhibitions
}_DEVIO_HISTOLINK,*_PDEVIO_HISTOLINK;

//ED le 12/05/2006 régulatrion de flux équipement et gestion des connexions et déconnexions
typedef struct _DevioEquipmentControl{
	// Maximum services in queue.
	USHORT					usNbMaxServices;
	// Number of services currently in queue.
	USHORT					usNbCurrentServices;
}_DEVIO_EQUIPMENT_CONTROL, *_PDEVIO_EQUIPMENT_CONTROL;

extern _PDEVIO_EQUIPMENT_CONTROL psDevioEquipmentControl ;

//CT 25/04/07 gestion des (de)connexions equipement pour la tache de connexion
typedef struct _DevioEquipmentConnectionTask
{
	USHORT	usStatut;		// statut en cours de l'equipement
	ULONG	ulInterval;		// intervalle avant la prochaine tentative
	ULONG	ulConfiguredInterval;		// intervalle entre chaque tentatives en ms (en conf)
	ULONG	ulCount;		// compteur de temps en cours
	USHORT	usMaxRetry;		// nb de tentatives max (0 = infini) 
	USHORT	usAttempt;		// nb de tentatives en cours
	BOOL	bCallConnectTask;	// fonction de connexion appelee 
	BOOL	bTaskActive;	// tache active
} _DEVIO_EQUIPMENT_CONNECTION_TASK, *_PDEVIO_EQUIPMENT_CONNECTION_TASK;


typedef struct _DevioCnxValue {
	USHORT	usMemory;
	CHAR	achChannel[DEVIO_LEN_OBJECT_NAME + 1];
	CHAR	achIE[DEVIO_LEN_OBJECT_NAME + 1];
	CHAR	achCallAddress[DEVIO_LEN_CALL_ADDRESS + 1];
	CHAR	achEquipmentName[DEVIO_LEN_OBJECT_LONG_NAME + 1];
	CHAR	achEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT + 1];
	ULONG	ulHandle;
	_DEVIO_TIME	sTime;
} _DEVIO_CNX_VALUE, *_PDEVIO_CNX_VALUE;

typedef struct _DevioCnxHisto {
	BOOL	bIn;
	USHORT	usLastRecord;
	USHORT	usLastRid;
	USHORT usTypeRecord;
	USHORT usStatus;
	_DEVIO_CNX_VALUE sCnxValue;
} _DEVIO_CNX_HISTO, *_PDEVIO_CNX_HISTO;


extern _PDEVIO_EQUIPMENT_CONNECTION_TASK psDevioEquipmentConnectionTask;

extern _DEVIO_OUTPUTLINK	sDevIOOutpLink;	// table des liens de routage E -> S, VL -> S, VP -> S
extern _DEVIO_INHIBITION	sDevIOInhibition; // tables des inhbitions d'entités sur trigger Logiques (EL ou VL)
extern _DEVIO_TRIGGER_CONNECTION	sDevIOTriggerConnection; // tables des trigger associes aux connexions auto d'equipements
extern _DEVIO_TRIGGER_READ	sDevIOTriggerRead; // tables des triggers associés aux objets à lire
extern _DEVIO_GROUPLINK		sDevIOGroupLink; // tables des liens entre groupe et entites
extern _DEVIO_EQUATIONLINK  sDevIOEquationLink; // tables des liens entre entités pour les équations
extern _DEVIO_TASKLINK		sDevIOTaskLink;
extern _DEVIO_HISTOLINK		sDevioHistoLink;

// dictionnaire des entités
// Correspondances : HANDLE (offset dans le dico) <-> Name <-> TypeObect <-> NumObject
extern _PDEVIO_RECORD_DICTIONNARY psDevIODico ;

typedef struct _sDevIODico{
	ULONG ulNumberOfObjects;					// nombre total d'objects dans la base
	ULONG ulCapacity;							// nombre maximal d'objets dans la base
}_DEVIO_DICTIONNARY,*_PDEVIO_DICTIONNARY;

extern _DEVIO_DICTIONNARY sDevIODico ;
extern _PDEVIO_OTHER_ID psDevIOOtherId;	// handle pour OPC , DDE, en phase avec HANDLE DICO

// structure d'identification de l aversion du serveur
extern _DEVIO_VERSION sDevIOVersion;
extern DWORD DevIOIdThreadDDE ; // Id du thead DDE

// nom du serveur
extern CHAR pszDevIONameServeur[] ;

// base de temps pour les entretien des chronos
extern ULONG ulDevIOChronoResolution;
//
// Inforationssur l'initialisation
//------------------------------------------------------------------------------
#define DEVIO_ARCHIVE_DLL_PREFIX			"DevioArchives"
#define DEVIO_ARCHIVE_DLL_PREFIX_OPEN		"DevIOArchivesDBOpen"
#define DEVIO_ARCHIVE_DLL_PREFIX_CLOSE		"DevIOArchivesDBClose"
#define DEVIO_ARCHIVE_DLL_PREFIX_RECORD		"DevIOArchivesDBRecord"
#define DEVIO_ARCHIVE_DLL_PREFIX_EVENTASCII	"DevIOArchivesDBEventAscii"
#define DEVIO_ARCHIVE_DLL_PREFIX_REALTIME	"DevIOArchivesDBRealTime"

typedef struct _DevIO_ArchivesDll{
	UCHAR	pszPathFileDll[MAX_PATH+1 ];// DLL d'archivage
	HMODULE hDll;						// HANDLE de la DLL 
	CHAR	achDevIOOpenArguments[MAX_PATH+1];
	PDEVIOFUNCTIONARCHIVESDBOPEN		DBOpen;
	PDEVIOFUNCTIONARCHIVESDBCLOSE		DBClose;
	PDEVIOFUNCTIONARCHIVESDBEVENTASCII	DBEventAscii;
	PDEVIOFUNCTIONARCHIVESDBRECORD		DBRecord;
	PDEVIOFUCTIONNARCHIVESDBREALTIME    DBRealTime;
} DEVIO_ARCHIVES_DLL;

// gestion des comptages de connexions et déconnexions
typedef struct _DevioChannelCnx{
	USHORT  usCnxState;						// CONNECT, PROCESS, DISCONNECT
	USHORT  usNumberOfEquipementsConnected;	// nombre d'équipements connectés au sens du protocole sur le canal.
	_DEVIO_PASSPORT sPassportEquipmentFirstCnx; // Passport de l'équipement à l'origine de la connexion physique de l'IE.
}_DEVIO_CHANNEL_CNX,*_PDEVIO_CHANNEL_CNX;

extern _PDEVIO_CHANNEL_CNX psDevIoChannelCnx;


typedef struct s_DevioInitialisation{
BOOL	bLoad;							// DevIO chargé
BOOL	bEndInitialisation ;			// pour mémorisation initialisation effectuée
CHAR	pszDataBase[MAX_PATH+1];		// base en cours d'exploitation
CHAR	pszRepBin[MAX_PATH+1];			// répertoire ou sont les binaires
CHAR	achServerPathLog[MAX_PATH + 1];	// rep de log du serveur
USHORT	usNumberAckInterfaceEquipment;	// nombre de réponses à l'initialisation
USHORT	usNumAckInterfaceChannel;		// des interfaces logicielles
USHORT	usNbClients ;					// nombre d'utilisateurs applications.
BOOL	bOPCInhibe;						// OPC actif / inhibe
BOOL	bRealTimeArchivesInhibe;			// ARCHIVES temp Réel actif / inhibe. 
BOOL    bOPCGroupInhibe;				// Groupes OPC actif /inhibe	
BOOL	bArchiveInhibe;					// archivage actif / inhibe
BOOL	bPeriodicInhibe;				// periodicité actif / inhibe
BOOL	bDDEInhibe;						// DDE actif / inhibe
BOOL	bSNMPInhibe;					// SNMP actif/inactif
BOOL	bSNMPInit;						// SNMP manager de l'agent DEVIO initialiser
BOOL	bInterpreteInhibe;				// interpréteur actif / inhibe
BOOL	bInhibeDBSave;					// sauvegarde périodique de la BD actif / inhibe
ULONG   ulPeriodicDbSaveSc;				// périodicité de sauvegarde de la base de données
USHORT  usArchiveXML;					// choix de l'archivage en XML
ULONG	ulPeriodicityRW	;				// Periodicité forcée au lancement -ALL_PERIODIC
BOOL	bSimulation;					// mode simulation pour la base
BOOL	bWatchDogProcess;				// surveillance des process demandée 0/1
BOOL	bWatchDogProcessPaused;			// mise en pause de la surveillance des process
PHANDLE	pHandlesWatchDogProcess;		// Handle des process lancés par DEVIO et surveillés pour relance
USHORT	usCmpWatchDogProcess;			// nombre de process interfaces chargés
USHORT	usRetryWatchDogProcess;			// nombre maximum de relance
ULONG	ulDelayWatchDogProcess;			// temps minimum entre deux relances 
BOOL	bNoRefreshTotByMinute;			// rafraîchissement des totalisateurs toutes les minutes
BOOL	bNoItpAllEquByMinute;			// ne pas interpréter toutes les équations toutes les minutes
INT		iNumeroPortCmdInLineTCPIP;		// port pour écoute des commandes en ligne
USHORT  usAutoCnx;						// défini le type d'autoconnexion des équipements au lancement de DevIO
BOOL	bLongName;						// on travaille en NOM LONG "equipement:bloc:entité"
BOOL	bOPCShortName;					// Noms du type écourté "EQ:ES", en OPC..
BOOL	bLogOn;							// For logs...
FILE    *hFileLog;						//
FILE	*hFileLogCnx;
BOOL	bSingleWrite;
BOOL	bControlFluxInterfaceEquipment;
USHORT  usDevIONumberOfDllArchives;
ULONG	ulOpcHistoWait;
DEVIO_ARCHIVES_DLL sDevIOArchivesFunctions[DEVIO_MAX_DLL_ARCHIVES];
BOOL	bInitDate1970;
ULONG	ulPeriodeClientWatchdog;		// périodicité de surveillance de l'activité des Clients
SHORT	isActionClientWatchdog;			// action en cas de perte du watchdog client
ULONG	ulLastTimeClientWatchdog;		//  surveillance de l'activité des Clients
LONG	lLastClientWatchdogValue;		//  surveillance de l'activité des Clients
BOOL	bOPCLocalTime;					//  JR 09/05/2007 passer l'heure local au serveur OPC
BOOL	bOPCWriteSameValue;				//  Ajout CF 30/05/07  pour forcer l'écriture OPC des valeurs identiques d'une donnée
CHAR	achArguments[MAX_PATH+1];		// Arguments du serveur
BOOL	bLoadAll;						// ED le 28/10/2007 : pour forcer le chargement des IE et IC même si non affectée à un équipement
BOOL	bClearDB;						// CT indique la destruction de la db lors du chargement
BOOL	bNoAutoCreateVar;					// CT indiqe si toutes les variables auto sont creees automatiquement
USHORT	usDBVersion;					// Version des tables mémoires, depuis le lancement..au grès des auto configurations
USHORT	usDBVersionActiveLife;			// Compteur permettant de voir que DevIO est vivant en termes d'activite
LONG	lVersionTime;

SHORT	sRedundancy;					// ED le 15/12/2007 : gestion des relances du serveur et de la redondance à chaud
CHAR	cRedundancy;
CHAR	achRDHostName[MAX_COMPUTERNAME_LENGTH + 1];
CHAR	achComputerName[MAX_COMPUTERNAME_LENGTH + 1];
INT		iIpPortListen;					// Port
BOOL	bAutoConfiguration;
HANDLE	hWntHandleRedundancy;			// handle du process de redondance
BOOL	bWDProcessRD;					// surveillance du module de redondance (si lance)
BOOL	bRDServerBackupStop;
USHORT	usRDWatchdogDevio;				// timeout de la surveillance de DevIO par la redondance
BOOL	bRDSNMP;						// prise de compte de SNMP en redondance
BOOL	bRDArchiveMainDB;				// pour conservation des archive de base transferee
BOOL	bNoRegistryRecord;

ULONG	ulDBLoadDelay;					// attente avant chargement de la base (IC)
										// parametre independant de la redondance
										// mais necessaire pour liberation des IC en redondance
BOOL	bVisual;
BOOL    bForceExcel;
BOOL	bForceOPC;
BOOL	bOPCPolling;					// Pour revenir au polling OPC

BOOL    bPollingInhibe;					// Pour interdire le polling sur connection!USHORT	usOPCIndex;						// Index OPC pour multi server					}_DEVIO_INITIALISATION, *_PDEVIO_INITIALISATION ;
BOOL    bInterpreteCmdTcpIp;					// Pour interdire l'interpretation des commandes TCPIP!					
USHORT	usOPCIndex;						// Index OPC pour multi server

BOOL	bCnxInReadHistoAlarm;			// lecture des historiques d'alarmes sur appel entrant
BOOL	bCnxChannel;					// Traiter les connexions entrantes venant des canaux
USHORT	usIoctrlHistoAlarms;			// Numéro d'ioctrl à passer si appel entrant
DWORD	dwServerPID;
HANDLE	hDevIOThreadHisto;
ULONG	ulArchiveLife;
CHAR    achOpcUaServerModule[MAX_PATH+1];
CHAR	achOpcUaServerAddress[DEVIO_LEN_ADDRESS+1];
INT     iOpcUaServerIpPort;
BOOL	bOPCNoHisto;					// Pas de maj des points OPC pendant les historiques
BOOL    bArchNoUnknown;					// Pas de signalement des voies inconnues
BOOL	bLerneFront;
BOOL	bStopLifeMsgThread;
BOOL	bLastReadPushEven;              // force les évenements à toujours pour toutes les Entrées/Sorties lues
BOOL	bOPCServerRunning;
BOOL	bArchTxtContainsDay;			// les archive d'historique en Txt contiennent 1 jour d'echantillons au lieu d'1 heure
CHAR    achOpcService[MAX_PATH+1];
BOOL	bOPCUA;
BOOL    bOPCUAHisto;					// Traitement de histo dans OPCUA
BOOL    bOPCUAEvent;					// Traitement des événement par OPCUA
BOOL	bQueuedHisto;					// Pour OPC Classic
HANDLE	hDevIODelayEvent;
USHORT	usOPCLogging;					// Pour OPC Classic & Thingworx & MQTT
BOOL	bCnxInOptEq;					// Traitement des appels entrants en option équipement
BOOL	bCnxOutOptEq;					// Traitement des appels sortant en option équipement
BOOL	bOPCStoreForward;				// Ajout de _IOCTRL_STATE_H
ULONG	ulAutoCNXPeriod;				// Periode d'-AUTOCNX
ULONG	ulAutoCNXDelay;					// Delay d'-AUTOCNX
BOOL	bNoAutomaticConnection;			// Inhibition de -AUTOCNX
BOOL	bPersistAutoConnectMask;
USHORT	usMonitorAutoConnect;			// Arret de l'autoconnection (IOCTRL 25) si trop de connexions rapprochées
BOOL	bThingworx;						// Chargement de l'interface Thingworx
BOOL	bMQTT;							// Chargement de l'interface MQTT
BOOL	bIOTHUB;						// Chargement de l'interface IOTHUB
BOOL	bLUA;							// Chargement de l'interface LUA
BOOL	bEVTHUB;						// Chargement de l'interface EVTTHUB
BOOL	bSIA;							// Chargement de l'interface SIA
BOOL	bItpAllEquBySecond;				// Interprète toutes les équations toutes les secondes
USHORT	usOPCStop;						// 1: Arrêt du serveur si plus de client DA connecté, 2: masque les autocnx
BOOL	bAutoCNXMask;
BOOL	bAutoCNXBeep;
CHAR	achMqttServerAddress[DEVIO_LEN_ADDRESS+1];
INT		iMqttServerIpPort;
CHAR    achMqttServerModule[MAX_PATH+1];
BOOL	bMqttWebsockets;
CHAR	achThwxServerAddress[DEVIO_LEN_ADDRESS+1];
INT		iThwxServerIpPort;
CHAR    achThwxServerModule[MAX_PATH+1];
BOOL	bThwxEncryption;
BOOL	bOpcDA;							// Pour lancer OPC DA en même temps que -MQTT/-TW/-IOTHUB/-LUA/-EVTTHUB/-SIA
BOOL    bReadNoBlockRealTime;			// -RNB permet de lire les data unitaire via IOCTRL 16 (pour les protocoles qui n'ont des data sans BLOC).
BOOL    bWitSetGrpEvt;				    // -WSGEVT permet de setter la variable GRP_EVT à 12345 de WIT
BOOL	bUseIndexes;
BOOL	bOldLogCNX;
BOOL	bLogCNX;
BOOL	bProcessStatistics;
ULONG	ulTimeOutInterface;	// Timeout requêtes IE/IC
BOOL	bDiskUsage;
USHORT  usWarningDisk;
USHORT  usCriticalDisk;
BOOL	bStoppedByDiskUsage;
}_DEVIO_INITIALISATION, *_PDEVIO_INITIALISATION ;


typedef struct _TASK_LIST
{
	DWORD	dwProcessId; // le PID (ID du processus)
	CHAR	achProcessName[MAX_PATH + 1]; // Nom du processus
} S_TASK_LIST, *PS_TASK_LIST;


#define DEVIO_LEN_MSG_SYSTEM			512
#define DEVIO_LEN_MSG_UNKNOW_CNX		512

// regroupement des informations lues ou écrites à partir des clients OPC, DDE.. pour pilotage du serveur
typedef struct s_DevioInfosServeur{
	struct {
		_DEVIO_OBJECT_HANDLE	hOPCServerWatchdog;	// handle de la donnée en OPC
		_DEVIO_OBJECT_HANDLE	hOPCClientWatchdog;	// handle de la donnée en OPC
		_DEVIO_OBJECT_HANDLE	hOPCError;			// handle de la donnée en OPC, reflet de erreurs internes au serveur
		_DEVIO_OBJECT_HANDLE	hOPCMsgSystem;		// handle de la donnée en OPC, reflet des messages d'erreurs internes au serveur
		_DEVIO_OBJECT_HANDLE	hOPCMsgUnKnownCnx;	// handle de la donnée en OPC, reflet des appels entrants non identifiés
		_DEVIO_OBJECT_HANDLE	hOPCRedundancyIoCtrl;	// handle de la donnée en OPC, reflet des appels entrants non identifiés
		_DEVIO_OBJECT_HANDLE	hOPCRedundancyState;	// handle de la donnée en OPC, reflet des appels entrants non identifiés
		_DEVIO_OBJECT_HANDLE	hOPCVersionDB;	// handle de la donnée en OPC, reflet de la version de la base
		_DEVIO_OBJECT_HANDLE	hOPCPathBase;	// handle de la donnée en OPC, reflet du chemin de la base
		_DEVIO_OBJECT_HANDLE	hOPCHistoPending;	// handle de la donnée en OPC, nombre d'historique en attente
		_DEVIO_OBJECT_HANDLE	hOPCDataUpdated;	// handle de la donnée en OPC, nombre de données traitées
		_DEVIO_OBJECT_HANDLE	hOPCAutocnxDisabled;	// handle de la donnée en OPC, inhibition d'autoconnexion
		_DEVIO_OBJECT_HANDLE	hOPCVolumes[DEVIO_MAX_OBJECTS+1];
	}sHandle;
	struct {
		LONG					lClientWatchdog;	// valeur du Watchdog  + démmarage, arrêt surveillance
		LONG					lServerWatchdog;	// valeur du Watchdog  + démmarage, arrêt surveillance
		USHORT					usError;
		CHAR					achMsgSystem[DEVIO_LEN_MSG_SYSTEM+1];
		CHAR					achMsgUnKnownCnx[DEVIO_LEN_MSG_UNKNOW_CNX+1];
	}sValue;
	ULONG						aulVolumes[DEVIO_MAX_OBJECTS+1];
}_DEVIO_SERVER_INFOS, *_PDEVIO_SERVER_INFOS ;

typedef struct s_DevIOIoctrlExtension {
	USHORT usIoctrlFunction;
} _DEVIO_IOCTRL_EXTENSION, *_PDEVIO_IOCTRL_EXTENSION;

extern _DEVIO_SERVER_INFOS	sDevIOInfoServeur ;

extern _DEVIO_MEMORY sDevIODb[]; // définie dans init.c
extern _DEVIO_INITIALISATION sDevIOInitialisation;// Informtions sur l'initialisation
extern _DEVIO_CONTEXTLINK DevioLinkContextes;


extern HSYSSEM hDevIOAccesDB; // handles du semaphore pour la gestion des accès base de données mémoire
extern HSYSSEM hDevIOAccesDBEvent; // handles du semaphore pour la gestion des accès base de données mémoire

//
// Fonctions internes
//------------------------------------------------------------------------------------------------
extern USHORT SupprimeCharFin(CHAR *pcCharDest, CHAR *pcCharSrc, CHAR cChar);
extern VOID SupprimeCharDebutFin(CHAR *pcCharDest, CHAR *pcCharSrc, CHAR cChar);

extern USHORT SupprimeCharDebut(CHAR *pcCharDest, CHAR *pcCharSrc, CHAR cChar);
extern USHORT SupprimeChar(CHAR *pcCharDest, CHAR *pcCharSrc, CHAR cChar);

extern VOID DevIOQuInterfaceEqActivityAll(USHORT usNbMaxServices);
extern VOID DevIOQuInterfaceEqActivity(UCHAR pszName[],USHORT usNbMaxServices);

extern USHORT	DevIOEqInterfaceInitialisation(DEVIO_OBJECT_NUMBER);

extern USHORT   DevIOEqInterfaceStop (DEVIO_OBJECT_NUMBER usNumInterface);
extern USHORT	 DevIOCanalInterfaceStop (DEVIO_OBJECT_NUMBER usNumInterface);
				
extern USHORT	DevIOServerEventEndInitialisationInterfaceEquipment(CHAR auchName[],
						PDEVIO_SRV_INIT_INTERFACE_EQ psReqInitInterfEq);

extern USHORT	DevIOServerEventStopInterfaceEquipment(CHAR auchName[],
						PDEVIO_SRV_INIT_INTERFACE_EQ psReqInitInterfEq);


extern VOID DevIODbSetBoardStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usCmp,USHORT usStatut);
extern VOID	DevIODbSetInterfaceEqStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usCmp,USHORT usStatut);
extern VOID	DevIODbSetChannelInterfaceStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usCmp,USHORT usStatut);
extern VOID DevIODbSetChannelStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usCmp,USHORT usStatut, PSZ pszCallAddress );
extern VOID DevIODbSetEquipementStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumEq,USHORT usStatut);
extern VOID DevIODbSetEquipementStatut2(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumEq,USHORT usStatut,BOOL bNotFreeRequest);

extern VOID DevIOChannelInterfaceInitialisation(DEVIO_OBJECT_NUMBER);

extern USHORT DevIODbUnLoad(PCHAR pcDataBase);

extern BOOL DevIOLoadProcess(PSZ pszProcess,PSZ pszArguments,BOOL bConsole,HANDLE *pHandle);

extern  VOID DevIOThreadEvenements(VOID);

extern USHORT DevIOGetRid(VOID);

extern USHORT	DevIOReadWriteDataMemory(_PDEVIO_PASSPORT psPassport,_PDEVIO_VALUE psValue,
						  _PDEVIO_STATUS psStatut,_PDEVIO_STATE pusState,
						  _PDEVIO_TIME psTime,USHORT usRid);

extern DEVIO_API USHORT DevIONumType2Passport(USHORT usObjectType,USHORT usObjectNumber,
												_PDEVIO_PASSPORT psDevIOPassport);

extern USHORT DevIODbSetIOTimeAllAttributs( _PDEVIO_PASSPORT psPassport,
											_DEVIO_DAY_TIME_VALUE sDayTime,
											_DEVIO_STATUS sStatut,
											_PDEVIO_STATE pusState,
											_DEVIO_TIME sTime );

extern USHORT DevIODbSetIOFileAllAttributs(_PDEVIO_PASSPORT	psPassport,
					_DEVIO_FILE_ATTRIBUTS sFileAttributs,_DEVIO_STATUS sStatut,_DEVIO_STATE usState,
					 _DEVIO_TIME sTime);


extern USHORT DevIODbSetIOHistoAllAttributs(_PDEVIO_PASSPORT	psPassport,
					_DEVIO_HISTORICAL_ATTRIBUTS sHistoAttributs,_DEVIO_STATUS sStatut,_DEVIO_STATE usState,
					 _DEVIO_TIME sTime);

extern USHORT DevIODbSetIoHistorical(_PDEVIO_PASSPORT	psPassport,
					_DEVIO_HISTORICAL_ATTRIBUTS sHisto,_DEVIO_STATE usState,
					_DEVIO_TIME sTime);


extern USHORT DevIODbSetBloc(_PDEVIO_PASSPORT	psPassport,
					_DEVIO_STATE usState,_DEVIO_TIME sTime);


extern USHORT DevIODbSetIoAllAttributs( _PDEVIO_PASSPORT psPassport,
										_DEVIO_VALUE sValue,
										_DEVIO_STATUS sStatut,
										_PDEVIO_STATE pusState,
										_DEVIO_TIME sTime );

extern USHORT DevIODbSetIoStart(PCHAR pszEquipmentName, PCHAR pszBlocName);
extern USHORT DevIODbSetIoStop();

extern USHORT DevIODbSetIo( _PDEVIO_PASSPORT psPassport,
							_DEVIO_VALUE sValue,
							_PDEVIO_STATE pusState,
							_DEVIO_TIME sTime);

extern USHORT DevIODbSetIo2(_PDEVIO_PASSPORT psPassport,
							_DEVIO_VALUE sElectricalValue,
							_PDEVIO_STATE pusState,
							_DEVIO_TIME sTime,
							USHORT usTypeRecord,
							BOOL bHistory,
							BOOL bNoEvents);

extern USHORT DevIODbSetInterpretedIo(_PDEVIO_PASSPORT	psPassport,
					_DEVIO_VALUE sValue1,_DEVIO_VALUE sValue2,
					_DEVIO_STATE usState,_DEVIO_TIME sTime);


extern USHORT DevIODbSetIOCtrlAllAttributs(_DEVIO_CLIENT_HANDLE hClientHandle,
					_PDEVIO_PASSPORT	psPassport,
					_DEVIO_IOCTRL sIOCtrl,
					_DEVIO_STATUS sStatut,_DEVIO_STATE usState,
					 _DEVIO_TIME sTime);

extern USHORT DevIODbSetIoFile(_PDEVIO_PASSPORT	psPassport,
					_DEVIO_FILE_ATTRIBUTS sFile,_DEVIO_STATE usState,_DEVIO_TIME sTime);

extern USHORT DevIODbSetIoTime( _PDEVIO_PASSPORT psPassport,
								_DEVIO_DAY_TIME_VALUE sDayTime,
								_PDEVIO_STATE pusState,
								_DEVIO_TIME sTime );

extern VOID DevIODbSetTaskStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumTask,USHORT usStatut);

extern VOID DevIODbSetGroupContextStatut(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumGroupContext,USHORT usStatut);

extern VOID DevIOUnsignifiant(_PDEVIO_STATUS psStatut, _PDEVIO_STATE pusObjectState,
						_PDEVIO_TIME psTime);

extern VOID DevIOIdUnsignifiant(_PDEVIO_ID pDevIOId);

extern USHORT	DevIOInterpreteAllEquations(_PDEVIO_PASSPORT	psPassport,
											_DEVIO_STATE usState,_DEVIO_TIME sTime,
											_DEVIO_VALUE sValue);

extern USHORT	DevIOInterpreteEquation(_DEVIO_OBJECT_HANDLE	hVarObjectHandle,
										USHORT					usVarObjectType,
										DEVIO_OBJECT_NUMBER		usVarObjectNumber);


extern USHORT DevIOGetRid(VOID);

extern DEVIO_API USHORT DevIOGetPassport(PSZ pszName,
										 _DEVIO_OBJECT_HANDLE hDevIOHandle,
										 _PDEVIO_PASSPORT psPassport) ;
extern _PDEVIO_BLOC DevioGetBlocHeader_NoLoop(DEVIO_OBJECT_NUMBER usNumBloc);

extern USHORT DevIOStatePassportInibit(_DEVIO_PASSPORT sPassport);

extern DWORD WINAPI DevIOThreadFctEventClient(LPVOID unused) ;

extern DWORD WINAPI DevIOThreadTask(LPVOID unused) ;

extern DWORD WINAPI DevIOThreadFctReceptionServeur(LPVOID unused);

extern DWORD WINAPI DevIOThreadHisto(LPVOID unused);

extern DWORD WINAPI DevIOThreadFctCyclique(LPVOID unused) ;
extern DWORD WINAPI DevIOThreadFctCyclique2(LPVOID unused) ;

extern VOID DevIOThreadPeriodicRW(VOID) ;

extern USHORT DevIOEventAndClients(_PDEVIO_PASSPORT psPassport,
							_DEVIO_VALUE sValue,_PDEVIO_DAY_TIME_VALUE psDayTime,
							_DEVIO_STATE usState,_DEVIO_TIME sTime,
							DOUBLE dValeur, USHORT usTypeRecord, BOOL bHistory );
extern USHORT DevIOServerEventUnsollicitedConnectionDisconnexion(UCHAR aucName[],
														  PDEVIO_SRV_CNX psReqCnxDcnx,
														  PBOOL pbChannelConnected,
														  PINT piCallback, USHORT usRid, PBOOL pbEqFound, PBOOL pbIdentByCall );

extern USHORT	DevIOServerEventUnsollicitedDataIdentify(UCHAR aucName[],
												 PDEVIO_SRV_READ psReqRead);

extern USHORT	DevIOServerEventUnsollicitedDayTimeIdentify(UCHAR aucName[],
														PDEVIO_SRV_TIME psReqTime);

extern USHORT 	DevIOServerEventUnsollicitedFileIdentify(UCHAR aucName[],PVOID);			

extern USHORT 	DevIOServerEventUnsolicitedHistoricalsIdentify(UCHAR aucName[],PVOID);			

extern USHORT	DevIOServerUnsollicitedWrite(UCHAR aucName[],PDEVIO_SRV_WRITE psReqUnsollicitedWrite);


extern USHORT	DevIOServerEventEndInitialisationInterfaceChannel(CHAR auchName[],
														PVOID psLnkInitPort);

extern USHORT DevIOServerEventReadWrite( UCHAR aucName[], USHORT usRid, PDEVIO_SRV_READWRITE psReqWrite );

extern USHORT DevIOServerEventReadWriteDateTime(UCHAR aucName[],PDEVIO_SRV_TIME psReqTime);
extern USHORT DevIOServerEventReadWriteFile(UCHAR aucName[],PDEVIO_SRV_FILE psReqFile,USHORT usRid);
extern USHORT DevIOServerEventReadWriteHistorical(UCHAR aucName[],USHORT usRid,PDEVIO_SRV_HISTORICAL psReqReadHisto);

extern USHORT DevIOServerArchiveHistoricalData (PDEVIO_SRV_HISTORICAL_RECORD psReqHistoRecord);


extern USHORT DevIOServerEventPlanning(UCHAR aucName[], PDEVIO_SRV_FILE	psReqEquipmentPlanning);
extern USHORT DevIOServerEventDnc(UCHAR aucName[], PDEVIO_SRV_FILE	psReqEquipmentDnc);
extern USHORT DevIOServerEventDiscovery(UCHAR aucName[], PDEVIO_SRV_EQUIPMENT_DISCOVERY	psReqEquipmentDiscovery);					
extern USHORT DevIOServerEventDiscoveryRecord(UCHAR aucName[],	PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqDiscoveryObjects);					


extern USHORT	DevIOServerEventCnx( PSZ pszSource, PDEVIO_SRV_CNX psCnx, USHORT usRid, BOOL bChannelConnected );
extern USHORT	DevIOServerEventCnxCallback( PSZ pszSource, PDEVIO_SRV_CNX psCnx, BOOL bImmediate );

#ifndef _DEVIO_V6_
	extern USHORT	DevIOServerEventDcnx(PSZ pszSource,PDEVIO_SRV_CNX psCnx);
#else
	extern USHORT	DevIOServerEventDcnx(PSZ pszSource,PDEVIO_SRV_CNX psCnx, USHORT usRid);
#endif


extern USHORT DevIOServerEventStatus(UCHAR aucName[],PDEVIO_SRV_STATUS psReqStatus);

extern USHORT	DevIOServerEventStopInterfaceChannel(CHAR auchName[],
						PDEVIO_SRV_INIT_INTERFACE_CHANNEL psReqInitInterf) ;
extern USHORT DevIOServerEventEquipment(UCHAR aucName[],
								 PDEVIO_SRV_IOCTRL_EQUIPMENT psReqIOCtrlEquipment);

extern USHORT DevIOServerEventEvent( PSZ pszSource, PDEVIO_SRV_EVENT pReqEvent );


extern USHORT	DevIOTraitePeriodiqueRWData(ULONG ulCurrentTickCount,BOOL bDBChange);

extern USHORT DevIOProcessReqInterfaceEq(_PDEVIO_PASSPORT psPassport,
							   PSZ  pszDestinateur,USHORT usRidRequest,
							   PDEVIO_SRV_HEADER psRequest,ULONG ulTailleRequete,
							   enum e_DEVIO_Access usAcces,_PDEVIO_STATE pusObjectState,
							   _PDEVIO_STATUS psStatus,LONG lTimeAttenteSem);

extern USHORT DevIOProcessReqInterfaceEq2(_PDEVIO_PASSPORT psPassport,
							   USHORT usRidRequest, USHORT usPriorityMax,
							   PDEVIO_SRV_HEADER psRequest, ULONG ulTailleRequete,
							   enum e_DEVIO_Access usAcces, _PDEVIO_STATE pusObjectState,
							   _PDEVIO_STATUS psStatus ,LONG lTimeAttenteSem, PCHAR* ppchLocked);


extern DEVIO_API USHORT DevIORegisterServerDDE(PSZ pszName,
											enum e_DEVIO_Objects usObjectType,
											enum e_DEVIO_IOType usIOType,
											_DEVIO_VALUE sDefaultValue,
											_DEVIO_STATE usObjectState,
											_DEVIO_TIME psTime);

extern DEVIO_API USHORT DevIORegisterServerOPC(PSZ pszName,
											   _DEVIO_OBJECT_HANDLE hDevIOHandle,
											enum e_DEVIO_Objects usObjectType,
											enum e_DEVIO_IOType usIOType,
											_DEVIO_VALUE sDefaultValue,
											_DEVIO_STATE usObjectState,
											_DEVIO_TIME sTime, 
											_PDEVIO_OBJECT_HANDLE phHandleOPC,
											PSZ pszGroup,PSZ pszNameChange);

extern DEVIO_API USHORT DevIOEndRegisterOPC();

extern DEVIO_API USHORT DevIOUnRegisterServerOPC( PSZ pszName, _PDEVIO_ID psDevioID );

//JR
extern DEVIO_API USHORT DevIOFindGroupServerOPC(PSZ pszName,
												  _DEVIO_OBJECT_HANDLE hDevIOHandle,
												  enum e_DEVIO_Objects usDevioObjectType,
												  PSZ pszGroupeOpc,PSZ pszNameChange);

extern DEVIO_API USHORT DevIOSetVolumesServerOPC(enum e_DEVIO_Objects usDevioObjectType);

extern DEVIO_API USHORT DevIOStartDataServerOPC();
extern DEVIO_API USHORT DevIOStopDataServerOPC();

extern DEVIO_API USHORT DevIOSetDataServerOPC(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_Objects usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime, USHORT usTypeRecord, BOOL bHistory);


extern DEVIO_API USHORT DevIOSetDataServerDDE(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_Objects usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime);

extern USHORT DevIOSetDataServerAPITcpIp(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_Objects usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime);

extern USHORT DevIOSetDataToArchivesRealTime(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_Objects usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime);

extern DEVIO_API USHORT DevIOSendEventServerOPC(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_Objects usDevioObjectType,
									_DEVIO_TIME  sTime,
									USHORT usSeverity,
									USHORT usNbData,
									PDEVIO_SRV_EVENT_DATA psData);


//JR ajout pour agent
extern DEVIO_API USHORT DevIOInitSNMP(VOID);

extern DEVIO_API USHORT DevIOSetDataServerSNMP(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_IOType usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime);

extern DEVIO_API USHORT DevIOArchiveStart(PSZ pszPath);

extern DEVIO_API USHORT DevIOSetArchiveData(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									enum e_DEVIO_IOType usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime);

extern USHORT DevIOInitOutpLink(VOID);


extern DEVIO_API USHORT DevIOSetOutputLink(_PDEVIO_PASSPORT psPassport,
									PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									enum e_DEVIO_IOType usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime);

extern DEVIO_API USHORT DevIOSetTriggerInhibition(_PDEVIO_PASSPORT psPassport,
									PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									enum e_DEVIO_IOType usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime,USHORT usTypeSuspend,USHORT usTypeResume);

extern DEVIO_API USHORT DevIOSetTriggerTask(_PDEVIO_PASSPORT psPassport,
					 PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					enum e_DEVIO_IOType usDevioObjectType,_DEVIO_VALUE sValue,
					_DEVIO_STATE usObjectState,
					_DEVIO_TIME  sTime, USHORT usTypeSuspend,USHORT usTypeResume);


extern VOID DevIOSetStatusInternalEquipment(USHORT usStatus,
									 _PDEVIO_STATUS psStatus ,
									 _PDEVIO_STATE pusObjectState,
									 _PDEVIO_TIME psTime);

extern VOID DevIOSendOutputLink(VOID);

extern USHORT DevIOServerEventIOCtrl(UCHAR aucName[],PDEVIO_SRV_IOCTRL psReqIOCtl);

extern USHORT DevIOSelectTask(_DEVIO_PASSPORT sPassport, _PDEVIO_DB_TASK psDBTask);
extern USHORT DevIOTaskStart(DEVIO_OBJECT_NUMBER usDevioObjectNum);
extern USHORT DevIOUpDateInhibitionFile();
extern USHORT DevIOUpDateDicoFile();
extern USHORT DevIOUnLoadFile(PCHAR pucPathName, USHORT usObjectType, PCHAR pcData, SIZE_T ulTailleFile, SIZE_T ulPosition,BOOL bEraseFile);
extern USHORT DevIoDBSuppressTask(_DEVIO_PASSPORT sPassport, BOOL bForced);
extern USHORT DevIOUpDateTask(_DEVIO_PASSPORT sPassport, _PDEVIO_DB_TASK psDBTask);
extern USHORT DevIODBUpdateBoard (_DEVIO_PASSPORT sPassport, _PDEVIO_BOARD psDBStruct);
extern USHORT DevIODBDeleteBoard (_DEVIO_PASSPORT sPassport);		
extern USHORT DevIODBUpdateIC (_DEVIO_PASSPORT sPassport, _PDEVIO_CHANNEL_INTERFACE psDBStruct);
extern USHORT DevIODBDeleteIC (_DEVIO_PASSPORT sPassport);		
extern USHORT DevIODBUpdateChannelParameters (_DEVIO_PASSPORT sPassport, _PDEVIO_CHANNEL_PARAMETERS psDBStruct);
extern USHORT DevIODBDeleteChannelParameters (_DEVIO_PASSPORT sPassport);		
extern USHORT DevIODBUpdateChannel (_DEVIO_PASSPORT sPassport, _PDEVIO_CHANNEL psDBStruct);
extern USHORT DevIODBDeleteChannel (_DEVIO_PASSPORT sPassport);		
extern USHORT DevIODBUpdateIE (_DEVIO_PASSPORT sPassport, _PDEVIO_EQUIPMENT_INTERFACE psDBStruct);
extern USHORT DevIODBDeleteIE (_DEVIO_PASSPORT sPassport);		
extern USHORT DevIODBUpdateEquipment (_DEVIO_PASSPORT sPassport, _PDEVIO_EQUIPMENT psDBStruct);
extern USHORT DevIODBDeleteEquipment (_DEVIO_PASSPORT sPassport);		
extern USHORT DevIODBUpdateBlock (_DEVIO_PASSPORT sPassport, _PDEVIO_BLOC psDBStruct, USHORT usTypeInitialisation);
extern USHORT DevIODBDeleteBlock (_DEVIO_PASSPORT sPassport, BOOL bForced);		
extern USHORT DevIODBUpdateData (_DEVIO_PASSPORT sPassport, _PDEVIO_DATA psDBStruct, USHORT usTypeInitialisation);
extern USHORT DevIODBDeleteData (_DEVIO_PASSPORT sPassport);		
extern USHORT DevIODBUpdateHistorical (_DEVIO_PASSPORT sPassport, _PDEVIO_HISTORICAL_DATA psDBStruct, USHORT usTypeInitialisation);
extern USHORT DevIODBDeleteHistorical (_DEVIO_PASSPORT sPassport);
extern USHORT DevIODBUpdateHistoricalLink (_DEVIO_PASSPORT sPassport, _PDEVIO_OBJECTHISTO_LINK psDBStruct);
extern USHORT DevIODBDeleteHistoricalLink (_DEVIO_PASSPORT sPassport);
extern USHORT DevIODBUpdateFile (_DEVIO_PASSPORT sPassport, _PDEVIO_FILE_DATA psDBStruct, USHORT usTypeInitialisation);
extern USHORT DevIODBDeleteFile (_DEVIO_PASSPORT sPassport);		
extern USHORT DevIODBUpdateDayTime (_DEVIO_PASSPORT sPassport, _PDEVIO_DAY_TIME_DATA psDBStruct, USHORT usTypeInitialisation);
extern USHORT DevIODBDeleteDayTime (_DEVIO_PASSPORT sPassport);		
extern USHORT DevIODBUpdateVarLogical(_PDEVIO_PASSPORT psPassport, _PDEVIO_LOGICAL_DATA psDBStruct, USHORT usTypeInitialisation);
extern USHORT DevIODBDeleteVarLogical (_PDEVIO_PASSPORT psPassport);
extern USHORT DevIODBUpdateVarPhysical(_PDEVIO_PASSPORT psPassport, _PDEVIO_PHYSICAL_DATA psDBStruct, USHORT usTypeInitialisation);
extern USHORT DevIODBDeleteVarPhysical (_PDEVIO_PASSPORT psPassport);
extern USHORT DevIODBUpdateVarAlarm( _DEVIO_PASSPORT sPassport, _PDEVIO_ALARM_DATA psDBStruct, USHORT usTypeInitialisation );
extern USHORT DevIODBDeleteVarAlarm( _DEVIO_PASSPORT sPassport );

extern USHORT DevIOUpDateGroup(_DEVIO_PASSPORT sPassport, _PDEVIO_DB_GROUP psDBGroup);
extern USHORT DevIoDBSuppressGroup(_DEVIO_PASSPORT sPassport);

extern USHORT DevIOGetDicoIdentity(_DEVIO_OBJECT_HANDLE hDevIOHandle,_PDEVIO_ID psDevIOId);

extern DWORD WINAPI DevIOThreadWatchDogProcess(LPVOID unused);



extern VOID DevIOSaveSuspendInfo(	_DEVIO_OBJECT_HANDLE hHandle, 
									_DEVIO_VALUE sValue1, 
									_DEVIO_VALUE sValue2, 
									_DEVIO_FILE_ATTRIBUTS sFile,
									USHORT usStatus,
									_DEVIO_TIME sTime );

extern USHORT DevIOUnsaveSuspendInfo(	_DEVIO_OBJECT_HANDLE hHandle,
										_PDEVIO_VALUE psValue1, 
										_PDEVIO_VALUE psValue2,
										_PDEVIO_FILE_ATTRIBUTS psFile,
										PUSHORT pusStatus,
										_PDEVIO_TIME psTime,
										BOOL *pbChange);

extern USHORT DevIOSuiviContextStart(PSZ pszPath);

extern USHORT DevIOOpenContextData(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle);

extern USHORT DevIODataForContext(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
				PUSHORT pusObjectState, _PDEVIO_TIME psTime, _PDEVIO_VALUE psValue);

extern USHORT DevIOActiveTriggerGroupContexte(_DEVIO_OBJECT_HANDLE	hDevIOTriggerHandle,_DEVIO_TIME sTime);

extern USHORT DevIOInitInterpreteurCommandesEnLigne(VOID);

extern VOID DevIOEventEnd(VOID );
extern VOID DevIODbEquipmentHeritage(UCHAR auchName[], DEVIO_OBJECT_NUMBER usNumEq, USHORT usState);

extern USHORT DevIOInitDefaultAlgo( PUCHAR pszDataBase, USHORT usTypeInitialisation, BOOL bBinary );

//Ajout Test version DEMO CF 01/02/05
extern DWORD WINAPI DevIOThreadEvalDemo(_PDEVIO_CLIENT_HANDLE phDevIOClient);

extern USHORT DevIOExecuteInfoAlgos(_PDEVIO_PASSPORT	psPassport,
					_PDEVIO_VALUE psValue,_PDEVIO_STATE pusState,
					_PDEVIO_TIME psTime, PBOOL pbChangeAlgo);

extern USHORT DevIOAutoConnection(USHORT usAutoCnx);

extern VOID	DevIOInitConnexionEquipement(VOID);			


extern DEVIO_API DWORD DevIOGetCurrentPID ();

extern USHORT DevIODataTypeConvert(_PDEVIO_ID psDevIOId, USHORT usTypeClass, _PDEVIO_VALUE psValue);

extern USHORT DevIOInputDataConvert(_PDEVIO_PASSPORT psPassport,_PDEVIO_VALUE psElectricalValue, 
									_PDEVIO_VALUE psPhysicalValue);

extern USHORT DevIOInputDataConvert2(_PDEVIO_PASSPORT psPassport,_PDEVIO_VALUE psElectricalValue, 
									_PDEVIO_VALUE psPhysicalValue, enum e_DEVIO_Objects usTypeRecord);

extern USHORT DevIOOutputDataConvert(_PDEVIO_PASSPORT psPassport,
									 _PDEVIO_VALUE psPhysicalValue,
									 _PDEVIO_VALUE psElectricalValue);

extern USHORT DevIOTestSubsampling(_PDEVIO_PASSPORT psPassport, _PDEVIO_TIME psTime, BOOL bHisto, PBOOL pbAccepted);

extern BOOL DevIOIsConvertedData(_PDEVIO_PASSPORT psPassport);

extern BOOL DevioGetFlagSingleWrite (_PDEVIO_EQUIPMENT psEquipment, _PDEVIO_BLOC psBloc);

extern VOID DevIOSetupChannelsContext(VOID);

extern VOID DevIODisconnectAllEq(VOID);

extern VOID DevIOFctSurveillanceClients(VOID);

extern VOID DevIODisconnectAllEqForIE(DEVIO_OBJECT_NUMBER usInterfaceEquipmentNumber);

extern VOID DevIODisconnectAllEqForIC(DEVIO_OBJECT_NUMBER usInterfaceChannelNumber);

extern USHORT DevIOSendInterfaceEquipmentDiscoveryRequest(_PDEVIO_PASSPORT psEquipmentPassport,
												PDEVIO_DISCOVERY_EXTENSION psDiscoveryExtension);
extern USHORT DevIOSendInterfaceEquipmentPlanningRequest(_PDEVIO_PASSPORT psEquipmentPassport,
												PDEVIO_PLANNING_EXTENSION psPlanningExtension);
extern USHORT DevIOSendInterfaceEquipmentDncRequest(_PDEVIO_PASSPORT psEquipmentPassport,
												PDEVIO_DNC_EXTENSION psDncExtension);
extern USHORT DevIOSendInterfaceEquipmentControlRequest(_PDEVIO_PASSPORT psEquipmentPassport,
												PDEVIO_CONTROL_EXTENSION psPlanningExtension);

extern USHORT DevIOFreeDiscoveryRequest(_PDEVIO_PASSPORT psEquipmentPassport,
								 PDEVIO_DISCOVERY_EXTENSION psDiscoveryExtension,
								 USHORT usStatus);

extern USHORT DevIOFreeAllDiscoveryRequest( _PDEVIO_PASSPORT psEquipmentPassport );

extern USHORT DevIOFreeAllPlanningRequest( _PDEVIO_PASSPORT psEquipmentPassport );

extern USHORT DevIOFreeAllDncRequest( _PDEVIO_PASSPORT psEquipmentPassport );

extern USHORT DevIOFreeAllIoctrlRequest( _PDEVIO_PASSPORT psEquipmentPassport );

extern USHORT DevIOFreeAllControlRequest( _PDEVIO_PASSPORT psEquipmentPassport );

extern VOID  DevIODiscoveryImportUpdateArguments(INT iArgc,CHAR  *pcArgv[]);

extern USHORT DevIODiscoveryImportUpdateStart(PSZ pszRepBin,
										PSZ pszDataBase,USHORT usInitialisationType);

extern USHORT DevIODiscoveryImportUpdateStop (VOID);

extern USHORT DevIOReadAllRealTimeData( _DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus, _PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId, PBOOL pbInternalCmd );

extern USHORT DevIOReadAllHistoricalsData( _DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus, _PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId, PBOOL pbInternalCmd );

extern USHORT DevIOReadAllHistoricalsAlarms( _DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus, _PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId, PBOOL pbInternalCmd );

extern USHORT DevIOReadAllHistoricalsNotAlarms( _DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus, _PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId, PBOOL pbInternalCmd );

extern USHORT DevIOReadAllHistoricalsIncomingCallData( _DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess,
					  _PDEVIO_STATUS pusStatus, _PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId, PBOOL pbInternalCmd );

extern USHORT DevIOConnectAndReadAll( _DEVIO_PASSPORT sPassport,
					  enum e_DEVIO_Access usAccess, _PDEVIO_VALUE psPhysicalValue,
					  _PDEVIO_STATUS pusStatus, _PDEVIO_STATE pusObjectState,
					  _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId, PBOOL pbInternalCmd );



extern VOID DevIOSetEquipementIOCTRLState(_PDEVIO_EQUIPMENT psEquipment,
								   enum e_DEVIO_IOType usDevioObjectType,USHORT usState,USHORT usAcces);

extern VOID DevIODbSetIoCtrlEquipment(UCHAR auchEquipmentName[], USHORT usValue);

extern USHORT DevIoDBLock(PSZ pszUser);
extern USHORT DevIoDBUnLock(PSZ pszUser);
extern USHORT DevIoDBLockEvent(VOID);
extern USHORT DevIoDBUnLockEvent(VOID);

extern USHORT DevIOConnect2( PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
									 enum e_DEVIO_Access usAcces,
									 USHORT usDevIORetryNumber,ULONG ulDevIOSessionTime,
									 ULONG  ulDevIOInactivityDelay,
									 _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
									 _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId,
									 PSZ pszConnectionName);

extern USHORT DevIOConnect3( PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
									 enum e_DEVIO_Access usAcces,
									 USHORT usDevIORetryNumber,ULONG ulDevIOSessionTime,
									 ULONG  ulDevIOInactivityDelay,
									 _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
									 _PDEVIO_TIME psTime, _PDEVIO_ID psDevIOId,
									 PSZ pszConnectionName, BOOL bCallback,
									 PSZ pszRequiredChannel, PSZ pszRequiredCallAddress, ULONG ulContext);

extern DEVIO_API USHORT DevIODisconnect2( PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
										enum e_DEVIO_Access usAcces,
										_PDEVIO_STATUS psStatus,PUSHORT pusObjectState,
										_PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId,
										 PSZ pszConnectionName );

extern USHORT DevIORead2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psValue,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern USHORT DevIORead3(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psValue,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId, USHORT usPriorityMax );

extern USHORT DevIOReadDayTime2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_DAY_TIME_VALUE psDayTimeValue,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern USHORT DevIOWrite2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psValue,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern USHORT DevIOWrite3(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_VALUE psValue,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId, BOOL bNoEvents, PCHAR* ppchLocked);

extern USHORT DevIOWriteDayTime2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_DAY_TIME_VALUE psDayTimeValue,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern USHORT DevIOFile2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_FILE_ATTRIBUTS psFileAttributs,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);

extern USHORT DevIOHistorical2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_HISTORICAL_ATTRIBUTS psFileAttributs,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId );

extern USHORT DevIOHistorical3(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_HISTORICAL_ATTRIBUTS psFileAttributs,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId, USHORT usPriorityMax );

extern USHORT DevIOIoControl2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
								enum e_DEVIO_Access usAccess, _PDEVIO_IOCTRL psIoCtrl,
									_PDEVIO_STATUS pStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,_PDEVIO_ID psDevIOId);

extern USHORT DevIOWritePeriodic2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
									enum e_DEVIO_IOCTRL usStartStop,
									ULONG ulPeriodicity, _PDEVIO_ID psDevIOId);


extern USHORT DevIOReadPeriodic2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,
								   enum e_DEVIO_IOCTRL usStartStop,
									ULONG ulPeriodicity, _PDEVIO_ID psDevIOId);


extern USHORT DevIOActivePeriodic2(PSZ pszName,_DEVIO_OBJECT_HANDLE hDevIOHandle,_PDEVIO_ID psDevIOId);
extern USHORT DevIODesactivePeriodic2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,_PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOSuspend2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									 _PDEVIO_ID psDevIOId);

extern DEVIO_API USHORT DevIOResume2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									_PDEVIO_ID psDevIOId);


extern USHORT	DevIOStopPeriodicRW(_PDEVIO_PASSPORT psPassport, USHORT usDevIOAccess,ULONG ulPeriodicity);


extern USHORT	DevIOServerEventValidatePassportEquipment( UCHAR aucName[], PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment );
extern USHORT	DevIOServerEventValidatePassportData( UCHAR aucName[], PDEVIO_SRV_READWRITE psReqReadWrite );
extern USHORT	DevIOServerEventValidatePassportDayTime( UCHAR aucName[], PDEVIO_SRV_TIME psReqTime );
extern USHORT	DevIOServerEventValidatePassportFile( UCHAR aucName[], PDEVIO_SRV_FILE psReqFile );
extern USHORT	DevIOServerEventValidatePassportHistorical( UCHAR aucName[], PDEVIO_SRV_HISTORICAL psReqHisto );
extern USHORT	DevIOServerEventValidatePassportIOCtrl( UCHAR aucName[], PDEVIO_SRV_IOCTRL psReqIOCtrl );
extern USHORT	DevIOServerEventValidatePassportHistoricalRecord( UCHAR aucName[], PDEVIO_SRV_HISTORICAL_RECORD psReqHistoRecord );
extern USHORT	DevIOServerEventValidatePassportCnx( UCHAR aucName[], PDEVIO_SRV_CNX psReqCnxDcnx );
extern USHORT	DevIOServerEventValidatePassportDiscovery( UCHAR aucName[], PDEVIO_SRV_EQUIPMENT_DISCOVERY psReqEquipmentDiscovery );

//extern VOID DevIORedundancy(VOID);

extern VOID DevioSetWatchdog(VOID);

extern USHORT DevIOSetSynchronous(PHANDLE phSynchronous, _DEVIO_CLIENT_HANDLE hClientHandle);
extern USHORT DevIOWaitSynchronous(HANDLE hSynchronous, LONG ulTimeout);
extern USHORT DevIOEndSynchronous(_DEVIO_CLIENT_HANDLE hClientHandle);
//surveillance Disque
extern DWORD WINAPI DevIOThreadDiskMonitoring(_PDEVIO_CLIENT_HANDLE phDevIOClient);

#endif /* _DEVIO_SRV_H_ */
