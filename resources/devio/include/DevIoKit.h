#ifndef _H_DEVIOKIT_H_
#define _H_DEVIOKIT_H_
/******************************************************************************/
/**																		     **/
/** NOM DU FICHIER: DevIOKit.H		V1.0									 **/
/**																		     **/
/**   COMMENTAIRES:														     **/
/**																		     **/
/**   Fichier du Kit de développement pour VISUAL C++ Microsoft WINDOWS		 **/
/**																		     **/
/**   Le fichier doit être inclu dans les logiciels sources des interfaces	 **/
/**   equipements et canaux.
/**																		     **/
/**   Définition des données et fonctions relatives à l'intègration du       **/
/**   produit DevIO.														 **/
/**																		     **/
/**   LIBRAIRIE:															 **/
/**																			 **/
/**		WINDOWS NT:		DEVIOKIT.lib	DEVIOKIT.DLL						 **/
/**		WINDOWS NT:		DEVIOAPI.lib	DEVIOAPI.DLL						 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2000-2003			 **/
/**--------------------------------------------------------------------------**/	
/**	Historique des évolutions de l'API :									 **/
/**	11/2000 : V1.0 	Création après refonte de GCOM/GCOMRIC et TELERIC		 **/	
/**--------------------------------------------------------------------------**/	
/** Propriété de TECHNILOG. Produit déposé APP								 **/
/******************************************************************************/

#include "devio.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef WIN32
    #if !defined(_DEVIO_KIT_)
		#define 	DEVIO_KIT  _declspec(dllimport) 
    #else
		#define 	DEVIO_KIT  _declspec(dllexport) 
    #endif
#else
	#define 		DEVIO_KIT
#endif

// Regitre NT
#define DEVIO_REG_SUB_PATH "SOFTWARE\\Technilog\\Devio"
#define DEVIO_NAME_SERVEUR	"DEVIOSRV"

//
// Clients applications 
//-------------------------------------------------------------------------------
//
// Internals messages, services
//-----------------------------------------------------------------------------------------------

// Request priority. Sever <-> Interfaces
enum e_DevIOSrvPriorite{
	DEVIO_PRIORITY_LOW,
	DEVIO_PRIORITY_MIDDLE_LOW,
	DEVIO_PRIORITY_MIDDLE_HIGH,
	DEVIO_PRIORITY_HIGH
	};

// Compatibilite, a supprimer
#define DEVIO_PRIORITY_MIDLE_LOW	DEVIO_PRIORITY_MIDDLE_LOW
#define DEVIO_PRIORITY_MIDLE_HIGHT	DEVIO_PRIORITY_MIDDLE_HIGH
#define DEVIO_PRIORITY_HIGHT		DEVIO_PRIORITY_HIGH



// Type of LIST
typedef enum {
	DEVIO_LIST_FIFO		= 1,	
	DEVIO_LIST_LIFO        ,
	DEVIO_LIST_PRIO        ,
	DEVIO_MAX_LIST_TYPE
} _DEVIO_LIST_TYPE;

// Log file
#define DEVIO_ANALYSER "DevIoAnalyser"
#define DEVIO_PREFIXE_LOG		"-LOG"
#define DEVIO_DEFAULT_LOG_SIZE	0xffffffff	

// analyser type
#define DEVIO_ANALYSER_TXRX "TxRx"
#define DEVIO_ANALYSER_TXRXSIG "TxRxSig"
#define DEVIO_ANALYSER_TXRX_LOG "TxRxLog"
#define DEVIO_ANALYSER_TXRXSIG_LOG "TxRxSigLog"

typedef enum {
	DEVIO_REQUEST,
	DEVIO_RESPONSE,
	DEVIO_UNSOLLICITED,
	DEVIO_DROPPED
} _DEVIO_ECHANGE_TYPE;

// pour l'analyseur de lignes
enum e_DEVIO_ANALYSER_MODE{
	DEVIO_ANALYSER_RECEIVE ,
	DEVIO_ANALYSER_SEND,
	DEVIO_ANALYSER_HEXA,
	DEVIO_ANALYSER_ASCII,
	DEVIO_ANALYSER_RECEIVE_ERROR ,
};

// pour gestion  des junctions
enum e_DEVIO_JUNCTION{
		DEVIO_RTS,	
		DEVIO_CTS,
		DEVIO_DTR,	
		DEVIO_DSR,	
		DEVIO_RING,
		DEVIO_CD,
		DEVIO_MAX_SIGNAL_JUNCTION   // Nombre max de signaux
};

// pour gestion des connexions
typedef enum e_DEVIO_IC_TYPE
{
	DEVIO_IC_TCPIP,
	DEVIO_IC_TAPI,
	DEVIO_IC_RAS
} E_DEVIO_IC_TYPE;


#define DEVIO_NO_FLAG					0x00000000
#define DEVIO_FLAG_HISTORICAL			0x00000001
#define DEVIO_FLAG_ALARM				0x00000002
#define DEVIO_FLAG_AL_MIN				0x00000004
#define DEVIO_FLAG_AL_MAX				0x00000008
#define DEVIO_FLAG_AL_EXCEPT_RANGE		0x00000010
#define DEVIO_FLAG_AL_HARD_FAILURE		0x00000020
#define DEVIO_FLAG_AL_READ_BACK			0x00000040
#define DEVIO_FLAG_AL_MAINTENANCE		0x00000080
#define DEVIO_FLAG_SUMMARY				0x00000100 // aka Bilan

#define DEVIO_REQUEST_WAIT		1	// Request infinite wait 
#define DEVIO_REQUEST_NO_WAIT	2	// Request no infinite wait 

#define DEVIO_PARAMETER_HISTORICAL_INCOMING_CALL	"-HISTOALRM"
#define DEVIO_PARAMETER_ALARMS						"-ALARMS"
#define DEVIO_ARGUMENT_WARNING_SESSION               "-WS"
#define DEVIO_ARGUMENT_WARNING_INACTIVITY            "-WI"

#define DEVIO_REDUNDANCY_SHARE_NAME	"DEVIORDSHARE"

enum e_DevIOSrvRID{
	DEVIO_RID_INIT_INTERFACE_EQUIPMENT = 1,
	DEVIO_RID_INIT_INTERFACE_CHANNEL, 

	DEVIO_RID_CONNECTION,				// CONNECTION PHYSIQUE (interface canal) d'équipement ou de canal 
	DEVIO_RID_DISCONNECTION,			// DECONNECTION PHYSIQUE (interface canal) d'équipement ou de canal 

	DEVIO_RID_EQUIPMENT,				// commande d'initialisation logique d'une liste d'équipements

	DEVIO_RID_READ,						// commande de lecture (bloc ou non)
	DEVIO_RID_WRITE,					// commande d'écriture (bloc ou non)
	
	DEVIO_RID_READ_DAYTIME,			// commande de lecture horodatatge
	DEVIO_RID_WRITE_DAYTIME,			// commande d'écriture horodatatge
	
	DEVIO_RID_FILE,						// transfert fichier
	DEVIO_RID_HISTORICAL,				// transfert d'historique

	DEVIO_RID_UNSOLLICITED_CONNECTION,	// CONNECTION d'équipement ou de canal spontanée 
	DEVIO_RID_UNSOLLICITED_DISCONNECTION,// déCONNECTION d'équipement ou de canal spontanée 
	DEVIO_RID_UNSOLLICITED_READ,		// commande de réception de données spontanées 
	DEVIO_RID_UNSOLLICITED_FILE,		// commande de réception de fichiers spontanés 
	DEVIO_RID_UNSOLLICITED_HISTORICAL,	// commande de réception d'historiques spontanés 
	DEVIO_RID_UNSOLLICITED_DAYTIME,	    // commande de réception de lecture horloge spontanées 
	DEVIO_RID_UNSOLLICITED_IOCTRL,		// commande de réception de données de type IOCONTROL
	
	DEVIO_RID_SUSPEND,					// arrêt temporaire de l'interface liaison ou protocole
	DEVIO_RID_RESUME,					// Réactivation de l'interface liaison ou protocole
										// en état initial automate..				
	DEVIO_RID_IOCTRL,					// commandes diverses spécifiques aux protocoles et
										// liaisons.

	DEVIO_RID_SEND_WITH_ACK,			// émission de données avec demande d'acquittement
										// de l'émission
	DEVIO_RID_SEND_WITH_NO_ACK,			// émission sans besoin d'acquittement
	DEVIO_RID_EVENT_CHANNEL,			// réception de données, changement de statuts

	DEVIO_RID_EVENT_DATA,				// internal use : data change
	DEVIO_RID_EVENT_FILE,				// internal use : file change
	DEVIO_RID_EVENT_HISTORICAL,			// internal use : historical change
	DEVIO_RID_EVENT_IOCTRL,				// internal use : IO Control

	DEVIO_RID_STOP,
	
	DEVIO_RID_STATUS,					// modification de status de communication

	DEVIO_RID_UNSOLLICITED_WRITE,		// commande de demande de fourniture de sortie en non sollicité
	DEVIO_RID_HISTORICAL_RECORD,

	DEVIO_RID_SEND_WITH_ACK_TIME,		// émission de données avec demande d'acquittement
										// de l'émission, avec horodatage
	DEVIO_RID_SEND_WITH_NO_ACK_TIME,	// émission sans besoin d'acquittement, avec horodatage
	DEVIO_RID_EVENT_CHANNEL_TIME,		// réception de données, changement de statuts, avec horodatage

	DEVIO_RID_INCOMING_CALL_DESTINATION,		// lien entre appels entrants sur les IC et les IE contactées.

	DEVIO_RID_DISCOVERY,				// demande/réponse d'auto découverte d'un équipement
	DEVIO_RID_DISCOVERY_RECORD,			// transfert d'enregistrement de données en cours d'auto découverte.

