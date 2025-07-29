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
#define INCL_BASE

#include <winsock2.h>

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>
#include <sys/timeb.h>

#include "nsecure.h"

#include "DevIOCreateThread.h"
#include "servren.h"
#include "serv.h"
#include "lnk.h"

#include "DevIOKit.h"
#include "DevIO_srv.h"

#include "DevIORedundancy.h"


#define DEVIO_SERVER_EXE	"DevIOSvc.exe"


#define TCPIP_SOCKETVERSION_H	1  // Version H.L attendue des  DLL socket NT.
#define TCPIP_SOCKETVERSION_L	1
#define NO_FLAGS_SET			0  // pas d'option particulière (recv)

#define DEVIO_SIZE_REQUEST_RECV			65535
#define DEVIO_REQUEST_TCPIP_START		"#!~"

#define OFFSET_PDU_LEN			strlen(DEVIO_REQUEST_TCPIP_START)
#define OFFSET_ICIE_NAME		OFFSET_PDU_LEN		+ sizeof(ULONG)
#define OFFSET_RID				OFFSET_ICIE_NAME	+ DEVIO_NAME_LAYER
#define OFFSET_PRIORITY			OFFSET_RID			+ sizeof(USHORT)
#define OFFSET_SRVHEADER		OFFSET_PRIORITY		+ sizeof(USHORT)

#define DEVIO_DEFAULT_PORT_IP_LISTEN	801
#define INTERVAL_CONNECT_TRY	5000

#define TIMER_LIFE_RESOLUTION	100

// fichier d'initialisation
#define FILE_REDUNDANCY_INI "DevIORedundancy.ini"

// fichier zip d'une base
#define FILE_DB_ZIP "DBBinFiles.zip"
#define FILE_DB_ZIP_LINKHISTO "DBBinLinkHisto.zip"

// Version 
PSZ pszVersion = "Technilog - Redundancy V1.00 - 2008";

// handle du manager de servces
SC_HANDLE hSCManager = NULL;
SC_HANDLE hSCSnmpService = NULL;
SC_HANDLE hSCDevIOSvc = NULL;

// parametres SNMP
#define SNMP_SERVICE_NAME	"SNMP"
#define SNMP_REG_KEY_PATH	"SNMPAgent"
#define SNMP_REG_KEY_VALUE		"PATH_DEVIOMIB"
#define SNMP_MIB_FILE		"ficsnmp.txt"

S_DEVIO_REDUNDANCY sRedundancy ;		// context global de fonctionnement

CHAR achApiricSendTCP[LENMNEMO + 1];


typedef struct _DevioTCP
{
	USHORT	hHandle;
	DWORD	dwThreadID;			// ID du thread .
	HANDLE	hThread;		// Handle du thread client de commandes
	SOCKET	skSocketService;
	ULONG	ulCmpByteRequest ;
	BYTE	abyRequest[DEVIO_SIZE_REQUEST_RECV + 1];
	BOOL	bConnected;
	BOOL	bExitThreadRecv;
} S_DEVIO_TCP, *PS_DEVIO_TCP;


typedef struct _DevioRDClient
{
	S_DEVIO_TCP	sDevioTCP;
	S_DEVIO_RD_ID sDevioClientID;
	BOOL	bRedundancy;
} S_DEVIO_RD_CLIENT, *PS_DEVIO_RD_CLIENT;

S_DEVIO_RD_CLIENT sDevioRDClient;


// nombre de clients maximum sur le secours
#define NBMAX_MAIN_SERVER	10

typedef struct _DevioRDServer
{
	S_DEVIO_TCP	sDevioTCP;
	S_DEVIO_RD_ID sDevioClientID;
	ULONG	ulAddressIP;
	BOOL	bMainServerStop;
	BOOL	bRDServerStarted;
} S_DEVIO_RD_SERVER, *PS_DEVIO_RD_SERVER;

PS_DEVIO_RD_SERVER psDevioRDServer;


extern USHORT DevioRedundancyFileZip (PSZ pszZipFolder, PSZ pszZipFile, PSZ pszFolderSourceFile, BOOL bDelete);
extern USHORT DevioRedundancyFileUNZip( PSZ pszZipFile, PSZ pszDestination, LONG lVersionTime );
extern USHORT DevioRedundancyDeleteFileAllFolder (PSZ pszFolder, PSZ pszFile, BOOL bSubFolder);

extern BOOL DevIOLoadProcess(PSZ pszProcess,PSZ pszArguments,BOOL bConsole,HANDLE *pHandle);
extern BOOL DevioRedundancyCreateFileFirst (PSZ pszFile);
extern USHORT DevIORDLogMsg (PSZ pszFunction, PSZ pszFormat,...);

#define DEVIO_SERVICE_NAME	"DevIOSvc"
BOOL bUseDevIOSvc = TRUE;


USHORT CRC16 (PBYTE pbyPDU, ULONG ulLenPDU)
{
USHORT usCRC16 = 0;

return (usCRC16);
}


USHORT DevIOTCPIPSocketInit (VOID)
{
USHORT	usErreur = DEVIO_OK ;
WORD	wVersionVoulue;
WSADATA	wsaData;
INT		iErreur;

	wVersionVoulue = MAKEWORD (TCPIP_SOCKETVERSION_H, TCPIP_SOCKETVERSION_L);

	/** négociation avec la DLL sur l'emploi du numéro de version des fonctions Windows Socket **/
	iErreur = WSAStartup (wVersionVoulue, &wsaData);

	if (iErreur)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
		printf("\n Error WSAStartup Code: %hu", iErreur);
		DevIORDLogMsg ("DevIOTCPIPSocketInit", "TCPIP Socket init error %d", iErreur);
		usErreur = DEVIO_SYSTEM_ERROR;
	}
	else
	{
		/** si la version sur laquelle a abouti la négociation est différente de 1.1 **/
		if ((LOBYTE (wsaData.wVersion) != TCPIP_SOCKETVERSION_L) ||
			(HIBYTE (wsaData.wVersion) != TCPIP_SOCKETVERSION_H))
		{
			//** on termine l'utilisation de la DLL Windows Socket **/
			WSACleanup ();
		}
	}

return (usErreur);
}


USHORT DevioDisconnectTCPIP (SOCKET	*skSocketService)
{
USHORT usErreur = DEVIO_OK;

	shutdown (*skSocketService, SD_BOTH);
	closesocket (*skSocketService);
	*skSocketService = INVALID_SOCKET;

return(usErreur);
}


USHORT DevIOSendTcpip (CHAR achSource[], USHORT usRid, BYTE pbyRequest[], USHORT usLength, USHORT usPriority)
{
USHORT	usErreur = DEVIO_OK ;
PBYTE	pbyPDU, pbyInitialPDU;
ULONG	ulLengthPDU, ulLengthRequest;
USHORT	usCRC16;
USHORT  usNbSendRetry = 0;

	ulLengthRequest = DEVIO_NAME_LAYER					// le nom de l'IC ou de L'IE
					+ sizeof(USHORT)					// le RID
					+ sizeof(USHORT)					// la prioritée..
					+ usLength;							// la requete

	ulLengthPDU = (ULONG)strlen (DEVIO_REQUEST_TCPIP_START)	// le start
				+ sizeof(ULONG)							// la longueur
				+ ulLengthRequest						// la requete		
				+ sizeof(USHORT);						// au moins un CRC16

	pbyPDU = pbyInitialPDU = DevIOMemAlloc((USHORT)ulLengthPDU);

	if (pbyPDU)
	{
		// Start caractères
		strcpy (pbyPDU, DEVIO_REQUEST_TCPIP_START);
		*((PULONG)&pbyPDU[OFFSET_PDU_LEN]) = ulLengthRequest;
		strcpy (&pbyPDU[OFFSET_ICIE_NAME], achSource);
		*((PUSHORT)&pbyPDU[OFFSET_RID]) = usRid;
		*((PUSHORT)&pbyPDU[OFFSET_PRIORITY]) = usPriority;
		memcpy (&pbyPDU[OFFSET_SRVHEADER], pbyRequest,usLength); 

		usCRC16 = CRC16 (&pbyPDU[OFFSET_ICIE_NAME], ulLengthRequest);
			
		pbyPDU[OFFSET_ICIE_NAME + ulLengthRequest] = usCRC16 / 256 ;
		pbyPDU[OFFSET_ICIE_NAME + ulLengthRequest + 1] = usCRC16 % 256 ;

		// on emet sur la socket associée à ce client.
		// transmettre à l'abonné
		DevIOScreenMsg (DEVIO_SCR_BLACK,
						"\n Send for Backup Server socket %lu: Total Length=%lu (LengthRequest=%lu): Source %s Rid =%u Priority %u usLength %u  CRC16=%u",
						sDevioRDClient.sDevioTCP.skSocketService,
						ulLengthPDU,
						ulLengthRequest,
						achSource,
						usRid,
						usPriority,
						usLength,
						usCRC16);			

		while (ulLengthPDU != 0 && usNbSendRetry < 3)
		{
			INT		iNbBytes;
			iNbBytes = send (sDevioRDClient.sDevioTCP.skSocketService, (PCHAR)pbyPDU, (INT)ulLengthPDU, MSG_DONTROUTE);

			if (iNbBytes == SOCKET_ERROR)
			{
				DevIORDLogMsg( "DevIOSendTcpip", "TCPIP send error - %d", WSAGetLastError() );
				usErreur = DEVIO_SYSTEM_ERROR;
				break;
			}
			else if (iNbBytes == 0)
			{
				usNbSendRetry += 1;
				DevIORDLogMsg( "DevIOSendTcpip", "TCPIP send == 0 - retry %u", usNbSendRetry );
				Sleep(100);
			}
			else
			{
				usNbSendRetry = 0;
			}
			ulLengthPDU -= iNbBytes;
			pbyPDU += iNbBytes;

			if (iNbBytes > 0 && ulLengthPDU != 0)
			{
				DevIORDLogMsg( "DevIOSendTcpip", "TCPIP partial send - sent %d", iNbBytes );
			}
		}

		DevIOMemFree( pbyInitialPDU );
	}

return(usErreur);
}


USHORT DevioRedundancyKillProc (PSZ pszCallFunction, BOOL dumpServer)
{
USHORT	usError = DEVIO_OK;

	// Devio ne donne plus signe de vie !!!
	DevIORDLogMsg ("DevioRedundancyKillProc", "Kill all DevIO processes (%s)", pszCallFunction);
	DevIOProcKillDumpServer (sRedundancy.sDevioMainRD.achServerName, sRedundancy.achInternalName, dumpServer);

return (usError);
}


USHORT DevioRedundancyFullFileSend (PSZ pszFolder, PSZ pszFile, PSZ pszZipFolder, PSZ pszZipFile)
{
USHORT	usError = DEVIO_OK;
CHAR	achFile[MAX_PATH + 1];

	sprintf (achFile, "%s\\%s", pszFolder, pszFile);
	
	usError = DevioRedundancyFileZip (pszFolder, pszFile, pszZipFolder, TRUE);
	// refait une tentative
	if (usError)
	{
		DevIORDLogMsg ("DevioRedundancyFullFileSend", "\nERROR Zipping files 1 %s\\*.* -> %s\\%s",
						pszZipFolder,
						pszFolder, pszFile);
		usError = DevioRedundancyFileZip (pszFolder, pszFile, pszZipFolder, FALSE);
		if (usError)
		{
			DevIORDLogMsg ("DevioRedundancyFullFileSend", "\nERROR Zipping files 2 %s\\*.* -> %s\\%s",
							pszZipFolder,
							pszFolder, pszFile);
		}
	}

return (usError);
}


DWORD DevioRedundancyServiceStatus (SC_HANDLE hService, DWORD dwStatusWanted)
{
DWORD			dwStatusReturn;
SERVICE_STATUS	sServiceStatus;

	while (TRUE)
	{
		if (!QueryServiceStatus (hService, &sServiceStatus))
		{
			// erreur: sortie
			dwStatusReturn = 0;
			break;
		}

		if (sServiceStatus.dwCurrentState == dwStatusWanted)
		{
			// statut atteind: sortie
			dwStatusReturn = dwStatusWanted;
			break;
		}
		else if (sServiceStatus.dwCurrentState == SERVICE_STOPPED)
		{
			//le statut n'evoluera plus: sortie
			dwStatusReturn = SERVICE_STOPPED;
			break;
		}

		// attente
		Sleep (500);
	}

return (dwStatusReturn);
}


