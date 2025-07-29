//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _H_DEVIODLLMODBUS_H_
#define _H_DEVIODLLMODBUS_H_
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEDLLMODBUS.H		V1.0								 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**	Déclarations propres à la DLL de communication DEVIO MODBUS RTU Maître.	 **/	
/**	ou esclave ou client / server TCP/IP									 **/
/**																			 **/	
/** include interne au développement de la DLL								 **/
/**																		     **/
/**   LIBRAIRY:																 **/
/**																			 **/
/**   Définition des données et fonctions relatives au développement des DLL **/
/**		MODBUS																 **/
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLModbusRTUmaster (.lib)(.DLL)				 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2006				 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2006	Création en vue de la laison SOFBUS PL						 **/
/******************************************************************************/

// Niveau liaison (LIAISON RTU Serie)
#define MODBUS_RTU_LPDU_OFFSET_ADR_LIAISON		0 // en sélecting et polling
#define MODBUS_RTU_LPDU_OFFSET_FUNCTION_LIAISON	1 // en sélecting et polling
#define MODBUS_RTU_LPDU_OFFSET_DATA_LIAISON		2 // en sélecting et polling

#define MODBUS_FUNCTION_ERROR					0x80	// dans le cas d'une erreur de traitement,
										// l'esclave retourne la fonction |	MODBUS_FUNCTION_ERROR		


#define _SEM_MODBUS_MASTER			"SMDBM"		// pour création des sémaphore de synchro interne
#define _SEM_MODBUS_SLAVE			"SMDBS"		// pour création des sémaphore de synchro interne
#define _SEM_MODBUS_TCPIP_CLIENT	"SMDBC"		// pour création des sémaphore de synchro interne
#define _SEM_MODBUS_TCPIP_SERVER	"SMDBV"		// pour création des sémaphore de synchro interne

#define LEN_NAME_SEM	10				// NAME_SEM_Modbus + 2 caractères	
#define WAIT_MUTEX_INFINI		(-1L)

#define MODBUS_RESOLUTION_TIMER	10		// résolution du timer de temps de réception trame

#define NAPBUS_SWITCH_FROM_VIDEOTEXT	"\x1B\x39\xC6"	// trame de fin de videotext

// définition des événements pour le maître RTU
enum MODBUS_RTU_MASTER_EVENT{
	EVTRTUM_CONNECTION,
	EVTRTUM_DISCONNECTION,
	EVTRTUM_INCOMING_CONNECTION,
	EVTRTUM_REQUEST,
	EVTRTUM_LPDU_OK,
	EVTRTUM_LPDU_ERROR,
	EVTRTUM_TIMEOUT_RESPONSE,
	EVTRTUM_TIMEOUT_FLUX,
	EVTRTUM_MAX_RETRY,
	EVTRTUM_ERROR,
	EVTRTUM_END_WAIT,
	EVTRTUM_WAIT_VIDEOTEXT,
	EVTRTUM_WAIT_SWITCH_SLAVE_TO_MASTER,
	MAX_EVT_RTU_MASTER
};

// définition des états pour le maître RTU
enum MODBUS_RTU_MASTER_STATE{
	ETAT_NEUTRE,
	ETAT_WAIT_RESPONSE,
	ETAT_WAIT,
	WAIT_SLAVE_TO_MASTER,
	MAX_STATE_RTU_MASTER
};

extern DEVIO_STATEMACHINE_TRANSITIONS sModbusRTUMasterTransitions[MAX_STATE_RTU_MASTER*MAX_EVT_RTU_MASTER];

#define MODBUS_NUMBER_EQ_ALLOC 10	// on alloue par paquet de 10

