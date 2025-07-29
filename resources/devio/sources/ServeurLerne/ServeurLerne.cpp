// ServeurLerne.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <locale>
#include <stdlib.h>
#include <string.h>

#include <winsock2.h>

#define SERVER "192.168.1.204"
#define TCP_PORT 1603

#define TCPIP_SOCKETVERSION_H	1  // Version H.L attendue des  DLL socket NT.
#define TCPIP_SOCKETVERSION_L	1

#define   ERR_MACHINE_INEXISTANTE	1     /* 01 */
#define   ERR_SERVICE_INEXISTANT	2     /* 02 */
#define   ERR_CREATION_SOCKET       	3     /* 03 */
#define   ERR_INIT_CONNEXION       	4     /* 04 */
#define   ERR_INIT_RECEPTION      	5     /* 05 */
#define   ERR_INIT_EMISSION        	6     /* 06 */
#define   ERR_ENVOI_AR                 	7     /* 07 */
#define   ERR_RECEPTION_AR	        8     /* 08 */	
#define   ERR_LECTURE                  	9     /* 09 */
#define   ERR_ECRITURE                 	10    /* 10 */
#define   ERR_ALLOC_NBMESSAGE          	11    /* 11 */
#define   ERR_BIND			12    /* 12 */
#define   ERR_LISTEN			13    /* 13 */
#define   ERR_CTRL_MSG			14    /* 14 */

#define MAXMESSAGE 999
/* Longueur des elements de la strucuture AR */
#define LG_CHIEN 4   /* longueur du champ ChienGarde */
#define LG_NUMSOCKET 10 /* longueur des champs socket */
#define LG_MAXMESSAGE 3 /* longueur du champ MaxMessage */

/* Longueur des elements de la structure MESSAGE */
#define LG_DATE 6
#define LG_HEURE 6
#define LG_SAT 5
#define LG_VOIE 5
#define LG_VALEUR 16
#define LG_TYPEINFO 2

bool G_bStopWatchdog=0;



/* Structure Message */
typedef struct _Message {
   char Date[LG_DATE + 1];
   char Heure[LG_HEURE + 1];
   char Satellite[LG_SAT + 1];
   char Voie[LG_VOIE + 1];
   char Valeur[LG_VALEUR + 1];
   char FlagTR;
   char TypeInfo[LG_TYPEINFO + 1];
} MESSAGE,*P_MESSAGE;

/* Structure Message */
typedef struct _AckRecep{
   char Date[LG_DATE + 1];
   char Heure[LG_HEURE + 1];
   char ChienGarde[LG_CHIEN + 1];
   char MaxMessage[LG_MAXMESSAGE + 1];
} AR;
typedef enum {
	ERREUR_CNX = 1,
	ERREUR_RAFRAICHIS,
	ERREUR_HISTORIQUE,
	ERREUR_EMISSION,
	ERREUR_DONNEE_NON_TROUVEE,
	} TERREURCODEF;
//Types d'information 
typedef enum {
   EMISSION_TC,        // 00 émission d'une télécommande 
   INTERRO_TOR,        // 01 interrogation de l'etat d'un TOR 
   INTERRO_TC,         // 02 interrogation de l'etat d'une telecommande 
   INTERRO_CPT_IMP,    // 03 interrogation d'un comptage impulsionnel 
   INTERRO_CPT_HOR,    // 04 interrogation d'un comptage horaire 
   INTERRO_MES_ANA,    // 05 interrogation d'une mesure analogique 
   INTERRO_INDEX,      // 06 interrogation d'un téléréglage index 
   INTERRO_ANA,        // 07 interrogation d'un téléréglage analogique 
   RAFRAICHIS,         // 08 interrogation de toutes les E/S d'un satellite 
   HISTORIQUE,         // 09 rapatriement des historiques d'un satellite 
   EMISSION_TC_INDEX,  // 10 emission telereglage index 
   EMISSION_TC_ANA,    // 11 emission telereglage analogique 
   DDE_ARRET_LERNE,    // 12 demande d'abandon de la connexion par Lerne 
   ETAT_TOR,           // 13 etat d'un TOR 
   ETAT_TC,            // 14 etat d'une telecommande 
   VAL_CPT_IMP,        // 15 valeur d'un comptage impulsionnel 
   VAL_CPT_HOR,        // 16 valeur d'un comptage horaire 
   VAL_MES_ANA,        // 17 valeur d'une mesure analogique 
   VAL_INDEX,          // 18 valeur téléréglage index 
   VAL_ANA,            // 19 valeur téléréglage analogique 
   DEF_TRANS,          // 20 erreur de transmission avec un satellite 
   DDE_ARRET_FRONTAL,  // 21 demande d'abondon de connexion par frontal 
   CHIEN_GARDE,        // 22 message chien de garde 
   CNX_CMD,	
   CNX_STATE,
   IOCTRL_CMD,
   IOCTRL_STATE,
   STATE,
   ERREUR,
   } TCODEF;

