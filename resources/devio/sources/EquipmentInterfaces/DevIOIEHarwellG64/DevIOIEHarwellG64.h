//CONSTANTE	du protocole
#define ADR_G64_SUMMARY_REPORT		"SUMMARY_REPORT"
#define ADR_G64_REPORT_PARAMETER	"REPORT_PARAMETER"
#define ADR_G64_SET_PARAMETER		"SET_PARAMETER"
#define ADR_G64_PARAMETER_XX		"PARAMETER_"
#define ADR_G64_GET_INSTRUMENT_ID	"GET_INSTRUMENT_ID"
#define ADR_G64_RESET_INSTRUMENT	"RESET_INSTRUMENT"
#define ADR_G64_ENTER_CONFIG_MODE	"ENTER_CONFIG_MODE"
#define ADR_G64_EXIT_CONFIG_MODE	"EXIT_CONFIG_MODE"


#define MAX_NUMBER_EQUIPEMENT 50




// SET et GET des PARAMETRES
#define ADR_G64_P_LOW_ALARM						"P_LOW_ALARM"
#define ADR_G64_P_ALERT_ALARM					"P_ALERT_ALARM"
#define ADR_G64_P_HIGH_ALARM					"P_HIGH_ALARM"
#define ADR_G64_P_DETECTION_FACTOR				"P_DETECTION_FACTOR"
#define ADR_G64_P_HIGH_ALARM_DELAY				"P_HIGH_ALARM_DELAY"
#define ADR_G64_P_DETECOR_FAULT_DELAY			"P_DETECTOR_FAULT_DELAY"
#define ADR_G64_P_CHART_RECORDER_DECADES		"P_CHART_RECORDER_DECADES"
#define ADR_G64_P_SERIAL_NUMBER					"P_SERIAL_NUMBER"
#define ADR_G64_P_NODE_NAME						"P_NODE_NAME"
#define ADR_G64_P_MONITOR_MODE					"P_MONITOR_MODE"
#define ADR_G64_P_LOW_RESPONSE					"P_LOW_RESPONSE"
#define ADR_G64_P_ALERT_RESPONSE				"P_ALERT_RESPONSE"
#define ADR_G64_P_HIGH_RESPONSE					"P_HIGH_RESPONSE"
#define ADR_G64_P_MAINS_FAIL_RESPONSE			"P_MAINS_FAIL_RESPONSE"
#define ADR_G64_P_FAULT_RESPONSE				"P_FAULT_RESPONSE"
#define ADR_G64_P_CALIBRATION_FACTOR			"P_CALIBRATION_FACTOR"

// version B
#define ADR_G64_P_LOCAL_BAUD_RATE				"P_LOCAL_BAUD_RATE"
#define ADR_G64_P_NETWORK_BAUD_RATE				"P_NETWORK_BAUD_RATE"
#define ADR_G64_P_INSTRUMENT_TYPE				"P_INSTRUMENT_TYPE"
#define ADR_G64_P_MEASUREMENT_UNITS				"P_MEASUREMENT_UNITS"
#define ADR_G64_P_DEAD_TIME						"P_DEAD_TIME"
#define ADR_G64_P_OFFSET						"P_OFFSET"
#define ADR_G64_P_AVERAGING_TIME				"P_AVERAGING_TIME"
#define ADR_G64_P_EEPROM_VERSION				"P_EEPROM_VERSION"
#define ADR_G64_P_INITIALISE_EEPROM				"P_INITIALISE_EEPROM"
#define ADR_G64_P_MESSAGE_PREAMBLE				"P_MESSAGE_PREAMBLE"
#define ADR_G64_P_CHART_RECORDER_START_DECADE	"P_CHART_RECORDER_START_DECADE"
#define ADR_G64_P_BATTERY_ON_OFF				"P_BATTERY_ON_OFF"




#define MIN_CAR_TRAME 15	//longueur minimale d'une trame
#define MAX_CAR_TRAME 270	//longueur maximale d'une trame
#define MAX_CAR_PDU	  256	//longueur maximale de la zone de données
#define ST 0x01
#define END 0x19
#define PARAM_SOURCE "SOURCE "
#define ADD_SOURCE "SRC1"
#define ADD_DEFAULT			"????"
#define ADD_RESP_DEFAULT	"****"

#define OFFSET_SOURCE 1
#define OFFSET_DESTIN 5
#define OFFSET_MNO	9
#define OFFSET_COUNT 10
#define OFFSET_DATA 11

#define STR_INTER_SEND "INTER_SEND "

#define G64_RESOLUTION_TIMER	10		// résolution du timer de temps de réception trame



