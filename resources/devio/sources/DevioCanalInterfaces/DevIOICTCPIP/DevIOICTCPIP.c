/******************************************************************************/
//
// NOM DU FICHIER: DevIOICTCPIP.C			
//								
//   COMMENTAIRES:				
//
//	Interface Canal utilisant les Ports Sockets TCPIP
// Gestion des Connexion, déconnexion, émission, réception d'octets
// Permet la communication ou la siulation de ports Series RSxxx ou de modems (TAPI)
//
//	Les équipements mis en jeu dans la configuration DEVIO présentent une adresse
// de connexion ou non. L'interface TCPIP n'exploite pas cette adresse qui reste l'adresse
// en regard de la réelle interface canal utilisée (exemple le TEL pour un canal TAPI).
//
//  L'idée est d'utilisée les Interfaces maître et esclave ou maître-maître entre 
//  deux PC supportant DEVIO. Les interface TCPIP se subsituent aux interface Rsxxx ou TAPI
// et s'interconnectent deux à deux : en argument de configuraion, on précise si l'interface
//  TCPIP est cliente ou server et l'onprécise le port socket utilisé et pour l'interface
// client, l'adresse IP de l'interface TCPIP serevur.
//
//		PC 1
//
// DEVIO -- IE maître -- IC TCPIP (connect) ...... (accept) -- IC TCPIP --- IE esclave -- DEVIO .
//	Arguments:			(-C @IP1 10101)						  (-S 10101)				
// 
// exe : l'IC du PC 1 est cliente du serveur d'@IP1, sur le port 10101), du PC 2
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	DevIOApi, DevIOKit
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette - E.DECKE 11/9/2004
//	Produit déposé APP
//
/******************************************************************************/
//#define _DEVIO_API_

//#define INCL_BASE

#include <winsock2.h>	      
#include <windows.h>	      
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

#define MAX_LEN_NAME_HOST	50

#define DEVIO_CALL_7P_PARAMETERS			"-7P"

#define TCPIP_SOCKETVERSION_H	1  // Version H.L attendue des  DLL socket NT.
#define TCPIP_SOCKETVERSION_L	1
#define NO_FLAGS_SET			0  // pas d'option particulière (recv)

#define TEXTE_SERVER "DEVIO TCP/IP" 
#define TEXTE_CLIENT "DEVIO TCP/IP" 
#define TEXTE_VERSION	"1.00"

#define MAX_BYTE_DISTURB	1024

#pragma pack(4)
typedef struct _sDevIoICCnx {
	UCHAR			aucHost[MAX_LEN_NAME_HOST+1];
	UCHAR			aucEquipmentInterface[DEVIO_NAME_LAYER+1];// nom de l'IE avec laquelle communiquer
	USHORT			usPortTcpIp;								// N° du port TCPIP d'écoute
	SOCKET			skSocket;
	SOCKET			skSocketEcoute;
	USHORT			usCnxId;
	USHORT			usCnxPriority;
	time_t			lastUsed;
	BOOL			bServer;
	DEVIO_SRV_CNX   sCnx;
	BOOL			bFree;
	BOOL			bDcnxSollicited;
	HANDLE			hThreadListenTCPIP;	// Handle du thread d'écoute (serveur)
	HANDLE			hThreadReceiveTCPIP_In;	// Handle du thread de réception socket sur accept
	HANDLE			hThreadReceiveTCPIP_Out;	// Handle du thread de réception socket sur connect
	USHORT			usCnxEquipmentStatus; // Status de connexion de l'équipement
	ULONG			ulHdl;	// Handle unique du contexte
} DEVIO_CONTEXT_CNX,*PDEVIO_CONTEXT_CNX;

// struture d'informations globales du l'Interface Canal (IC)
typedef struct _sDevIoICIC{
	UCHAR aucName[DEVIO_NAME_LAYER+1];		// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	//UCHAR aucChannelAddress[DEVIO_LEN_ADDRESS];		//Adresse du canal
	_DEVIO_OBJECT_HANDLE	hHandle;				// handle du canal dans la base.
	
	USHORT usNbMaxConnect;							// nombre de CONNECTION simultanées suportées.
	USHORT usNbConnection;							// Nombre de connexion en cours

	USHORT usCurrentChannelStatus; // Status du canal

	ULONG ulPingTimeout;
	ULONG ulPingInterval;
	ULONG ulDisconnectDelay;
	BOOL bNoClient;

	// pour les connexions
	PDEVIO_CONTEXT_CNX  psCtxCnx;

	DEVIO_SRV_INIT_INTERFACE_CHANNEL sChannelSetup; 
	
	// simulation des signaux de jonction
	BOOL bDtr;
	BOOL bDsr;
	BOOL bRing;
	BOOL bCd;
	BOOL bRts;
	BOOL bCts;
	//
	BOOL bAscii;		// pour analyseur de ligne
	BOOL bLog;

	BOOL bResolv;
	BOOL bDisorder;					// mode perturbations pour tests d'endurace et robustesse
	USHORT usModuloDisturbation;	// perturbation en émission, réception toute les X échanges	
	USHORT usCmpSendDisturbation;	// Nombre d'émissions réalisées
	USHORT usCmpReceiveDisturbation;// Nombre de réceptions reçues...
	PDEVIO_SRV_INCOMING_CALL_DESTINATION psIncomingCallDestination;

	ULONG ulNextHdlCtx;	// Handle du prochain contexte de connexion

}DEVIO_CONTEXT_IC,*PDEVIO_CONTEXT_IC;

DEVIO_CONTEXT_IC sDevIoIC;	// struture d'informations globales du l'Interface Canal (IC)

typedef struct {
	ULONG skSocket;
	USHORT usIndCtx;
	SOCKADDR_IN sinAdresseSocketService;
	u_short sin_port;
} CONTEXT_IN_THREAD, *PCONTEXT_IN_THREAD;

#define NO_FLAG_SOCKET	0
#define DEVIO_MAX_CAR_RECEIVE	300


// L'interface canal TCP/IP peut se comporter comme une interface canal RS232, ou comme
// une interface canal MODEM. Dans le premier cas, les connexions physiques sont automatiques
// (comme avec une RS232), dans le second cas, les connexions physiques sont faites sur demande
// de connexion (comme avec un modem). Le second cas est celui par défaut
#define SIMUL_MODEM			0
#define SIMUL_RS232			1
#define	SIMUL_MULTI_RS232	2			// plusieurs cnx simultannées possibles
USHORT	G_usTypeSimul=SIMUL_MODEM;

CRITICAL_SECTION g_criticalSection;



// Retourne le nombre de contextes occupés et le nombre de contextes libres
BOOL	DevIOGetNbCtx(PUSHORT	pusNbCtxFree, PUSHORT pusNbCtxBusy)
{
	USHORT		usInd;

	*pusNbCtxFree = *pusNbCtxBusy = 0;

	// Parmi tous les contextes de connexion
	for(usInd=0; usInd<sDevIoIC.usNbMaxConnect; usInd++)
	{
		// Si le contexte est libre : pas de connexion en cours
		if(sDevIoIC.psCtxCnx[usInd].bFree)
		{
			(*pusNbCtxFree)++;
		}
		else
		{
			(*pusNbCtxBusy)++;
		}
	}

	return(TRUE);
}


// Retourne l'indice du premier contexte de connexion libre
BOOL	DevIOGetFirstIndCtxFree(PUSHORT	pusIndCtx, ULONG ulMinAge)
{
	BOOL		bTrouve=FALSE;
	USHORT		usInd;
	USHORT      usNbCtxFree,usNbCtxBusy;
	time_t		now;

	EnterCriticalSection(&g_criticalSection);

	time( &now );

	// Parmi tous les contextes de connexion
	for(usInd=0; usInd<sDevIoIC.usNbMaxConnect && !bTrouve; usInd++)
	{
		// Si le contexte est libre : pas de connexion en cours
		if(sDevIoIC.psCtxCnx[usInd].bFree &&
			sDevIoIC.psCtxCnx[usInd].hThreadReceiveTCPIP_In == 0 &&
			sDevIoIC.psCtxCnx[usInd].hThreadReceiveTCPIP_Out == 0 &&
			sDevIoIC.psCtxCnx[usInd].hThreadListenTCPIP == 0 &&
			sDevIoIC.psCtxCnx[usInd].lastUsed + ulMinAge <= now)
		{
			// Mémo de l'indice à retourner
			*pusIndCtx = usInd;

			// Arrêt
			bTrouve = TRUE;
		}
	}
	if (bTrouve)
	{
		DevIOGetNbCtx(&usNbCtxFree,&usNbCtxBusy);
		if(usNbCtxBusy >= sDevIoIC.usNbMaxConnect - 1 && sDevIoIC.usNbMaxConnect > 0)
		{  
			//on va prendre la dernière connexion disponible
			//on ferme la socket d'ecoute
			if(sDevIoIC.psCtxCnx[0].skSocketEcoute != INVALID_SOCKET && sDevIoIC.psCtxCnx[0].bServer)
			{
				DevIOAnalyserMsg("Stop Listen Socket(%u)(%u max connections)", sDevIoIC.psCtxCnx[0].skSocketEcoute,sDevIoIC.usNbMaxConnect);
				if ( closesocket (sDevIoIC.psCtxCnx[0].skSocketEcoute) )
				{
					DevIOAnalyserMsg("Error closing server socket <%d>", WSAGetLastError());

				}
				sDevIoIC.psCtxCnx[0].skSocketEcoute = INVALID_SOCKET;
			}

		}
	}

	LeaveCriticalSection(&g_criticalSection);
	return(bTrouve);
}



// Retourne l'indice du contexte pour une adresse d'appel de données
BOOL DevIOGetIndCtx(PUSHORT pusIndCtx, PCHAR pszCallAdd, ULONG ulHandleCtx)
{
	BOOL		bTrouve=FALSE;
	USHORT		usInd;
	INT			iMaybe = -1;

	// Parmi tous les contextes de connexion
	for( usInd=0; usInd < sDevIoIC.usNbMaxConnect && !bTrouve; usInd++ )
	{
		// Si le contexte n'est pas libre : connexion en cours
		// et que l'adresse d'appel est celle recherchée
		if(strcmp( sDevIoIC.psCtxCnx[usInd].sCnx.aucEquipmentCallAddress, pszCallAdd ) == 0 &&
		   sDevIoIC.psCtxCnx[usInd].bFree == FALSE )
		{
			iMaybe = usInd;
			if ( sDevIoIC.psCtxCnx[usInd].skSocket != INVALID_SOCKET && 
				 (!ulHandleCtx || sDevIoIC.psCtxCnx[usInd].ulHdl == ulHandleCtx) )
			{
				// Mémo de l'indice à retourner
				*pusIndCtx = usInd;

				// arrêt
				bTrouve = TRUE;
			}
		}
	}
	if ( !bTrouve && iMaybe >= 0 )
	{
		*pusIndCtx = (USHORT)iMaybe;
		bTrouve = TRUE;
	}

	return(bTrouve);
}

// Recherche parmi les cnx en cours les status des équipements,
// et retourne le status "connecté" si au moins un équipement est
// connecté, ou le status "en cours" si tous les équipements sont 
// en cours de connexion. (pour une connexion en cours, l'équipement 
// est soit déjà connecté, soit en cours de connexion).
USHORT	DevIOGetCnxChannelStatus()
{
	BOOL		bStop = FALSE;
	USHORT		usInd, usStatus;

	// Le status canal est initialisé à "déconnecté"
	usStatus = DEVIO_DISCONNECTION;

	// Parmi tous les contextes de connexion
	for(usInd=0; usInd<sDevIoIC.usNbMaxConnect && !bStop; usInd++)
	{
		// Si le contexte n'est pas libre : connexion en cours
		if(sDevIoIC.psCtxCnx[usInd].bFree == FALSE)
		{
			// Le status de connexion de l'équipement est mémorisé ("connecté" ou "en cours")
			usStatus = sDevIoIC.psCtxCnx[usInd].usCnxEquipmentStatus;

			// Dès qu'un status "connecté" est trouvé pour un équipement, 
			// on arrête (le canal est connecté)
			if(usStatus == DEVIO_CONNECTION)
			{
				bStop = TRUE;
			}
		}
	}

	return(usStatus);
}


VOID DevIOTCPIPNotifyStatus(USHORT usStatusConnection, USHORT usIndCtx)
{
	DEVIO_SRV_STATUS	sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	// identité de l'objet pour le serveur
	sSrvStatus.sObjectId.hObjectHandle		= sDevIoIC.hHandle ;
	sSrvStatus.sObjectId.usObjectType	= DEVIO_CHANNEL ;
	strcpy(sSrvStatus.sObjectId.aucName,sDevIoIC.aucName);
	
	sSrvStatus.bHeritage = FALSE ;

	sSrvStatus.sStatus.usChannel = sDevIoIC.usCurrentChannelStatus;

	DevIOAnalyserMsg("<%s>             ",DevIOStatus2Text(sDevIoIC.usCurrentChannelStatus) );

	// et faire suivre au serveur
	DevIOReqSend(sDevIoIC.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);
/*
	sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usBoard = DEVIO_OK;
	sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usChannelInterface = DEVIO_OK;
	sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usEquipment = usStatusConnection;
	sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usChannel = usStatusConnection;

	if( usStatusConnection == DEVIO_DISCONNECTION )
	{
		DevIOAnalyserMsg("Send DEVIO_RID_UNSOLLICITED_DISCONNECTION");
		DevIOReqSend(sDevIoIC.aucServerName,DEVIO_RID_UNSOLLICITED_DISCONNECTION,
							&sDevIoIC.psCtxCnx[usIndCtx].sCnx,
							sizeof(sDevIoIC.psCtxCnx[usIndCtx].sCnx),
							DEVIO_PRIORITY_MIDLE_LOW);
	}
	else if( usStatusConnection == DEVIO_CONNECTION )
	{
		DevIOAnalyserMsg("Send DEVIO_RID_UNSOLLICITED_CONNECTION");
		DevIOReqSend(sDevIoIC.aucServerName,DEVIO_RID_UNSOLLICITED_CONNECTION,
							&sDevIoIC.psCtxCnx[usIndCtx].sCnx,
							sizeof(sDevIoIC.psCtxCnx[usIndCtx].sCnx),
							DEVIO_PRIORITY_MIDLE_LOW);
	}
*/
}