SOCKET sockE,SockR;

USHORT DevIOTCPIPSocketInit(VOID)
{
USHORT usErreur = 0 ;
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
		printf("TCP/IP initialisation error %d",iErreur);								
		usErreur = 1 ;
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
VOID ThreadLerneReceive( PVOID pVal )
{
	int iNbCar = sizeof(MESSAGE);
	while(iNbCar != SOCKET_ERROR)
	{
		MESSAGE msg;
		iNbCar = recv(SockR, (char *)&msg, sizeof(MESSAGE),0);
		if(iNbCar == sizeof(MESSAGE))
			printf("SR recv struct MESSAGE{%s,%s,%s,%s,%s,%c,%s}\n",
			msg.Date,
			msg.Heure,
			msg.Satellite,
			msg.Voie,
			msg.Valeur,
			msg.FlagTR,
			msg.TypeInfo);

		if(atoi(msg.TypeInfo) == CHIEN_GARDE)
		{	
			if(!G_bStopWatchdog)
			{
				send(sockE, (char *)&msg, sizeof(MESSAGE), 0);
			}
		}

	};
	printf("endreception\n");
}

int main(int argc, char* argv[])
{
	printf("Serveur Lerne simulateur!\n");

	int iErreur, n;
	
    struct sockaddr_in serv_addr;
    char buffer[256];
	DWORD timeout = 100000;
	BOOL bOption = TRUE;
	int  l,iNbCar;

	DevIOTCPIPSocketInit();

    sockE = socket(AF_INET, SOCK_STREAM, 0);
    if (sockE == INVALID_SOCKET) 
        printf("ERROR opening socket\n");
	setsockopt (sockE,
						  SOL_SOCKET,
						  SO_SNDTIMEO, (char *) &timeout,
						  sizeof (timeout));

	setsockopt (sockE,
						  SOL_SOCKET,
						  SO_RCVTIMEO, (char *) &timeout,
						  sizeof (timeout));


	iErreur = setsockopt (sockE,
						  SOL_SOCKET,
						  SO_KEEPALIVE, (char *) &bOption,
						  sizeof (bOption));
	if (iErreur == SOCKET_ERROR)
	{
		printf("ERROR setsockopt SockE");
	}

	SockR = socket(AF_INET, SOCK_STREAM, 0);
    if (SockR == INVALID_SOCKET) 
        printf("ERROR opening socket\n");
	setsockopt (SockR,
						  SOL_SOCKET,
						  SO_SNDTIMEO, (char *) &timeout,
						  sizeof (timeout));

	setsockopt (SockR,
						  SOL_SOCKET,
						  SO_RCVTIMEO, (char *) &timeout,
						  sizeof (timeout));


	iErreur = setsockopt (SockR,
						  SOL_SOCKET,
						  SO_KEEPALIVE, (char *) &bOption,
						  sizeof (bOption));
	if (iErreur == SOCKET_ERROR)
	{
		printf("ERROR setsockopt SockR\n");
	}


    memset((char *) &serv_addr,0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr=inet_addr(SERVER);
    serv_addr.sin_port = htons(TCP_PORT);

    if (connect(sockE,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0)
		printf("ERROR connecting SE");
	else
	{
		printf("connecting SE\n");

		AR AccuseRec;                  /* accuse reception de connexion */ 
		/*attente du message accuse reception du frontal */ 
		iNbCar = recv(sockE, (char *)&AccuseRec, sizeof(AR),0);
		if(iNbCar == SOCKET_ERROR) 
		{
			printf("SE recv SOCKET_ERROR\n");
			return false;
		}
		else if(iNbCar != sizeof(AR))
		{
			printf("SE recv nb character %d\n",iNbCar);
			return false;
		}
		else
		{
			printf("SE recv struct AR{%s,%s,%s,%s}\n",AccuseRec.Date,AccuseRec.Heure,AccuseRec.ChienGarde,AccuseRec.MaxMessage);

			if (connect(SockR,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0)
				printf("ERROR connecting SR\n");
			else
			{
				printf("connecting SR\n");
				iNbCar = recv(SockR, (char *)&AccuseRec, sizeof(AR),0);
				if(iNbCar == SOCKET_ERROR) 
				{
					printf("SR recv SOCKET_ERROR\n");
					return false;
				}
				else if(iNbCar != sizeof(AR))
				{
					printf("SR recv nb character %d\n",iNbCar);
					return false;
				}
				else
				{
					printf("SR recv struct AR{%s,%s,%s,%s}\n",AccuseRec.Date,AccuseRec.Heure,AccuseRec.ChienGarde,AccuseRec.MaxMessage);
				
					/*envoi du message accuse reception */ 
					l = sizeof(AR);
					/*memcpy(AccuseRec.Date,"1130725",7);
					memcpy(AccuseRec.Heure,"181920",6);*/
					if (send(SockR, (char *)&AccuseRec, l, 0) != l)
					{
						printf("Error SR send ack reception SocketSend\n");

					}
					else
					{
						printf("connection LERNE OK\n");
						DWORD	dwThreadIDRec;	// ID du thread .
						CreateThread (	NULL,
																0, 
																(LPTHREAD_START_ROUTINE) ThreadLerneReceive,
																0, // paramètres du thread
																0,&dwThreadIDRec);
						
						while(1)
						{
							time_t temps;     
							struct tm sdate;  
							bool bStop = false;
							char cc;
							cc = getchar();
							MESSAGE msg;
							memset(&msg,0,sizeof(MESSAGE));
							temps = time(&temps);
							sdate = *localtime(&temps);
							sprintf(msg.Date, "%02d%02d%02d",	(sdate.tm_year%100),
												sdate.tm_mon+1,
												sdate.tm_mday); 
							sprintf(msg.Heure, "%02d%02d%02d", sdate.tm_hour,
												sdate.tm_min,
												sdate.tm_sec);
							msg.FlagTR = '1';
							switch(cc)
							{
								case '1':
									sprintf(msg.Satellite,"78945");			
									sprintf(msg.TypeInfo,"%02d",RAFRAICHIS);
									send(sockE, (char *)&msg, sizeof(MESSAGE), 0);
								break;	
								case '2':					
									sprintf(msg.Satellite,"46813");
									sprintf(msg.TypeInfo,"%02d",RAFRAICHIS);
									send(sockE, (char *)&msg, sizeof(MESSAGE), 0);
								break;
								case '3':
									sprintf(msg.Satellite,"00202");
									sprintf(msg.TypeInfo,"%02d",INTERRO_MES_ANA);
									sprintf(msg.Voie,"%05d",1);
									send(sockE, (char *)&msg, sizeof(MESSAGE), 0);
									break;
								case '4':
									sprintf(msg.Satellite,"TOTO3");
									sprintf(msg.TypeInfo,"%02d",EMISSION_TC);
									sprintf(msg.Voie,"%05X",1);
									sprintf(msg.Valeur,"0000000000000000");
									send(sockE, (char *)&msg, sizeof(MESSAGE), 0);
									break;	
								case '5':
									if(G_bStopWatchdog)
										G_bStopWatchdog = false;
									else
										G_bStopWatchdog = true;
									break;	
								case '6':
									break;
								case '7':
									sprintf(msg.Satellite,"00202");
									sprintf(msg.TypeInfo,"%02d",EMISSION_TC);
									sprintf(msg.Voie,"%02X",7);
									sprintf(msg.Valeur,"0000000000000001");
									send(sockE, (char *)&msg, sizeof(MESSAGE), 0);
									break;
								case '8':
									sprintf(msg.Satellite,"00202");
									sprintf(msg.TypeInfo,"%02d",EMISSION_TC);
									sprintf(msg.Voie,"%02X",7);
									sprintf(msg.Valeur,"0000000000000000");
									send(sockE, (char *)&msg, sizeof(MESSAGE), 0);
									break;	
								case '9':
									sprintf(msg.TypeInfo,"%02d",DDE_ARRET_LERNE);
									sprintf(msg.Satellite,"0");
									send(sockE, (char *)&msg, sizeof(MESSAGE), 0);
									break;	
								default:	
								break;
							}

							if(bStop)
								break; //while(1)
							Sleep(100);
						}
						
						
					}
				}
			}
		}
	}

	




	Sleep(6000);
	return 0;
}

