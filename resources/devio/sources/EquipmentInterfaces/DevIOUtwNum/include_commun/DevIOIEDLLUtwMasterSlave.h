//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2003					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _H_DEVIODLLUTWMASTER_H_
#define _H_DEVIODLLUTWMASTER_H_
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIEDLLUTWMASTER.H		V1.0							 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**	Déclarations propres à la DLL de communication DEVIO UTW Maître.		 **/	
/** include interne au développement de la DLL								 **/
/**																		     **/
/**   LIBRAIRY:																 **/
/**																			 **/
/**   Définition des données et fonctions relatives au développement de la DLL
/**																			 **/
/**		WINDOWS :		DEVIOIEDLLUtwMaster (.lib)	(.DLL)					 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2004-				 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître							 **/
/******************************************************************************/
#define UTW_MIN_ADR_LIAISON	0				// 0 : adresse de difusion 
#define UTW_MAX_ADR_LIAISON	253				// 253 esclaves possible sur un réseau

//JR
#define UTW_MIN_EQUIPEMENT_LOGIQUE  0
#define UTW_MAX_EQUIPEMENT_LOGIQUE	253	// JR danger limitation voir architecture du réseau 

//ED : l'adresse étant sur un octet, jamais on ne verra un automate d'adresse liaison supérieur à
// 255 => on dimentionne les contextes sur 255 (cas ou l'adresse dépasse 255, lors d'un 
// polling sans cheksum, sur parasitage non détecté par erreur arité ou overrun ou framing...
#define UTW_MAX_ADR_LINK			255

#define UTW_OFFSET_CHANNEL_UTW		100 // channel = adresse liaison + 100
#define UTW_DEFAULT_TIME_OUT		2000

#define UTW_MIN_ADR_LIAISON_POLLING	1	// 0 : adresse de difusion => 1
#define UTW_MAX_ADR_LIAISON_POLLING	253	// 253 esclaves possible sur un réseau
#define UTW_ADR_LIAISON_DIFFUSION	0

#define  UTW_ADRESSAGE_SIMPLIFIE        0x00
#define  UTW_ADRESSAGE_STANDARD		    0x20

#define UTW_ID_DNS						0 // ID association questions/réponses DNS = pas de réponse

// Niveau liaison (LIAISON)
#define UTW_LPDU_OFFSET_EOT			0 // (premier caractère d'un échange valide : EOT ou DLE
#define UTW_LPDU_OFFSET_DLE			0 // ou ACK ou NACK
#define UTW_LPDU_OFFSET_ACK			0

#define UTW_LPDU_OFFSET_STX			1 // second caractère : STX ou ENQ	
#define UTW_LPDU_OFFSET_ENQ			1

#define UTW_LPDU_OFFSET_ADR_LIAISON	2 // en séleting et polling
#define UTW_LPDU_OFFSET_LEN_DATA	3
// niveau réseau (NET)
#define UTW_NPDU_OFFSET_TYPE  	    4	// type d'adressage STANDARD ou SIMPLIFIE
#define UTW_NPDU_OFFSET_NET		    5
#define UTW_NPDU_OFFSET_STAT	    6
#define UTW_NPDU_OFFSET_GATE	    7
#define UTW_NPDU_OFFSET_MOD	        8
#define UTW_NPDU_OFFSET_VOIE        9
#define UTW_NPDU_OFFSET_REQ	       10
#define UTW_NPDU_OFFSET_REP	       10
#define UTW_NPDU_OFFSET_CAT	       11
#define UTW_NPDU_OFFSET_DATA	   12

#define	UTW_LEN_LPDU_POLLING		3	// longeur d'une trame polling <DLE><ENQ><ADR_Liaison>

#define DLE  0x10
#define STX  0x02
#define EOT  0x04
#define ACK  0x06
#define NACK 0x15
#define ENQ	  0x05

#define UTW_MAX_CHANNEL		64				// une IE peut géréer jusqu'à 64 voies en parallèle

#define _SEM_UTWS	"SUTWS"		// pour création des sémaphore de synchro interne
#define _SEM_UTWM	"SUTWM"		// pour création des sémaphore de synchro interne

