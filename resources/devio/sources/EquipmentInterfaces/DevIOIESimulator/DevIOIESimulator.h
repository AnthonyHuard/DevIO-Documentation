//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2004					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIESimulator.h						V1.O				 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange de simulation, venant en remplacement de n'importe
/**   quelle interface d'échange donnée. Utilisabledans tout type de 
/**   configuration réelle établie. Nécessite de lancer l'application réelle
/**   avec sa base DEVIO réelle, et  sur la même machine ou une autre machine
/**   DeviO avec la même base lancée avec l'OPTION SIMUL...
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIESimulator.exe
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe ou DevIOICTcpIP.exe	 
/**																			 **/
/**		WINDOWS :		DEVIOIEUNI_TE.EXE
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2004		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création 						 **/
/******************************************************************************/

#define DEVIO_SIMULATOR_AUTOEVOL "-AUTOVALUE"


// pour mini protocole de simulation... ASCII
#define DLE  0x10
#define STX  0x02
#define EOT  0x04
#define ACK  0x06
#define NACK 0x15
#define ENQ	  0x05

#define DEVIO_SIMULATOR_MAX_CHANNEL	16

#define SIMULATOR_RESOLUTION_TIMER	100
#define SEM_SIMULATOR				"DVSM"

#define LEN_BUFFER_LPDU				65535

#define WAIT_MUTEX_INFINI			(-1L)

#define DEVIOSIMULATOR_TIME_RECEPT_LPDU	5000 // 5 secondes maxi par trame..

// structure d'informations globales de méorisation de contexte
typedef struct _sDevIoSimulator{
	UCHAR	aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	_DEVIO_OBJECT_HANDLE hIEHandle;					// handle de l'IE dans la conf
	UCHAR	aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	//
	//
	ULONG	ulDefaultTimeOut;				// issu de la conf		TIME OUT
	USHORT	usDefaultMaxRetry;				// issu de la conf		MAX RETRY
	// 
	BOOL					bScreen;		// trace écran demandées
	// Paramètre de simulation
	BOOL					bAutoEvolution;	// incrémentation des ANA, FLIP/FLOP BOOL


}DEVIO_SIMULATOR_GLOBAL_INFOS,PDEVIO_SIMULATOR_GLOBAL_INFOS;

// context de données de tous les équipements confondus, tout canal confondu.
typedef struct _DevioSimulatorContextChannel{
	// identification du canal
	UCHAR				aucChannelInterface[DEVIO_NAME_LAYER+1];// nom de la couche inférieure : exe RS232,TAPI
    UCHAR				aucChannelAddress[DEVIO_LEN_ADDRESS+1]; // Channel adress : COM1, COM2 or ...

	// pour la gestion des communications sur ce canal
	HANDLE				hSemSynchroSendReceive;	// synchro entre les trhead récept, timer et send

	USHORT				usIdxTimerFluxRecept;	  // timer associé au contrôle de flux de réception				
	
	// données propres au contexte d'échange courant
	USHORT				usLenLPDUSend;				  // trame en cours d'échanges (niveau LIAISON - RESEAU)	
	BYTE				abyLPDUSend[LEN_BUFFER_LPDU+1];//  
	
	USHORT				usLenLPDUReceive;             // trame en cours de réception (niveau LIAISON -RESEAU)
	BYTE				abyLPDUReceive[LEN_BUFFER_LPDU+1];
	
}DEVIO_SIMULATOR_CONTEXT_CHANNEL, *PDEVIO_SIMULATOR_CONTEXT_CHANNEL;

extern DEVIO_SIMULATOR_CONTEXT_CHANNEL	sChannelContext[];

extern DEVIO_SIMULATOR_GLOBAL_INFOS sSimulator ;		// context global de fonctionnement

extern USHORT DevIOExtractParameterInt(PSZ pszAllParameters,PSZ pszParameterLookfor,
								INT iDefaut,PINT piParameter);