void DevIoICSetConnectionRequestStatus( PDEVIO_SRV_CNX pCnx, USHORT usIndCtx, USHORT usCnxStatus )
{
	DevIOAnalyserMsg( "DevIoICSetConnectionRequestStatus : %u <%s>", usIndCtx, DevIOStatus2Text(usCnxStatus));

	if ( usCnxStatus == DEVIO_CONNECTION || usCnxStatus == DEVIO_PROCEEDING )
	{
		// Réserver un contexte de connexion (TIMER TEMPS ENVELOPPE ET INACTIVITE) si pas de callback
		if ( pCnx->iCallback || DevIOCnxAlloc( pCnx, &sDevIoIC.psCtxCnx[usIndCtx].usCnxId ) )
		{
			// Contexte OK
			if(usCnxStatus == DEVIO_CONNECTION && !pCnx->iCallback)
			{
				// Indiquer de l'activité sur cette connexion : les TIMER s'enclenchent
				DevIOCnxSuccess(pCnx,DEVIO_UNSIGNIFIANT_S,NULL);
			}
			
			// Status de traitement
			pCnx->sHeader.sStatus.usBoard = DEVIO_OK;
			pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
			pCnx->sHeader.sStatus.usEquipment = usCnxStatus;
			// Si pas d'autre connexion ou si connexion OK
			if(sDevIoIC.usNbConnection == 0 || usCnxStatus == DEVIO_CONNECTION)
			{
				// Le canal prend le status indiqué
				pCnx->sHeader.sStatus.usChannel = usCnxStatus;

				// Mémorisation du status
				sDevIoIC.usCurrentChannelStatus = usCnxStatus;
			}
			else // Il y a déjà d'autres connexions et la présente connexion est en cours
			{
				// On remonte le status courant qui reste inchangé
				pCnx->sHeader.sStatus.usChannel = sDevIoIC.usCurrentChannelStatus;
			}

			// adopter les paramètres de la connexion courante
			DevIOAnalyserSetup(pCnx->sChannelParameters);

			// Un contexte de connexion en cours en plus
			sDevIoIC.psCtxCnx[usIndCtx].bDcnxSollicited = FALSE;
			sDevIoIC.psCtxCnx[usIndCtx].usCnxEquipmentStatus = usCnxStatus;

			if (!pCnx->iCallback)
			{
				sDevIoIC.psCtxCnx[usIndCtx].bFree = FALSE;
				time( &sDevIoIC.psCtxCnx[usIndCtx].lastUsed );
				sDevIoIC.usNbConnection++;

				DevIOAnalyserMsg("usNbConnection++ (1) - %u => %u", usIndCtx, sDevIoIC.usNbConnection);
			}
		}
		else
		{
			// pas de contexte de connexion dispo 
			pCnx->sHeader.sStatus.usEquipment = DEVIO_NOT_AVAILABLE;

			// Si pas d'autre connexion
			if(sDevIoIC.usNbConnection == 0)
			{
				pCnx->sHeader.sStatus.usChannel = DEVIO_NOT_AVAILABLE;
			}
			else
			{
				pCnx->sHeader.sStatus.usChannel = sDevIoIC.usCurrentChannelStatus;
			}

			DevIOAnalyserMsg("Status <%s> Equipment <%s>        ",
							DevIOStatus2Text(pCnx->sHeader.sStatus.usChannel), DevIOStatus2Text(pCnx->sHeader.sStatus.usEquipment) );
		}
	}
	else
	{
		// Non connecté
		// Status de traitement

		// L'équipement est déconnecté
		pCnx->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;

		// Si pas d'autre connexion le canal est déconnecté (sinon, il est inchangé)
		if(sDevIoIC.usNbConnection == 0)
		{
			pCnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
		}
		else
		{
			pCnx->sHeader.sStatus.usChannel = sDevIoIC.usCurrentChannelStatus;
		}
	}
}

unsigned short CalcChecksum (char *pBuffer, int nLen)
{
	//Checksum for ICMP is calculated in the same way as for
	//IP header

	//This code was taken from: http://www.netfor2.com/ipsum.htm

	unsigned short nWord;
	unsigned int nSum = 0;
	int i;
    
	//Make 16 bit words out of every two adjacent 8 bit words in the packet
	//and add them up
	for (i = 0; i < nLen; i = i + 2)
	{
		nWord =((pBuffer [i] << 8)& 0xFF00) + (pBuffer [i + 1] & 0xFF);
		nSum = nSum + (unsigned int)nWord;	
	}
	
	//Take only 16 bits out of the 32 bit sum and add up the carries
	while (nSum >> 16)
	{
		nSum = (nSum & 0xFFFF) + (nSum >> 16);
	}

	//One's complement the result
	nSum = ~nSum;
	
	return ((unsigned short) nSum);
}

BOOL ValidateChecksum (char *pBuffer, int nLen)
{
	unsigned short nWord;
	unsigned int nSum = 0;
	int i;
    
	//Make 16 bit words out of every two adjacent 8 bit words in the packet
	//and add them up
	for (i = 0; i < nLen; i = i + 2)
	{
		nWord =((pBuffer [i] << 8)& 0xFF00) + (pBuffer [i + 1] & 0xFF);
		nSum = nSum + (unsigned int)nWord;	
	}
	
	//Take only 16 bits out of the 32 bit sum and add up the carries
	while (nSum >> 16)
	{
		nSum = (nSum & 0xFFFF) + (nSum >> 16);
	}

	//To validate the checksum on the received message we don't complement the sum
	//of one's complement
	//One's complement the result
	//nSum = ~nSum;
	
	//The sum of one's complement should be 0xFFFF
	return ((unsigned short)nSum == 0xFFFF);
}

INT DevIOPing(USHORT usIndCtx, ULONG ulTimeOut, ULONG ulInterval)
{
	INT				iErreur;
	PSZ				pszAddressIp;
	PHOSTENT		pheAdresseServeur;		// structure de paramètres lus dans le fichiers host
	SOCKADDR_IN		sinAdresseSocket;		// Adresse de la socket destinataire 
	SOCKET sock;
	struct ICMPheader
	{
		unsigned char    byType;
		unsigned char    byCode;
		unsigned short   nChecksum;
		unsigned short   nId;
		unsigned short   nSequence;
	} sendHdr;
	int nResult = 0;
	fd_set fdRead;
	int nTotalRoundTripTime = 0, nMaxRoundTripTime = 0, nMinRoundTripTime = -1, nRoundTripTime = 0;
	int nPacketsSent = 0, nPacketsReceived = 0;
	struct timeval timeInterval = {0, 0};
	unsigned short nSequence = 0;
	int nTimeOut = 5000;	//Request time out for echo request (in milliseconds)
	clock_t start = clock();
#define PING_MESSAGE_SIZE 8

	pszAddressIp = sDevIoIC.psCtxCnx[usIndCtx].aucHost;

	sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);

	if (sock == INVALID_SOCKET)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
		DevIOAnalyserMsg("Error %d socket ping <%s>",iErreur,pszAddressIp);
		return iErreur;
	}

	pheAdresseServeur = gethostbyname(pszAddressIp);

	if (pheAdresseServeur == NULL)
	{
		LONG skSocket;
		iErreur = DEVIO_ERROR_OPEN;
		DevIOAnalyserMsg("Error %d gethostbyname <%s>",iErreur,pszAddressIp);								
	
		// on referme la socket
		skSocket = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocket, INVALID_SOCKET);
		if (skSocket != INVALID_SOCKET)
		{
			closesocket (skSocket);
			DevIOAnalyserMsg("closesocket_1(<%u> %u)", usIndCtx, skSocket);
		}

		closesocket(sock);
		return iErreur;
	}

	// Préparation de l'adresse de la socket destinataire 
	// renseignement de la structure sockaddr_in
	memcpy((char FAR *)&sinAdresseSocket.sin_addr,
			pheAdresseServeur->h_addr,
			pheAdresseServeur->h_length);
	sinAdresseSocket.sin_family = AF_INET;

	sinAdresseSocket.sin_port = rand();
	memset(sinAdresseSocket.sin_zero, 0, sizeof sinAdresseSocket.sin_zero);

	if (ulInterval != 0)
		nTimeOut = ulInterval * 1000;
	timeInterval.tv_usec = nTimeOut * 1000;
	
	sendHdr.nId = rand ();	//Set the transaction Id

	iErreur = DEVIO_MAX_ECHANGES;
	while ((clock() - start) < ulTimeOut * CLOCKS_PER_SEC)
	{
		//Create the message buffer, which is big enough to store the header and the message data
		CHAR pSendBuffer[sizeof(sendHdr) + PING_MESSAGE_SIZE];
		struct ICMPheader recvHdr;

		sendHdr.byCode = 0;	//Zero for ICMP echo and reply messages
		sendHdr.nSequence = htons (nSequence++);
		sendHdr.byType = 8;	//Eight for ICMP echo message
		sendHdr.nChecksum = 0;	//Checksum is calculated later on

		memcpy(pSendBuffer, &sendHdr, sizeof sendHdr);
		memset(pSendBuffer + sizeof sendHdr, 'x', PING_MESSAGE_SIZE);

		//Calculate checksum over ICMP header and message data
		sendHdr.nChecksum = htons (CalcChecksum (pSendBuffer, sizeof(struct ICMPheader) + PING_MESSAGE_SIZE));	

		//Copy the message header back into the buffer
		memcpy(pSendBuffer, &sendHdr, sizeof (struct ICMPheader));

		nResult = sendto (sock, pSendBuffer, sizeof (struct ICMPheader) + PING_MESSAGE_SIZE, 0, (SOCKADDR *)&sinAdresseSocket, sizeof (SOCKADDR_IN));

		++nPacketsSent;

		if (nResult == SOCKET_ERROR)
		{
			DevIOAnalyserMsg("Ping error on sendto %d", WSAGetLastError ());
			//cerr << endl << "An error occured in sendto operation: " << "WSAGetLastError () = " << WSAGetLastError () << endl;
			closesocket(sock);
			return -1;
		}
		
		FD_ZERO (&fdRead);
		FD_SET (sock, &fdRead);

		if ((nResult = select (0, &fdRead, NULL, NULL, &timeInterval))
			== SOCKET_ERROR)
		{
			//cerr << endl << "An error occured in select operation: " << "WSAGetLastError () = " << 
			//	WSAGetLastError () << endl;
			DevIOAnalyserMsg("Ping error on select %d", WSAGetLastError ());
			closesocket(sock);
			return -1;
		}

		if (nResult > 0 && FD_ISSET (sock, &fdRead))
		{
			//Allocate a large buffer to store the response
			char pRecvBuffer[1500];
			struct IPheader
			{
				unsigned char	byVerLen;        
				unsigned char	byTos;       
				unsigned short	nTotalLength;   
				unsigned short	nId;            
				unsigned short	nOffset;        
				unsigned char	byTtl;          
				unsigned char	byProtocol;     
				unsigned short	nChecksum;      
				unsigned int	nSrcAddr;       
				unsigned int	nDestAddr;      
			};
			char *pICMPbuffer = NULL;
			int nICMPMsgLen;
			struct IPheader ipHdr;

			if ((nResult = recvfrom (sock, pRecvBuffer, 1500, 0, 0, 0)) 
				== SOCKET_ERROR)
			{
				//cerr << endl << "An error occured in recvfrom operation: " << "WSAGetLastError () = " << 
				//	WSAGetLastError () << endl;
				DevIOAnalyserMsg("Ping error on recvfrom %d", WSAGetLastError ());
				closesocket(sock);
				return -1;
			}

			//The response includes the IP header as well, so we move 20 bytes ahead to read the ICMP header
			pICMPbuffer = pRecvBuffer + sizeof(struct IPheader);

			//ICMP message length is calculated by subtracting the IP header size from the 
			//total bytes received
			nICMPMsgLen = nResult - sizeof(struct IPheader);

			//Construct the ICMP header
			memcpy(&recvHdr, pICMPbuffer, sizeof (recvHdr));

			//Construct the IP header from the response
			memcpy(&ipHdr, pRecvBuffer, sizeof (ipHdr));

			recvHdr.nId = recvHdr.nId;
			recvHdr.nSequence = recvHdr.nSequence;
			recvHdr.nChecksum = ntohs (recvHdr.nChecksum);

			//Check if the response is an echo reply, transaction ID and sequence number are same
			//as for the request, and that the checksum is correct
			if (recvHdr.byType == 0 &&
				recvHdr.nId == sendHdr.nId &&
				recvHdr.nSequence == sendHdr.nSequence &&
				ValidateChecksum (pICMPbuffer, nICMPMsgLen)  && 
				memcmp (pSendBuffer + sizeof(struct ICMPheader), pRecvBuffer + sizeof (struct ICMPheader) + sizeof(struct IPheader), 
					nResult - sizeof (struct ICMPheader) - sizeof(struct IPheader)) == 0)
			{
				closesocket(sock);
				DevIOAnalyserMsg("Ping <%s> succeed", pszAddressIp);
				iErreur = 0;
				break;
			}
			else
			{
				//cout << "The echo reply is not correct!" << endl;
				DevIOAnalyserMsg("Ping <%s> incorrect reply (%hu)", pszAddressIp, nSequence);
				iErreur = 0;
				break;
			}
		}
		else
		{
			//cout << "Request timed out." << endl;
			DevIOAnalyserMsg("Ping <%s> timeout (%hu)", pszAddressIp, nSequence);
		}
	}

	if (iErreur == DEVIO_MAX_ECHANGES)
		DevIOAnalyserMsg("Ending ping <%s> on timeout (%lu)", pszAddressIp, ulTimeOut);

	closesocket(sock);
	return iErreur;
}