#define LEN_NAME_SEM	10				// NAME_SEM_UTW + 2 caractères	
#define WAIT_MUTEX_INFINI		(-1L)

#define UTW_RESOLUTION_TIMER	10		// résolution du timer de temps de réception trame

#define LEN_BUFFER_LPDU					512		

// définition des événements pour le maître
enum UTW_EVENT_MASTER{
	EVTM_POLLING,		// demande de polling
	EVTM_SELECTING,		// demande de sélecting
	EVTM_ACK,			// caractères acquittement positif
	EVTM_NACK,			// caractères acquittement négatif
	EVTM_EOT,			// "Rien à dire"
	EVTM_LPDU_OK,		// PDU de niveau Liaison reçu (de DLE à BCC, DLE de bourrage supprimé)
	EVTM_LPDU_ERROR,		// PDU de niveau Liaison reçu, mais en erreur (BCC ,PARITY..)
	EVTM_SILENCE,		// pas de réponse durant le temps de "timeout
	EVTM_INDEFINI,		// caractères non attendu
	EVTM_MAX_RETRY,		// toutes les tentatives faites	
	EVTM_WAIT,			// demande d'attente avant poursuite des dialogues (pour retournenment)
	EVTM_DISCONNECT,	// rupture du canal RS232 ou Ligne Modem : déconnexion physique
	MAX_EVTM
};



// définition des états de l'automate pour l'esclave
enum UTW_STATE_SLAVE{
	ETATS_NEUTRE,			// rien en cours, en attente de POLLING du maître
	ETATS_WAIT_ACK,			// en attente de l'acquiitement du Maître
	MAX_ETATS
};

// définition des événements pour l'esclave
enum UTW_EVENT_SLAVE{
	EVTS_POLLING,		// demande de polling
	EVTS_ACK,			// caractères acquittement positif
	EVTS_LPDU_OK,		// PDU de niveau Liaison reçu (de DLE à BCC, DLE de bourrage supprimé)
	EVTS_SILENCE,		// pas de réponse ACK ou NACK durant le temps de "timeout
	EVTS_INDEFINI,		// caractères non attendu
	EVTS_MAX_RETRY,		// toutes les tentatives faites	au grès des polling pour des données en attente
	EVTS_DISCONNECT,	// rupture du canal RS232 ou Ligne Modem : déconnexion physique
	EVTS_MASTER_FAILURE,
	MAX_EVTS
};

// définition des états de reception d'un LPDU
typedef enum {
	LPDU_STATE_DESYNCHRO,
	LPDU_STATE_NOT_DLE,
	LPDU_STATE_DLE,
	LPDU_STATE_ENQ,
	LPDU_STATE_STX,
	LPDU_STATE_DLE_OR_ADR_SELECTING,
	LPDU_STATE_ENQ_OR_LENGTH,
	LPDU_STATE_STX_OR_LENGTH,
	LPDU_STATE_DESYNCHRO_OR_LENGTH,
	LPDU_STATE_ADR_SELECTING,
	LPDU_STATE_DLE_OR_LENGTH,
	LPDU_STATE_NPDU,
	LPDU_STATE_DLE_OR_NPDU,
	LPDU_STATE_BCC,
	LPDU_STATE_MAX
}UTW_LPDU_STATE_SLAVE;


// indexé par ADR de liaison
//ED le 17/8/2005	: pour gérer les équipements au niveau RESEAU et + (routage, communication inter esclaves.)
typedef struct _UTWEquipmentConnection{		// mémorisation du context pour un esclave donné
	BOOL	bCnx;// connecté ou non => polling ou non..
	USHORT	usNbCnx; //compteur pour le nombre deconnexiion
	USHORT	usWaitCycle;				//  Si 0, un dialogue est possible, sinon décomptage pour
	USHORT	usStartIndice;				// ne pas pénaliser le réseau. cf ActmaxRetry()
	BOOL	bErroPolling;				// en erreur de poolling
}UTW_CONTEXT_EQ_CNX, *PUTW_CONTEXT_EQ_CNX;