// liste d'evts automate
enum _Evt
	{							// événement de l'automate en lecture.
	// Eq Receiver
	EVT_CMD_READ,				// Lecture 
	EVT_CMD_WRITE,				// Ecriture 	
	EVT_RESPONSE,				// réponse à la commande
	EVT_TIMEOUT_RESPONSE,		// timeout de communication
	EVT_MAX_REPRISE,			// maximum de tentative
	MAX_EVTS					// maximum d'événements en lecture
	};

// liste d'etat automate
enum _Etats
	{							// états de l'automate en lecture
	ATT_NEUTRE,					// rien à faire.
	ATT_REPONSE_READ,			// attente de l'acquittement de la lecture
	ATT_REPONSE_WRITE,          // attente de l'acquittement de l'écriture
	MAX_ETATS
	};

// version B
// type de sondes
#define STR_PROBE_TYPE	"-TYPE "
#define PROBE_TYPE_A	'A'
#define PROBE_TYPE_B	'B'


typedef struct s_EltSrvRequest			// Element dans la pile
{

	PVOID  pvRequest;		// demande issue du serveur	
	USHORT usRid;
	USHORT usLength;
	USHORT usPriority;
	
} DEVIO_SRV_REQUEST_BIG,*P_DEVIO_SRV_REQUEST_BIG;


/*-- Structure CONTEXTE PAR EQUIPEMENTS ----------------*/
typedef struct _sCtxChannelG64{
	
	
	_DEVIO_OBJECT_HANDLE	hEquipmentHandle;  // handle de l'objet equipement
	UCHAR				aucChannelAddress[DEVIO_LEN_ADDRESS+1]; // Channel adress : COM1, COM2 or ...
	UCHAR				aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS+1];

	PDEVIO_SRV_IOCTRL_EQUIPMENT pUnsolDcnx;

	// utiliser pour toutes les demandes de lecture et d'ecriture
	PDEVIO_SRV_WRITE pReadWriteData; 
	USHORT usRid;
	USHORT usLength;
	USHORT usPriority;

	// sauvegarde de la requete de manière temporaire avant
	// de recopier dans le pointeur de la requete courante
	// ou de la pile
	PVOID	pTempRequest; //requete du serveur
	USHORT usTempRid;
	USHORT usTempLength;
	USHORT usTempPriority;

	USHORT	usIdxTimer;//pour le timeout de reception
	USHORT	usRetry;
	USHORT  usMaxRetry;
	ULONG	ulTimeOut;//info trame

	UCHAR  aucSource[4]; //source
	UCHAR  aucDestin[4]; //destination
	BYTE  byMNo;		 //message number
	// trame d'emission
	UCHAR  aucTrameSend[MAX_CAR_TRAME];
	USHORT usLenTrameSend;

	INT	iInterSend;

	// version B
	CHAR cSondeType;

	// trame de reception
	UCHAR  aucTrameReceive[MAX_CAR_TRAME];
	USHORT usLenTrameReceive;
	//bufferise les caractere reçu tant ke la trame n'est pas complete
	UCHAR  aucTrameTempReceive[MAX_CAR_TRAME];
	//
	USHORT usErrorReceive;

	USHORT  usErreurCom;

	BOOL   bLogon;

	HANDLE				hMutexAutomate;

	DEVIO_STATEMACHINE_HANDLE hStateMachine;			//handle de l'automate logiciel

	ULONG	ulPile;					// pile FIFO pour les requetes 


	
}DEVIO_CHANNEL_G64,*PDEVIO_CHANNEL_G64;

// struture d'informations globales
typedef struct _DevIoContext{
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;			// handle du canal dans la base.
	USHORT usCanalNumber;						// indexe du canal dans la base
	DEVIO_STATEMACHINE_HANDLE StateMachine;		// automate logiciel
	ULONG	ulTimeOutRep;			// Timeout Value
	USHORT	usMaxReprises;		    // Nombre de reprise
	USHORT  usRid;
	PDEVIO_SRV_WRITE pReadWriteData;	// demande issue du serveur, via la pile
	USHORT  usRequeteLength;
	USHORT	usCmpReprises;
	USHORT	usTypeVariable;
	HANDLE	hSemSynchro;
	USHORT	usBalluffTerminator;
	USHORT	usIdxTimer;
	


	USHORT	usByteToBeSend;			// nombre de caractères attendu ou à envoyé utile Qd on a que le BCC	
	USHORT	usErrorVar;
	USHORT	usErrorEquipement;
	USHORT	usInterfaceNumber;
	USHORT	usNumEquipmentInterface;
	UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
}DEVIO_CONTEXT,PDEVIO_CONTEXT;