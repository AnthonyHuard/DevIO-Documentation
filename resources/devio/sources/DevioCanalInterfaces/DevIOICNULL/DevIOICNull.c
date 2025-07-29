/******************************************************************************/
//
// NOM DU FICHIER: DevIOICNULL.C			
//								
//   COMMENTAIRES:				
//
//	Interface Canal utilisant les Ports Sockets NULL
// Gestion des Connexion, déconnexion, émission, réception d'octets
// Permet la communication ou la siulation de ports Series RSxxx ou de modems (TAPI)
//
//	Les équipements mis en jeu dans la configuration DEVIO présentent une adresse
// de connexion ou non. L'interface NULL n'exploite pas cette adresse qui reste l'adresse
// en regard de la réelle interface canal utilisée (exemple le TEL pour un canal TAPI).
//
//  L'idée est d'utilisée les Interfaces maître et esclave ou maître-maître entre 
//  deux PC supportant DEVIO. Les interface NULL se subsituent aux interface Rsxxx ou TAPI
// et s'interconnectent deux à deux : en argument de configuraion, on précise si l'interface
//  NULL est cliente ou server et l'onprécise le port socket utilisé et pour l'interface
// client, l'adresse IP de l'interface NULL serevur.
//
//		PC 1
//
// DEVIO -- IE maître -- IC NULL (connect) ...... (accept) -- IC NULL --- IE esclave -- DEVIO .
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
// (c) Technilog - Gif Sur Yvette - E.DECKE 11/9/2004-2006
//	Produit déposé APP
//
/******************************************************************************/
//#define _DEVIO_API_

//#define INCL_BASE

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

#define TEXTE_CLIENT "DEVIO ICNULL" 
#define TEXTE_VERSION	"5.09"

#define MAX_BYTE_LINE_SIMUL		100000

// Tag dans le fichier de simulation
//
#define TAG_SEND		"SEND:"
#define TAG_RECEIVE		"RECEIVE:"
#define TAG_CHECKSUM	"CHECKSUM:"
#define TAG_GOTO		"GOTO:"


#define TAG_CHECKSUM_MODBUS		"MODBUS"
#define TAG_CHECKSUM_TRSII		"TRSII"

enum _eCrc{
	CHECKSUM_MODBUS = 1,
	CHECKSUM_TRSII
};

#define MAX_BYTE_DISTURB	2048

// struture d'informations globales du l'Interface Canal (IC)
typedef struct _sDevIoICIC{
	UCHAR aucName[DEVIO_NAME_LAYER+1];		// nom symbolique de l'exécutable
	UCHAR aucDataBase[MAX_PATH+1];
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	UCHAR aucEquipmentInterface[DEVIO_NAME_LAYER+1];// nom de l'IE avec laquelle communiquer
	UCHAR aucChannelInterface[DEVIO_LEN_ADDRESS];		//Adresse du canal
	UCHAR aucChannelAddress[DEVIO_LEN_ADDRESS];		//Adresse du canal
	_DEVIO_OBJECT_HANDLE	hHandle;				// handle du canal dans la base.
	
	USHORT usNbMaxConnect;							// nombre de CONNECTION simultanées suportées.

	DEVIO_SRV_INIT_INTERFACE_CHANNEL sChannelSetup; 
	
	// simulation des signaux de jonction
	BOOL bDtr;
	BOOL bDsr;
	BOOL bRing;
	BOOL Cd;
	BOOL Rts;
	BOOL Cts;
	//
	BOOL bAscii;		// pour analyseur de ligne
	UCHAR   auchPathFileSimul[MAX_PATH+1];
	BOOL bSimul;

	USHORT usTypeCRC;

	BOOL bModeEchec;
	BOOL bModeWait;
	ULONG ulWaitTime;
	BOOL  bDisturb;
	INT   iDisturbCycle;
	INT   iNbReceive;

	USHORT			usIdCnx;
	DEVIO_SRV_CNX   sCnx;
	BOOL			bCnx;			// indique que si l'on est connecté
	BOOL			bUnsollicitedCnx;	// indique si on est en non sollicité
	PDEVIO_SRV_INCOMING_CALL_DESTINATION psIncomingCallDestination;	
	HANDLE			hThread;
	USHORT			usCourantLine;
	BOOL			bSequentiel;
}DEVIO_CONTEXT_IC,PDEVIO_CONTEXT_IC;

DEVIO_CONTEXT_IC sDevIoIC;	// struture d'informations globales du l'Interface Canal (IC)

#define DEVIO_MAX_CAR_RECEIVE	50


BYTE WITCalculChecksum(USHORT LongueurChaine,PBYTE pChaine)
{
USHORT i;
USHORT Somme;
BYTE byCrc16 = 0;


	Somme = 0x0000;
	for(i=0;i<LongueurChaine;i++)
	  Somme +=(USHORT)(pChaine[i]);

	byCrc16=(BYTE)((64-(Somme%64))+64);
	//Modif CF 17/10/06
	if (byCrc16 == 128) byCrc16 =64;

	return (byCrc16);
}

USHORT ModbusCRC16(BYTE pbyPDU[], USHORT usLenPDU)
{
USHORT usCrc16;
USHORT usCmpByte ,usCmpBit;
BOOL	bRetenue;

	usCrc16 = 0xffff;

	for(usCmpByte = 0; usCmpByte < usLenPDU ;usCmpByte++)
    {
		usCrc16 ^= (pbyPDU[usCmpByte] & 0x00ff);
		
		for(usCmpBit=0;usCmpBit<8;usCmpBit++)
		{
			if(usCrc16 &0x0001)
				bRetenue = 1;
			else
				bRetenue = 0;
			
			usCrc16 = usCrc16 >> 1;
			
			if(bRetenue)
				usCrc16 ^= 0xa001;
		}
	}

return(usCrc16);
}