INT DevIOSocketConnect(USHORT usIndCtx)
{
	BOOL			bFound = FALSE;
	INT				iErreur;
	SOCKADDR_IN		sinAdresseSocket;		// Adresse de la socket destinataire 
	PHOSTENT		pheAdresseServeur;		// structure de paramètres lus dans le fichiers host
	PCHAR			pcSlach = NULL;
	PSZ				pszAddressIp;
	USHORT			usPort;
	BOOL bOption = TRUE;
	DWORD timeout = 100000;

	pszAddressIp = sDevIoIC.psCtxCnx[usIndCtx].aucHost;
	usPort = sDevIoIC.psCtxCnx[usIndCtx].usPortTcpIp;

	// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
	// protocole particulier: 0 
	sDevIoIC.psCtxCnx[usIndCtx].skSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); 
	DevIOAnalyserMsg("socket_1(<%u> %u)", usIndCtx, sDevIoIC.psCtxCnx[usIndCtx].skSocket);

	if (sDevIoIC.psCtxCnx[usIndCtx].skSocket == INVALID_SOCKET)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
		DevIOAnalyserMsg("Error %d socket <%s>",iErreur,pszAddressIp);
		return iErreur;
	}


	setsockopt (sDevIoIC.psCtxCnx[usIndCtx].skSocket,
						  SOL_SOCKET,
						  SO_SNDTIMEO, (char *) &timeout,
						  sizeof (timeout));

	setsockopt (sDevIoIC.psCtxCnx[usIndCtx].skSocket,
						  SOL_SOCKET,
						  SO_RCVTIMEO, (char *) &timeout,
						  sizeof (timeout));




	iErreur = setsockopt (sDevIoIC.psCtxCnx[usIndCtx].skSocket,
						  SOL_SOCKET,
						  SO_KEEPALIVE, (char *) &bOption,
						  sizeof (bOption));
	
	if (iErreur == SOCKET_ERROR)
	{
		LONG skSocket;
		iErreur = WSAGetLastError();
		DevIOAnalyserMsg("Error %d setsockopt <%s>",iErreur,pszAddressIp);								

		skSocket = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocket, INVALID_SOCKET);
		if (skSocket != INVALID_SOCKET)
		{
			closesocket (skSocket);
			DevIOAnalyserMsg("closesocket_2(<%u> %u)", usIndCtx, skSocket);
		}

		return iErreur;
	}

	pheAdresseServeur = gethostbyname(pszAddressIp);

	if (pheAdresseServeur == NULL)
	{
		LONG skSocket;
		iErreur = DEVIO_ERROR_OPEN;
		DevIOAnalyserMsg("Error %d gethostbyname <%s>",iErreur,pszAddressIp);								
	
		skSocket = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocket, INVALID_SOCKET);
		if (skSocket != INVALID_SOCKET)
		{
			closesocket (skSocket);
			DevIOAnalyserMsg("closesocket_3(<%u> %u)", usIndCtx, skSocket);
		}

		return iErreur;
	}

	// Préparation de l'adresse de la socket destinataire 
	// renseignement de la structure sockaddr_in
	memcpy((char FAR *)&sinAdresseSocket.sin_addr,
			pheAdresseServeur->h_addr,
			pheAdresseServeur->h_length);
	sinAdresseSocket.sin_family = AF_INET;

	sinAdresseSocket.sin_port = htons( usPort );
	memset(sinAdresseSocket.sin_zero, 0, sizeof sinAdresseSocket.sin_zero);

	// on se connecte
	iErreur = connect(sDevIoIC.psCtxCnx[usIndCtx].skSocket, (PSOCKADDR)&sinAdresseSocket,
										sizeof(sinAdresseSocket)); 

	
	if (iErreur == SOCKET_ERROR)
	{
		LONG skSocket;
		iErreur = WSAGetLastError();
		DevIOAnalyserLinesError("/connect error %d/",iErreur);

		DevIOAnalyserMsg("Error %d Connection <%s><%u>",
							iErreur,pszAddressIp,usPort);								

		skSocket = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocket, INVALID_SOCKET);
		if (skSocket != INVALID_SOCKET)
		{
			closesocket (skSocket);
			DevIOAnalyserMsg("closesocket_4(<%u> %u)", usIndCtx, skSocket);
		}
	}
	else
	{
		struct sockaddr_in name;
		int namelen = sizeof name;
		int ok = getsockname( sDevIoIC.psCtxCnx[usIndCtx].skSocket, (struct sockaddr *)&name, &namelen);

		DevIOAnalyserMsg("TCP/IP connection (%lu / %u)...", sDevIoIC.psCtxCnx[usIndCtx].skSocket, ntohs( name.sin_port ));
	}

	return iErreur;
}

USHORT OpenSocketInReceiveThread(USHORT usIndCtx)
{
USHORT usCnxStatus;

	if (sDevIoIC.ulPingTimeout != 0 && DevIOPing(usIndCtx, sDevIoIC.ulPingTimeout, sDevIoIC.ulPingInterval))
	{
		usCnxStatus = DEVIO_DISCONNECTION;

		// F.D Le contexte est libre
		sDevIoIC.psCtxCnx[usIndCtx].bFree = TRUE;
		time( &sDevIoIC.psCtxCnx[usIndCtx].lastUsed );
	}
	else
	{
		// Création de la socket et connexion
		if ( !DevIOSocketConnect( usIndCtx ) )
		{
			DevIOAnalyserMsg("Client Connection                    ");
			// On est connecté
			usCnxStatus = DEVIO_CONNECTION;

		}
		else
		{
			// On n'est pas connecté
			usCnxStatus = DEVIO_DISCONNECTION;

			// F.D Le contexte est libre
			sDevIoIC.psCtxCnx[usIndCtx].bFree = TRUE;
			time( &sDevIoIC.psCtxCnx[usIndCtx].lastUsed );
		}
	}

	if ( sDevIoIC.psCtxCnx[usIndCtx].usCnxPriority != DEVIO_UNSIGNIFIANT_S )
	{
		DevIoICSetConnectionRequestStatus( &sDevIoIC.psCtxCnx[usIndCtx].sCnx, usIndCtx, usCnxStatus );

		DevIOReqSend( sDevIoIC.aucServerName, DEVIO_RID_CONNECTION,
						&sDevIoIC.psCtxCnx[usIndCtx].sCnx, sizeof( DEVIO_SRV_CNX ),
						sDevIoIC.psCtxCnx[usIndCtx].usCnxPriority );
		DevIOAnalyserMsg( "DevIOReqSend DEVIO_RID_CONNECTION 1 : <%s>", DevIOStatus2Text(sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usChannel));
	}

	return usCnxStatus;
}

VOID ProcessReceivedData(USHORT usIndCtx)
{
INT				iErreur, iNbCar =0;
UCHAR			auchDataReceive[DEVIO_MAX_CAR_RECEIVE+1]; // buffer de réception
_DEVIO_STATUS	sDevIOStatus;
USHORT			usErreur;
INT				iCmpCar;


	// se placer en attente de réception d'octets
	do {
		// Fonction bloquante de reception
		iNbCar = recv(sDevIoIC.psCtxCnx[usIndCtx].skSocket,auchDataReceive, DEVIO_MAX_CAR_RECEIVE, NO_FLAGS_SET);

		// si pas d'erreur de reception socket et des caractères reçus
		if((iNbCar !=0) && (iNbCar != SOCKET_ERROR))
		{
			DevIOAnalyserMsg("Recv <%u>...", usIndCtx);

			//ED JR le 8/3/2007 : POur WIT qui parle en 7 bits sur TCPIP..
			if(strstr(sDevIoIC.sChannelSetup.sChannelParameters.aucParameters,DEVIO_CALL_7P_PARAMETERS) || sDevIoIC.sChannelSetup.sChannelParameters.usData == 7 )
			{
				for(iCmpCar = 0 ; iCmpCar < iNbCar ; iCmpCar++)
				{
					// on masque le 8eme Bits...
					auchDataReceive[iCmpCar] &= 0x7F ;
				}
			}

			DevIOAnalyserLines(DEVIO_ANALYSER_RECEIVE,auchDataReceive,
								(USHORT)iNbCar,
								sDevIoIC.bDtr,
								sDevIoIC.bDsr,
								sDevIoIC.bRing,
								sDevIoIC.bCd,
								sDevIoIC.bRts,
								sDevIoIC.bCts);

			// afficher les temps entre réception et émission
			DevIOAnalyserTiming(sDevIoIC.psCtxCnx[usIndCtx].sCnx.sChannel.aucAddress,DEVIO_UNSIGNIFIANT_S);

			// on signale de  l'activité pour relancer les DELAI de SURVEILLANCE
			DevIOChannelActivitySuccess(0, sDevIoIC.psCtxCnx[usIndCtx].usCnxId);

			// copier les caractères  reçus dans un buffer global : 
			// la trame arrive de manière asynchrone donc peut ne pas être complète 
			// en un seul appel : c'est le PB du protocole

			sDevIOStatus.usChannel = DEVIO_OK;
			sDevIOStatus.usChannelInterface = DEVIO_OK; // le programme fonctionne !!

			//Envoi de la requête de retour à l'interface equipement
			usErreur = DevIOLnkEvent(sDevIoIC.psCtxCnx[usIndCtx].aucEquipmentInterface,
									sDevIoIC.psCtxCnx[usIndCtx].sCnx.sChannel.aucAddress,
									sDevIoIC.psCtxCnx[usIndCtx].sCnx.aucEquipmentCallAddress,
									(ULONG)iNbCar,
									auchDataReceive,
									sDevIoIC.psCtxCnx[usIndCtx].ulHdl,
									sDevIOStatus);
		}

	} while ( iNbCar != SOCKET_ERROR && iNbCar != 0 );

	{
		LONG skSocket;
		skSocket = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocket, INVALID_SOCKET);
		if (skSocket != INVALID_SOCKET)
		{
			closesocket (skSocket);
			DevIOAnalyserMsg("closesocket_5(<%u> %u)", usIndCtx, skSocket);
		}

		if ( iNbCar == 0 )
		{
			DevIOAnalyserLinesError("/socket closed/ <%u>", usIndCtx);
			DevIOAnalyserMsg("/socket closed/ <%u>", usIndCtx);
		}
		else
		{
			iErreur = WSAGetLastError();
			DevIOAnalyserLinesError("/recv error %d/ <%u>",iErreur, usIndCtx);
			DevIOAnalyserMsg("/recv error %d/ <%u>",iErreur, usIndCtx);
		}

		// Si on ne simule pas une RS232, il faut remonter la déconnexion
		if(G_usTypeSimul != SIMUL_RS232)
		{

			// Si la déconnexion n'est pas suite à une demande, 
			// il faut décrémenter le nombre de connexion en cours
			// (sinon, c'est fait lors du traitement de la demande)
			if(sDevIoIC.psCtxCnx[usIndCtx].bDcnxSollicited == FALSE)
			{
				// Il faut libérer le contexte de connexion
				DevIOCnxFree( NULL, sDevIoIC.psCtxCnx[usIndCtx].usCnxId );

				if (sDevIoIC.usNbConnection != 0)
					sDevIoIC.usNbConnection--;
				else
					DevIOAnalyserError("/DCNX SOLLICITED/ number of connections already nul");
				sDevIoIC.psCtxCnx[usIndCtx].bFree = TRUE;
				time( &sDevIoIC.psCtxCnx[usIndCtx].lastUsed );
				sDevIoIC.psCtxCnx[usIndCtx].usCnxEquipmentStatus = DEVIO_DISCONNECTION;

				DevIOAnalyserMsg("usNbConnection-- (1) - %u => %u", usIndCtx, sDevIoIC.usNbConnection);
			}
			else
			{
				DevIOAnalyserLinesError("/DCNX SOLLICITED/ <%u>", usIndCtx);
				DevIOAnalyserMsg("/DCNX SOLLICITED/ <%u>", usIndCtx);

				// Réinit du flag de déconnection sollicité
				sDevIoIC.psCtxCnx[usIndCtx].bDcnxSollicited = FALSE;
			}

			// L'équipement est déconnecté
			sDevIOStatus.usEquipment = DEVIO_DISCONNECTION;

			// Le canal est déconnecté uniquement s'il ne 
			// reste plus d'autre connection (dans le cas contraire,
			// le status du canal est inchangé.
			if(sDevIoIC.usNbConnection == 0)
			{
				sDevIoIC.usCurrentChannelStatus = DEVIO_DISCONNECTION;
			}
			else
			{
				// Il reste au moins une autre connexion

				// Mise à jour du status du canal
				sDevIoIC.usCurrentChannelStatus = DevIOGetCnxChannelStatus();
			}

			sDevIOStatus.usChannel = sDevIoIC.usCurrentChannelStatus;

			//Envoi de la requête de retour à l'interface equipement
			DevIOLnkEvent(sDevIoIC.psCtxCnx[usIndCtx].aucEquipmentInterface,
						  sDevIoIC.psCtxCnx[usIndCtx].sCnx.sChannel.aucAddress,
						  sDevIoIC.psCtxCnx[usIndCtx].sCnx.aucEquipmentCallAddress,
						  (ULONG)0,
						  NULL,
						  sDevIoIC.psCtxCnx[usIndCtx].ulHdl,
						  sDevIOStatus);

			// Notification du statut du canal au serveur
			DevIOTCPIPNotifyStatus(DEVIO_DISCONNECTION,usIndCtx);
		}
	}
}

