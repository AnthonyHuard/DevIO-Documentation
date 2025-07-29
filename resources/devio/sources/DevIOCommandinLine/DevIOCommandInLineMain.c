//****************************************************************************
//
// NOM DU FICHIER: devIOCommandInLineMain.c
//
//   COMMENTAIRES:
//
//	utilitaire de passages de commandes en ligne sur TCP/IP
//
//   COMPILATION :	
//
//   LIBRAIRIE   :	
//
//	DevIOApi.Lib (DevIOApi.dll) 
//	(nsecure.dll)
//
//   REFERENCES  :
//
// Technilog - Gif Sur Yvette -    			31/08/2004
//	
//*****************************************************************************
#define INCL_BASE

#include <windows.h>	    

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <conio.h>

#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"

#define DEVIO_LEN_CMD_RESP_LIGNE	1024
#define NO_FLAGS_SET				0

#define TCPIP_SOCKETVERSION_H	1	// V ersion H.L attendue des  DLL socket NT.
#define TCPIP_SOCKETVERSION_L	1

#define COMMAND	"Cmd:  "
#define REPONSE	"Resp: "
#define ERREUR	"Err:  "
#define PREFIXE_CMD_WAIT "WAIT"
#define PREFIXE_CMD_REM "#REM"


SOCKET 	skSocketService ;
UCHAR	auchCommand[DEVIO_LEN_CMD_RESP_LIGNE*2];// buffer de fourniture des commandes
BOOL	bLoop;
FILE    *pLogFile;

VOID Log(PSZ pszOperation,PSZ pszResult,INT iErreur)
{
	printf("\n %s %s %li",pszOperation,pszResult,iErreur);

	if(pLogFile)
	{
		fprintf(pLogFile,"\n %s %s %li",pszOperation,pszResult,iErreur);
		fflush(pLogFile);
	}
}

VOID Script(PSZ pszPathFile)
{
FILE *pFile;
PSZ pszCmd;
ULONG ulWait;
PSZ pszWait,pszRemarque;
INT iErreur;

	do{

		pFile = fopen(pszPathFile,"rt");

		if(pFile)
		{
			do{
				// une commande en argument.	
				memset(auchCommand,0,sizeof(auchCommand));
				// commande du type "<XXXii xxx xxx xxx>"
				auchCommand[0] = DEVIO_CMD_IN_LINE_TCPIP_START;

				pszCmd = fgets(&auchCommand[1],DEVIO_LEN_CMD_RESP_LIGNE,pFile);
				
				if(pszCmd)
				{
					pszRemarque = strstr(pszCmd,PREFIXE_CMD_REM);

					if(!pszRemarque)
					{
						pszWait = strstr(pszCmd,PREFIXE_CMD_WAIT);

						if(pszWait)
						{
							// demande de pose dans le scénario
							ulWait = atoi(&pszWait[strlen(PREFIXE_CMD_WAIT)+1]);				

							Sleep(ulWait);
						}
						else
						{
							auchCommand[strlen(auchCommand)] = DEVIO_CMD_IN_LINE_TCPIP_END;

							iErreur = send(skSocketService,(PCHAR)auchCommand,strlen(auchCommand)+1,MSG_DONTROUTE);
							Log(COMMAND,auchCommand,iErreur);
						}
					}
				}

			}while(pszCmd);

			fclose(pFile);
		}
		else
		{
			Log(ERREUR,pszPathFile,1);
		}

	}while(bLoop && !kbhit() && pFile );
}

INT DevIOTCPIPSocketInit(VOID)
{
INT iErreur = DEVIO_OK ;
WORD	wVersionVoulue;
WSADATA	wsaData;

	wVersionVoulue = MAKEWORD(TCPIP_SOCKETVERSION_H,TCPIP_SOCKETVERSION_L);

	/** négociation avec la DLL sur l'emploi du numéro de version des fonctions Windows Socket **/
	iErreur = WSAStartup(wVersionVoulue, &wsaData);

	if (iErreur)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();

		printf("\n Error WSAStartup Code: %hu",iErreur);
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

	printf("\n Socket Version :%hu (%hu); %s ; Statut %s Max Socket %hu Max UDP Datagram %hu",
			(USHORT) wsaData.wVersion,(USHORT) wsaData.wHighVersion,
			wsaData.szDescription,wsaData.szSystemStatus,
			wsaData.iMaxSockets,wsaData.iMaxUdpDg);

return(iErreur);
}