USHORT DevioRedundancyClientIdentification (PS_DEVIO_RD_SERVER psDevioRDServer, PS_DEVIO_RD_ID pRequest, USHORT usRid)
{
USHORT	usError = DEVIO_OK;
CHAR	achFolder[MAX_PATH + 1];
CHAR	achApiricName[LENMNEMO + 1];
CHAR	achZFile[MAX_PATH + 1];
DWORD	dwError;
CHAR	achFile[MAX_PATH + 1];
CHAR	achSourceFile[MAX_PATH + 1];
BOOL	bSemTransfer = FALSE;
DWORD dwTickCount;

	if (usRid == DEVIO_RID_RD_IDENTITY)
	{
		// memo de l'identification du client
		memcpy (&psDevioRDServer->sDevioClientID, pRequest, sizeof(S_DEVIO_RD_ID));

		// verif si le client qui s'dentifie n'est pas celui pour lequel le secours tourne
		// ou bien celui par lequel le module de redondance a ete lance
		// si c'est le 1er cas, envoie d'un STOP (on ne peut pas savoir dans quel cas on est)
		if (!_stricmp (psDevioRDServer->sDevioClientID.achRDDatabase, sRedundancy.achLocalDatabase))
		{
			// si base plus recente sur le secours
			// on devra attendre l'arret complet pour un transfert
			if (pRequest->lVersionTime < 0)
			{
				bSemTransfer = TRUE;
			}

			// lors du 1er lancement sur secours, avec la mise en place de la temporisation de lancement
			// de la base, on ne peut faire autrement que de tout tuer !!!
			if (sRedundancy.bNoFirstAction)
			{
				sprintf (achApiricName, "%s", psDevioRDServer->sDevioClientID.achServerName);

				DevIOScreenMsg (DEVIO_SCR_BLACK, "\n Send STOP message %s", achApiricName);
				DevIORDLogMsg ("DevioRedundancyClientIdentification", "Send STOP message %s", achApiricName);

				// envoie d'un ordre d'arret  DevIO
				usError = MbxSend ( achApiricName,
									DEVIO_RID_RD_STOP,
									(PS_DEVIO_RD_ID)pRequest,
									sizeof(S_DEVIO_RD_ID), 
									DEVIO_PRIORITY_HIGHT);

				// la boite n'est peut etre plus ouverte (cas apres une relance)
				if (usError)
				{
					DevIOScreenMsg (DEVIO_SCR_RED, "\n Error Send STOP message");
					DevIORDLogMsg ("DevioRedundancyClientIdentification", "Error Send STOP message");
					
					// fermeture boite aux lettres
					MbxClose (achApiricName);

					// puis reouverture
					usError = MbxOpen (achApiricName);

					if (!usError)
					{
						DevIOScreenMsg (DEVIO_SCR_BLACK, "\n MbxOpen OK <%s>", achApiricName);
						DevIORDLogMsg ("DevioRedundancyClientIdentification", "MbxOpen OK <%s>", achApiricName);

						usError = MbxSend ( achApiricName,
											DEVIO_RID_RD_STOP,
											(PS_DEVIO_RD_ID)pRequest,
											sizeof(S_DEVIO_RD_ID), 
											DEVIO_PRIORITY_HIGHT);

						if (usError)
						{
							DevIOScreenMsg (DEVIO_SCR_RED, "\n ERROR RE Send STOP message %s", achApiricName);
							DevIORDLogMsg ("DevioRedundancyClientIdentification", "ERROR RE Send STOP message %s", achApiricName);
							// en cas de transfert, le semaphore ne sera jamais relache par le stop
							bSemTransfer = FALSE;
						}
					}
					else
					{
						DevIOScreenMsg (DEVIO_SCR_RED, "\n ERROR RE MbxOpen <%s>", achApiricName);
						DevIORDLogMsg ("DevioRedundancyClientIdentification", "ERROR RE MbxOpen <%s>", achApiricName);
					}
				}
			}
			else
			{
				SERVICE_STATUS	sServiceStatus;
				BOOL wait = TRUE;
				sRedundancy.bNoFirstAction = TRUE;

				while (bUseDevIOSvc && wait)
				{
					bUseDevIOSvc = QueryServiceStatus(hSCDevIOSvc, &sServiceStatus);
					if (!bUseDevIOSvc)
						break;

					switch (sServiceStatus.dwCurrentState)
					{
					case SERVICE_CONTINUE_PENDING:
					case SERVICE_PAUSE_PENDING:
					case SERVICE_START_PENDING:
					case SERVICE_STOP_PENDING:
						Sleep(1000);
						break;
					case SERVICE_PAUSED:
					case SERVICE_RUNNING:
						wait = FALSE;
						break;
					case SERVICE_STOPPED:
						DevIORDLogMsg ("DevioRedundancyClientIdentification", "DevIO service already stopped");
						break;
					}

					if (sServiceStatus.dwCurrentState == SERVICE_STOPPED)
						break;
				}

				if (!bUseDevIOSvc)
				{
					if (bUseDevIOSvc)
						DevIORDLogMsg("DevioRedundancyClientIdentification", "Error trying to stop %s service: %lu", sRedundancy.achServiceName, GetLastError());
					DevioRedundancyKillProc ("DevioRedundancyClientIdentification", FALSE);
				}

				if (bUseDevIOSvc && !wait && ControlService(hSCDevIOSvc, SERVICE_CONTROL_STOP, &sServiceStatus))
				{
					DevIORDLogMsg ("DevioRedundancyClientIdentification", "DevIO service stopped");
					DevioRedundancyServiceStatus (hSCDevIOSvc, SERVICE_STOPPED);
				}

				// en cas de transfert le semaphore global ne sera pas liberer lors du Kill
				bSemTransfer = FALSE;
			}

			// serveur arrete
			sRedundancy.bServerStarted = FALSE;
			psDevioRDServer->bRDServerStarted = FALSE;
		}
	
	}

	// en cas de transfert secours -> principal
	if (bSemTransfer)
	{
		// doit attendre la liberation du semaphore global de transfert de base qui aura lieu a la fin d'un arret complet
		DevIORDLogMsg ("DevioRedundancyClientIdentification", "Request global semaphore redundancy DB send");
		{
			DWORD dwEvent = WaitForSingleObject( sRedundancy.hDevIOSendDBRedundancy, SEM_INDEFINITE_WAIT );
			switch(dwEvent)
			{
			case WAIT_FAILED:
				{
					DWORD dw = GetLastError();
					DevIORDLogMsg( "DevioRedundancyClientIdentification", "ERROR WaitForSingleObject %lu", dw );
					usError = (USHORT)dw;
				}
				break;
			case WAIT_OBJECT_0:
				usError = DEVIO_OK;
				break;
			default:
				{
					DevIORDLogMsg( "DevioRedundancyClientIdentification", "ERROR WaitForSingleObject %lu", dwEvent );
					usError = (USHORT)dwEvent;
				}
				break;
			}
		}
	}

	DevIOScreenMsg (DEVIO_SCR_BLACK, "\nClient Identification");
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tServer name :     <%s>", psDevioRDServer->sDevioClientID.achServerName);
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tServer main :     <%s>", psDevioRDServer->sDevioClientID.achHostName);
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tDatabase path :   <%s>", psDevioRDServer->sDevioClientID.achRDDatabase);
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tShared path :     <%s>", psDevioRDServer->sDevioClientID.achSharePath);
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tContext :         <%u>", psDevioRDServer->sDevioTCP.hHandle);
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tZip file time :   <%lu>", pRequest->ulTime);
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tZip file ms :     <%u>", pRequest->usMs);
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tVersion time :    <%ld>", pRequest->lVersionTime);
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tLocal time :      <%ld>", pRequest->lTimeLocal );
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tRemote time :     <%ld>", pRequest->lTimeRemote );

	// si la base principale est + recente que sur le secours (en identification)
	// ou si c'est un transfert de base
	if ((usRid == DEVIO_RID_RD_IDENTITY) && (pRequest->lVersionTime >= 0) ||
		(usRid != DEVIO_RID_RD_IDENTITY))
	{
		// suppression de l'ancienne base (tous les fichiers)

		sprintf (achZFile, "%s_%lu%03u_%s", psDevioRDServer->sDevioClientID.achHostName, pRequest->ulTime, pRequest->usMs, FILE_DB_ZIP);
	
		DevIOScreenMsg (DEVIO_SCR_RED, "\n Context delete: %u", psDevioRDServer->sDevioTCP.hHandle);

		sprintf (achFile, "\\\\%s\\%s\\%s", sRedundancy.achHostName,
											DEVIO_REDUNDANCY_SHARE_NAME,
											achZFile);

		sprintf (achSourceFile, "%s\\%s", psDevioRDServer->sDevioClientID.achSharePath, achZFile);

		dwTickCount = GetTickCount();
		if (MoveFile (achSourceFile, achFile))
		{
			dwTickCount = GetTickCount() - dwTickCount;
			DevIOScreenMsg (DEVIO_SCR_RED, "\nMoveFile OK %s -> %s",
							achSourceFile, achFile);
			DevIORDLogMsg( "DevioRedundancyClientIdentification", "MoveFile OK in %lu ms %s -> %s",
							dwTickCount, achSourceFile, achFile);

			// suppression de l'ancienne base (tous les fichiers)
			dwTickCount = GetTickCount();
			sprintf (achFolder, "%s", psDevioRDServer->sDevioClientID.achRDDatabase);
			DevioRedundancyDeleteFileAllFolder (achFolder, "*.*", FALSE);
			sprintf (achFolder, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_PATH_ARCHIVE_CONTEXT);
			DevioRedundancyDeleteFileAllFolder (achFolder, "*.*", FALSE);
			sprintf (achFolder, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_PATH_PSEUDO);
			DevioRedundancyDeleteFileAllFolder (achFolder, "*.*", FALSE);
			sprintf (achFolder, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, "TimeZone");
			DevioRedundancyDeleteFileAllFolder (achFolder, "*.*", FALSE);
			dwTickCount = GetTickCount() - dwTickCount;
			DevIORDLogMsg( "DevioRedundancyClientIdentification", "Erase DB files in %lu ms %s", dwTickCount, psDevioRDServer->sDevioClientID.achRDDatabase );

			usError = DevioRedundancyFileUNZip( achFile, psDevioRDServer->sDevioClientID.achRDDatabase, pRequest->lTimeLocal );

			if (usError)
			{
				DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR UNZipping file %s -> %s",
								achFile, psDevioRDServer->sDevioClientID.achRDDatabase);
				DevIORDLogMsg ("DevioRedundancyClientIdentification", "ERROR UNZipping file %s -> %s",
								achFile, psDevioRDServer->sDevioClientID.achRDDatabase);
			}
			else
			{
				// suppression du zip
				if (!sRedundancy.bArchiveMainDB)
				{
					if (!DeleteFile (achFile))
					{
						dwError = GetLastError ();
						DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR DeleteFile %s ", achFile);
						DevIORDLogMsg ("DevioRedundancyClientIdentification", "ERROR DeleteFile %lu: %s",
										dwError, achFile);
					}
				}
			}
		}
		else
		{
			// ce n'est pas forcement une erreur: dans le cas d'un empilement des bases sur le principal,
			// seule la derniere compte (le principal a deja supprimer ou est en train de supprimer
			// les bases plus anciennes non encore transferees ni traitees)
			dwError = GetLastError ();

			if ((dwError !=  ERROR_FILE_NOT_FOUND) && (dwError != ERROR_ACCESS_DENIED))
			{
				usError = DEVIO_SYSTEM_ERROR;
				DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR MoveFile %s -> %s",
								achSourceFile, achFile);
				DevIORDLogMsg ("DevioRedundancyClientIdentification", "ERROR MoveFile %lu: %s -> %s",
								dwError,
								achSourceFile, achFile);
			}
			else
			{
				DevIORDLogMsg ("DevioRedundancyClientIdentification", "DataBase ignored %s", achSourceFile);
			}
		}

		DevIOScreenMsg (DEVIO_SCR_RED, "\n Context Unzip: %u", psDevioRDServer->sDevioTCP.hHandle);
	}

	// si identification et base plus recente sur le secours
	if ((usRid == DEVIO_RID_RD_IDENTITY) && (pRequest->lVersionTime < 0))
	{
		// OK pour zip

		// creation d'un zip de la base distante pour rapatriement
		sprintf (achFolder, "\\\\%s\\%s", sRedundancy.achHostName, DEVIO_REDUNDANCY_SHARE_NAME);
		sprintf (achZFile, "%s_%lu%03u_%s",
				psDevioRDServer->sDevioClientID.achHostName, pRequest->ulTime, pRequest->usMs, FILE_DB_ZIP);

		usError = DevioRedundancyFileZip (achFolder, achZFile, psDevioRDServer->sDevioClientID.achRDDatabase, FALSE);
		// refait une tentative
		if (usError)
		{
			DevIORDLogMsg ("DevioRedundancyClientIdentification", "\nERROR Zipping files 1 %s\\*.* -> %s\\%s",
							psDevioRDServer->sDevioClientID.achRDDatabase,
							achFolder, achZFile);
			usError = DevioRedundancyFileZip (achFolder, achZFile, psDevioRDServer->sDevioClientID.achRDDatabase, FALSE);
			if (usError)
			{
				DevIORDLogMsg ("DevioRedundancyClientIdentification", "\nERROR Zipping files 2 %s\\*.* -> %s\\%s",
								psDevioRDServer->sDevioClientID.achRDDatabase,
								achFolder, achZFile);
			}
		}
	}

return (usError);
}


USHORT DevioRedundancyEntityUpdateDescription (PS_DEVIO_RD_SERVER psDevioRDServer, PS_DEVIO_REDUNDANCY_REQUEST psRequest)
{
USHORT	usError = DEVIO_OK;
CHAR	achFile[MAX_PATH + 1];
FILE	*pFile;
INT		iReturn;

	sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DESCRIPTION);

	pFile = fopen (achFile, "r+b");

	if (pFile)
	{
		iReturn = fseek (pFile, DEVIO_LEN_OBJECT_DESCRIPTION * psRequest->sDico.ulObjectNumber, SEEK_SET);

		if (iReturn == 0)
		{
			// ecriture a la position retenue
			fwrite (&psRequest->achDescription, DEVIO_LEN_OBJECT_DESCRIPTION, 1, pFile);
		}
		else
		{
			// erreur positionnement fichier
			usError = DEVIO_SYSTEM_ERROR;
		}

		// fermeture fichier
		fclose (pFile);
	}
	else
	{
		usError = DEVIO_SYSTEM_ERROR;
	}

return (usError);
}


USHORT DevioRedundancyEntityUpdateDico (PS_DEVIO_RD_SERVER psDevioRDServer, PS_DEVIO_REDUNDANCY_REQUEST psRequest)
{
USHORT	usError = DEVIO_OK;
CHAR	achFile[MAX_PATH + 1];
FILE	*pFile;
INT		iReturn;

	sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DICTIONNARY);

	pFile = fopen (achFile, "r+b");

	if (pFile)
	{
		iReturn = fseek (pFile, sizeof(_DEVIO_RECORD_DICTIONNARY) * psRequest->sDico.ulObjectNumber, SEEK_SET);

		if (iReturn == 0)
		{
			// ecriture a la position retenue
			fwrite (&psRequest->sDico, sizeof(_DEVIO_RECORD_DICTIONNARY), 1, pFile);
		}
		else
		{
			// erreur positionnement fichier
			usError = DEVIO_SYSTEM_ERROR;
		}

		// fermeture fichier
		fclose (pFile);
	}
	else
	{
		usError = DEVIO_SYSTEM_ERROR;
	}

return (usError);
}


USHORT DevioRedundancyEntityUpdateLinkHistorical (PS_DEVIO_RD_SERVER psDevioRDServer, PS_DEVIO_REDUNDANCY_REQUEST psRequest)
{
USHORT	usError = DEVIO_OK;
CHAR	achFile[MAX_PATH + 1];
FILE	*pFile;
INT		iReturn;
PCHAR	pcData;
_PDEVIO_OBJECTHISTO_LINK		psLinkHisto;

	sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_HISTOLINK);

	// selon le cas
	psLinkHisto = (_PDEVIO_OBJECTHISTO_LINK)psRequest->pEntityStruct;

	if (psLinkHisto->ulHistoNumber == DEVIO_UNSIGNIFIANT)
	{
		pcData = DevIOMemAlloc (psRequest->sDico.hObjectHandle * sizeof(_DEVIO_OBJECTHISTO_LINK));

		if (pcData)
		{
			// tronquer la fin du fichier
			pFile = fopen (achFile, "rb");

			if (pFile)
			{
				fseek (pFile, sizeof(_DEVIO_OBJECTHISTO_LINK) * psRequest->sDico.hObjectHandle, SEEK_SET);
				SetEndOfFile (pFile);
				fclose (pFile);
			}
			else
			{
				usError = DEVIO_SYSTEM_ERROR;
			}

			DevIOMemFree (pcData);
		}
		else
		{
			usError = DEVIO_SYSTEM_ERROR;
		}

	}
	else
	{
		if (psRequest->sDico.hObjectHandle == DEVIO_NO_HANDLE)
		{
			// suppression complete du fichier
			pFile = fopen (achFile, "wb");
			if (pFile)
			{
				fclose (pFile);
			}
			else
			{
				usError = DEVIO_SYSTEM_ERROR;
			}

		}
		else
		{
			if (DevioRedundancyCreateFileFirst (achFile))
			{
				pFile = fopen (achFile, "r+b");

				if (pFile)
				{
					iReturn = fseek (pFile, sizeof(_DEVIO_OBJECTHISTO_LINK) * psRequest->sDico.ulObjectNumber, SEEK_SET);

					if (iReturn == 0)
					{
						// ecriture a la position retenue
						fwrite (psRequest->pEntityStruct, 1, sizeof(_DEVIO_OBJECTHISTO_LINK), pFile);
					}
					else
					{
						// erreur positionnement fichier
						usError = DEVIO_SYSTEM_ERROR;
					}

					fclose (pFile);
				}
				else
				{
					usError = DEVIO_SYSTEM_ERROR;
				}
			}
			else
			{
				usError = DEVIO_SYSTEM_ERROR;
			}
		}
	}

return (usError);
}


USHORT DevioRedundancyEntityUpdateAlarmInstance( PS_DEVIO_RD_SERVER psDevioRDServer, PS_DEVIO_REDUNDANCY_REQUEST psRequest )
{
USHORT usError = DEVIO_OK;
CHAR achFile[MAX_PATH + 1];
FILE *pFile;
INT iReturn;
_PDEVIO_ALARM_DATA_INSTANCE psInstance;

	sprintf( achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_ALARM_INSTANCE );

	psInstance = (_PDEVIO_ALARM_DATA_INSTANCE)psRequest->pEntityStruct;

	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nNum Alarm %u", psInstance->usNumAlarm );
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nNum Instance %u", psInstance->usNumInstance );
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nState Alarm %u", psInstance->usState );
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nIndex %u", psRequest->sDico.ulObjectNumber );

	if( DevioRedundancyCreateFileFirst( achFile ))
	{
		pFile = fopen( achFile, "r+b" );
		if( pFile )
		{
			iReturn = fseek( pFile, sizeof( _DEVIO_ALARM_DATA_INSTANCE ) * psRequest->sDico.ulObjectNumber, SEEK_SET );
			if( iReturn == 0 )
				// ecriture a la position retenue
				fwrite( psRequest->pEntityStruct, 1, sizeof( _DEVIO_ALARM_DATA_INSTANCE ), pFile );
			else
				// erreur positionnement fichier
				usError = DEVIO_SYSTEM_ERROR;

			fclose( pFile );
		}
		else
			usError = DEVIO_SYSTEM_ERROR;
	}
	else
		usError = DEVIO_SYSTEM_ERROR;


return( usError );
}

USHORT DevioRedundancyEntityUpdateFile (PS_DEVIO_RD_SERVER psDevioRDServer, PS_DEVIO_REDUNDANCY_REQUEST psRequest, USHORT usRid)
{
USHORT	usError = DEVIO_OK;
CHAR	achFile[MAX_PATH + 1];
FILE	*pFile;
INT		iReturn;
USHORT	usSize = 0;
BOOL	bDico = TRUE;

	switch (psRequest->sDico.usObjectType)
	{
	case DEVIO_CHANNEL_INTERFACE:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_CHANNEL_INTERFACE);
		usSize = sizeof(_DEVIO_CHANNEL_INTERFACE);
		break;
	case DEVIO_CHANNEL_PARAMETERS:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_CHANNEL_PARAMETERS);
		usSize = sizeof(_DEVIO_CHANNEL_PARAMETERS);
		break;
	case DEVIO_BOARD:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_BOARD);
		usSize = sizeof(_DEVIO_BOARD);
		break;
	case DEVIO_CHANNEL:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_CHANNEL);
		usSize = sizeof(_DEVIO_CHANNEL);
		break;
	case DEVIO_EQUIPMENT_INTERFACE:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_EQUIPMENT_INTERFACE);
		usSize = sizeof(_DEVIO_EQUIPMENT_INTERFACE);
		break;
	case DEVIO_EQUIPMENT:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_EQUIPMENT);
		usSize = sizeof(_DEVIO_EQUIPMENT);
		break;
	case DEVIO_BLOC:
		sprintf(achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_BLOCK);
		usSize = sizeof(_DEVIO_BLOC);
		break;
	case DEVIO_DATA_BOOL:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_BOOL);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_BYTE:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_BYTE);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_UCHAR:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_UCHAR);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_CHAR:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_CHAR);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_USHORT:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_USHORT);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_SHORT:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_SHORT);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_UINT:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_UINT);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_INT:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_INT);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_ULONG:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_ULONG);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_LONG:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_LONG);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_FLOAT:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_FLOAT);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_DOUBLE:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_DOUBLE);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_ARRAY:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_ARRAY);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_STRUCTURE:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_STRUCTURE);
		//usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_STRING:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_STRING);
		usSize = sizeof(_DEVIO_DATA);
		break;
	case DEVIO_DATA_DAY_TIME:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_DAY_TIME);
		usSize = sizeof(_DEVIO_DAY_TIME_DATA);
		break;
	case DEVIO_DATA_HISTORICAL:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_HISTORICAL);
		usSize = sizeof(_DEVIO_HISTORICAL_DATA);
		break;
	case DEVIO_DATA_FILE:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_FILE);
		usSize = sizeof(_DEVIO_FILE_DATA);
		break;
	case DEVIO_DATA_PHYSICAL:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_PHYSICAL);
		usSize = sizeof(_DEVIO_PHYSICAL_DATA);
		break;
	case DEVIO_DATA_LOGICAL:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_LOGICAL);
		usSize = sizeof(_DEVIO_LOGICAL_DATA);
		break;
	case DEVIO_DATA_ALARM:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_ALARM);
		usSize = sizeof(_DEVIO_ALARM_DATA);
		break;
	case DEVIO_DATA_COUNTER:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_COUNTER);
		usSize = sizeof(_DEVIO_COUNTERS_DATA);
		break;
	case DEVIO_DATA_CHRONOMETER:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_DATA_CHRONOMETER);
		usSize = sizeof(_DEVIO_CHRONOMETERS_DATA);
		break;
	case DEVIO_TASK:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_TASK);
		usSize = sizeof(_DEVIO_TASK);
		break;
	case DEVIO_GROUP:
		sprintf (achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_GROUP);
		usSize = sizeof(_DEVIO_GROUP);
		break;
	case DEVIO_LINK_HISTORICAL:
		// cas particulier
		usError = DevioRedundancyEntityUpdateLinkHistorical (psDevioRDServer, psRequest);
		usSize = 0;
		bDico = FALSE;
		break;
	case DEVIO_INSTANCE_ALARM:
		// cas particulier
		usError = DevioRedundancyEntityUpdateAlarmInstance( psDevioRDServer, psRequest );
		usSize = 0;
		bDico = FALSE;
		break;
	default:
		bDico = FALSE;
		usSize = 0;
		break;
	}

	if (usSize)
	{
		if (DevioRedundancyCreateFileFirst (achFile))
		{
			pFile = fopen (achFile, "r+b");
			
			if (pFile)
			{
				iReturn = fseek (pFile, usSize * psRequest->sDico.ulObjectNumber, SEEK_SET);

				if (iReturn == 0)
				{
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n Updating file %s (%hu) index %hu (handle %lu) size %hu position %lu",
													achFile,
													psRequest->sDico.usObjectType,
													psRequest->sDico.ulObjectNumber,
													psRequest->sDico.hObjectHandle,
													usSize,
													usSize * psRequest->sDico.ulObjectNumber);

					// ecriture a la position retenue
					fwrite (psRequest->pEntityStruct, 1, usSize, pFile);
				}
				else
				{
					// erreur positionnement fichier
					usError = DEVIO_SYSTEM_ERROR;
				}

				// fermeture fichier
				fclose (pFile);
			}
			else
			{
				usError = DEVIO_SYSTEM_ERROR;
			}
		}
		else
		{
			usError = DEVIO_SYSTEM_ERROR;
		}
	}

	// si m a j de valeurs: ne copie que la structure de l'entite
	if ((bDico == TRUE) && (usRid == DEVIO_RID_RD_ENTITY))
	{
		DevioRedundancyEntityUpdateDico (psDevioRDServer, psRequest);
		DevioRedundancyEntityUpdateDescription (psDevioRDServer, psRequest);
	}

return (usError);
}