DWORD WINAPI ThreadDevIOReceiveTCPIP_In(PVOID pVal)
{
USHORT usIndCtx;
LONG skSocket, skSocketRef;
_DEVIO_STATUS sDevIOStatus;
SOCKADDR_IN sinAdresseSocketService;
u_short sin_port;

	DevIOAnalyserMsg( "ThreadDevIOReceiveTCPIP_In started...");

	usIndCtx = ((PCONTEXT_IN_THREAD)pVal)->usIndCtx;
	skSocketRef = ((PCONTEXT_IN_THREAD)pVal)->skSocket;
	sinAdresseSocketService = ((PCONTEXT_IN_THREAD)pVal)->sinAdresseSocketService;
	sin_port = ((PCONTEXT_IN_THREAD)pVal)->sin_port;

	DevIOMemFree(pVal);

	memset( &sDevIOStatus, 0, sizeof sDevIOStatus );
	skSocket = sDevIoIC.psCtxCnx[usIndCtx].skSocket;

	if ( sDevIoIC.psIncomingCallDestination == 0 )
	{
		// Ancien fonctionnement. A garder ???
		// Si on ne simule pas une RS232, il faut remonter la connexion
		// (le contexte est déjà créé)
		if ( G_usTypeSimul != SIMUL_RS232 )
		{
			CHAR acIPAddress[256];
			CHAR acRemoteCallAddress[286];

			sDevIOStatus.usBoard = DEVIO_OK;
			sDevIOStatus.usChannelInterface = DEVIO_OK;
			sDevIOStatus.usEquipment = sDevIOStatus.usChannel = DEVIO_CONNECTION;

			sDevIoIC.usCurrentChannelStatus = DEVIO_CONNECTION;
			sDevIoIC.psCtxCnx[usIndCtx].usCnxEquipmentStatus = DEVIO_CONNECTION;

			sprintf( acIPAddress,
					"%u.%u.%u.%u",
					sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b1,
					sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b2,
					sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b3,
					sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b4 );
			if ( sDevIoIC.bResolv )
			{
				struct hostent* he = gethostbyaddr( (char *)&sinAdresseSocketService.sin_addr.s_addr, 4, AF_INET );
				if ( he ) {
					strncpy( acIPAddress, he->h_name, sizeof acIPAddress - 1 );
					acIPAddress[ sizeof acIPAddress - 1 ] = '\0';
				}
			}

			//Envoi de la requête de retour à l'interface equipement
			sprintf( acRemoteCallAddress,
					"-TCP C %s %u",
					acIPAddress,
					ntohs( sin_port ) );

			DevIOAnalyserMsg("INCOMING_CALL %s %u (%lu / %u)", acIPAddress, ntohs( sin_port ), skSocket, ntohs( sinAdresseSocketService.sin_port ));

			DevIOLnkEvent(sDevIoIC.psCtxCnx[usIndCtx].aucEquipmentInterface,
						  sDevIoIC.psCtxCnx[usIndCtx].sCnx.sChannel.aucAddress,
						  acRemoteCallAddress,
						  (ULONG)0,
						  NULL,
						  sDevIoIC.psCtxCnx[usIndCtx].ulHdl,
						  sDevIOStatus);

			// Notification du statut du canal au serveur
			//ED le 26/1/2007 : DevIOTCPIPNotifyStatus(DEVIO_CONNECTION,usIndCtx);
			// les connexions et déconnexions doivent être remontées au travers d'un
			// message de connexions / déconnexion : le serveur fait du traitement sur ces messages
			sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usBoard = DEVIO_OK;
			sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usChannelInterface = DEVIO_OK;
			sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usChannel = 
					sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usEquipment = DEVIO_CONNECTION;

			DevIOReqSend(sDevIoIC.aucServerName,
							DEVIO_RID_CONNECTION,
							&sDevIoIC.psCtxCnx[usIndCtx].sCnx,
							sizeof(sDevIoIC.psCtxCnx[usIndCtx].sCnx),
							DEVIO_PRIORITY_MIDLE_HIGHT);
			DevIOAnalyserMsg( "DevIOReqSend DEVIO_RID_CONNECTION 3 : <%s>", DevIOStatus2Text(sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usChannel));
		}

		DevIOAnalyserMsg("Server Connection	        ");
	}
	else if ( sDevIoIC.psIncomingCallDestination->usNumberOfEquipmentInterface )
	{
		CHAR acIPAddress[256];
		CHAR acRemoteCallAddress[286];

		DevIOAnalyserMsg( " Incoming connection detected !! " );
		
		// un appel entrant, et donc pas de sémaphore.
		// le statut sera émis en fin de handler TAPI
		sDevIOStatus.usChannel = DEVIO_INCOMING_CALL;
		// faire suivre le status vers le serveur
		sDevIoIC.usCurrentChannelStatus = DEVIO_INCOMING_CALL;
		DevIOTCPIPNotifyStatus(DEVIO_INCOMING_CALL,usIndCtx);

		sDevIOStatus.usChannelInterface = DEVIO_OK; // le programme fonctionne !!
		sDevIOStatus.usEquipment = DEVIO_OK;
		sDevIOStatus.iFreeCodification = DEVIO_OK;
		strcpy( sDevIoIC.psCtxCnx[usIndCtx].aucEquipmentInterface,sDevIoIC.psIncomingCallDestination->aucEquipmentInterface[0] );
		
		// on est connecté... 
		// on mémorise la requête liée à la connexion entrante en créant cette dernière à 
		// notre initiative
		sDevIoIC.psCtxCnx[usIndCtx].sCnx.sChannelInterface = sDevIoIC.sChannelSetup.sChannelInterface	 ; // interface .exe du canal de communication.
		sDevIoIC.psCtxCnx[usIndCtx].sCnx.sChannel = sDevIoIC.sChannelSetup.sChannel ; // canal de communication.(COM1.. socket...)
		sDevIoIC.psCtxCnx[usIndCtx].sCnx.sChannelParameters = sDevIoIC.sChannelSetup.sChannelParameters; // paramètres de communication.

		//Envoi de la requête de retour à l'interface equipement
		sprintf( acIPAddress,
				"%u.%u.%u.%u",
				sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b1,
				sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b2,
				sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b3,
				sinAdresseSocketService.sin_addr.S_un.S_un_b.s_b4 );
		if ( sDevIoIC.bResolv )
		{
			struct hostent* he = gethostbyaddr( (char *)&sinAdresseSocketService.sin_addr.s_addr, 4, AF_INET );
			if ( he ) {
				strncpy( acIPAddress, he->h_name, sizeof acIPAddress - 1 );
				acIPAddress[ sizeof acIPAddress - 1 ] = '\0';
			}
		}

		//Envoi de la requête de retour à l'interface equipement
		sprintf( acRemoteCallAddress,
				"-TCP C %s %u",
				acIPAddress,
				ntohs( sin_port ) );

		DevIOAnalyserMsg("INCOMING_CALL %s %u (%lu / %u)", acIPAddress, ntohs( sin_port ), skSocket, ntohs( sinAdresseSocketService.sin_port ));

		// on ne connait pas les paramètres équipements puisqu'il s'agit d'un appel entrant
		sDevIoIC.psCtxCnx[usIndCtx].sCnx.hEquipmentHandle = DEVIO_NO_HANDLE ;  // handle de l'objet equipement					
		strcpy(sDevIoIC.psCtxCnx[usIndCtx].sCnx.aucEquipmentName,"");
		strcpy(sDevIoIC.psCtxCnx[usIndCtx].sCnx.aucEquipmentAddress,"");
		strcpy(sDevIoIC.psCtxCnx[usIndCtx].sCnx.aucEquipmentParameters,"");
		strcpy(sDevIoIC.psCtxCnx[usIndCtx].sCnx.aucEquipmentCallAddress,acRemoteCallAddress); // Call adress if RTC, ISDN...
		
		sDevIoIC.psCtxCnx[usIndCtx].sCnx.usRetryNumber = 0;

		// on utilise en V5.9 uniquement  la première interface IE de la liste
		// on ne sélectionne pas l'IE suivant des "critères".

		strcpy(sDevIoIC.psCtxCnx[usIndCtx].sCnx.aucEquipmentInterfaceName,
			sDevIoIC.psIncomingCallDestination->aucEquipmentInterface[0]);

		DevIOLnkEvent(sDevIoIC.psCtxCnx[usIndCtx].aucEquipmentInterface,
					sDevIoIC.sChannelSetup.sChannel.aucAddress,	// adresse du canal
					acRemoteCallAddress,	// call adresse de l'équipement inconnue...
					0,
					NULL,
					sDevIoIC.psCtxCnx[usIndCtx].ulHdl,
					sDevIOStatus);

		// on déclenche les timer de surveillance : les paramètres sont ceux par défaut
		// issus de la recopie dans la structure sCnx réalisée quelques lignes plus haut..
		if (DevIOCnxAlloc(&sDevIoIC.psCtxCnx[usIndCtx].sCnx, &sDevIoIC.psCtxCnx[usIndCtx].usCnxId))
		{
			DevIOCnxSuccess(&sDevIoIC.psCtxCnx[usIndCtx].sCnx, sDevIoIC.psCtxCnx[usIndCtx].usCnxId, NULL);

			sDevIoIC.usNbConnection++;

			DevIOAnalyserMsg("usNbConnection++ (2) - %u => %u", usIndCtx, sDevIoIC.usNbConnection);
		}
		else
		{
			DevIOAnalyserMsg("DevIOCnxAlloc KO");
		}
	}

	if (skSocket == INVALID_SOCKET || skSocket != skSocketRef)
	{
		DevIOAnalyserInformations(0, "Connection already closed...");
	}
	else
	{
		ProcessReceivedData(usIndCtx);
		DevIOAnalyserMsg( "ThreadDevIOReceiveTCPIP_In stopped...");
	}

	if(sDevIoIC.psCtxCnx[usIndCtx].hThreadReceiveTCPIP_In)
	{
		CloseHandle(sDevIoIC.psCtxCnx[usIndCtx].hThreadReceiveTCPIP_In);
		sDevIoIC.psCtxCnx[usIndCtx].hThreadReceiveTCPIP_In = NULL;
	}

	return 0;
}

DWORD WINAPI ThreadDevIOReceiveTCPIP_Out(PVOID pVal)
{
USHORT usIndCtx, usCnxStatus;
DevIOAnalyserMsg( "ThreadDevIOReceiveTCPIP_Out started...");

	usIndCtx = (USHORT)pVal;

	usCnxStatus = OpenSocketInReceiveThread(usIndCtx);
	if (usCnxStatus == DEVIO_DISCONNECTION)
	{
		DevIOAnalyserMsg( "ThreadDevIOReceiveTCPIP_Out aborted...");
	}
	else
	{
		ProcessReceivedData(usIndCtx);
		DevIOAnalyserMsg( "ThreadDevIOReceiveTCPIP_Out stopped...");
	}

	if(sDevIoIC.psCtxCnx[usIndCtx].hThreadReceiveTCPIP_Out)
	{
		CloseHandle(sDevIoIC.psCtxCnx[usIndCtx].hThreadReceiveTCPIP_Out);
		sDevIoIC.psCtxCnx[usIndCtx].hThreadReceiveTCPIP_Out = NULL;
	}

	return 0;
}