// Indexé par recherche sur ADR LIAISON, ADR RESEAU, VOIE, MODULE....
typedef struct _UTWEquipmentContext{	// mémorisation du context "protocol" par equipement esclave
//ED le 17/8/2005	
	//BOOL	bCnx;						// connecté ou non => polling ou non..
	UCHAR   aucName[DEVIO_LEN_OBJECT_NAME+1] ; // mnémonique dans la configuration DevIO Studio
	_DEVIO_OBJECT_HANDLE	hObjectHandle;		// handle de l'équipement
	UCHAR	aucEquipmentAddress[DEVIO_LEN_ADDRESS+1]; // adresse complète au sens de la configuration
//JR 
	USHORT usAdrLiasonUTW;				// adresse physique
	USHORT usModuleUTW;						
	USHORT usChannelUTW;
//

	ULONG	ulWaitTimeAfterEchange;		//
	ULONG	ulTimeout;					// TimeOut réponse	
	USHORT	usMaxRetry;					// nombre de reprises tolérées
	USHORT	usNumberOfCycle;			// nombre de cycles de polling (un cycle = tout les équipements)
										// avant dialogue (normal = 1, et 10 si station en défaut)
	
	USHORT	usMaxSelecting;				// nombre de selectiing en cours sur l'équipement toléré avant réponse
	BOOL	bErroPolling;				// en erreur de polling max reprise
	USHORT  usLastStatus;
	PDEVIOIEDLLSENDRECEIVE	psQueueSelecting; // file des selecting en attente
}UTW_CONTEXT_EQ, *PUTW_CONTEXT_EQ;

// context de données de tous les équipements confondus, tout canal confondu.
typedef struct _UTWContextChannel{
	// identification du canal
	UCHAR				aucChannelInterface[DEVIO_NAME_LAYER+1];// nom de la couche inférieure : exe RS232,TAPI
    UCHAR				aucChannelAddress[DEVIO_LEN_ADDRESS+1]; // Channel adress : COM1, COM2 or ...

	// pour la gestion des communications sur ce canal
	HANDLE				hThread;		// Handle du thread de gestion de la liaison sur ce canal
	HANDLE				hThreadHandleReceive;	// Thread de réception issues du canal
	HANDLE				hSemSynchro;	// synchronisation fin pollig / selecting
	HANDLE				hSemSynchroSendReceive;	// synchro entre les trhead récept, timer et send
	// données propres  à tous les équipements connectés sur le canal
	USHORT				usNumberOfEquipments;					// nombre d'équipements connectés sur ce canal
//JR
	USHORT				usIndiceEq;
	USHORT				usIndiceEqLogic;						// nombre d'equipement logique
	UTW_CONTEXT_EQ		asEquipmentContext[UTW_MAX_EQUIPEMENT_LOGIQUE]; 
	UTW_CONTEXT_EQ_CNX  asEquipmentContextCnx[UTW_MAX_ADR_LINK+1]; // 1 à 255 pour les valeurs d'adresses pouvant être extraites sur un octet : en théorie 253 esclaves possibles sur le canal (0 non utilisé)
//
	// donées propres au context de l'équipement en cours d'échange (polling ou sélecting)
	BYTE				byUTWCurrentAdrLiaison;	  // adresse de l'esclave en cours de communication
	USHORT				usRetryCounter;			  // comptage des reprises en cours
	USHORT				usLastError;			  // dernière erreur de com

	USHORT				usIdxTimer;				  // timer associé aux time out des automates
	USHORT				usIdxTimerFluxRecept;	  // timer associé au contrôle de flux de réception				
	USHORT				usIdxTimerPollingMaster;  // timer associé au contrôle de flux des polling
	DEVIO_STATEMACHINE_HANDLE hStateMachine;	  // automate de communicatioon associé au dialogue sur le canal
	UTW_LPDU_STATE_SLAVE lpduState;				  // automate de reception des LPDU
	BYTE				byBcc;					  // BCC calculé par l'automate de reception des LPDU

	// données propres au contexte d'échange courant
	USHORT				usLenLPDUSend;				  // trame en cours d'échanges (niveau LIAISON - RESEAU)	
	BYTE				abyLPDUSend[LEN_BUFFER_LPDU+1];//  
	USHORT				usLenLPDUReceive;             // trame en cours de réception (niveau LIAISON -RESEAU)
	BYTE				abyLPDUReceive[LEN_BUFFER_LPDU+1];
	double				dMaxSendTime;			  // heure d'emission max de la trame de réponse au polling

	// données sur le sélecting en cours : NULL si pas de sélecting : adresse dans la Queue des
	// sélecting en pile pour un equipement (cf UTW_CONTEXT_EQ)											
	PDEVIOIEDLLSENDRECEIVE		psCurrentSelecting ;
	
}UTW_CONTEXT_CHANNEL, *PUTW_CONTEXT_CHANNEL;

