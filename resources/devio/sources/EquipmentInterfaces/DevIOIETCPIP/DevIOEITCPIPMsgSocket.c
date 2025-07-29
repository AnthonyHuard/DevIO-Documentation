/******************************************************************************/
//
// NOM DU FICHIER: DevIOTCPIPMsgSocket.C			
//								
//   COMMENTAIRES:				
//
//   Fichier interfaces TCP/IP sur TCP/IP.
//
// Fonction transfert de messages via les sockets clientes et serveur..
// Fonction tansfert de donnees sur socket/tcpip (en utilisation conjointe de l'interface
// canal RAS).
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			11/03/2003
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#define WIN32_LEAN_AND_MEAN
#define DOUBLE double

#include <windows.h>	      
#include <winsock2.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"
#include "LNK.H"

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIETCPIP.h"
#include "ctxIETCIPchannel.h"

#define TCPIP_MAX_SOCKET_ECOUTE		1
//@@#define TCPIP_MSG_LEN_MAX_SOCKET	4096
#define TCPIP_MSG_LEN_MAX_SOCKET	32000
#define TCPIP_MSG_LEN_MAX			3*TCPIP_MSG_LEN_MAX_SOCKET 

#define TCPIP_PORT_SOCKET_DEFAULT	8000	// port par défaut

#define TCPIP_SOCKETVERSION_H	1	// V ersion H.L attendue des  DLL socket NT.
#define TCPIP_SOCKETVERSION_L	1
#define NO_FLAGS_SET			0  // pas d'option particulière (recv)

#define TCPIP_TOKEN_CLIENT "-C"
#define TCPIP_TOKEN_SERVER "-S"
#define TCPIP_TOKEN_AUTO_CNX "-AUTOCNX"
#define TCPIP_TOKEN_KEEP_ALIVE	"-KEEPALIVE"
#define	TCPIP_TOKEN_INACTIVITY	"-INACTIVITY"

#define TCPIP_IDX_NO_TIMER	0xFFFF

#define MSG_SOCKET_LEN_HEADER   6				// 0x55 4 caractèresTailleTotale  0x55
#define MSG_SOCKET_LEN_CHECKSUM 2				// ckecksum sur 2 caractères

#define MSG_SOCKET_INDICE_FANION1			0
#define MSG_SOCKET_INDICE_TAILLE_TOTALE		1
#define MSG_SOCKET_INDICE_FANION2			5

#define PSOCKET *SOCKET
#define PPSOCKET *PSOCKET

enum e_tcpiperror{					// erreur interne à cette interface
	DEVIOTCPIP_MSG_COMPLETE = 1,
	DEVIOTCPIP_MSG_ERROR	 
	};

typedef struct {

	SOCKET skSocket;
	PSOCKADDR_IN psinAdresseSocket;
	int	iLongueurAdresse;

} SOCKECOUTE, *PSOCKECOUTE;

PCONTEXTCNXEQUIPTHREAD	pctxEquipThreadCnx;
INT						iNumberofEquipThreadCnx = 0;


PCONTEXTSOCKCHLEQUIP  ctxChannelEquip = NULL;

// messages émis vers un PC distant, contenant une requête du Bus par exemple dans le cas de RDS
#define MSG_TCPIP_FANION 0x55

#pragma pack(1)
typedef struct _sServMsg{
	ULONG ulLength ; // taille du message à emettre
	CHAR  acData[1]; // premier caractcère des données alouées à emettre
}_DEVIOTCPIP_MSG, *_PDEVIOTCPIP_MSG;

typedef struct {
	BYTE  byFanion1; // 0x55
	LONG  ulMsgSize;// taille des données
	BYTE  byFanion2; // 0x55		
	CHAR  acData[1]; // données 
}_DEVIOTCPIP_MSG_FRAME,*_PDEVIOTCPIP_MSG_FRAME;
#pragma pack()


USHORT usNbConnectEquipment = 0 ; // nombre d'équipement connectés
extern VOID DevIoFileTransfertSendForActivity(PSZ  aucChannelInterface,
												PSZ aucChannelAddress);

typedef struct {
	BOOL				 bIncomming;
	SOCKET				 sockSocket;	   // socket de service	
	USHORT				 usIdxTimerKeepAlive; // index du timer servant à l'émission des trames de survie
	ULONG				 ulFreqTimerKeepAlive; // Fréquence en ms du timer servant à l'émission des trames de survie
	DEVIO_SRV_EQUIPMENT	 sSrvEquipement;
	UCHAR				 aucChannelInterface[DEVIO_NAME_LAYER+1]; // nom de la couche inférieure
    UCHAR				 aucChannelAddress[DEVIO_LEN_ADDRESS+1]; // Channel adress : COM1, COM2 or ...
}EQUIPMENT_SOCKET,*PEQUIPMENT_SOCKET ;

PEQUIPMENT_SOCKET psConnectEquipment;

HANDLE hDevioSemAcces;


PDEVIO_SRV_EQUIPMENT psSrvEquipement;


DWORD WINAPI ThreadDevIOSocketListenAcceptReceive(LPVOID unused);


VOID DevIOTCPIPSetEquipementStatus(DEVIO_SRV_EQUIPMENT sSrvEquipement,USHORT usStatus,INT iFreeStatus)
{
DEVIO_SRV_READ sReadData;
time_t ulTimeT = 0;

	// mettre à jour les status.
	sSrvEquipement.sStatus.usEquipment = usStatus ;
	sSrvEquipement.sStatus.usChannel = DEVIO_OK ;
	sSrvEquipement.sStatus.usChannelInterface = DEVIO_OK;
	sSrvEquipement.sStatus.usEquipmentInterface = DEVIO_OK ;
	sSrvEquipement.sStatus.iFreeCodification = iFreeStatus ;

	// on envoie le statut de la communication à l'application.
	sReadData.sHeader.sStatus.usEquipment = usStatus;
	sReadData.sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	sReadData.sHeader.sStatus.usChannelInterface = DEVIO_OK;
	sReadData.sHeader.sStatus.iFreeCodification = iFreeStatus;
	sReadData.sHeader.usAcces  = 0 ;
	sReadData.sHeader.usClientRid = 0 ;
	memset(&sReadData.sHeader.sPassport.sId,0,sizeof(sReadData.sHeader.sPassport.sId) );

	sReadData.hEquipmentHandle = 0 ;
	strcpy(sReadData.aucEquipmentAddress,sSrvEquipement.aucAddress);
	strcpy(sReadData.aucEquipmentParameters,sSrvEquipement.aucParameters);
	sReadData.hBlocHandle = DEVIO_NO_HANDLE ;
	strcpy(sReadData.aucBlocAddress,"");
	strcpy(sReadData.aucBlocParameters,"");
	sReadData.usBlocTypeIO = DEVIO_INPUT ;
	sReadData.usNumberOfData = 0 ;
/*//  Julian Ritou 02/06/2003
	sReadData.usNumberOfData = 1;
	strcpy(sReadData.sObject[0].aucAddress,"CNX");
	sReadData.sObject[0].usState = DEVIO_OK;
	sReadData.sObject[0].usTypeIO = DEVIO_INPUT ;
	sReadData.sObject[0].usType = DEVIO_DATA_BOOL;
	sReadData.sObject[0].sValue.b = 0; */
	// forcément une entree pour l'instant....
	sReadData.sObject[0].usTypeIO = DEVIO_INPUT ;

	// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	// dans un premier temps seul les BOOL supportés.
	sReadData.sObject[0].usType = 0 ;
	sReadData.sObject[0].sValue.b = 0;
	
	sReadData.sObject[0].usState = DEVIO_OK;		
	time(&ulTimeT);
	sReadData.sObject[0].sTime.ulTimeT = (ULONG)ulTimeT;
	// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	
	strcpy(sReadData.sObject[0].aucAddress,"");

	// dump écran de la requête Ajout CF 21/01/05
	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ,&sReadData);
	
	DevIOReqSend(sDevIoContext.aucServerName,DEVIO_RID_UNSOLLICITED_READ,
					&sReadData,sizeof(sReadData),DEVIO_PRIORITY_MIDLE_HIGHT);
}