USHORT DevioRedundancyEntityUpdate (PS_DEVIO_RD_SERVER psDevioRDServer, PBYTE pRequest, USHORT usLength, USHORT usRid)
{
USHORT	usError = DEVIO_OK;
PS_DEVIO_REDUNDANCY_REQUEST psRequest;

	psRequest = (PS_DEVIO_REDUNDANCY_REQUEST)DevIOMemAlloc (usLength);

	if (psRequest)
	{
		memset (psRequest, 0, usLength);

		// copie de l'entete
		memcpy (psRequest, pRequest, sizeof(S_DEVIO_REDUNDANCY_REQUEST));

		// positionnement du pointeur
		psRequest->pEntityStruct = (PBYTE)psRequest + sizeof(S_DEVIO_REDUNDANCY_REQUEST);

		// copie des donnees
		memcpy (psRequest->pEntityStruct,
				&pRequest[sizeof(S_DEVIO_REDUNDANCY_REQUEST)],
				psRequest->usSizeOfStruct);

		// update du fichier binaire
		usError = DevioRedundancyEntityUpdateFile (psDevioRDServer, psRequest, usRid);

		DevIOMemFree( (PCHAR)psRequest );
	}
	else
	{
		usError = DEVIO_SYSTEM_ERROR;
	}

return (usError);
}


USHORT DevioRedundancyReqAnalyse (PS_DEVIO_RD_SERVER psDevioRDServer, USHORT usRid, PVOID pRequest, USHORT usLength)
{
USHORT	usError = DEVIO_OK;
//CHAR	achApiricName[LENMNEMO + 1];
USHORT	usLocal;

	usLocal = psDevioRDServer->sDevioTCP.hHandle;

	DevIOScreenMsg (DEVIO_SCR_BLACK, "\n Message analysis context %hu (local %hu) size %hu", psDevioRDServer->sDevioTCP.hHandle, usLocal, usLength);

	switch (usRid)
	{
	case DEVIO_RID_RD_IDENTITY:
		// requete d'identification
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\n Receive identification request");

		DevioRedundancyClientIdentification (psDevioRDServer, (PS_DEVIO_RD_ID)pRequest, usRid);
			
		break;

	case DEVIO_RID_STOP:
		// requete d'arret du serveur principal: on ne reprend pas la main
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\n Receive stop request");
		// une deconnection va suivre donc indique de ne pas prendre la main
		psDevioRDServer->bMainServerStop = TRUE;
		break;

	case DEVIO_RID_RD_DATABASE:
		// requete de mise a jour de la configuration
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\n Receive update database request");
		// effectue le meme traitement que lors d'une identification (en termes de fichiers)
		((PS_DEVIO_RD_ID)pRequest)->lVersionTime = 0;
		DevioRedundancyClientIdentification (psDevioRDServer, (PS_DEVIO_RD_ID)pRequest, usRid);
		break;

	case DEVIO_RID_RD_ENTITY:
	case DEVIO_RID_RD_REALTIME:
		DevioRedundancyEntityUpdate (psDevioRDServer, pRequest, usLength ,usRid);
		break;

	default:
		break;
	}

	DevIOScreenMsg (DEVIO_SCR_BLACK, "\nEnd of request analysis context %hu (local %hu)", psDevioRDServer->sDevioTCP.hHandle, usLocal);

return (usError);
}


BOOL DevioRedundancySearchInRegistry (PSZ pszServerName, PSZ pszCle, PSZ pszValue)
{
HKEY	hKeyHandle;
DWORD   dwTaille;
BOOL	bParam=FALSE;
LONG    lRet;
CHAR	szPath[MAX_PATH + 1];
CHAR	szData[DEVIOLEN_REGISTRY_ARG + 1];

	// on recherche une clé derrière la clé DEVIO\"serveurX"
	sprintf (szPath,"SOFTWARE\\TECHNILOG\\DEVIOParameters\\%s",pszServerName);

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
						szPath,
						0,
						KEY_QUERY_VALUE,
						&hKeyHandle);

	if(lRet == ERROR_SUCCESS)
	{
		// Initialisation de la taille du buffer.
		dwTaille = sizeof(szData);

		// recup le chemin de base
		lRet = RegQueryValueEx (hKeyHandle,
								pszCle,
								NULL,
								NULL,
								szData,
								&dwTaille);

		// si succes de recup 	
		if (lRet == ERROR_SUCCESS)
		{
			bParam = TRUE;
			strcpy (pszValue, szData);
		}
		else
		{
			bParam = FALSE;
		}
		// Fermer la clé.
		RegCloseKey(hKeyHandle);
	}
	else
	{
		bParam = FALSE;
	}

return (bParam);
}


BOOL DevioRedundancySetInRegistry (PSZ pszPathKey, PSZ pszCle, PSZ pszValue)
{
BOOL bResult = FALSE;
LONG     lRetour;
HKEY     hHandleCle,hHandleCleData;
ULONG    ulDisposition;
USHORT   usRet = SECURE_NOT_OK;
//CHAR     acPath[MAX_PATH+1];

	// ouverture de la sous clé dans la registry
	lRetour = RegOpenKeyEx ( SECURE_REG_CLE,
							 "SOFTWARE\\TECHNILOG\\",
							 0,
							 KEY_CREATE_SUB_KEY,
							 &hHandleCle);

	if (lRetour == ERROR_SUCCESS)
	{
		// Création d'une autre sous clé correspondant au server et à la clé
		// (si la sous clé existe déjà, ça revient à une simple ouverture)

		lRetour = RegCreateKeyEx ( hHandleCle,
								   pszPathKey,
								   0,
								   NULL,
								   REG_OPTION_NON_VOLATILE,
								   KEY_SET_VALUE | KEY_QUERY_VALUE,
								   NULL,
								   &hHandleCleData,
								   &ulDisposition);

		if (lRetour == ERROR_SUCCESS)
		{
			// la sous clé correspondant au produit est ouverte

			// on y met la clé (logicielle)
			lRetour = RegSetValueEx ( hHandleCleData,
									  pszCle,
								      0,
									  REG_SZ,
									  pszValue,
									  (DWORD)(strlen(pszValue)+1));
			if (lRetour == ERROR_SUCCESS)
			{
				bResult = TRUE ;
				DevIOScreenMsg (DEVIO_SCR_BLACK,"\nSuccess write Reg key <%s> in <%s>", pszValue, pszPathKey);
			}
			else
			{
				DevIOScreenMsg (DEVIO_SCR_RED,"\nError write Reg key <%s> in <%s>", pszValue, pszPathKey);
			}
	
			RegCloseKey (hHandleCleData);
		}
		else
		{
			DevIOScreenMsg (DEVIO_SCR_RED,"\nError open Reg key !! <%s>", pszPathKey);
		}

		RegCloseKey (hHandleCle);
	}
	else
	{
		DevIOScreenMsg (DEVIO_SCR_RED,"\nError open Reg key !! <%s>", "SOFTWARE\\TECHNILOG\\");
	}


return(bResult);
}


USHORT DevioRedundancyServerStart (PS_DEVIO_RD_SERVER psDevioRDServer)
{
USHORT	usError = DEVIO_OK;
CHAR	achArguments[DEVIOLEN_REGISTRY_ARG + MAX_PATH + 1];
CHAR	achProcess[MAX_PATH + 1];
HANDLE	hWntHandle;
SERVICE_STATUS sServiceStatus;
CHAR	achPathKey[MAX_PATH + 1];
CHAR	achPathMib[MAX_PATH + 1];
DWORD	dwError;
CHAR achFile[MAX_PATH + 1];
FILE *pFile;

	// on positionne nous meme les valeurs dans la base de registres
	// et on indique au serveur de ne pas le faire 
	// car on lui en fournit des supplementaires a ne pas memoriser
	// (surtout pour ne pas relancer un module de redondance sur le secours
	// car il secourre peut etre d'autres serveurs principaux)

	// chemin de la cle de la base de registres
	sprintf (achPathKey, "DevIOParameters\\%s", psDevioRDServer->sDevioClientID.achServerName);

	DevioRedundancySetInRegistry (achPathKey,
								  "ARGUMENTS",
								  psDevioRDServer->sDevioClientID.achArguments);

	DevioRedundancySetInRegistry (achPathKey,
								  "PATH_BASE",
								  psDevioRDServer->sDevioClientID.achRDDatabase);

	sprintf (achArguments, "-NORECREG -RDS %hu %s",
							DEVIO_RD_CANCEL,
							psDevioRDServer->sDevioClientID.achArguments);

	// pour SNMP, verif si la fois precedente, c'etait pas deja cette base
	// pour eviter un arret/redemarrage inutile du service
	if (sRedundancy.bSNMP)
	{
		DevIORDLogMsg ("DevioRedundancyServerStart", "SNMP service asked");
		if (_stricmp (psDevioRDServer->sDevioClientID.achRDDatabase, sRedundancy.achLocalDatabase))
		{
			// demande d'arret du service
			if ( ControlService (hSCSnmpService, SERVICE_CONTROL_STOP, &sServiceStatus) )
			{
				DevIORDLogMsg ("DevioRedundancyServerStart", "Waiting SNMP service stopped");				// sttente de l'arret si demande en cours
				if (DevioRedundancyServiceStatus (hSCSnmpService, SERVICE_STOPPED) == SERVICE_STOPPED)
				{
					// sttente de l'arret si demande en cours
					// changement dynamique de cle SNMP
					sprintf (achPathMib, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, SNMP_MIB_FILE);
					DevioRedundancySetInRegistry (SNMP_REG_KEY_PATH,
												  SNMP_REG_KEY_VALUE,
												  achPathMib);

					DevIORDLogMsg ("DevioRedundancyServerStart", "SNMP service stopped");

					// redemarrer le service
					if (StartService (hSCSnmpService, 0 ,NULL ))
					{
						if (DevioRedundancyServiceStatus (hSCSnmpService, SERVICE_RUNNING) != SERVICE_RUNNING)
						{
							DevIOScreenMsg (DEVIO_SCR_RED, "\nStart SNMP service error");
							DevIORDLogMsg ("DevioRedundancyServerStart", "Start SNMP service error");
						}
					}
					else
					{
						dwError = GetLastError ();
						DevIOScreenMsg (DEVIO_SCR_RED, "\nStart SNMP service error %lu", dwError);
						DevIORDLogMsg ("DevioRedundancyServerStart", "Start SNMP service error %lu", dwError);
					}
				}
				else
				{
					DevIORDLogMsg ("DevioRedundancyServerStart", "Error waiting SNMP service stopped");				// sttente de l'arret si demande en cours
				}
			}
			else
			{
				dwError = GetLastError ();
				DevIOScreenMsg (DEVIO_SCR_RED, "\nStop SNMP service error %lu", dwError);
				DevIORDLogMsg ("DevioRedundancyServerStart", "Stop SNMP service error %lu", dwError);
			}
		}
		else
		{
			DevIORDLogMsg ("DevioRedundancyServerStart", "SNMP service: no changes to do");
		}
	}
	else
	{
		DevIORDLogMsg ("DevioRedundancyServerStart", "No SNMP service asked");
	}

	if ( bUseDevIOSvc && StartService( hSCDevIOSvc, 0, 0) )
	{
		DevIORDLogMsg ("DevioRedundancyServerStart", "DevIO service Start ...");
		psDevioRDServer->bRDServerStarted = TRUE;
	}
	else
	{
		if (bUseDevIOSvc)
			DevIORDLogMsg("DevioRedundancyServerStart", "Error trying to start %s service: %lu", sRedundancy.achServiceName, GetLastError());

		// faire confiance au PATH
		sprintf (achProcess, "%s", DEVIO_SERVER_EXE);

		// on charge le module en mémoire
		// le fichier d'horodatage est il present (indique qu'un dezippage est alle jusqu'au bout)
		sprintf( achFile, "%s\\%s", psDevioRDServer->sDevioClientID.achRDDatabase, DEVIO_DB_FILE_VERSION );
		pFile = fopen( achFile, "rt" );
		if( pFile )
		{
			DevIORDLogMsg ("DevioRedundancyServerStart", "DevIO Start ...");
			fclose( pFile );
			psDevioRDServer->bRDServerStarted = DevIOLoadProcess (achProcess, achArguments, TRUE, &hWntHandle);
		}
		else
		{
			DevIORDLogMsg ("DevioRedundancyServerStart", "DevIO cannot Start: integrity DB not OK");
			psDevioRDServer->bRDServerStarted = FALSE;
		}
	}

	if (!psDevioRDServer->bRDServerStarted)
	{
		usError = DEVIO_SYSTEM_ERROR;
	}
	else
	{
		// memo globale
		sRedundancy.bServerStarted = TRUE;
		strcpy (sRedundancy.achLocalDatabase, psDevioRDServer->sDevioClientID.achRDDatabase);
	}

return (usError);
}


USHORT DevioRedundancyClientReStart ()
{
USHORT	usError = DEVIO_OK;
CHAR	achArguments[DEVIOLEN_REGISTRY_ARG + MAX_PATH + 1];
CHAR	achProcess[MAX_PATH + 1];
HANDLE	hWntHandle;
BOOL	bSuccess;

	// on indique au serveur de ne pas positionner les valeurs dans la base de registres
	// (surtout pour ne pas relancer un module de redondance)

	sprintf (achArguments, "-NORECREG %s",
							sDevioRDClient.sDevioClientID.achArguments);

	// faire confiance au PATH
	sprintf (achProcess, "%s", DEVIO_SERVER_EXE);

	// on charge le module en mémoire
	DevIORDLogMsg ("DevioRedundancyClientReStart", "DevIO ReStart ... %s", achArguments);
	bSuccess = DevIOLoadProcess (achProcess, achArguments, TRUE, &hWntHandle);

	if (bSuccess)
	{
		// memo globale
		sRedundancy.bServerStarted = TRUE;
	}
	else
	{
		usError = DEVIO_SYSTEM_ERROR;
	}


return (usError);
}


USHORT DevioRedundancyClientFree( USHORT usHandle, BOOL bNoRescue )
{
USHORT	usError = DEVIO_SYSTEM_ERROR;
USHORT	usIndex;
BOOL	bStart = TRUE;

	
	DevIORDLogMsg ("DevioRedundancyClientFree","Disconnection client index %u (%u/%u) %s", usHandle, usHandle + 1 , sRedundancy.usNumberClient, psDevioRDServer[usHandle].sDevioClientID.achServerName);
	
	if( !bNoRescue )
	{
		if (usHandle < sRedundancy.usNumberClient)
		{
			psDevioRDServer[usHandle].sDevioTCP.skSocketService = 0L;
			DevIOScreenMsg (DEVIO_SCR_RED,"\nDISCONNECTION !! <%s>", psDevioRDServer[usHandle].sDevioClientID.achServerName);
			
			// si c'est une deconnexion anormale, on lance le serveur sur le secours
			// et seulement s'il y en a pas deja 1
			// (celui qui a lance le module et dont le client n'est pas connecte
			// ou un des autres clients qui se serait deconnecte)

			if( WaitForSingleObject( sRedundancy.hMutexDevioStart, INFINITE ) != WAIT_FAILED )
			{
				if (!sRedundancy.bServerStarted)
				{
					if (!psDevioRDServer[usHandle].bMainServerStop)
					{
						for (usIndex = 0; usIndex < sRedundancy.usNumberClient && bStart == TRUE; usIndex++)
						{
							if (psDevioRDServer[usIndex].bRDServerStarted)
							{
								DevIOScreenMsg (DEVIO_SCR_RED,"\nOne server already started !! <%s>", psDevioRDServer[usIndex].sDevioClientID.achRDDatabase);
								DevIORDLogMsg( "DevioRedundancyClientFree", "No start: one server already started !! <%s>", psDevioRDServer[usIndex].sDevioClientID.achRDDatabase);
								bStart = FALSE;
							}
						}

						if (bStart == TRUE)
						{
							DevioRedundancyServerStart (&psDevioRDServer[usHandle]);
						}
					}
					else
						DevIORDLogMsg( "DevioRedundancyClientFree", "No start: normal stop of main server" );
				}
				else
				{
					if( !psDevioRDServer[usHandle].bMainServerStop )
					{
						DevIOScreenMsg (DEVIO_SCR_RED,"\nOne server already started !! <%s>", sRedundancy.achLocalDatabase);
						DevIORDLogMsg ("DevioRedundancyClientFree","One server already started !! <%s>", sRedundancy.achLocalDatabase);
					}
					else
						DevIORDLogMsg( "DevioRedundancyClientFree", "No start: normal stop of main server" );
				}

				strcpy (psDevioRDServer[usHandle].sDevioClientID.achServerName, "");

				usError = DEVIO_OK;

				ReleaseMutex( sRedundancy.hMutexDevioStart );
			}
		}
	}
	else
		DevIORDLogMsg( "DevioRedundancyClientFree", "No start: new connection for this client (index %u)", usHandle );

return (usError);
}


