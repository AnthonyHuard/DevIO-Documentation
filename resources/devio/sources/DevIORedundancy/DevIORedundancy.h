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

#include "DevioRD.h"


typedef struct
{
	CHAR	achInternalName[DEVIO_NAME_LAYER + 1];	// nom symbolique de l'exécutable
	BOOL	bDevIOOpen;
	CHAR	achBin[MAX_PATH + 1];
	CHAR	achLog[MAX_PATH + 1];
	CHAR	achLocalDatabase[MAX_PATH + 1];
	BOOL	bServerStarted;
	HANDLE	hDevioServer;
	USHORT	usNumberClient;
	SHORT	sRedundancy;
	HANDLE	hMainThread;
	BOOL	bBackupServer;
	BOOL	bDevioStopRequest;
	CHAR	achRDHostName[MAX_COMPUTERNAME_LENGTH + 1];
	CHAR	achRDHostIP[MAX_COMPUTERNAME_LENGTH + 1];
	INT		iIpPortListen;							// Port d'écoute si serveur ou port de connexion, si client
	S_DEVIO_RD_ID sDevioMainRD;
	HANDLE	hMutexUNZip;
	ULONG	ulRDWatchdogDevio;
	BOOL	bSNMP;
	BOOL	bTimerLife;
	USHORT	usIdxTimerLife;
	BOOL	bLogOn;
	FILE    *hFileLog;
	USHORT	usLogNbMsg;
	BOOL	bNoFirstAction;
	CHAR	achHostName[MAX_COMPUTERNAME_LENGTH + 1];
	HANDLE	hDevIOSendDBRedundancy;
	USHORT	usOptions;
	BOOL	bArchiveMainDB;
	DWORD	dwServerPID;
	BOOL	bConnectSynchroInProgress;
	HANDLE	hMutexDevioStart;
	CHAR	achCmdExternalUNZip[MAX_PATH + 1];
	CHAR	achCmdExternalZip[MAX_PATH + 1];
	CHAR	achServiceName[DEVIO_NAME_LAYER + 1];
} S_DEVIO_REDUNDANCY, *PS_DEVIO_REDUNDANCY;