	DEVIO_RID_TASK_HISTORICAL,

	// RID pour la redondance
	DEVIO_RID_RD_IDENTITY,
	DEVIO_RID_RD_REALTIME,
	DEVIO_RID_RD_ENTITY,
	DEVIO_RID_RD_DATABASE,
	DEVIO_RID_RD_STOP,
	DEVIO_RID_RD_LIFE,

	DEVIO_RID_RESTART,					// Réinitialisation d'une interface

	DEVIO_RID_INCOMING_CONNECTION_ERROR,	// Envoyé par une IC si connection entrante en erreur
	DEVIO_RID_EXTENDED_CONNECTION,			// Envoyé à une IC pour prolonger une connection (redemmarrer le timer de session)
	DEVIO_RID_EVENT,
	DEVIO_RID_INCOMING_IOCTRL,				//IO_CTRL souhaité pour un Equipement envoyé par l'IE
	DEVIO_RID_INCOMING_FAIL_IDENT,			//DDM6426 Envoyé par l'IE en cas d'echec d'identification - Numéro différent de la branche ElyoHistoAlarms
	DEVIO_RID_EVENT_CHANNEL_INFO,		    //Informations du canal vers l'IE (certificats, débits, statistiques, ...)
	DEVIO_RID_STATISTICS,				    //Informations statistiques vers le serveur (depuis les canaux ou les IE)
	DEVIO_RID_REQUEST_DISCONNECTION,	    //Une interface demande une déconnexion suite à une erreur d'échange
	DEVIO_RID_RESERVE_5,				    //pour le futur
	DEVIO_RID_RESERVE_6,				    //pour le futur
	DEVIO_RID_RESERVE_7,				    //pour le futur
	DEVIO_RID_RESERVE_8,				    //pour le futur
	DEVIO_RID_RESERVE_9,				    //pour le futur

	DEVIO_RID_MAX,
	DEVIO_RID_USER						// offset for spécifics user RID
	};

#define INTEL_CODING "INTEL"
#define MOTO_CODING	 "MOTO"

enum e_DevioPDUCoding{
	DEVIO_PDU_INTEL_CODING,
	DEVIO_PDU_MOTOROLA_CODING,
	DEVIO_PDU_MAX_CODING
};

// flag de control dynamique des canaux
#define	DEVIO_CHANNEL_CTRL_FLAG_HEXA	0x01	// affichage analyseur en HEXA : 0=ASCII


typedef struct s_DevIORequestHeader{
	USHORT				  usFirstLastAcces; // indique le premier ou le dernier acces à ces objects.e_FirstLastAcces
	_DEVIO_CLIENT_HANDLE  hClientHandle ; // identifiant du client	
	USHORT		          usClientRid;	// identification dynamique de la requête. Pour
										// association questions/réponses.
	USHORT				usAcces;		// Synchrone, aynchrone, Périodique
	_DEVIO_PASSPORT		sPassport ;	// identité de l'objet dans la BD
	_DEVIO_STATUS		sStatus; // status de communication des couches et équipements
	UCHAR				aucChannelInterface[DEVIO_NAME_LAYER+1];		// nom de la couche inférieure
    UCHAR				aucChannelAddress[DEVIO_LEN_ADDRESS+1]; // Channel adress : COM1, COM2 or ...
	ULONG				ulTimeOut;			// TimeOUt de réponse : 0 = infini
	USHORT				usNumberOfRetry;	// Nombre de reprise 
	ULONG				ulInactivityDelay;	// Délai de surveillance activité 0 = infini
	ULONG				ulSessionDelay;		// Délai de session 0 = infini
	USHORT				usIdCnx;		// Id de connexion, interne à l'interface canal
	HANDLE				hHandleCnx;		// Handle du canal de communication
	HANDLE				hHandleRequest;	// Gestion des requêtes API <=> IC/IE
	_DEVIO_TIME			sTimeRequest;
	_DEVIO_TIME			sTimeRecept;
	_DEVIO_TIME			sTimeResponse;
}DEVIO_SRV_HEADER,*PDEVIO_SRV_HEADER;

typedef struct s_DevIOSrvEquipement {
	_DEVIO_STATUS	sStatus;	   // status associé à l'équipement, en retour de l'interface
	_DEVIO_OBJECT_HANDLE hHandle;  // handle de l'objet equipement
	UCHAR				aucAddress[DEVIO_LEN_ADDRESS_EQUIPMENT + 1]; // adresse de l'équipement
	UCHAR				aucParameters[DEVIO_LEN_PARAMETERS + 1];
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS + 1]; // Call adress if RTC, ISDN...
	UCHAR				aucUser[DEVIO_LEN_USER + 1];
	UCHAR				aucPassword[DEVIO_LEN_PASSWORD + 1];
	// Call adress if RTC, ISDN...
	UCHAR				aucCallAddress[DEVIO_MAX_CHANNEL_EQ][DEVIO_LEN_CALL_ADDRESS + 1];
	// parameters (index in s_DEVIO_CHANNEL_PARAMETERS) for eatch channel
	DEVIO_OBJECT_NUMBER	ausChannelParametersNumber[DEVIO_MAX_CHANNEL_EQ];
	// Channel (index in s_DEVIO_CHANNEL..) if no, DEVIO_UNSIGNIFIANT.
	DEVIO_OBJECT_NUMBER	ausChannelNumber[DEVIO_MAX_CHANNEL_EQ];
	ULONG				ulTimeOut;	// time out réponse
	USHORT				usMaxRetry;	// maximum de reprise
	BOOL				bCallback;
}DEVIO_SRV_EQUIPMENT, * PDEVIO_SRV_EQUIPMENT;

typedef struct s_DevIOSrvInitInterfaceEquipment{
	DEVIO_SRV_HEADER	sHeader;
	SHORT	sRedundancy;
	CHAR	cRedundancy;
	CHAR	achRDHostName[MAX_COMPUTERNAME_LENGTH + 1];
	CHAR	achComputerName[MAX_COMPUTERNAME_LENGTH + 1];
	CHAR	pszDataBase[MAX_PATH]; // active Data Base
	DEVIO_OBJECT_NUMBER  usInterfaceNumber ;	   // numéro de l'interface dans la BD mémoire
	_DEVIO_BOARD				sBoard;
	_DEVIO_EQUIPMENT_INTERFACE	sEquipmentInterface;
	USHORT				usNumberOfEquipment;// Nombre d'équipements ciblés
	DEVIO_SRV_EQUIPMENT sEquipment[1];
}DEVIO_SRV_INIT_INTERFACE_EQ,*PDEVIO_SRV_INIT_INTERFACE_EQ ;


typedef struct s_DevIOSrvInitInterfaceChannel{
	DEVIO_SRV_HEADER	sHeader;
	CHAR	pszDataBase[MAX_PATH]; // active Data Base
	DEVIO_OBJECT_NUMBER  usInterfaceNumber ;	   // numéro de l'interface dans la DB mémoire
	DEVIO_OBJECT_NUMBER	usChannelNumber;		   // numéro de l'interface dans la DB
	_DEVIO_BOARD			sBoard;
	_DEVIO_CHANNEL_INTERFACE	sChannelInterface;
	_DEVIO_CHANNEL_PARAMETERS	sChannelParameters;
	_DEVIO_CHANNEL			sChannel;
}DEVIO_SRV_INIT_INTERFACE_CHANNEL,*PDEVIO_SRV_INIT_INTERFACE_CHANNEL ;

typedef struct s_DevIOSrvInitChannel{
	DEVIO_SRV_HEADER	sHeader;
	USHORT	usChannelNumber;		   // numéro de l'interface dans la DB
	_DEVIO_CHANNEL_PARAMETERS	sChannelParameters;
	_DEVIO_CHANNEL			sChannel;
}DEVIO_SRV_INIT_CHANNEL,*PDEVIO_SRV_INIT_CHANNEL ;

typedef struct	s_SrvDevioObject{
	USHORT			usType;			// type d'objet BOOL, UCHAR...Devio_type
	_DEVIO_OBJECT_HANDLE hHandle;  // handle de l'objet
	USHORT			usTypeIO;		// entrée, sortie ou entrée/sortie
	UCHAR			aucAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR			aucParameters[DEVIO_LEN_OBJECT_PARAMETERS+1];
	_DEVIO_VALUE	sValue	 ;
	_DEVIO_TIME		sTime;
	_DEVIO_STATE	usState;
}DEVIO_SRV_OBJECT, *PDEVIO_SRV_OBJECT;


#pragma pack(1)
typedef struct s_DevIOSrvReadWriteIO{
	DEVIO_SRV_HEADER	sHeader;
	_DEVIO_OBJECT_HANDLE hEquipmentHandle;  // handle de l'objet equipement
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR				aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...
	_DEVIO_OBJECT_HANDLE hBlocHandle;  // handle de l'objet
	UCHAR				aucBlocAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucBlocParameters[DEVIO_LEN_PARAMETERS+1];
	USHORT				usBlocTypeIO;		// entrée, sortie ou entrée/sortie
	USHORT				usNumberOfData ;
	ULONG				ulPeriodicity;
	DEVIO_SRV_OBJECT	sObject[1];
}   DEVIO_SRV_READWRITE,*PDEVIO_SRV_READWRITE,
	DEVIO_SRV_READ,*PDEVIO_SRV_READ, DEVIO_SRV_WRITE,*PDEVIO_SRV_WRITE ;
#pragma pack()