DWORD WINAPI ThreadDevIOReceiveRequestTCPIP (PS_DEVIO_TCP psDevioTCP)
{
INT		iNbCar =0;
ULONG   ulLengthPDUHorsRequeteDevio, ulLenRequest;
USHORT  usErreur = DEVIO_OK ;
USHORT  usRid, usPriority,usCRC16;
PSZ		pszICIEName,pszNameEnd;
ULONG   ulLenProcess;
BOOL	bRequestOK;
BOOL	bNoRescue = FALSE;

	DevIOScreenMsg (DEVIO_SCR_BLACK, "\nReception Thread OK %hu", psDevioTCP->hHandle);

	// les requêtes sont du type 
	//0 1 2   3	4 5 6   7  		 67 68 69   70	 71						  7	+ ulLenNameRidProrityHeaderRequest 
	//<start><ulLenPDU><ICIEName><RID><PRIORITY><sSrvHeader><sSrvRequest><CRC16>

	ulLengthPDUHorsRequeteDevio = (ULONG)strlen(DEVIO_REQUEST_TCPIP_START)				// le start
							+ sizeof(ULONG)						// la longueur
							+ DEVIO_NAME_LAYER					// le nom de la source
							+ sizeof(USHORT)					// le RID
							+ sizeof(USHORT)					// la prioritée..
							+ sizeof(USHORT)  	;				// au moins un CRC16

	psDevioTCP->ulCmpByteRequest = 0L;

	// se placer en attente de requêtes
	do{
		bRequestOK = FALSE ;

		// Fonction bloquante de reception
		iNbCar = recv(psDevioTCP->skSocketService,
						&(psDevioTCP->abyRequest[psDevioTCP->ulCmpByteRequest]),
							sizeof(psDevioTCP->abyRequest)-psDevioTCP->ulCmpByteRequest,
							NO_FLAGS_SET);

		if( !psDevioTCP->bExitThreadRecv )
		{
			DevIOScreenMsg (DEVIO_SCR_BLACK, "\n Receive %d Car Context %hu socket %lu", iNbCar, psDevioTCP->hHandle, psDevioTCP->skSocketService );
				
			// si pas d erreur de reception socket et des caractères reçus
			if((iNbCar !=0) && (iNbCar != SOCKET_ERROR))
			{
				psDevioTCP->ulCmpByteRequest += (ULONG)iNbCar;

				// on a un début potentiel de request..: on vérifie si on recoit un PDU
				// complet et sinon on amorce un timeout caractère pour le contrôle de flux


				//	
				do{
					bRequestOK = FALSE ;
					
					if( psDevioTCP->ulCmpByteRequest >= ulLengthPDUHorsRequeteDevio )
					{
						// caractères d'entete ?
						if( _strnicmp(psDevioTCP->abyRequest,
									DEVIO_REQUEST_TCPIP_START,
									strlen(DEVIO_REQUEST_TCPIP_START) ) == 0 )
						{
							ulLenRequest	= *((PULONG)(&(psDevioTCP->abyRequest[OFFSET_PDU_LEN])));

							// on a au moins en taille un début, un header, la longeur, un CRC...
							// a-t-on une requête complète ?
							if(psDevioTCP->ulCmpByteRequest >= (strlen(DEVIO_REQUEST_TCPIP_START) +
													+ sizeof(ULONG)	+ ulLenRequest + sizeof(USHORT)))
							{
								// on a à priori reçu une requête entière 
								usRid			= *((PUSHORT)(&(psDevioTCP->abyRequest[OFFSET_RID])));
								usPriority		= *((PUSHORT)(&(psDevioTCP->abyRequest[OFFSET_PRIORITY])));
								pszICIEName     = &psDevioTCP->abyRequest[OFFSET_ICIE_NAME];
								
								pszNameEnd = strchr(pszICIEName,0);

								if(pszNameEnd)
								{
									usCRC16 = CRC16(&psDevioTCP->abyRequest[OFFSET_ICIE_NAME],ulLenRequest);

									if( (usCRC16 / 256) == psDevioTCP->abyRequest[OFFSET_ICIE_NAME + ulLenRequest])
									{
										if( (usCRC16 % 256) == psDevioTCP->abyRequest[OFFSET_ICIE_NAME + ulLenRequest + 1])
										{
											// le CRC est bon.
											// DevIOReqSetPointers(usRid, (PDEVIO_SRV_HEADER)&psDevioTCP->abyRequest[ulLengthPDUHorsRequeteDevio-sizeof(USHORT)]);

											DevIOScreenReq (DEVIO_RESPONSE, usRid, (PDEVIO_SRV_HEADER)&psDevioTCP->abyRequest[ulLengthPDUHorsRequeteDevio-sizeof(USHORT)]);
											
											DevIOScreenMsg (DEVIO_SCR_BLACK,
															"\n Send for local server <%s> : Source %s Rid =%u Priority %u usLength %u context %hu",
															sRedundancy.sDevioMainRD.achServerName,
															pszICIEName,usRid,usPriority,ulLenRequest,
															psDevioTCP->hHandle);			

											// On traite la Requête issue du serveur distant
											/*usErreur =*/ DevioRedundancyReqAnalyse (&psDevioRDServer[psDevioTCP->hHandle],
																				  usRid,
																				  &psDevioTCP->abyRequest[ulLengthPDUHorsRequeteDevio-sizeof(USHORT)],
																				  (USHORT)(ulLenRequest - DEVIO_NAME_LAYER - (2 * sizeof(USHORT))));

											DevIOScreenMsg(DEVIO_SCR_BLACK,
													"\n Send for local server <%s> error: %u, context %hu",
													sRedundancy.sDevioMainRD.achServerName,
													usErreur,
													psDevioTCP->hHandle);
											

											bRequestOK = TRUE ;

											// on recale...
											ulLenProcess= (ULONG)strlen(DEVIO_REQUEST_TCPIP_START) +
														+ sizeof(ULONG)	+ ulLenRequest + sizeof(USHORT) ;

											if( ulLenProcess <= psDevioTCP->ulCmpByteRequest )
											{
												psDevioTCP->ulCmpByteRequest -= ulLenProcess ;

												DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Size to move %lu %d, context %hu",
																psDevioTCP->ulCmpByteRequest, (LONG)psDevioTCP->ulCmpByteRequest, psDevioTCP->hHandle );

												if (psDevioTCP->ulCmpByteRequest >= 0)
												{
													DevIOScreenMsg( DEVIO_SCR_BLACK,
														"\n Move data cmp %lu, context %hu",psDevioTCP->ulCmpByteRequest, psDevioTCP->hHandle);			

													memmove( psDevioTCP->abyRequest,
															 &psDevioTCP->abyRequest[ulLenProcess],
															 psDevioTCP->ulCmpByteRequest );

													DevIOScreenMsg(DEVIO_SCR_BLACK,	"\n Move done !!");			

												}
												else
												{
													DevIOScreenMsg (DEVIO_SCR_RED, "\n ERROR Move data cmp %lu %d, context %hu",
																					psDevioTCP->ulCmpByteRequest,
																					(LONG)psDevioTCP->ulCmpByteRequest,
																					psDevioTCP->hHandle);
													
												}
											}
											else
											{
												DevIOScreenMsg( DEVIO_SCR_RED, "\n Size to move data ERROR %lu -%d, context %hu: request canceled",
																psDevioTCP->ulCmpByteRequest, ulLenProcess, psDevioTCP->hHandle );
												DevIORDLogMsg( "ThreadDevIOReceiveRequestTCPIP", "Size to move data ERROR %lu -%d, context %hu: request canceled",
																psDevioTCP->ulCmpByteRequest, ulLenProcess, psDevioTCP->hHandle );
												psDevioTCP->ulCmpByteRequest = 0;
											}
										}
									}
								}
								else
								{
									psDevioTCP->ulCmpByteRequest = 0 ;
								}
							} 
						}
						else
						{
							psDevioTCP->ulCmpByteRequest = 0 ;
						}
					}
				
				// il peut y avoir plusiurs requêtes bout à bout ...	
				}while(psDevioTCP->ulCmpByteRequest && bRequestOK );
			}
			else
			{
				shutdown(psDevioTCP->skSocketService, SD_BOTH);
				closesocket(psDevioTCP->skSocketService);
				psDevioTCP->skSocketService = INVALID_SOCKET;

				DevIOScreenMsg(DEVIO_SCR_RED,"\n HOST DEVIO DISCONNECTION ON RECEIVE !! ");
				// iNbCar vaut d'abord 0 puis -1 => eviter 1 boucle
				iNbCar = SOCKET_ERROR;
			}
		}
		else
		{
			// pas de bascule car c'est une nouvelle connexion du meme client qui a entrainer la deconnexion
			// par fermeture de socket volontaire pour prendre en compte la nouvelle socket
			psDevioTCP->skSocketService = INVALID_SOCKET;
			bNoRescue = TRUE;
		}

	}while(( iNbCar != SOCKET_ERROR ) && !usErreur );

	psDevioTCP->bExitThreadRecv = FALSE;

	// liberation du client (sur le serveur)
	if (sRedundancy.bBackupServer)
	{
		DevioRedundancyClientFree( psDevioTCP->hHandle, bNoRescue );
	}
	else
	{
		psDevioTCP->skSocketService = 0L;
		DevIOScreenMsg (DEVIO_SCR_RED,"\nDISCONNECTION Client !! ");
		//plus de connexion ni de redondance
		psDevioTCP->bConnected = FALSE;
		sDevioRDClient.bRedundancy = FALSE;
	}

	return 0;
}


USHORT DevioConnectServerRedund (PS_DEVIO_RD_CLIENT psDevioRDClient)
{
BOOL		bFound = FALSE;
INT			iErreur;
USHORT      usErreur=DEVIO_OK;
SOCKADDR_IN sinAdresseSocket;		// Adresse de la socket destinataire 
PHOSTENT	pheAdresseServeur;		// structure de paramètres lus dans le fichiers host
INT			iRcvBufferSize;
PCHAR		pcSlach = NULL;
INT			iAddr;
BOOL		bOption;
DWORD		dwExitCode;
USHORT		usClientHandle = -1;	// pas d'idice pour le client

	if((psDevioRDClient->sDevioTCP.skSocketService == 0) || (psDevioRDClient->sDevioTCP.skSocketService == INVALID_SOCKET) )
	{
		// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
		// protocole particulier: TCPIP
		psDevioRDClient->sDevioTCP.skSocketService = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); 

		if (psDevioRDClient->sDevioTCP.skSocketService == INVALID_SOCKET)
		{
			/** on détaille le code de l'erreur **/
			iErreur = WSAGetLastError();
			DevIOScreenMsg (DEVIO_SCR_RED, "\n socket Error %i ", iErreur);
		}
		else
		{
			// positionnement des options d'utilisation de la socket.
			iRcvBufferSize = DEVIO_SIZE_REQUEST_RECV;

			iErreur = setsockopt (psDevioRDClient->sDevioTCP.skSocketService,
								  SOL_SOCKET, SO_RCVBUF, (char *) &iRcvBufferSize,
								  sizeof (iRcvBufferSize));

			if(iErreur != SOCKET_ERROR)
			{
				bOption = TRUE;
				iErreur = setsockopt (psDevioRDClient->sDevioTCP.skSocketService, 
										SOL_SOCKET, SO_REUSEADDR, (char *) &bOption, sizeof (bOption));
				if(iErreur != SOCKET_ERROR)
				{
					iErreur = setsockopt (psDevioRDClient->sDevioTCP.skSocketService, 
										SOL_SOCKET, SO_KEEPALIVE,(char *) &bOption, sizeof (bOption));
				}
			}
		
			if (iErreur == SOCKET_ERROR)
			{
				iErreur = WSAGetLastError();
				usErreur = DEVIO_SYSTEM_ERROR;
				closesocket (psDevioRDClient->sDevioTCP.skSocketService);
				psDevioRDClient->sDevioTCP.skSocketService = INVALID_SOCKET;
				DevIOScreenMsg (DEVIO_SCR_RED, "\n setsockopt Error %i ", iErreur);
			}
			else
			{
				if (strlen(sRedundancy.achRDHostIP))
				{
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n gethost IP %s ", sRedundancy.achRDHostIP);
					iAddr = inet_addr(sRedundancy.achRDHostIP);
					// 4 = longeur ipv6 = 111.222.333.444
					pheAdresseServeur = gethostbyaddr((CHAR *)&iAddr,4,AF_INET);
				}
				else 
				{
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n gethost NAME %s ", sRedundancy.achRDHostName);
					pheAdresseServeur = gethostbyname(sRedundancy.achRDHostName);
				}

				if (pheAdresseServeur == NULL)
				{
					usErreur = DEVIO_SYSTEM_ERROR;
					iErreur = WSAGetLastError ();
					// on referme la socket
					closesocket (psDevioRDClient->sDevioTCP.skSocketService);
					psDevioRDClient->sDevioTCP.skSocketService = INVALID_SOCKET;
					DevIOScreenMsg (DEVIO_SCR_RED, "\n gethost... Error %i", iErreur);
				}
				else 
				{
					// Préparation de l'adresse de la socket destinataire 
					// renseignement de la structure sockaddr_in
					memcpy((char FAR *)&sinAdresseSocket.sin_addr,
							pheAdresseServeur->h_addr,
							pheAdresseServeur->h_length);
					sinAdresseSocket.sin_family = AF_INET;

					//sinAdresseSocket.sin_port = htons((u_short)psDevioRDClient->iPortTcpIp);
					sinAdresseSocket.sin_port = htons((u_short)sRedundancy.iIpPortListen);
					strncpy(sinAdresseSocket.sin_zero, "00000000", 8);

					// on se connecte
					iErreur = connect(psDevioRDClient->sDevioTCP.skSocketService, (PSOCKADDR)&sinAdresseSocket,
														sizeof(sinAdresseSocket)); 
					
					if (iErreur == SOCKET_ERROR)
					{
						iErreur = WSAGetLastError();
						DevIOScreenMsg (DEVIO_SCR_RED,"\nDevIO Redundancy server connection ERROR %d !! socket %lu",
														iErreur, psDevioRDClient->sDevioTCP.skSocketService );
						/** on détaille le code de l'erreur **/
						usErreur = DEVIO_NOT_AVAILABLE;
						// erreur sur l'analyseur
						closesocket (psDevioRDClient->sDevioTCP.skSocketService);
						psDevioRDClient->sDevioTCP.skSocketService = INVALID_SOCKET;
					}
					else
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\nDevIO Redundancy server connection !! socket %lu", psDevioRDClient->sDevioTCP.skSocketService );
						DevIORDLogMsg( "DevioConnectServerRedund", "Redundancy server connection socket %lu", psDevioRDClient->sDevioTCP.skSocketService );

						// pour le client, il n'y a pas d'indice
						psDevioRDClient->sDevioTCP.hHandle = usClientHandle;

						// destruction d'un eventuel precedent thread
						if (psDevioRDClient->sDevioTCP.hThread)
						{
							if (GetExitCodeThread (psDevioRDClient->sDevioTCP.hThread, &dwExitCode))
							{
								// le thread est-il arrété ?
								if (dwExitCode != STILL_ACTIVE )
								{
									// le thread est arrete: libere le handle
									CloseHandle (psDevioRDClient->sDevioTCP.hThread);
								}
							}
							psDevioRDClient->sDevioTCP.hThread = 0;
						}

						// lancer le THREAD d'écoute des client DevIOCmd.exe : il lance un thread par 
						// connexion client;

						psDevioRDClient->sDevioTCP.hThread
							= DevIOCreateThread ((LPSECURITY_ATTRIBUTES)NULL,
											0, 
											ThreadDevIOReceiveRequestTCPIP,
											&psDevioRDClient->sDevioTCP, // paramètres du thread
											0,
											&psDevioRDClient->sDevioTCP.dwThreadID);

						if (psDevioRDClient->sDevioTCP.hThread == NULL)
						{
							iErreur = DEVIO_SYSTEM_ERROR;
						}
						else
						{
							psDevioRDClient->sDevioTCP.bConnected = TRUE;
						}

						DevIOScreenMsg (DEVIO_SCR_BLACK, "\nAddress uc:%hu.%hu.%hu.%hu us:%hu %hu ul:%lu",
										sinAdresseSocket.sin_addr.S_un.S_un_b.s_b1,
										sinAdresseSocket.sin_addr.S_un.S_un_b.s_b2,
										sinAdresseSocket.sin_addr.S_un.S_un_b.s_b3,
										sinAdresseSocket.sin_addr.S_un.S_un_b.s_b4,
										sinAdresseSocket.sin_addr.S_un.S_un_w.s_w1,
										sinAdresseSocket.sin_addr.S_un.S_un_w.s_w2,
										sinAdresseSocket.sin_addr.S_un.S_addr);
					}
				}
			}
		}
	}
	else
	{
		// on est connecté.
		usErreur = DEVIO_OK;
	}

return(usErreur);
}


VOID DevioRedundancyGetFileVersionTime (PLONG plTimeLocal, PLONG plTimeRemote)
{
BOOL	bReturn = FALSE;
CHAR	achFile[MAX_PATH + 1];
FILE	*pFile = NULL;
USHORT	usAttempt = 50;
CHAR	achBuffer[11];

	// initialisation: par defaut, principal (local) plus recent que le secours (distant)
	*plTimeRemote = 0;
	*plTimeLocal = 1;
	
	// distant
	sprintf (achFile, "\\\\%s\\%s_%s\\%s",
			sRedundancy.achRDHostName,
			DEVIO_REDUNDANCY_SHARE_NAME,
			sDevioRDClient.sDevioClientID.achHostName,
			DEVIO_DB_FILE_VERSION);

	// attention, sur reconnection reseau, le fichier distant n'est pas forcement dispo immediatement
	// ou n'existe pas du tout !!!

	pFile = fopen (achFile, "rt");

	while (!pFile && usAttempt)
	{
		DevIORDLogMsg ("DevioRedundancyGetFileVersionTime","Attempt %u to open file %s", usAttempt, achFile);
		Sleep (500);
		pFile = fopen (achFile, "rt");
		usAttempt--;
	}

	if (pFile)
	{
		fgets( achBuffer, sizeof(achBuffer), pFile);
		fclose (pFile);
		*plTimeRemote = atol( achBuffer);
		pFile = NULL;
		DevIORDLogMsg ("DevioRedundancyGetFileVersionTime", "DB remote time %ld", *plTimeRemote);

	}
	else
	{
		DevIORDLogMsg ("DevioRedundancyGetFileVersionTime","Impossible to open file %s", achFile);
	}

	// idem avec la base principale
	sprintf (achFile, "%s\\%s", sRedundancy.achLocalDatabase, DEVIO_DB_FILE_VERSION);

	pFile = fopen (achFile, "rt");
	if (pFile)
	{
		fgets( achBuffer, sizeof(achBuffer), pFile);
		fclose (pFile);
		*plTimeLocal = atol( achBuffer);
		pFile = NULL;
		DevIORDLogMsg ("DevioRedundancyGetFileVersionTime", "DB local  time %ld", *plTimeLocal);
	}
	else
	{
		DevIORDLogMsg ("DevioRedundancyGetFileVersionTime","Impossible to open file %s", achFile);
		// pas de controle possible
		// considere que la base secours est la plus recente
		// (erreur dezippage sur principal lors du rapatriement ?)
		*plTimeLocal = 0;
	}

}