extern CALLBACKDEVIOIERECEIVE pUTWApplicationReceive; // callback de réception de la couche supérieure

extern UCHAR aucServerName[DEVIO_LEN_OBJECT_NAME+1];	// nom du serveur DevIO
extern UCHAR aucInternalName[DEVIO_LEN_OBJECT_NAME+1];	// nom de l'interface d'échange (au sens de la configuration DevIO Studio)

extern USHORT usUTWNumberOfCycleOnComError; // pour réguler les cycles de scrutation
											// des équipements en défaut.				

extern ULONG ulMaxTimeInFifo; // temps de présence maximal d'un sélecting dans la fifo après émission
							  // correcte vers l'équipement

extern ULONG ulTimeMasterPolling;	// périodicité de réception d'un polling sur un canal

extern ULONG ulMaxTimeMasterWait;	// temps d'attente du maitre avant qu'il ne reprenne la parole (en ms)


// noms de fonctions Communs aux maître et esclaves
extern INT ActPolling(PVOID pvApplicationCtx); // émission de la trame de "polling"
extern INT ActSelecting(PVOID pvApplicationCtx); // émission de la trame de "selecting"
extern INT ActAckSelecting(PVOID pvApplicationCtx); // émission de la trame de "selecting"
extern INT ActNackSelecting(PVOID pvApplicationCtx); // émission de la trame de "selecting"
extern INT ActInattendu(PVOID pvApplicationCtx); // événement inattendu (et normalement impossible !)
extern INT ActIndefini(PVOID pvApplicationCtx); // caractère d'acquittement non attendu (ne correspond à rien de la séquence UTW normale)
extern INT ActSilence(PVOID pvApplicationCtx); // pas de réponse (aucun caractère reçu)
extern INT ActMaxRetryPolling(PVOID pvApplicationCtx);	// toutes les tentatives de polling ont été faites
extern INT ActMaxRetrySelecting(PVOID pvApplicationCtx);	// toutes les tentatives de sélecting ont été faites
extern INT ActDeconnecte(PVOID pvApplicationCtx);	// reprise de la dernière séquence

extern INT ActRetry(PVOID pvApplicationCtx); // pas de réponse (aucun caractère reçu)

// pour le maître
extern INT ActRienADire(PVOID pvApplicationCtx); //l'esclave n'a rien à dire au polling (fin normale de polling)
extern INT ActPDUAuPollingOk(PVOID pvApplicationCtx); //l'esclave a émis un PDU valide
extern INT ActPDUAuPollingNok(PVOID pvApplicationCtx); //l'esclave a émis un PDU non valide
extern INT ActWait(PVOID pvApplicationCtx);	// reprise de la dernière séquence

// pour l'esclave
extern INT ActSendData(PVOID pvApplicationCtx); // émission d'un PDU en file
extern INT ActAcqSelecting(PVOID pvApplicationCtx);  // acquittement ACQ d'un sélecting du maître
extern INT ActNacqSelecting(PVOID pvApplicationCtx);  // acquittement NACK d'un sélecting du maître
extern INT ActMaxRetrySend(PVOID pvApplicationCtx);	// toutes les tentatives d'émission ont été faites
extern INT ActPDUPollingSend(PVOID pvApplicationCtx); // émission d'un PDU en file réussi
extern INT ActMasterFailure(PVOID pvApplicationCtx);	// perte du maître