typedef struct s_DevIOSrvTime{
	DEVIO_SRV_HEADER	sHeader;
	_DEVIO_OBJECT_HANDLE hEquipmentHandle;  // handle de l'objet equipement
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR				aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...
	_DEVIO_OBJECT_HANDLE hHandle;  // handle de l'objet
	USHORT				usTypeIO;  // entrée, sortie ou entrée/sortie
	// adressage des entités date / heure dans l'équipement.
	UCHAR				aucAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucDayAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucMonthAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucYearAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucHourAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucMinuteAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucSecondAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucNumDayInWeek[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucNumWeekAddress[DEVIO_LEN_ADDRESS+1];

	UCHAR					aucParameters[DEVIO_LEN_OBJECT_PARAMETERS+1];
	// valeur de l'horloge interne à l'équipement.
	_DEVIO_DAY_TIME_VALUE	sDayTime ;
	// datation de l'échange
	_DEVIO_TIME				sTime;
	// etat de la valeur
	_DEVIO_STATE			usState;
}   DEVIO_SRV_TIME,*PDEVIO_SRV_TIME,
	DEVIO_SRV_READ_TIME,*PDEVIO_SRV_READ_TIME, DEVIO_SRV_WRITE_TIME,*PDEVIO_SRV_WRITE_TIME;

#pragma pack(1)
typedef struct s_DevIOSrvReadWriteFile{
	DEVIO_SRV_HEADER	sHeader;
	_DEVIO_OBJECT_HANDLE hEquipmentHandle;  // handle de l'objet equipement
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR				aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...
	_DEVIO_OBJECT_HANDLE hHandle;  // handle de l'objet
	USHORT				usTypeIO;  // entrée, sortie ou entrée/sortie
	// File operation
	_DEVIO_FILE_ATTRIBUTS sFile;
	// File Parameter
	UCHAR				aucFileAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucFileParameters[DEVIO_LEN_PARAMETERS+1];
	// datation de l'échange
	_DEVIO_TIME			sTime;
	// etat de la valeur
	_DEVIO_STATE		usState;
	// 
	_DEVIO_OBJECT_HANDLE hBlocHandle;  // handle de l'objet equipement
	UCHAR				aucBlocAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucBlocParameters[DEVIO_LEN_PARAMETERS+1];
	USHORT				usBlocTypeIO;		// entrée, sortie ou entrée/sortie
	DEVIO_OBJECT_NUMBER	usNumberOfData ;
	DEVIO_SRV_OBJECT	sObject[1];
}DEVIO_SRV_FILE,*PDEVIO_SRV_FILE;
#pragma pack()


#pragma pack(1)
typedef struct s_DevIOSrvIoControl{
	DEVIO_SRV_HEADER	sHeader;
	_DEVIO_OBJECT_HANDLE hEquipmentHandle;  // handle de l'objet equipement
										    // NULL si interface canal ou d'échange				
	UCHAR				 aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
											// adresse de l'équipement ou vide
											// si interface canal ou d'échange
	UCHAR				 aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];
											// paramètres de l'équipement ou vide
											// si interface canal ou d'échange
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...
	_DEVIO_OBJECT_HANDLE hHandle;  // handle de l'objet : interface d'échange
								   // ou interface canal ou équipement	 
	USHORT				usTypeIO;  // entrée, sortie ou entrée/sortie
	// File operation
	_DEVIO_IOCTRL sIoCtrl;
	// datation de l'échange
	_DEVIO_TIME			sTime;
	// etat de l'IO Ctrl
	_DEVIO_STATE		usState;
}DEVIO_SRV_IOCTRL,*PDEVIO_SRV_IOCTRL;
#pragma pack()

typedef struct s_DevIOSrvReadWriteHistorical{
	DEVIO_SRV_HEADER	sHeader;
	UCHAR				aucEquipmentInterface[DEVIO_NAME_LAYER+1];
	_DEVIO_OBJECT_HANDLE hEquipmentHandle;  // handle de l'objet equipement
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR				aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...
	_DEVIO_OBJECT_HANDLE hHandle;  // handle de l'objet
	USHORT				usTypeIO;  // entrée, sortie ou entrée/sortie
	// File operation
	_DEVIO_HISTORICAL_ATTRIBUTS	sHistorical;
	// Historical data Parameter
	UCHAR				aucParameters[DEVIO_LEN_PARAMETERS+1];
	// datation de l'échange
	_DEVIO_TIME			sTime;
	// etat de la valeur
	_DEVIO_STATE		usState;
	// 
	UCHAR				aucBlocAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				aucBlocParameters[DEVIO_LEN_PARAMETERS+1];
	USHORT				usBlocTypeIO;		// entrée, sortie ou entrée/sortie
	DEVIO_OBJECT_NUMBER	usNumberOfData ;
	DEVIO_SRV_OBJECT	sObject[1];
}DEVIO_SRV_HISTORICAL,*PDEVIO_SRV_HISTORICAL;

// nombre de paquets d'historiques
#define DEVIO_MAX_HISTO_RECORD 100

#pragma pack(1)
typedef struct s_DevIOSrvReadWriteHistoricalRecord{
	DEVIO_SRV_HEADER		sHeader;
	DEVIO_SRV_HISTORICAL	sHistoricalRequest;
	USHORT					usOffsetDataArray;
	USHORT					usNumberOfRecords;
	_DEVIO_HISTO_RECORD		sRecord[DEVIO_MAX_HISTO_RECORD+1];
}DEVIO_SRV_HISTORICAL_RECORD,*PDEVIO_SRV_HISTORICAL_RECORD;
#pragma pack()

// @@ BG 10/08/2005 ajout histo data
typedef struct s_DevIOSrvReadWriteHistoricalDataRecord{
	USHORT					usNumberOfRecords;
	DEVIO_SRV_HEADER		sHeader;
	DEVIO_SRV_READ			sReadRequest;
}DEVIO_SRV_HISTORICAL_DATA_RECORD,*PDEVIO_SRV_HISTORICAL_DATA_RECORD;

typedef struct s_DevIOSrvIoCtrlEquipment{ // commande d'acccès à un équipement 
	DEVIO_SRV_HEADER	sHeader;
	_DEVIO_IOCTRL		sIoCtrl;			// IO ctrl sur les équipements, si RID_IOCTRL
	USHORT				usNumberOfEquipment;// Nombre d'équipements ciblés
	DEVIO_SRV_EQUIPMENT sEquipment[1];
}DEVIO_SRV_IOCTRL_EQUIPMENT,*PDEVIO_SRV_IOCTRL_EQUIPMENT ;


typedef struct s_DevIOSrvCnxDiscnx{
	DEVIO_SRV_HEADER	sHeader;
	_DEVIO_CHANNEL_INTERFACE sChannelInterface	 ; // interface .exe du canal de communication.
	_DEVIO_CHANNEL			 sChannel			 ; // canal de communication.(COM1.. socket...)
	_DEVIO_CHANNEL_PARAMETERS sChannelParameters ; // paramètres de communication.
	_DEVIO_OBJECT_HANDLE hEquipmentHandle;  // handle de l'objet equipement
	UCHAR				aucEquipmentInterfaceName[DEVIO_LEN_OBJECT_NAME+1];
	UCHAR				aucEquipmentName[DEVIO_LEN_OBJECT_NAME+1];
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR				aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1];
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...
	UCHAR				aucEquipmentUser[DEVIO_LEN_USER + 1];
	UCHAR				aucEquipmentPassword[DEVIO_LEN_PASSWORD + 1];
	USHORT				usRetryNumber;
	USHORT				usNbAvailable;
	INT					iCallback;
	ULONG				ulContext;
}DEVIO_SRV_CNX,*PDEVIO_SRV_CNX, DEVIO_SRV_DCNX,*PDEVIO_SRV_DCNX,DEVIO_SRV_EXTEND_CNX,*PDEVIO_SRV_EXTEND_CNX;

typedef struct s_DevIOSrvIncomingIoCtrl{
	DEVIO_SRV_HEADER	sHeader;
	_DEVIO_OBJECT_HANDLE hEquipmentHandle;  // handle de l'objet equipement
	UCHAR				aucEquipmentName[DEVIO_LEN_OBJECT_NAME+1];
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	USHORT              usIoCtrl;
}DEVIO_SRV_INCOMING_IOCTRL,*PDEVIO_SRV_INCOMING_IOCTRL;

typedef struct s_DevIOSrvStatus{
	DEVIO_SRV_HEADER	sHeader;
	_DEVIO_ID			sObjectId;					  // Identité de l'objet affecté du statut
	_DEVIO_STATUS		sStatus;					  // Status
	UCHAR				aucEquipmentInterfaceName[DEVIO_LEN_OBJECT_NAME+1]; // pour non solicité
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];			// reconnu par adresse
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...
	BOOL				bHeritage;					 // all dependances are set as the same status
	USHORT				usHeritageState;
}DEVIO_SRV_STATUS,*PDEVIO_SRV_STATUS;

// structure d'émission / réception et indications d'événements (perte interface..):
// une interface équipement émet des données vers un canal 
// ou un canal acquitte l'émission pour une Interface équipement.
// ou un canal envoie des données reçues ou l'état des canaux et interface de communication
typedef struct s_DevIOSrvSendReceive{
	_DEVIO_STATUS	sStatus; // status de communication des couches en retour,
    UCHAR			aucChannelAddress[DEVIO_LEN_ADDRESS+1]; // Channel adress : COM1, COM2 or ...
	UCHAR			aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...
	ULONG			ulControlFlag; // options  dynamiques 
								   // de fonctionnement. cf define des "CHANNEL_CTRL_FLAG"
	ULONG	ulNumberOfByte;	// nombre d'octets à emettre 
	ULONG	ulNumberOfByteSend;	// nombre d'octets émis, positionner par l'interface canal
								// lors de l'acquittement de l'émission, si DEVIO_RID_SEND_WITH_ACK
	BYTE    abyFrame[1];	// octets à émettre 
}DEVIO_SRV_SEND,*PDEVIO_SRV_SEND,DEVIO_SRV_RECEIVE,*PDEVIO_SRV_RECEIVE;