USHORT DevIOTCPIPSocketInit(VOID)
{
USHORT usErreur = DEVIO_OK ;
WORD	wVersionVoulue;
WSADATA	wsaData;
INT iErreur;
DWORD				dwThreadID;	// ID du thread .
HANDLE				hThread;		// Handle du thread 

	wVersionVoulue = MAKEWORD(TCPIP_SOCKETVERSION_H,TCPIP_SOCKETVERSION_L);

	/** négociation avec la DLL sur l'emploi du numéro de version des fonctions Windows Socket **/
	iErreur = WSAStartup(wVersionVoulue, &wsaData);

	if (iErreur)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();

		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur WSAStartup, Code: %hu",iErreur);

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
		else
		{
			// TCPIP OK : on lance le thread d'écoute des connexions distantes

			// lancer le thread de reception sur cette socket et se remettre en écoute
			hThread = DevIOCreateThread(NULL,
										0, 
										ThreadDevIOSocketListenAcceptReceive,
										NULL, // paramètres du thread
										0,&dwThreadID);

			// l'application n'a pas besoin du HANDLE...
			CloseHandle(hThread);
		}
	}

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Version Socket WNT : %hu (%hu); %s ; Statut %s Max Socket %hu Max UDP Datagram %hu",
			(USHORT) wsaData.wVersion,(USHORT) wsaData.wHighVersion,
			wsaData.szDescription,wsaData.szSystemStatus,
			wsaData.iMaxSockets,wsaData.iMaxUdpDg);

return(usErreur);
}


USHORT DevIOTCPIPEquipmentAdrPort(PSZ pszEquipmentParameters, PINT piPortSocket)
{
USHORT usErreur = DEVIO_NOT_FOUND;
PUCHAR pcToken = NULL ;

	*piPortSocket =  TCPIP_PORT_SOCKET_DEFAULT; // socket par défaut

	// l'adresse équipement contient le nom machine HOST suivi optionnellement de l'adresse IP 
	// (utile au PING pour RAS), Commun aux sockets et FTP
	// les paramètres contiennent le type CLIENT ou SERVEUR (-C p ou -S p) suivi du numéro 
	// de PORT (p)

	if(pcToken= strstr(pszEquipmentParameters,TCPIP_TOKEN_CLIENT) )
	{
		// on a trouver le token exprimant le fait que la socket sera "cliente"		
		// on se place derrière ce token pour trouver le Numéro de socket
		pcToken += strlen(TCPIP_TOKEN_CLIENT);

		*piPortSocket = atoi(pcToken);
	}

	if(pcToken= strstr(pszEquipmentParameters,TCPIP_TOKEN_SERVER) )
	{
		// on a trouver le token exprimant le fait que la socket sera "cliente"		
		// on se place derrière ce token pour trouver le Numéro de socket
		pcToken += strlen(TCPIP_TOKEN_CLIENT);

		*piPortSocket = atoi(pcToken);
	}

return(usErreur);
}

USHORT DevIOTCPIPEquipmentKeepAlive(PSZ pszEquipmentParameters, PULONG pulKeepAliveFreq)
{
	USHORT usErreur = DEVIO_NOT_FOUND;
	PUCHAR pcToken = NULL ;

	*pulKeepAliveFreq =  0; 

	// La fréquence d'envoi des messages de survie exprimée en ms est passée en paramètre par
	// le mot clé TCPIP_TOKEN_KEEP_ALIVE. Ce paramètre est optionnel.

	if(pcToken= strstr(pszEquipmentParameters,TCPIP_TOKEN_KEEP_ALIVE) )
	{
		// on a trouver le token 
		// on se place derrière ce token pour trouver la fréquence en ms
		pcToken += strlen(TCPIP_TOKEN_KEEP_ALIVE);

		*pulKeepAliveFreq = (ULONG) atoi(pcToken);

		usErreur = DEVIO_OK;
	}
	return(usErreur);
}

USHORT DevIOTCPIPEquipmentInactivity(PSZ pszEquipmentParameters, PULONG pulMaxInactivity)
{
	USHORT usErreur = DEVIO_NOT_FOUND;
	PUCHAR pcToken = NULL ;

	*pulMaxInactivity =  0; 

	// Le délai max d'inactivité (en réception) exprimé en ms est passé en paramètre par
	// le mot clé TCPIP_TOKEN_INACTIVITY. Ce paramètre est optionnel.

	if(pcToken= strstr(pszEquipmentParameters,TCPIP_TOKEN_INACTIVITY) )
	{
		// on a trouver le token 
		// on se place derrière ce token pour trouver la fréquence en ms
		pcToken += strlen(TCPIP_TOKEN_INACTIVITY);

		*pulMaxInactivity = (ULONG) atoi(pcToken);

		usErreur = DEVIO_OK;
	}
	return(usErreur);
}

BOOL DevIOTCPIPEquipmentAutoConnect(PSZ aucEquipmentParameters)
{
BOOL bAutoCnx = FALSE ;

	if(strstr(aucEquipmentParameters,TCPIP_TOKEN_AUTO_CNX) )
	{
		bAutoCnx = TRUE;
	}

return(bAutoCnx);
}


BOOL DevIOTCPIPEquipmentIsServer(PSZ aucEquipmentParameters)
{
BOOL bClient = FALSE ;

	if(strstr(aucEquipmentParameters,TCPIP_TOKEN_SERVER) )
	{
		bClient = TRUE;
	}

return(bClient);
}


BOOL DevIOTCPIPEquipmentIsClient(PSZ aucEquipmentParameters)
{
BOOL bClient = FALSE ;

	if(strstr(aucEquipmentParameters,TCPIP_TOKEN_CLIENT) )
	{
		bClient = TRUE;
	}

return(bClient);
}

USHORT DevIOTCPIPEquipmentAdrServer(PSZ pszEquipmentAddress, PSZ pszHostNameOrIPAdresse)
{
USHORT usErreur = DEVIO_NOT_FOUND;
PCHAR pcSlach = NULL;

	// l'adresse équipement contient le nom machine HOST suivi optionnellement de l'adresse IP 
	// (utile au PING pour RAS). Commun aux sockets et FTP
	// les paramètres contiennent le type CLIENT ou SERVEUR (-C p ou -S p) suivi du numéro 
	// de PORT (p)

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Get Infos HOST <%s> ",pszEquipmentAddress);

	// Le nom est du type HOSTNAME (avec ou sans /xx.xx.xx.xx derrière)
	
	if(pcSlach = strstr(pszEquipmentAddress,"/")) 
	{
		// ok format de l'adresse de type NAME/xx.xx.xx.xx (adresse IP placée dans RAS par exemple)
		// Lors d'une connexion sortante, après connexion, en RAS, le nom est
		// connu de la machine (même s'il n'est pas dans le HOST)
		// peut être que le transfert est suite à une connexion sortante (dans ce cas il faut cibler
		// l'adresse IP 
		*pcSlach = 0 ; // fin du NOM
	}

	// copier le nom machine (ou @ IP)
	strcpy(pszHostNameOrIPAdresse,pszEquipmentAddress );
	
	if(pcSlach)
	{
		// restituer le /
		*pcSlach = '/' ; // fin du NOM
	}
	

return(usErreur);
}

VOID DevIOTcpIpAllocConnect()
{
	// cette fonction alloue la table des association HANDLE / SOCKET
	
	// les Equipements sont connectés logiquement par le serveur
	if(!psConnectEquipment)
	{
		// on n'a pas encore allouer la table
		psConnectEquipment = MemAlloc(sDevIoContext.usMaxEquipement*sizeof(EQUIPMENT_SOCKET));
	}

	if(usNbConnectEquipment == sDevIoContext.usMaxEquipement )
	{
		// réallouer pour plus d'équipements
		psConnectEquipment = MemRealloc(psConnectEquipment,(usNbConnectEquipment + TCPIP_MAX_SOCKET)
										* sizeof(EQUIPMENT_SOCKET));
		
		if(psConnectEquipment)
		{
			// on est reparti pour X sockets
			sDevIoContext.usMaxEquipement += TCPIP_MAX_SOCKET;
		}
	}
}

USHORT DevIOTcpIpCnxBusy(DEVIO_SRV_EQUIPMENT sSrvEquipement,BOOL bIncomming,
						 PEQUIPMENT_SOCKET *ppCnxEquipment)
{
USHORT usErreur=DEVIO_TOO_SMALL;
USHORT usErreurSem=DEVIO_NOT_FOUND;
USHORT usCmpEquipment;

	// se placer en attente de l'autorisation d'accès
	usErreurSem = DosSemRequest(hDevioSemAcces,SEM_INDEFINITE_WAIT);

	if(!usErreurSem)
	{
		DevIOTcpIpAllocConnect();

		for(usCmpEquipment = 0 ; usCmpEquipment < sDevIoContext.usMaxEquipement ; usCmpEquipment++)
		{
			// on recherche une place vide
			if(psConnectEquipment[usCmpEquipment].sSrvEquipement.hHandle == (_DEVIO_OBJECT_HANDLE)NULL)
			{
				// Ok on a une place libre
				psConnectEquipment[usCmpEquipment].bIncomming = bIncomming;
				psConnectEquipment[usCmpEquipment].sSrvEquipement = sSrvEquipement;
				psConnectEquipment[usCmpEquipment].sockSocket = 0 ;
				psConnectEquipment[usCmpEquipment].sSrvEquipement.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				
				*ppCnxEquipment = psConnectEquipment;
				usNbConnectEquipment += 1 ; // un en plus
				usErreur = DEVIO_OK;
				break;
			}
		}
	
	// on revalide
	usErreurSem = DosSemClear(hDevioSemAcces);			
	}

return(usErreur);
}