DWORD WINAPI ThreadDevIOListenAcceptTCPIP(PVOID pVal)
{
INT					iErreur;
BOOL				bFound = FALSE;
INT					iLongueurEcoute;
INT					iLongueurService;
SOCKADDR_IN			sinAdresseSocketEcoute;		// Adresse de la socket d'écoute
SOCKADDR_IN			sinAdresseSocketService;		// Adresse de la socket de service
BOOL				bOption;
DWORD				dwThreadID;	// ID du thread .
_DEVIO_STATUS		sDevIOStatus;
USHORT				usIndCtx;

DevIOAnalyserMsg( "ThreadDevIOListenAcceptTCPIP started...");

	// Récupération de l'indice du contexte
	usIndCtx = (USHORT)pVal;

	DevIOAnalyserMsg("/Listen Thread/ <%u>", usIndCtx);

	// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
	// protocole particulier: 0 
	sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute = socket(AF_INET, SOCK_STREAM, 0); 
	DevIOAnalyserMsg("socket_2(<%u> %u)", usIndCtx, sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute);

	if (sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute == INVALID_SOCKET)
	{
		iErreur = WSAGetLastError();

		/** on détaille le code de l'erreur **/
		DevIOAnalyserMsg("Error %d socket",iErreur);								

	}
	else
	{
		DevIOAnalyserMsg("Listening socket = %u",sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute);
								
		// positionnement de la structure d'adresse 
		sinAdresseSocketEcoute.sin_family = AF_INET;
		sinAdresseSocketEcoute.sin_addr.s_addr = INADDR_ANY;

		if(sDevIoIC.psCtxCnx[usIndCtx].usPortTcpIp == 0 )
		{
			// port par défaut
			sDevIoIC.psCtxCnx[usIndCtx].usPortTcpIp = DEVIO_DEFAULT_PORT_IP_CHANNEL_SIMUL;
		}

		sinAdresseSocketEcoute.sin_port = 	htons( sDevIoIC.psCtxCnx[usIndCtx].usPortTcpIp );
		
		memset(sinAdresseSocketEcoute.sin_zero, 0, sizeof sinAdresseSocketEcoute.sin_zero);

		bOption = TRUE;
		iErreur = setsockopt (sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute,  SOL_SOCKET,  SO_REUSEADDR,  (char *) &bOption,
							  sizeof (bOption));
		
		if (iErreur == SOCKET_ERROR)
		{
			LONG skSocketEcoute;
			iErreur = WSAGetLastError();
			DevIOAnalyserMsg("Error %d setsockopt",iErreur);								
			skSocketEcoute = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, INVALID_SOCKET);
			if (skSocketEcoute != INVALID_SOCKET)
			{
				closesocket (skSocketEcoute);
				DevIOAnalyserMsg("closesocket_6(<%u> %u)", usIndCtx, skSocketEcoute);
			}
		}
		else
		{
			/** attachement de la socket à une adresse **/
			iErreur = bind(sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute, 
							sizeof(sinAdresseSocketEcoute));
			if (iErreur)
			{
				LONG skSocketEcoute;
				iErreur = WSAGetLastError();
				DevIOAnalyserMsg("Error %d bind ",iErreur);								

				skSocketEcoute = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, INVALID_SOCKET);
				if (skSocketEcoute != INVALID_SOCKET)
				{
					closesocket (skSocketEcoute);
					DevIOAnalyserMsg("closesocket_7(<%u> %u)", usIndCtx, skSocketEcoute);
				}
			}
			else
			{
				/** obtention du nom de la socket **/
				iLongueurEcoute = sizeof(SOCKADDR_IN);

				iErreur = getsockname(sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute,
										&iLongueurEcoute);
				if (iErreur)
				{
					LONG skSocketEcoute;
					iErreur = WSAGetLastError();
					DevIOAnalyserMsg("Error %d getsockname ",iErreur);

					skSocketEcoute = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, INVALID_SOCKET);
					if (skSocketEcoute != INVALID_SOCKET)
					{
						closesocket (skSocketEcoute);
						DevIOAnalyserMsg("closesocket_8(<%u> %u)", usIndCtx, skSocketEcoute);
					}
				}
				else
				{
					/** création de la file de connexions pendantes **/
					iErreur = listen(sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute,1);

					if (iErreur)
					{
						LONG skSocketEcoute;
						iErreur = WSAGetLastError();
						DevIOAnalyserMsg("Error %d listen ",iErreur);								

						skSocketEcoute = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, INVALID_SOCKET);
						if (skSocketEcoute != INVALID_SOCKET)
						{
							closesocket(skSocketEcoute);
							DevIOAnalyserMsg("closesocket_9(<%u> %u)", usIndCtx, skSocketEcoute);
						}
					}
					else
					{
						iLongueurService = sizeof(sinAdresseSocketService);

						do {
							USHORT usNbCtxFree, usNbCtxBusy, usNbWaitCnx;

							DevIOGetNbCtx(&usNbCtxFree,&usNbCtxBusy);

							usNbWaitCnx = 5;
							if ( sDevIoIC.usNbMaxConnect <= usNbWaitCnx + 1 )
							{
								usNbWaitCnx = sDevIoIC.usNbMaxConnect - 1;
							}

							if( sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute == INVALID_SOCKET && usNbCtxBusy + usNbWaitCnx > sDevIoIC.usNbMaxConnect )
							{
								Sleep(100);
							}
							else
							{
								SOCKET skSocket;
								if(sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute == INVALID_SOCKET)
								{
									DevIOAnalyserMsg("Reopening server socket");

									sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute = socket(AF_INET, SOCK_STREAM, 0);
									DevIOAnalyserMsg("socket_3(<%u> %u)", usIndCtx, sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute);

									if (sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute != INVALID_SOCKET)
									{
										iErreur = setsockopt (sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute,  SOL_SOCKET,  SO_REUSEADDR,  (char *) &bOption,
																sizeof (bOption));
		
										if (iErreur != SOCKET_ERROR)
										{
											/** attachement de la socket à une adresse **/
											iErreur = bind(sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute, 
															sizeof(sinAdresseSocketEcoute));
											if (iErreur)
											{
												LONG skSocketEcoute;
												iErreur = WSAGetLastError();
												DevIOAnalyserMsg("Error %d bind ",iErreur);								

												skSocketEcoute = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, INVALID_SOCKET);
												if (skSocketEcoute != INVALID_SOCKET)
												{
													closesocket (skSocketEcoute);
													DevIOAnalyserMsg("closesocket_10(<%u> %u)", usIndCtx, skSocketEcoute);
												}
											}
											else
											{
												iErreur = getsockname(sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute,
																		&iLongueurEcoute);
												if (iErreur)
												{
													LONG skSocketEcoute;
													iErreur = WSAGetLastError();
													DevIOAnalyserMsg("Error %d getsockname ",iErreur);

													skSocketEcoute = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, INVALID_SOCKET);
													if (skSocketEcoute != INVALID_SOCKET)
													{
														closesocket (skSocketEcoute);
														DevIOAnalyserMsg("closesocket_11(<%u> %u)", usIndCtx, skSocketEcoute);
													}
												}
												else
												{
													/** création de la file de connexions pendantes **/
													iErreur = listen(sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute,1);
													if (iErreur)
													{
														LONG skSocketEcoute;
														iErreur = WSAGetLastError();
														DevIOAnalyserMsg("Error %d listen ",iErreur);								

														skSocketEcoute = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, INVALID_SOCKET);
														if (skSocketEcoute != INVALID_SOCKET)
														{
															closesocket(skSocketEcoute);
															DevIOAnalyserMsg("closesocket_12(<%u> %u)", usIndCtx, skSocketEcoute);
														}
													}
												}

											}
										}
										else
										{
											LONG skSocketEcoute;
											skSocketEcoute = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, INVALID_SOCKET);
											if (skSocketEcoute != INVALID_SOCKET)
											{
												closesocket (skSocketEcoute);
												DevIOAnalyserMsg("closesocket_13(<%u> %u)", usIndCtx, skSocketEcoute);
											}
										}
									}

								}
								if (sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute != INVALID_SOCKET)
								{
									/** on récupère l'adresse dans le domaine Internet de la socket crée par le client **/
									skSocket = accept(sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, 
															 (PSOCKADDR)&sinAdresseSocketService,
															 &iLongueurService);

									DevIOAnalyserMsg("socket_4(%u)", skSocket);
									if (skSocket == INVALID_SOCKET)
									{
										/** on détaille le code de l'erreur **/
										iErreur = WSAGetLastError();
										DevIOAnalyserLinesError("/accept error %d/",iErreur);
										DevIOAnalyserMsg("/accept error %d/",iErreur);

										if ( iErreur == WSAEINTR )
										{
											iErreur = 0;
											continue;
										}

										// Si on ne simule pas une RS232, il faut remonter la non connexion
										if(G_usTypeSimul != SIMUL_RS232)
										{
											DevIOCnxFree( NULL, sDevIoIC.psCtxCnx[usIndCtx].usCnxId );

											// Si la déconnexion n'est pas suite à une demande, 
											// il faut décrémenter le nombre de connexion en cours
											// (sinon, c'est fait lors du traitement de la demande)
											if(sDevIoIC.psCtxCnx[usIndCtx].bDcnxSollicited == FALSE)
											{
												if (sDevIoIC.usNbConnection != 0)
													sDevIoIC.usNbConnection--;
												else
													DevIOAnalyserError("/accept error/ number of connections already nul");
												sDevIoIC.psCtxCnx[usIndCtx].bFree = TRUE;
												time( &sDevIoIC.psCtxCnx[usIndCtx].lastUsed );
												sDevIoIC.psCtxCnx[usIndCtx].usCnxEquipmentStatus = DEVIO_DISCONNECTION;

												DevIOAnalyserMsg("usNbConnection-- (2) - %u => %u", usIndCtx, sDevIoIC.usNbConnection);
											}
											else
											{
												// Réinit du flag de déconnection sollicité
												sDevIoIC.psCtxCnx[usIndCtx].bDcnxSollicited = FALSE;
											}

											// l'équipement est déconnecté
											sDevIOStatus.usEquipment = DEVIO_DISCONNECTION;

											// Le canal est déconnecté uniquement s'il ne 
											// reste plus d'autre connection.
											if(sDevIoIC.usNbConnection == 0)
											{
												sDevIoIC.usCurrentChannelStatus = DEVIO_DISCONNECTION;
											}
											else
											{
												// Il reste au moins une connexion

												// Mise à jour du status du canal
												sDevIoIC.usCurrentChannelStatus = DevIOGetCnxChannelStatus();

											}

											sDevIOStatus.usChannel = sDevIoIC.usCurrentChannelStatus;

											//Envoi de la requête de retour à l'interface equipement
											DevIOLnkEvent(sDevIoIC.psCtxCnx[usIndCtx].aucEquipmentInterface,
									 					  sDevIoIC.psCtxCnx[usIndCtx].sCnx.sChannel.aucAddress,
														  "",
														  (ULONG)0,
														  NULL,
														  sDevIoIC.psCtxCnx[usIndCtx].ulHdl,
														  sDevIOStatus);

											// Notification du statut du canal au serveur
											//ED le 26/1/2007 : DevIOTCPIPNotifyStatus(DEVIO_DISCONNECTION,usIndCtx);
											// les connexions et déconnexions doivent être remontées au travers d'un
											// message de connexions / déconnexion : le serveur fait du traitement sur ces messages
											sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usBoard = DEVIO_OK;
											sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usChannelInterface = DEVIO_OK;
											sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usChannel = 
													sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usEquipment = sDevIoIC.usCurrentChannelStatus;

											DevIOReqSend(sDevIoIC.aucServerName,
															DEVIO_RID_CONNECTION,
															&sDevIoIC.psCtxCnx[usIndCtx].sCnx,
															sizeof(sDevIoIC.psCtxCnx[usIndCtx].sCnx),
															DEVIO_PRIORITY_MIDLE_HIGHT);
											DevIOAnalyserMsg( "DevIOReqSend DEVIO_RID_CONNECTION 2 : <%s>", DevIOStatus2Text(sDevIoIC.psCtxCnx[usIndCtx].sCnx.sHeader.sStatus.usChannel));
										}
									}
									else
									{
										// Recherche d'un indice de contexte libre
										USHORT usNewCtx;
										if (DevIOGetFirstIndCtxFree(&usNewCtx, 0))
										{
											PCONTEXT_IN_THREAD pContextThread;

											sDevIoIC.psCtxCnx[usNewCtx].ulHdl = sDevIoIC.ulNextHdlCtx++;
											sDevIoIC.psCtxCnx[usNewCtx].bServer = TRUE;
											sDevIoIC.psCtxCnx[usNewCtx].skSocket = skSocket;
											sDevIoIC.psCtxCnx[usNewCtx].bFree = FALSE;
											time( &sDevIoIC.psCtxCnx[usIndCtx].lastUsed );
											sDevIoIC.psCtxCnx[usNewCtx].bDcnxSollicited = FALSE;

											// Ne pas envoyer d'acquittement de connexion au serveur dans le thread de réception :
											sDevIoIC.psCtxCnx[usNewCtx].usCnxPriority = DEVIO_UNSIGNIFIANT_S;

											// on a créer une socket de service.. on lance le thread de gestion 
											// des réceptions de données
											// lancer le THREAD d'écoute des client : il lance un thread par 
											// connexion client;
											pContextThread = (PCONTEXT_IN_THREAD)DevIOMemAlloc(sizeof(CONTEXT_IN_THREAD));
											pContextThread->skSocket = skSocket;
											pContextThread->usIndCtx = usNewCtx;
											pContextThread->sinAdresseSocketService = sinAdresseSocketService;
											pContextThread->sin_port = sinAdresseSocketEcoute.sin_port;

											sDevIoIC.psCtxCnx[usNewCtx].hThreadReceiveTCPIP_In = 
												DevIOCreateThread(NULL,
															0, 
															ThreadDevIOReceiveTCPIP_In,
															(PVOID)pContextThread, // paramètres du thread
															0,&dwThreadID);
											DevIOAnalyserMsg( "DevIOCreateThread ThreadDevIOReceiveTCPIP %lu...", dwThreadID);

											if(sDevIoIC.psCtxCnx[usNewCtx].hThreadReceiveTCPIP_In == NULL)
												iErreur = DEVIO_SYSTEM_ERROR ;
										}
										else
										{
											struct linger so_linger;
											so_linger.l_onoff = 1;
											so_linger.l_linger = 0;
											setsockopt (skSocket,
														  SOL_SOCKET,
														  SO_LINGER,
														  (char *) &so_linger,
														  sizeof so_linger);

											DevIOAnalyserLinesError("/Too many connections (%u max)/", sDevIoIC.usNbMaxConnect);
											closesocket(skSocket);
											DevIOAnalyserMsg("closesocket_14(%u)", skSocket);
										}
									}
								}
							}
						} while ( !iErreur && ( G_usTypeSimul==SIMUL_RS232 || sDevIoIC.psIncomingCallDestination->usNumberOfEquipmentInterface ) );
						// Si on ne simule pas une RS232, on ne se remet pas en écoute

						// Suppression de la socket d'écoute
						{
							LONG skSocketEcoute;
							skSocketEcoute = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, INVALID_SOCKET);
							if (skSocketEcoute != INVALID_SOCKET)
							{
								closesocket (skSocketEcoute);
								DevIOAnalyserMsg("closesocket_15(<%u> %u)", usIndCtx, skSocketEcoute);
							}
						}

					DevIOAnalyserMsg("TCP/IP ended listen/accept %d ",iErreur);								
					}
				}
			}
		}
	}

	CloseHandle(sDevIoIC.psCtxCnx[usIndCtx].hThreadListenTCPIP);
	sDevIoIC.psCtxCnx[usIndCtx].hThreadListenTCPIP = NULL;

	DevIOAnalyserMsg( "ThreadDevIOListenAcceptTCPIP stopped...");

	return 0;
}


DWORD WINAPI ThreadDevIOConnectTCPIP(PVOID pVal)
{
INT		iErreur ;
USHORT  usIndCtx;

DevIOAnalyserMsg("ThreadDevIOConnectTCPIP started...");

	usIndCtx=(USHORT)pVal;

	do{
		// on cherche à se connecter au canal distant...
		do {
			iErreur = DevIOSocketConnect(usIndCtx);
			
			if(iErreur)
			{
				// le distant n'est pas initialisé
				Sleep(1000);
			}

		} while(iErreur);

		// Ne pas envoyer d'acquittement de connexion au serveur dans le thread de réception :
		sDevIoIC.psCtxCnx[usIndCtx].usCnxPriority = DEVIO_UNSIGNIFIANT_S;
		// on appelle la fonction qui reste à l'écoute des réception tant que
		// la socket est valide...

		ProcessReceivedData(usIndCtx);

	}while(TRUE);

	CloseHandle(sDevIoIC.psCtxCnx[usIndCtx].hThreadListenTCPIP);
	sDevIoIC.psCtxCnx[usIndCtx].hThreadListenTCPIP = NULL;

DevIOAnalyserMsg("ThreadDevIOConnectTCPIP stopped...");

	return 0;
}

USHORT DevIOTCPIPSocketInit(VOID)
{
USHORT usErreur = DEVIO_OK ;
WORD	wVersionVoulue;
WSADATA	wsaData;
INT iErreur;

	wVersionVoulue = MAKEWORD(TCPIP_SOCKETVERSION_H,TCPIP_SOCKETVERSION_L);

	/** négociation avec la DLL sur l'emploi du numéro de version des fonctions Windows Socket **/
	iErreur = WSAStartup(wVersionVoulue, &wsaData);

	if (iErreur)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
		DevIOAnalyserMsg("TCP/IP initialisation error %d",iErreur);								
		usErreur = DEVIO_SYSTEM_ERROR ;
	}
	else
	{
		/** si la version sur laquelle a abouti la négociation est différente de 1.1 **/
		if ( LOBYTE(wsaData.wVersion) != TCPIP_SOCKETVERSION_L || 
			HIBYTE(wsaData.wVersion) != TCPIP_SOCKETVERSION_H)
		{
			//** on termine l'utilisation de la DLL Windows Socket **/
			WSACleanup();
		}
	}

return(usErreur);
}