typedef struct s_DevIOSrvSendReceiveTime{
	double dTime;
	DEVIO_SRV_SEND sSendReceive;
	}DEVIO_SRV_SEND_TIME,*PDEVIO_SRV_SEND_TIME,DEVIO_SRV_RECEIVE_TIME,*PDEVIO_SRV_RECEIVE_TIME,
DEVIO_SRV_EVENT_TIME,*PDEVIO_SRV_EVENT_TIME;

// structure d'échange de services de controle (raccrochage...) entre interfaces équipements et interfaces
// canaux..
typedef struct s_DevIOSrvIoCtrlChannel{
	_DEVIO_STATUS	sStatus; // status de communication des couches en retour,
    UCHAR			aucChannelAddress[DEVIO_LEN_ADDRESS+1]; // Channel adress : COM1, COM2 or ...
	UCHAR			aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...
	_DEVIO_IOCTRL	sIoCtrl;			// IO ctrl 
}DEVIO_SRV_IOCTRL_CHANNEL,*PDEVIO_SRV_IOCTRL_CHANNEL;

typedef struct s_DevIOSrvIncomingCallDestination{
	DEVIO_SRV_HEADER	sHeader;
	USHORT  usInterfaceNumber ;	   // numéro de l'interface dans la DB mémoire
	USHORT	usChannelNumber;		   // numéro de l'interface dans la DB
	_DEVIO_BOARD				sBoard;
	_DEVIO_CHANNEL_INTERFACE	sChannelInterface;
	_DEVIO_CHANNEL_PARAMETERS	sChannelParameters;
	_DEVIO_CHANNEL				sChannel;
	USHORT						usNumberOfEquipmentInterface;
	UCHAR						aucEquipmentInterface[DEVIO_MAX_INCOMING_CALL_DESTINATION][DEVIO_NAME_LAYER+1];		// nom de la couche inférieure
	UCHAR						aucEquipmentInterfaceParameters[DEVIO_MAX_INCOMING_CALL_DESTINATION][DEVIO_LEN_PARAMETERS+1]; 
}DEVIO_SRV_INCOMING_CALL_DESTINATION,*PDEVIO_SRV_INCOMING_CALL_DESTINATION;

typedef struct	s_SrvDevioEventData {
	USHORT			usType;			// type d'objet BOOL, UCHAR...Devio_type
	_DEVIO_VALUE	sValue	 ;
} DEVIO_SRV_EVENT_DATA, *PDEVIO_SRV_EVENT_DATA;

#pragma pack(1)
typedef struct s_DevIOSrvEvent {
	DEVIO_SRV_HEADER	sHeader;
	UCHAR				aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...

	_DEVIO_TIME			sTime;
	_DEVIO_STATE		usState;

	USHORT				usNbData;
	DEVIO_SRV_EVENT_DATA sData[1];

} DEVIO_SRV_EVENT, *PDEVIO_SRV_EVENT;
#pragma pack()

// Codes retour du moteur d'automate
#define  DEVIO_STATEMACHINE_OK					-1	// Action effectuée
#define  DEVIO_STATEMACHINE_ERROR				-2	// Action erronée
#define  DEVIO_STATEMACHINE_INHIBIT				-3	// Action inhibée
#define  DEVIO_STATEMACHINE_TRANSITION 			-4	// Erreur de transition

// Type des fonctions d'action de l'automate
typedef INT (*PDEVIO_STATEMACHINE_ACTION)(PVOID pvApplicationCtx);

// Type des fonction de debug
typedef VOID (*DEVIOCALLBACKSTATEMACHINEBEGINDBG)(PSZ pszStateMachineName,
												  PSZ  pszCurrentStateString,
												  PSZ  pszEventString,
												  PVOID pvApplicationCtx);

typedef VOID (*DEVIOCALLBACKSTATEMACHINEENDDBG)(PSZ pszStateMachineName,
												PSZ  pszFinalStateString,
												PSZ  pszCascadeEventString,
												PVOID pvApplicationCtx);

// Type des transitions de la table d'automate
typedef struct _DEVIOSTATEMACHINETRANS
	{
	INT 	 iNextState;					// Next State.
	PDEVIO_STATEMACHINE_ACTION  pactAction;	 // Transition Associate Function
	} DEVIO_STATEMACHINE_TRANSITIONS, far* PDEVIO_STATEMACHINE_TRANSITIONS;

//Type descripteur automate
typedef struct _DEVIOHANDLESTATEMACHINE
	{
	PCHAR	    pcName;		    // Nom de l'automate
	INT 	    iNbStates; 	    // Nombre d'états
	INT 	    iNbEvts;		// Nombre d'événements
	INT 	    iOldState; 	    // Ancien état
	INT 	    iCurrentState;  // Etat courant
	PDEVIO_STATEMACHINE_TRANSITIONS	    pTransTab; 	   // Table de définition des transitions de l'automate
    PSZ         *ppszEtat;      // Tableau de chaînes d'affichage pour les états
    PSZ         *ppszEvt;       // Tableau de chaînes d'affichage pour les états
    DEVIOCALLBACKSTATEMACHINEBEGINDBG  pfnDbgEvt;      // Fonction de débug des événements.
    DEVIOCALLBACKSTATEMACHINEENDDBG  pfnDbgEtat;     // Fonction de débug des états.
	PVOID	    pvCtx; 		    // Contexte de l'automate
	} DEVIO_STATEMACHINE_HANDLE, far* PDEVIO_STATEMACHINE_HANDLE;


// ALGORITHMES : 
//------------------------------------------------------------------------------------------

typedef USHORT	(*PFCT_DEVIO_INIT_ALGO) (_DEVIO_OBJECT_HANDLE, USHORT, PVOID);
// Fonction d'initialisation pour un algorithme pour une information
extern USHORT DevioInitAlgoData( _DEVIO_OBJECT_HANDLE hHandle,
								USHORT	usAlgoID,
								PVOID	pvExtension);

// Structure pour l'initialisation
typedef struct s_ALGO_INIT{
	// Indice de la DLL
	USHORT	usIDDll;
	// Nom de la DLL
	UCHAR	aucDllName[MAX_PATH+1];
	// Paramètres
	PVOID	pvParam;
	// Taille des paramètres
	ULONG	ulParamSize;
	// Type d'init (à chaud, à froid, défaut)
	USHORT	usTypeInitialisation;
	// Pointeur de fonction d'initialisation des extensions
	PFCT_DEVIO_INIT_ALGO	pFctDevioInitAlgo;
}S_ALGO_INIT,*PS_ALGO_INIT;

// Structure pour l'execution
typedef struct s_ALGO_EXEC{
	// Passeport de l'information
	_DEVIO_PASSPORT	sPassPort;
	// Etat de l'information
	USHORT			usState;
	// Valeur de l'information
	_DEVIO_VALUE	sValue;
	// Horodatage de l'information
	_DEVIO_TIME		sTime;
	// Etat de l'algo
	USHORT			usAlgoState;
	// Flag indiquant s'il y a changement d'état ou de valeur
	BOOL			bChange;
	// Paramètres de l'algo
	PVOID			pvParam;
}S_ALGO_EXEC,*PS_ALGO_EXEC;

// Structure pour l'execution
typedef struct s_ALGO_STATE{
	// Passeport de l'information
	_DEVIO_PASSPORT	sPassPort;
	// Etat de l'algo
	USHORT			usAlgoState;
	// Paramètres de l'algo
	PVOID			pvParam;
}S_ALGO_STATE,*PS_ALGO_STATE;

//Pointeur de la fonction d'init de la dll
typedef USHORT	(*PFCT_DEVIO_INIT_DLL) (PS_ALGO_INIT);
//Pointeur de la fonction principale de la dll
typedef USHORT	(*PFCT_DEVIO_EXEC_DLL) (PS_ALGO_EXEC);
//Pointeur de la fonction de récupération de l'état de l'algo de la dll
typedef USHORT	(*PFCT_DEVIO_STATE_DLL) (_DEVIO_OBJECT_HANDLE);
//Pointeur de la fonction d'arrêt de la dll
typedef USHORT	(*PFCT_DEVIO_STOP_DLL) (VOID);

// Fonction et données de gestion des modems
#define DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER	255
#define DEVIO_MODEM_REGISTRY_MIN_LEN_PARAMETER	25
// délimitateur de paramètres "internes" dans une chaine de paramètres HAYES
#define DEVIO_START_ESC_HAYES			'<'
#define DEVIO_STOP_ESC_HAYES			'>'

typedef struct _DevIOModemTapiSetingsRegistry{
	BOOL	bTerminator;
	CHAR	achTerminator[DEVIO_MODEM_REGISTRY_MIN_LEN_PARAMETER+1];	
}DEVIO_MODEM_TAPI_SETTINGS_REGISTRY,*PDEVIO_MODEM_TAPI_SETTINGS_REGISTRY;