USHORT DevIOTcpIpSetSocket(_DEVIO_OBJECT_HANDLE hHandleEquipment,SOCKET sockSocket, 
						   USHORT usIdxTimerKeepAlive, ULONG ulFreqTimerKeepAlive)
{
USHORT usErreur=DEVIO_TOO_SMALL;
USHORT usErreurSem=DEVIO_NOT_FOUND;
USHORT usCmpEquipment;

	// se placer en attente de l'autorisation d'accès
	usErreurSem = DosSemRequest(hDevioSemAcces,SEM_INDEFINITE_WAIT);

	if(!usErreurSem)
	{
		DevIOTcpIpAllocConnect();

		for(usCmpEquipment = 0 ; usCmpEquipment < sDevIoContext.usMaxEquipement ; usCmpEquipment++)
		{
			// on recherche l'équipement pour indiquer la connexion socket.
			if(psConnectEquipment[usCmpEquipment].sSrvEquipement.hHandle == hHandleEquipment)
			{
				// Ok on a l'équipement.
				psConnectEquipment[usCmpEquipment].sockSocket =  sockSocket ;
				psConnectEquipment[usCmpEquipment].usIdxTimerKeepAlive = usIdxTimerKeepAlive;
				psConnectEquipment[usCmpEquipment].ulFreqTimerKeepAlive = ulFreqTimerKeepAlive;
				psConnectEquipment[usCmpEquipment].sSrvEquipement.sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
				usErreur = DEVIO_OK;
				break;
			}
		}
	
	// on revalide
	usErreurSem = DosSemClear(hDevioSemAcces);			
	}

return(usErreur);
}

USHORT DevIOTcpIpResetSocket(_DEVIO_OBJECT_HANDLE hHandleEquipment)
{
USHORT usErreur=DEVIO_NOT_FOUND;
USHORT usErreurSem=DEVIO_NOT_FOUND;
USHORT usCmpEquipment;

	// se placer en attente de l'autorisation d'accès
	usErreurSem = DosSemRequest(hDevioSemAcces,SEM_INDEFINITE_WAIT);

	if(!usErreurSem)
	{
		DevIOTcpIpAllocConnect();

		for(usCmpEquipment = 0 ; usCmpEquipment < sDevIoContext.usMaxEquipement ; usCmpEquipment++)
		{
			// on recherche l'équipement.
			if(psConnectEquipment[usCmpEquipment].sSrvEquipement.hHandle == hHandleEquipment)
			{
				// on a trouvé
				psConnectEquipment[usCmpEquipment].sockSocket = 0 ;
				psConnectEquipment[usCmpEquipment].ulFreqTimerKeepAlive = 0;
				psConnectEquipment[usCmpEquipment].sSrvEquipement.sStatus.usEquipment  = DEVIO_EQUIPMENT_DISCONNECTION;
				usErreur = DEVIO_OK;
				break;
			}
		}

	// on revalide
	usErreurSem = DosSemClear(hDevioSemAcces);			
	}

return(usErreur);
}


USHORT DevIOTcpIpDiscnx(_DEVIO_OBJECT_HANDLE hHandleEquipment)
{
USHORT usErreur=DEVIO_NOT_FOUND;
USHORT usErreurSem=DEVIO_NOT_FOUND;
USHORT usCmpEquipment;

	// se placer en attente de l'autorisation d'accès
	usErreurSem = DosSemRequest(hDevioSemAcces,SEM_INDEFINITE_WAIT);

	if(!usErreurSem)
	{
		DevIOTcpIpAllocConnect();

		for(usCmpEquipment = 0 ; usCmpEquipment < sDevIoContext.usMaxEquipement ; usCmpEquipment++)
		{
			// on recherche l'équipement.
			if(psConnectEquipment[usCmpEquipment].sSrvEquipement.hHandle== hHandleEquipment)
			{
				// on a trouvé
				psConnectEquipment[usCmpEquipment].sockSocket = 0 ;				
				psConnectEquipment[usCmpEquipment].sSrvEquipement.hHandle= (_DEVIO_OBJECT_HANDLE)NULL ;
				psConnectEquipment[usCmpEquipment].sSrvEquipement.sStatus.usEquipment  = DEVIO_EQUIPMENT_DISCONNECTION;

				usNbConnectEquipment -= 1 ; // un en moins
				usErreur = DEVIO_OK;
				break;
			}
		}

	// on revalide
	usErreurSem = DosSemClear(hDevioSemAcces);			
	}

return(usErreur);
}

USHORT DevIOTcpIpGetSocket(_DEVIO_OBJECT_HANDLE hHandleEquipment, SOCKET *psockSocket, 
						   PUSHORT pusIdxTimerKeepAlive, PULONG pulFreqTimerKeepAlive, 
						   PUSHORT pusStatusEq,PEQUIPMENT_SOCKET *ppCnxEquipment)
{
USHORT usErreur=DEVIO_NOT_FOUND;
USHORT usErreurSem=DEVIO_NOT_FOUND;
USHORT usCmpEquipment;

	// se placer en attente de l'autorisation d'accès
	usErreurSem = DosSemRequest(hDevioSemAcces,SEM_INDEFINITE_WAIT);

	if(!usErreurSem)
	{
		DevIOTcpIpAllocConnect();

		for(usCmpEquipment = 0 ; usCmpEquipment < sDevIoContext.usMaxEquipement ; usCmpEquipment++)
		{
			// on recherche une place libre pour mémoriser les  infos sur la connecion.
			if(psConnectEquipment[usCmpEquipment].sSrvEquipement.hHandle == hHandleEquipment)
			{
				// une place libre..
				*psockSocket = psConnectEquipment[usCmpEquipment].sockSocket ;
				*pusIdxTimerKeepAlive = psConnectEquipment[usCmpEquipment].usIdxTimerKeepAlive;
				*pulFreqTimerKeepAlive = psConnectEquipment[usCmpEquipment].ulFreqTimerKeepAlive;
				*pusStatusEq = psConnectEquipment[usCmpEquipment].sSrvEquipement.sStatus.usEquipment;

				if(ppCnxEquipment != NULL)
					*ppCnxEquipment = &psConnectEquipment[usCmpEquipment];

				usErreur = DEVIO_OK;
				break;
			}
		}
	// on revalide
	usErreurSem = DosSemClear(hDevioSemAcces);			
	}

return(usErreur);
}