DWORD WINAPI ThreadDevioConnectServerRedund (LPVOID unused)
{
USHORT	usError;
CHAR	achZipFile[MAX_PATH + 1];
LONG	lTimeLocal = 1;
LONG	lTimeRemote = 0;
CHAR	achFile[MAX_PATH + 1];
CHAR	achFolder[MAX_PATH + 1];
CHAR	achZFile[MAX_PATH + 1];
CHAR	achZFolder[MAX_PATH + 1];
DWORD	dwError;
struct timeb sFTime;
BOOL bReady = FALSE;
CHAR	achApiricName[LENMNEMO + 1];
USHORT	usRequest = DEVIO_RID_STOP;
HSYSSEM hSemAccessDB = NULL;
CHAR	achSem[MAX_PATH];
USHORT usErrorSemDB;
DWORD dwTickCount, dwTickCountReady;
time_t ulTimeT = 0;

	while (!sRedundancy.bDevioStopRequest)
	{
		if (sDevioRDClient.sDevioTCP.bConnected == FALSE)
		{
			usError = DevioConnectServerRedund (&sDevioRDClient);
			if (usError == DEVIO_OK)
			{
				// connexion OK
				sDevioRDClient.sDevioTCP.bConnected = TRUE;

				// comme dans l'API, verif de la version de la base redondee
				DevioRedundancyGetFileVersionTime (&lTimeLocal, &lTimeRemote);

				ulTimeT = lTimeLocal;
				DevIORDLogMsg( "ThreadDevioConnectServerRedund", "DB local  time: %s", ctime( &ulTimeT));
				ulTimeT = lTimeRemote;
				DevIORDLogMsg( "ThreadDevioConnectServerRedund", "DB remote time: %s", ctime( &ulTimeT));

				sDevioRDClient.sDevioClientID.lTimeLocal = lTimeLocal;
				sDevioRDClient.sDevioClientID.lTimeRemote = lTimeRemote;
				sDevioRDClient.sDevioClientID.lVersionTime = lTimeLocal - lTimeRemote;

				// numerotation du fichier
				ftime (&sFTime);

				if (sDevioRDClient.sDevioClientID.lVersionTime >= 0)
				{
					// creation du ZIP de la base (pendant ce temps, les messages a transmettre sont bloques)
					sDevioRDClient.sDevioClientID.ulTime = (ULONG)sFTime.time;
					sDevioRDClient.sDevioClientID.usMs = sFTime.millitm;
					sprintf (achZFile, "%s_%lu%03u_%s", sRedundancy.sDevioMainRD.achHostName, sDevioRDClient.sDevioClientID.ulTime, sDevioRDClient.sDevioClientID.usMs, FILE_DB_ZIP);
					
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\nLocal DB transfering ...%s\\%s ", sDevioRDClient.sDevioClientID.achSharePath, achZFile);
					
					// suppression de toutes les precedentes bases.
					// si non encore traitees par le secours, seule la plus recente compte !!
					DevioRedundancyDeleteFileAllFolder (sDevioRDClient.sDevioClientID.achSharePath, "*.zip", TRUE);

					// synchronisation a la connection en cours: ignorer les messages de vie
					// car le ZIP est construit dans ce thread et non dans le thread principal
					sRedundancy.bConnectSynchroInProgress = TRUE;

					// tentative d'ouverture du semaphore global d'acces a la DB
					sprintf( achSem, "DB%s%x", DEVIO_HSEM_PUBLIC, (_DEVIO_CLIENT_HANDLE)sRedundancy.dwServerPID );
					usErrorSemDB = DosOpenSemGlobal( &hSemAccessDB, achSem );
					DevIORDLogMsg( "ThreadDevioConnectServerRedund", "Open global semaphore DevIO access DB \"%s\" error = %u", achSem, usErrorSemDB );

					// on attend l'acces a la DB si une operation de modification de la base
					// est en cours, ou va arriver pendant la synchro (1er zippage)
					// sinon, on poursuit quand meme, ces modifs seront transferees par un nouveau zip
					if( !usErrorSemDB )
					{
						// arret de la surveillance des maintenant au cas ou on serait bloque
						if( sRedundancy.bTimerLife )
						{
							StopTimer (sRedundancy.usIdxTimerLife);
							DevIORDLogMsg( "DevioRedundancyFileZip", "WatchDog DevIO temporary stopped" );
						}

						DevIORDLogMsg( "ThreadDevioConnectServerRedund", "Request semaphore \"DevIoDBLock\" API DevIO access DB error = %u", usErrorSemDB );
						usErrorSemDB = DosSemRequest( hSemAccessDB, SEM_INDEFINITE_WAIT );
					}

					usError = DevioRedundancyFileZip (sDevioRDClient.sDevioClientID.achSharePath, achZFile, sRedundancy.achLocalDatabase, FALSE);
					// refait une tentative
					if (usError)
					{
						DevIORDLogMsg ("ThreadDevioConnectServerRedund", "\nERROR Zipping files 1 %s\\*.* -> %s\\%s",
										sRedundancy.achLocalDatabase,
										sDevioRDClient.sDevioClientID.achSharePath, achZFile);
						usError = DevioRedundancyFileZip (sDevioRDClient.sDevioClientID.achSharePath, achZFile, sRedundancy.achLocalDatabase, FALSE);
						if (usError)
						{
							DevIORDLogMsg ("ThreadDevioConnectServerRedund", "\nERROR Zipping files 2 %s\\*.* -> %s\\%s",
											sRedundancy.achLocalDatabase,
											sDevioRDClient.sDevioClientID.achSharePath, achZFile);
						}
					}

					if( !usErrorSemDB )
						usErrorSemDB = DosSemClear( hSemAccessDB );

					sRedundancy.bConnectSynchroInProgress = FALSE;

					if (!usError)
					{
						// preparation et envoi d'un message pour que le secours soit operationnel
						DevIOScreenMsg (DEVIO_SCR_BLACK, "\nSend identification request");
						DevIORDLogMsg ("ThreadDevioConnectServerRedund", "Send identification request VersionTime = %ld Time = %lu%03u",
										sDevioRDClient.sDevioClientID.lVersionTime, sFTime.time, sFTime.millitm);

						usError = MbxSend( achApiricSendTCP, DEVIO_RID_RD_IDENTITY, (PBYTE)&sDevioRDClient.sDevioClientID, sizeof(S_DEVIO_RD_ID), DEVIO_PRIORITY_HIGHT );
						if( usError )
							DevIORDLogMsg( "ThreadDevioConnectServerRedund", "MbxSend error %u", usError );

						// les message peuvent maintenant etre envoyes
						sDevioRDClient.bRedundancy = TRUE;
					}
					else
					{
						sDevioRDClient.bRedundancy = TRUE; // pour liberation des messages accumulés
						sDevioRDClient.sDevioTCP.bConnected = FALSE; // mais pas de connexion
						DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR Zipping file %s\\*.* -> %s\\%s",
										sRedundancy.achLocalDatabase,
										sDevioRDClient.sDevioClientID.achSharePath, achZFile);
					}
				}
				else if (sDevioRDClient.sDevioClientID.lVersionTime < 0)
				{
					// 2 cas possibles: c'est le lancement du principal ou 
					//c'est le secours qui a la main (cas de la coupure reseau du principal) 
					if (sRedundancy.bNoFirstAction)
					{
						DevIOScreenMsg (DEVIO_SCR_RED, "\nKilling DevIO due to main server running but obsolete");
						DevIORDLogMsg ("ThreadDevioConnectServerRedund", "Killing DevIO due to main server running but obsolete");
						// doit killer car on ne peut attendre l'arret complet
						// il ne faut pas que DevIO ait le temps de traiter quoi que ce soit
						// de plus, il va etre relance
						sRedundancy.bServerStarted = FALSE;
						DevioRedundancyKillProc ("ThreadDevioConnectServerRedund", FALSE);
						// le module de redondance va etre tue par le WD de DevIO !
						// mais on ferme quand meme la BaL
						usError = MbxClose (sRedundancy.sDevioMainRD.achServerName);
						DevIORDLogMsg ("ThreadDevioConnectServerRedund", "MbxClose %s : %u", sRedundancy.sDevioMainRD.achServerName, usError);

						/* DDM 4836: ne pas redemarrer DevIO suite a une perte réseau sur le principal
						// si sa base est + ancienne (blocage si les perturbations sont intempestives)
						if (!DevioRedundancyClientReStart())
						{
							DevIORDLogMsg ("ThreadDevioConnectServerRedund", "Client ReStarted !!!");
						}
						else*/
						{
							// arret du module (c'est le secours qui garde la main)
							// le module s'envoie un propre message d'arret
							DevIORDLogMsg ("ThreadDevioConnectServerRedund", "Send AUTO Stop message");
							sprintf (achApiricName, "%s", sRedundancy.achInternalName);
							usError = MbxSend (achApiricName, DEVIO_RID_STOP, &usRequest, sizeof(USHORT), DEVIO_PRIORITY_HIGHT);
						}
					}
					else
					{
						// preparation et envoi d'un message pour que le secours prepare la base a rapatrier
						DevIOScreenMsg (DEVIO_SCR_BLACK, "\nSend identification request");
						DevIORDLogMsg ("ThreadDevioConnectServerRedund", "Send identification request VersionTime = %ld Time = %lu%03u",
										sDevioRDClient.sDevioClientID.lVersionTime, sFTime.time, sFTime.millitm);
						
						sDevioRDClient.sDevioClientID.ulTime = (ULONG)sFTime.time;
						sDevioRDClient.sDevioClientID.usMs = sFTime.millitm;

						usError = MbxSend( achApiricSendTCP, DEVIO_RID_RD_IDENTITY, (PBYTE)&sDevioRDClient.sDevioClientID, sizeof(S_DEVIO_RD_ID), DEVIO_PRIORITY_HIGHT );
						if( usError )
							DevIORDLogMsg( "ThreadDevioConnectServerRedund", "MbxSend error %u", usError );

						// creation d'un zip de la base distante pour rapatriement
						sprintf (achZFolder, "\\\\%s\\%s", sRedundancy.achRDHostName, DEVIO_REDUNDANCY_SHARE_NAME);
						sprintf (achZFile, "%s_%lu%03u_%s", sDevioRDClient.sDevioClientID.achHostName,
															(ULONG)sFTime.time, sFTime.millitm, FILE_DB_ZIP);
						sprintf (achZipFile, "%s\\%s", achZFolder, achZFile);

						DevIOScreenMsg (DEVIO_SCR_BLACK, "\nRemote DB transfering ...%s ", achZipFile);

						sprintf (achFolder, "\\\\%s\\%s_%s",
								sRedundancy.achRDHostName,
								DEVIO_REDUNDANCY_SHARE_NAME,
								sDevioRDClient.sDevioClientID.achHostName);

						sprintf (achFile, "\\\\%s\\%s\\%s",
								sDevioRDClient.sDevioClientID.achHostName,
								DEVIO_REDUNDANCY_SHARE_NAME,
								achZFile);

						if (!DeleteFile (achFile))
						{
							dwError = GetLastError ();
							DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR DeleteFile %s", achFile);
							DevIORDLogMsg ("ThreadDevioConnectServerRedund", "ERROR DeleteFile %lu: %s",
											dwError, achFile);
						}

						// on attend que la base soit transferable (prete)
						DevIORDLogMsg( "ThreadDevioConnectServerRedund", "Waiting remote DB transfered %s -> %s", achZipFile, achFile );
						dwTickCountReady = GetTickCount();
						while (!bReady)
						{
							dwTickCount = GetTickCount();
							if (MoveFile (achZipFile, achFile))
							{
								DWORD dw = GetTickCount();
								DevIOScreenMsg (DEVIO_SCR_RED, "\nMoveFile OK %s -> %s",
												achZipFile, achFile);
								DevIORDLogMsg( "ThreadDevioConnectServerRedund", "Remote DB ready in %lu ms",
												dw - dwTickCountReady, achZipFile, achFile );
								DevIORDLogMsg( "ThreadDevioConnectServerRedund", "MoveFile OK in %lu ms %s -> %s",
												dw - dwTickCount, achZipFile, achFile );
								// la base est prete
								bReady = TRUE;
							}
							else
							{
								dwError = GetLastError ();
								DevIOScreenMsg (DEVIO_SCR_BLACK, "\nWaiting remote DB transfered (%lu) %s -> %s",
												dwError, achZipFile, achFile);
								Sleep (500);
							}
						}

						// suppression de l'ancienne base (tous les fichiers)
						dwTickCount = GetTickCount();
						sprintf (achFolder, "%s", sRedundancy.achLocalDatabase);
						DevioRedundancyDeleteFileAllFolder (achFolder, "*.*", FALSE);
						sprintf (achFolder, "%s\\%s", sRedundancy.achLocalDatabase, DEVIO_PATH_ARCHIVE_CONTEXT);
						DevioRedundancyDeleteFileAllFolder (achFolder, "*.*", FALSE);
						sprintf (achFolder, "%s\\%s", sRedundancy.achLocalDatabase, DEVIO_PATH_PSEUDO);
						DevioRedundancyDeleteFileAllFolder (achFolder, "*.*", FALSE);
						sprintf (achFolder, "%s\\%s", sRedundancy.achLocalDatabase, "TimeZone");
						DevioRedundancyDeleteFileAllFolder (achFolder, "*.*", FALSE);
						dwTickCount = GetTickCount() - dwTickCount;
						DevIORDLogMsg( "ThreadDevioConnectServerRedund", "Erase DB files in %lu ms %s", dwTickCount, sRedundancy.achLocalDatabase );

						usError = DevioRedundancyFileUNZip( achFile, sRedundancy.achLocalDatabase, lTimeRemote );

						if (usError)
						{
							DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR UNZipping file %s -> %s",
											achFile, sRedundancy.achLocalDatabase);
							DevIORDLogMsg ("ThreadDevioConnectServerRedund", "ERROR UNZipping file %s -> %s",
											achFile, sRedundancy.achLocalDatabase);
						}
						else
						{
							// suppression du zip
							if (!DeleteFile (achFile))
							{
								dwError = GetLastError ();
								DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR DeleteFile %s", achFile);
								DevIORDLogMsg ("ThreadDevioConnectServerRedund", "ERROR DeleteFile %lu: %s",
												dwError, achFile);
							}

							//usError = DevioRedundancyDBFlagVersion (lTimeRemote);

							if (!usError)
							{

								// les message peuvent maintenant etre envoyes
								sDevioRDClient.bRedundancy = TRUE;
							}
							else
							{
								DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR Flag version %s\\%s", 
												sRedundancy.achLocalDatabase,
												DEVIO_DB_FILE_VERSION);
							}
						}
					}
				}

				// au moins une connection a eu lieue
				sRedundancy.bNoFirstAction = TRUE;
			}
		}

		Sleep (INTERVAL_CONNECT_TRY);

	}

	// indique que l'on est arrété...
	sRedundancy.bDevioStopRequest = FALSE;

	return 0;
}


USHORT DevioRedundancyClientAlloc (PUSHORT pusHandle, ULONG ulAddressIP)
{
USHORT	usError = DEVIO_OK;	
USHORT	usIndex;

	*pusHandle = DEVIO_UNSIGNIFIANT_S;

	if (sRedundancy.usNumberClient == 0)
	{
		// 1er client
		*pusHandle = sRedundancy.usNumberClient;
		sRedundancy.usNumberClient++;
		psDevioRDServer = (PS_DEVIO_RD_SERVER)DevIOMemAlloc (sizeof(S_DEVIO_RD_SERVER));
		// memo de l'adresse
		psDevioRDServer[*pusHandle].ulAddressIP = ulAddressIP;
	}
	else
	{
		// cherche si le client ne s'est pas deja connecte
		for (usIndex = 0; usIndex < sRedundancy.usNumberClient; usIndex++)
		{
			if (psDevioRDServer[usIndex].ulAddressIP == ulAddressIP)
			{
				// renvoie l'indice
				*pusHandle = usIndex;

				if ((psDevioRDServer[usIndex].sDevioTCP.skSocketService == 0L) || 
					(psDevioRDServer[usIndex].sDevioTCP.skSocketService == INVALID_SOCKET))
				{
				}

				// sortie
				break;
			}
		}

		// si nouveau client
		if (*pusHandle == DEVIO_UNSIGNIFIANT_S)
		{
			// 1 client en +
			*pusHandle = sRedundancy.usNumberClient;
			sRedundancy.usNumberClient++;
			psDevioRDServer = (PS_DEVIO_RD_SERVER)DevIOMemReAlloc (psDevioRDServer, sRedundancy.usNumberClient * sizeof(S_DEVIO_RD_SERVER));
			// memo de l'adresse
			psDevioRDServer[*pusHandle].ulAddressIP = ulAddressIP;
		}
	}

return (usError);
}


USHORT DevioRedundancyClientAttrib (PUSHORT pusHandle, ULONG ulAddressIP)
{
USHORT	usError = DEVIO_OK;	
USHORT	usIndex;

	*pusHandle = DEVIO_UNSIGNIFIANT_S;

	// cherche si le client ne s'est pas deja connecte
	for (usIndex = 0; usIndex < sRedundancy.usNumberClient; usIndex++)
	{
		if (psDevioRDServer[usIndex].ulAddressIP == ulAddressIP)
		{
			// renvoie l'indice
			*pusHandle = usIndex;

			DevIORDLogMsg( "DevioRedundancyClientAttrib", "Old client; context attribution: %hu (Clients=%hu). Context pointer thread TCP: %lu",
							usIndex, sRedundancy.usNumberClient, &psDevioRDServer[usIndex].sDevioTCP );

			if ((psDevioRDServer[usIndex].sDevioTCP.skSocketService == 0L) || 
				(psDevioRDServer[usIndex].sDevioTCP.skSocketService == INVALID_SOCKET))
			{
			}

			// sortie
			break;
		}
	}

	// si nouveau client
	if (*pusHandle == DEVIO_UNSIGNIFIANT_S)
	{
		// si places disponibles
		if (sRedundancy.usNumberClient < NBMAX_MAIN_SERVER)
		{
			// 1 client en +
			*pusHandle = sRedundancy.usNumberClient;
			sRedundancy.usNumberClient++;
			// memo de l'adresse
			psDevioRDServer[*pusHandle].ulAddressIP = ulAddressIP;

			DevIORDLogMsg( "DevioRedundancyClientAttrib", "New client; context attribution: %hu (Clients=%hu). Context pointer thread TCP: %lu",
							*pusHandle, sRedundancy.usNumberClient, &psDevioRDServer[*pusHandle].sDevioTCP );
		}
	}

return (usError);
}