// Indexé par recherche sur ADR LIAISON, ADR RESEAU, VOIE, MODULE....
typedef struct _ModbusEquipmentContext{	// mémorisation du context "protocol" par equipement esclave
	BOOL	bCnx;							// connecté ou non => polling ou non..
	UCHAR   aucName[DEVIO_LEN_OBJECT_LONG_NAME+1] ; // mnémonique dans la configuration DevIO Studio
	_DEVIO_OBJECT_HANDLE	hObjectHandle;	// handle de l'équipement
	UCHAR	aucCallAddress[DEVIO_LEN_CALL_ADDRESS+1];
	UCHAR	aucAddress[DEVIO_LEN_ADDRESS+1];// adresse complète au sens de la configuration
	USHORT	usAdrLiaisonModbus;				// adresse MODBUS
	ULONG	ulTimeout;					// TimeOut réponse	
	USHORT	usMaxRetry;					// nombre de reprises tolérées
	USHORT	usNumberOfCycle;			// nombre de cycles de polling (un cycle = tout les équipements)
										// avant dialogue (normal = 1, et 10 si station en défaut)
	USHORT	usWaitCycle;
	USHORT  usLastStatus;
}MODBUS_CONTEXT_EQ, *PMODBUS_CONTEXT_EQ;

// context de données de tous les équipements confondus, tout canal confondu.
typedef struct _ModbusContextChannel{
	// identification du canal
	UCHAR				aucChannelInterface[DEVIO_NAME_LAYER+1];// nom de la couche inférieure : exe RS232,TAPI
    UCHAR				aucChannelAddress[DEVIO_LEN_ADDRESS+1]; // Channel adress : COM1, COM2 or ...
    UCHAR				aucEquipmentCallAddress[DEVIO_LEN_ADDRESS+1]; // Call address

	// pour la gestion des communications sur ce canal
	DEVIO_MUTEX			hSemSynchroFifo;	// synchro entre les trhead récept, timer et send
	BOOL				bCnx;				// connecté ou non => polling ou non..
	
	// données propres  à tous les équipements connectés sur le canal
	USHORT				usNumberOfEquipments;			// nombre d'équipements connectés sur ce canal (asEquipmentContext)
	USHORT				usNumberOfEquipmentsAlloc;		// nombre d'équipements alloués (asEquipmentContext)
	USHORT				usIndiceCourantEq;
	PMODBUS_CONTEXT_EQ	psEquipmentContext; 
	
	// données propres au context de l'équipement en cours d'échange (polling ou sélecting)
	USHORT				usRetryCounter;			  // comptage des reprises en cours
	USHORT				usLastError;			  // dernière erreur de com

	USHORT				usIdxTimer;				  // timer associé aux time out des automates
	USHORT				usIdxTimerFluxRecept;	  // timer associé au contrôle de flux de réception				
	USHORT				usIdxTimerWait;			  // timer associé a la régulation de flux inter cycle				
	DEVIO_STATEMACHINE_HANDLE hStateMachine;  // automate de communicatioon associé au dialogue sur le canal

	// données propres au contexte d'échange courant
	BOOL				bModbusProcessUnsollicitedData;	// certains protocole (ex : NAPBUS) ne sont pas de vrai MODBUS
														// RTU maître / esclave... ils traitent des données reçus sans demande initiale...		
	BOOL				bSwitchFromVideotext;			// Certain protcole (NAPBUS) peuvent recevoir du videotext
														// lors de la phase de connexion. Ce flag indique que la
														// prochaine trame à envoyer doit être précédée par
														// une trame de fin de videotext.
	ULONG				ulTimeFluxRecept;			  // temps intercaractère retenu pour détection fin trame
	BYTE				byModbusCurrentLinkAddress;
	USHORT				usLenLPDUSend;				  // trame en cours d'échanges (niveau LIAISON - RESEAU)	
	BYTE				abyLPDUSend[MODBUS_MAX_BYTES_EXTENDED_PDU+1];//  
	USHORT				usLenLPDUReceive;             // trame en cours de réception (niveau LIAISON -RESEAU)
	USHORT				usLenLPDUExpected;			  // SNAPSHOT de la longueur de la trame en cours de réception quand celle ci fait la longueur attendu.   
	BYTE				abyLPDUReceive[MODBUS_MAX_BYTES_EXTENDED_PDU+1];

	// données sur le sélecting en cours : NULL si pas de sélecting : adresse dans la Queue des
	// sélecting en pile pour un equipement (cf Modbus_CONTEXT_EQ)											
	USHORT				    usNumberOfRequestInFifo;
	PDEVIOIEDLLSENDRECEIVE	psCurrentRequest ;
	PDEVIOIEDLLSENDRECEIVE	psQueueSelecting; // file FIFO des selecting en attente
	ULONG				ulControlFlag;
}MODBUS_CONTEXT_CHANNEL, *PMODBUS_CONTEXT_CHANNEL;

