/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DevioNetIP								*
 *   Nom du fichier                : DevioNetIP.h	                        *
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
 *                    Liste des Declarations globales                       *
 ****************************************************************************/

#ifndef _DEVIO_MBUS_TCP_H
	#define _DEVIO_MBUS_TCP_H

#if !defined(_DEVIO_MBUS_TCP_)
	#ifdef _DEVIO_MBUS_TCP_DLL
		#define DEVIOMBUSTCP
	#else
		#define DEVIOMBUSTCP __declspec(dllimport) /* Fonctions importées */
	#endif
#else
    #define 	DEVIOMBUSTCP __declspec(dllexport) /* Fonctions exportées */
#endif

#define TCPIP_SOCKETVERSION_H	1	// V ersion H.L attendue des  DLL socket NT.
#define TCPIP_SOCKETVERSION_L	1
#define SD_SEND         0x01

#define DEFAULT_PORT			502			// Port par défaut
#define DEFAULT_CNX_NUMBER		64			// Nombre maximum de connexion simultanées par défaut
#define DEFAULT_MAX_RETRY		3			// Nombre d'essai d'émission par défaut
#define DEFAULT_TIMEOUT			10			// Timeout par défaut (en s)
#define	MAX_RECV_LEN			128			// Taille maximum à recevoir
#define	MIN_RECV_LEN			6			// Taille minimum à recevoir
#define HEADER_LEN				7			// Taille d'un header Modbus
#define MAX_TRAME_LEN			65535		// Taille maximum d'une trame

typedef struct s_VipAddr
{
	USHORT		usModbusAddr;		// Adresse Modbus
	SOCKADDR	sClientAddr;		// Adresse IP du client
}S_VIP_ADDR, *PS_VIP_ADDR;

typedef struct s_Server
{
	USHORT		usPort;				// Port de connexion serveur
	USHORT		usMaxCnxNb;			// Nombre maxi de connexion simultanées
	PS_VIP_ADDR	psVipAddrList;		// Liste des adresses autorisées à se connecter
}S_SERVER, *PS_SERVER;

typedef struct s_Connect
{
	PUCHAR		pszServerAddr;		// Adresse du serveur
	USHORT		usPort;				// Port de connexion
	USHORT		usModbusAddr;		// Adresse Modbus
	USHORT		usMaxNoResponseNb;	// Fenetre d'anticipation (nombre maximum de non-réponses)
	USHORT		usMaxRetry;			// Nombre maximum d'éssai d'émission
	ULONG		ulTimeoutResponse;	// Durée d'attente d'une réponse
	PULONG		pulCnxHdle;			// OUT : Handle de connexion
}S_CONNECT, *PS_CONNECT;

typedef struct s_Disconnect
{
	PUCHAR		pszServerAddr;		// Adresse du serveur
	USHORT		usModbusAddr;		// Adresse Modbus
	ULONG		ulCnxHdle;			// Handle de connexion
}S_DISCONNECT, *PS_DISCONNECT;

typedef struct s_Send
{
	USHORT		usModbusAddr;		// Adresse Modbus
	ULONG		ulCnxHdle;			// Handle de connexion
	USHORT		usByteNumber;		// Nombre d'octects à émettre
	PBYTE		pbyData;			// Données à émettre
	ULONG		ulReqNum;			// Numéro de la requête
	BOOL		bRequestResponse;	// Attente d'une réponse
	USHORT		usMaxRetry;			// Nombre maximum d'éssai d'émission
	ULONG		ulTimeoutResponse;	// Durée d'attente d'une réponse
}S_SEND,*PS_SEND;

typedef struct s_Receive
{
	USHORT		usModbusAddr;		// Adresse Modbus
	ULONG		ulCnxHdle;			// Handle de connexion
	USHORT		usByteNumber;		// Nombre d'octects reçu
	PBYTE		pbyData;			// Données reçues
	USHORT		usStatus;			// Statut
	ULONG		ulReqNum;			// Numéro de la requete
}S_RECEIVE, *PS_RECEIVE;

typedef struct s_Client_Context
{
	S_CONNECT	sInfoCnx;			// Informations sur la connexion
	SOCKET		skSocket;			// Socket de communication
	ULONG		ulNextModbusIDReq;	// ID de requete pour Modbus
	ULONG		ulDevioID;			// ID de requete DevI/O
	PBYTE		*ppbyDataList;		// Liste de données à émettre ou en attente de réponse
	DWORD		dwThreadRecv;		// ID du thread de reception
	HANDLE		hThreadRecv;		// Handle du thread de réception
}S_CLIENT_CONTEXT, *PS_CLIENT_CONTEXT;

typedef struct s_Message_List
{
	ULONG		ulNumReq;			// Numéro du message
	ULONG		ulHoroSend;			// Heure d'émission
	USHORT		usNbRetry;			// Nombre de tentative en cours
	ULONG		ulDataSize;			// Taille de la trame
	PBYTE		pbyData;			// Trame
	USHORT		usMaxRetry;			// Nombre d'essai max
	ULONG		ulTimeoutResponse;	// Durée d'attente d'une réponse
}S_MSG_LIST, *PS_MSG_LIST;

typedef struct s_Sk_Addr
{
	SOCKET		skSocket;			// Socket de commnunication
	ULONG		ulCnxHdle;			// Handle de connexion
	USHORT		usModbusAddr;		// Adresse Modbus
	PS_MSG_LIST	psMsgList;			// Liste des messages envoyés dont on attend la réponse
	USHORT		usMsgNb;			// Nombre de message dans la liste
	USHORT		usMsgNbAlloue;		// Nombre d'emplacement alloué pour les messages
}S_SK_ADDR, *PS_SK_ADDR;

typedef struct s_Server_Context
{
	SOCKET		skSocket;			// Socket d'écoute des connexions
	DWORD		dwThreadListen;		// ID du thread de listen/accept
	HANDLE		hThreadListen;		// Handle du thread listen/accept
	USHORT		usNbClient;			// Nombre de client connecté
}S_SERVER_CONTEXT, *PS_SERVER_CONTEXT;

/****************************************************************************
 *                    Code des fonctions                                    *
 ****************************************************************************/

typedef VOID (*PMODBUS_RECV_CALLBACK)( S_RECEIVE ); 

DEVIOMBUSTCP VOID	DevIOMobusDeclare( PMODBUS_RECV_CALLBACK );
DEVIOMBUSTCP USHORT	DevIOModbusTCPStartServer( S_SERVER );
DEVIOMBUSTCP USHORT	DevIOModbusTCPConnect( S_CONNECT );
DEVIOMBUSTCP USHORT	DevIOModbusTCPDisconnect( S_DISCONNECT );
DEVIOMBUSTCP USHORT	DevIOModbusTCPSend( S_SEND );

DWORD WINAPI ThreadRecv( PVOID );
USHORT	AddSocketAddress( SOCKET, USHORT, ULONG );

#endif // _DEVIO_MBUS_TCP_H