VOID ThreadDevIOClientCmdInLineTCPIP(VOID)
{
INT		iNbCar =0;
USHORT	usLenResponse; 
UCHAR	auchResponse[DEVIO_LEN_CMD_RESP_LIGNE*2];// buffer de fourniture des réponses
PSZ     pszFinCmd;
INT		iErreur;

	// se placer en attente de commande.
	memset(auchResponse,0,sizeof(auchResponse));
	usLenResponse = 0 ;

	do{
		// Fonction bloquante de reception
		iNbCar = recv(skSocketService,&auchResponse[usLenResponse],
							DEVIO_LEN_CMD_RESP_LIGNE, NO_FLAGS_SET);

		// si pas d erreur de reception socket et des caractères reçus
		if((iNbCar !=0) && (iNbCar != SOCKET_ERROR))
		{
			// a-ton une commande entiêre délémitée par les caractères <  >
			if(auchResponse[0] != DEVIO_CMD_IN_LINE_TCPIP_START)
			{
				// anormal, on repart
				usLenResponse = 0 ;
				memset(auchResponse,0,sizeof(auchResponse));
			}
			else
			{
				// on démarre bien par '<'
				// des caractères en plus
				usLenResponse += (USHORT)iNbCar;

				if(usLenResponse > DEVIO_LEN_CMD_RESP_LIGNE)
				{
					// anormal, on repart
					usLenResponse = 0 ;
					memset(auchResponse,0,sizeof(auchResponse));
				}
				else
				{
					if( pszFinCmd = strchr(auchResponse,DEVIO_CMD_IN_LINE_TCPIP_END)  )
					{
						// fin de commande
						*pszFinCmd = 0 ;

						printf("\n-> %s\n",auchResponse);

						Log(REPONSE,auchResponse,0);

						// se placer en attente de commande.
						memset(auchResponse,0,sizeof(auchResponse));
						usLenResponse = 0 ;
					}
				}
			}
		}
		else 
		{	
			iErreur = WSAGetLastError();
			Log(ERREUR,"! Deconnection...",iErreur);
		}

	}while(iNbCar != SOCKET_ERROR);
}

INT DevIOSocketConnect(PSZ pszAddressIp,	INT iPort)
{
	BOOL		bFound = FALSE;
	INT			iErreur;
	SOCKADDR_IN sinAdresseSocket;		// Adresse de la socket destinataire 
	PHOSTENT	pheAdresseServeur;		// structure de paramètres lus dans le fichiers host
	INT			iRcvBufferSize;
	PCHAR pcSlach = NULL;
	DWORD		dwThreadID;

	// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
	// protocole particulier: 0 
	skSocketService = socket(AF_INET, SOCK_STREAM, 0); 

	if (skSocketService == INVALID_SOCKET)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
		
		printf("\n Error: create socket : %u <%hu>",iErreur,iErreur);
	}
	else
	{
		// positionnement des options d'utilisation de la socket.
		iRcvBufferSize = DEVIO_LEN_CMD_RESP_LIGNE;	

		iErreur = setsockopt (skSocketService,
							  SOL_SOCKET,
							  SO_RCVBUF, (char *) &iRcvBufferSize,
							  sizeof (iRcvBufferSize));
		
		if (iErreur == SOCKET_ERROR)
		{
			iErreur = WSAGetLastError();
			printf("\n Error options %hu",iErreur);

			closesocket (skSocketService);
			skSocketService = INVALID_SOCKET;
		}
		else
		{
			pheAdresseServeur = gethostbyname(pszAddressIp);

			if (pheAdresseServeur == NULL)
			{
				printf("\n Error get host by name <%s>",pszAddressIp);
			
				iErreur = DEVIO_ERROR_OPEN;
				// on referme la socket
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

				sinAdresseSocket.sin_port = htons((u_short)iPort);
				strncpy(sinAdresseSocket.sin_zero, "00000000", 8);

				// on se connecte
				iErreur = connect(skSocketService, (PSOCKADDR)&sinAdresseSocket,
													sizeof(sinAdresseSocket)); 
				
				if (iErreur == SOCKET_ERROR)
				{
					/** on détaille le code de l'erreur **/
					iErreur = WSAGetLastError();
					printf("\n error connect Host: <%s>",pszAddressIp);

					closesocket (skSocketService);
					skSocketService = INVALID_SOCKET;
				}
				else
				{
						CreateThread((LPSECURITY_ATTRIBUTES)NULL,
								0, 
								(LPTHREAD_START_ROUTINE)ThreadDevIOClientCmdInLineTCPIP,
								NULL, // paramètres du thread
								0,&dwThreadID);
				}
			}
		}
	}

	// retourner la socket...