DWORD WINAPI ThreadDevIOListenAcceptTCPIP (LPVOID unused)
{
SOCKET				skSocketEcoute;
SOCKET				skSocketService;
INT					iErreur;
BOOL				bFound = FALSE;
INT					iLongueurEcoute;
INT					iLongueurService;
SOCKADDR_IN			sinAdresseSocketEcoute;		// Adresse de la socket d'écoute
SOCKADDR_IN			sinAdresseSocketService;		// Adresse de la socket de service
BOOL				bOption;
USHORT				usClientHandle;
DWORD				dwExitCode;
DWORD				dwThreadID;
HANDLE				hThread;


	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n SOCKET RESSOURCE...");

	// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
	// protocole particulier: 0 
	skSocketEcoute = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); 

	if (skSocketEcoute == INVALID_SOCKET)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
	}
	else
	{
		// positionnement de la structure d'adresse 
		sinAdresseSocketEcoute.sin_family = AF_INET;
		sinAdresseSocketEcoute.sin_addr.s_addr = INADDR_ANY;

		sinAdresseSocketEcoute.sin_port = htons((u_short)sRedundancy.iIpPortListen);	
		
		strncpy(sinAdresseSocketEcoute.sin_zero, "00000000", 8);

		// Option pour pouvoir réutiliser la même adresse
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n SOCKET %d OPTIONS...",sRedundancy.iIpPortListen);
		bOption = TRUE;
		iErreur = setsockopt (skSocketEcoute,  SOL_SOCKET,  SO_REUSEADDR,  (char *) &bOption,
							  sizeof (bOption));

		if(iErreur != SOCKET_ERROR)
			iErreur = setsockopt (skSocketEcoute, SOL_SOCKET, SO_KEEPALIVE, (char *) &bOption,
							  sizeof (bOption));

		if (iErreur == SOCKET_ERROR)
		{
			iErreur = WSAGetLastError();
			closesocket (skSocketEcoute);
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n SOCKET BIND...");
			/** attachement de la socket à une adresse **/
			iErreur = bind(skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute, 
							sizeof(sinAdresseSocketEcoute));
			if (iErreur)
			{
				/** on détaille le code de l'erreur **/
				iErreur = WSAGetLastError();
				closesocket (skSocketEcoute);
			}
			else
			{
				/** obtention du nom de la socket **/
				iLongueurEcoute = sizeof(SOCKADDR_IN);
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n SOCKET NAME...");

				iErreur = getsockname(skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute,
										&iLongueurEcoute);
				if (iErreur)
				{
					/** on détaille le code de l'erreur **/
					iErreur = WSAGetLastError();
					closesocket (skSocketEcoute);
				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n SOCKET LISTEN...");
					/** création de la file de connexions pendantes **/
					iErreur = listen(skSocketEcoute,SOMAXCONN);

					if (iErreur)				
					{
						/** on détaille le code de l'erreur **/
						iErreur = WSAGetLastError();
						closesocket (skSocketEcoute);
					}
					else
					{
						iLongueurService = sizeof(sinAdresseSocketService);

						do{
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\n SOCKET ACCEPT...");

							/** on récupère l'adresse dans le domaine Internet de la socket crée par le client **/
							skSocketService = accept(skSocketEcoute, 
													 (PSOCKADDR)&sinAdresseSocketService,
													 &iLongueurService);

							if (skSocketService == INVALID_SOCKET)
							{
								/** on détaille le code de l'erreur **/
							//	iErreur = WSAGetLastError();
								closesocket (skSocketEcoute);
							}
							else
							{
								DevIOScreenMsg (DEVIO_SCR_BLACK, "\nAddress uc:%hu.%hu.%hu.%hu us:%hu %hu ul:%lu",
												sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b1,
												sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b2,
												sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b3,
												sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b4,
												sinAdresseSocketService.sin_addr.S_un.S_un_w.s_w1,
												sinAdresseSocketService.sin_addr.S_un.S_un_w.s_w2,
												sinAdresseSocketService.sin_addr.S_un.S_addr);

								// on a créer une socket de service.. on lance le thread de gestion des
								// commande sur cette dernière

								DevIORDLogMsg( "ThreadDevIOListenAcceptTCPIP", "Client address connection: %hu.%hu.%hu.%hu (%lu) socket %lu",
												sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b1,
												sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b2,
												sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b3,
												sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b4,
												sinAdresseSocketService.sin_addr.S_un.S_addr,
												skSocketService );

								//DevioRedundancyClientAlloc (&usClientHandle, sinAdresseSocketService.sin_addr.S_un.S_addr);
								DevioRedundancyClientAttrib (&usClientHandle, sinAdresseSocketService.sin_addr.S_un.S_addr);
								psDevioRDServer[usClientHandle].sDevioTCP.hHandle = usClientHandle;

								// destruction ou reprise d'un eventuel precedent thread
								if( psDevioRDServer[usClientHandle].sDevioTCP.hThread )
								{
									if( GetExitCodeThread( psDevioRDServer[usClientHandle].sDevioTCP.hThread, &dwExitCode ))
									{
										DevIORDLogMsg( "ThreadDevIOListenAcceptTCPIP", "GetExitCodeThread return value %lu (STILL_ACTIVE=%lu)", dwExitCode, STILL_ACTIVE );
										if( dwExitCode != STILL_ACTIVE )
										{
											// le thread est arrete: libere le handle
											CloseHandle( psDevioRDServer[usClientHandle].sDevioTCP.hThread );
											psDevioRDServer[usClientHandle].sDevioTCP.hThread = 0;
										}
										else
										{
											// forcer la fin du thread en fermant la socket
											psDevioRDServer[usClientHandle].sDevioTCP.bExitThreadRecv = TRUE;
											shutdown( psDevioRDServer[usClientHandle].sDevioTCP.skSocketService, SD_BOTH );
											closesocket( psDevioRDServer[usClientHandle].sDevioTCP.skSocketService );

											DevIORDLogMsg( "ThreadDevIOListenAcceptTCPIP", "Wait end of reception thread socket %lu", psDevioRDServer[usClientHandle].sDevioTCP.skSocketService );
											if( WaitForSingleObject( psDevioRDServer[usClientHandle].sDevioTCP.hThread, INFINITE ) == WAIT_OBJECT_0 )
											{
												CloseHandle( psDevioRDServer[usClientHandle].sDevioTCP.hThread );
												psDevioRDServer[usClientHandle].sDevioTCP.hThread = 0;
											}
										}
									}
									else
									{
										DevIORDLogMsg( "ThreadDevIOListenAcceptTCPIP", "Error GetExitCodeThread thread %lu", psDevioRDServer[usClientHandle].sDevioTCP.hThread );
										shutdown( psDevioRDServer[usClientHandle].sDevioTCP.skSocketService, SD_BOTH );
										closesocket( psDevioRDServer[usClientHandle].sDevioTCP.skSocketService );
										CloseHandle( psDevioRDServer[usClientHandle].sDevioTCP.hThread );
										psDevioRDServer[usClientHandle].sDevioTCP.hThread = 0;
									}

								}

								psDevioRDServer[usClientHandle].sDevioTCP.skSocketService = skSocketService;

								if( !psDevioRDServer[usClientHandle].sDevioTCP.hThread )
								{
									DevIORDLogMsg( "ThreadDevIOListenAcceptTCPIP", "Create new thread context %hu for TCP messages socket %lu", usClientHandle, skSocketService );
									// lancer le THREAD d'écoute des client DevIOCmd.exe : il lance un thread par 
									// connexion client;
									hThread = DevIOCreateThread ((LPSECURITY_ATTRIBUTES)NULL,
															0, 
															ThreadDevIOReceiveRequestTCPIP,
															&psDevioRDServer[usClientHandle].sDevioTCP, // paramètres du thread
															0,
															&dwThreadID);

									psDevioRDServer[usClientHandle].sDevioTCP.hThread = hThread;
									psDevioRDServer[usClientHandle].sDevioTCP.dwThreadID = dwThreadID;

									if (psDevioRDServer[usClientHandle].sDevioTCP.hThread == NULL)
									{
										iErreur = DEVIO_SYSTEM_ERROR;
									}
									else
									{
										psDevioRDServer[usClientHandle].sDevioTCP.bConnected = TRUE;
										psDevioRDServer[usClientHandle].bMainServerStop = FALSE;
									}
								}
								else
								{
									psDevioRDServer[usClientHandle].sDevioTCP.bConnected = TRUE;
									psDevioRDServer[usClientHandle].bMainServerStop = FALSE;
								}
							}

							// attente entre connexions simultanees
							Sleep (INTERVAL_CONNECT_TRY);

						}while (!iErreur);
					}
				}
			}
		}
	}

	return 0;
}


USHORT DevioRedundancyReadFileIni (PSZ pszFolder)
{
USHORT	usError = DEVIO_OK;
CHAR	achFile[MAX_PATH + 1];
FILE*	hFile;
CHAR	achBuffer[MAX_PATH + 1];
PCHAR	pchBuffer;

	strcpy(sRedundancy.achServiceName, DEVIO_SERVICE_NAME);

	// fichier de parametres
	sprintf (achFile, "%s\\%s", pszFolder,
								FILE_REDUNDANCY_INI);
	
	hFile = fopen(achFile, "rt");

	if (hFile)
	{
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nReading initialisation file parameters %s", achFile);

		do
		{
			pchBuffer = fgets (achBuffer, MAX_PATH, hFile);
			if (pchBuffer)
			{
				if (achBuffer[strlen(achBuffer) - 1] == 0x0A)
				{
					achBuffer[strlen(achBuffer) - 1] = '\0';
				}

				if (strncmp (achBuffer, KEYCMD_RD_DB, strlen(KEYCMD_RD_DB)) == 0)
				{
					if (achBuffer[strlen(KEYCMD_RD_DB) + 1] == '\"')
					{
						strcpy (sRedundancy.sDevioMainRD.achRDDatabase, &achBuffer[strlen(KEYCMD_RD_DB) + 1 + 1]);
						sRedundancy.sDevioMainRD.achRDDatabase[strlen(sRedundancy.sDevioMainRD.achRDDatabase) - 1] = '\0';
					}
					else
					{
						strcpy (sRedundancy.sDevioMainRD.achRDDatabase, &achBuffer[strlen(KEYCMD_RD_DB) + 1]);
					}
					DevIORDLogMsg ("DevioRedundancyReadFileIni", "INI RD path DB: %s", sRedundancy.sDevioMainRD.achRDDatabase);
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tRD path DB : <%s>", sRedundancy.sDevioMainRD.achRDDatabase);
				}
				else if (strncmp (achBuffer, KEYCMD_RD_PORT, strlen(KEYCMD_RD_PORT)) == 0)
				{
					sRedundancy.iIpPortListen = atoi(&achBuffer[strlen(KEYCMD_RD_PORT) + 1]);
					DevIORDLogMsg ("DevioRedundancyReadFileIni", "INI IP listen port: %d", sRedundancy.iIpPortListen);
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tIP listen port : <%d>", sRedundancy.iIpPortListen);
				}
				else if (strncmp (achBuffer, KEYCMD_RD_IP, strlen(KEYCMD_RD_IP)) == 0)
				{
					strcpy (sRedundancy.achRDHostIP, &achBuffer[strlen(KEYCMD_RD_IP) + 1]);
					DevIORDLogMsg ("DevioRedundancyReadFileIni", "INI RD host IP: %s", sRedundancy.achRDHostIP);
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tRD host IP : <%s>", sRedundancy.achRDHostIP);
				}
				else if (strncmp (achBuffer, KEYCMD_RD_HOST, strlen(KEYCMD_RD_HOST)) == 0)
				{
					if (achBuffer[strlen(KEYCMD_RD_HOST) + 1] == '\"')
					{
						strcpy (sRedundancy.achRDHostName, &achBuffer[strlen(KEYCMD_RD_HOST) + 1 + 1]);
						sRedundancy.achRDHostName[strlen(sRedundancy.achRDHostName) - 1] = '\0';
					}
					else
					{
						strcpy (sRedundancy.achRDHostName, &achBuffer[strlen(KEYCMD_RD_HOST) + 1]);
					}
					DevIORDLogMsg ("DevioRedundancyReadFileIni", "INI RD host name: %s", sRedundancy.achRDHostName);
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tRD host name : <%s>", sRedundancy.achRDHostName);
				}
				else if (strncmp (achBuffer, KEYCMD_RD_WD, strlen(KEYCMD_RD_WD)) == 0)
				{
					sRedundancy.ulRDWatchdogDevio = atol(&achBuffer[strlen(KEYCMD_RD_WD) + 1]) * 1000;
					DevIORDLogMsg ("DevioRedundancyReadFileIni", "INI RD watchdog DevIO: %lu ms", sRedundancy.ulRDWatchdogDevio);
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tRD watchdog DevIO: <%lu ms>", sRedundancy.ulRDWatchdogDevio);
				}
				else if (strncmp (achBuffer, KEYCMD_RD_SNMP, strlen(KEYCMD_RD_SNMP)) == 0)
				{
					sRedundancy.bSNMP = TRUE;
					DevIORDLogMsg ("DevioRedundancyReadFileIni", "INI RD SNMP: TRUE");
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tRD RD SNMP: <TRUE>");
				}
				else if (strncmp (achBuffer, KEYCMD_RD_DBARCHIVE, strlen(KEYCMD_RD_DBARCHIVE)) == 0)
				{
					sRedundancy.bArchiveMainDB = TRUE;
					DevIORDLogMsg ("DevioRedundancyReadFileIni", "INI RD archive main DB: TRUE");
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tRD RD archive main DB: <TRUE>");
				}
				else if (strncmp (achBuffer, KEYCMD_RD_LOG, strlen(KEYCMD_RD_LOG)) == 0)
				{
					sRedundancy.bLogOn = TRUE;
					DevIORDLogMsg ("DevioRedundancyReadFileIni", "INI RD LOG: TRUE");
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tRD RD Log file: <TRUE>");
				}
				else if (strncmp (achBuffer, KEYCMD_RD_NOLOG, strlen(KEYCMD_RD_NOLOG)) == 0)
				{
					sRedundancy.bLogOn = FALSE;
					DevIORDLogMsg ("DevioRedundancyReadFileIni", "INI RD LOG: FALSE");
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tRD RD RD Log file: <FALSE>");
				}
				else if( strncmp( achBuffer, KEYCMD_RD_EXCMDUNZIZ, strlen( KEYCMD_RD_EXCMDUNZIZ )) == 0 )
				{
					// la commande doit contenir exactement 2 "%s" pour etre au moins cohérente !!
					char achSearch[] = "%s";
					int count = 0;
					char *pstr = NULL;
					size_t position;

					position = strlen( KEYCMD_RD_EXCMDUNZIZ ) + 1;
					strncpy( sRedundancy.achCmdExternalUNZip, &achBuffer[position], MAX_PATH );

					pstr = strstr( sRedundancy.achCmdExternalUNZip, achSearch );
					while( pstr != NULL )
					{
						count++;
						position = pstr - sRedundancy.achCmdExternalUNZip + strlen( achSearch );
						pstr = strstr( &sRedundancy.achCmdExternalUNZip[position], achSearch );
					}

					if( count != 2 )
					{
						DevIORDLogMsg( "DevioRedundancyReadFileIni", "EXternal UNZipping command Error: %s", achBuffer );
						sRedundancy.achCmdExternalUNZip[0] = 0;
						DevIORDLogMsg( "DevioRedundancyReadFileIni", "ex: \"wzunzip\" -d \"zipFile\" \"output directory\"" );
						DevIORDLogMsg( "DevioRedundancyReadFileIni", "ex: \"winrar\" x -IBCK -Y \"zipFile\" *.* \"output directory\"" );
						DevIORDLogMsg( "DevioRedundancyReadFileIni", "ex: \"7z\" x -y \"zipFile\" -o\"output directory\"" );
						DevIORDLogMsg( "DevioRedundancyReadFileIni", "ex: \"unzip\" \"zipFile\" -d \"output directory\"" );
					}
					else
						DevIORDLogMsg( "DevioRedundancyReadFileIni", "EXternal UNZipping command: '%s'", sRedundancy.achCmdExternalUNZip );
				}
				else if (strncmp(achBuffer, KEYCMD_RD_EXCMDZIP, strlen(KEYCMD_RD_EXCMDZIP)) == 0)
				{
					// la commande doit contenir exactement 3 "%s" pour etre au moins cohérente !!
					char achSearch[] = "%s";
					int count = 0;
					char *pstr = NULL;
					size_t position;

					position = strlen(KEYCMD_RD_EXCMDZIP) + 1;
					strncpy(sRedundancy.achCmdExternalZip, &achBuffer[position], MAX_PATH);

					pstr = strstr(sRedundancy.achCmdExternalZip, achSearch);
					while (pstr != NULL)
					{
						count++;
						position = pstr - sRedundancy.achCmdExternalZip + strlen(achSearch);
						pstr = strstr(&sRedundancy.achCmdExternalZip[position], achSearch);
					}

					if (count != 3)
					{
						DevIORDLogMsg("DevioRedundancyReadFileIni", "EXternal Zipping command Error: %s", achBuffer);
						sRedundancy.achCmdExternalZip[0] = 0;
						DevIORDLogMsg("DevioRedundancyReadFileIni", "ex: \"7z\" a -y -r -xr!History* \"zipFolder\"\"zipFile\" \"input directory\"\\*");
					}
					else
						DevIORDLogMsg("DevioRedundancyReadFileIni", "EXternal Zipping command: '%s'", sRedundancy.achCmdExternalZip);
				}
				else if (strncmp(achBuffer, KEYCMD_RD_DEVIOSERVICE, strlen(KEYCMD_RD_DEVIOSERVICE)) == 0)
				{
					if (achBuffer[strlen(KEYCMD_RD_DEVIOSERVICE) + 1] == '\"')
					{
						strcpy (sRedundancy.achServiceName, &achBuffer[strlen(KEYCMD_RD_DEVIOSERVICE) + 1 + 1]);
						sRedundancy.achServiceName[strlen(sRedundancy.achServiceName) - 1] = '\0';
					}
					else
					{
						strcpy (sRedundancy.achServiceName, &achBuffer[strlen(KEYCMD_RD_DEVIOSERVICE) + 1]);
					}
					DevIORDLogMsg ("DevioRedundancyReadFileIni", "INI RD service name: %s", sRedundancy.achServiceName);
					DevIOScreenMsg (DEVIO_SCR_BLACK, "\n\tRD service name : <%s>", sRedundancy.achServiceName);
				}
			}
		}
		while (pchBuffer);

#if !defined(HAS_DYNAZIP)
		if (sRedundancy.achCmdExternalUNZip[0] == 0 || sRedundancy.achCmdExternalZip[0] == 0)
		{
			DevIORDLogMsg("DevioRedundancyReadFileIni", "EXternal commands for Zipping and UNZipping are required...");
			usError = DEVIO_BAD_PARAMETERS;
		}
#endif

		fclose (hFile);
	}
	else
	{
		usError = DEVIO_OK;
		DevIORDLogMsg ("DevioRedundancyReadFileIni", "ERROR Reading initialisation file parameters %s", achFile);
		DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR Reading initialisation file parameters %s", achFile);
	}

	// controle des parametres de redondance specifiques pour le poste principal
	if( sRedundancy.bBackupServer == FALSE )
	{
		if ((!strlen(sRedundancy.sDevioMainRD.achRDDatabase)) ||
			(!strlen(sRedundancy.achLocalDatabase)) ||
			(!strlen(sRedundancy.achBin)) ||
			((!strlen(sRedundancy.achHostName)) && (!strlen(sRedundancy.achRDHostIP))))
		{
			DevIORDLogMsg ("DevioRedundancyReadFileIni", "ERROR: parameters missing for redundancy !", achFile);
			usError = DEVIO_BAD_PARAMETERS;
		}
	}

return (usError);
}