typedef struct _DevIOModemTapiSetupRegistry{
	BOOL	bKeyIndex;
	CHAR	achKeyIndex[DEVIO_MODEM_REGISTRY_MIN_LEN_PARAMETER+1];	
	BOOL	bAttachedTo;
	CHAR	achAttachedTo[DEVIO_MODEM_REGISTRY_MIN_LEN_PARAMETER+1];	
	BOOL	bDCBSetup;					// DCB trouvé dans registry
	DCB		sDCB;						
	BOOL	bDriverDesc;				// Description du driver
	CHAR	achDriverDesc[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];	
	BOOL	bDriverVersion;				// Description de la version du driver
	CHAR	achDriverVersion[DEVIO_MODEM_REGISTRY_MIN_LEN_PARAMETER+1];	
	BOOL	bFriendlyName;				// Nom du modem, au sens de la boite de conf du modem..
	CHAR	achFriendlyName[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];	
	BOOL	bLoggingPath;				// fichier log des traces de com..
	CHAR	achLoggingPath[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];	
	BOOL	bManufacturer;				// fabricant
	CHAR	achManufacturer[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];	
	BOOL	bMatchingDeviceId;				// ID du type de modem
	CHAR	achMatchingDeviceId[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];	
	BOOL	bMaximumPortSpeed;
	DWORD   dwMaximumPortSpeed;
	CHAR	achMaximumPortSpeed[DEVIO_MODEM_REGISTRY_MIN_LEN_PARAMETER+1];	
	BOOL	bModel;							// Modèle du modem
	CHAR	achModel[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];	
	BOOL	bProviderName;					// Distributer
	CHAR	achProviderName[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];	
	BOOL	bReset;							// Chaîne de reset HAYES
	CHAR	achReset[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];	
	BOOL	bUserInit;							// Chaîne de reset HAYES
	CHAR	achUserInit[DEVIO_MODEM_REGISTRY_MAX_LEN_PARAMETER+1];	
	DEVIO_MODEM_TAPI_SETTINGS_REGISTRY	sSettings;
}DEVIO_MODEM_TAPI_SETUP_REGISTRY, *PDEVIO_MODEM_TAPI_SETUP_REGISTRY;



#define DEVIO_DISCOVERY_LEN_PARAMETERS_VALUES	256


// Arguments pouvant être trouvés dans l'attribut DEVIO_SRV_EQUIPMENT_DISCOVERY.achDiscoveryArguments
// de la structure ci-dessous

// Demande de création d'items associés au stockage des valeurs des historiques (Ex: en OPC.. :un item
// pour le temps réel, un item pour la valeur Historical)
#define DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE	"-IHDC"

// L'équipement a été au préalable "connecté" par le serveur ....
//
// L'autodécouverte est déclenchées suite à la réception d'une requête de RID : 
//	         DEVIO_RID_EQUIPEMENT_DISCOVERY
// la fin de l'auto découverte est signalée au serveur sur réémission de cette requête (fonctionnement classique !!)

// La requête est conçue comme suit:
//
typedef struct s_DevIOSrvEquipmentDiscovery{
	DEVIO_SRV_HEADER	sHeader;   // renseigne sur le passport de l'équipement initialement créé
	_DEVIO_OBJECT_HANDLE hEquipmentHandle;  // handle de l'objet equipement
	UCHAR   aucEquipmentDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1];
	UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1]; // adresse de l'équipement
	UCHAR	aucEquipmentParameters[DEVIO_LEN_PARAMETERS+1]; // paramètres de l'équipement, issu du modèle équipement "auto configuration".
	UCHAR	aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1]; // Call adress if RTC, ISDN...
	USHORT  auchPinCode[DEVIO_LEN_PARAMETERS+1];
	CHAR    achDiscoveryArguments[DEVIO_LEN_ARGUMENTS+1];
	PVOID	psDiscoveryExtension;							   // internal server use;
	PVOID	psEquipement;									   // internal server use;
}DEVIO_SRV_EQUIPMENT_DISCOVERY,  *PDEVIO_SRV_EQUIPMENT_DISCOVERY;

typedef struct s_DevIOSrvEquipmentDiscoveryObject{
	USHORT				usStartStop;				// début ou fin de découverte de l'objet (hierarchisation des objet : exemple début de Bloc.... Fin de Bloc.
	USHORT				usStatus;					// Statut de découverte de l'objet.
	USHORT				usObjectType;				// Entité échangée (EQUIPMENT, BLOC, DATA, HISTO, FILE)
	ULONG				ulOffsetStructDB;		    // Offset de la structure décrivant l'object (à partir du début de la requête
	USHORT				usNumberOfOthersParameters ;  // nombre de paramètres autres que ceux standards à DevIO...
	ULONG				ulOffsetStructParameters;	// Offset de la première structure d'objet dans le message
	ULONG				ulInfoFlags;
}DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT,  *PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT;

	// le message est construit comme suit:     | ulSize
	//											| sDiscovery (issue de la demande)
	//											| usNumberOfObjects = n  ;
	//											| DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT sObject[0] 
	//											|------------------------------------------------ (fin struct DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS)
	//											| DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT sObject[1]
	//											| ...
	//											| ...
	//										    | DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT sObject[n-1]
	//											|------------------------------------------------
	//											| Struct DBObject[0] = DEVIO_EQUIPMENT, DEVIO_DATA, 
	//											|					 DEVIO_HISTO, DEVIO_FILE
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[0] pour Objet[0]
	//											| ...
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[X] pour Objet[0]
	//											| AsciiValue0
	//											| ...			
	//											| AsciiValueX			
	//                                          |------------------------------------------------
	//											| Struct DBObject[1] = DEVIO_EQUIPMENT, DEVIO_DATA, 
	//											|					 DEVIO_HISTO, DEVIO_FILE
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[0] pour Objet[1]
	//											| ...
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[P] pour Objet[1]
	//											| AsciiValue0
	//											| ...			
	//											| AsciiValueP			

	//                                          |------------------------------------------------
	//											| ...
	//											| ... 	
	//                                          |------------------------------------------------
	//											| Struct DBObject[n-1] = DEVIO_EQUIPMENT, DEVIO_DATA, 
	//											|					 DEVIO_HISTO, DEVIO_FILE
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[Q] pour Objet[n-1]
	//										    | ...
	//											| PDEVIO_DISCOVERY_OTHERS_PARAMETERS : Parameter[Q] pour Objet[n-1]
	//											| AsciiValue0
	//											| ...			
	//											| AsciiValueQ

typedef struct s_DevIOSrvEquipmentDiscoveryRecord{
	DEVIO_SRV_HEADER	sHeader;
	ULONG	ulSize;							// taille totale de la requête
	PDEVIO_SRV_EQUIPMENT_DISCOVERY psDiscovery; // pointeur sur la requête initialement reçue : pour désalloc en fin d'auto découverte
	DEVIO_SRV_EQUIPMENT_DISCOVERY sDiscovery;   // copie de la requête pour le serveur, à chaque paquet
	USHORT usNumberOfObjects;				// nombre d'entités découvertes 
	DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECT sObject[1]; // premier objet découvert
}DEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS,  *PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS;

/* Les fonctions sont appelées suivant la chronologie suivantes (le protocole les appelle donc soit
 au fil de l'eau de l'auto découverte, soit après lecture complète de la configuration, 
 suivant les possibilités offertes....


Début de Création de l'équipement 
		Pour Chaque bloc d'information découverts dans l'équipement :
			Début de Création d'un bloc d'E/S
				Pour chaque E/S du bloc découvertes:		
					Création de l'E/S 
					Fin de Création d l'E/S
			Fin de Création du bloc d'E/S
		
		Pour chaque E/S découverte, non attachée à un bloc :
			Création de l'E/S
			Fin de Création de l'E/S

		Pour chaque Historique  :
			Début de Création de l'Historique 
				Pour chaque E/S associée à l'historique 
						Création du lien E/S
			Fin de Création de l'Historique 

		Pour chaque Fichier (programme horaire) :
			Création du fichier.
				Début de Création de la description du contenu du fichier
			Pour toute la description du contenu du fichier
				Création d'une description de contenu
			Fin de Création de la description du contenu du fichier 

		Fin de Création du fichier
Fin de Création de l'équipement


Exemple:

  usErreur = DevIOStartDiscovery(pReqEquipmentDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								
								  DEVIO_EQUIPMENT,		// Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
								  DEVIO_OK,		// code d'erreur DEVIO associé à la découverte de la présente entité	
								  &sParameters, // la structure sParameters.sEquipement a été renseignées pour les champs découverts...
								  3,			// trois autres paramètres découverts
								  asDevIOOthersParameters, // tableaux des trois paramètres découverts
								  &HandleEquipementDiscovery
								  );									


   if(!usErreur)
   {
			....

			usErreur = DevIOStartDiscovery(HandleEquipementDiscovery, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								
								  DEVIO_BLOC,		// Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
								  DEVIO_OK,		// code d'erreur DEVIO associé à la découverte de la présente entité	
								  &sParameters, // la structure sParameters.sBloc a été renseignées pour les champs découverts...
								  0,			// trois autres paramètres découverts
								  NULL,			// pas d'autres paramètres découverts
								  &HandleBlocDiscovery
								  );									
	
		    if(!usErreur)
		    {
				....

				usErreur = DevIOStopDiscovery(HandleBlocDiscovery);
			}

			...

		usErreur = DevIOStopDiscovery(HandleEquipementDiscovery);
   }
*/


// Kit Functions : 
//------------------------------------------------------------------------------------------
extern DEVIO_KIT USHORT DevIOOpen(UCHAR aucInternalName[],UCHAR aucServerName[]);
extern DEVIO_KIT USHORT DevIOOpen2(UCHAR aucInternalName[],UCHAR aucServeurName[], USHORT usMbxKind);

extern DEVIO_KIT USHORT DevIOReqWait(PSZ aucInternalName,
									 PSZ pszSource,PUSHORT pusRid,
									 PUSHORT pusLength,PUSHORT pusPriority,
									 PULONG pulId,USHORT usWaitMode);

extern DEVIO_KIT USHORT DevIOReqReceiveId
							(PSZ pszInternalName,
							PSZ pszSource,PUSHORT pusRid,PVOID pRequest,
							PUSHORT pusLength,PUSHORT pusPriority,ULONG ulId);
 
extern DEVIO_KIT USHORT DevIOReqSend(PSZ pszInternalName,USHORT usRid,
									 PVOID pRequest,USHORT ulLength,
									 USHORT usPriority);