return(iErreur);
}	



VOID main(INT Argc,CHAR *Argv[] )
{
INT iErreur ;
USHORT  usCmp=0;
INT iPortSocket = DEVIO_DEFAULT_PORT_IP_CMD_IN_LINE;
BOOL bOk = FALSE ;
PSZ pszFileScrip = NULL;
PSZ pszCmd;
UCHAR	auchCommand[DEVIO_LEN_CMD_RESP_LIGNE*2];// buffer de fourniture des commandes
PSZ pszHost = "localhost" ;

	iErreur = DevIOTCPIPSocketInit();

	if(!iErreur)
	{
		pszCmd = Argv[usCmp+1] ; // par défaut, lancement avec la commande directement

		if(usCmp < 2)
		{
			// il faut au minimum une adresse machine IP et une commande entre " "...
			printf("Technilog 2004 - DevIOCmd V1.0\n");
			printf("Syntax : DevIOCmd [-HOST <Host>] [-CMD Command] [-PORT SocketPort ] [-SCRIPT <DirFile>] ");
			printf("Syntax : DevIOCmd Command ");
		}


		while(usCmp < Argc)
		{
			if(stricmp(Argv[usCmp],"-SCRIPT")==0)
			{
				// utilisation d'un script de commandes..
				pszFileScrip = Argv[usCmp+1] ;
				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-HOST")==0)
			{
				// utilisation d'un script de commandes..
				pszHost = Argv[usCmp+1] ;
				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-LOOP")==0)
			{
				// utilisation d'un script de commandes..
				bLoop = TRUE ;
			}

			if(stricmp(Argv[usCmp],"-LOG")==0)
			{
				// utilisation d'un script de commandes..
				pLogFile = fopen(Argv[usCmp+1],"wt");
			}

			if(stricmp(Argv[usCmp],"-CMD")==0)
			{
				// utilisation d'un script de commandes..
				pszCmd = Argv[usCmp+1] ;
				usCmp += 1 ;
			}


			if(stricmp(Argv[usCmp],"-PORT")==0)
			{
				// utilisation d'un script de commandes..
				iPortSocket = atoi(Argv[usCmp+1]) ; // le port peut être différent si par exemple plusieurs
													// serveurs sur une même machine.
				usCmp += 1 ;
			}
		
		usCmp += 1 ;
		}

		if(pszFileScrip || pszCmd)
		{
			// Conexion à la socket d'écoute serveur...
			iErreur = DevIOSocketConnect(pszHost,iPortSocket)	;	

			if(!iErreur)
			{
				// on est connecté .
				if(pszFileScrip)
				{
					// un fichier scrip de commandes
					Script(pszFileScrip);
				}
				else if(pszCmd)
				{
					// une commande en argument.	
					memset(auchCommand,0,sizeof(auchCommand));
					
					// commande du type "<XXXii xxx xxx xxx>"
					auchCommand[0] = DEVIO_CMD_IN_LINE_TCPIP_START;
					strcpy(&auchCommand[1],pszCmd);
					auchCommand[strlen(auchCommand)] = DEVIO_CMD_IN_LINE_TCPIP_END;

					iErreur = send(skSocketService,(PCHAR)auchCommand,strlen(auchCommand)+1,MSG_DONTROUTE);
					// si trace demandée
					Log(COMMAND,auchCommand,iErreur);
				}
				else
				{
					printf("Nothing to do ...");
				}
			}
		}
		
		while(!kbhit() );

		if(pLogFile)
			fclose(pLogFile);

		printf("\n Bye bye...\n\n");
	}
	
}