USHORT DevioRedundancyDatabase( PVOID pRequest )
{
USHORT	usError = DEVIO_OK;
CHAR	achZFile[MAX_PATH + 1];
struct timeb sFTime;

	// creation du ZIP de la base (pendant ce temps, les messages a transmettre sont bloques)
	sDevioRDClient.bRedundancy = FALSE;

	// numerotation du fichier
	ftime (&sFTime);

	sprintf (achZFile, "%s_%lu%03u_%s", sRedundancy.sDevioMainRD.achHostName, (ULONG)sFTime.time, sFTime.millitm, FILE_DB_ZIP);

	// suppression de toutes les precedentes bases.
	// si non encore traitees par le secours, seule la plus recente compte !!
	DevioRedundancyDeleteFileAllFolder (sDevioRDClient.sDevioClientID.achSharePath, "*.zip", TRUE);

	usError = DevioRedundancyFileZip (sDevioRDClient.sDevioClientID.achSharePath, achZFile, sRedundancy.achLocalDatabase, FALSE);
	// refait une tentative
	if (usError)
	{
		DevIORDLogMsg ("DevioRedundancyDatabase", "\nERROR Zipping files 1 %s\\*.* -> %s\\%s",
						sRedundancy.achLocalDatabase,
						sDevioRDClient.sDevioClientID.achSharePath,
						achZFile);
		usError = DevioRedundancyFileZip (sDevioRDClient.sDevioClientID.achSharePath, achZFile, sRedundancy.achLocalDatabase, FALSE);
		if (usError)
		{
			DevIORDLogMsg ("DevioRedundancyDatabase", "\nERROR Zipping files 2 %s\\*.* -> %s\\%s",
							sRedundancy.achLocalDatabase,
							sDevioRDClient.sDevioClientID.achSharePath,
							achZFile);
		}
	}

	if (!usError)
	{
		// preparation et envoi d'un message pour que le secours soit operationnel
		sDevioRDClient.sDevioClientID.ulTime = (ULONG)sFTime.time;
		sDevioRDClient.sDevioClientID.usMs = sFTime.millitm;
		sDevioRDClient.sDevioClientID.lTimeLocal = *((PLONG)pRequest);
		sDevioRDClient.sDevioClientID.lTimeRemote = sDevioRDClient.sDevioClientID.lTimeLocal;

		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nSend update database request");
		DevIORDLogMsg ("DevioRedundancyDatabase", "Send update database request time = %lu%03u (localTime %d) ", sFTime.time, sFTime.millitm, sDevioRDClient.sDevioClientID.lTimeLocal);

		usError = MbxSend( achApiricSendTCP, DEVIO_RID_RD_DATABASE, (PBYTE)&sDevioRDClient.sDevioClientID, sizeof(S_DEVIO_RD_ID), DEVIO_PRIORITY_HIGHT );
		if( usError )
			DevIORDLogMsg( "DevioRedundancyDatabase", "MbxSend error %u", usError );

		// les message peuvent maintenant etre debloques
		sDevioRDClient.bRedundancy = TRUE;
	}
	else
	{
		sDevioRDClient.bRedundancy = TRUE; // pour liberation des messages accumulés
		DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR Zipping files %s\\*.* -> %s\\%s",
						sRedundancy.achLocalDatabase,
						sDevioRDClient.sDevioClientID.achSharePath,
						achZFile);
	}

return (usError);
}


USHORT DevioRedundancyAnalyseSend (PSZ pszSource, USHORT usRid, PVOID pRequest, USHORT usLength, USHORT usPriority)
{
USHORT	usError = DEVIO_OK;
USHORT	usDevioType;

	// des traitements sont a prevoir avant l'envoi

	// pour des mises a jour d'entite
	if (usRid == DEVIO_RID_RD_ENTITY)
	{
		usDevioType = ((PS_DEVIO_REDUNDANCY_REQUEST)pRequest)->sDico.usObjectType;

		// certains type d'entite sont transmis sous forme de fichier zip
		switch (usDevioType)
		{
		/* transfert desormais d'une structure
		case DEVIO_LINK_HISTORICAL:
			usError = DevioRedundancyFullFileSend ( sDevioRDClient.sDevioClientID.achSharePath,
													FILE_DB_ZIP_LINKHISTO,
													sRedundancy.achLocalDatabase,
													DEVIO_DB_FILE_HISTOLINK);

			break;*/

		default:
			// rien
			break;
		}
	}
	else if (usRid == DEVIO_RID_RD_DATABASE)
	{
		usError = DevioRedundancyDatabase( pRequest );

		// liberation du semaphore global de transfert de base
		if( ReleaseSemaphore( sRedundancy.hDevIOSendDBRedundancy, 1, NULL ))
		{
			DevIORDLogMsg( "DevioRedundancyAnalyseSend", "Clear global semaphore redundancy DB send" );
			usError = DEVIO_OK;
		}
		else
		{
			DWORD dw = GetLastError();
			DevIORDLogMsg( "DevioRedundancyAnalyseSend", "ERROR release semaphore %lu", dw );
			usError = (USHORT)dw;
		}
	}
	else
	{
		usError = MbxSend( achApiricSendTCP, usRid, pRequest, usLength, usPriority );
		if( usError )
			DevIORDLogMsg( "DevioRedundancyAnalyseSend", "MbxSend error %u", usError );
	}


return (usError);
}


USHORT DevioRedundancyStop (PSZ pszSource, USHORT usRid, PVOID pRequest, USHORT usLength, USHORT usPriority)
{
USHORT	usError = DEVIO_OK;
DWORD	dwExitCode;

	// une demande d'arret est issue de DevI/O : on arrete le Thread..qui remet à ZERO cet indicateur global
	sRedundancy.bDevioStopRequest = TRUE;

	// si connection
	if (sDevioRDClient.sDevioTCP.bConnected)
	{
		// si c'est un vrai stop issu de devio
		if (*(PUSHORT)pRequest == DEVIO_RID_STOP)
		{
			// envoi un message pour que le secours ne commute pas
			// ne passe par par le thread d'envoie pour l'arret
			DevIOSendTcpip (pszSource,
							usRid,
							pRequest,
							usLength,
							usPriority);

			DevIORDLogMsg ("DevioRedundancyStop", "Rescue server is NOT going to start");
		}
		else
			DevIORDLogMsg ("DevioRedundancyStop", "Rescue server is going to start");

		// deconnexion du serveur
		DevioDisconnectTCPIP (&sDevioRDClient.sDevioTCP.skSocketService);
	}

	if (sRedundancy.bTimerLife)
	{
		StopTimer (sRedundancy.usIdxTimerLife);
		DesAllocTimer (sRedundancy.usIdxTimerLife);
	}

	if (sRedundancy.hMainThread)
	{
		while (sRedundancy.bDevioStopRequest)
		{
			// petite attente Histoire de faire simple et efficace
			Sleep (100);
		}
						
		if (GetExitCodeThread (sRedundancy.hMainThread, &dwExitCode))
		{
			// le thread est-il arrété ?
			if (dwExitCode != STILL_ACTIVE )
			{
				// le thread est arrete: libere le handle
				CloseHandle (sRedundancy.hMainThread);
			}
			else
			{
				usError = DEVIO_SYSTEM_ERROR;
			}
		}
		else
		{
			usError = DEVIO_SYSTEM_ERROR;
		}
	}

return (usError);
}


VOID HandlerTimerLife (USHORT usIdxTimer, PVOID pvCtxtTimer)
{
USHORT	usError = DEVIO_OK;
CHAR	achApiricName[LENMNEMO + 1];
USHORT	usRequest = DEVIO_RID_RD_LIFE;

	// tuer tous les process DevIO
	DevioRedundancyKillProc ("HandlerTimerLife", TRUE);

	// liberer le semaphore global de transfert de base au cas ou
	if( ReleaseSemaphore( sRedundancy.hDevIOSendDBRedundancy, 1, NULL ))
	{
		DevIORDLogMsg( "HandlerTimerLife", "Clear global semaphore redundancy DB send" );
	}
	else
	{
		DWORD dw = GetLastError();
		DevIORDLogMsg( "HandlerTimerLife", "ERROR release semaphore %lu", dw );
	}

	// le module s'envoie un propre message d'arret
	sprintf (achApiricName, "%s", sRedundancy.achInternalName);
	DevIORDLogMsg ("HandlerTimerLife", "Send AUTO Stop message");
	usError = MbxSend (achApiricName, DEVIO_RID_STOP, &usRequest, sizeof(USHORT), DEVIO_PRIORITY_HIGHT);

	DevIOScreenMsg (DEVIO_SCR_RED, "\nTimeOut DevIO: error %hu stop redundancy module: %s",
					usError,
					sRedundancy.achInternalName);
	DevIORDLogMsg ("HandlerTimerLife", "TimeOut DevIO: error %hu stop redundancy module: %s",
					usError,
					sRedundancy.achInternalName);

}


VOID DevioRedundancyMainLoopClient ()
{
USHORT	usError;
UCHAR	pszSource[DEVIO_NAME_LAYER + 1];// émetteur de la requête
USHORT	usRid;							// identifiant de la requête.
USHORT	usLength;						// longueur de la requête
USHORT	usPriority;						// priorité de la requête
ULONG	ulId;							// Identifiant unique de la requete.	
PVOID	pRequest;						// pointeur sur les requêtes reçues.
ULONG	ulMessageLife;

	do
	{
		// on est déclaré dans le système DEVIO
		// on se place à l'écoute de demandes issues du serveur
		usError = DevIOReqWait (sRedundancy.achInternalName,
								pszSource,
								&usRid,
								&usLength,
								&usPriority,
								&ulId,
								DEVIO_REQUEST_WAIT);

		if (usError == DEVIO_OK)
		{
			// on alloue la taille
			pRequest = DevIOMemAlloc ((ULONG)usLength);

			if (pRequest)
			{
				// une requête reçue: on la lit
				usError = DevIOReqReceiveId (sRedundancy.achInternalName,
											 pszSource,
											 &usRid,
											 pRequest,
											 &usLength,
											 &usPriority,
											 ulId);
			
				if (!usError)
				{
					//DevIOScreenMsg (DEVIO_SCR_BLACK, "\nReceive message from DevIO Server: RID %u", usRid);
					// dump du message du serveur
					//DevIOScreenReq (DEVIO_RESPONSE, usRid, pRequest);

					switch (usRid)
					{
					case DEVIO_RID_STOP:
						// si le timer de vie tourne:
						if (TimerRunning(sRedundancy.usIdxTimerLife))
						{
							// arret du timer
							DevIOScreenMsg (DEVIO_SCR_BLACK, "\nStop Timer: %hu", sRedundancy.usIdxTimerLife);
							StopTimer (sRedundancy.usIdxTimerLife);
						}

						// sur le client TCP (serveur principal), un arret entraine l'arret du module
						usError = DevioRedundancyStop ( pszSource,
														usRid,
														pRequest,
														usLength,
														usPriority);
						break;

					case DEVIO_RID_RD_LIFE:
						//DevIORDLogMsg ("DevioRedundancyMainLoopClient", "Receive Message Life %lu", *((PULONG)pRequest));
						// si pas de synchro en cours pendant la connection ( surveillance arretee par
						// la creation du ZIP mais pas dans ce thread: ne pas la reactivee pour l'instant)
						if( !sRedundancy.bConnectSynchroInProgress )
						{
							// si surveillance de DevIO
							if (sRedundancy.ulRDWatchdogDevio)
							{
								// si reception pour la 1ere fois: creation du timer
								// on ne sait pas quand la 1ere reception aura lieue
								// depend de la taille de la base a charger dans le serveur
								if (!sRedundancy.bTimerLife)
								{
									ulMessageLife = *((PULONG)pRequest); //init pour eviter le 1er message d'erreur de delai

									usError = AllocTimer (HandlerTimerLife, &sRedundancy.usIdxTimerLife, TIMER_LIFE_RESOLUTION, NULL);
									if (!usError)
									{
										sRedundancy.bTimerLife = TRUE;
										DevIOScreenMsg (DEVIO_SCR_BLACK, "\nAllocation Timer OK: %hu", sRedundancy.usIdxTimerLife);
										DevIORDLogMsg ("DevioRedundancyMainLoopClient", "Allocation Timer OK: %hu", sRedundancy.usIdxTimerLife);
									}
									else
									{
										DevIOScreenMsg (DEVIO_SCR_RED, "\nError allocation Timer");
										DevIORDLogMsg ("DevioRedundancyMainLoopClient", "Error allocation Timer");
									}
								}
								else
								{
									// arret du timer
									//DevIOScreenMsg (DEVIO_SCR_BLACK, "\nStop Timer: %hu", usIdxTimerLife);
									StopTimer (sRedundancy.usIdxTimerLife);
								}

								// (re)lance du timer
								if (sRedundancy.bTimerLife)
								{
									ulMessageLife = *((PULONG)pRequest) - ulMessageLife;

									if( ulMessageLife > DELAY_MESSAGE_LIFE_MSG )
										DevIORDLogMsg ("DevioRedundancyMainLoopClient", "Big delay between message life reception: %lu seconds", ulMessageLife );

									ulMessageLife = *((PULONG)pRequest);

									//DevIOScreenMsg (DEVIO_SCR_BLACK, "\nStart Timer: %hu", usIdxTimerLife);
									if (StartTimer (sRedundancy.usIdxTimerLife, FALSE, sRedundancy.ulRDWatchdogDevio))
									{
										DevIOScreenMsg (DEVIO_SCR_RED, "\nError Start Timer: %hu", sRedundancy.usIdxTimerLife);
										DevIORDLogMsg ("DevioRedundancyMainLoopClient", "Error Start Timer: %hu", sRedundancy.usIdxTimerLife );
									}
								}
							}
						}
						else
							DevIORDLogMsg ("DevioRedundancyMainLoopClient", "Life message ignored: initial synchronization" );

						break;

					default:
						// transfert de la requete vers le serveur de secours
						// si connecte et pret
						// remplace la source par le nom du serveur pour identification

						if (sDevioRDClient.sDevioTCP.bConnected)
						{
							if (!sDevioRDClient.bRedundancy)
							{
								DevIOScreenMsg (DEVIO_SCR_RED, "\nWaiting for backup server to be ready ...");
							}
							// connexion OK mais necessite d'attendre que la base de secours soit prete

							// plus necessaire: les messages s'empilent dans le thread d'envoie TCP
							/*while (!sDevioRDClient.bRedundancy)
							{
								Sleep (200);
							}*/

							DevIOScreenMsg (DEVIO_SCR_BLACK, "\nTransmit message from DevIO server ...");

							usError = DevioRedundancyAnalyseSend (pszSource, usRid, pRequest, usLength, usPriority);

						}
						else
						{
							if (usRid == DEVIO_RID_RD_DATABASE)
							{
								// liberation du semaphore global de transfert de base
								if( ReleaseSemaphore( sRedundancy.hDevIOSendDBRedundancy, 1, NULL ))
								{
									DevIORDLogMsg( "DevioRedundancyMainLoopClient", "Clear global semaphore redundancy DB send" );
									usError = DEVIO_OK;
								}
								else
								{
									DWORD dw = GetLastError();
									DevIORDLogMsg( "DevioRedundancyMainLoopClient", "ERROR release semaphore %lu", dw );
									usError = (USHORT)dw;
								}
							}
						}
						break;
					}
				}

				// on libère le service 
				DevIOMemFree (pRequest);
			}
		}

	} while (((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA)) && (usRid != DEVIO_RID_STOP));

}


