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
/** FILE NAME: DevIOIESCXIGlobal.h					V1.O					 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange SCXI. Cette interface permet le dialogue avec des  **/
/**	  modules SCXI de National Instruments.									 **/
/**																			 **/
/**		Serveur DevIO														 **/
/**		-------------------------------									     **/
/**		IE DevIO : DevIOIESCXI.exe + SCXI_DLL_C.dll							 **/
/**		-------------------------------										 **/
/**		IC DevIO : DevIOICNull.exe											 **/
/**																			 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2006		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	17/03/2006	Création													 **/
/******************************************************************************/

#ifndef _H_DEVIOIESCXIGLOBAL_H_
#define _H_DEVIOIESCXIGLOBAL_H_

#include "SCXI_DLL_C.h"


/*******************************************************************************/
/*									 DEFINITIONS							   */
/*******************************************************************************/
#define SCXI_PROTECTION_IO_MUTEX_NAME	"SCXI_IO_MUTEX"

#define SCXI_MAX_CHANNEL_NAME		50
#define SCXI_MAX_CHANNEL_BY_READ	32
#define SCXI_MAX_RTD_CHANNEL_BY_READ 16

#define	SCXI_RAMP_STEP				100 // pas pour les cycles de rampe (en ms)
#define	SCXI_PID_STEP				100 // pas pour les cycles PID (en ms)

#define SCXI_AUTO_READ_STEP			10 // pas pour les cycles de lecture auto (en ms)
#define SCXI_AUTO_READ_RTD_STEP		10000 //5000 // pas pour les cycles de lecture auto des RTD (en ms)

#define SCXI_PID_FREE				0
#define SCXI_PID_BUSY				1

enum{
		SCXI_ETOR,
		SCXI_STOR,
		SCXI_EANA,
		SCXI_SANA,
		SCXI_ETHT,
		SCXI_ERTD,
		SCXI_MAX_TYPE_IO
	};

// Clés (pour la chaîne de paramètres
#define SCXI_KEY_MIN						"-MIN"
#define SCXI_KEY_MAX						"-MAX"
#define SCXI_KEY_TYPE_ANA					"-T"
#define SCXI_KEY_SHUNT_RESISTOR_LOCATION	"-SHUNT"
#define SCXI_KEY_SHUNT_RESISTOR_VALUE		"-R"
#define SCXI_KEY_TC_TYPE					"-TC"
#define SCXI_KEY_CJC_SOURCE					"-CJC"
#define SCXI_KEY_CJC_VALUE					"-VCJC"
#define SCXI_KEY_CJC_CHANNEL				"-CCJC"
#define SCXI_KEY_RTD_TYPE					"-RTD"
#define SCXI_KEY_WIRE						"-WIRE"
#define SCXI_KEY_EXCITATION_TYPE			"-EXCIT"
#define SCXI_KEY_EXCITATION_VALUE			"-IEX"
#define SCXI_KEY_R0							"-R0"
#define SCXI_KEY_RATE						"-RATE"
#define SCXI_KEY_NB_SAMPLES					"-SAMPLES"
#define SCXI_KEY_GAIN						"-GAIN"
#define SCXI_KEY_FILTER_FREQUENCY			"-FILTER"

#define SCXI_KEY_RAMP						"-RAMP"
#define SCXI_KEY_DELAY						"DELAI"
#define SCXI_KEY_ACTIVATION					"ACTIF"

#define SCXI_KEY_PID						"-PID"
#define SCXI_KEY_PBAND						"BP"
#define SCXI_KEY_ITIME						"Ti"
#define SCXI_KEY_DTIME						"Td"
#define SCXI_KEY_INPUT						"-INPUT"

