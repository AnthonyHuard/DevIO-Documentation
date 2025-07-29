/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DevioNetIP								*
 *   Nom du fichier                : DevioNetIPClient.c                     *
 *   Numero de version             : 0.01                                   *
 *   Date de derniere modification : 15/12/03                               *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *   Description :														    *
 *				                                                            *
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 15/12/03     |   0.00  |  SM    | Creation                           | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************
 * | Date         | Ver.Rev | Verificateur				                  | *
 * |--------------|---------|---------------------------------------------| *
 * | 00/00/00     |   0.00  |  ED                                     	  | *
 * |              |         |                                             | *
 ****E5**********************************************************************
 *                                                                          *
 * Liste des fonctions du fichier :                                         *
 *                                                                          *
 ****E6**********************************************************************/

/****************************************************************************
 *                    Liste des Includes                                    *
 ****************************************************************************/
#define _DEVIO_MBUS_TCP_

#include <windows.h>
#include <io.h>
// include C
#include <string.h>
#include <conio.h>
#include <stdio.h>
#include <math.h>
#include <process.h>
#include <time.h>
#include <stdlib.h>
#include <winbase.h> 
#include <string.h>
#include <malloc.h>
#include <sys/types.h>
#include <sys/stat.h>
// include 
#include "DevIOCreateThread.h"
#include <servren.h>
#include <serv.h>
#include <lnk.h>
#include <apitr.h>

#include "motauto.h"        // Moteur d'automate

// include Devio
#include <Devio.h>
#include <DevioKit.h>

// include du module
#include "DevioNetIP.h"

 /****************************************************************************
 *                    Liste des Declarations globales                       *
 ****************************************************************************/

extern	ULONG		ulIDCnx;
extern	S_SERVER_CONTEXT	G_sCtx;			// Contexte
extern	USHORT		G_usMaxRetry;
extern	ULONG		G_ulTimeoutResponse;

/****************************************************************************
 *                    Code des fonctions                                    *
 ****************************************************************************/


//----------------------------------------------------------------------------
//    FONCTION :
//       DevIOModbusTCPConnect()
//
//    DESCRIPTION :
//       Connexion à un serveur TCP/IP (socket, connect)
//
//    PARAMETRES:
//		S_CONNECT	:	Paramètres de connexion
//
//    CODE DE RETOUR :
//		USHORT	:	Code erreur DevI/O
//
//  Technilog Gif-sur-Yvette : S.MERIAUX
//----------------------------------------------------------------------------
DEVIOMBUSTCP USHORT	DevIOModbusTCPConnect( S_CONNECT sCnx )
{
USHORT			usError = DEVIO_OK;
SOCKADDR_IN		remoteServAddr;
ULONG			ipaddr;
PHOSTENT		psHost;
BOOL			bOption;
HANDLE			hThread;
DWORD			dwThreadID;
INT				iError;
SOCKET			skTCPSocket;
WORD			wVersionVoulue;
WSADATA			wsaData;

	wVersionVoulue = MAKEWORD(TCPIP_SOCKETVERSION_H,TCPIP_SOCKETVERSION_L);

	/** négociation avec la DLL sur l'emploi du numéro de version des fonctions Windows Socket **/
	iError = WSAStartup(wVersionVoulue, &wsaData);

	if( !iError )
	{
		/** si la version sur laquelle a abouti la négociation est différente de 1.1 **/
		if ( LOBYTE(wsaData.wVersion) != TCPIP_SOCKETVERSION_L || 
			HIBYTE(wsaData.wVersion) != TCPIP_SOCKETVERSION_H)
		{
			//** on termine l'utilisation de la DLL Windows Socket **/
			WSACleanup();
			usError = DEVIO_SYSTEM_ERROR ;
		}
		else
		{	
			// Création de la socket TCP
			skTCPSocket = socket(AF_INET, SOCK_STREAM, 0);

			if (skTCPSocket == INVALID_SOCKET)
				usError = DEVIO_SYSTEM_ERROR;
			else
			{		
				bOption = TRUE;
				usError = setsockopt (skTCPSocket,
									  SOL_SOCKET,
									  SO_REUSEADDR, 
									  (char *) &bOption,
									  sizeof (bOption));
				
				usError = setsockopt (skTCPSocket,
									  SOL_SOCKET,
									  SO_KEEPALIVE, 
									  (char *) &bOption,
									  sizeof (bOption));

				// Récupération de l'adresse du serveur
				// L'adresse est de la forme 000.000.000.000
				ipaddr = inet_addr(sCnx.pszServerAddr);
				psHost = gethostbyaddr((PCHAR)&ipaddr, sizeof(ULONG), AF_INET );

				if(psHost==NULL) 
				{
					// L'adresse est une chaine de caractere (nom d'une machine)
					psHost = gethostbyname(sCnx.pszServerAddr);
				}
					
				if(psHost!=NULL) 
				{
					remoteServAddr.sin_family = psHost->h_addrtype;
					memcpy((PCHAR) &remoteServAddr.sin_addr.s_addr, 
					 psHost->h_addr_list[0], psHost->h_length);
					if( sCnx.usPort != DEVIO_UNSIGNIFIANT_S )
						remoteServAddr.sin_port = htons(sCnx.usPort);
					else
						remoteServAddr.sin_port = htons(DEFAULT_PORT);

					// Connexion TCP au serveur
					iError = connect(skTCPSocket, (PSOCKADDR)&remoteServAddr, sizeof(remoteServAddr));

					if( iError == SOCKET_ERROR )
					{
						//%MODIF
						iError = WSAGetLastError();
						shutdown(skTCPSocket, SD_SEND);
						closesocket(skTCPSocket);
						usError = DEVIO_EQUIPMENT_DISCONNECTION;
					}
					else
					{
						// On rajoute cette socket dans la liste
						AddSocketAddress( skTCPSocket, sCnx.usModbusAddr, ulIDCnx );
						*sCnx.pulCnxHdle = ulIDCnx;
						ulIDCnx += 1;

						// 25/07/2006 : Ajout du test suivant
						if(ulIDCnx == DEVIO_UNSIGNIFIANT)
						{
							ulIDCnx += 1;
						}

						G_sCtx.usNbClient=0;

						if( sCnx.usMaxRetry == 0 )
							G_usMaxRetry = DEFAULT_MAX_RETRY;
						else
							G_usMaxRetry = sCnx.usMaxRetry;

						if( sCnx.ulTimeoutResponse == 0 )
							G_ulTimeoutResponse = DEFAULT_TIMEOUT;
						else
							G_ulTimeoutResponse = sCnx.ulTimeoutResponse;

						// Attente message
						hThread = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
												0, 
												ThreadRecv,
												&skTCPSocket, // paramètres du thread
												0,&dwThreadID);

						Sleep(100);
						usError = DEVIO_EQUIPMENT_CONNECTION;
					}
				}
			}
		}
	}

	return usError;
}