VOID DevIONULLNotifyStatus(USHORT usStatusConnection)
{
DEVIO_SRV_STATUS sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	// identité de l'objet pour le serveur
	sSrvStatus.sObjectId.hObjectHandle		= sDevIoIC.hHandle ;
	sSrvStatus.sObjectId.usObjectType	= DEVIO_CHANNEL ;
	strcpy(sSrvStatus.sObjectId.aucName,sDevIoIC.aucName);
	
	sSrvStatus.bHeritage = FALSE ;

	sSrvStatus.sStatus.usChannel = usStatusConnection ;

	DevIOAnalyserMsg("<%s>             ",DevIOStatus2Text(usStatusConnection) );

	// et faire suivre au serveur
	DevIOReqSend(sDevIoIC.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);
}

void readTrameSms(int car)
{
_DEVIO_STATUS sDevioStatus;
static long pos=0;
FILE  *file=NULL;
char pathFile[MAX_PATH], trame[1000], trameHex[MAX_PATH], carCopi[3], callAdr[MAX_PATH];
char *pchr;
BOOL quit=FALSE;
unsigned int i=0;

	memset(&sDevioStatus,0,sizeof(sDevioStatus));
	memset(pathFile,0,sizeof(pathFile));
	memset(trame,0,sizeof(trame));
	memset(trameHex,0,sizeof(trameHex));
	memset(carCopi,0,sizeof(carCopi));
	memset(callAdr,0,sizeof(callAdr));

	strcpy(pathFile,"C:\\Devel\\Bases_DevIO\\KAPTA\\KAPTA_DB_BIN\\sms.txt");

	if(car == 'S')
		pos=0;

	if( (file = fopen( pathFile, "r" )) == NULL )
	{
		DevIOAnalyserInformations(0,"Erreur lors de l'ouverture du fichier %s", pathFile);
	}
	else
	{
		if( fseek( file, pos, SEEK_SET) != 0 )
		{
			DevIOAnalyserInformations(0,"Erreur lors du positionnement du curseur du fichier %s", pathFile);
		}
		else
		{
			do
			{
				if( fgets(trame, sizeof(trame), file) != 0 )
				{
					if( (pos = ftell(file)) == -1 )
					{
						DevIOAnalyserInformations(0,"Erreur lors de l'obtention de la position du fichier %s", pathFile);
						quit=TRUE;
					}
					if( trame[0] == ';' )
					{
						quit=FALSE;
					}
					else
					{
						quit=FALSE; // Lire plusieurs lignes de sms
						sDevioStatus.usChannel = DEVIO_OK;
						sDevioStatus.usChannelInterface = DEVIO_OK;
						
						//call Adr
						pchr=strchr(trame,':');
						if(pchr != NULL)
						{
							strncpy(callAdr,trame,(size_t)(pchr-trame));
							strncpy(trame, &trame[(pchr-trame)+1],strlen(pchr));
						}

						for(i=0; i!=strlen(trame)/2; ++i)
						{
							strncpy(carCopi,&trame[i*2],2);
							sscanf(carCopi,"%hhx",&trameHex[i]);
						}

						DevIOLnkEvent(sDevIoIC.psIncomingCallDestination->aucEquipmentInterface[0], // l'interface IESMS
							sDevIoIC.sChannelSetup.sChannel.aucAddress,	// canal
							callAdr,
							i,
							trameHex,// données
							0L, // flag control
							sDevioStatus);
					}
				}
				else
					quit=TRUE;
			}while(!quit);
		}
		fclose(file);
	}
}