USHORT	DevIoICInitialisation( PDEVIO_SRV_INIT_INTERFACE_CHANNEL pChannelInit )
{
USHORT	usErreur = DEVIO_OK;
CHAR    *pszToken;
CHAR			szBuffer[255];

	if(sDevIoIC.bLog)
		DevIOAnalyserLogOpen(DevIOSetGetLogPathFromDataBase(pChannelInit->pszDataBase),TRUE);

	// initialisation de TCPIP
	usErreur = DevIOTCPIPSocketInit();

	if(!usErreur)
	{
		// Si on simule une RS232
		if (G_usTypeSimul == SIMUL_RS232)
		{
			DWORD dwThreadID;

			sDevIoIC.psCtxCnx[0].ulHdl = sDevIoIC.ulNextHdlCtx++;
			sDevIoIC.psCtxCnx[0].bFree = FALSE;

			sDevIoIC.psCtxCnx[0].hThreadListenTCPIP = 
								DevIOCreateThread (NULL,
												0, 
												ThreadDevIOConnectTCPIP,
												0, // paramètres du thread
												0,&dwThreadID);
			DevIOAnalyserMsg("DevIOCreateThread ThreadDevIOConnectTCPIP %lu...", dwThreadID);
		}
		else if ( ( pszToken = strstr( pChannelInit->sChannel.aucAddress, "-S " ) ) != 0 )
		{
			sDevIoIC.psCtxCnx[0].ulHdl = sDevIoIC.ulNextHdlCtx++;
			sDevIoIC.psCtxCnx[0].bFree = FALSE;
			time( &sDevIoIC.psCtxCnx[0].lastUsed );
			sDevIoIC.psCtxCnx[0].bServer = TRUE;
			sDevIoIC.usNbConnection++;

			DevIOAnalyserMsg("usNbConnection++ (3) - %u => %u", 0, sDevIoIC.usNbConnection);

			sDevIoIC.psCtxCnx[0].aucHost[0] = '\0';

			// Recherche du numéro de port utilisé
			if(sscanf(pszToken, "%s%hu",
								szBuffer,
								&sDevIoIC.psCtxCnx[0].usPortTcpIp) != 2)
			{
				usErreur = DEVIO_BAD_PARAMETERS;
			}
		}
	}

	// Si on simule une RS232 et que le thread socket n'a pas put être lancé
	if((sDevIoIC.psCtxCnx[0].hThreadListenTCPIP == NULL) && (G_usTypeSimul == SIMUL_RS232))
	{
		usErreur = DEVIO_SYSTEM_ERROR;
	}

	// initialisation des statuts en retour
	pChannelInit->sHeader.sStatus.usBoard = DEVIO_OK;

	if(!usErreur)
	{
		pChannelInit->sHeader.sStatus.usChannel = DEVIO_OK;
		pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	}
	else
	{
		pChannelInit->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
		pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_SYSTEM_ERROR;
	}
	// mémorisation des données d'initialisation par défaut
	sDevIoIC.sChannelSetup = *pChannelInit;

	DevIOAnalyserSetup(sDevIoIC.sChannelSetup.sChannelParameters);

	InitializeCriticalSection( &g_criticalSection );

return(usErreur);
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICTCPIP									*
*	 Nom Fonction			: DevIOTCPIPConnection					        *
*																			*
*****************************************************************************
*																			*
*	 Description  :	Gère la connexion de l'équipement à l'interface			*
*																			*
*	 Valeurs de retour : 													*
*																			*
*	 - USHORT : cette fonction retourne le status de l'interface			*
*																			*
*	 paramètres d'appel :                                                   *
*																			*
*	 - pCnx : Requete de connexion											*
*																			*
*****F1**********************************************************************/
USHORT	DevIoICConnection( PDEVIO_SRV_CNX pCnx, USHORT usPriority )
{
USHORT			usErreur = DEVIO_OK;
CHAR            *pszToken;
CHAR			szBuffer[255];
DWORD			dwThreadID;	
USHORT			usCnxStatus;
CHAR			szCallAddress[DEVIO_LEN_CALL_ADDRESS + 1];

	DevIOAnalyserInformations(0,"Call <%s> @Call<%s> @Eq<%s>	                   ",
												pCnx->aucEquipmentName,
												pCnx->aucEquipmentCallAddress,
												pCnx->aucEquipmentAddress);

	// Si on ne simule pas RS232 (MODEM)
	if (G_usTypeSimul != SIMUL_RS232)
	{
		USHORT usIndCtx;
		BOOL ok = TRUE;
		BOOL bCallback = pCnx->iCallback && pCnx->ulContext != DEVIO_UNSIGNIFIANT;

		if (bCallback)
		{
			HANDLE hThreadReceiveTCPIP_In = sDevIoIC.psCtxCnx[pCnx->ulContext].hThreadReceiveTCPIP_In;

			if (hThreadReceiveTCPIP_In != NULL)
				WaitForSingleObject(hThreadReceiveTCPIP_In, 1000);
			usIndCtx = (USHORT)pCnx->ulContext;
			DevIOAnalyserMsg("Reuse callback context : %u", usIndCtx);
			pCnx->ulContext = DEVIO_UNSIGNIFIANT; // Ne pas réutiliser deux fois
		}
		else
		{
			ok = DevIOGetFirstIndCtxFree(&usIndCtx, sDevIoIC.ulDisconnectDelay);
			DevIOAnalyserMsg("Allocating new context : %u", usIndCtx);
		}

		// Recherche d'un indice de contexte libre
		if(ok)
		{
			// Extraction, dans l'adresse d'appel de l'équipement, de l'adresse IP et du num port utilisé
			strcpy (szCallAddress, pCnx->aucEquipmentCallAddress);

			// Retournement de l'adresse en cas de callback
			if (bCallback && strlen(szCallAddress) > 5 && szCallAddress[5] == 'C')
			{
				szCallAddress[5] = 'S';
			}
			else if (bCallback)
			{
				pCnx->sHeader.sStatus.usEquipment = pCnx->sHeader.sStatus.usChannel = DEVIO_NOT_AVAILABLE;
				return DEVIO_SYSTEM_ERROR;
			}

			usErreur = DevIOGetICCallAddress (DEVIO_IC_TCPIP, szCallAddress);

			if (usErreur == DEVIO_OK)
			{
				if(!sDevIoIC.bNoClient && (pszToken = strstr(szCallAddress , "-C ")) != 0)
				{
					// L'équipement à connecter est client TCP/IP : l'interface canal est donc serveur
					sDevIoIC.psCtxCnx[usIndCtx].bServer = TRUE;

					sDevIoIC.psCtxCnx[usIndCtx].aucHost[0] = '\0';

					// Recherche de l'adresse IP et du numéro de port utilisé
					if(sscanf(pszToken, "%s%s%hu",
										szBuffer,
										sDevIoIC.psCtxCnx[usIndCtx].aucHost,
										&sDevIoIC.psCtxCnx[usIndCtx].usPortTcpIp) != 3)
					{
						// Recherche du numéro de port utilisé
						if(sscanf(pszToken, "%s%hu",
											szBuffer,
											&sDevIoIC.psCtxCnx[usIndCtx].usPortTcpIp) != 2)
						{
							usErreur = DEVIO_BAD_PARAMETERS;
						}
					}
				}
				else if(pszToken = strstr(szCallAddress , "-S "))
				{
					// L'équipement à connecter est serveur TCP/IP : l'interface canal est donc client
					sDevIoIC.psCtxCnx[usIndCtx].bServer = FALSE;

					// Recherche de l'adresse IP et du numéro de port utilisé
					if(sscanf(pszToken, "%s%s%hu",
										szBuffer,
										sDevIoIC.psCtxCnx[usIndCtx].aucHost,
										&sDevIoIC.psCtxCnx[usIndCtx].usPortTcpIp) != 3)
					{
						usErreur = DEVIO_BAD_PARAMETERS;
					}
				}
				else
				{
					usErreur = DEVIO_BAD_PARAMETERS;
				}
			}
			if ( usErreur == DEVIO_BAD_PARAMETERS || usErreur == DEVIO_BAD_CONFIG )
			{
				pCnx->sHeader.sStatus.usEquipment = usErreur;
				pCnx->sHeader.sStatus.usChannel = usErreur;
			}

			if(usErreur == DEVIO_OK)
			{
				// Récupération du nom de l'interface equipement avec laquelle il faut communiquer
				strcpy(sDevIoIC.psCtxCnx[usIndCtx].aucEquipmentInterface, pCnx->aucEquipmentInterfaceName);

				// Mémo de la requête de connexion
				memcpy(&sDevIoIC.psCtxCnx[usIndCtx].sCnx,
					   pCnx,
					   sizeof( DEVIO_SRV_CNX ) );

				sDevIoIC.psCtxCnx[usIndCtx].usCnxPriority = usPriority;

				if(sDevIoIC.psCtxCnx[usIndCtx].bServer)
				{
					// le canal est en mode SERVER TCPIP => on lance le thread d'écoute des 
					// connexion IP
					// lancer le THREAD d'écoute des CANAUX Distant : il lance un thread par 
					// connexion : normalement, une connexion deux à deux..
					sDevIoIC.psCtxCnx[usIndCtx].hThreadListenTCPIP = 
										DevIOCreateThread (NULL,
										 				0, 
														ThreadDevIOListenAcceptTCPIP,
														(PVOID)usIndCtx, // paramètres du thread
														0,&dwThreadID);
						DevIOAnalyserMsg( "DevIOCreateThread ThreadDevIOListenAcceptTCPIP %lu...", dwThreadID);

					if(sDevIoIC.psCtxCnx[usIndCtx].hThreadListenTCPIP==NULL)
					{
						usErreur = DEVIO_SYSTEM_ERROR;
					}
					else
					{
						// la connexion est en cours
						//usCnxStatus = DEVIO_BUSY;
						usCnxStatus = DEVIO_PROCEEDING;

						DevIoICSetConnectionRequestStatus( pCnx, usIndCtx, usCnxStatus );
					}
				}
				else
				{
					// F.D Le contexte n'est plus libre
					sDevIoIC.psCtxCnx[usIndCtx].ulHdl = sDevIoIC.ulNextHdlCtx++;
					sDevIoIC.psCtxCnx[usIndCtx].bFree = FALSE;
					time( &sDevIoIC.psCtxCnx[usIndCtx].lastUsed );


					// Déclencher la connection socket :
					sDevIoIC.psCtxCnx[usIndCtx].skSocket = INVALID_SOCKET;

					sDevIoIC.psCtxCnx[usIndCtx].hThreadReceiveTCPIP_Out = 
							DevIOCreateThread(NULL,
										0, 
										ThreadDevIOReceiveTCPIP_Out,
										(PVOID)usIndCtx, // paramètres du thread
										0,&dwThreadID);
					DevIOAnalyserMsg( "DevIOCreateThread ThreadDevIOReceiveTCPIP %lu...", dwThreadID);

					if(sDevIoIC.psCtxCnx[usIndCtx].hThreadReceiveTCPIP_Out == NULL)
					{
						usErreur = DEVIO_SYSTEM_ERROR;
						// F.D Le contexte est libre
						sDevIoIC.psCtxCnx[usIndCtx].bFree = TRUE;
						time( &sDevIoIC.psCtxCnx[usIndCtx].lastUsed );
						DevIOAnalyserMsg( "usErreur = DEVIO_SYSTEM_ERROR");
					}
					else
					{
						usErreur = DEVIO_BUSY;
							DevIOAnalyserMsg( "usErreur = DEVIO_BUSY");
					}
				}
			}
		}
		else
		{
			pCnx->sHeader.sStatus.usEquipment = DEVIO_NOT_AVAILABLE;
			pCnx->sHeader.sStatus.usChannel = DEVIO_NOT_AVAILABLE;
		}
	}
	else
	{
		if(sDevIoIC.psCtxCnx[0].skSocket)
		{
			USHORT			usIdCnx;

			DevIOAnalyserMsg("Connection                    ");

			DevIOAnalyserInformations(0,"Call <%s> @Call<%s> @Eq<%s> on <%s>                    ",
										pCnx->aucEquipmentName,
										pCnx->aucEquipmentCallAddress,
										pCnx->aucEquipmentAddress,
										pCnx->sChannel.aucAddress);

			// Réserver un contexte de connexion (TIMER TEMPS ENVELOPPE ET INACTIVITE)
			if(DevIOCnxAlloc(pCnx,&usIdCnx))
			{
				// Contexte OK
				// Indiquer de l'activité sur cette connexion : les TIMER s'enclenchent
				DevIOCnxSuccess(pCnx,DEVIO_UNSIGNIFIANT_S,NULL);
				
				// Status de traitement
				pCnx->sHeader.sStatus.usBoard = DEVIO_OK;
				pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
				pCnx->sHeader.sStatus.usEquipment = pCnx->sHeader.sStatus.usChannel = DEVIO_CONNECTION;

				// Récupération du nom de l'interface equipement avec laquelle il faut communiquer
				strcpy(sDevIoIC.psCtxCnx[0].aucEquipmentInterface, pCnx->aucEquipmentInterfaceName);


				// adopter les paramètres de la connexion courante
				DevIOAnalyserSetup(pCnx->sChannelParameters);

				// Mémorisation du status
				sDevIoIC.usCurrentChannelStatus = DEVIO_CONNECTION;

				// Mémo de la requête de connexion
				memcpy(&sDevIoIC.psCtxCnx[0].sCnx,
					   pCnx,
					   sizeof(DEVIO_SRV_CNX ));

				sDevIoIC.psCtxCnx[0].usCnxPriority = DEVIO_UNSIGNIFIANT_S;

				sDevIoIC.usNbConnection++;

				DevIOAnalyserMsg("usNbConnection++ (4) - %u => %u", 0, sDevIoIC.usNbConnection);
			}
			else
			{
				// pas de contexte de connexion dispo 
				pCnx->sHeader.sStatus.usEquipment = pCnx->sHeader.sStatus.usChannel = DEVIO_NOT_AVAILABLE;
			}
		}
		else
		{
			// pas de connexion IP => pas de porteuse...
			pCnx->sHeader.sStatus.usEquipment = pCnx->sHeader.sStatus.usChannel = DEVIO_NO_CARRIER;
			// erreur sur l'analyseur
			DevIOAnalyserMsg("Connection on invalid socket...");								
		}
		
		DevIOAnalyserInformations(2,"Status <%s>               ",
						DevIOStatus2Text(pCnx->sHeader.sStatus.usChannel) );
	}

	pCnx->ulContext = DEVIO_UNSIGNIFIANT; // Reset du contexte si passage à un autre canal

return(usErreur);
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICPCPIP									*
*	 Nom Fonction			: DevIOICDisconnection					        *
*																			*
*****************************************************************************
*																			*
*	 Description  :	Gère la déconnection de l'équipement à l'interface		*
*																			*
*	 Valeurs de retour : 													*
*																			*
*	 - USHORT : cette fonction retourne le status de l'interface			*
*																			*
*	 paramètres d'appel :                                                   *
*																			*
*	 - usRid : Identifiant de la requete									*
*	 - pDcnx : Requete de déconnexion										*
*																			*
*****F1**********************************************************************/
USHORT	DevIoICDisconnection(USHORT usRid, PDEVIO_SRV_DCNX pDcnx)
{
	USHORT	usErreur = DEVIO_OK;
	USHORT	usIndCtx;
	HANDLE	handleToWait = 0;

	DevIOAnalyserMsg("Disconnection                        ");

	DevIOAnalyserInformations(0,"Call <%s> @Call<%s> @Eq<%s> on <%s> : <%s>",
									pDcnx->aucEquipmentName,
									pDcnx->aucEquipmentCallAddress,
									pDcnx->aucEquipmentAddress,
									pDcnx->sChannel.aucAddress,
									DevIOStatus2Text(pDcnx->sHeader.sStatus.usChannel));

	// Si on ne simule pas une RS232
	if ( G_usTypeSimul != SIMUL_RS232 && pDcnx->aucEquipmentCallAddress[0] != '\0' )
	{
		if(DevIOGetIndCtx(&usIndCtx, pDcnx->aucEquipmentCallAddress, 0))
		{
			// La déconnexion est sollicitée
			sDevIoIC.psCtxCnx[usIndCtx].bDcnxSollicited = TRUE;

			if (pDcnx->iCallback && usRid == DEVIO_RID_DISCONNECTION) // On ne libère pas le buffer si callback demandé
			{
				pDcnx->ulContext = usIndCtx;
			}
			else
			{
				DevIOAnalyserMsg("/Sollicited Disconnection/ <%u>", usIndCtx);

				// Une connexion en moins
				if (sDevIoIC.usNbConnection != 0)
					sDevIoIC.usNbConnection--;
				else
					DevIOAnalyserError("/Sollicited Disconnection/ number of connections already nul");
				sDevIoIC.psCtxCnx[usIndCtx].bFree = TRUE;
				time( &sDevIoIC.psCtxCnx[usIndCtx].lastUsed );
				sDevIoIC.psCtxCnx[usIndCtx].usCnxEquipmentStatus = DEVIO_DISCONNECTION;

				DevIOAnalyserMsg("usNbConnection-- (3) - %u => %u", usIndCtx, sDevIoIC.usNbConnection);
			}

			// On déconnecte tout
			{
				LONG skSocketEcoute;
				skSocketEcoute = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute, INVALID_SOCKET);
				if (skSocketEcoute != INVALID_SOCKET)
				{
					// Close violent et rapide
					if (usRid == DEVIO_RID_UNSOLLICITED_DISCONNECTION)
					{
						struct linger so_linger;
						so_linger.l_onoff = 1;
						so_linger.l_linger = 0;
						setsockopt (skSocketEcoute,
									  SOL_SOCKET,
									  SO_LINGER,
									  (char *) &so_linger,
									  sizeof so_linger);
					}
					handleToWait = sDevIoIC.psCtxCnx[usIndCtx].hThreadListenTCPIP;
					closesocket(skSocketEcoute);
					DevIOAnalyserMsg("closesocket_16(<%u> %u)", usIndCtx, skSocketEcoute);
				}
			}
			{
				LONG skSocket;
				skSocket = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocket, INVALID_SOCKET);
				if (skSocket != INVALID_SOCKET)
				{
					// Close violent et rapide
					if (usRid == DEVIO_RID_UNSOLLICITED_DISCONNECTION)
					{
						struct linger so_linger;
						so_linger.l_onoff = 1;
						so_linger.l_linger = 0;
						setsockopt (skSocket,
									  SOL_SOCKET,
									  SO_LINGER,
									  (char *) &so_linger,
									  sizeof so_linger);
					}
					handleToWait = sDevIoIC.psCtxCnx[usIndCtx].hThreadReceiveTCPIP_In;
					if (handleToWait == 0)
						handleToWait = sDevIoIC.psCtxCnx[usIndCtx].hThreadReceiveTCPIP_Out;

					closesocket (skSocket);
					DevIOAnalyserMsg("closesocket_17(<%u> %u)", usIndCtx, skSocket);
				}
			}

			if (handleToWait != 0)
				WaitForSingleObject(handleToWait, 1000);
		}
	}

	// Status de traitement
	pDcnx->sHeader.sStatus.usBoard = DEVIO_OK;
	pDcnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;

	// Si on ne simul pas une RS232 et qu'il y a encore d'autre connexion, 
	// le status du canal est inchangé
	if(G_usTypeSimul == SIMUL_RS232 || sDevIoIC.usNbConnection == 0)
	{
		sDevIoIC.usCurrentChannelStatus = DEVIO_DISCONNECTION;
	}
	else
	{
		// Il reste au moins une connexion

		// Mise à jour du status du canal
		sDevIoIC.usCurrentChannelStatus = DevIOGetCnxChannelStatus();
	}

	if (!pDcnx->iCallback || usRid == DEVIO_RID_UNSOLLICITED_DISCONNECTION)
	{
		// libérer le contexte de cette connexion
		DevIOCnxFree(pDcnx,DEVIO_UNSIGNIFIANT_S);
	}

	pDcnx->sHeader.sStatus.usChannel = sDevIoIC.usCurrentChannelStatus;

	// repli par défaut
	DevIOAnalyserSetup(sDevIoIC.sChannelSetup.sChannelParameters);

return(usErreur);
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICTCPIP									*
*	 Nom Fonction			: DevIoICSend									*
*																			*
*****************************************************************************
*																			*
*	 Description  :	Permet d'écrire un flux d''octets vers un ports socket  *
*	
* La demande précise le CANAL  à utiliser. Dans le cas de TCPIP, il n'y
* a pas de réel canal. En RS232 ou sur un modem, les équipements ont une 
* adresse de connexion (le num de téléphone par exemple) et plusieurs 
* équipement sont joints via un meme canal.
*
*
*	Canal 1 
*	= Port TCPIP+(Rs485,RS422..)-----------------------------------------
*	@Canal = COMx					|		|			|
*								  EQ1		EQ2			EQ3 
*								  (pas d'@ de connexion)
*
*
*	Canal 1 
*	= Port TCPIP + (MODEM) .. ... (MODEM)----------------------------
*	@Canal = COMx							|			|			|
*										  EQ1			EQ2			EQ3 
* 									(@ de connexion = Numéro de TEL 
*													: 1 unique tous les EQ)
*
*
																			*
*	 Valeurs de retour : 													*
*																			*
*	 - USHORT : cette fonction retourne le status de l'interface			*
*																			*
*	 paramètres d'appel :                                                   *
*																			*
*	 - usRid : Identifiant de la requete									*
*	 - pSend : Requete d'émission											*
*																			*
*****F1**********************************************************************/
USHORT DevIoICSend( USHORT usRid, PDEVIO_SRV_SEND pSend)
{
USHORT usErreur = DEVIO_OK;
INT iNbBytes;
fd_set				Writefds;
struct timeval		Timeout;


USHORT usDisturbNumberOfByte;				// pour simulation de perturbations de trames émises.
BYTE  abyDisturbFrame[MAX_BYTE_DISTURB];

USHORT usIndCtx;

	Timeout.tv_sec = 0;
	Timeout.tv_usec = 300000; // 300 ms

	// Si on simule une RS232, il n'y a qu'une conexion
	if(G_usTypeSimul == SIMUL_RS232)
	{
		usIndCtx = 0;
	}
	else // Plusieurs connexions possibles
	{
		// Si on ne retrouve pas l'équipement connecté, on ne peut pas continuer
		if(!DevIOGetIndCtx(&usIndCtx, pSend->aucEquipmentCallAddress, pSend->ulControlFlag))
		{
			usErreur = DEVIO_NO_OK;
		}
	}

	if(usErreur == DEVIO_OK)
	{
		if(	sDevIoIC.psCtxCnx[usIndCtx].skSocket != INVALID_SOCKET)
		{
			//DevIOAnalyserMsg("Send.....");

			// l'interface canal indique qu'il y a de l'activité sur le canal
			// on précise le canal ou son ID de connexion si connu. dans notre cas, on ne travaille
			// qu'avec l'adresse canal.
			DevIOChannelActivitySuccess(0, sDevIoIC.psCtxCnx[usIndCtx].usCnxId);

			sDevIoIC.usCmpSendDisturbation += 1 ; // une émission en plus

			if(!sDevIoIC.bDisorder)
			{
				// On regarde si le socket est prêt pour une écriture
				FD_ZERO(&Writefds);
				FD_SET(sDevIoIC.psCtxCnx[usIndCtx].skSocket,&Writefds);
				if(select(0, NULL, &Writefds, NULL, &Timeout)==1)
				{
					// mode normal de fonctionnement
					// Ecriture des données sur le port
					iNbBytes = send(sDevIoIC.psCtxCnx[usIndCtx].skSocket, (PCHAR)pSend->abyFrame,
								(INT)pSend->ulNumberOfByte, NO_FLAG_SOCKET);

					DevIOAnalyserLines(DEVIO_ANALYSER_SEND,pSend->abyFrame,
										(USHORT)pSend->ulNumberOfByte,
										sDevIoIC.bDtr,
										sDevIoIC.bDsr,
										sDevIoIC.bRing,
										sDevIoIC.bCd,
										sDevIoIC.bRts,
										sDevIoIC.bCts);
				}
				else
				{
					LONG skSocket;
					// Le socket n'est pas OK pour une écriture : on détruit le socket,
					// la déconnexion sera vue par le thread de lecture
					skSocket = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocket, INVALID_SOCKET);
					if (skSocket != INVALID_SOCKET)
					{
						closesocket (skSocket);
						DevIOAnalyserMsg("closesocket_18(<%u> %u)", usIndCtx, skSocket);
					}
					DevIOAnalyserMsg( "Send on non ready socket <%u>...", usIndCtx );								
				}

			}
			else 
			{
				// mode avec perturbations automatiques, pour tests d'endurance communicatio série...
				if((sDevIoIC.usCmpSendDisturbation % sDevIoIC.usModuloDisturbation) == 0 )
				{
					// créer une perturbation pseudo aléatoire...
					DevIOPDUDisorder((USHORT)pSend->ulNumberOfByte,pSend->abyFrame,MAX_BYTE_DISTURB,
										&usDisturbNumberOfByte,abyDisturbFrame);

					// On regarde si le socket est prêt pour une écriture
					FD_ZERO(&Writefds);
					FD_SET(sDevIoIC.psCtxCnx[usIndCtx].skSocket,&Writefds);
					if(select(0, NULL, &Writefds, NULL, &Timeout)==1)
					{
						iNbBytes = send(sDevIoIC.psCtxCnx[usIndCtx].skSocket, (PCHAR)abyDisturbFrame,
										(INT)usDisturbNumberOfByte, NO_FLAG_SOCKET);
				
						DevIOAnalyserLines(DEVIO_ANALYSER_SEND,abyDisturbFrame,
										usDisturbNumberOfByte,
										sDevIoIC.bDtr,
										sDevIoIC.bDsr,
										sDevIoIC.bRing,
										sDevIoIC.bCd,
										sDevIoIC.bRts,
										sDevIoIC.bCts);
					}
					else
					{
						LONG skSocket;
						// Le socket n'est pas OK pour une écriture : on détruit le socket,
						// la déconnexion sera vue par le thread de lecture
						skSocket = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocket, INVALID_SOCKET);
						if (skSocket != INVALID_SOCKET)
						{
							closesocket (skSocket);
							DevIOAnalyserMsg("closesocket_19(<%u> %u)", usIndCtx, skSocket);
						}

						DevIOAnalyserMsg( "Send on non ready socket <%u>...", usIndCtx );								
					}
				}
				else
				{
					// On regarde si le socket est prêt pour une écriture
					FD_ZERO(&Writefds);
					FD_SET(sDevIoIC.psCtxCnx[usIndCtx].skSocket,&Writefds);
					if(select(0, NULL, &Writefds, NULL, &Timeout)==1)
					{
						// mode normal de fonctionnement
						// Ecriture des données sur le port
						iNbBytes = send(sDevIoIC.psCtxCnx[usIndCtx].skSocket, (PCHAR)pSend->abyFrame,
									(INT)pSend->ulNumberOfByte, NO_FLAG_SOCKET);

						DevIOAnalyserLines(DEVIO_ANALYSER_SEND,pSend->abyFrame,
										(USHORT)pSend->ulNumberOfByte,
										sDevIoIC.bDtr,
										sDevIoIC.bDsr,
										sDevIoIC.bRing,
										sDevIoIC.bCd,
										sDevIoIC.bRts,
										sDevIoIC.bCts);
					}
					else
					{
						LONG skSocket;
						// Le socket n'est pas OK pour une écriture : on détruit le socket,
						// la déconnexion sera vue par le thread de lecture
						skSocket = InterlockedExchange(&sDevIoIC.psCtxCnx[usIndCtx].skSocket, INVALID_SOCKET);
						if (skSocket != INVALID_SOCKET)
						{
							closesocket (skSocket);
							DevIOAnalyserMsg("closesocket_20(<%u> %u)", usIndCtx, skSocket);
						}

						DevIOAnalyserMsg( "Send on non ready socket <%u>...", usIndCtx );								
					}
				}
			}

			// afficher les temps entre réception et émission
			DevIOAnalyserTiming(sDevIoIC.psCtxCnx[usIndCtx].sCnx.sChannel.aucAddress,DEVIO_UNSIGNIFIANT_S);

			// l'IE veut un ack de l'émission
			if(usRid = DEVIO_RID_SEND_WITH_ACK)
			{
				// compléter les statuts
				pSend->sStatus.usChannelInterface = DEVIO_OK;

				// compléter le nombre de caractères émis réellement.
				//
				if(iNbBytes != SOCKET_ERROR)
				{
					pSend->ulNumberOfByteSend = (ULONG)iNbBytes ;
				}
				else
				{
					// Erreur de transmission sur la socket
					pSend->ulNumberOfByteSend = 0 ;
				}
			}
		}
		else
		{
			// erreur sur l'analyseur
			DevIOAnalyserMsg( "Send on invalid socket <%u>...", usIndCtx );								
		}
	}
	else
	{
		// erreur sur l'analyseur
		DevIOAnalyserMsg("Send to unconnected equipment...");								
	}

return(usErreur);
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOTCPIP									*
*	 Nom Fonction			: DevIOICIoControl		                        *
*																			*
*****************************************************************************
*																			*
*	 Description  :	Permet le contrôle des ports
*																			*
*	 Valeurs de retour : 													*
																			*
*	 paramètres d'appel :                                                   *
*																			*
*	 - usRid : Identifiant de la requete									*
*	 - pIoControl : Requete de controle										*
*																			*
*****F1**********************************************************************/
USHORT DevIoICIoControl( USHORT usRid, PDEVIO_SRV_IOCTRL pIoControl)
{
USHORT		usErreur = DEVIO_OK;

	DevIOAnalyserMsg("I/O control...");

return usErreur;
}
/********************************************************************************
*									MAIN										*
********************************************************************************/
VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT	usCmp =0 ;
		USHORT	usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
		UCHAR	pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT	usRid;							// identifiant de la requête.
		USHORT	usLength;						// longueur de la requête
		USHORT	usPriority;						// priorité de la requête
		ULONG	ulId	;							// Identifiant unique de la requete.	
		PVOID	pRequest;						// pointeur sur les requêtes reçues.
		USHORT	usAnalyseurLigne = FALSE ; 
		USHORT	usTestErreur = 0;
		UCHAR	auchAnalyseur[80];
		UCHAR	auchModeAnalyseur[80];
		DEVIO_CONTEXT_CNX sCtxCnx;
		USHORT	usIndCtx;

		memset(&sDevIoIC, 0, sizeof sDevIoIC);
		
		// pour la simulation
		sDevIoIC.usNbMaxConnect = 1;		// par défaut 1 connexions à la fois

		// Pas de connexion en cours
		sDevIoIC.usNbConnection = 0;

		sDevIoIC.usCurrentChannelStatus = DEVIO_DISCONNECTION;
			
		memset(&sCtxCnx,0,sizeof(sCtxCnx));

		strcpy(auchModeAnalyseur,DEVIO_ANALYSER_TXRX); // précise le mode ligne Tx Rx par défaut	

		// l'interface est lancée par le serveur DevIO 
		// elle reçoit un ensemble d'arguments prédéfinis et un ensemble d'arguments libres
		// renseignés ans DevIO Studio
		while(usCmp < Argc)
		{
			if(_stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces canaux reçoivent en argument le nom du serveur DEVIO
				// Ce nom doit être mémorisé. car il peut être dynamique (plusieurs serveurs
				// dur une même machine.
				strcpy(sDevIoIC.aucServerName,Argv[usCmp+1]);

			}

			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces canaux reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoIC.aucName,Argv[usCmp+1]);

				// il faut s'enregistrer dans DEVIO. fonction du KIT
				usError = DevIOOpen(sDevIoIC.aucName,sDevIoIC.aucServerName);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les canaux reçoivent en argument leur handle, pour information
				// Le HANDLE est lisible dans le fichier "Dictionnary.txt", généré sous le 
				// répertoire des binaires de la base.
				// Mémorisation facultative
				sDevIoIC.hHandle=atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les canaux reçoivent en argument leur indexe dans le type 
				// DEVIO_CHANNEL. Pour information: mémorisation facultative
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-C")==0)
			{
				// L'interface canal est client d'une interface canal distante serveur
				// on obtient le Host Name ou l'@IP du distant et son Port d'écoute.
				sCtxCnx.bServer = FALSE;
				strcpy( sCtxCnx.aucHost, Argv[usCmp+1] ); // nom HOST ou @ IP du distant
				sCtxCnx.usPortTcpIp = atoi(Argv[usCmp+2])	;	 // Port TCPIP
				usCmp += 2 ;

				// L'interface canal simule une RS232
				G_usTypeSimul = SIMUL_RS232;
			}

			if(_stricmp(Argv[usCmp],"-NBCNX")==0)
			{
				// L'interface canal peut supportée N connexions simultanées
				sDevIoIC.usNbMaxConnect = atoi(Argv[usCmp+1]);
				usCmp += 1 ;

				// Pour multi-points
				if(sDevIoIC.usNbMaxConnect>1)
				{
					G_usTypeSimul = SIMUL_MULTI_RS232;
				}
			}

			if(_stricmp(Argv[usCmp],"-PING")==0)
			{
				sDevIoIC.ulPingTimeout = atoi(Argv[usCmp+1]);
				usCmp += 1;
			}

			if(_stricmp(Argv[usCmp],"-PINGINT")==0)
			{
				sDevIoIC.ulPingInterval = atoi(Argv[usCmp+1]);
				usCmp += 1;
			}

			if(_stricmp(Argv[usCmp],"-DDLY")==0)
			{
				sDevIoIC.ulDisconnectDelay = atoi(Argv[usCmp+1]);
				usCmp += 1;
			}

			if(_stricmp(Argv[usCmp],"-NOCL")==0)
			{
				sDevIoIC.bNoClient = TRUE;
			}

			if(_stricmp(Argv[usCmp],"-RESOLV")==0)
			{
				sDevIoIC.bResolv = TRUE;
			}

			if(_stricmp(Argv[usCmp],"-ASCII")==0)
			{
				sDevIoIC.bAscii = TRUE;
			}

			if(_stricmp(Argv[usCmp],"-LOG")==0)
			{
				sDevIoIC.bLog = TRUE;
			}

			if(_stricmp(Argv[usCmp],"-D")==0)
			{
				strcpy(auchModeAnalyseur,Argv[usCmp+1]); // précise le mode ligne Tx Rx par défaut	
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-DISORDER")==0)
			{
				sDevIoIC.bDisorder = TRUE ; // précise le mode "perturbations aléatoires", pour tests...
				sDevIoIC.usModuloDisturbation =  atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

		usCmp += 1 ;	
		}

		if(sCtxCnx.bServer)
		{
			sprintf(auchAnalyseur,"%s %s %s <%s> <%u>",sDevIoIC.aucName,
												TEXTE_SERVER,TEXTE_VERSION,
												sCtxCnx.aucHost,sCtxCnx.usPortTcpIp);
		}
		else
		{
			sprintf(auchAnalyseur,"%s %s %s <%s> <%u>",sDevIoIC.aucName,
												TEXTE_CLIENT,TEXTE_VERSION,
												sCtxCnx.aucHost,sCtxCnx.usPortTcpIp);
		}

		// afficher la fenêtre analyseur de lignes
		DevIOAnalyserSet(auchModeAnalyseur,auchAnalyseur );

		// affichage ASCII ou HEXA
		if(sDevIoIC.bAscii)
		{
			DevIOAnalyserHexaAscii(DEVIO_ANALYSER_ASCII);
		}
		else
		{
			DevIOAnalyserHexaAscii(DEVIO_ANALYSER_HEXA);

		}


		if(!usError)
		{
			// Allocation des contextes de connexion pour toutes les connexions possibles
			sDevIoIC.psCtxCnx = (PDEVIO_CONTEXT_CNX)DevIOMemAlloc((ULONG)(sizeof(DEVIO_CONTEXT_CNX)*sDevIoIC.usNbMaxConnect));

			if(sDevIoIC.psCtxCnx)
			{
				// Init des contextes 
				memset(sDevIoIC.psCtxCnx,0,sizeof(DEVIO_CONTEXT_CNX)*sDevIoIC.usNbMaxConnect);
				if(G_usTypeSimul == SIMUL_RS232)
				{
					memcpy(&sDevIoIC.psCtxCnx[0],&sCtxCnx,sizeof(sCtxCnx));
				}
				for(usIndCtx=0; usIndCtx<sDevIoIC.usNbMaxConnect; usIndCtx++)
				{
					sDevIoIC.psCtxCnx[usIndCtx].bFree = TRUE;
					time( &sDevIoIC.psCtxCnx[usIndCtx].lastUsed );
					sDevIoIC.psCtxCnx[usIndCtx].bDcnxSollicited = FALSE;
					sDevIoIC.psCtxCnx[usIndCtx].usCnxEquipmentStatus = DEVIO_DISCONNECTION;
					sDevIoIC.psCtxCnx[usIndCtx].skSocket = INVALID_SOCKET;
					sDevIoIC.psCtxCnx[usIndCtx].skSocketEcoute = INVALID_SOCKET;
				}

				// OK on est déclaré auprès du serveur DEVIO
				// ON ouvre les conacTexte de connexion. L'interface peut supporter simultanément un ensemble
				// de connexions.
				// Fonction du KIT
				usError = DevIOCnxAllocContext(sDevIoIC.usNbMaxConnect);	

				do{
					// on est déclarer dans le systeme DEVIO
					// on se place à l'écoute de demandes issues du serveur
					// l'attente est blocante.
					usError = DevIOReqWait(sDevIoIC.aucName,
											pszSource,&usRid,&usLength,&usPriority,&ulId,
											DEVIO_REQUEST_WAIT);

					if(usError == DEVIO_OK)
					{
						// on alloue la taille
						pRequest = DevIOMemAlloc((ULONG)usLength);

						if(pRequest)
						{
							BOOL bFreeRequest = TRUE;

							// une requête reçue: on la lit
							usError = DevIOReqReceiveId(sDevIoIC.aucName,
																pszSource,&usRid,pRequest,
																&usLength,&usPriority,ulId);
						
							if(!usError)
							{

								// on traite la demande.
								switch(usRid)
								{
								case DEVIO_RID_INIT_INTERFACE_CHANNEL :
									//
									// initialisation de l'interface canal
									DevIoICInitialisation(pRequest);
									//
									// On émet le compte rendu en retournant la requête complètée
									// Fonction du KIT
									usError = DevIOReqSend(sDevIoIC.aucServerName,
														usRid,pRequest,usLength,usPriority);
									
									// trace sur l'analyseur
									DevIOAnalyserMsg("Initialisation done...");
									break;
								case DEVIO_RID_CONNECTION :
									//
									// demande de connexion du canal à un équipement distant
									usError = DevIoICConnection( pRequest, usPriority );

									if ( usError != DEVIO_BUSY && usError != 0xCCCC ) //Paranoia
									{
										// On émet le compte rendu en retournant la requête complète
										// Fonction du KIT
										usError = DevIOReqSend(sDevIoIC.aucServerName,
															usRid,pRequest,usLength,usPriority);
										DevIOAnalyserMsg( "DevIOReqSend DEVIO_RID_CONNECTION 4 : <%s>", DevIOStatus2Text(((PDEVIO_SRV_CNX)pRequest)->sHeader.sStatus.usChannel));
									}
									else
										usError = DEVIO_OK;
									break;

								case DEVIO_RID_DISCONNECTION :
									//
									// Demande de déconnexion du canal à un équipement distant
									//
									DevIoICDisconnection(DEVIO_RID_DISCONNECTION, pRequest);
									//
									// On émet le compte rendu en retournant la requête complète
									// Fonction du KIT
									usError = DevIOReqSend(sDevIoIC.aucServerName,
														usRid,pRequest,usLength,usPriority);
									break ;

								case DEVIO_RID_EXTENDED_CONNECTION:
									{
									USHORT usIndCtx;
									PDEVIO_SRV_EXTEND_CNX pExtendSession = (PDEVIO_SRV_EXTEND_CNX) pRequest;
									if(DevIOGetIndCtx(&usIndCtx, pExtendSession->aucEquipmentCallAddress, 0));
									{
										if(!DevIOCnxExtendSession(pExtendSession,DEVIO_UNSIGNIFIANT_S))
										{
											DEVIO_SRV_STATUS	sSrvStatus;
											memset(&sSrvStatus,0,sizeof(sSrvStatus));

											// identité de l'objet pour le serveur
											sSrvStatus.sObjectId.hObjectHandle		= sDevIoIC.hHandle ;
											sSrvStatus.sObjectId.usObjectType	= DEVIO_CHANNEL ;
											strcpy(sSrvStatus.sObjectId.aucName,sDevIoIC.aucName);
											strcpy(sSrvStatus.aucEquipmentCallAddress,pExtendSession->aucEquipmentCallAddress); 
											sSrvStatus.bHeritage = FALSE ;
											sDevIoIC.usCurrentChannelStatus = DEVIO_CONNECTION;
											sSrvStatus.sStatus.usChannel = sDevIoIC.usCurrentChannelStatus;
											DevIOAnalyserMsg("<%s>             ",DevIOStatus2Text(sDevIoIC.usCurrentChannelStatus) );
											// et faire suivre au serveur
											DevIOReqSend(sDevIoIC.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
																	DEVIO_PRIORITY_MIDLE_LOW);
										}
									}
									}
									break;

								case DEVIO_RID_UNSOLLICITED_DISCONNECTION :
									// Demande de DECONNECTION interne, émise suite à une expiration
									// des TIMER de surveillance de session ou activité
									// Ces TIMER sont automatiquement lancés lors de la déclaration de
									// la connexion effective via les fonctions du KIT (cf DevIo
									// il faut déconnecter la ligne et prévenir DEVIO
									DevIoICDisconnection(DEVIO_RID_UNSOLLICITED_DISCONNECTION,
																	pRequest);							
									// et faire suivre au serveur
									// Fonction du KIT
//									usError = DevIOReqSend(sDevIoIC.aucServerName,
//															usRid,pRequest,usLength,usPriority);
									break;

								case DEVIO_RID_STATUS:
									if(strcmp(pszSource,sDevIoIC.aucServerName)!=0)
									{
											//on fait suivre au serveur
										usError = DevIOReqSend(sDevIoIC.aucServerName,
														usRid,pRequest,usLength,usPriority);

									}
								break;

								case DEVIO_RID_SEND_WITH_NO_ACK :
									//
									// Demande d'émission d'un flux d'octets. L'émission est demandée
									// sans acquittement de fin d'émision.

									// La demande provient d'une interface d'échange : il n'y pas 
									// d'acquittement du serveur DEVIO
									// JR l'interface Eq peut encore envoyer des données pendant la deconnexion
									// on ne trouve pas le contexte du canal 
									//usError = DevIoICSend(usRid,pRequest);
									DevIoICSend(usRid,pRequest);
									break;

								case DEVIO_RID_SEND_WITH_ACK :
									//
									// Demande d'émission d'un flux d'octets. L'émission est demandée
									// avec émision d'un acquittement en fin d'émission.

									// La demande provient d'une interface d'échange : il n'y pas 
									// d'acquittement du serveur DEVIO
									usError = DevIoICSend(usRid,pRequest);

									usError = DevIOLnkAckSend(pszSource,pRequest,usLength);

									break;

								case DEVIO_RID_IOCTRL :
									//
									// Pour controller le canal avec différents modes de fonctionnement
									//
									// La demande provient d'une interface d'échange : il n'y pas 
									// d'acquittement du serveur DEVIO

									usError =  DevIoICIoControl(usRid,pRequest);						
									break;

								case DEVIO_RID_INCOMING_CALL_DESTINATION:
									// on mémorise la table des azppels entrants -> proocoles.
									sDevIoIC.psIncomingCallDestination = (PDEVIO_SRV_INCOMING_CALL_DESTINATION)pRequest;

									if ( sDevIoIC.psIncomingCallDestination && sDevIoIC.psIncomingCallDestination->usNumberOfEquipmentInterface && // Il y a des destinations
										!sDevIoIC.psCtxCnx[0].bFree && sDevIoIC.psCtxCnx[0].bServer &&  // Le port à écouter est connu
										sDevIoIC.psCtxCnx[0].hThreadListenTCPIP == 0) // Le thread n'a pas déjà été lancé
									{
										DWORD dwThreadID;

										sDevIoIC.psCtxCnx[0].hThreadListenTCPIP = 
															DevIOCreateThread (NULL,
																			0, 
																			ThreadDevIOListenAcceptTCPIP,
																			0, // paramètres du thread
																			0,&dwThreadID);
										DevIOAnalyserMsg( "DevIOCreateThread ThreadDevIOListenAcceptTCPIP %lu...", dwThreadID);
									}

									bFreeRequest = FALSE;
									break;

								case DEVIO_RID_STOP :
									//
									// arret de DevIO => arrêt des interfaces
									//
									// On émet le compte rendu en retournant la requête complète
									// Fonction du KIT
									usError = DevIOReqSend(sDevIoIC.aucServerName,
														usRid,pRequest,usLength,usPriority);
									
									usError = DEVIO_WAIT_INIT ; // pour sortir de l'attente de requêtes
									break;

								default :
									// la demande est inconnue. Anormal !!
									// on ne fait rien....
									break;
								}
							}
							
							// les requêtes étant traitées séquantiellement, elles sont acquittées puis
							// libérées.
							if ( bFreeRequest )
								DevIOMemFree(pRequest);
						}
					}
				} while ( usError == DEVIO_OK || usError == DEVIO_NO_DATA );

				DeleteCriticalSection( &g_criticalSection );

				// libération des conacTexte des CONNECTION;
				DevIOCnxFreeContext();

				DevIOMemFree((PCHAR)sDevIoIC.psCtxCnx);
			}
			// on se désenregistre de DEVIO.
			DevIOClose();
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