// Valeur par défaut
#define SCXI_DEFAULT_TYPE_EANA							SCXI_AI_CURRENT
#define SCXI_DEFAULT_TYPE_SANA							SCXI_AO_CURRENT
#define SCXI_DEFAULT_CURRENT_MIN						0.004	// 4  mA
#define SCXI_DEFAULT_CURRENT_MAX						0.020	// 20 mA
#define SCXI_DEFAULT_VOLTAGE_MIN						-10		// -5 V
#define SCXI_DEFAULT_VOLTAGE_MAX						10		// +5 V
#define SCXI_DEFAULT_TEMP_MIN							0		// 0 °C
#define SCXI_DEFAULT_TEMP_MAX							100		// 100 °C
#define SCXI_DEFAULT_SHUNT_RESISTOR_LOCATION			SCXI_EXTERNAL_SHUNT_RESISTOR
#define SCXI_DEFAULT_SHUNT_RESISTOR_VALUE				249 // Ohm
#define SCXI_DEFAULT_TC_TYPE							SCXI_TC_T
#define SCXI_DEFAULT_CJC_SOURCE							SCXI_CJC_CONST  // Cold Junction Compensation 
#define SCXI_DEFAULT_CJC_VALUE							25
#define SCXI_DEFAULT_CJC_CHANNEL						""
#define SCXI_DEFAULT_RTD_TYPE							SCXI_PT3851
#define SCXI_DEFAULT_WIRE								SCXI_3WIRE
#define SCXI_DEFAULT_EXCITATION_TYPE					SCXI_INTERNAL_EXCITATION
#define SCXI_DEFAULT_EXCITATION_VALUE					0.001 // 1mA
#define SCXI_DEFAULT_R0									100 // 100 Ohm
#define SCXI_DEFAULT_RATE								1.0	// Just one sample per second
#define SCXI_DEFAULT_NB_SAMPLES							1	// Just one sample per read
#define SCXI_DEFAULT_GAIN								0   // Don't change the Gain
#define SCXI_DEFAULT_FILTER_FREQUENCY					4000 // 4KHz


typedef struct _sSCXICTXPID{
	BOOL	bRun;
	BOOL	bStarted;
	HANDLE	hThreaHdl;
	DOUBLE	dSetpoint; // Consigne en en %
	USHORT	usNum;
}SCXI_CTXPID, *PSCXI_CTXPID;

typedef struct _sSCXIPARAMPID{
	DOUBLE	dPBand;
	DOUBLE	dITime;
	DOUBLE	dDTime;
	USHORT	usInputIndSC;
	USHORT	usInputIndMod;
	USHORT	usInputIndChan;
}SCXI_PARAMPID, *PSCXI_PARAMPID;

typedef struct _sSCXICTXRAMP{
	BOOL	bRun;
	BOOL	bStarted;
	HANDLE	hThreaHdl;
	DOUBLE	dSetpoint; // Consigne en en %
}SCXI_CTXRAMP, *PSCXI_CTXRAMP;

typedef struct _sSCXIPARAMRAMP{
	DOUBLE				dDelay;   // Temps de rampe en ms
}SCXI_PARAMRAMP, *PSCXI_PARAMRAMP;

typedef struct _sSCXIPARAMCHAN{
	ULONG				ulTypeAna; // Courant ou tension dans le cas d'une ana
	DOUBLE				dRate;     // In Hz (used Only for RTD)
	ULONG				ulNbSamples;  // Nb samples to get in a read (used Only for RTD)
	DOUBLE				dGain;
	DOUBLE				dFilterFreq;
	DOUBLE				dValMax;
	DOUBLE				dValMin;
	DOUBLE				dParam1;
	DOUBLE				dParam2;
	DOUBLE				dParam3;
	DOUBLE				dParam4;
	DOUBLE				dParam5;
	CHAR				szParam[20];
}SCXI_PARAMCHAN, *PSCXI_PARAMCHAN;

typedef struct _sSCXICHAN{
	USHORT				 usNum;
	USHORT				 usIndEq;
	USHORT				 usIndSC;
	USHORT				 usIndMod;

	ULONG				 ulTaskDAQ;  // Handle de la tâche DAQ lors pour les lecture cyclique

	_DEVIO_OBJECT_HANDLE hHandle;  // handle de l'objet
	USHORT				 usType;			// type d'objet BOOL, UCHAR...Devio_type
	USHORT				 usID;
	USHORT				 usIOType;		// EANA, SANA, ETOR, STOR, ETHT, ERTD
	UCHAR				 aucAddress[DEVIO_LEN_ADDRESS+1];
	UCHAR				 aucParameters[DEVIO_LEN_OBJECT_PARAMETERS+1];
	SCXI_PARAMCHAN		 sParameters;
	DOUBLE				 dDelta;

	SCXI_PARAMRAMP		 sParamRamp;
	SCXI_CTXRAMP		 sCtxRamp;

	SCXI_PARAMPID		 sParamPID;
	SCXI_CTXPID		     sCtxPID;

	DOUBLE				 dValue;
	UCHAR				 ucValue;
	_DEVIO_TIME			 sTime;
	_DEVIO_STATE		 usState;

}SCXI_CHAN, *PSCXI_CHAN;