DWORD WINAPI ThreadReceive(LPVOID unused)
{
INT		iNbCar =0;
INT iTouche;
_DEVIO_STATUS sDevioStatus;

	// se placer en attente de réception d'octets
	do{
		// Fonction bloquante de reception
		//
		// afficher les temps entre réception et émission
		DevIOAnalyserTiming(sDevIoIC.aucChannelAddress,DEVIO_UNSIGNIFIANT_S);

		iTouche = DevIOAnalyserGetKey();

		if(iTouche != DEVIO_UNSIGNIFIANT)
		{
			if(!sDevIoIC.bCnx)
			{
				switch(iTouche)
				{
				case 'C':
				case 'c':
					//  Simulation d'une connexion entrante
					sDevIoIC.sCnx.sChannel = sDevIoIC.sChannelSetup.sChannel;
					sDevIoIC.sCnx.sChannelInterface = sDevIoIC.sChannelSetup.sChannelInterface;

					if(DevIOUnsollicitedCnxAlloc(&sDevIoIC.sCnx,&sDevIoIC.usIdCnx) )
					{
						// on signale de  l'activité pour relancer les DELAI de SURVEILLANCE
						DevIOChannelActivitySuccess(sDevIoIC.aucChannelAddress,DEVIO_UNSIGNIFIANT_S);

						sDevIoIC.bCnx = TRUE ;
						sDevIoIC.bUnsollicitedCnx = TRUE ;
						
						DevIONULLNotifyStatus(DEVIO_RING_INDICATION);
						DevIONULLNotifyStatus(DEVIO_INCOMING_CALL);

						memset(&sDevioStatus,0,sizeof(sDevioStatus));

						sDevioStatus.usChannel = DEVIO_INCOMING_CALL;

						if(sDevIoIC.psIncomingCallDestination)
						{
/*
							CHAR aucVisoGyrData[100];
//							sprintf(aucVisoGyrData,"*ES085 3 05 100 ES085 3 05 100&");
//											   //   0123456789012345678901234567890
//											   //			  1  		2         3

							aucVisoGyrData[0] = (CHAR)0x01;
							aucVisoGyrData[1] = (CHAR)0x45;
							aucVisoGyrData[2] = (CHAR)0xc1;
							aucVisoGyrData[3] = (CHAR)0xd3;
*/
							DevIOAnalyserInformations(0,"Unsollicited Connection for destination (%s)   ",
								sDevIoIC.psIncomingCallDestination->aucEquipmentInterface[0]);

							strcpy(sDevIoIC.aucEquipmentInterface,
									sDevIoIC.psIncomingCallDestination->aucEquipmentInterface[0]);
							strcpy(sDevIoIC.aucChannelAddress,sDevIoIC.sChannelSetup.sChannel.aucAddress);

							DevIOLnkEvent(sDevIoIC.psIncomingCallDestination->aucEquipmentInterface[0], // la première interface IE
								sDevIoIC.sChannelSetup.sChannel.aucAddress,	// canal
								"",//sDevIoIC.sCnx.aucEquipmentCallAddress,	// adresse equipement : néante car appel entrant
								0,
								NULL,// pas de données
								0L, // flag control
								sDevioStatus);

							Sleep(2000);

							sDevioStatus.usChannel = DEVIO_OK;
/*
							DevIOLnkEvent(sDevIoIC.psIncomingCallDestination->aucEquipmentInterface[0], // la première interface IE
								sDevIoIC.sChannelSetup.sChannel.aucAddress,	// canal
								sDevIoIC.sCnx.aucEquipmentCallAddress,	// adresse equipement : néante car appel entrant
								//visogyr  : 31,
								4, // TBC
								aucVisoGyrData,// pas de données
								0L, // flag control
								sDevioStatus);
*/
							



						}
						else
						{
							DevIOAnalyserInformations(0,"Unsollicited Connection !	No destination (IE?)   ");
						}
					}
					break;

				case 's':
				case 'S':
					readTrameSms(iTouche);
					break;
				}
			}
			else
			{
				switch(iTouche)
				{
				case 'D':
				case 'd':
					if(sDevIoIC.bCnx )
					{
						if(DevIOCnxFree(&sDevIoIC.sCnx,sDevIoIC.usIdCnx))
						{
							sDevIoIC.bCnx = FALSE ;
							sDevIoIC.bUnsollicitedCnx = FALSE ;

							DevIOAnalyserInformations(0,"Unsollicited Disconnect <%s> <%s> @Eq<%s> on <%s> => Wait Connection                  ",
															sDevIoIC.sCnx.aucEquipmentName,
															sDevIoIC.sCnx.aucEquipmentCallAddress,
															sDevIoIC.sCnx.aucEquipmentAddress,
															sDevIoIC.sCnx.sChannel.aucAddress);

							// Status de traitement
							sDevIoIC.sCnx.sHeader.sStatus.usBoard = DEVIO_OK;
							sDevIoIC.sCnx.sHeader.sStatus.usChannelInterface = DEVIO_OK;

							sDevIoIC.sCnx.sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;

							// repli par défaut
							DevIOAnalyserSetup(sDevIoIC.sChannelSetup.sChannelParameters);

							// prévenir l'interface IE "connectée"
							memset(&sDevioStatus,0,sizeof(sDevioStatus));
							sDevioStatus.usChannel = DEVIO_DISCONNECTION ;

							DevIOLnkEvent(sDevIoIC.aucEquipmentInterface, // la première interface IE
									sDevIoIC.sChannelSetup.sChannel.aucAddress,	// canal
									sDevIoIC.sCnx.aucEquipmentCallAddress,	// adresse equipement : néante car appel entrant
									0,
									NULL,// pas de données
									0L, // flag control
									sDevioStatus);

							strcpy(sDevIoIC.sCnx.aucEquipmentCallAddress,"");
						}
					}
					break;
				}


/*
				DevIOAnalyserLines(DEVIO_ANALYSER_RECEIVE,auchDataReceive,
										(USHORT)iNbCar,
										sDevIoIC.bDtr,
										sDevIoIC.bDsr,
										sDevIoIC.bRing,
										sDevIoIC.Cd,
										sDevIoIC.Rts,
										sDevIoIC.Cts);

					// copier les caractères  reçus dans un buffer global : 
					// la trame arrive de manière asynchrone donc peut ne pas être complète 
					// en un seul appel : c'est le PB du protocole

					sDevIOStatus.usChannel = DEVIO_OK;
					sDevIOStatus.usChannelInterface = DEVIO_OK; // le programme fonctionne !!

					//Envoi de la requête de retour à l'interface equipement
					usErreur = DevIOLnkEvent(sDevIoIC.aucEquipmentInterface,
											sDevIoIC.aucChannelAddress,
											(ULONG)iNbCar,
											auchDataReceive,
											0L, // ulFlagControl : non utilisé
											sDevIOStatus);
*/
			}

			switch(iTouche)
			{
			case 'E':
			case 'e':
				// FLIP/FLOP mode échec... pour les connections....
				sDevIoIC.bModeEchec = !sDevIoIC.bModeEchec ;
				if(sDevIoIC.bModeEchec)
					DevIOAnalyserMsg("Error Connection Simulation ");
				else
					DevIOAnalyserMsg("      Connection Simulation ");
				break;

			case 'W':
			case 'w':
				sDevIoIC.bModeWait = !sDevIoIC.bModeWait ;
				break;
			}

		}
		Sleep(500);


	}while(TRUE);

	return 0;
}