extern USHORT DevIOSimulatorConnection(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment);
extern USHORT DevIOSimulatorDisconnection(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment);

extern USHORT DevIOSimulatorReadData(USHORT usRid, USHORT usLength,USHORT usPriority,
							  PDEVIO_SRV_READ pReadData);

extern USHORT DevIOSimulatorWriteData(USHORT usRid, USHORT usLength,USHORT usPriority,
							  PDEVIO_SRV_READ pReadData);

extern USHORT DevIOSimulatorFile(USHORT usRid,USHORT usLength, USHORT usPriority,
						  PDEVIO_SRV_FILE pReqFile);

extern USHORT DevIOSimulatorSetStateAllData(USHORT usRid, PDEVIO_SRV_HEADER psSrvHeader, 
									 USHORT usState);

extern VOID DevIOSimulatorHandlerTimerFluxRecept(USHORT usIdxTimer,PVOID   pvCtxtTimer);

extern VOID DevIOSimulatorHandlerEventChannel(VOID);

extern PDEVIO_SIMULATOR_CONTEXT_CHANNEL DevIOSimulatorGetContextChannel(PSZ pszChannelInterfaceName,PSZ pszChannelAddress);

extern USHORT DevIOUnsollicitedRead(PBYTE pbyPDU);

extern USHORT DevIOSimulatorSetValueIntInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
	   PSZ pszAdrPrefixe, INT iValue, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT DevIOSimulatorSetValueDoubleInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
		PSZ pszAdrPrefixe, DOUBLE  dValue, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT DevIOSimulatorSetValueArrayInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,
	   PSZ pszAdrPrefixe, INT iNumberOfBytes, PBYTE pbyData, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT DevIOSimulatorHistoricalData(USHORT usRid,PDEVIO_SRV_HISTORICAL pReqHisto);

extern USHORT DevIOSimulatorSetValueIntInBlocFile(PDEVIO_SRV_FILE psSrvFile,
		PSZ pszAdrPrefixe, INT iValue, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT DevIOSimulatorSetValueDoubleInBlocFile(PDEVIO_SRV_FILE psSrvFile,
		PSZ pszAdrPrefixe, DOUBLE  dValue, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT DevIOSimulatorSetValueArrayInBlocFile(PDEVIO_SRV_FILE psSrvFile,
		PSZ pszAdrPrefixe, INT iNumberOfBytes, PBYTE pbyData, USHORT usState, PUSHORT pusObjetNumber);			

extern USHORT DevIOSimulatorServiceSendUnsollicitedDevIOAllFileData(USHORT usLength, 
														 USHORT usPriority,
														 PDEVIO_SRV_FILE psSrvFile,
														 USHORT usState);

extern USHORT DevIOSimulatorExtractTypeFile(UCHAR aucFileParameters[],
								 PSZ pszPrefixe, INT  iDefaultType, PINT piFileType);

extern BOOL  DevIOSimulatorFileTypeOk(INT iFileType);

extern USHORT DevIOSimulatorExtractObjectFileIdentity(PDEVIO_SRV_FILE psSrvFile,
											 PINT	piModuleType, PINT piModuleNumber);		

extern USHORT DevIOSimulatorExtractParamFileIdentity(CHAR auchParameter[],
										PSZ pszPrefixe,
										PINT	piModuleType, PINT piModuleNumber);		


extern USHORT DevIOSimulatorGetValueIntInBlocFile(PDEVIO_SRV_FILE psSrvFile,PSZ pszAddressLookFor, PINT piValue, PUSHORT pusState, PUSHORT pusObjetNumber);

extern USHORT DevIOSimulatorGetValueIntInBloc(PDEVIO_SRV_READWRITE psSrvReadWrite,PSZ pszAddressLookFor, PINT piValue, PUSHORT pusState, PUSHORT pusObjetNumber);

USHORT DevIOStringParameter2Int(PSZ pszAllParameters,PSZ pszParameterLookfor,INT iDefaut, PINT piParameter);
