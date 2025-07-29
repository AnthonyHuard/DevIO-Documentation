/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DevioNetIP								*
 *   Nom du fichier                : DevioNetIPServer.c                     *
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

BOOL		bServer = FALSE;		// TRUE = Un serveur est deja créé
BOOL		bArret = FALSE;			// TRUE = Arret du serveur
S_SERVER_CONTEXT	G_sCtx;			// Contexte

extern		PS_SK_ADDR	psSkAddrList;
extern		USHORT		usNbAddr;
extern		USHORT		usNbAddrAlloc;
extern		ULONG		ulIDCnx;
extern		PMODBUS_RECV_CALLBACK pfRecvCallBack;

/****************************************************************************
 *                    Code des fonctions                                    *
 ****************************************************************************/

//----------------------------------------------------------------------------
//    FONCTION :
//       ThreadListenAccept()
//
//    DESCRIPTION :
//       Thread d'ouverture de connexion
//
//    PARAMETRES:
//		PVOID	:	Data passées en paramètres
//
//    CODE DE RETOUR :
//
//  Technilog Gif-sur-Yvette : S.MERIAUX
//----------------------------------------------------------------------------
DWORD WINAPI ThreadListenAccept( PVOID pvData )
{
USHORT		usError;
SOCKADDR	remoteCliAddr;
INT			iAddrLength;
DWORD		dwThreadRecv;		// ID du thread de reception
HANDLE		hThreadRecv;		// Handle du thread de réception
SOCKET		skCommSocket;		// Socket de communication
S_SERVER	sServer;
S_RECEIVE	sRecv;
USHORT		usCmp;
USHORT		usMaxCnxNb = 0;

	sServer = *(PS_SERVER)pvData;

	// Mise en écoute sur le port
	usError = listen(G_sCtx.skSocket, SOMAXCONN);

	if( !usError )
	{
		if( sServer.usMaxCnxNb != 0 )
			usMaxCnxNb = sServer.usMaxCnxNb;
		else
			usMaxCnxNb = DEFAULT_CNX_NUMBER;

		iAddrLength = sizeof(remoteCliAddr);
		while( !bArret )
		{
			// S'il y a trop de client connectés,
			// Il faut attendre qu'une place se libère
			if( G_sCtx.usNbClient < usMaxCnxNb )
			{
				// Attente d'une connexion entrante...
				skCommSocket = accept( G_sCtx.skSocket, 
										 &remoteCliAddr,
										 &iAddrLength);
				
				if( skCommSocket != INVALID_SOCKET )
				{
					// On rajoute cette socket dans la liste
					AddSocketAddress( skCommSocket, DEVIO_UNSIGNIFIANT_S, ulIDCnx  );
					ulIDCnx += 1;
					
					usCmp=0;
					while( usCmp < usNbAddrAlloc )
					{
						if( psSkAddrList[usCmp].skSocket == skCommSocket )
						{
							sRecv.usModbusAddr = psSkAddrList[usCmp].usModbusAddr;
							sRecv.ulCnxHdle = psSkAddrList[usCmp].ulCnxHdle;
							break;
						}
						usCmp++;
					}
					
					G_sCtx.usNbClient+=1;

					sRecv.usByteNumber = 0;
					sRecv.pbyData = NULL;
					sRecv.usStatus = DEVIO_EQUIPMENT_CONNECTION;
					// On previent l'appli du dessus qu'un client se connecte
					pfRecvCallBack( sRecv );
					
					// Lancement du thread de réception
					hThreadRecv = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
											0, 
											ThreadRecv,
											&skCommSocket, // paramètres du thread
											0,&dwThreadRecv);
					Sleep(100);
				}
			}
			else
				Sleep( 1000 );
		}
	}

	return 0;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       DevIOModbusTCPStartServer()
//
//    DESCRIPTION :
//       Création d'un serveur TCP/IP (socket, bind, listen, accept)
//
//    PARAMETRES:
//		S_SERVER	:	Paramètres de création du serveur
//
//    CODE DE RETOUR :
//		USHORT	:	Code erreur DevI/O
//
//  Technilog Gif-sur-Yvette : S.MERIAUX
//----------------------------------------------------------------------------
DEVIOMBUSTCP USHORT	DevIOModbusTCPStartServer( S_SERVER sServer )
{	
USHORT		usError = DEVIO_OK;
WORD		wVersionVoulue;
WSADATA		wsaData;
INT			iErreur;
SOCKADDR_IN	sinTCPAdresseSocket;
BOOL		bOption;

	if( !bServer )
	{
		wVersionVoulue = MAKEWORD(TCPIP_SOCKETVERSION_H,TCPIP_SOCKETVERSION_L);

		/** négociation avec la DLL sur l'emploi du numéro de version des fonctions Windows Socket **/
		iErreur = WSAStartup(wVersionVoulue, &wsaData);
		
		if( !iErreur )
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
				G_sCtx.skSocket = socket(AF_INET, SOCK_STREAM, 0);

				if (G_sCtx.skSocket != INVALID_SOCKET)
				{
					// positionnement de la structure d'adresse 
					sinTCPAdresseSocket.sin_family = AF_INET;
					sinTCPAdresseSocket.sin_addr.s_addr = htonl(INADDR_ANY);
					if( sServer.usPort == DEVIO_UNSIGNIFIANT_S )
						sinTCPAdresseSocket.sin_port = htons(DEFAULT_PORT);	
					else
						sinTCPAdresseSocket.sin_port = htons(sServer.usPort);	
					strncpy(sinTCPAdresseSocket.sin_zero, "00000000", 8);
					
					bOption = TRUE;
					usError = setsockopt (G_sCtx.skSocket,
										  SOL_SOCKET,
										  SO_REUSEADDR, 
										  (char *) &bOption,
										  sizeof (bOption));

					usError = setsockopt (G_sCtx.skSocket,
										  SOL_SOCKET,
										  SO_KEEPALIVE, 
										  (char *) &bOption,
										  sizeof (bOption));

					// attachement de la socket à une adresse
					usError = bind(G_sCtx.skSocket, (PSOCKADDR)&sinTCPAdresseSocket, sizeof(sinTCPAdresseSocket));
					
					if (!usError)
					{
						// Init
						G_sCtx.usNbClient = 0;

						// Lancement du thread de listen/accept
						G_sCtx.hThreadListen = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
												0, 
												ThreadListenAccept,
												&sServer, // paramètres du thread
												0,&G_sCtx.dwThreadListen);

						if( G_sCtx.hThreadListen == NULL )
							usError = DEVIO_SYSTEM_ERROR;
					}
					else
						usError = DEVIO_ACCES_DENIED;
				}
				else
					usError = DEVIO_ERROR_OPEN;
			}
		}
		else
			usError = DEVIO_SYSTEM_ERROR;
	}

	return usError;
}