typedef struct _sSCXIMOD{
	USHORT				usNum;
	USHORT				usIndEq;
	USHORT			    usIndSC;
	USHORT				usMaxChan; // Miltiple de SCXI_CHAN_PACKET
	USHORT				usNbChan;
	PSCXI_CHAN			psChan;
	HANDLE				hMutex;
}SCXI_MOD, *PSCXI_MOD;

typedef struct _sSCXISC{
	USHORT				usNum;
	USHORT				usIndEq;
	USHORT				usNbMod;
	PSCXI_MOD			psMod;
}SCXI_SC, *PSCXI_SC;

typedef struct _sSCXIEQ{
	_DEVIO_OBJECT_HANDLE		hHandle;
	USHORT						usID;
	UCHAR						aucAddress[DEVIO_LEN_ADDRESS+1];
	USHORT						usStatus;
	BOOL						bCycle;
	USHORT						usNbSC;
	PSCXI_SC					psSC;
}SCXI_EQ, *PSCXI_EQ;

#define SCXI_CHAN_PACKET	8

// structure d'informations globales de méorisation de contexte
typedef struct _sSCXIGlobalInfos{
	UCHAR					aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	_DEVIO_OBJECT_HANDLE	hIEHandle;								// handle de l'IE dans la conf
	USHORT					usID;									// indexe dans le type DEVIO_EQUIPMENT_INTERFACE
	UCHAR					aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	//
	UCHAR					aucDataBase[MAX_PATH+1];
	//
	ULONG					ulDelayStartCycle;				// tempo avant de démarrer les cycles de lecture
	// 
	BOOL					bScreen;		// trace écran demandées
	BOOL					bAuto;	

	USHORT					usNbEq;
	PSCXI_EQ				psEqList;
	USHORT					usNbEqConnected;
	HANDLE					hMutexIO;
	HANDLE					hAutoReadThread;
	HANDLE					hAutoReadThreadRTD;
	USHORT					ausPID[SCXI_MAX_PID];

	USHORT					usNumDeviceDMM;
	USHORT					usWireModeRTD;
	USHORT					usNbModuleRTD;
	USHORT					usNumScRTD;
	USHORT					usNumTriggerSourceRTD;
	USHORT					usNumFirstModuleRTD;

	BOOL					bEnd;

}SCXI_GLOBAL_INFOS,*PSCXI_GLOBAL_INFOS;




/*******************************************************************************/
/*									 VARIABLES								   */
/*******************************************************************************/
extern SCXI_GLOBAL_INFOS G_sCtx ;		// context global de fonctionnement


/*******************************************************************************/
/*									 PROTOTYPES								   */
/*******************************************************************************/


// DevIOIESCXIRead.c

extern USHORT DevIOSCXIReadData(USHORT			usRid, 
								USHORT			usLength, 
								USHORT			usPriority,
								PDEVIO_SRV_READ pReadData);

extern USHORT DevIOSCXIReadETOR(ULONG  ulTask,
								USHORT usIndEq, 
								USHORT usIndSC, 
								USHORT usIndMod,
								USHORT usNbChans, 
								PSZ    pszChanNames, 
								PUCHAR pucValue,
								PULONG pulNbRead);

extern USHORT DevIOSCXIReadEANA(ULONG			ulTask,
								USHORT			usIndEq, 
								USHORT			usIndSC, 
								USHORT			usIndMod,
								USHORT			usNbChans, 
								PSZ				pszChanNames, 
								SCXI_PARAMCHAN	sParamChan, 
								PDOUBLE			pdValue,
								PULONG			pulNbRead);

// DevIOIESCXIWrite.c

extern USHORT DevIOSCXIWriteData(USHORT			  usRid, 
								 USHORT			  usLength, 
								 USHORT			  usPriority,
								 PDEVIO_SRV_WRITE pWriteData);

extern USHORT DevIOSCXIWriteSANA(PSZ pszChanName, SCXI_PARAMCHAN sParamChan, PDOUBLE pdValue);


// DevIOIESCXIReadThread.c