extern DEVIO_KIT USHORT DevIOReqWaitL(PSZ aucInternalName,
									 PSZ pszSource,PUSHORT pusRid,
									 PULONG pulLength,PUSHORT pusPriority,
									 PULONG pulId,USHORT usWaitMode);

extern DEVIO_KIT USHORT DevIOReqReceiveIdL
							(PSZ pszInternalName,
							PSZ pszSource,PUSHORT pusRid,PVOID pRequest,
							PULONG pulLength,PUSHORT pusPriority,ULONG ulId);
 
extern DEVIO_KIT USHORT DevIOReqSendL(PSZ pszInternalName,USHORT usRid,
									 PVOID pRequest,ULONG ulLength,
									 USHORT usPriority);

extern DEVIO_KIT USHORT DevIOStartHistoricalRecord(PDEVIO_SRV_HISTORICAL psHistoricalRequest, 
													PHANDLE phHistoricalHandle);
extern DEVIO_KIT USHORT DevIOSetHistoricalRecord(HANDLE hHistoricalHandle,
												 _DEVIO_HISTO_RECORD sRecord);
extern DEVIO_KIT USHORT DevIOStopHistoricalRecord(HANDLE hHistoricalHandle,USHORT usStatus);

extern DEVIO_KIT USHORT DevIOStartHistoricalDataRecord(PDEVIO_SRV_READ psReadRequest, 
											PHANDLE phHistoricalHandle,
											USHORT	usBlocTypeIO);
extern DEVIO_KIT USHORT DevIOSetHistoricalDataRecord(HANDLE hHistoricalHandle,
												 _DEVIO_HISTO_RECORD sRecord,
												_DEVIO_OBJECT_HANDLE hHandle,
												USHORT usType,
												USHORT usTypeIO);
extern DEVIO_KIT USHORT DevIOStopHistoricalDataRecord(HANDLE hHistoricalHandle,USHORT usStatus);

extern DEVIO_KIT PCHAR	DevIOMemAlloc(SIZE_T ulLength);

extern DEVIO_KIT PCHAR	DevIOMemReAlloc(PVOID pMem, SIZE_T ulLength);

extern DEVIO_KIT USHORT	DevIOMemFree(PCHAR pcMemory);

extern DEVIO_KIT PSZ DevIOGetNameMbxEvent(PSZ pszInternalName);

extern DEVIO_KIT USHORT	DevIOClose(VOID);

extern DEVIO_KIT USHORT DevIOSecure(PSZ pszProductName);

// Kit Functions for channel interfaces: 
//------------------------------------------------------------------------------------------

extern DEVIO_KIT USHORT DevioCISimulError(VOID);

extern DEVIO_KIT USHORT DevIOCnxAllocContext(USHORT usMaxContext);
extern DEVIO_KIT VOID	DevIOCnxFreeContext(VOID);

extern DEVIO_KIT BOOL DevIOCnxAlloc(PDEVIO_SRV_CNX pCnx,PUSHORT pusIdCnx);
extern DEVIO_KIT BOOL DevIOUnsollicitedCnxAlloc(PDEVIO_SRV_CNX pCnx,PUSHORT pusIdCnx);

extern DEVIO_KIT BOOL DevIOCnxSuccess(PDEVIO_SRV_CNX pCnx,USHORT usIdCnx ,HANDLE HandleCnx);
extern DEVIO_KIT BOOL DevIOCnxGetHandleCnx(PDEVIO_SRV_CNX pCnx,USHORT usIdCnx,PHANDLE pHandleCnx);
extern DEVIO_KIT BOOL DevIOCnxFree(PDEVIO_SRV_CNX pCnx,USHORT usIdCnx);
extern DEVIO_KIT BOOL DevIOChannelActivitySuccess(PSZ pszChannelAddress,USHORT usIdCnx);
extern DEVIO_KIT USHORT DevIOCnxExtendSession(PDEVIO_SRV_CNX pCnx, USHORT usIdCnx);

extern DEVIO_KIT BOOL DevIOChannelGetValueTimer(PCHAR paucChannelAddress, USHORT usIdCnx,
										 PULONG pulTimeSession, PULONG pulTimeInactivity);

extern DEVIO_KIT USHORT DevIOGetICCallAddress (E_DEVIO_IC_TYPE eICType, PSZ pszCallAddress);

extern DEVIO_KIT PDEVIO_SRV_CNX DevIOCnxGetData( USHORT usIdCnx );

extern DEVIO_KIT VOID DevIOCnxSetTimeTemporize(ULONG ulTime);
extern DEVIO_KIT BOOL DevIOCnxSetTemporize(PSZ pszCallAddress);
extern DEVIO_KIT BOOL DevIOCnxIsTemporize(PSZ pszCallAddress);

// ABOUT LIST
extern DEVIO_KIT USHORT DevIOListAlloc(PULONG	pulHandle, _DEVIO_LIST_TYPE eType);
extern DEVIO_KIT USHORT DevIOListFree(ULONG	ulHandle);
extern DEVIO_KIT USHORT DevIOListSet(ULONG ulHandle, USHORT usPriority, ULONG ulLength, PVOID pvData);
extern DEVIO_KIT USHORT DevIOListGet(ULONG ulHandle, PUSHORT pusPriority, PULONG pulLength, PVOID pvData);
extern DEVIO_KIT USHORT DevIOListGetButNotExtract(ULONG ulHandle, PUSHORT pusPriority, PULONG pulLength, PVOID pvData);
//
// Fonctions de dialogue entre les interfaces canaux et les interfaces d'échanges
// 
extern DEVIO_KIT USHORT DevIOLnkDisconnect(PSZ pszChannelInterface,
							  PSZ pszEquipmentCallAddress,
							  LONG lHandle);

extern DEVIO_KIT USHORT DevIOLnkSend(PSZ pszChannelInterface, PSZ pszChannelAddress,
							  PSZ     pszEquipmentCallAddress,
							  USHORT  usRidSend,
							  ULONG   ulNumberOfBytes, BYTE abyFrame[],
							  ULONG   ulControlFlag);

extern DEVIO_KIT USHORT DevIOLnkSendTime(PSZ pszChannelInterface, PSZ pszChannelAddress,
							  PSZ     pszEquipmentCallAddress,
							  USHORT  usRidSend,
							  ULONG   ulNumberOfBytes, BYTE abyFrame[],
							  ULONG   ulControlFlag,
							  double  dMaxSendTime);

extern DEVIO_KIT USHORT DevIOLnkIoCtrl(PSZ pszChannelInterface, PSZ pszChannelAddress,
								PSZ  pszEquipmentCallAddress,								
							    _DEVIO_IOCTRL sIoCtrl);

extern DEVIO_KIT USHORT DevIOLnkAckSend(PSZ pszEquipmentInterface,	PVOID pRequest,USHORT usLength);

extern DEVIO_KIT USHORT DevIOLnkEvent(PSZ pszInterfaceEquipment,
							   PSZ pszChannelAddress,
							   PSZ pszEquipmentCallAddress,
							   ULONG ulNumberOfBytes, BYTE abyFrame[],
							   ULONG ulControlFlag,
							   _DEVIO_STATUS	sStatus);

extern DEVIO_KIT USHORT DevIOLnkEventTime(PSZ pszInterfaceEquipment,
							   PSZ pszChannelAddress,
							   PSZ pszEquipmentCallAddress,
							   ULONG ulNumberOfBytes, BYTE abyFrame[],
							   ULONG ulControlFlag,
							   _DEVIO_STATUS	sStatus,
							   double dTime);

//
// Fonctions de l'analyseur de lignes
//
typedef VOID (*PDEVIOCALLBACKANALYSERKEY)(INT iKey);
typedef BOOL (*GetValueTimerCallback)(PCHAR paucChannelAddress, USHORT usIdCnx, PULONG pulTimeSession, PULONG pulTimeInactivity);

extern DEVIO_KIT VOID DevIOAnalyserSet(PSZ pszAnalyseur, PSZ pszVersion);
extern DEVIO_KIT VOID DevIOAnalyserSetLogPath(PSZ pszPath);
extern DEVIO_KIT VOID DevIOAnalyserLines(INT iLine,PCHAR pucBuffer,USHORT usNbre,
						BOOL bDtr, BOOL bDsr, BOOL bRing, BOOL Cd, BOOL Rts, BOOL Cts);
extern DEVIO_KIT VOID DevIOAnalyserLinesID(INT iLine,PCHAR pucId,PCHAR pucBuffer,USHORT usNbre,
						BOOL bDtr, BOOL bDsr, BOOL bRing, BOOL Cd, BOOL Rts, BOOL Cts);
extern DEVIO_KIT VOID DevIOAnalyserLinesError(PSZ pszFormat,...);
extern DEVIO_KIT VOID DevIOAnalyserError(PSZ pszFormat,...);
extern DEVIO_KIT VOID DevIOAnalyserClearError();
extern DEVIO_KIT VOID DevIOAnalyserMsg(PSZ pszFormat,...);
extern DEVIO_KIT INT  DevIOAnalyserGetKey();

extern DEVIO_KIT VOID DevIOAnalyserSetMenuInhibition(BOOL inhibit);

extern DEVIO_KIT VOID DevIOAnalyserClose(VOID);