USHORT	DevIoICInitialisation( PDEVIO_SRV_INIT_INTERFACE_CHANNEL pChannelInit, BOOL bLog )
{
USHORT	usErreur = DEVIO_OK;
DWORD	dwThreadID;	// ID du thread .
USHORT usCmpCar =0 ;
UCHAR   auchPathSimul[MAX_PATH+1];

	sDevIoIC.hThread = 	DevIOCreateThread(NULL,
									0, 
									ThreadReceive,
									NULL, // paramètres du thread
									0,&dwThreadID);


	// initialisation des statuts en retour
	pChannelInit->sHeader.sStatus.usBoard = DEVIO_OK;

	if(sDevIoIC.hThread)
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
	
	strcpy(sDevIoIC.aucChannelInterface,pChannelInit->sChannelInterface.sHeader.aucName);
	strcpy(sDevIoIC.aucDataBase,pChannelInit->pszDataBase);

	// init de la requête de connexion / déconnexion utilisée pour le non solicité..
	strcpy(sDevIoIC.sCnx.aucEquipmentAddress,"");
	strcpy(sDevIoIC.sCnx.aucEquipmentCallAddress,"");
	sDevIoIC.sCnx.sChannel = pChannelInit->sChannel;
	sDevIoIC.sCnx.sChannelInterface = pChannelInit->sChannelInterface ;

	sDevIoIC.sCnx.sChannelParameters = pChannelInit->sChannelParameters;
	
	// initialiser le chemin des log sous le répertoire de la base...
	DevIOAnalyserSetLogPath(DevIOSetGetLogPathFromDataBase(sDevIoIC.sChannelSetup.pszDataBase));
	// init de l'analyseur
	DevIOAnalyserSetup(sDevIoIC.sChannelSetup.sChannelParameters);

	if(sDevIoIC.bSimul)
	{
		// chemin de la base + ../simul => chemin du répertoire de simulation
		//
		strcpy(auchPathSimul,sDevIoIC.aucDataBase);

		for(usCmpCar = (USHORT)strlen(auchPathSimul) ; usCmpCar > 0 ; usCmpCar--)
		{
			if(auchPathSimul[usCmpCar] == '\\')
			{
				auchPathSimul[usCmpCar] = 0 ; // enlever le chemin des binaires.
				break;
			}
		}

		sprintf(sDevIoIC.auchPathFileSimul,"%s\\simul\\%s.txt",auchPathSimul,sDevIoIC.aucName);
	}

	if (bLog)
		DevIOAnalyserLogOpen(DevIOSetGetLogPathFromDataBase(pChannelInit->pszDataBase),TRUE);

	DevIOAnalyserInformations(2,"Simul=<%s>  Disturb=%u",
						sDevIoIC.auchPathFileSimul,sDevIoIC.iDisturbCycle);

return(usErreur);
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICNULL									*
*	 Nom Fonction			: DevIONULLConnection					        *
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
USHORT	DevIoICConnection( PDEVIO_SRV_CNX pCnx )
{
USHORT			usErreur = DEVIO_OK;

	// Réserver un contexte de connexion (TIMER TEMPS ENVELOPPE ET INACTIVITE)
	if(DevIOCnxAlloc(pCnx,&sDevIoIC.usIdCnx))
	{
		sDevIoIC.bCnx = TRUE ;
		sDevIoIC.bUnsollicitedCnx = FALSE ;

		// Indiquer de l'activité sur cette connexion : les TIMER s'enclenchent
		DevIOCnxSuccess(pCnx,sDevIoIC.usIdCnx,NULL);

		// Récupértion du nom de l'interface equipement avec laquelle il faut communiquer
		strcpy(sDevIoIC.aucEquipmentInterface, pCnx->aucEquipmentInterfaceName);
		// Récupértion du nom du canal connecté
		strcpy(sDevIoIC.aucChannelAddress, pCnx->sChannel.aucAddress);

		strcpy(sDevIoIC.sCnx.aucEquipmentCallAddress,pCnx->aucEquipmentCallAddress);

		// Récupération de la requête de connexion
		sDevIoIC.sCnx = *pCnx;


		// Status de traitement
		pCnx->sHeader.sStatus.usBoard = DEVIO_OK;
		pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;

		if(!sDevIoIC.bModeEchec)
		{
			DevIOAnalyserInformations(0,"Connect <%s> @Call<%s> @Eq<%s> on <%s> WAIT=%c               ",
									pCnx->aucEquipmentName,
									pCnx->aucEquipmentCallAddress,
									pCnx->aucEquipmentAddress,
									pCnx->sChannel.aucAddress,
									((sDevIoIC.bModeWait == TRUE) ? 'O':'N') );

			DevIONULLNotifyStatus(DEVIO_PROCEEDING);

			if(sDevIoIC.bModeWait)
				Sleep(sDevIoIC.ulWaitTime);

			DevIONULLNotifyStatus(DEVIO_DIAL_TONE);

			// adopter les paramètres de la connexion courante
			DevIOAnalyserSetup(pCnx->sChannelParameters);

			pCnx->sHeader.sStatus.usEquipment = pCnx->sHeader.sStatus.usChannel = DEVIO_CONNECTION ;
		}
		else
		{
			// adopter les paramètres de la connexion courante
			DevIOAnalyserSetup(pCnx->sChannelParameters);

			DevIOAnalyserInformations(0,"Connect <%s> @Call<%s> @Eq<%s> on <%s> WAIT=%c               ",
									pCnx->aucEquipmentName,
									pCnx->aucEquipmentCallAddress,
									pCnx->aucEquipmentAddress,
									pCnx->sChannel.aucAddress,
									((sDevIoIC.bModeWait == TRUE) ? 'O':'N') );

			if(sDevIoIC.bModeWait)
				Sleep(sDevIoIC.ulWaitTime);

			DevIOAnalyserInformations(0,"Error Connect <%s> @Call<%s> @Eq<%s> on <%s>  NO_CARRIER !!       ",
									pCnx->aucEquipmentName,
									pCnx->aucEquipmentCallAddress,
									pCnx->aucEquipmentAddress,
									pCnx->sChannel.aucAddress);

			DevIONULLNotifyStatus(DEVIO_NO_ANSWER);

			pCnx->sHeader.sStatus.usEquipment = pCnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION ;
			// libérer le contexte..
			DevIOCnxFree(pCnx,sDevIoIC.usIdCnx);

			// repli par défaut
			DevIOAnalyserSetup(sDevIoIC.sChannelSetup.sChannelParameters);
		}
	}
	else
	{
		// pas de contexte de connexion dispo 
		pCnx->sHeader.sStatus.usChannel = DEVIO_NOT_AVAILABLE;
		DevIOAnalyserInformations(1,"Not available for <%s> <%s> @Eq<%s> on <%s>                    ",
										pCnx->aucEquipmentName,
										pCnx->aucEquipmentCallAddress,
										pCnx->aucEquipmentAddress,
										pCnx->sChannel.aucAddress);

	}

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
USHORT usErreur = DEVIO_OK;
_DEVIO_STATUS sDevioStatus;

	// libérer le conacTexte de cette connexion
	if(DevIOCnxFree(pDcnx,sDevIoIC.usIdCnx))
	{
		if(usRid == DEVIO_RID_UNSOLLICITED_DISCONNECTION)
		{
			// prévenir l'interface IE "connectée"
			memset(&sDevioStatus,0,sizeof(sDevioStatus));
			sDevioStatus.usChannel = DEVIO_DISCONNECTION ;

			DevIOLnkEvent(sDevIoIC.aucEquipmentInterface, // la première interface IE
					sDevIoIC.sChannelSetup.sChannel.aucAddress,	// canal
					sDevIoIC.sCnx.aucEquipmentCallAddress,	// adresse equipement : néante car appel entrant
					0,
					NULL,// pas de données
					0L, // flag control
					sDevioStatus);
		}

		sDevIoIC.bCnx = FALSE ;
		sDevIoIC.bUnsollicitedCnx = FALSE ;

		DevIOAnalyserInformations(0,"Disconnect <%s> <%s> @Eq<%s> on <%s> => Wait connection             ",
										pDcnx->aucEquipmentName,
										pDcnx->aucEquipmentCallAddress,
										pDcnx->aucEquipmentAddress,
										pDcnx->sChannel.aucAddress);

		// Status de traitement
		pDcnx->sHeader.sStatus.usBoard = DEVIO_OK;
		pDcnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;

		pDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;

		strcpy(sDevIoIC.sCnx.aucEquipmentCallAddress,"");

		// repli par défaut
		DevIOAnalyserSetup(sDevIoIC.sChannelSetup.sChannelParameters);
	}
	else
	{
		DevIOAnalyserInformations(1,"Disconnect Error <%s> <%s> @Eq<%s> on <%s> => Wait connection                   ",
										pDcnx->aucEquipmentName,
										pDcnx->aucEquipmentCallAddress,
										pDcnx->aucEquipmentAddress,
										pDcnx->sChannel.aucAddress);

		// Status de traitement
		pDcnx->sHeader.sStatus.usBoard = DEVIO_OK;
		pDcnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;

		pDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
				
	}

return(usErreur);
}

BOOL compareFrame( const char *model, const char *data )
{
	BOOL res = TRUE;
	const char *p1 = model,
			   *p2 = data;
	if ( strchr( model, '_' ) )
		res = TRUE;

	while ( *p1 != 0 && *p2 != 0 )
	{
		if ( *p1 != *p2 && *p1 != '_' )
		{
			res = FALSE;
			break;
		}

		p1++;
		p2++;
	}
	return res;
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICNULL									*
*	 Nom Fonction			: DevIoICSend									*
*																			*
*****************************************************************************
*																			*
*	 Description  :	Permet d'écrire un flux d''octets vers un ports socket  *
*	
* La demande précise le CANAL  à utiliser. Dans le cas de NULL, il n'y
* a pas de réel canal. En RS232 ou sur un modem, les équipements ont une 
* adresse de connexion (le num de téléphone par exemple) et plusieurs 
* équipement sont joints via un meme canal.
*
*
*	Canal 1 
*	= Port NULL+(Rs485,RS422..)-----------------------------------------
*	@Canal = COMx					|		|			|
*								  EQ1		EQ2			EQ3 
*								  (pas d'@ de connexion)
*
*
*	Canal 1 
*	= Port NULL + (MODEM) .. ... (MODEM)----------------------------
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
USHORT  usErreur = DEVIO_OK;
INT     iNbBytes;
BOOL	bFindLineSimul=  FALSE;
static BYTE	abyLineSimul[MAX_BYTE_LINE_SIMUL+1];
BYTE	abyFrameSendAscii[MAX_BYTE_LINE_SIMUL+1];
BYTE	abyFrameReceiveHexa[MAX_BYTE_LINE_SIMUL+1];
PCHAR   pcLine,pcTag;
_DEVIO_STATUS sDevIOStatus;
USHORT usCmp;
static FILE *hFileSimul = 0;
BYTE byByte;
ULONG ulLenPDU;
USHORT usCRC;
BOOL bFind=FALSE;
BYTE abyDisturbFrame[MAX_BYTE_DISTURB+1];
USHORT usDisturbNumberOfByte,usTypeDisturb;
USHORT usCmpLineSeq;
static BOOL bReUseBuffer = FALSE;

	if(sDevIoIC.bCnx)
	{
		// l'interface canal indique qu'il y a de l'activité sur le canal
		// on précise le canal ou son ID de connexion si connu. dans notre cas, on ne travaille
		// qu'avec l'adresse canal.
		DevIOChannelActivitySuccess(pSend->aucChannelAddress,DEVIO_UNSIGNIFIANT_S);

		DevIOAnalyserLines(DEVIO_ANALYSER_SEND,pSend->abyFrame,
								(USHORT)pSend->ulNumberOfByte,
								sDevIoIC.bDtr,
								sDevIoIC.bDsr,
								sDevIoIC.bRing,
								sDevIoIC.Cd,
								sDevIoIC.Rts,
								sDevIoIC.Cts);

		// afficher les temps entre réception et émission
		DevIOAnalyserTiming(sDevIoIC.aucChannelAddress,DEVIO_UNSIGNIFIANT_S);

		iNbBytes = 0  ;
		pSend->sStatus.usChannel = DEVIO_CONNECTION;
	}
	else
	{
		iNbBytes = pSend->ulNumberOfByteSend  ;
		pSend->sStatus.usChannel = DEVIO_DISCONNECTION;
	}

	// l'IE veut un ack de l'émission
	if(usRid = DEVIO_RID_SEND_WITH_ACK)
	{
		// compléter les statuts
		pSend->sStatus.usChannelInterface = DEVIO_OK;

		// compléter le nombre de caractères émis réellement.
		//
		pSend->ulNumberOfByteSend = (ULONG)iNbBytes ;
	}

	if(sDevIoIC.bSimul)
	{
		// on répercute l'adresse d'appel de l'équipement (qui est donné à l'émission)...
		strcpy(sDevIoIC.sCnx.aucEquipmentCallAddress,pSend->aucEquipmentCallAddress);

		// se mettre au début du fichier
		//
		if ( hFileSimul == 0 )
			hFileSimul = fopen(sDevIoIC.auchPathFileSimul,"r+t" );

		if(hFileSimul)
		{
			usCmpLineSeq = 0 ;

			if(sDevIoIC.bSequentiel)
			{
				while(usCmpLineSeq++ < sDevIoIC.usCourantLine)
					pcLine = fgets(abyLineSimul,MAX_BYTE_LINE_SIMUL,hFileSimul);
			}

			do {
				pcLine = abyLineSimul;
				if ( !bReUseBuffer )
					pcLine = fgets(abyLineSimul,MAX_BYTE_LINE_SIMUL,hFileSimul);
				else
					bReUseBuffer = FALSE;

				if(pcLine)
				{
					sDevIoIC.usCourantLine +=1 ;

					pcTag = strstr(abyLineSimul,TAG_GOTO);

					if(pcTag)
					{
						sDevIoIC.usCourantLine = atoi(pcTag);
						bFind = TRUE ;
					}
					else
					{
						pcTag = strstr(abyLineSimul,TAG_CHECKSUM);

						if(pcTag)
						{
							// RAZ des  flag CRC
							if(pcTag = strstr(abyLineSimul,"TRSII"))
							{
								sDevIoIC.usTypeCRC = CHECKSUM_TRSII;
							}
							else if(pcTag = strstr(abyLineSimul,"MODBUS"))
							{
								sDevIoIC.usTypeCRC = CHECKSUM_MODBUS;
							}
						}

						pcTag = strstr(abyLineSimul,TAG_SEND);

						if(pcTag)
						{
							// les trames sont en HEXA => convertion HEXA -> ASCII pour comparaison au
							// fichier de simul qui est en HEXA (ASCII sur 2 caractères)
							for(usCmp = 0 ; usCmp < pSend->ulNumberOfByte ; usCmp++)
							{
								sprintf(&abyFrameSendAscii[usCmp*2],"%02x",pSend->abyFrame[usCmp]);
							}

							bFind = FALSE ;

							if((sDevIoIC.usTypeCRC == CHECKSUM_MODBUS) && (_strnicmp(&pcLine[strlen(TAG_SEND)],
										abyFrameSendAscii,strlen(abyFrameSendAscii)-2) == 0 ))
							{
								// EN modbus, on ne tient pas compte du CRC..
								bFind = TRUE ;
							}
							else if((sDevIoIC.usTypeCRC == CHECKSUM_TRSII) && (_strnicmp(&pcLine[strlen(TAG_SEND)],
										abyFrameSendAscii,strlen(abyFrameSendAscii)-4) == 0 ))
							{
								bFind = TRUE ;
							}
							else if( compareFrame(&pcLine[strlen(TAG_SEND)],abyFrameSendAscii) )
							{
								bFind = TRUE ;
							}
					
							
							if(bFind)
							{
								// c'est notre trame émise
								while (!feof(hFileSimul))
								{
									// on extrait la trame reçue qui est à la ligne suivante
									pcLine = fgets(abyLineSimul,MAX_BYTE_LINE_SIMUL,hFileSimul);
									pcTag = strstr(abyLineSimul,TAG_RECEIVE);
									if ( pcTag == 0 )
									{
										if ( strstr(abyLineSimul,TAG_SEND) )
										{
											bReUseBuffer = TRUE;
										}
										break;
									}

									memset(&sDevIOStatus,0,sizeof(sDevIOStatus) );

									for(usCmp = 0 ; usCmp < ((strlen(abyLineSimul)-strlen(TAG_RECEIVE)/2)) ; usCmp++)
									{
										byByte = abyLineSimul[strlen(TAG_RECEIVE)+(usCmp*2)+2];
										abyLineSimul[strlen(TAG_RECEIVE)+(usCmp*2)+2] = 0 ;
										sscanf(&abyLineSimul[strlen(TAG_RECEIVE)+(usCmp*2)],"%hhx",&abyFrameReceiveHexa[usCmp]);
										abyLineSimul[strlen(TAG_RECEIVE)+(usCmp*2)+2] = byByte;
									}

									ulLenPDU = (ULONG)(strlen(abyLineSimul)-strlen(TAG_RECEIVE))/2;

									if(sDevIoIC.usTypeCRC == CHECKSUM_MODBUS)
									{
										// les trames sont des trames MODBUS avec CRC à calculer..
										// 
										usCRC= ModbusCRC16(abyFrameReceiveHexa, (USHORT)ulLenPDU) ;

										abyFrameReceiveHexa[ulLenPDU] = usCRC % 256 ;
										abyFrameReceiveHexa[ulLenPDU+1] = usCRC / 256 ;
										ulLenPDU += 2 ;
									}
									if(sDevIoIC.usTypeCRC == CHECKSUM_TRSII)
									{
										BYTE byWitCRC;
										byWitCRC = WITCalculChecksum((USHORT) (ulLenPDU-2),abyFrameReceiveHexa);
										abyFrameReceiveHexa[ulLenPDU-2] = byWitCRC;
									}
									
									sDevIoIC.iNbReceive += 1 ; // une reception en plus simulée
									
									Sleep(100);
									
									if(sDevIoIC.iDisturbCycle && (sDevIoIC.iNbReceive % sDevIoIC.iDisturbCycle == 0))	
									{
										// on secoue un peu..
										usTypeDisturb = DevIOPDUDisorder(
											(USHORT)ulLenPDU,
											abyFrameReceiveHexa,MAX_BYTE_DISTURB,
											&usDisturbNumberOfByte,abyDisturbFrame);

										DevIOAnalyserLines(DEVIO_ANALYSER_RECEIVE_ERROR,abyDisturbFrame,
															(USHORT)usDisturbNumberOfByte,
															sDevIoIC.bDtr,
															sDevIoIC.bDsr,
															sDevIoIC.bRing,
															sDevIoIC.Cd,
															sDevIoIC.Rts,
															sDevIoIC.Cts);

									}
									else
									{
										// pas de perturbation !! 
										memcpy(abyDisturbFrame,abyFrameReceiveHexa,ulLenPDU);
										usDisturbNumberOfByte = (USHORT)ulLenPDU ;

										DevIOAnalyserLines(DEVIO_ANALYSER_RECEIVE,abyDisturbFrame,
															(USHORT)usDisturbNumberOfByte,
															sDevIoIC.bDtr,
															sDevIoIC.bDsr,
															sDevIoIC.bRing,
															sDevIoIC.Cd,
															sDevIoIC.Rts,
															sDevIoIC.Cts);

									}

									//Envoi de la requête de retour à l'interface equipement
									usErreur = DevIOLnkEvent(sDevIoIC.aucEquipmentInterface,
															sDevIoIC.aucChannelAddress,
															sDevIoIC.sCnx.aucEquipmentCallAddress,
															usDisturbNumberOfByte,
															abyDisturbFrame,
															0L, // ulFlagControl : non utilisé
															sDevIOStatus);	
								}
							}
						}
					}
				}

			} while( pcLine && !bFind );
		
			if ( feof( hFileSimul ) )
			{
				fclose(hFileSimul);
				hFileSimul = 0;
			}
		}
		else
		{
			DevIOAnalyserInformations(2,"Error Simul=<%s>",sDevIoIC.auchPathFileSimul);
		}
	}
	else
	{
		DevIOAnalyserInformations(2,"No Simulation options...");
	}

return(usErreur);
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIONULL									*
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
VOID main(INT iArgc,CHAR *Argv[] )
{
	__try
	{
		INT		iCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.
		USHORT	 usAnalyseurLigne = FALSE ; 
		USHORT usTestErreur = 0;
		UCHAR  auchAnalyseur[80];
		UCHAR  auchModeAnalyseur[80];
		BOOL bLog = FALSE;
		
		// pour la simulation
		sDevIoIC.usNbMaxConnect=1;		// par défaut 1 connexions à la fois
		sDevIoIC.bAscii = TRUE ;			
		sDevIoIC.bModeWait = TRUE ;		// par défaut, simulation d'attente de connexion (FLIP/FLOP avec touche W)
		sDevIoIC.ulWaitTime = 5000;		

		strcpy(auchModeAnalyseur,DEVIO_ANALYSER_TXRX); // précise le mode ligne Tx Rx par défaut	

		// l'interface est lancée par le serveur DevIO 
		// elle reçoit un ensemble d'arguments prédéfinis et un ensemble d'arguments libres
		// renseignés ans DevIO Studio
		while(iCmp < iArgc)
		{
			if(_stricmp(Argv[iCmp],"-SERVER")==0)
			{
				// les interfaces canaux reçoivent en argument le nom du serveur DEVIO
				// Ce nom doit être mémorisé. car il peut être dynamique (plusieurs serveurs
				// dur une même machine.
				strcpy(sDevIoIC.aucServerName,Argv[iCmp+1]);

			}

			if(_stricmp(Argv[iCmp],"-NAME")==0)
			{
				// les interfaces canaux reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoIC.aucName,Argv[iCmp+1]);

				// il faut s'enregistrer dans DEVIO. fonction du KIT
				usError = DevIOOpen(sDevIoIC.aucName,sDevIoIC.aucServerName);
				iCmp += 1 ;
			}

			if(_stricmp(Argv[iCmp],"-HANDLE")==0)
			{
				// les canaux reçoivent en argument leur handle, pour information
				// Le HANDLE est lisible dans le fichier "Dictionnary.txt", généré sous le 
				// répertoire des binaires de la base.
				// Mémorisation facultative
				sDevIoIC.hHandle=atoi(Argv[iCmp+1]);
				iCmp += 1 ;
			}

			if(_stricmp(Argv[iCmp],"-WAIT")==0)
			{
				sDevIoIC.ulWaitTime = atoi(Argv[iCmp+1]);
				iCmp += 1 ;
			}


			if(_stricmp(Argv[iCmp],"-NUMBER")==0)
			{
				// les canaux reçoivent en argument leur indexe dans le type 
				// DEVIO_CHANNEL. Pour information: mémorisation facultative
				iCmp += 1 ;
			}

			if(_stricmp(Argv[iCmp],"-ASCII")==0)
			{
				// L'interface chanal peut supportée N connexions simultanées (pour le FUTUR, DEVIO
				// n'exploite pas cette possibilité actuellement...)
				sDevIoIC.bAscii = TRUE;
			}

			if(_stricmp(Argv[iCmp],"-HEXA")==0)
			{
				// L'interface chanal peut supportée N connexions simultanées (pour le FUTUR, DEVIO
				// n'exploite pas cette possibilité actuellement...)
				sDevIoIC.bAscii = FALSE;
			}

			if(_stricmp(Argv[iCmp],"-SEQ")==0)
			{
				// L'interface chanal peut supportée N connexions simultanées (pour le FUTUR, DEVIO
				// n'exploite pas cette possibilité actuellement...)
				sDevIoIC.bSequentiel = TRUE;
			}

			if(_stricmp(Argv[iCmp],"-LOG")==0)
			{
				bLog = TRUE;
			}


			if(_stricmp(Argv[iCmp],"-SIMUL")==0)
			{
				// L'interface chanal peut réaliser une simulation "simple" : elle utilise un fichier texte
				// de même nom que son nom d'interface introduit dans DevIO, localisé sous  le "répertoire de la base" 
				// obtenu à l'INIT et
				// compare les émissions avec les trames émises : aux trames émises sont associées des trames "reçues"
				// l'interface retourne ces dernières à L'IE..
				sDevIoIC.bSimul = TRUE;
			}

			if(_stricmp(Argv[iCmp],"-ERROR")==0)
			{
				sDevIoIC.bModeEchec = TRUE;
			}

			if(_stricmp(Argv[iCmp],"-MODBUS")==0)
			{
				// L'interface chanal peut réaliser une simulation "simple" : elle utilise un fichier texte
				// de même nom que son nom d'interface introduit dans DevIO, localisé sous  le "répertoire de la base" 
				// obtenu à l'INIT et
				// compare les émissions avec les trames émises : aux trames émises sont associées des trames "reçues"
				// l'interface retourne ces dernières à L'IE..
				sDevIoIC.usTypeCRC = CHECKSUM_MODBUS;
			}
			if((_stricmp(Argv[iCmp],"-WIT")==0) ||
				(_stricmp(Argv[iCmp],"-TRSII")==0))
			{
				// L'interface chanal peut réaliser une simulation "simple" : elle utilise un fichier texte
				// de même nom que son nom d'interface introduit dans DevIO, localisé sous  le "répertoire de la base" 
				// obtenu à l'INIT et
				// compare les émissions avec les trames émises : aux trames émises sont associées des trames "reçues"
				// l'interface retourne ces dernières à L'IE..
				sDevIoIC.usTypeCRC = CHECKSUM_TRSII;
			}

			if(_stricmp(Argv[iCmp],"-DISTURB")==0)
			{
				// L'interface chanal peut réaliser une simulation "simple" : elle utilise un fichier texte
				// de même nom que son nom d'interface introduit dans DevIO, localisé sous  le "répertoire de la base" 
				// obtenu à l'INIT et
				// compare les émissions avec les trames émises : aux trames émises sont associées des trames "reçues"
				// l'interface retourne ces dernières à L'IE..
				sDevIoIC.bDisturb = TRUE;
				sDevIoIC.iDisturbCycle = atoi(Argv[iCmp+1]);
				iCmp += 1 ;
			}

		iCmp += 1 ;	
		}

		sprintf(auchAnalyseur,"%s %s %s ",sDevIoIC.aucName,
												TEXTE_CLIENT,TEXTE_VERSION	);
		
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
								DevIoICInitialisation(pRequest, bLog);
								//
								// On émet le compte rendu en retournant la requête complètée
								// Fonction du KIT
								usError = DevIOReqSend(sDevIoIC.aucServerName,
													usRid,pRequest,usLength,usPriority);
								
								// trace sur l'analyseur
								DevIOAnalyserMsg("Initialisation done...");
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);
								break;
							case DEVIO_RID_CONNECTION :
								//
								// demande de connexion du canal à un équipement distant
								DevIoICConnection(pRequest);
								//
								// On émet le compte rendu en retournant la requête complète
								// Fonction du KIT
								usError = DevIOReqSend(sDevIoIC.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);
								break;
							
							case DEVIO_RID_DISCONNECTION :
								//
								// Ddemande de déconnexion du canal à un équipement distant
								//
								DevIoICDisconnection(DEVIO_RID_DISCONNECTION, pRequest);
								//
								// On émet le compte rendu en retournant la requête complète
								// Fonction du KIT
								usError = DevIOReqSend(sDevIoIC.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);
								break ;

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
								usError = DevIOReqSend(sDevIoIC.aucServerName,
														usRid,pRequest,usLength,usPriority);
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);
								break;

							case DEVIO_RID_SEND_WITH_NO_ACK :
								//
								// Demande d'émission d'un flux d'octets. L'émission est demandée
								// sans acquittement de fin d'émision.

								// La demande provient d'une interface d'échange : il n'y pas 
								// d'acquittement du serveur DEVIO
								DevIoICSend(usRid,pRequest);
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);
								break;

							case DEVIO_RID_SEND_WITH_ACK :
								//
								// Demande d'émission d'un flux d'octets. L'émission est demandée
								// avec émision d'un acquittement en fin d'émission.

								// La demande provient d'une interface d'échange : il n'y pas 
								// d'acquittement du serveur DEVIO
								DevIoICSend(usRid,pRequest);
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);
								break;

							case DEVIO_RID_IOCTRL :
								//
								// Pour controller le canal avec différents modes de fonctionnement
								//
								// La demande provient d'une interface d'échange : il n'y pas 
								// d'acquittement du serveur DEVIO

								usError =  DevIoICIoControl(usRid,pRequest);						
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);

								break;

							case DEVIO_RID_INCOMING_CALL_DESTINATION :
								// pour le futur
								sDevIoIC.psIncomingCallDestination = 
									(PDEVIO_SRV_INCOMING_CALL_DESTINATION)pRequest;

								DevIOAnalyserMsg("Unsollicited destination <%s> ",
											sDevIoIC.psIncomingCallDestination->aucEquipmentInterface[0]);

								break;

							case DEVIO_RID_STOP :
								//
								// arret de DevIO => arrêt des interfaces
								//
								// On émet le compte rendu en retournant la requête complète
								// Fonction du KIT
								TerminateThread(sDevIoIC.hThread,0);

								usError = DevIOReqSend(sDevIoIC.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// les requêtes étant traitées séquantiellement, elles sont acquittées puis
								// libérées.
								DevIOMemFree(pRequest);
								
								usError = DEVIO_WAIT_INIT ; // pour sortir de l'attente de requêtes
								break;

							default :
								// la demande est inconnue. Anormal !!
								// on ne fait rien....
								break;
							}
						}
					}
				}

			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

			// libération des conacTexte des CONNECTION;
			DevIOCnxFreeContext();

			// on se désenregistre de DEVIO.
			DevIOClose();
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
