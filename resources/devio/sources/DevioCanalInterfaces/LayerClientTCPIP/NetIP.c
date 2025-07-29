/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DevioNetIP								*
 *   Nom du fichier                : DevioNetIP.c	                        *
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
#include <servren.h>
#include <serv.h>
#include <lnk.h>
#include <apitr.h>

#include "motauto.h"        // Moteur d'automate


// include Devio
#include <Devio.h>
#include <DevioKit.h>

// include du module
#include "DevIOModbus.h"
#include "LayerClientTCPIP.h"
#include "DevioNetIP.h"
#include "DevIOModbus.h"

 /****************************************************************************
 *                    Liste des Declarations globales                       *
 ****************************************************************************/

PS_SK_ADDR	psSkAddrList = NULL;
USHORT		usNbAddr = 0;
USHORT		usNbAddrAlloc=0;
PMODBUS_RECV_CALLBACK pfRecvCallBack;
ULONG		ulIDCnx = 0;
USHORT		G_usReqNum=1;
USHORT		G_usMaxRetry;
ULONG		G_ulTimeoutResponse;
BOOL		G_bTimerStarted=FALSE;
ULONG		G_ulNbMsg=0;

S_SERVER_CONTEXT	G_sCtx;			// Contexte
extern DEVIOIEDLLINIT stInit;

/****************************************************************************
 *                    Code des fonctions                                    *
 ****************************************************************************/
VOID ModbusTCPIPNotifyEquipmentStatus(PSZ pszNameEquipment,
										USHORT usStatus)
{
	DEVIO_SRV_STATUS sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	sprintf(sSrvStatus.aucEquipmentAddress,"%s",pszNameEquipment);


	// identité de l'objet pour le serveur
	sprintf(sSrvStatus.sObjectId.aucName,"%s",pszNameEquipment);
	sSrvStatus.sObjectId.hObjectHandle = DEVIO_NO_HANDLE;
	sSrvStatus.sObjectId.usObjectType	= DEVIO_EQUIPMENT ;

	sSrvStatus.bHeritage = FALSE ;
	sSrvStatus.usHeritageState = DEVIO_OK;
	
	sSrvStatus.sStatus.usEquipment = usStatus ;

	// et faire suivre au serveur
	DevIOReqSend(stInit.aucInternalName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);
}
//----------------------------------------------------------------------------
//    FONCTION :
//       DevIOMobusDeclare()
//
//    DESCRIPTION :
//       Déclaration du nom d'une fonction à appeler en callback
//
//    PARAMETRES:
//		PMODBUS_RECV_CALLBACK	:	Nom de la fonction à appeler
//
//    CODE DE RETOUR :
//
//  Technilog Gif-sur-Yvette : S.MERIAUX
//----------------------------------------------------------------------------
VOID DevIOMobusDeclare( PMODBUS_RECV_CALLBACK pfModbusRecv )
{
	if( pfModbusRecv )
	{
		pfRecvCallBack = pfModbusRecv;
	}
}