extern DEVIO_KIT VOID DevIOAnalyserInformations(USHORT usLigne,PSZ pszFormat,...);
extern DEVIO_KIT VOID DevIOAnalyserSetup(_DEVIO_CHANNEL_PARAMETERS	sChannelParameters);
extern DEVIO_KIT VOID DevIOAnalyserCleanSetup();
extern DEVIO_KIT VOID DevIOAnalyserTiming(PSZ paucChannelAddress,USHORT usIdCnx);
extern DEVIO_KIT VOID DevIOAnalyserHexaAscii(USHORT usMode);
extern DEVIO_KIT VOID DevIOAnalyserChangeHexaAscii(VOID);
extern DEVIO_KIT VOID DevIOAnalyserSetDataMode(VOID);
extern DEVIO_KIT VOID DevIOAnalyserSetCommandMode(VOID);
extern DEVIO_KIT BOOL DevIOAnalyserLogOpen(PSZ pszDirFileLog,ULONG ulMode);
extern DEVIO_KIT BOOL DevIOAnalyserLogWrite(PSZ pszFormat,...);
extern DEVIO_KIT VOID DevIOAnalyserLogClose(VOID);
extern DEVIO_KIT VOID DevIOAnalyserSetKeyHandler(PDEVIOCALLBACKANALYSERKEY pHdlKey);
extern DEVIO_KIT GetValueTimerCallback DevIOAnalyserSetGetValueTimerCallback(GetValueTimerCallback callback);

// debug functions
#define DEVIO_SCR_BACKGROUND  BACKGROUND_BLUE |BACKGROUND_GREEN | BACKGROUND_RED

#define 	DEVIO_SCR_BLUE	 FOREGROUND_BLUE  | DEVIO_SCR_BACKGROUND
#define 	DEVIO_SCR_GREEN	 FOREGROUND_GREEN | DEVIO_SCR_BACKGROUND
#define 	DEVIO_SCR_RED	 FOREGROUND_RED	 | DEVIO_SCR_BACKGROUND
#define 	DEVIO_SCR_WHITE	 FOREGROUND_BLUE  | FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY | DEVIO_SCR_BACKGROUND
#define 	DEVIO_SCR_YELLOW FOREGROUND_GREEN | FOREGROUND_RED   | DEVIO_SCR_BACKGROUND
#define 	DEVIO_SCR_BLACK  DEVIO_SCR_BACKGROUND

#define		DEVIO_SCR_ERROR			DEVIO_SCR_RED
#define		DEVIO_SCR_WARNING		DEVIO_SCR_YELLOW
#define		DEVIO_SCR_INFO			DEVIO_SCR_BLUE
#define		DEVIO_SCR_DEBUG			DEVIO_SCR_GREEN
#define		DEVIO_SCR_TRACE			DEVIO_SCR_BLACK

 
extern DEVIO_KIT VOID DevIOScreenReq(USHORT usRequestResponse, USHORT usRid, PVOID pRequest);

extern DEVIO_KIT VOID DevIOScreenSet(BOOL bScreen);
extern DEVIO_KIT VOID DevIOScreenMsg(USHORT usAttributes, LPCSTR pszFormat,...);
extern DEVIO_KIT VOID DevIOScreenStatus(_PDEVIO_STATUS psStatus);
extern DEVIO_KIT VOID DevIOScreenState(USHORT usState);

// State machine Functions
extern DEVIO_KIT VOID DevIOStateMachineSetup(
						PDEVIO_STATEMACHINE_HANDLE psStateMachineHandle,
						PDEVIO_STATEMACHINE_TRANSITIONS	pStateMachineTransitions,
						INT 		iNumberOfStates,
						INT 		iNumberOfEvents,  
						PCHAR		pcStateMachineName, 
						INT 		iInitialState,
						PVOID		pvApplicationCtx);   // NULL or global structure for application spécific context

extern DEVIO_KIT VOID DevIOStateMachineCtx(
						PDEVIO_STATEMACHINE_HANDLE psStateMachineHandle,
                		PDEVIO_STATEMACHINE_TRANSITIONS	pStateMachineTransitions,
						PCHAR		pcStateMachineName,
						PVOID		pvApplicationCtx);   //  global structure for application spécific context

extern DEVIO_KIT  INT  DevIOStateMachineRun(
						PDEVIO_STATEMACHINE_HANDLE psStateMachineHandle,INT iEvent);

extern DEVIO_KIT  INT  DevIOActionError(PVOID pvApplicationCtx);
extern DEVIO_KIT  INT  DevIOActionNull(PVOID pvApplicationCtx);

extern DEVIO_KIT VOID DevIOStateMachineDebugOn(
						   PDEVIO_STATEMACHINE_HANDLE  psStateMachineHandle,
                           PSZ          *ppszState,  
                           PSZ          *ppszEvent,  
                           DEVIOCALLBACKSTATEMACHINEBEGINDBG   pfnDbgEvent,
                           DEVIOCALLBACKSTATEMACHINEENDDBG   pfnDbgState);

extern DEVIO_KIT VOID DevIOStateMachineDebugOff(PDEVIO_STATEMACHINE_HANDLE psStateMachineHandle);

// Time Function
#ifdef _DEVIO_API_
extern USHORT DevIOGetTime(_PDEVIO_TIME psDevioTime);
extern USHORT DevIOGetTimeDelta(_PDEVIO_TIME psDevioTime1, _PDEVIO_TIME psDevioTime2, _PDEVIO_TIME psDevioTimeDelta);
#else
extern DEVIO_KIT USHORT DevIOGetTime(_PDEVIO_TIME psDevioTime);
extern DEVIO_KIT USHORT DevIOGetTimeDelta(_PDEVIO_TIME psDevioTime1, _PDEVIO_TIME psDevioTime2, _PDEVIO_TIME psDevioTimeDelta);
#endif

// Timer Functions
typedef VOID (*PDEVIOCALLBACKTIMER)(USHORT usIdxTimer, PVOID pvCtxt);
typedef VOID (*PDEVIOCALLBACKTIMER2)(USHORT usIdxTimer, PVOID pvCtxt, ULONG ulStartId);

extern DEVIO_KIT  USHORT DevIOTimerInit(BOOL bProtectedCallback);
extern DEVIO_KIT  USHORT DevIOTimerUninit();
extern DEVIO_KIT  USHORT DevIOTimerAlloc(PDEVIOCALLBACKTIMER pHdlTimer, PUSHORT pusIdxTimer,
										 USHORT usUnused, PVOID pvCtxt);
extern DEVIO_KIT  USHORT DevIOTimerAlloc2(PDEVIOCALLBACKTIMER2 pHdlTimer, PUSHORT pusIdxTimer, PVOID pvCtxt);

extern DEVIO_KIT  USHORT DevIOTimerDesalloc(USHORT usIdxTimer);
extern DEVIO_KIT  USHORT DevIOTimerStart(USHORT usIdxTimer, BOOL bPeriodique, ULONG ulDelai);
extern DEVIO_KIT  USHORT DevIOTimerRestart(USHORT usIdxTimer);
extern DEVIO_KIT  USHORT DevIOTimerStop(USHORT usIdxTimer);
extern DEVIO_KIT  BOOL   DevIOTimerIsRunning(USHORT usIdxTimer);
extern DEVIO_KIT  ULONG  DevIOTimerValue(USHORT usIdxTimer);
extern DEVIO_KIT  ULONG  DevIOTimerStartId(USHORT usIdxTimer);
extern DEVIO_KIT  USHORT DevIOTimerSetCallBack(USHORT usIdxTimer, PDEVIOCALLBACKTIMER pHdlTimer);
extern DEVIO_KIT  USHORT DevIOTimerSetWarningCallBack(USHORT usIdxTimer, PDEVIOCALLBACKTIMER pHdlTimer,ULONG ulWarningDelai);
extern DEVIO_KIT  USHORT DevIOTimerSetWarningCallBack2(USHORT usIdxTimer, PDEVIOCALLBACKTIMER2 pHdlTimer,ULONG ulWarningDelai);
extern DEVIO_KIT  ULONG  DevIOFindTimeOutRatio(PSZ pszArguments, PSZ pszArgToFind, ULONG ulTimeOut);


// Mutex Functions
#define DEVIO_WAIT_MUTEX	0xffffffff

typedef VOID FAR	*DEVIO_MUTEX; 	
typedef DEVIO_MUTEX FAR *PDEVIO_MUTEX;

extern DEVIO_KIT USHORT DevIOMutexCreate(PSZ pszSemName, BOOL bGlobal,PDEVIO_MUTEX phMutex);
extern DEVIO_KIT USHORT DevIOMutexOpen(PSZ pszSemName, BOOL bGlobal,PDEVIO_MUTEX phMutex);
extern DEVIO_KIT USHORT DevIOMutexClose(DEVIO_MUTEX hMutex);
extern DEVIO_KIT USHORT DevIOMutexRequest(DEVIO_MUTEX hMutex, LONG lTimeOut);
extern DEVIO_KIT USHORT DevIOMutexReserve(DEVIO_MUTEX hMutex);
extern DEVIO_KIT USHORT DevIOMutexRelease(DEVIO_MUTEX hMutex);

// Semaphore Functions
#define DEVIO_SEMAPHORE_INFINITE INFINITE

typedef DEVIO_MUTEX		DEVIO_SEMAPHORE;
typedef DEVIO_SEMAPHORE FAR *PDEVIO_SEMAPHORE;

extern DEVIO_KIT VOID DevIOSemaphoreCreate(PDEVIO_SEMAPHORE phSemaphore);
extern DEVIO_KIT VOID DevIOSemaphoreClose(DEVIO_SEMAPHORE phSemaphore);
extern DEVIO_KIT BOOL DevIOSemaphoreWait(DEVIO_SEMAPHORE phSemaphore, DWORD dwMilliseconds);
extern DEVIO_KIT VOID DevIOSemaphoreSignal(DEVIO_SEMAPHORE phSemaphore);

// Coding / decoding PDU
// Standard Address are like "[Byte/BitNumber/NumberOfBits]"
#define DEVIO_START_STANDARD_ADDRESS '['
#define DEVIO_STOP_STANDARD_ADDRESS   ']'
#define DEVIO_BREAK_STANDARD_ADDRESS   '/'