// fonction d'émission de données de type message via les sockets TCP/IP
USHORT DevIOTCPIPSendMsgSocket(USHORT usRid,PDEVIO_SRV_IOCTRL psReqIoCtrl,
						   USHORT usLength,USHORT usPriority)
{
	USHORT					usErreur;
	INT						iNbCarSend, iNbCarToSend;
	SOCKET					sockSocket;
	_PDEVIOTCPIP_MSG_FRAME	psTrame;
	_PDEVIOTCPIP_MSG		psMsg;
	USHORT					usIdxTimerKeepAlive;
	ULONG					ulFreqTimerKeepAlive;
	USHORT					usEqStatus;

	 
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Debut Emission de donnees %s %s ",psReqIoCtrl->aucEquipmentAddress,
												psReqIoCtrl->aucEquipmentParameters);

	psMsg = (_PDEVIOTCPIP_MSG)psReqIoCtrl->sIoCtrl.pvInput;

	
	// récupérer les informations utiles à la  la socket pour l'échange.
	// en fonction du handle de l'équipement..obtenir sa socket, s'il est connecté
	// via les threads ci-dessous...
	usErreur = DevIOTcpIpGetSocket(psReqIoCtrl->hHandle,&sockSocket,&usIdxTimerKeepAlive,
		                            &ulFreqTimerKeepAlive, &usEqStatus,NULL);
	
	if(!usErreur)
	{
		// Nombre totale d'octets de la trame à evoyer (en octes) : 
		//		- Taille de l'entête (_DEVIOTCPIP_MSG_FRAME) qui comprend déjà un octet de donnée
		//      - Longueur (en octets) des données - 1 (car le premier octet est dans l'entête)
		//		- Taille du CHECKSUM (2)
		iNbCarToSend = sizeof(_DEVIOTCPIP_MSG_FRAME)+psMsg->ulLength-1+MSG_SOCKET_LEN_CHECKSUM;

		// on alloue la trame à emmetre : header + data + checksum
		psTrame = MemAlloc(iNbCarToSend);

		if(psTrame)
		{
			// initialisation de la trame
			psTrame->byFanion1 = MSG_TCPIP_FANION;
			psTrame->ulMsgSize = psMsg->ulLength ;
			psTrame->byFanion2 = MSG_TCPIP_FANION;
			// les données...
			memcpy(psTrame->acData,psMsg->acData,psMsg->ulLength);
			// ckecksum
			psTrame->acData[psMsg->ulLength]   = MSG_TCPIP_FANION ;
			psTrame->acData[psMsg->ulLength+1] = MSG_TCPIP_FANION ;


			// Arrêt du timer pour les envois de la trame de survie
			if( usIdxTimerKeepAlive != TCPIP_IDX_NO_TIMER)
			{
				StopTimer(usIdxTimerKeepAlive);
			}

			// émission des données
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n NB de caracteres a envoyer : <%d> (socket %lu)",
														iNbCarToSend, sockSocket);
			iNbCarSend = send(sockSocket,(PCHAR)psTrame,iNbCarToSend,MSG_DONTROUTE);
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n !!!!!!!!!!!!!NB de caracteres envoyes : <%d>",iNbCarSend);

			//Pour ne pas tomber en inactivite si on fait du RAS
			DevIoFileTransfertSendForActivity(psReqIoCtrl->sHeader.aucChannelInterface,
												psReqIoCtrl->sHeader.aucChannelAddress);
			// Redémarrage du timer périodique pour les envois de la trame de survie
			if( usIdxTimerKeepAlive != TCPIP_IDX_NO_TIMER)
			{
				StartTimer(usIdxTimerKeepAlive,TRUE,ulFreqTimerKeepAlive);
			}

			switch(iNbCarSend)
			{
			case   SOCKET_ERROR :
				// on déconnecte la socket :
				DevIOTcpIpDiscnx(psReqIoCtrl->hHandle);
				shutdown(sockSocket, SD_BOTH);
				closesocket (sockSocket);
				usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
				break;
			default :
				if(iNbCarSend == iNbCarToSend)
				{
					usErreur = DEVIO_OK ;
				}
				else
				{
					usErreur = DEVIO_NO_DATA ;
				}
				break;
			}
			MemFree(psTrame);
		}
	}
	else
	{
		usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
	}

	// acquitement du transfert réussi ou en erreur de transmission.
	// est l'acquitteent à lieu en fin  transfert
	psReqIoCtrl->usState = usErreur ;
	// statut de l'équipement.
	psReqIoCtrl->sHeader.sStatus.usEquipment = usErreur ;


	return(usErreur);
}

USHORT DevIONotifyIOCTLReceiveMsg(BYTE abyMsg[],ULONG usLength)
	{
	USHORT usErreur ;
	typedef struct _sReqFileIOCTRL {							// recréer un message de réponse pour le serveur
		DEVIO_SRV_IOCTRL sReqIOCtrl ;// acquittement par IOCTRL
		_DEVIOTCPIP_MSG sMsg;
	}REQ_MSG_IOCTRL ;

	REQ_MSG_IOCTRL *psReqMsg ;

	psReqMsg = (REQ_MSG_IOCTRL *)DevIOMemAlloc(sizeof(REQ_MSG_IOCTRL)+(INT)usLength);

	if(psReqMsg)
	{
		// on avertit Le serveur DEVIO des données reçues
		memset(psReqMsg, 0, sizeof(REQ_MSG_IOCTRL));

		// caractérise l'IOCTL
		psReqMsg->sReqIOCtrl.sIoCtrl.usClass = DEVIO_RID ;
		psReqMsg->sReqIOCtrl.sIoCtrl.usFunction = DEVIO_RID_UNSOLLICITED_READ ;

		// données reçues
		psReqMsg->sMsg.ulLength = usLength;
		memcpy(psReqMsg->sMsg.acData,abyMsg,usLength);

		// IOCTL avec des données en entrées (comme pour un IOCTL sollicité)
		psReqMsg->sReqIOCtrl.sIoCtrl.pvInput = (PCHAR)(psReqMsg) + sizeof(DEVIO_SRV_IOCTRL);
		// taille des données associées
		psReqMsg->sReqIOCtrl.sIoCtrl.usInputLength = sizeof(_DEVIOTCPIP_MSG)+usLength-1;
		psReqMsg->sReqIOCtrl.sIoCtrl.usOutputLength  = 0 ;

		// requête asynchrone
		psReqMsg->sReqIOCtrl.sHeader.usAcces = DEVIO_ASYNCHRONE ;
		// statuts d'indication 
		psReqMsg->sReqIOCtrl.sHeader.sStatus.usEquipment = DEVIO_OK ;
		psReqMsg->sReqIOCtrl.usState = DEVIO_OK ;

		// dump écran de la requête Ajout CF 21/01/05
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_IOCTRL,psReqMsg);

		usErreur = DevIOReqSend(sDevIoContext.aucServerName,
										DEVIO_RID_IOCTRL,
										psReqMsg,
										(USHORT)(sizeof(REQ_MSG_IOCTRL)+(INT)usLength),
										DEVIO_PRIORITY_MIDLE_HIGHT);
		DevIOMemFree((PCHAR)(psReqMsg));
	}
	else
	{
		// indiquer au moins en debug la perte des données.
		// et passer l'interface et l'équipement en erreur => arret de l'interface....
	}

	return(usErreur);
}

USHORT DevIOTCPIPReceiveMsgComplete(INT iNbCar,
									BYTE abyFrame[],		// données reçues (trame)
									PINT piLenghtCurrentMsg,// lg courante	
									PINT piLenghtMsgHeader,	// lg attendue
									BYTE abyCurrentMsg[],	// message en cours de reconstitution
									BYTE abyFullMsg[])		// message reconstitué
{
	USHORT usErreur = DEVIO_TOO_SMALL;

	// attention, la réception est un flux d'octets, sans notion de "message".
	// Dans notre cas, des "header" sont définies pour chaque "messages" transmis.
	// un message démarre par 0x55 suivi de sa taille sur 2 caractères, suivi de 0x55		
	// un message se termine par un CHECKSUM, sur un caractère, derrière
	// les données.
	// 0x55 4BytePourTaille 0x55  ........ data ........ CKECKSUM sur deux caractères

	// concaténer les données reçues (s'il y en a des nouveaux)
	if(iNbCar)
		memcpy(&abyCurrentMsg[*piLenghtCurrentMsg],abyFrame,iNbCar);

	// nombre de caractères total reçus (s'il y en a des nouveaux)
	if(iNbCar)
		*piLenghtCurrentMsg += iNbCar ;

	if(*piLenghtCurrentMsg >= MSG_SOCKET_LEN_HEADER)
	{
		// Si on retrouve les fanions en tête du message courant
		if(abyCurrentMsg[MSG_SOCKET_INDICE_FANION1] == MSG_TCPIP_FANION && 
		   abyCurrentMsg[MSG_SOCKET_INDICE_FANION2] == MSG_TCPIP_FANION)
		{
			// on a reçu le header donc la taille du message total
			*piLenghtMsgHeader = *((PINT)(&abyCurrentMsg[MSG_SOCKET_INDICE_TAILLE_TOTALE])) ;

			// Si la longueur du message en cours vaut au moins la longueur mini
			if(*piLenghtCurrentMsg >= (MSG_SOCKET_LEN_HEADER+ (*piLenghtMsgHeader)+MSG_SOCKET_LEN_CHECKSUM) )
			{
				// Si le message courant se termine bien par les deux fanions constitutifs du checksum
				if( abyCurrentMsg[MSG_SOCKET_LEN_HEADER+(*piLenghtMsgHeader)]   == MSG_TCPIP_FANION &&
					abyCurrentMsg[MSG_SOCKET_LEN_HEADER+(*piLenghtMsgHeader)+1] == MSG_TCPIP_FANION )
				{
					// on a reçu le message entier : header + données + checksum.
					memcpy(abyFullMsg,&abyCurrentMsg[MSG_SOCKET_LEN_HEADER],*piLenghtMsgHeader);

					// on décale le message en cours (il y a peut être des octets qui suivent!).
					*piLenghtCurrentMsg = *piLenghtCurrentMsg - 
										  ( MSG_SOCKET_LEN_HEADER+
										   (*piLenghtMsgHeader)  +
										   MSG_SOCKET_LEN_CHECKSUM);
					memcpy(abyCurrentMsg,
						   &abyCurrentMsg[MSG_SOCKET_LEN_HEADER+ (*piLenghtMsgHeader)+MSG_SOCKET_LEN_CHECKSUM],
						   *piLenghtCurrentMsg);


					usErreur = DEVIO_OK;
				}
				else
				{
					usErreur = DEVIOTCPIP_MSG_ERROR;
				}
			}
		}
		else
		{
			usErreur = DEVIOTCPIP_MSG_ERROR;
		}
	}

	return(usErreur);
}
	