//----------------------------------------------------------------------------
//    FONCTION :
//       DevIOModbusTCPDisconnect()
//
//    DESCRIPTION :
//       Déconnexion d'un serveur TCP/IP (closesocket)
//
//    PARAMETRES:
//		S_DISCONNECT	:	Paramètres de déconnexion
//
//    CODE DE RETOUR :
//		USHORT	:	Code erreur DevI/O
//
//  Technilog Gif-sur-Yvette : S.MERIAUX
//----------------------------------------------------------------------------
USHORT	DevIOModbusTCPDisconnect( PDEVIOIEDLLSENDRECEIVE psSend)
{
USHORT	usError = DEVIO_EQUIPMENT_DISCONNECTION;
USHORT	usCmp=0;
SOCKET	skSocket;
BOOL	bTrouve=FALSE;

	// On recherche la socket par rapport à l'adresse modbus ou l'id de connexion
	while( usCmp<usNbAddrAlloc)
	{
		if( strcmp(psSkAddrList[usCmp].pszAddr, psSend->aucEquipmentAddress)==0)
			
		{
			skSocket = psSkAddrList[usCmp].skSocket;
			psSkAddrList[usCmp].skSocket = 0;
			memset(psSkAddrList[usCmp].pszAddr,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
			psSkAddrList[usCmp].ulCnxHdle = DEVIO_UNSIGNIFIANT;
			usNbAddr--;
			if( usNbAddr == 0 )
			{
				MemFree( psSkAddrList );
				psSkAddrList = NULL;
				usNbAddrAlloc = 0;
			}

			bTrouve = TRUE;
			break;
		}
		usCmp++;
	}

	if( bTrouve )
	{
		shutdown(skSocket, SD_SEND);
		closesocket(skSocket);
		if( G_sCtx.usNbClient != 0 )
			G_sCtx.usNbClient-=1;
	}
	else
		usError = DEVIO_NOT_FOUND;

	return usError;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       ThreadTimer()
//
//    DESCRIPTION :
//       Timer de reprise des messages
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//
//  Technilog Gif-sur-Yvette : S.MERIAUX
//----------------------------------------------------------------------------
VOID ThreadTimer( PVOID pvData )
{
ULONG		ulLocalTime;
USHORT		usSkInd, usMsgInd;
INT			iNbCarSend;
S_RECEIVE	sRecv;

	// Tant qu'il reste des messages dont on attend la réponse
	// Et ce sur n'importe quelle socket
	while( G_ulNbMsg > 0 )
	{
		// On vérifie toutes les secondes si pour chaque socket tous les messages
		// N'ont pas dépassé le temps d'attente de réponse
		G_bTimerStarted = TRUE;
		Sleep( 1000 );

		if( G_ulNbMsg > 0 )
		{
			// Récupération de l'heure courante
			time( &ulLocalTime );

			// Pour toutes les sockets
			for( usSkInd=0; usSkInd < usNbAddrAlloc; usSkInd++ )
			{
				// Au cas où si on tombe sur un emplacement vide
				if( psSkAddrList[usSkInd].skSocket != 0 )
				{
					// Pour tous les messages
					for( usMsgInd=0; usMsgInd < psSkAddrList[usSkInd].usMsgNbAlloue; usMsgInd++ )
					{
						if( psSkAddrList[usSkInd].psMsgList[usMsgInd].pbyData != NULL )
						{
							// Si l'heure courante est supérieure à l'heure d'émission + le délai d'attente de la réponse
							if( ulLocalTime > ( psSkAddrList[usSkInd].psMsgList[usMsgInd].ulHoroSend + psSkAddrList[usSkInd].psMsgList[usMsgInd].ulTimeoutResponse) )
							{
								// Si on a pas deja renvoyé ce message usMaxRetry fois
								if( psSkAddrList[usSkInd].psMsgList[usMsgInd].usNbRetry < psSkAddrList[usSkInd].psMsgList[usMsgInd].usMaxRetry )
								{
									// Rémission du message
									iNbCarSend = send(psSkAddrList[usSkInd].skSocket, 
														psSkAddrList[usSkInd].psMsgList[usMsgInd].pbyData, 
														psSkAddrList[usSkInd].psMsgList[usMsgInd].ulDataSize, 0);

									if(iNbCarSend == SOCKET_ERROR)
									{
										
										psSkAddrList[usSkInd].psMsgList[usMsgInd].pRequest->psServerDevIORequest->sStatus.usEquipment = DEVIO_SYSTEM_ERROR;
										stInit.CallBackReceive(psSkAddrList[usSkInd].psMsgList[usMsgInd].pRequest);

										sRecv.usByteNumber = 0;
										sRecv.pbyData = NULL;
										sRecv.usStatus = DEVIO_SYSTEM_ERROR;
										sRecv.ulReqNum = psSkAddrList[usSkInd].psMsgList[usMsgInd].ulNumReq;
										// On previent l'appli du dessus qu'il y a eu une erreur
										//pfRecvCallBack( sRecv );

										// On supprime le message
										MemFree( psSkAddrList[usSkInd].psMsgList[usMsgInd].pbyData );
										psSkAddrList[usSkInd].psMsgList[usMsgInd].pbyData = NULL;
										psSkAddrList[usSkInd].usMsgNb--;
										if( psSkAddrList[usSkInd].usMsgNb == 0 )
										{
											MemFree( psSkAddrList[usSkInd].psMsgList );
											psSkAddrList[usSkInd].usMsgNbAlloue = 0;
										}
									}
									else
									{
										psSkAddrList[usSkInd].psMsgList[usMsgInd].usNbRetry++;
										psSkAddrList[usSkInd].psMsgList[usMsgInd].ulHoroSend = ulLocalTime;
									}
								}
								else
								{
									sRecv.usByteNumber = 0;
									sRecv.pbyData = NULL;
									sRecv.usStatus = DEVIO_MAX_ECHANGES;
									sRecv.ulReqNum = psSkAddrList[usSkInd].psMsgList[usMsgInd].ulNumReq;
									// On previent l'appli du dessus qu'il y a eu une erreur
									//pfRecvCallBack( sRecv );
									psSkAddrList[usSkInd].psMsgList[usMsgInd].pRequest->psServerDevIORequest->sStatus.usEquipment = DEVIO_TIMEOUT_RESPONSE;
									stInit.CallBackReceive(psSkAddrList[usSkInd].psMsgList[usMsgInd].pRequest);

									// On supprime le message
									MemFree( psSkAddrList[usSkInd].psMsgList[usMsgInd].pbyData );
									psSkAddrList[usSkInd].psMsgList[usMsgInd].pbyData = NULL;
									psSkAddrList[usSkInd].usMsgNb--;
									G_ulNbMsg--;
									if( psSkAddrList[usSkInd].usMsgNb == 0 )
									{
										MemFree( psSkAddrList[usSkInd].psMsgList );
										psSkAddrList[usSkInd].usMsgNbAlloue = 0;
									}
								}
							}							
						}
					}
				}
			}
		}
	}

	G_bTimerStarted = FALSE;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       DevIOModbusTCPSend()
//
//    DESCRIPTION :
//       Emission d'une trame Modbus en TCP/IP (Send)
//
//    PARAMETRES:
//		S_SEND	:	Paramètres d'émission
//
//    CODE DE RETOUR :
//		USHORT	:	Code erreur DevI/O
//
//  Technilog Gif-sur-Yvette : S.MERIAUX
//----------------------------------------------------------------------------
//USHORT	DevIOModbusTCPSend( S_SEND sSend )
USHORT	DevIOModbusTCPSend(PDEVIOIEDLLSENDRECEIVE psSend)
{
USHORT	usError = DEVIO_OK;
INT		iNbCarSend;
SOCKET	skSocket;
PBYTE	pbyData;
PUSHORT pusShort;
PUCHAR	pucChar;
ULONG	ulTrameSize=0;
USHORT	usCmp=0;
USHORT	usInd=0;
BOOL	bTrouve=FALSE;
USHORT	usReqNum;
HANDLE	hThread;
DWORD	dwThreadID;

	// On recherche la socket par rapport à l'adresse modbus ou l'id de connexion
	while( usCmp<usNbAddrAlloc)
	{
		if( strcmp(psSkAddrList[usCmp].pszAddr,psSend->aucEquipmentAddress)==0)
		{
			skSocket = psSkAddrList[usCmp].skSocket;
			bTrouve = TRUE;
			break;
		}
		usCmp++;
	}

	if( bTrouve )
	{
		// On rajoute l'entete
		ulTrameSize = psSend->usLength + HEADER_LEN;
		pbyData = MemAlloc( ulTrameSize );
		
		pusShort = (PUSHORT)pbyData;
		/*if( sSend.ulReqNum == 0 )
		{
			usReqNum = G_usReqNum;	// N° de requete
			G_usReqNum++;
		}
		else
			usReqNum = (USHORT)sSend.ulReqNum;
		*/
		usReqNum = G_usReqNum;
		*pusShort = usReqNum;
		G_usReqNum++;
		pusShort += 1;
		*pusShort = 0;	// Protocole (0=Modbus)
		pusShort += 1;
		*pusShort = psSend->usPDLLen+1;	// Taille de la trame + taille d'un octect (unit identifier)
		pusShort += 1;
		pucChar = (PUCHAR)pusShort;
		*pucChar = (CHAR)atoi(psSend->aucEquipmentAddress);	// Unit Identifier
		pucChar += 1;
		memcpy( pucChar, psSend->pucPDU, psSend->usPDLLen );	// Données

		// Envoi de la trame
		iNbCarSend = send(skSocket, pbyData, ulTrameSize, 0);

		if(iNbCarSend == SOCKET_ERROR)
			usError = DEVIO_SYSTEM_ERROR;

		
		bTrouve = FALSE;
		if( psSkAddrList[usCmp].usMsgNb == 0 )
		{
			psSkAddrList[usCmp].psMsgList = MemAlloc( sizeof( S_MSG_LIST ) );
			usInd = psSkAddrList[usCmp].usMsgNb;
			psSkAddrList[usCmp].usMsgNbAlloue = 1;
		}
		else
		{
			// Si on a plus d'emplacement alloue que de sauvegardés
			if( psSkAddrList[usCmp].usMsgNbAlloue > psSkAddrList[usCmp].usMsgNb )
			{
				// On recherche l'emplacement libre
				while( usInd < psSkAddrList[usCmp].usMsgNb )
				{
					if( psSkAddrList[usCmp].psMsgList[usInd].pbyData == NULL )
					{
						bTrouve = TRUE;
						break;
					}
					usInd++;
				}
			}

			// Si on a pas trouvé d'emplacement, on en créé un nouveau
			if( !bTrouve )
			{
				psSkAddrList[usCmp].psMsgList = MemRealloc( psSkAddrList[usCmp].psMsgList, (psSkAddrList[usCmp].usMsgNb+1)*sizeof( S_MSG_LIST ) );
				usInd = psSkAddrList[usCmp].usMsgNb;
				psSkAddrList[usCmp].usMsgNbAlloue += 1;
			}
		}

		psSkAddrList[usCmp].psMsgList[usInd].ulNumReq = (ULONG)usReqNum;
		time( &(psSkAddrList[usCmp].psMsgList[usInd].ulHoroSend) );
		psSkAddrList[usCmp].psMsgList[usInd].usNbRetry = 1;
		psSkAddrList[usCmp].psMsgList[usInd].ulDataSize = ulTrameSize;
		psSkAddrList[usCmp].psMsgList[usInd].pbyData = MemAlloc( ulTrameSize );
		memcpy( psSkAddrList[usCmp].psMsgList[usInd].pbyData, pbyData, ulTrameSize );
		psSkAddrList[usCmp].psMsgList[usInd].pRequest =  psSend;
		
		psSkAddrList[usCmp].psMsgList[usInd].usMaxRetry = G_usMaxRetry;
		
		
		psSkAddrList[usCmp].psMsgList[usInd].ulTimeoutResponse = G_ulTimeoutResponse;
		

		psSkAddrList[usCmp].usMsgNb++;
		G_ulNbMsg++;

		// START TIMER
		if( !G_bTimerStarted )
			hThread = CreateThread((LPSECURITY_ATTRIBUTES)NULL,
									0, 
									(LPTHREAD_START_ROUTINE)ThreadTimer,
									NULL, // paramètres du thread
									0,&dwThreadID);

		

		MemFree( pbyData );
	}
	else
		usError = DEVIO_NOT_FOUND;

	return usError;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       ThreadRecv()
//
//    DESCRIPTION :
//       Thread de réception de données via TCP/IP
//
//    PARAMETRES:
//		PVOID	:	Data passées en paramètres
//
//    CODE DE RETOUR :
//
//  Technilog Gif-sur-Yvette : S.MERIAUX
//----------------------------------------------------------------------------
/*
VOID ThreadRecv( PVOID pvData )
{
INT			iNbCarRecv;
ULONG		ulNbCarStocke=0;
ULONG		ulNbCar=0;
BYTE		byRecv[MAX_RECV_LEN];
//PBYTE		pbyData;
BYTE		byData[MAX_TRAME_LEN];
BOOL		bRecvArret=FALSE;
ULONG		ulRecvSize=MAX_RECV_LEN;
ULONG		ulLength;
PUSHORT		pusShort;
PUCHAR		pucChar;
SOCKET		skSocket;
S_RECEIVE	sRecv;
USHORT		usCmp;
USHORT		usInd;
BOOL		bFirstPassage=TRUE;
USHORT		usReqNum;
	
	// Récupération de la socket
	skSocket = *((SOCKET*)pvData);
	
	// Allocation du buffer de réception
	//pbyData = MemAlloc( ulRecvSize );

	while( !bRecvArret )
	{
		// Mise en attente de message
		iNbCarRecv = recv(skSocket, byRecv, MAX_RECV_LEN, 0);

		if(iNbCarRecv == SOCKET_ERROR || iNbCarRecv == 0 )
		{
			bRecvArret = TRUE;

			usCmp=0;
			while( usCmp < usNbAddrAlloc )
			{
				if( psSkAddrList[usCmp].skSocket == skSocket )
				{
					sRecv.usModbusAddr = psSkAddrList[usCmp].usModbusAddr;
					sRecv.ulCnxHdle = psSkAddrList[usCmp].ulCnxHdle;
					psSkAddrList[usCmp].skSocket = 0;
					psSkAddrList[usCmp].usModbusAddr = DEVIO_UNSIGNIFIANT;
					psSkAddrList[usCmp].ulCnxHdle = DEVIO_UNSIGNIFIANT;
					usNbAddr--;
					if( usNbAddr == 0 )
					{
						if( psSkAddrList[usCmp].usMsgNb != 0 )
						{
							for( usInd=0; usInd < psSkAddrList[usCmp].usMsgNbAlloue; usInd++ )
							{
								if( psSkAddrList[usCmp].psMsgList[usInd].pbyData != NULL )
									MemFree( psSkAddrList[usCmp].psMsgList[usInd].pbyData );
							}

							MemFree( psSkAddrList[usCmp].psMsgList );
						}
						MemFree( psSkAddrList );
						psSkAddrList = NULL;
						usNbAddrAlloc = 0;
					}
					break;
				}
				usCmp++;
			}

			sRecv.usByteNumber = 0;
			sRecv.pbyData = NULL;
			sRecv.usStatus = DEVIO_EQUIPMENT_DISCONNECTION;
			// On previent l'appli du dessus qu'on se déconnecte
			pfRecvCallBack( sRecv );

			shutdown(skSocket, SD_SEND);
			closesocket(skSocket);
		}
		else
		{
			//memcpy( &pbyData[ulNbCarStocke], byRecv, iNbCarRecv );
			memcpy( &byData[ulNbCarStocke], byRecv, iNbCarRecv );
			ulNbCar = iNbCarRecv;
			ulNbCar += ulNbCarStocke;

			do
			{
				//pusShort = (PUSHORT)pbyData;
				pusShort = (PUSHORT)byData;
				if( bFirstPassage )
				{
					usReqNum = *pusShort;
					pusShort += 2;
					ulLength = *pusShort + HEADER_LEN-1;
					pusShort += 1;
					pucChar = (PUCHAR)pusShort;
					pucChar += 1;
					bFirstPassage = FALSE;
				}
				else
				{
					pusShort += 3;
					pucChar = (PUCHAR)pusShort;
					pucChar += 1;
				}

				// Si la trame est complete
				if( ulNbCar >= ulLength )
				{
					// Recherche de l'adresse modbus et du handle de connexion
					// Par rapport à la socket
					usCmp=0;
					while( usCmp < usNbAddrAlloc )
					{
						if( psSkAddrList[usCmp].skSocket == skSocket )
						{
							sRecv.usModbusAddr = psSkAddrList[usCmp].usModbusAddr;
							sRecv.ulCnxHdle = psSkAddrList[usCmp].ulCnxHdle;
							break;
						}
						usCmp++;
					}

					// On vérifie si le message reçu n'est pas une réponse attendue
					usInd=0;
					while( usInd < psSkAddrList[usCmp].usMsgNbAlloue )
					{
						if( psSkAddrList[usCmp].psMsgList[usInd].ulNumReq == (ULONG)usReqNum )
						{
							G_ulNbMsg--;
							MemFree( psSkAddrList[usCmp].psMsgList[usInd].pbyData );
							psSkAddrList[usCmp].psMsgList[usInd].pbyData = NULL;
							psSkAddrList[usCmp].usMsgNb--;

							if( psSkAddrList[usCmp].usMsgNb == 0 )
							{
								MemFree( psSkAddrList[usCmp].psMsgList );
								psSkAddrList[usCmp].psMsgList = NULL;
								psSkAddrList[usCmp].usMsgNbAlloue = 0;
							}
							break;
						}
						usInd++;
					}

					sRecv.usByteNumber = (USHORT)(ulLength - HEADER_LEN);
					sRecv.pbyData = pucChar;
					sRecv.usStatus = DEVIO_OK;
					sRecv.ulReqNum = (ULONG)usReqNum;

					// Appel de la fonction de réception utilisée par l'appli se servant de la DLL
					pfRecvCallBack( sRecv );

					bFirstPassage = TRUE;

					// On reçu plus d'une trame, on traite aussi le reste
					if( ulNbCar > ulLength )
					{
						// Nombre de caractères restant
						ulNbCar-= ulLength;
						
						// Il faut au moins les 6 octets pour la longueur
						if( ulNbCar < MIN_RECV_LEN )
							ulNbCar = 0;

						else
							// On se place sur la suite des données
							//memcpy( pbyData, &pbyData[ulLength], ulNbCar );
							memcpy( byData, &byData[ulLength], ulNbCar );
					}
					else
					{
						ulNbCar=0;
						//ulRecvSize = MAX_RECV_LEN;
						//pbyData = MemAlloc( ulRecvSize );
					}

					ulNbCarStocke=0;
				}

				// La trame n'est pas complete
				else
				{
				//	if( ulLength > ulRecvSize )
				//	{
				//		ulRecvSize = ulLength;
				//		pbyData = MemRealloc( pbyData, ulRecvSize );
				//	}

					ulNbCarStocke = ulNbCar;
					ulNbCar = 0;
				}				
			}while( ulNbCar != 0 && !bRecvArret );
		}
	}

	//MemFree( pbyData );
}
*/

VOID ThreadRecv( PVOID pvData )
{
INT			iNbCarRecv;
ULONG		ulNbCarStocke=0;
ULONG		ulNbCar=0;
BYTE		byRecv[MAX_RECV_LEN];
BYTE		byData[MAX_TRAME_LEN];
BOOL		bRecvArret=FALSE;
ULONG		ulRecvSize=MAX_RECV_LEN;
ULONG		ulLength;
PUSHORT		pusShort;
PUCHAR		pucChar;
SOCKET		skSocket;
//S_RECEIVE	sRecv;
PDEVIOIEDLLSENDRECEIVE psRecv;
USHORT		usCmp;
USHORT		usInd;
BOOL		bFirstPassage=TRUE;
USHORT		usReqNum;
	
	// Récupération de la socket
	skSocket = *((SOCKET*)pvData);
	
	// Allocation du buffer de réception
	//pbyData = MemAlloc( ulRecvSize );

	while( !bRecvArret )
	{
		// Mise en attente de message
		iNbCarRecv = recv(skSocket, byRecv, MAX_RECV_LEN, 0);

		if(iNbCarRecv == SOCKET_ERROR || iNbCarRecv == 0 )
		{
			bRecvArret = TRUE;

			usCmp=0;
			while( usCmp < usNbAddrAlloc )
			{
				if( psSkAddrList[usCmp].skSocket == skSocket )
				{
				
					psSkAddrList[usCmp].skSocket = 0;
				    memset(psSkAddrList[usCmp].pszAddr,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
					psSkAddrList[usCmp].ulCnxHdle = DEVIO_UNSIGNIFIANT;
					usNbAddr--;
					if( usNbAddr == 0 )
					{
						if( psSkAddrList[usCmp].usMsgNb != 0 )
						{
							for( usInd=0; usInd < psSkAddrList[usCmp].usMsgNbAlloue; usInd++ )
							{
								if( psSkAddrList[usCmp].psMsgList[usInd].pbyData != NULL )
								{	//on indique à l'équipement de manière non sollicité son status
									//ModbusTCPIPNotifyEquipmentStatus(psSkAddrList[usCmp].pszAddr,DEVIO_EQUIPMENT_DISCONNECTION);
									// Appel de la fonction de réception utilisée par l'appli se servant de la DLL
									psSkAddrList[usCmp].psMsgList[usInd].pRequest->psServerDevIORequest->sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
									stInit.CallBackReceive(psSkAddrList[usCmp].psMsgList[usInd].pRequest);
									MemFree( psSkAddrList[usCmp].psMsgList[usInd].pbyData );
								}
							}

							MemFree( psSkAddrList[usCmp].psMsgList );
						}
						MemFree( psSkAddrList );
						psSkAddrList = NULL;
						usNbAddrAlloc = 0;
					}
					break;
				}
				usCmp++;
			}
			
			
			
			shutdown(skSocket, SD_SEND);
			closesocket(skSocket);
		}
		else
		{
			// On bufferise les octets lus
			memcpy( &byData[ulNbCarStocke], byRecv, iNbCarRecv );
			ulNbCar = iNbCarRecv;
			ulNbCar += ulNbCarStocke;

			// il faut au moins la taille d'un HEADER
			while(ulNbCar>=HEADER_LEN && !bRecvArret)
			{
				pusShort = (PUSHORT)byData;
				usReqNum = *pusShort;
				pusShort += 2;
				ulLength = *pusShort + HEADER_LEN-1;
				if(ulLength>255)
					ulLength  = ((CHAR) *pusShort)+HEADER_LEN-1;
				pusShort += 1;
				pucChar = (PUCHAR)pusShort;
				pucChar += 1;

				// Si la trame est complete
				if( ulNbCar >= ulLength )
				{
					// Recherche de l'adresse modbus et du handle de connexion
					// Par rapport à la socket
					usCmp=0;
					while( usCmp < usNbAddrAlloc )
					{
						if( psSkAddrList[usCmp].skSocket == skSocket )
						{
							//sprintf(aucEquipmentAddress,"%s",psSkAddrList[usCmp].pszAddr);;
							break;
						}
						usCmp++;
					}

					// On vérifie si le message reçu n'est pas une réponse attendue
					usInd=0;
					while( usInd < psSkAddrList[usCmp].usMsgNbAlloue )
					{
						if( psSkAddrList[usCmp].psMsgList[usInd].ulNumReq == (ULONG)usReqNum )
						{


							psRecv = psSkAddrList[usCmp].psMsgList[usInd].pRequest;

						
							MemFree( psSkAddrList[usCmp].psMsgList[usInd].pbyData );
							psSkAddrList[usCmp].psMsgList[usInd].pbyData = NULL;
							psSkAddrList[usCmp].usMsgNb--;

							if( psSkAddrList[usCmp].usMsgNb == 0 )
							{
								MemFree( psSkAddrList[usCmp].psMsgList );
								psSkAddrList[usCmp].psMsgList = NULL;
								psSkAddrList[usCmp].usMsgNbAlloue = 0;
							}
							break;
						}
						usInd++;
					}
					psRecv->usPDLLen = (USHORT)(ulLength - HEADER_LEN);
					memcpy(psRecv->pucPDU,pucChar,psRecv->usPDLLen);
					psRecv->pucPDU[psRecv->usPDLLen]=0;					

					// Appel de la fonction de réception utilisée par l'appli se servant de la DLL
					psRecv->psServerDevIORequest->sStatus.usEquipment = DEVIO_OK;
					stInit.CallBackReceive(psRecv);					

					// Si on reçu plus d'une trame, on traite aussi le reste
					if( ulNbCar > ulLength )
					{
						// Nombre de caractères restant
						ulNbCar-= ulLength;
						
						// On se place sur la suite des données
						memcpy( byData, &byData[ulLength], ulNbCar );

						// On a des caractères stockés
						ulNbCarStocke = ulNbCar;
					}
					else
					{
						// Plus de caratères à traiter
						ulNbCar=0;
						ulNbCarStocke=0;
					}
				}
				// La trame n'est pas complete
				else
				{
					// les caractères sont stockés
					ulNbCarStocke = ulNbCar;
					ulNbCar = 0;
				}				
			}//*************** FIN WHILE *******************
		}
	}

	//MemFree( pbyData );
}



//----------------------------------------------------------------------------
//    FONCTION :
//       AddSocketAddress()
//
//    DESCRIPTION :
//       Thread de réception de données via TCP/IP
//
//    PARAMETRES:
//		SOCKET	:	Socket de comm
//		USHORT	:	Adresse Modbus
//
//    CODE DE RETOUR :
//
//  Technilog Gif-sur-Yvette : S.MERIAUX
//----------------------------------------------------------------------------
USHORT	AddSocketAddress( SOCKET skSocket, PSZ pszAddr, ULONG ulIDCnx )
{
USHORT		usError=DEVIO_OK;
BOOL		bTrouve = FALSE;
USHORT		usCmp;

	// Personne n'est connecté
	if( psSkAddrList == NULL )
	{
		psSkAddrList = MemAlloc( sizeof( S_SK_ADDR ) );
		psSkAddrList[0].skSocket = skSocket;
		sprintf(psSkAddrList[0].pszAddr,"%s",pszAddr);
		psSkAddrList[0].ulCnxHdle = ulIDCnx;
		psSkAddrList[0].psMsgList = NULL;
		psSkAddrList[0].usMsgNb = 0;
		psSkAddrList[0].usMsgNbAlloue = 0;
		usNbAddr += 1;
		usNbAddrAlloc += 1;
	}
	else
	{
		// Si on a plus d'addresse allouée que d'adresse sauvegardée
		if( usNbAddrAlloc > usNbAddr )
		{
			// Recherche de l'emplacement
			usCmp=0;
			while( usCmp<usNbAddr )
			{
				if( psSkAddrList[usCmp].skSocket == 0 )
				{
					psSkAddrList[usCmp].skSocket = skSocket;
					sprintf(psSkAddrList[0].pszAddr,"%s",pszAddr);
					psSkAddrList[usCmp].ulCnxHdle = ulIDCnx;
					psSkAddrList[usCmp].psMsgList = NULL;
					psSkAddrList[usCmp].usMsgNb = 0;
					psSkAddrList[usCmp].usMsgNbAlloue = 0;
					usNbAddr += 1;
					bTrouve = TRUE;
					break;
				}
				usCmp++;
			}
		}

		// Pas d'emplacement de libre, on en créé un nouveau
		if( !bTrouve )
		{
			psSkAddrList = MemRealloc( psSkAddrList, (usNbAddr+1)*sizeof( S_SK_ADDR ) );
			psSkAddrList[usNbAddr].skSocket = skSocket;
			sprintf(psSkAddrList[0].pszAddr,"%s",pszAddr);
			psSkAddrList[usNbAddr].ulCnxHdle = ulIDCnx;
			psSkAddrList[usNbAddr].psMsgList = NULL;
			psSkAddrList[usNbAddr].usMsgNb = 0;
			psSkAddrList[usNbAddr].usMsgNbAlloue = 0;
			usNbAddr += 1;
			usNbAddrAlloc += 1;
		}
	}

	return usError;
}