#define DEVIO_SZ_START_STANDARD_ADDRESS "["
#define DEVIO_SZ_STOP_STANDARD_ADDRESS  "]"
#define DEVIO_SZ_BREAK_STANDARD_ADDRESS "/"

#define DEVIO_LOG_MASK_ALL					0xffffffff
#define DEVIO_LOG_MASK_REQ_READ_HEADER		0x00000001
#define DEVIO_LOG_MASK_REQ_READ_DATA_ONLY	0x00000002
#define DEVIO_LOG_MASK_REQ_READ_DATA		0x00000003
#define DEVIO_LOG_MASK_RES_READ_HEADER		0x00000004
#define DEVIO_LOG_MASK_RES_READ_DATA_ONLY	0x00000008
#define DEVIO_LOG_MASK_RES_READ_DATA		0x0000000C

#define DEVIO_LOG_MASK_REQ_WRITE_HEADER		0x00000010
#define DEVIO_LOG_MASK_REQ_WRITE_DATA_ONLY	0x00000020
#define DEVIO_LOG_MASK_REQ_WRITE_DATA		0x00000030
#define DEVIO_LOG_MASK_RES_WRITE_HEADER		0x00000040
#define DEVIO_LOG_MASK_RES_WRITE_DATA_ONLY	0x00000080
#define DEVIO_LOG_MASK_RES_WRITE_DATA		0x000000C0

#define DEVIO_LOG_MASK_REQ_HISTO_HEADER		0x00000100
#define DEVIO_LOG_MASK_REQ_HISTO_DATA_ONLY	0x00000200
#define DEVIO_LOG_MASK_REQ_HISTO_DATA		0x00000300
#define DEVIO_LOG_MASK_RES_HISTO_HEADER		0x00000400
#define DEVIO_LOG_MASK_RES_HISTO_DATA_ONLY	0x00000800
#define DEVIO_LOG_MASK_RES_HISTO_DATA		0x00000C00

#define DEVIO_LOG_MASK_HISTO_RECORD			0x00001000
#define DEVIO_LOG_MASK_HISTO_STAGE			0x00002000

#define DEVIO_LOG_MASK_RED					0x01000000
#define DEVIO_LOG_MASK_BLUE					0x02000000
#define DEVIO_LOG_MASK_GREEN				0x04000000
#define DEVIO_LOG_MASK_YELLOW				0x08000000
#define DEVIO_LOG_MASK_MAGENTA				0x10000000
#define DEVIO_LOG_MASK_CYAN					0x20000000
#define DEVIO_LOG_MASK_BLACK				0x40000000
#define DEVIO_LOG_MASK_WHITE				0x80000000
#define DEVIO_LOG_MASK_ALL_COLORS			0xff000000


extern DEVIO_KIT USHORT DevIOPDUGetSizeObjetInByte(DEVIO_SRV_OBJECT sObject, PUSHORT pusPDUSizeEncoded);
extern DEVIO_KIT USHORT DevIOPDUGetSizePDUInByte(USHORT usPDUMaxSize,
									   PDEVIO_SRV_READWRITE psReadWriteData,
									   PUSHORT pusPDUSizeEncodedDecoded);

extern DEVIO_KIT USHORT DevIOPDUCommonDecoding(
											 enum e_DevioPDUCoding usTypeCoding, 
											 USHORT usDevIOTypeIO,
											 USHORT usPDUSize,
											 BYTE abyPDU[],
											 PDEVIO_SRV_READWRITE psSrvReadWrite);

extern DEVIO_KIT USHORT DevIOPDUCommonDecodingOneObject(enum e_DevioPDUCoding usTypeCoding, 
											 USHORT usPDUSize,BYTE abyPDU[], 
											 PDEVIO_SRV_OBJECT	psObject);

extern DEVIO_KIT USHORT DevIOPDUCommonTransDecodingOneObject(
											enum e_DevioPDUCoding usTypeCoding,
											USHORT usDevIOObjectTypeInPDU, 
											USHORT usPDUSize,						
											BYTE abyPDU[],
											PDEVIO_SRV_OBJECT	psObject) ;

extern DEVIO_KIT USHORT DevIOPDUCommonEncoding(enum e_DevioPDUCoding usTypeCoding, 
											 USHORT usDevIOTypeIO,
											 PDEVIO_SRV_READWRITE psSrvReadWrite,
											 USHORT usPDUSize,
											 BYTE  abyPDU[],PUSHORT pusPDUSizeEncoded);

extern DEVIO_KIT USHORT DevIOPDUCommonEncodingOneObject(
											 enum e_DevioPDUCoding usTypeCoding, 
											 DEVIO_SRV_OBJECT	sObject,
											 USHORT usPDUSize,
											 BYTE abyPDU[],PUSHORT pusPDUSizeEncoded);

extern DEVIO_KIT USHORT DevIOPDUCommonTransEncodingOneObject(
											enum e_DevioPDUCoding usTypeCoding,
											USHORT usObjectTypeInPDU, 
											DEVIO_SRV_OBJECT	sObject,
											USHORT usPDUSize,
											BYTE abyPDU[],PUSHORT pusPDUSizeEncoded);

// génération de parasites..
extern DEVIO_KIT PSZ DevIOTypeDisorder2Text(USHORT usTypeDisorder);

extern DEVIO_KIT USHORT DevIOPDUDisorder(USHORT usPDUSize,BYTE abyPDU[],
										USHORT  usDisorderPDUMaxSize,
										PUSHORT pusDisorderPDUSize,BYTE abyDisorderPDU[]);

// UNSOLLICITED CNX/DSCNX
extern DEVIO_KIT USHORT DevIOReqUnsollicitedCall(PSZ pszServerName,
										  USHORT usRid, PSZ pszChannelInterface,
										  PSZ pszChannelAddress, PSZ pszEquipmentAddress, PSZ pszEquipmentCallAddress);
extern DEVIO_KIT USHORT DevIOReqUnsollicitedCall2(PSZ pszServerName,
										  USHORT usRid, PSZ pszChannelInterface,
										  PSZ pszChannelAddress, PSZ pszEquipmentAddress, PSZ pszEquipmentCallAddress,PSZ pszIEName);
extern DEVIO_KIT USHORT DevIOReqUnsollicitedCallback(PSZ pszServerName, PSZ pszChannelInterface,
										  PSZ pszChannelAddress, PSZ pszEquipmentAddress, PSZ pszEquipmentCallAddress,
										  BOOL bImmediate);

DEVIO_KIT USHORT DevIOReqUnsollicitedEvent(PSZ pszServerName, PSZ pszEquipmentAddress, PSZ pszEquipmentCallAddress, 
										   _PDEVIO_TIME psTime, USHORT usSeverity, USHORT usNbData, ... );

DEVIO_KIT USHORT DevIOIncomingConnectionError( PSZ pszServerName, _PDEVIO_ID psDevIOId, USHORT usStatus, PSZ pszEquipmentCallAddress );

DEVIO_KIT USHORT DevIOReqUnsollicitedIoCtrl( PSZ pszServerName, PSZ pszEquipmentAddress, _DEVIO_OBJECT_HANDLE hEquipmentHandle, USHORT usIoCtrl );

// gestion des modems TAPI et autre
DEVIO_KIT USHORT DevIORegistryModemTapiAllocList(PUSHORT pusNumberOfKeyIndex, 
												 PCHAR *pachKeyIndex);

DEVIO_KIT VOID   DevIORegistryModemTapiFreeList(CHAR achNumericalsIDModems[]);

DEVIO_KIT USHORT DevIORegistryModemTapiGetParameters(PSZ pszComAddress, PSZ pszKeyIndex, 
											PDEVIO_MODEM_TAPI_SETUP_REGISTRY psSetup);

DEVIO_KIT USHORT DevIORegistryModemTapiSetUserInit(PSZ pszKeyIndex, PSZ pszCmdHayes,
												   PSZ pszTerminator);

DEVIO_KIT USHORT DevIORegistryModemTapiSetDCB(PSZ pszKeyIndex, DCB sDCB);

DEVIO_KIT USHORT DevIORegistryModemTapiSetFriendlyName(PSZ pszKeyIndex, PSZ pszFriendlyName);

DEVIO_KIT VOID DevIOScreenMsgLog(BOOL bOn,PSZ pszNameFile,ULONG ulSize);
DEVIO_KIT VOID DevIOScreenMsgLogMask(ULONG ulMask);
DEVIO_KIT PSZ DevIOSetGetLogPathFromDataBase(PSZ pszDataBase);

DEVIO_KIT USHORT DevIOComPortChannelParametersToDCB(_PDEVIO_CHANNEL_PARAMETERS pChannelParameters, DCB * pDCB);

// discovery Functions
DEVIO_KIT USHORT DevIOStartDiscovery(DEVIO_DISCOVERY_OBJECT_HANDLE		    hHandleIn, // handle retourné par un appel précédent à DevIOStartDiscovery
																		 // ou adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
								
								  enum e_DEVIO_Objects usObjectType,	 // Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
								  _DEVIO_PSTRUCT						sDevIODBStruct,			// structure DB Devio renseignés pour les champs découverts..
								  USHORT								usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
								  PDEVIO_DISCOVERY_OTHERS_PARAMETERS	psOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
								  PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut,					// Handle de session d'auto découverte de l'entité
								  ULONG									ulInfoFlags            //informations complementaire: ALARME, HISTORIQUE, SEUIL MAX...
								  );									

DEVIO_KIT USHORT DevIOStopDiscovery(DEVIO_DISCOVERY_OBJECT_HANDLE hHandleOut,
									_DEVIO_STATE		usState,
									INT		iFreeCodification); // code d'erreur DEVIO associé à la découverte de la présente entité	); // handle retourné par un appel précédent à DevIOStartDiscovery

#ifdef __cplusplus
}
#endif

#endif /* _DEVIO_KIT_H_ */