VOID DevioRedundancyMainLoopServer ()
{
USHORT	usError;
UCHAR	pszSource[DEVIO_NAME_LAYER + 1];// émetteur de la requête
USHORT	usRid;							// identifiant de la requête.
USHORT	usLength;						// longueur de la requête
USHORT	usPriority;						// priorité de la requête
ULONG	ulId;							// Identifiant unique de la requete.	
PVOID	pRequest;						// pointeur sur les requêtes reçues.
USHORT	usIndex;
CHAR	cKey = 0;
ULONG	ulMessageLife;

	/*do
	{
		if (kbhit())
		{
			cKey = getch ();
		}

		// attente pour ne pas consommer de process
		Sleep (1000);

	} while (cKey != 27);*/

	do
	{
		// on est déclaré dans le système DEVIO
		// on se place à l'écoute de demandes issues du serveur
		usError = DevIOReqWait (sRedundancy.achInternalName,
								pszSource,
								&usRid,
								&usLength,
								&usPriority,
								&ulId,
								DEVIO_REQUEST_WAIT);

		if (usError == DEVIO_OK)
		{
			// on alloue la taille
			pRequest = DevIOMemAlloc ((ULONG)usLength);

			if (pRequest)
			{
				// une requête reçue: on la lit
				usError = DevIOReqReceiveId (sRedundancy.achInternalName,
											 pszSource,
											 &usRid,
											 pRequest,
											 &usLength,
											 &usPriority,
											 ulId);
			
				if (!usError)
				{
					//DevIOScreenMsg (DEVIO_SCR_BLACK, "\nReceive message from DevIO Server: RID %u", usRid);
					// dump du message du serveur
					//DevIOScreenReq (DEVIO_RESPONSE, usRid, pRequest);

					switch (usRid)
					{
					case DEVIO_RID_STOP:
						// si le timer de vie tourne:
						if (TimerRunning(sRedundancy.usIdxTimerLife))
						{
							// arret du timer
							DevIOScreenMsg (DEVIO_SCR_BLACK, "\nStop Timer: %hu", sRedundancy.usIdxTimerLife);
							StopTimer (sRedundancy.usIdxTimerLife);
						}

						// sur le serveur TCP (serveur secours), un arret n'entraine pas l'arret du module
						// car secours d'autres serveurs principaux
						// memo de l'arret de la base en cours
						sRedundancy.bServerStarted = FALSE;

						// le module devient independant de DevIO
						sRedundancy.bDevIOOpen = FALSE;

						// recherche du client eventuel
						if (sRedundancy.usNumberClient)
						{
							for (usIndex = 0; usIndex < sRedundancy.usNumberClient; usIndex++)
							{
								psDevioRDServer[usIndex].bRDServerStarted = FALSE;
							}
						}

						if (usLength == 2 && *(PUSHORT)pRequest != DEVIO_RID_STOP)
						{
							// si le STOP est envoye par le module de redondance (serveur secours),
							// il est peut être receptionne trop tot par DevIO pendant sa phase d'init
							// Du coup, des couches sont peut etre pas arrete par DevIO.
							// les tuer ici par securite pour les liberer
							DevioRedundancyKillProc ("DevioRedundancyMainLoopServer", FALSE);
						}
						break;

					case DEVIO_RID_RD_LIFE:
						//DevIORDLogMsg ("DevioRedundancyMainLoopClient", "Receive Message Life %lu", *((PULONG)pRequest));
						// si surveillance de DevIO
						if (sRedundancy.ulRDWatchdogDevio)
						{
							// si reception pour la 1ere fois: creation du timer
							// on ne sait pas quand la 1ere reception aura lieue
							// depend de la taille de la base a charger dans le serveur
							if (!sRedundancy.bTimerLife)
							{
								ulMessageLife = *((PULONG)pRequest); //init pour eviter le 1er message d'erreur de delai

								usError = AllocTimer (HandlerTimerLife, &sRedundancy.usIdxTimerLife, TIMER_LIFE_RESOLUTION, NULL);
								if (!usError)
								{
									sRedundancy.bTimerLife = TRUE;
									DevIOScreenMsg (DEVIO_SCR_BLACK, "\nAllocation Timer OK: %hu", sRedundancy.usIdxTimerLife);
									DevIORDLogMsg ("DevioRedundancyMainLoopServer", "Allocation Timer OK: %hu", sRedundancy.usIdxTimerLife);
								}
								else
								{
									DevIOScreenMsg (DEVIO_SCR_RED, "\nError allocation Timer");
									DevIORDLogMsg ("DevioRedundancyMainLoopServer", "Error allocation Timer");
								}
							}
							else
							{
								// arret du timer
								//DevIOScreenMsg (DEVIO_SCR_BLACK, "\nStop Timer: %hu", usIdxTimerLife);
								StopTimer (sRedundancy.usIdxTimerLife);
							}

							// (re)lance du timer
							if (sRedundancy.bTimerLife)
							{
								ulMessageLife = *((PULONG)pRequest) - ulMessageLife;

								if( ulMessageLife > DELAY_MESSAGE_LIFE_MSG )
									DevIORDLogMsg ("DevioRedundancyMainLoopServer", "Big delay between message life reception: %lu seconds", ulMessageLife );

								ulMessageLife = *((PULONG)pRequest);

								//DevIOScreenMsg (DEVIO_SCR_BLACK, "\nStart Timer: %hu", usIdxTimerLife);
								if (StartTimer (sRedundancy.usIdxTimerLife, FALSE, sRedundancy.ulRDWatchdogDevio))
								{
									DevIOScreenMsg (DEVIO_SCR_RED, "\nError Start Timer: %hu", sRedundancy.usIdxTimerLife);
									DevIORDLogMsg ("DevioRedundancyMainLoopServer", "Error Start Timer: %hu", sRedundancy.usIdxTimerLife);
								}
							}
						}
						break;
					
					default:
						// rien
						break;
					}
				}

				// on libère le service 
				DevIOMemFree (pRequest);
			}
		}

	} while ((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

}


DWORD WINAPI ThreadDevioSendTCP( LPVOID unused )
{
USHORT	usError;
UCHAR	pszSource[DEVIO_NAME_LAYER + 1];// émetteur de la requête
USHORT	usRid;							// identifiant de la requête.
USHORT	usLength;						// longueur de la requête
USHORT	usPriority;						// priorité de la requête
ULONG	ulId;							// Identifiant unique de la requete.	
PVOID	pRequest;						// pointeur sur les requêtes reçues.

	do
	{
		// on est déclaré dans le système DEVIO; on se place à l'écoute de demandes issues du serveur
		usError = DevIOReqWait( achApiricSendTCP,
								pszSource,
								&usRid,
								&usLength,
								&usPriority,
								&ulId,
								DEVIO_REQUEST_WAIT );

		if( usError == DEVIO_OK )
		{
			// on alloue la taille
			pRequest = DevIOMemAlloc( (ULONG)usLength );

			if( pRequest )
			{
				// une requête reçue: on la lit
				usError = DevIOReqReceiveId( achApiricSendTCP,
											 pszSource,
											 &usRid,
											 pRequest,
											 &usLength,
											 &usPriority,
											 ulId );
			
				if( !usError )
					DevIOSendTcpip( pszSource, usRid, pRequest, usLength, usPriority );

				//DevIORDLogMsg( "ThreadDevioSendTCP", "Send source %s error %u", pszSource, usError );

				// on libère le service 
				DevIOMemFree( pRequest );
			}
		}

	} while ((( usError == DEVIO_OK ) || ( usError == DEVIO_NO_DATA )));

	DevIORDLogMsg( "ThreadDevioSendTCP", "End of sending TCP messages" );

return( 0 );
}


VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT	usCmp = 0;
		USHORT	usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
		DWORD	dwThreadID, dwExitCode;
		BOOL	bOpen = FALSE;
		CHAR	achSem[MAX_PATH];
		
		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).

		memset( &sRedundancy, 0, sizeof( S_DEVIO_REDUNDANCY ));

		DevIOScreenSet (TRUE); // à l'init on force l'affichage mode DEBUG...

		while (usCmp < Argc)
		{
			if (_stricmp (Argv[usCmp], "-SERVER") == 0)
			{
				// en argument le nom du serveur
				// Ce nom doit être mémorisé.
				strcpy (sRedundancy.sDevioMainRD.achServerName, Argv[usCmp+1]);
				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], "-NAME") == 0)
			{
				// en argument leur nom (Ce nom doit être mémorisé)
				strcpy(sRedundancy.achInternalName, Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen (sRedundancy.achInternalName, sRedundancy.sDevioMainRD.achServerName);

				// attache a DevIO (important pour le secours)
				sRedundancy.bDevIOOpen = TRUE;

				bOpen = TRUE;

				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], "-HSERVER") == 0)
			{
				// en argument le handle du process DevIO
				sRedundancy.hDevioServer = (HANDLE)atol(Argv[usCmp+1]);
				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], "-PID") == 0)
			{
				PCHAR pchStopString;
				// en argument le PID du process DevIO
				sRedundancy.dwServerPID = (DWORD)strtoul( Argv[usCmp+1], &pchStopString, 10 );
				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], "-BASE") == 0)
			{
				strcpy (sRedundancy.achLocalDatabase, Argv[usCmp+1]);
				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], "-BIN") == 0)
			{
				strcpy (sRedundancy.achBin, Argv[usCmp+1]);
				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], KEYCMD_RD_CLIENT) == 0)
			{
				sRedundancy.sRedundancy = (SHORT)atoi(Argv[usCmp+1]);
				usCmp += 1;
				sRedundancy.bBackupServer = FALSE;
			}

			if (_stricmp (Argv[usCmp], KEYCMD_RD_SERVER) == 0)
			{
				sRedundancy.sRedundancy = (SHORT)atoi(Argv[usCmp+1]);
				usCmp += 1;
				sRedundancy.bBackupServer = TRUE;
			}

			if (_stricmp(Argv[usCmp], KEYCMD_RD_PORT) == 0)
			{
				sRedundancy.iIpPortListen = atoi(Argv[usCmp+1]);
				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], KEYCMD_RD_HOST) == 0)
			{
				// si secours, le mot cle apparait mais rien ne suit
				//if (!sRedundancy.bBackupServer)
				{
					strcpy (sRedundancy.achRDHostName, Argv[usCmp+1]);
					usCmp += 1;
				}
			}

			if (_stricmp (Argv[usCmp], KEYCMD_RD_IP) == 0)
			{
				// si secours, le mot cle apparait mais rien ne suit
				if (!sRedundancy.bBackupServer)
				{
					strcpy (sRedundancy.achRDHostIP, Argv[usCmp+1]);
					usCmp += 1;
				}
			}

			if (_stricmp (Argv[usCmp], KEYCMD_RD_WD) == 0)
			{
				sRedundancy.ulRDWatchdogDevio = atol(Argv[usCmp+1]) * 1000;
				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], KEYCMD_RD_OPTIONS) == 0)
			{
				sRedundancy.usOptions = (USHORT)atoi(Argv[usCmp+1]);
				usCmp += 1;
			}

			if (_stricmp (Argv[usCmp], KEYCMD_RD_DB) == 0)
			{
				strcpy (sRedundancy.sDevioMainRD.achRDDatabase, Argv[usCmp+1]);
				usCmp += 1;
			}

			usCmp += 1;
		}

		// traitement des options
		if (sRedundancy.usOptions & DEVIORDFLAG_LOG)
			sRedundancy.bLogOn = TRUE;
		if (sRedundancy.usOptions & DEVIORDFLAG_SNMP)
			sRedundancy.bSNMP = TRUE;
		if (sRedundancy.usOptions & DEVIORDFLAG_DBARCHIVE)
			sRedundancy.bArchiveMainDB = TRUE;

		DevioSetGetPathSameLevel (sRedundancy.achBin, DEVIO_PATH_LOG, sRedundancy.achLog);

		// port IP par defaut si pas precise
		if (sRedundancy.iIpPortListen == 0)
		{
			// port par defaut
			sRedundancy.iIpPortListen = DEVIO_DEFAULT_PORT_IP_LISTEN;
		}

		DevioRedundancyGetComputerName (sRedundancy.achHostName);

		// version 
		DevIOScreenMsg (DEVIO_SCR_RED, "(c) TECHNILOG 1999-2007 DevIO Redundancy \n%s",
						pszVersion);

		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nHost name       <%s> ", sRedundancy.achHostName);
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nServer:         <%s> ", sRedundancy.sDevioMainRD.achServerName);
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nInternal name:  <%s> ", sRedundancy.achInternalName);
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nRedundancy:     <%hd> ", sRedundancy.sRedundancy);
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nIP Port:        <%d> ", sRedundancy.iIpPortListen);
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nMain Database:  <%s> ", sRedundancy.achLocalDatabase);
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nPath Bin:       <%s> ", sRedundancy.achBin);
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nRD host name:   <%s> ", sRedundancy.achRDHostName);
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nRD host IP:     <%s> ", sRedundancy.achRDHostIP);

		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nArguments: ");
		for (usCmp = 0; usCmp < Argc; usCmp++)
		{
			DevIOScreenMsg (DEVIO_SCR_BLACK, " <%s>", Argv[usCmp]);
		}

		DevIOScreenMsg (DEVIO_SCR_RED, "\n <%s> Server DevIO %s\n",
						sRedundancy.achInternalName, DevIOStatus2Text(usError));

		DevIORDLogMsg ("main", "Redundancy started ...");

		DevIORDLogMsg ("main", "<%s> Server DevIO %s (%u)",
						sRedundancy.achInternalName, DevIOStatus2Text(usError), usError);

		DevIORDLogMsg( "main", "PID DevIO = %lu/%x", sRedundancy.dwServerPID, sRedundancy.dwServerPID );

		if (!usError)
		{
			// creation d'un semaphore global pour le transfert des bases
			if (sRedundancy.bBackupServer)
			{
				sprintf (achSem, "Global\\%s%c", DEVIO_HSEM_RD, DEVIO_RD_CHAR_SERVER_BACKUP);
			}
			else
			{
				sprintf (achSem, "Global\\%s%c", DEVIO_HSEM_RD, DEVIO_RD_CHAR_CLIENT_MAIN);
			}

			{
				SECURITY_DESCRIPTOR sSecurityDescriptor;      
				SECURITY_ATTRIBUTES sSecurityAttributs;

				// Initialisation du descripteur de sécurité
				InitializeSecurityDescriptor( &sSecurityDescriptor, SECURITY_DESCRIPTOR_REVISION );      
				// Ajout d'une liste de contrôle d'accès nulle
				SetSecurityDescriptorDacl( &sSecurityDescriptor, TRUE, (PACL)NULL, FALSE );      
				
				// Positionnement du flag pour pouvoir hériter du handle
				sSecurityAttributs.bInheritHandle = TRUE;
				sSecurityAttributs.nLength = sizeof( SECURITY_ATTRIBUTES );
				sSecurityAttributs.lpSecurityDescriptor = &sSecurityDescriptor;

				sRedundancy.hDevIOSendDBRedundancy = CreateSemaphore( &sSecurityAttributs, 0, 1, achSem );
				if( sRedundancy.hDevIOSendDBRedundancy )
				{
					DevIORDLogMsg( "DevioRedundancyMainLoopClient", "Create global semaphore redundancy DB" );
					usError = DEVIO_OK;
				}
				else
				{
					DWORD dw = GetLastError();
					DevIORDLogMsg( "DevioRedundancyMainLoopClient", "ERROR create semaphore %lu", dw );
					usError = (USHORT)dw;
				}
			}

			if (!usError)
			{
				DevIORDLogMsg ("main", "Create global semaphore redundancy DB send: %s", achSem);

				// initialisation TCPIP
				usError = DevIOTCPIPSocketInit ();

				if (!usError)
				{
					// creation d'une protection pour le Zip/UnZip
					sRedundancy.hMutexUNZip = CreateMutex (NULL, FALSE, "MUTEX_UN_ZIP");

					if (sRedundancy.hMutexUNZip)
					{
						// selon le type de redondance et de serveur
						
						switch (sRedundancy.sRedundancy)
						{
						case DEVIO_RD_CANCEL:
						case DEVIO_RD_NO:
							// pour ne pas continuer
							usError = DEVIO_NO_OK;
							break;

						default:
							break;
						}

						if (!usError)
						{
							if (sRedundancy.bBackupServer == TRUE)
							{
								// creation d'une protection pour la réalisation d'un Devio Start
								sRedundancy.hMutexDevioStart = CreateMutex( NULL, FALSE, "MUTEX_DEVIO_START" );

								if( sRedundancy.hMutexDevioStart )
								{
									// allocation des clients
									psDevioRDServer = (PS_DEVIO_RD_SERVER)DevIOMemAlloc (NBMAX_MAIN_SERVER * sizeof(S_DEVIO_RD_SERVER));

									// serveur de secours
									DevIOScreenMsg (DEVIO_SCR_BLACK, "\nBACKUP SERVER\n");
									DevIORDLogMsg ("main", "BACKUP SERVER");

									usError = DevioRedundancyReadFileIni( sRedundancy.achBin );

									if( !sRedundancy.achCmdExternalUNZip[0] )
										DevIORDLogMsg( "main", "NO UNZip External Command" );

									// gestion dynamique de l'agent SNMP
									hSCManager = OpenSCManager (NULL, NULL, SC_MANAGER_CONNECT);

									if (!hSCManager)
									{
										// arret/demarrage service SNMP impossible a realiser
										sRedundancy.bSNMP = FALSE;
										DevIOScreenMsg (DEVIO_SCR_RED, "\nService manager connection error\n");
									}
									else
									{
										if (sRedundancy.bSNMP)
										{
											hSCSnmpService = OpenService (hSCManager, SNMP_SERVICE_NAME, SERVICE_START | SERVICE_STOP | SERVICE_QUERY_STATUS);
											if (!hSCSnmpService)
											{
												// arret/demarrage service SNMP impossible a realiser
												sRedundancy.bSNMP = FALSE;
												DevIOScreenMsg (DEVIO_SCR_RED, "\nOpen SNMP service error\n");
											}
										}

										hSCDevIOSvc = OpenService (hSCManager, sRedundancy.achServiceName, SERVICE_START | SERVICE_STOP | SERVICE_QUERY_STATUS);
										if (!hSCDevIOSvc)
										{
											// arret/demarrage service SNMP impossible a realiser
											DevIOScreenMsg (DEVIO_SCR_RED, "\nOpen %s service error\n", sRedundancy.achServiceName);
											bUseDevIOSvc = FALSE;
										}
									}

									// ouverture port d'ecoute et attente de connexion
									sRedundancy.hMainThread = DevIOCreateThread ((LPSECURITY_ATTRIBUTES)NULL,
																		0, 
																		ThreadDevIOListenAcceptTCPIP,
																		NULL, // paramètres du thread
																		0,
																		&dwThreadID);

									// au lancement du secours, une base est chargee mais on ne sait pas de quel 
									// client principal il s'agit. memo globale
									sRedundancy.bServerStarted = TRUE;

									if (sRedundancy.hMainThread)
									{
										DevioRedundancyMainLoopServer ();

										// arret des threads clients et deconnexions
										if (sRedundancy.usNumberClient)
										{
											for (usCmp = 0; usCmp < sRedundancy.usNumberClient; usCmp++)
											{
												DevioDisconnectTCPIP (&psDevioRDServer[usCmp].sDevioTCP.skSocketService);

												if (psDevioRDServer[usCmp].sDevioTCP.hThread)
												{
													if (GetExitCodeThread (psDevioRDServer[usCmp].sDevioTCP.hThread, &dwExitCode))
													{
														// le thread est-il arrété ?
														if (dwExitCode != STILL_ACTIVE )
														{
															// le thread est arrete: libere le handle
															CloseHandle (psDevioRDServer[usCmp].sDevioTCP.hThread);
														}
													}
													psDevioRDServer[usCmp].sDevioTCP.hThread = 0;
												}
											}
										}

										// on ne peut pas arreter le thread d'ecoute (fonction blocante) ??


										// pour arret
										//usError = DEVIO_NO_OK;

									}
									else
									{
										usError = DEVIO_SYSTEM_ERROR;
									}
								}
								else
								{
									usError = DEVIO_SYSTEM_ERROR;
									DevIORDLogMsg ( "main", "Create Mutex \"MUTEX_DEVIO_START\" error" );
								}
							}
							else
							{
								// serveur principal
								DevIOScreenMsg (DEVIO_SCR_BLACK, "\nMAIN SERVER\n");
								DevIORDLogMsg ("main", "MAIN SERVER");

								memset( &sDevioRDClient, 0, sizeof( S_DEVIO_RD_CLIENT ));

								// Lecture du fichier d'initialisation de la redondance qui contient tous les parametres necessaires
								usError = DevioRedundancyReadFileIni (sRedundancy.achBin);

								if( !sRedundancy.achCmdExternalUNZip[0] )
									DevIORDLogMsg( "main", "NO UNZip External Ccommand" );

								// nom du serveur principal
								strcpy (sRedundancy.sDevioMainRD.achHostName, sRedundancy.achHostName);

								// arguments de la base de registre
								DevioRedundancySearchInRegistry (sRedundancy.sDevioMainRD.achServerName, "ARGUMENTS", sRedundancy.sDevioMainRD.achArguments);

								DevIOScreenMsg (DEVIO_SCR_BLACK, "\n Registry arguments: <%s>", sRedundancy.sDevioMainRD.achArguments);

								// nom du partage
								sprintf (sRedundancy.sDevioMainRD.achSharePath, "\\\\%s\\%s",
										sRedundancy.sDevioMainRD.achHostName,
										DEVIO_REDUNDANCY_SHARE_NAME);

								memcpy (&sDevioRDClient.sDevioClientID, &sRedundancy.sDevioMainRD, sizeof(S_DEVIO_RD_ID));

								if (!usError)
								{
									// lance un thread pour la connexion au secours et les reprises de connexion
									sRedundancy.hMainThread = DevIOCreateThread ((LPSECURITY_ATTRIBUTES)NULL,
																		0, 
																		ThreadDevioConnectServerRedund,
																		NULL, // paramètres du thread
																		0,
																		&dwThreadID);

									// sur le client (pincipal) le serveur tourne forcement
									sRedundancy.bServerStarted = TRUE;

									if (!sRedundancy.hMainThread)
									{
										usError = DEVIO_SYSTEM_ERROR;
									}
									else
									{
										// creation d'un thread pour l'envoie des messages TCP
										// pour ne pas rester bloquer lors des buffers de reception pleins
										HANDLE hThreadSendTCP;
										DWORD dwThreadSendTCP;

										sprintf( achApiricSendTCP, "%s%s", sRedundancy.achInternalName, "TCP" );
										usError = MbxCreate( achApiricSendTCP, MBX_FIFO );
										DevIORDLogMsg( "main", "Create TCP sending box %s error %u", achApiricSendTCP, usError );
										if( !usError )
										{
											hThreadSendTCP = DevIOCreateThread( (LPSECURITY_ATTRIBUTES)NULL,
																				0, 
																				ThreadDevioSendTCP,
																				NULL, // paramètres du thread
																				0,
																				&dwThreadSendTCP );

											if( hThreadSendTCP )
												DevioRedundancyMainLoopClient();
											else
											{
												usError = DEVIO_SYSTEM_ERROR;
												DevIORDLogMsg( "main", "Create TCP sending thread error" );
											}
										}

										
									}
								}
							}
						}
					}
					else
					{
						usError = DEVIO_SYSTEM_ERROR;
					}

					if( CloseHandle( sRedundancy.hDevIOSendDBRedundancy ))
					{
						DevIORDLogMsg( "main", "Close global semaphore redundancy DB" );
					}
					else
					{
						DWORD dw = GetLastError();
						DevIORDLogMsg( "main", "ERROR close handle %lu", dw );
					}
				}
			}
			else
			{
				DevIORDLogMsg ("main", "Error %u create global semaphore redundancy DB send: %s", usError, achSem);
			}
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}