VOID HdlTimerSendKeepAlive(USHORT usIdxTimer, PVOID pvCtxtTimer) 
{
	SOCKET					*pskSocket;
	INT						iNbCarToSend,iNbCarSend;
	_PDEVIOTCPIP_MSG_FRAME	psTrame;

	
	pskSocket = (SOCKET*)pvCtxtTimer;

	// Longueur d'une trame sans DATA
	iNbCarToSend = sizeof(_DEVIOTCPIP_MSG_FRAME)-1+MSG_SOCKET_LEN_CHECKSUM;

	// on alloue la trame à emmetre : header + data + checksum
	psTrame = MemAlloc(iNbCarToSend);

	if(psTrame)
	{
		psTrame->byFanion1 = MSG_TCPIP_FANION;
		psTrame->ulMsgSize = 0 ;
		psTrame->byFanion2 = MSG_TCPIP_FANION;
		// ckecksum
		psTrame->acData[0]   = MSG_TCPIP_FANION ;
		psTrame->acData[1] = MSG_TCPIP_FANION ;
		// émission des données
		iNbCarSend = send(*pskSocket,(PCHAR)psTrame,iNbCarToSend,MSG_DONTROUTE);

		switch(iNbCarSend)
		{
			case   SOCKET_ERROR :
				DevIOScreenMsg(DEVIO_SCR_RED,"\n ERREUR EMISSION TRAME DE SURVEILLANCE");
				// on déconnecte la socket :
				// usErreur = DevIOTcpIpResetSocket(psReqIoCtrl->hHandle);
				shutdown(*pskSocket, SD_BOTH);
				closesocket (*pskSocket);
				break;
			default :
				break;
		}
		MemFree(psTrame);
	}
}

VOID HdlTimerInactivity(USHORT usIdxTimer, PVOID pvCtxtTimer) 
{
	SOCKET					*pskSocket;
	
	pskSocket = (SOCKET*)pvCtxtTimer;

	// on déconnecte la socket pour déblquer la fonction recv
	// @@ trace B.GRECO
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Fonction timer debloquee recv");
	//shutdown(*pskSocket,2);
	shutdown(*pskSocket, SD_BOTH);
	closesocket (*pskSocket);
}


DWORD WINAPI ThreadForActivity(PEQUIPMENT_SOCKET pCnxEquipment)
{
	while(1)
	{
		Sleep(30000); // Toutes les 30s
		//Pour ne pas tomber en inactivite si on fait du RAS
//		DevIoFileTransfertSendForActivity(pCnxEquipment->aucChannelInterface,
//										  pCnxEquipment->aucChannelAddress);
	}

	return 0;
}

DWORD WINAPI ThreadDevIOSocketReceive(PEQUIPMENT_SOCKET pCnxEquipment)
{
	USHORT		usErreur= DEVIO_OK;
	INT			iErreur ;
	BYTE		abyFrame[TCPIP_MSG_LEN_MAX_SOCKET+1];	// partie d'un message
	BYTE		abyCurrentMsg[TCPIP_MSG_LEN_MAX+1];		// message en cours de reconstitution.
	BYTE		abyFullMsg[TCPIP_MSG_LEN_MAX+1];		// message entier reconstitué.
	INT			iLenghtMsgHeader=0;						// taille du message attendue
	INT			iLenghtCurrentMsg=0;					// taille du message, au fil de l'eau..
	INT			iNbCar =0;
	INT			iCpt=0;
	DWORD		dwThreadID;	// ID du thread .
	HANDLE		hThread = NULL;		// Handle du thread 
	
	memset(abyCurrentMsg,0,sizeof(abyCurrentMsg));
	memset(abyFullMsg,0,sizeof(abyFullMsg));
	memset(abyFrame,0,sizeof(abyFrame));

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n En attente de reception de donnees du distant %s ...",
								pCnxEquipment->sSrvEquipement.aucAddress);

	if(pCnxEquipment->bIncomming == FALSE)
	{
		// lancer le thread d'entretien d'activité (pour RAS)
		hThread = DevIOCreateThread(NULL,
								0, 
								ThreadForActivity,
								pCnxEquipment, // paramètres du thread
								0,&dwThreadID);
	}

	do{
		
		// Fonction bloquante de reception
		iNbCar = recv(pCnxEquipment->sockSocket,abyFrame,TCPIP_MSG_LEN_MAX_SOCKET, NO_FLAGS_SET);

		// si pas d erreur de reception socket et des caractères reçus
		if((iNbCar !=0) && (iNbCar != SOCKET_ERROR))
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n %s Reception de %ld octets, socket %lu !!", pCnxEquipment->sSrvEquipement.aucAddress,iNbCar,pCnxEquipment->sockSocket);
				// attention, la réception est un flux d'octets, sans notion de "message".
				// Dans notre cas, des "header" sont définies pour chaque "messages" transmis.
				// un message démarre par 0x55 suivi de sa taille sur 2 caractères, suivi de 0x55		
				// un message se termine par un CHECKSUM, sur un caractère, derrière
				// les données.
				// 0x55 4BytePourTaille 0x55  ........ data ........ CKECKSUM sur deux caractères

			do
			{
				usErreur = DevIOTCPIPReceiveMsgComplete(iNbCar, // Nombre de caratères reçus
												abyFrame,		// données reçues (trame)
												&iLenghtCurrentMsg,		// lg courante	
												&iLenghtMsgHeader,		// lg attendue
												abyCurrentMsg,			// message en cours de reconstitution
												abyFullMsg				// message reconstitué
												) ;

				if(!usErreur)
				{
					// Un message recu sans erreur et complet
					if(iLenghtMsgHeader)
					{
						// Le message n'est pas vide
						DevIONotifyIOCTLReceiveMsg(abyFullMsg,iLenghtMsgHeader );
						iLenghtMsgHeader = 0 ;
					}
					usErreur = DEVIO_OK;
				}
				else
				{
					if(usErreur == DEVIOTCPIP_MSG_ERROR )
					{
						// message en erreur
						// grave car perdu..
						iLenghtMsgHeader = 0 ;
						iLenghtCurrentMsg = 0 ;
						memset(abyCurrentMsg,0,sizeof(abyCurrentMsg));
						memset(abyFullMsg,0,sizeof(abyFullMsg));
						memset(abyFrame,0,sizeof(abyFrame));
					}
				}

				// Les caractères reçus ont été placés dans les buffers (pas de nouveaux)
				iNbCar = 0;
			}while((iLenghtCurrentMsg)&&(usErreur != DEVIO_TOO_SMALL));
			//JR 180603	TQ on a des octets et assez pour avoir un message entier ! 
		}
		else
		{
			// Si erreur
			if(iNbCar == SOCKET_ERROR)
			{
				iErreur = WSAGetLastError();
				
				DevIOScreenMsg(DEVIO_SCR_RED,"\n %s Erreur reception: %hu",
								pCnxEquipment->sSrvEquipement.aucAddress,iErreur);

				shutdown(pCnxEquipment->sockSocket, SD_BOTH);
				closesocket (pCnxEquipment->sockSocket);

				usErreur = DEVIO_NO_OK;
				iLenghtMsgHeader = 0 ;
				iLenghtCurrentMsg = 0 ;
			}
			else // Nb caractère lu = 0
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n reception .. 0 caractères..");
				shutdown(pCnxEquipment->sockSocket, SD_BOTH);
				closesocket (pCnxEquipment->sockSocket);

				usErreur = DEVIO_NO_OK;

				iLenghtMsgHeader = 0 ;
				iLenghtCurrentMsg = 0 ;
			}
		}

	}while((!usErreur)||(usErreur == DEVIO_TOO_SMALL));

	if(pCnxEquipment->bIncomming)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Fermeture de la reception de données issues du distant %s (non sollicite)...",
											pCnxEquipment->sSrvEquipement.aucAddress);

		// c'était une connexion entrante "server"
		// on librèe
		free(pCnxEquipment);

	}
	else
	{
		TerminateThread(hThread,0xffff);
		CloseHandle(hThread);

		DevIOScreenMsg(DEVIO_SCR_BLACK,
				"\n Fermeture de la reception de données issues du distant (%s)...",
				pCnxEquipment->sSrvEquipement.aucAddress);

		DevIOTCPIPSetEquipementStatus(pCnxEquipment->sSrvEquipement,
										DEVIO_EQUIPMENT_DISCONNECTION,iErreur);

		// c'était une connection "cliente"
		DevIOTcpIpDiscnx(pCnxEquipment->sSrvEquipement.hHandle);
	}

	return 0;
}