extern UINT UTWDLEAndBCC(UCHAR  acPdu[], UCHAR  acPduDleBcc[]);
extern VOID UTWNotifyEquipmentStatus(PSZ pszNameEquipment,
									_DEVIO_OBJECT_HANDLE hObjectHandle,
									USHORT usStatus);
extern USHORT UTWExtractAdrLiaison(PSZ EquipmentAddress);
//JR
extern USHORT UTWGetIndexEq(USHORT usCanal,USHORT usAdrLiasonUTW,USHORT usModuleUTW,USHORT usChannelUTW);
extern USHORT UTWExtractIndexEq(USHORT usCanal,USHORT usAdrLiasonUTW,USHORT usModuleUTW,USHORT usChannelUTW);
extern VOID UTWExtractAdrUTW(PSZ EquipmentAddress,PUSHORT pusAdrLiasonUTW,PUSHORT pusModuleUTW, PUSHORT pusChannelUTW);
extern USHORT UTWRetrieveIndexEq(PUTW_CONTEXT_CHANNEL psContextChannel,USHORT usAdrLiasonUTW,USHORT usModuleUTW,USHORT usChannelUTW);
extern USHORT UTWFoundOneIndexEqWithAdrLiason(PUTW_CONTEXT_CHANNEL psContextChannel,USHORT usAdrLiasonUTW,USHORT usStartIndice);
extern USHORT UTWFoundOneRequetWithAdrLiason(PUTW_CONTEXT_CHANNEL psContextChannel,USHORT usAdrLiasonUTW,USHORT usStartIndice);

extern PDEVIOIEDLLSENDRECEIVE UTWApplicationReponseRequest(PUTW_CONTEXT_CHANNEL psContextChannel,
														   _DEVIO_STATUS sStatus, BOOL bReceived);

// amorce un polling ou un selecting
extern VOID	UTWCycleCom(USHORT usAdrLiaisonUTW,USHORT usIndiceEq,
				PUTW_CONTEXT_CHANNEL psContextChannel, INT iPollingOrSelecting);

extern VOID UTWFillAddrAndGATE(UCHAR *pucFrame, UCHAR* pucAddrStation, UCHAR ucGate);

extern VOID UTWNotifyEquipmentStatus(PSZ pszNameEquipment, _DEVIO_OBJECT_HANDLE hObjectHandle,
											USHORT usStatus);

extern VOID UTWHandlerTimer(USHORT usIdxTimer,PVOID   pvCtxtTimer) ;
extern VOID UTWHandlerTimerFluxRecept(USHORT usIdxTimer,PVOID   pvCtxtTimer) ;
extern VOID UTWHandlerTimerPollingMaster(USHORT usIdxTimer,PVOID   pvCtxtTimer) ;

extern PUTW_CONTEXT_CHANNEL UTWGetContextChannel(PSZ pszChannelInterfaceName,PSZ pszChannelAddress);

extern USHORT UTWAddApplicationRequest(PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting, PDEVIOIEDLLSENDRECEIVE psRequestSelecting);
extern USHORT UTWFreeApplicationRequest(PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting, PDEVIOIEDLLSENDRECEIVE psRequestSelecting);
extern PDEVIOIEDLLSENDRECEIVE UTWSelectingPermission(PDEVIOIEDLLSENDRECEIVE psQueueSelecting,USHORT usMaxSelecting);
extern USHORT	UTWFreeFifo(PDEVIOIEDLLSENDRECEIVE *ppsQueueSelecting,
								   BOOL bForce);
extern VOID UTWApplicationFreeAllNok(PUTW_CONTEXT_CHANNEL psContextChannel,
													_DEVIO_STATUS sStatus);

extern INT UTWExtractParameterInt(PSZ pszAllParameters,PSZ pszParameterLookfor,INT iDefaut);

extern DWORD WINAPI UTWHandlerEventChannel(LPVOID unused);
extern VOID UTWSlaveStateMachineSetup(PUTW_CONTEXT_CHANNEL psContextChannel);

extern VOID 	UTWSetStateMachine(PUTW_CONTEXT_CHANNEL psContextChannel);


#endif /* _H_DEVIODLLUTWMASTER_H_ */