extern MODBUS_CONTEXT_CHANNEL	sChannelContext[MODBUS_RTU_MAX_CHANNEL];
extern DEVIO_MUTEX				hChannelContextMutex;

// événement à traiter par les automates des canaux.
typedef VOID (*CALLBACK_MODBUS_CHANNEL_EVENT) (PVOID pEvent);

typedef struct _ModbusChannelEvent{
	struct _ModbusChannelEvent		*pNext;		// Liste chainée
	CALLBACK_MODBUS_CHANNEL_EVENT	process;
}MODBUS_CHANNEL_EVENT, *PMODBUS_CHANNEL_EVENT;

typedef struct _ModbusChannelEventReceiveData{
	MODBUS_CHANNEL_EVENT	header;
	UCHAR					pszSource[DEVIO_NAME_LAYER+1];
	BYTE					pData[1];
}MODBUS_CHANNEL_EVENT_RECEIVE_DATA, *PMODBUS_CHANNEL_EVENT_RECEIVE_DATA;

typedef struct _ModbusChannelEventStateMachine{
	MODBUS_CHANNEL_EVENT			header;
	PMODBUS_CONTEXT_CHANNEL			psContextChannel;
	enum MODBUS_RTU_MASTER_EVENT	eStateMachineEvent;
}MODBUS_CHANNEL_EVENT_STATE_MACHINE, *PMODBUS_CHANNEL_EVENT_STATE_MACHINE;

typedef struct _ModbusChannelEventFluxRecept{
	MODBUS_CHANNEL_EVENT			header;
	PMODBUS_CONTEXT_CHANNEL			psContextChannel;
}MODBUS_CHANNEL_EVENT_FLUX_RECEPT, *PMODBUS_CHANNEL_EVENT_FLUX_RECEPT;

typedef struct _ModbusChannelEventFifo{
	DEVIO_MUTEX				hMutex;
	DEVIO_SEMAPHORE			hSemaphore;
	PMODBUS_CHANNEL_EVENT	pFirst;
}MODBUS_CHANNEL_EVENT_FIFO;

extern MODBUS_CHANNEL_EVENT_FIFO sChannelEventFifo;

extern CALLBACKDEVIOIERECEIVE pModbusApplicationReceive; // callback de réception de la couche supérieure

extern UCHAR aucServerName[DEVIO_LEN_OBJECT_LONG_NAME+1];	// nom du serveur DevIO
extern UCHAR aucInternalName[DEVIO_LEN_OBJECT_LONG_NAME+1];	// nom de l'interface d'échange (au sens de la configuration DevIO Studio)

extern USHORT usModbusNumberOfCycleOnComError; // pour réguler les cycles de scrutation
											// des équipements en défaut.				

extern BOOL bModbusProcessUnsollicitedData;	// certains protocole (ex : NAPBUS) ne sont pas de vrai MODBUS
			// RTU maître / esclave... ils traitent des données reçus sans demande initiale...		

extern ULONG ulWaitTimeAfterEchange;
extern ULONG ulWaitTimeBetweenSlaveAndMaster;

extern DEVIO_SRV_INIT_INTERFACE_EQ sIEInitialisation;

// noms de fonctions Communs aux maître et esclaves
extern INT ActInattendu(PVOID pvApplicationCtx); 
extern INT ActConnection(PVOID pvApplicationCtx); 
extern INT ActDisconnection(PVOID pvApplicationCtx);	
extern INT ActSend(PVOID pvApplicationCtx);	
extern INT ActNoAnswer(PVOID pvApplicationCtx); 
extern INT ActPDUErr(PVOID pvApplicationCtx); 
extern INT ActPDUOk(PVOID pvApplicationCtx); 
extern INT ActUnsolicitedOk(PVOID pvApplicationCtx); 
extern INT ActUnsolicitedErr(PVOID pvApplicationCtx); 
extern INT ActNoAction(PVOID pvApplicationCtx); 
extern INT ActMaxRetry(PVOID pvApplicationCtx); 
extern INT ActSendError(PVOID pvApplicationCtx); 
extern INT ActNextRequest(PVOID pvApplicationCtx); 
extern INT ActIncomingConnection(PVOID pvApplicationCtx); 
extern INT ActWaitSwitchSlaveToMaster(PVOID pvApplicationCtx); 