USHORT DevIOSocketReceive(DEVIO_SRV_EQUIPMENT sSrvEquipement, SOCKET skSocketService, 
						  USHORT usIdxTimerInactivity, ULONG ulDelaiTimerInactivity)
{
	USHORT		usErreur= DEVIO_OK;
	INT			iErreur ;
	BYTE		abyFrame[TCPIP_MSG_LEN_MAX_SOCKET+1];	// partie d'un message
	BYTE		abyCurrentMsg[TCPIP_MSG_LEN_MAX+1];		// message en cours de reconstitution.
	BYTE		abyFullMsg[TCPIP_MSG_LEN_MAX+1];		// message entier reconstitué.
	INT			iLenghtMsgHeader=0;						// taille du message attendue
	INT			iLenghtCurrentMsg=0;					// taille du message, au fil de l'eau..
	INT			iNbCar =0;
	INT			iCpt=0;

	memset(abyCurrentMsg,0,sizeof(abyCurrentMsg));
	memset(abyFullMsg,0,sizeof(abyFullMsg));
	memset(abyFrame,0,sizeof(abyFrame));

	do{
		if( usIdxTimerInactivity != TCPIP_IDX_NO_TIMER)
		{
			StartTimer(usIdxTimerInactivity,FALSE,ulDelaiTimerInactivity);
		}
		
		// Fonction bloquante de reception
		iNbCar = recv(skSocketService,abyFrame,TCPIP_MSG_LEN_MAX_SOCKET, NO_FLAGS_SET);

		if( usIdxTimerInactivity != TCPIP_IDX_NO_TIMER)
		{
			StopTimer(usIdxTimerInactivity);
		}

		// si pas d erreur de reception socket et des caractères reçus
		if((iNbCar !=0) && (iNbCar != SOCKET_ERROR))
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Reception de %ld octets !!", iNbCar);
				// attention, la réception est un flux d'octets, sans notion de "message".
				// Dans notre cas, des "header" sont définies pour chaque "messages" transmis.
				// un message démarre par 0x55 suivi de sa taille sur 2 caractères, suivi de 0x55		
				// un message se termine par un CHECKSUM, sur un caractère, derrière
				// les données.
				// 0x55 4BytePourTaille 0x55  ........ data ........ CKECKSUM sur deux caractères

			do
			{
				usErreur = DevIOTCPIPReceiveMsgComplete(iNbCar, // Nombre de caratères reçus
												abyFrame,		// données reçues (trame)
												&iLenghtCurrentMsg,		// lg courante	
												&iLenghtMsgHeader,		// lg attendue
												abyCurrentMsg,			// message en cours de reconstitution
												abyFullMsg				// message reconstitué
												) ;

				if(!usErreur)
				{
					// Un message recu sans erreur et complet
					if(iLenghtMsgHeader)
					{
						// Le message n'est pas vide
						DevIONotifyIOCTLReceiveMsg(abyFullMsg,iLenghtMsgHeader );
						iLenghtMsgHeader = 0 ;
					}
					usErreur = DEVIO_OK;
				}
				else
				{
					if(usErreur == DEVIOTCPIP_MSG_ERROR )
					{
						// message en erreur
						// grave car perdu..
						iLenghtMsgHeader = 0 ;
						iLenghtCurrentMsg = 0 ;
						memset(abyCurrentMsg,0,sizeof(abyCurrentMsg));
						memset(abyFullMsg,0,sizeof(abyFullMsg));
						memset(abyFrame,0,sizeof(abyFrame));
					}
				}

				// Les caractères reçus ont été placés dans les buffers (pas de nouveaux)
				iNbCar = 0;
			}while((iLenghtCurrentMsg)&&(usErreur != DEVIO_TOO_SMALL));
			//JR 180603	TQ on a des octets et assez pour avoir un message entier ! 
		}
		else
		{
			// Si erreur
			if(iNbCar == SOCKET_ERROR)
			{
				iErreur = WSAGetLastError();
				
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur reception: %hu",iErreur);
			}
			else // Nb caractère lu = 0
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Fin reception");
			}

			DevIOTCPIPSetEquipementStatus(sSrvEquipement,DEVIO_EQUIPMENT_DISCONNECTION,iErreur);

			// on déconnecte la socket :
			DevIOTcpIpDiscnx(sSrvEquipement.hHandle);
			shutdown(skSocketService, SD_BOTH);
			closesocket (skSocketService);

			usErreur = DEVIO_NO_OK;
			iLenghtMsgHeader = 0 ;
			iLenghtCurrentMsg = 0 ;
		}

	}while((!usErreur)||(usErreur == DEVIO_TOO_SMALL));
	//JR 180603 TQ pas d'erreur ou un message tronqué !

	return(usErreur);
}