extern VOID DevIOSCXIReadThread(VOID);
extern VOID DevIOSCXIReadThreadRTD(VOID);


// DevIOIESCXITools.c

extern USHORT	DevIOSCXICreateFullChanName(PSZ		pszName,
											USHORT	usType,
											USHORT	usNumSC, 
											USHORT	usNumMod, 
											USHORT	usNumChan);

extern USHORT	DevIOSCXICheckAddIO(PSZ		pszAddress,
								    PUSHORT	pusType,
								    PUSHORT	pusNumSC, 
								    PUSHORT	pusNumMod, 
								    PUSHORT	pusNumChan);

extern USHORT	DevIOSCXICheckAddSPRM(PSZ		pszAddress,
									  PUSHORT	pusNumSC, 
									  PUSHORT	pusNumMod, 
									  PUSHORT	pusNumChan);


extern USHORT DevIOExtractParameterStr(PSZ pszParametersString,PSZ pszKey,
									   PSZ pszParameterStr, ULONG ulSize);

extern USHORT	DevIOSCXIExtractParamES (PSZ			 pszParamString,
										 USHORT			 usTypeES,
										 PSCXI_PARAMCHAN psParameters);

extern USHORT	DevIOSCXIExtractParamRamp(PSZ			  pszParamString,
										  PBOOL			  pbRun,
										  PSCXI_PARAMRAMP psParamRamp);

extern USHORT	DevIOSCXIExtractParamPID(PSZ			pszParamString,
										 USHORT			usInputIndEq,
										 PBOOL			pbRun,
										 PSCXI_PARAMPID psPamaPID);

extern DOUBLE	DevIOSCXIValueInUnit(DOUBLE dValueInPercent, DOUBLE dMax, DOUBLE dMin);

extern DOUBLE	DevIOSCXIValueInPercent(DOUBLE dValueInUnit, DOUBLE dMax, DOUBLE dMin);

extern BOOL DevIOSCXICtrlChangeForChan(SCXI_CHAN sChan, UCHAR ucValue, DOUBLE dValue, USHORT usState);

// DevIOIESCXIDataBase.c

extern USHORT DevIOSCXILoadDataBase();

extern USHORT DevIOSCXISearchEq(_DEVIO_OBJECT_HANDLE hEqHandle, PUSHORT pusIndEq);

extern USHORT DevIOSCXISearchSC(USHORT usIndEq, USHORT usNumSC, PUSHORT pusIndSC);

extern USHORT DevIOSCXISearchMod(USHORT usIndEq,USHORT usIndSC, USHORT usNumMod, PUSHORT pusIndMod);

extern USHORT DevIOSCXISearchChan(USHORT		usIndEq, 
								  USHORT		usInsSC,
								  USHORT		usIndMod,
								  USHORT		usNumChan,
								  PUSHORT	pusIndChan);

extern USHORT DevIOSCXISearchChan2(_DEVIO_OBJECT_HANDLE	hEqHandle,
									USHORT					usNumSC,
									USHORT					usNumMod,
									USHORT					usNumChan,
									PUSHORT					pusIndEq, 
									PUSHORT					pusIndSC, 
									PUSHORT					pusIndMod, 
									PUSHORT					pusIndChan); 


extern VOID DevIOSCXIEditList();


// DevIOIESCXIRamp.c

extern USHORT DevIOSCXIWriteParamRamp(BOOL			  bRun,
									  SCXI_PARAMRAMP  sParam,
									  USHORT	 	  usIndEq,
									  USHORT		  usIndSC,
									  USHORT		  usIndMod,
									  USHORT		  usIndChan);

extern USHORT DevIOSCXIStartRamp(USHORT usIndEq, 
								 USHORT usIndSC, 
								 USHORT usIndMod, 
								 USHORT usIndChan, 
								 DOUBLE dValue);


// DevIOIESCXIPid.c

extern USHORT DevIOSCXIWriteParamPID(BOOL			 bRun,
									 SCXI_PARAMPID   sParam,
									 USHORT		     usIndEq,
									 USHORT		     usIndSC,
									 USHORT		     usIndMod,
									 USHORT		     usIndChan);

extern USHORT DevIOSCXIStartPID(USHORT usIndEq, 
								USHORT usIndSC, 
								USHORT usIndMod, 
								USHORT usIndChan, 
								DOUBLE dValue);

#endif