USHORT ModbusStartPLStateMachine(PMODBUS_CONTEXT_CHANNEL psContextChannel);

// pour l'esclave
extern VOID ModbusNotifyEquipmentStatus(PSZ pszNameEquipment,_DEVIO_OBJECT_HANDLE hObjectHandle,
										USHORT usStatus);

extern USHORT ModbusExtractAdrLiaison(PSZ EquipmentAddress,PUSHORT pusAdrLiasonModbus);

extern USHORT ModbusRTUGetIndexChannelByAddress(PSZ pszChannelInterface, PSZ pszChannelAddress, PSZ pszCallAddress, PUSHORT pusIndexChannel);
extern USHORT ModbusRTUGetIndexEqByAddress(USHORT usCanal,PSZ pszEquipmentCallAddress,PSZ pszEquipmentAddress, PUSHORT pusIndexEq);

extern VOID ModbusHandlerTimer(USHORT usIdxTimer,PVOID   pvCtxtTimer) ;
extern VOID ModbusHandlerTimerFluxRecept(USHORT usIdxTimer,PVOID   pvCtxtTimer) ;
extern VOID ModbusHandlerTimerWait(USHORT usIdxTimer,PVOID   pvCtxtTimer) ;


extern USHORT ModbusAddRequestInQueue(PMODBUS_CONTEXT_CHANNEL psContextChannel,PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting, PDEVIOIEDLLSENDRECEIVE psRequestSelecting);
extern USHORT ModbusRemoveRequestInQueue(PMODBUS_CONTEXT_CHANNEL psContextChannel,PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting, PDEVIOIEDLLSENDRECEIVE psRequestSelecting);
extern PDEVIOIEDLLSENDRECEIVE ModbusGetRequestInQueue(PMODBUS_CONTEXT_CHANNEL psContextChannel,
											   PUSHORT pusIndiceEquipment);

extern VOID						ModbusPushChannelEvent(PMODBUS_CHANNEL_EVENT pChannelEvent);
extern PMODBUS_CHANNEL_EVENT	ModbusPullChannelEvent();
extern VOID						ModbusPushChannelEventStateMachine(
									PMODBUS_CONTEXT_CHANNEL psContextChannel,
									enum MODBUS_RTU_MASTER_EVENT eStateMachineEvent);

extern USHORT	ModbusFreeFifo(PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting,	  BOOL bForce);

extern USHORT	ModbusFreeFifo(PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting,
								   BOOL bForce);
extern VOID		ModbusApplicationFreeAllNok(PMODBUS_CONTEXT_CHANNEL psContextChannel,
										_DEVIO_STATUS sStatus);

extern USHORT ModbusRTUApplicationAcknowledge(PDEVIOIEDLLSENDRECEIVE psRequestSend);

extern INT ModbusExtractParameterInt(PSZ pszAllParameters,PSZ pszParameterLookfor,INT iDefaut);

extern DWORD WINAPI ModbusHandlerEventStateMachine(LPVOID unused);
extern VOID ModbusProcessChannelEventReceiveData(PMODBUS_CHANNEL_EVENT_RECEIVE_DATA pEvent);
extern VOID ModbusProcessChannelEventStateMachine(PMODBUS_CHANNEL_EVENT_STATE_MACHINE pEvent);
extern VOID ModbusProcessChannelEventFluxRecept(PMODBUS_CHANNEL_EVENT_FLUX_RECEPT pEvent);
extern VOID ModbusProcessChannelEventEndReceptLg(PMODBUS_CHANNEL_EVENT_FLUX_RECEPT pEvent);

extern DWORD WINAPI ModbusHandlerEventChannel(LPVOID unused);

extern VOID ModbusSetStateMachine(PMODBUS_CONTEXT_CHANNEL psContextChannel);

extern USHORT ModbusCRC16(BYTE pbyPDU[], USHORT usLenPDU);

extern USHORT ModbusPDUDump(PBYTE abyPdu, USHORT usLenPDU);

#endif /* _H_DEVIODLLModbusMASTER_H_ */