USHORT DevIOSocketConnectReceive(PEQUIPMENT_SOCKET pCnxEquipment)
{
	USHORT		usErreur= DEVIO_OK;
	BOOL		bFound = FALSE;
	INT			iErreur;
	SOCKET	    skSocketService;
	SOCKECOUTE  skSockEcoute;	// Contexte de la socket utile au thread d'écoute;
	SOCKADDR_IN sinAdresseSocket;		// Adresse de la socket destinataire 
	PHOSTENT	pheAdresseServeur;		// structure de paramètres lus dans le fichiers host
	INT			iRcvBufferSize;
	UCHAR		aucServerName[MAX_PATH]; // nom machine du distant
	INT			iNumeroPort;
	PCHAR pcSlach = NULL;
	DWORD		dwThreadID;	// ID du thread .
	HANDLE		hThread;		// Handle du thread 
	USHORT		usIdxTimerKeepAlive=0;
	ULONG		ulFreqTimerKeepAlive=0;
	INT			iAddr;
	BOOL		bOption;

	// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
	// protocole particulier: 0 
	skSocketService = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); 


	if (skSocketService == INVALID_SOCKET)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
		
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur creation de la socket, Code : %hu",iErreur,iErreur);

		DevIOTCPIPSetEquipementStatus(pCnxEquipment->sSrvEquipement,DEVIO_ERROR_OPEN,iErreur);
		usErreur = DEVIO_ERROR_OPEN;
	}
	else
	{
		// positionnement des options d'utilisation de la socket.
		iRcvBufferSize = TCPIP_MSG_LEN_MAX_SOCKET;	

		iErreur = setsockopt (skSocketService,
							  SOL_SOCKET,
							  SO_RCVBUF, (char *) &iRcvBufferSize,
							  sizeof (iRcvBufferSize));

		// Option pour pouvoir réutiliser la même adresse
		// et gérer le KeepAlive
		bOption = TRUE;
		iErreur = setsockopt (skSocketService,
							  SOL_SOCKET,
							  SO_REUSEADDR, 
							  (char *) &bOption,
							  sizeof (bOption));
		iErreur = setsockopt (skSocketService,
							  SOL_SOCKET,
							  SO_KEEPALIVE, 
							  (char *) &bOption,
							  sizeof (bOption));
		
		if (iErreur == SOCKET_ERROR)
		{
			iErreur = WSAGetLastError();
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur options de la socket, Code : %hu",iErreur);
			
			DevIOTCPIPSetEquipementStatus(pCnxEquipment->sSrvEquipement,DEVIO_BAD_PARAMETERS,iErreur);
			usErreur = DEVIO_BAD_PARAMETERS;
			shutdown(skSocketService, SD_BOTH);
			closesocket (skSocketService);
			skSocketService = INVALID_SOCKET;
		}
		else
		{
			// Recherche de l'adresse IP du serveur 
			// l'entrée PHOSTENT du fichier c:\WINNT\system32\drivers\etc\HOST ou DHCP
			bFound = DevIOTCPIPEquipmentAdrServer(pCnxEquipment->sSrvEquipement.aucAddress,aucServerName);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Found %u Server : <%s>",bFound,aucServerName);
		
			if(!bFound)
			{
				// les paramètres equipement ne contiennent pas le nom machine du distant
				DevIOTCPIPSetEquipementStatus(pCnxEquipment->sSrvEquipement,DEVIO_BAD_CONFIG,usErreur);
				usErreur = DEVIO_BAD_CONFIG;
				shutdown(skSocketService, SD_BOTH);
				closesocket (skSocketService);
				skSocketService = INVALID_SOCKET;
			}
			else
			{
				pheAdresseServeur = gethostbyname(aucServerName);

				if (pheAdresseServeur == NULL)
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur lecture du fichier Host: <%s>",aucServerName);
					
					iErreur = DEVIO_ERROR_OPEN;
					DevIOTCPIPSetEquipementStatus(pCnxEquipment->sSrvEquipement,DEVIO_ERROR_OPEN,usErreur);
					usErreur = DEVIO_ERROR_OPEN;
					// on referme la socket
					shutdown(skSocketService, SD_BOTH);
					closesocket (skSocketService);
					skSocketService = INVALID_SOCKET;
				}
				else 
				{
					bFound = DevIOTCPIPEquipmentAdrPort(pCnxEquipment->sSrvEquipement.aucParameters,&iNumeroPort);

					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n SocketConnectReceive, Found %u port number : %d",bFound,iNumeroPort);

					if(!bFound)
					{
						// les paramètres equipement ne contiennent pas le numero de socket
						DevIOTCPIPSetEquipementStatus(pCnxEquipment->sSrvEquipement,DEVIO_BAD_CONFIG,usErreur);
						usErreur = DEVIO_BAD_CONFIG;
						shutdown(skSocketService, SD_BOTH);
						closesocket (skSocketService);
						skSocketService = INVALID_SOCKET;
					}
					else
					{

						// Préparation de l'adresse de la socket destinataire 
						// renseignement de la structure sockaddr_in
						memcpy((char FAR *)&sinAdresseSocket.sin_addr,
								pheAdresseServeur->h_addr,
								pheAdresseServeur->h_length);
						sinAdresseSocket.sin_family = AF_INET;

						sinAdresseSocket.sin_port = htons((u_short)iNumeroPort);
						strncpy(sinAdresseSocket.sin_zero, "00000000", 8);

						DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Tentative de connexion ");


						// on se connecte
						iErreur = connect(skSocketService, (PSOCKADDR)&sinAdresseSocket,
															sizeof(sinAdresseSocket)); 

						if (iErreur == SOCKET_ERROR)
						{
							// on verifie si l'adresse comporte deux adresses
							if (pcSlach = strstr(pCnxEquipment->sSrvEquipement.aucAddress,"/"))
							{
								DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Essai sur la deuxieme adresse : <%s>",pcSlach+1);

								// rechercher la seconde adresse 
//								pheAdresseServeur = gethostbyname(pcSlach+1);
								iAddr = inet_addr(pcSlach+1);
								// 4 = longeur ipv6 = 111.222.333.444
								pheAdresseServeur = gethostbyaddr((CHAR *)&iAddr,4,AF_INET);

								if (pheAdresseServeur != NULL)
								{
									memcpy((char FAR *)&sinAdresseSocket.sin_addr,
											pheAdresseServeur->h_addr,
											pheAdresseServeur->h_length);
									sinAdresseSocket.sin_family = AF_INET;

									sinAdresseSocket.sin_port = htons((u_short)iNumeroPort);
									strncpy(sinAdresseSocket.sin_zero, "00000000", 8);

									DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Connexion sur la deuxieme adresse : <%s>",pcSlach+1);

									// on se connecte
									iErreur = connect(skSocketService, (PSOCKADDR)&sinAdresseSocket,
																		sizeof(sinAdresseSocket)); 

									// pour avoir les traces OK
									strcpy(aucServerName,pcSlach+1);
								}
								else
								{
									DevIOScreenMsg(DEVIO_SCR_BLACK,"\nEchec gethost sur la deuxieme adresse : <%s>",pcSlach+1);
								}
							}
						}

						if (iErreur == SOCKET_ERROR)
						{
							/** on détaille le code de l'erreur **/
							iErreur = WSAGetLastError();

							DevIOScreenMsg(DEVIO_SCR_RED,"\n Impossible de se connecter au Host <%s>, erreur %hu",aucServerName,iErreur);
								// on referme la socket

							DevIOTCPIPSetEquipementStatus(pCnxEquipment->sSrvEquipement,
												DEVIO_EQUIPMENT_DISCONNECTION,iErreur);
							usErreur = DEVIO_EQUIPMENT_DISCONNECTION; // pas d'erreur critique, la connexion reprendra
							shutdown(skSocketService, SD_BOTH);
							closesocket (skSocketService);
							skSocketService = INVALID_SOCKET;

						}
						else
						{
							/** la connexion par la socket a réussi **/
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Connexion etablie avec <%s>",aucServerName);
							
							DevIOTCPIPSetEquipementStatus(pCnxEquipment->sSrvEquipement,DEVIO_EQUIPMENT_CONNECTION,
								DEVIO_OK);
							usErreur = DEVIO_EQUIPMENT_CONNECTION; // pas d'erreur 
							skSockEcoute.skSocket = skSocketService;
							skSockEcoute.psinAdresseSocket = &sinAdresseSocket;
							skSockEcoute.iLongueurAdresse = sizeof(sinAdresseSocket);
							//ioctlsocket(skSockEcoute.skSocket, FIONBIO, &ulCmd);

							// on mémorise la socket associée à l'équipement.
							DevIOTcpIpSetSocket(pCnxEquipment->sSrvEquipement.hHandle,skSocketService, 
								                usIdxTimerKeepAlive, ulFreqTimerKeepAlive);

							// lancer le thread de reception sur cette socket et se remettre en écoute
							hThread = DevIOCreateThread(NULL,
														0, 
														ThreadDevIOSocketReceive,
														pCnxEquipment, // paramètres du thread
														0,&dwThreadID);

							// l'application n'a pas besoin du HANDLE...
							CloseHandle(hThread);
						}
					}
				}
			}
		}
	}

	// retourner la socket...
	return(usErreur);
}	

DWORD WINAPI ThreadDevIOSocketListenAcceptReceive(LPVOID unused)
{
	SOCKET				skSocketEcoute;
	SOCKET				skSocketService;
	BOOL				bConnect=FALSE;
	BOOL				bFound = FALSE;
	BOOL				bOption = FALSE;
	DWORD				dwThreadID;	// ID du thread .
	HANDLE				hThread;		// Handle du thread 
	USHORT				usErreur;
	INT					iErreur;
	SOCKADDR_IN			sinAdresseSocketEcoute;		// Adresse de la socket d'écoute
	SOCKADDR_IN			sinAdresseSocketService;		// Adresse de la socket de service
	INT					iNumeroPort;
	INT					iLongueurEcoute,iLongueurService;
	PEQUIPMENT_SOCKET	pCnxEquipment;
	// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
	// protocole particulier: 0 
	skSocketEcoute = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP); 

	if (skSocketEcoute == INVALID_SOCKET)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
		
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur creation de la socket, Code : %hu",iErreur);
		usErreur = DEVIO_ERROR_OPEN;
	}
	else
	{
		// positionnement de la structure d'adresse 
		sinAdresseSocketEcoute.sin_family = AF_INET;
		sinAdresseSocketEcoute.sin_addr.s_addr = INADDR_ANY;

		//ED le 09022006 bFound = DevIOTCPIPEquipmentAdrPort(achArgument,&iNumeroPort);

		if(!bFound)
		{
			iNumeroPort = TCPIP_PORT_SOCKET_DEFAULT;
		}

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n SocketListenAcceptReceive, Found %u port number : %d",bFound,iNumeroPort);

		sinAdresseSocketEcoute.sin_port = htons((u_short)iNumeroPort);	
		strncpy(sinAdresseSocketEcoute.sin_zero, "00000000", 8);

		// Option pour pouvoir réutiliser la même adresse
		// et gérer le KeepAlive
		bOption = TRUE;
		iErreur = setsockopt (skSocketEcoute,
							  SOL_SOCKET,
							  SO_REUSEADDR, 
							  (char *) &bOption,
							  sizeof (bOption));
		iErreur = setsockopt (skSocketEcoute,
							  SOL_SOCKET,
							  SO_KEEPALIVE, 
							  (char *) &bOption,
							  sizeof (bOption));

		if (iErreur == SOCKET_ERROR)
		{
			iErreur = WSAGetLastError();
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur options de la socket, Code : %hu",iErreur);
			usErreur = DEVIO_BAD_PARAMETERS;

			shutdown(skSocketEcoute, SD_BOTH);
			closesocket (skSocketEcoute);
			skSocketEcoute = INVALID_SOCKET;
		}
		else
		{
			/** attachement de la socket à une adresse **/
			iErreur = bind(skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute, sizeof(sinAdresseSocketEcoute));
			
			if (iErreur)
			{
				/** on détaille le code de l'erreur **/
				iErreur = WSAGetLastError();
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur attachement de la socket, Code : %hu",iErreur);
			
				usErreur = DEVIO_NOT_AVAILABLE;
			}
			else
			{
				/** obtention du nom de la socket **/
				iLongueurEcoute = sizeof(SOCKADDR_IN);

				iErreur = getsockname(skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute, &iLongueurEcoute);

				if (iErreur)
				{
					/** on détaille le code de l'erreur **/
					iErreur = WSAGetLastError();
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur obtention name socket, Code : %hu",iErreur);

					usErreur = DEVIO_NOT_AVAILABLE;
				}

				else
				{
					//usPort = ntohs(sinAdresseSocketEcoute.sin_port);
					/** création de la file de connexions pendantes **/
					iErreur = listen(skSocketEcoute,SOMAXCONN);

					if (iErreur)				
					{
						/** on détaille le code de l'erreur **/
						iErreur = WSAGetLastError();

						DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur listen socket, Code : %hu",iErreur);

						usErreur = DEVIO_SYSTEM_ERROR;
					}

					else
					{
						iLongueurService = sizeof(sinAdresseSocketService);
					}

				}
			}
		}
	}
	
	while(TRUE) 
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n En attente de connexions entrantes...");

		/** on récupère l'adresse dans le domaine Internet de la socket crée par le client **/
		skSocketService = accept(skSocketEcoute, 
								 (PSOCKADDR)&sinAdresseSocketService, &iLongueurService);

		if (skSocketService == INVALID_SOCKET)
		{
			/** on détaille le code de l'erreur **/
			iErreur = WSAGetLastError();
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Erreur accept socket, Code : %hu",iErreur);
		}
		else
		{
			// Connexion etablie !!!!!!!!!!!!!
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Connexion entrante d'un distant...");

			pCnxEquipment = malloc(sizeof(EQUIPMENT_SOCKET));

			if(	pCnxEquipment )
			{
				// le pointeur sera libéré dans le thread ThreadDevIOSocketReceive

				pCnxEquipment->bIncomming = TRUE ;
				pCnxEquipment->ulFreqTimerKeepAlive = 0 ;
				pCnxEquipment->ulFreqTimerKeepAlive = 0 ;
				strcpy(pCnxEquipment->sSrvEquipement.aucAddress,"incoming");
				pCnxEquipment->sockSocket = skSocketService;
				strcpy(pCnxEquipment->aucChannelInterface,""); // Interface canal ????
				// lancer le thread de reception sur cette socket et se remettre en écoute
				hThread = DevIOCreateThread(NULL,
										0, 
										ThreadDevIOSocketReceive,
										pCnxEquipment, // paramètres du thread
										0,&dwThreadID);
				pCnxEquipment->sSrvEquipement.hHandle = (_DEVIO_OBJECT_HANDLE)hThread ; // l'équipement est en quelque sorte le
																  // thread...	
				// l'application n'a pas besoin du HANDLE...
				CloseHandle(hThread);
			}

			// l'application n'a pas besoin du HANDLE...
		}
	}

	return 0;
}

USHORT DevIOTCPIPConnexionEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
	USHORT	usErreur=DEVIO_OK;
	BOOL	bClient = FALSE;	
	BOOL	bServer = FALSE;	
	USHORT	usCmp;
	SOCKET  sockSocket=INVALID_SOCKET;
	USHORT	usIdxTimerKeepAlive=0;
	ULONG	ulFreqTimerKeepAlive=0;
	USHORT  usEqStatus;
	PEQUIPMENT_SOCKET	pCnxEquipment;
	// l'init est envoyée une seule fois au démarrage de la base, par le serveur DEVIO
	// l'init concerne une liste d'équipements,
	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Connexion logique a l'equipement <%s>",psReqEquipment->sEquipment[0].aucAddress);
	// JR 020703,on ne peut pas le garder pour l'instant 

// de toutes façon on n'en reçoit que un équipement 

	for(usCmp = 0 ; usCmp < psReqEquipment->usNumberOfEquipment ; usCmp++)
	{
// ED le 09022006 : lors d'une connection, on se place TOUJOURS en client du distant qui est dès son lancement
//			actif en tant que SERVEUR

		// le type client est précisé dans les paramètres de l'équipement.
		bClient = DevIOTCPIPEquipmentIsClient(psReqEquipment->sEquipment[usCmp].aucParameters);
		// le type client est précisé dans les paramètres de l'équipement.
		bServer = DevIOTCPIPEquipmentIsServer(psReqEquipment->sEquipment[usCmp].aucParameters);

		if(bClient || bServer)
		{
			usErreur = DevIOTcpIpGetSocket(psReqEquipment->sEquipment[usCmp].hHandle,&sockSocket, 
								   &usIdxTimerKeepAlive, &ulFreqTimerKeepAlive, &usEqStatus
								   ,&pCnxEquipment);

			// est-on connecté (ou en cours) ?
			if(usErreur == DEVIO_NOT_FOUND)
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n L'equipement n'est pas connecte.. ");

				// on indique l'équipement en tentative de connexion
				DevIOTcpIpCnxBusy(psReqEquipment->sEquipment[usCmp], FALSE,&pCnxEquipment);

				// si l'équipement est de type CLIENT, on doit se placer à l'écoute de la connexion
				// socket qu'il peut faire à tout instant et rompre à tout instant....
				
				// cet équipment est un "serveur" : on est donc "client"
				// on essaie de se connecter et par suite on se met en attente de réception
				strcpy(pCnxEquipment->aucChannelInterface,psReqEquipment->sHeader.aucChannelInterface);
				strcpy(pCnxEquipment->aucChannelAddress,psReqEquipment->sHeader.aucChannelAddress);
				usErreur =DevIOSocketConnectReceive(pCnxEquipment)	;			
				
				if(usErreur == DEVIO_EQUIPMENT_CONNECTION)
				{
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Connexion etablie !! (socket %lu).. ",pCnxEquipment->sockSocket);
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Canal \"%s\" (adresse : %s).. ",pCnxEquipment->aucChannelInterface,
						                                                               pCnxEquipment->aucChannelAddress);
					// pour l'instant OK mais ne pas oublier que le traitement va se faire
					// en parallèle, dans le thread.. l'acquittement final sera donc différé..
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION ; 
				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Echec de la connexion.. ");
					// retourner l'état impossible pour ce traitement et acquitter le serveur
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
					// enlever de la liste
					DevIOTcpIpDiscnx(psReqEquipment->sEquipment[usCmp].hHandle);
				}
			}
			else
			{
				// retourner l'état connecté
				// Non, l'équipement n'est pas forcément connecté
				//@@ psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n L'equipement est connecté et son statut est %s",
								DevIOStatus2Text(usEqStatus));
				psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = usEqStatus;
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_BLUE,"\n <%s> pas de connexion TCP/IP socket",psReqEquipment->sEquipment[0].aucAddress);
			// retourner l'état non connecté
			//psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_OK;
			psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		}
	}

return(usErreur);
}


USHORT DevIOTCPIPDisConnexionEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
	USHORT	usErreur= DEVIO_OK;
	USHORT	usCmp;
	SOCKET	sockSocket;
	USHORT	usIdxTimerKeepAlive;
	ULONG	ulFreqTimerKeepAlive;
	USHORT	usEqStatus;


	//reçue une demande de déconnexion
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n On recoit une demande de deconnexion");
	for(usCmp = 0 ; usCmp < psReqEquipment->usNumberOfEquipment ; usCmp++)
	{
		// rechercher la socket de cet équipement
		usErreur = DevIOTcpIpGetSocket(psReqEquipment->sEquipment[usCmp].hHandle, &sockSocket, 
									   &usIdxTimerKeepAlive, &ulFreqTimerKeepAlive,&usEqStatus,NULL);	

		if(!usErreur)
		{
			//@@ F.D 7/02/2006
			shutdown(sockSocket, SD_BOTH);
			closesocket(sockSocket);

			// enlever de la liste
			DevIOTcpIpDiscnx(psReqEquipment->sEquipment[usCmp].hHandle);
		}

		DevIOTCPIPSetEquipementStatus(psReqEquipment->sEquipment[usCmp],
									DEVIO_EQUIPMENT_DISCONNECTION,DEVIO_OK);
	}

return(usErreur);
}
