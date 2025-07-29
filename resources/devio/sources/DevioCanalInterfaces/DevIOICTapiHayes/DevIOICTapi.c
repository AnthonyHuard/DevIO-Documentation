/******************************************************************************/
//
// NOM DU FICHIER: DevIOICTapi.C			
//								
//   COMMENTAIRES:				
//
//	Interface Canal 
//
//	Gestion des CONNEXIONS / DECONNECTIONS de type Tapi avec possibilité de sélection d'une 
//	configuration Modem (Paneaux de configuration Windows) = Modem + Port + Commandes HAYES...
//
//	HKEY_LOCAL_MACHINE\software\microsoft\windows\currentversion\UNIMODEM\devicespecific
//	HKEY_LOCAL_MACHINE\system\CurrentControlSet\enum\root\modem
//  HKEY_LOCAL_MACHINE\system\CurrentControlSet\class\{4D36E96D-E325-11CE-BFC1-08002BE10318}
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	DevIOApi, DevIOKit, TAPI32.lib
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette - E.DECKE - 8/06/06

//	Produit déposé APP
//
/******************************************************************************/
#include <windows.h>	      
#include <tapi.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOICTapi.h"

// message indiqueant le raccrochage et la demande de libération de ressources associées 
// à l'appel...
#define DEVIO_RID_USER_LINERELEASE		DEVIO_RID_USER+1
#define DEVIO_RID_USER_CMD_LINEREOPEN	DEVIO_RID_USER+2
#define DEVIO_RID_USER_LINEDROP			DEVIO_RID_USER+3

PSZ pszVersion = " TAPI - V4.05 " ;

DEVIO_CONTEXT sDevIoContext;

#define ADD_EVEN_PARITY_MASK	0x80
#define REM_EVEN_PARITY_MASK	0x7F

static unsigned char _transcode_7_pair[128] =
{
/*               0     1     2     3     4     5     6     7 */
/*              8     9     a     b     c     d     e     f  */
/* 0x00 */	  0x00, 0x81, 0x82, 0x03, 0x84, 0x05, 0x06, 0x87,
/* 0x08 */	  0x88, 0x09, 0x0a, 0x8b, 0x0c, 0x8d, 0x8e, 0x0f,
/* 0x10 */	  0x90, 0x11, 0x12, 0x93, 0x14, 0x95, 0x96, 0x17,
/* 0x18 */	  0x18, 0x99, 0x9a, 0x1b, 0x9c, 0x1d, 0x1e, 0x9f,
/* 0x20 */	  0xa0, 0x21, 0x22, 0xa3, 0x24, 0xa5, 0xa6, 0x27,
/* 0x28 */	  0x28, 0xa9, 0xaa, 0x2b, 0xac, 0x2d, 0x2e, 0xaf,
/* 0x30 */	  0x30, 0xb1, 0xb2, 0x33, 0xb4, 0x35, 0x36, 0xb7,
/* 0x38 */	  0xb8, 0x39, 0x3a, 0xbb, 0x3c, 0xbd, 0xbe, 0x3f,
/* 0x40 */	  0xc0, 0x41, 0x42, 0xc3, 0x44, 0xc5, 0xc6, 0x47,
/* 0x48 */	  0x48, 0xc9, 0xca, 0x4b, 0xcc, 0x4d, 0x4e, 0xcf,
/* 0x50 */	  0x50, 0xd1, 0xd2, 0x53, 0xd4, 0x55, 0x56, 0xd7,
/* 0x58 */	  0xd8, 0x59, 0x5a, 0xdb, 0x5c, 0xdd, 0xde, 0x5f,
/* 0x60 */	  0x60, 0xe1, 0xe2, 0x63, 0xe4, 0x65, 0x66, 0xe7,
/* 0x68 */	  0xe8, 0x69, 0x6a, 0xeb, 0x6c, 0xed, 0xee, 0x6f,
/* 0x70 */	  0xf0, 0x71, 0x72, 0xf3, 0x74, 0xf5, 0xf6, 0x77,
/* 0x78 */	  0x78, 0xf9, 0xfa, 0x7b, 0xfc, 0x7d, 0x7e, 0xff
};


/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : Protocole Variateur MV500						*
 *	 Nom Fonction			: AddParityBit									*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description	:  Traitement de la parité de la trame                  *
 *																			*
 *																			*
 *	 Valeurs de retour :													*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 ****F2**********************************************************************/
UCHAR AddParityBit(UCHAR in)
{
	USHORT usCmp = 0;
	union _Car
	{
		UCHAR c;
		struct _bits
		{
			UCHAR bit0:1;
			UCHAR bit1:1;
			UCHAR bit2:1;
			UCHAR bit3:1;
			UCHAR bit4:1;
			UCHAR bit5:1;
			UCHAR bit6:1;
			UCHAR bit7:1;
		} b;
	} car;

	car.c = in;
	usCmp = (USHORT)car.b.bit0+(USHORT)car.b.bit1+(USHORT)car.b.bit2+(USHORT)car.b.bit3
		  + (USHORT)car.b.bit4+(USHORT)car.b.bit5+(USHORT)car.b.bit6+(USHORT)car.b.bit7;
	
	if (usCmp % 2)
		car.c |= ADD_EVEN_PARITY_MASK; 

	return car.c;
}

// Retourne le Process ID du process appelant
DWORD	DevIOGetCurrentPID ()
{
	static DWORD dwPID = 0;

	if(dwPID==0)
	{
		dwPID = GetCurrentProcessId();
	}

	return dwPID;
}

VOID DevIOTapiNotifyStatus(USHORT usStatusConnection)
{
DEVIO_SRV_STATUS sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	sSrvStatus.bHeritage = FALSE ;

	// identité de l'objet pour le serveur
	sSrvStatus.sObjectId.hObjectHandle		= sDevIoContext.sChannelInit.sChannel.sHeader.hHandle ;
	sSrvStatus.sObjectId.usObjectType	= DEVIO_CHANNEL ;
	strcpy(sSrvStatus.sObjectId.aucName,sDevIoContext.sChannelInit.sChannel.sHeader.aucName);
	strcpy( sSrvStatus.aucEquipmentCallAddress, sDevIoContext.sCnx.aucEquipmentCallAddress );
	
	sSrvStatus.sStatus.usChannel = usStatusConnection ;

	DevIOAnalyserMsg("<%s>",DevIOStatus2Text(usStatusConnection) );

	// et faire suivre au serveur
	DevIOReqSend(sDevIoContext.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);

	sDevIoContext.usLastStatus = usStatusConnection ;
}


VOID DevIoTapiPrefixeTelephonique(VOID) 
{
PCHAR pcEspace;
CHAR pszChannelParametersSave[DEVIO_LEN_PARAMETERS+1];
PSZ pszPrefixe;

	// récupérer les paramètres par défaut du canal.
	strcpy(pszChannelParametersSave,sDevIoContext.sChannelInit.sChannel.aucParameters);

	if(pszPrefixe = strstr(pszChannelParametersSave , DEVIO_CALL_PREFIXE_PARAMETERS) )
	{
		// se placer derrière la chaine <ATD
		pszPrefixe = pszPrefixe + strlen(DEVIO_CALL_PREFIXE_PARAMETERS) + 1 ;

		if((pszPrefixe < 
			&sDevIoContext.sChannelInit.sChannel.aucParameters[strlen(sDevIoContext.sChannelInit.sChannel.aucParameters)]))
		{
			while(*pszPrefixe == ' ')
				pszPrefixe += 1 ;

			// extraire les param entete de la chaine : on recherche
			// la terminaison du prefixe
			pcEspace = strtok( pszPrefixe, " ");

			if(pcEspace)
			{
				// mettre une fin de chaine
				pcEspace = 0 ;
				// sauvegarder le préfixe du canal
				strcpy(sDevIoContext.pszPrefixeTelephonique,pszPrefixe);
			}
			else
			{
				// sauvegarder le préfixe du canal, qui est plac en fin des paramètres donc avec 0 à la fin
				strcpy(sDevIoContext.pszPrefixeTelephonique,pszPrefixe);
			}
		}
	}

}


LINEDEVCAPS *DevIoTapiGetDevCaps(HLINEAPP hLineApp, DWORD dwDeviceID,
								  LPDWORD lpdwNegoceVersion)
{
LINEDEVCAPS *psLineDevCaps;
LINEEXTENSIONID sExtensionID; //identifie l'extension du Service Provider 
LONG lRet;
DWORD dwNeededSize;

    lineNegotiateAPIVersion(hLineApp, dwDeviceID,TAPI_LOW_API_VERSION,TAPI_HIGH_API_VERSION ,
                            lpdwNegoceVersion, &sExtensionID);//Permet à l'application de négocier une version API à utiliser


// ED et MM : Pb de modem non trouvé à l'initialisation.

    psLineDevCaps = (LINEDEVCAPS *)DevIOMemAlloc(sizeof(LINEDEVCAPS));  //Affecte des blocs mémoires 
//	psLineDevCaps = (LINEDEVCAPS *)DevIOMemAlloc(65535);  //Affecte des blocs mémoires 

	if(psLineDevCaps)
	{
		memset(psLineDevCaps,0,sizeof(LINEDEVCAPS));
		psLineDevCaps->dwTotalSize = sizeof(LINEDEVCAPS);

		do
		{
			// Récupérer les caractéristique si la taille de la structure est suffisante.
			lRet = lineGetDevCaps (sDevIoContext.hLineApp, 
										dwDeviceID,
										*lpdwNegoceVersion,
										0,psLineDevCaps);
			
			// Si LINEERR_STRUCTURETOOSMALL c'est qu'on n'a pas alloué assez
			// pour pouvoir recevoir la taille définitive
			if(lRet != NO_ERROR || (psLineDevCaps->dwNeededSize > psLineDevCaps->dwTotalSize) )
			{
	//			DevIOAnalyserMsg("lineGetDevCaps To short !! lRet=%lx, NeededSize=%lu, TotalSize=%lu, dwDeviceID=%lu",
	//				lRet, psLineDevCaps->dwNeededSize, psLineDevCaps->dwTotalSize, dwDeviceID);

				if ( psLineDevCaps->dwNeededSize )
				{
					dwNeededSize = psLineDevCaps->dwNeededSize;
				}
				else
				{
					dwNeededSize = psLineDevCaps->dwTotalSize * 2;
				}

				psLineDevCaps = (LINEDEVCAPS *)DevIOMemReAlloc(psLineDevCaps, dwNeededSize) ;
		
				if(psLineDevCaps)
				{
					psLineDevCaps->dwTotalSize = dwNeededSize;
					lRet = ERROR_NOT_ENOUGH_MEMORY;
				}
				else
				{
					DevIOAnalyserMsg("lineGetDevCaps To late !! %lu",dwNeededSize);
					break;
				}
			}

		}while(lRet);
	}

return psLineDevCaps;  //Retourne la valeur de l'espace mémoire disponible
}

USHORT 	DevIOTapiSetCOM(CHAR aucCom[],_DEVIO_CHANNEL_PARAMETERS sComXParameters)
{
USHORT usErreur = DEVIO_OK;
DCB    sControlBlock ;
BOOL   bSucces;
FILE	*hFileCom;

	hFileCom  =  CreateFile(aucCom,	GENERIC_READ          // Accès en lecture
								  | GENERIC_WRITE,        // Accès en écriture
									FILE_SHARE_READ       // Accès en lecture permis
								   |FILE_SHARE_WRITE,     // Accès en écriture permis
									NULL,                 // Aucun attributs
									OPEN_EXISTING,
									FILE_ATTRIBUTE_NORMAL 
								  | FILE_FLAG_OVERLAPPED, // Fichier de type
									NULL);                // OVERLAPPED  

	if(hFileCom)
	{
		// par défaut, paramètres actuels du port
		sControlBlock.DCBlength = sizeof(sControlBlock) ;		/* sizeof(DCB)                     */
		bSucces = GetCommState(hFileCom,&sControlBlock );

		if(bSucces)
		{
			// sControlBlock.Parity;          /* 0-4=None,Odd,Even,Mark,Space    */
			switch(sComXParameters.usParity)
			{
			case DEVIO_PARITY_NO	:	
				sControlBlock.Parity = NOPARITY;
				break;	
			case DEVIO_PARITY_ODD	:
				sControlBlock.Parity = ODDPARITY;
				break;	
			case DEVIO_PARITY_EVEN	:
				sControlBlock.Parity = EVENPARITY;
				break;
			case DEVIO_PARITY_MARK	:
				sControlBlock.Parity = MARKPARITY;
				break;
			case DEVIO_PARITY_SPACE	:
				sControlBlock.Parity = SPACEPARITY;
				break;
			default :
				sControlBlock.Parity = NOPARITY;
				usErreur = DEVIO_BAD_PARAMETERS ;
				break;
			}

			//sControlBlock.StopBits;			/* 0,1,2	= 1, 1.5, 2               */
			switch(sComXParameters.usStopBits)
			{
			case DEVIO_STOPBITS_1	:
				sControlBlock.StopBits = 	ONESTOPBIT;	
				break;	
			case DEVIO_STOPBITS_1_5	:
				sControlBlock.StopBits =	ONE5STOPBITS;
				break;	
			case DEVIO_STOPBITS_2	:
				sControlBlock.StopBits =	 TWOSTOPBITS;
				break;
			default :
				sControlBlock.StopBits = 	ONESTOPBIT;	
				usErreur = DEVIO_BAD_PARAMETERS ;
				break;
			}

			//@@@
			sControlBlock.BaudRate= sComXParameters.ulSpeed ;       /* Baudrate at which running       */
			//sControlBlock.BaudRate= 300 ;

			sControlBlock.fBinary = TRUE;     /* Binary Mode (skip EOF check) TOUJOURS TTRUE en WINDOWS */
			sControlBlock.fParity = TRUE;     /* Enable parity checking      ON TESTE LA PARITE    */
			sControlBlock.fOutxCtsFlow = sComXParameters.bCtsFlowControl; /* CTS handshaking on output       */
			sControlBlock.fOutxDsrFlow =  sComXParameters.bDsrFlowControl;/* DSR handshaking on output       */
    			
			switch(sComXParameters.byDtrFlowControl)	/* DTR Flow control                */
			{
			case DEVIO_DTR_CONTROL_DISABLE :
				sControlBlock.fDtrControl = DTR_CONTROL_DISABLE ;
				sDevIoContext.bDtr = FALSE ;
				break;
			case DEVIO_DTR_CONTROL_ENABLE :
				sControlBlock.fDtrControl = DTR_CONTROL_ENABLE ;
				sDevIoContext.bDtr = TRUE ;
				break;
			case DEVIO_DTR_CONTROL_HANDSHAKE :
				sControlBlock.fDtrControl = DTR_CONTROL_HANDSHAKE ;
				break;
			default:
				sControlBlock.fDtrControl = DTR_CONTROL_ENABLE ;
				sDevIoContext.bDtr = TRUE ;
				//usErreur = DEVIO_BAD_PARAMETERS ;
				break;
			}

			sControlBlock.fDsrSensitivity = sComXParameters.bDsrSensitivity; /* DSR Sensitivity              */
    
			sControlBlock.fTXContinueOnXoff = FALSE ; /* Continue TX when Xoff sent */

			sControlBlock.fOutX = sComXParameters.bOutXonXoff;       /* Enable output X-ON/X-OFF        */
			sControlBlock.fInX	= sComXParameters.bInXonXoff;      /* Enable input X-ON/X-OFF         */
    
			sControlBlock.fErrorChar = FALSE;  /* Enable Err Replacement          */
			sControlBlock.fNull = FALSE   ;       /* Enable Null stripping           */
    
			switch(sComXParameters.byRtsFlowControl) /* Rts Flow control                */
			{
			case DEVIO_RTS_CONTROL_DISABLE :
				sControlBlock.fRtsControl = RTS_CONTROL_DISABLE ;
				sDevIoContext.bRts = FALSE ;
				break;
			case DEVIO_RTS_CONTROL_ENABLE :
				sControlBlock.fRtsControl = RTS_CONTROL_ENABLE ;
				sDevIoContext.bRts = TRUE ;
				break;
			case DEVIO_RTS_CONTROL_HANDSHAKE :
				sControlBlock.fRtsControl = RTS_CONTROL_HANDSHAKE ;
				sDevIoContext.bRts = FALSE ;
				break;
			case DEVIO_RTS_CONTROL_TOGGLE :
				sControlBlock.fRtsControl = RTS_CONTROL_TOGGLE ;
				sDevIoContext.bRts = FALSE ;
				break;
			default:
				sControlBlock.fRtsControl = RTS_CONTROL_TOGGLE ;
				sDevIoContext.bRts = FALSE ;
				//usErreur = DEVIO_BAD_PARAMETERS ;
				break;
			}
   
			sControlBlock.fAbortOnError = FALSE ; /* Abort all reads and writes on Error = NO ABORT */
    
			// sControlBlock.fDummy2:17;     /* Reserved                        */
			// sControlBlock.wReserved;       /* Not currently used              */


			sControlBlock.XonLim  =  sComXParameters.usXonLimit ;        /* Transmit X-ON threshold         */
			sControlBlock.XoffLim =  sComXParameters.usXoffLimit;        /* Transmit X-OFF threshold        */
   
			sControlBlock.ByteSize = (BYTE)sComXParameters.usData ;		/* Number of bits/byte, 4-8        */

			sControlBlock.XonChar = sComXParameters.byXonChar ;      /* Tx and Rx X-ON character        */
			sControlBlock.XoffChar = sComXParameters.byXoffChar ;    /* Tx and Rx X-OFF character       */
    
			// sControlBlock.ErrorChar;       /* Error replacement char          */
			// sControlBlock.EofChar;         /* End of Input character          */
			// sControlBlock.EvtChar;         /* Received Event character        */
    
			// sControlBlock.wReserved1;      /* Fill for now.                   */

			// Affichage pour l'analyseur
			DevIOAnalyserSetup(sComXParameters);

			// programmation du pilote COMx
			if(!SetCommState(hFileCom, &sControlBlock ) )
			{
				usErreur = DEVIO_SYSTEM_ERROR ;
			
			}
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
		}

	    CloseHandle(hFileCom);
	}
	else
	{
		usErreur = DEVIO_ERROR_OPEN ;
	}


return(usErreur);
}

USHORT DevIOTapiLineOpen(UCHAR aucChannelParameters[],CHAR aucTerminator[],BOOL bCnxOut)
{
USHORT usErreur = DEVIO_OK;
LONG lRet;
DWORD dwNoExtension = 0 ; 
DWORD dwNoCallBack = 0 ;
UCHAR	aucParameters[DEVIO_LEN_PARAMETERS+1];
PUCHAR p;

	DevIOAnalyserMsg("Line Open TAPI Version %lx...",sDevIoContext.dwNegoceVersion);

	strcpy( aucParameters, aucChannelParameters );
	if ( ( p = strstr( aucParameters, DEVIO_CALL_7P_PARAMETERS ) ) != 0 )
	{
		memmove( p, p + strlen( DEVIO_CALL_7P_PARAMETERS ), strlen( p ) - strlen( DEVIO_CALL_7P_PARAMETERS ) + 1 );
		sDevIoContext.b7pair = TRUE;
	}
	else
	{
		sDevIoContext.b7pair = FALSE;
	}

	// on positionne les commandes HAYES propres à la conexion : il peut-ne pas y avoir de commandes
	// si on travaille avec le modem et son init usine par défaut...
	usErreur = DevIORegistryModemTapiSetUserInit(sDevIoContext.sSetupRegistry.achKeyIndex,
											aucParameters,aucTerminator);
	if(usErreur)
		DevIOAnalyserInformations(2,"Registry initialisation failed !!");

	if(sDevIoContext.hLine)
	{
		// la ligne est ouverte à l'initialisation pour les appels entrants...
		// on la ferme pour prendre en compte les commandes HAYES propres à la connexion
		lRet = lineClose(sDevIoContext.hLine);
		sDevIoContext.hLine = 0 ;
	}

	if(!strstr(aucParameters,DEVIO_NO_INCOMING_CALL_PARAMETERS ) || bCnxOut)
	{
		// Ouverture de la ligne avec commandes HAYES propres à la connexion
		lRet = lineOpen (sDevIoContext.hLineApp, // handle de l'application vue de TAPI
	  				 sDevIoContext.dwIDTapiDevices,// ID du pilote TAPI
								 // obtenu en initialistion de l'interface	
					 &sDevIoContext.hLine, 
								 // handle d'ouverture de ligne
					 sDevIoContext.dwNegoceVersion,  // Version négociée au Negociate
					 dwNoExtension, 
					 dwNoCallBack,
					 LINECALLPRIVILEGE_OWNER,
					 LINEMEDIAMODE_DATAMODEM, 
					 NULL) ;

		if(lRet)
		{
			usErreur = DEVIO_ERROR_OPEN ;
			sDevIoContext.bOpenError = TRUE;

			DevIOAnalyserInformations(2,"Line Open failed Error=<%lx> TAPI Version %lx !!",lRet,sDevIoContext.dwNegoceVersion);

			sDevIoContext.usStatusConnection = DEVIO_ERROR_OPEN;
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus( sDevIoContext.usStatusConnection );
		}
		else
		{
			sDevIoContext.bOpenError = FALSE;
			DevIOAnalyserMsg("Waiting Incoming Call..");
			lineSetStatusMessages( sDevIoContext.hLine, LINEDEVSTATE_RINGING, 0 );
			usErreur = DEVIO_OK ;
		}
	}
	else
	{
		sDevIoContext.bOpenError = FALSE;
		DevIOAnalyserMsg("No Incoming Call..");
		usErreur = DEVIO_OK ;		
	}

return(usErreur);
}

VOID CallBackAnalyserKey(INT iKey)
{
STARTUPINFO si;
PROCESS_INFORMATION pi;
BOOL		bRetour;
CHAR		pszTache[MAX_PATH];

	switch(iKey)
	{
	case 'F':
	case 'f':
		sprintf(pszTache,"\"%s\" %s","notepad.exe",sDevIoContext.sSetupRegistry.achLoggingPath);
		// on demande le lancement de la visu des traces dialogues modem...
		bRetour = CreateProcess(NULL,pszTache,NULL,NULL,FALSE,
											CREATE_NEW_CONSOLE,
											NULL,NULL,&si,&pi);
		break;
	}
}

// DDM 978 sur expiration du timer lancé aprés une erreur sur lineopen
// envoi d'une demande de réouverture de ligne au MAIN  
VOID LineReOpenHandlerTimerWait(USHORT usIdxTimer,PVOID   pvCtxtTimer)
{
	USHORT usDatavide=0; // juste pour compatibilité avec le traitement des messages dans le main
	DevIOReqSend(sDevIoContext.aucInternalName,DEVIO_RID_USER_CMD_LINEREOPEN,
					&usDatavide,sizeof(USHORT),	DEVIO_PRIORITY_HIGHT);
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICTapi									*
*	 Nom Fonction			: DevIOTapiInitialisation				        *
*																			*
*****************************************************************************
*																			*
*	 Description  :	Initialisation du Modem									*
*																			*
*	 Valeurs de retour : 													*
*																			*
*	 - USHORT : cette fonction retourne le status de l'interface			*
*																			*
*	 paramètres d'appel :                                                   *
*																			*
*	pChannelInit: Requete d'init envoyé par DevIO							*
*																			*
*****F1**********************************************************************/
USHORT	DevIOTapiInitialisation(BOOL	bFirst,	// première init : serveur
								PDEVIO_SRV_INIT_INTERFACE_CHANNEL pChannelInit )
{
USHORT	usErreur = DEVIO_NO_DATA; // par défaut, on signale pas de modems
DWORD   dwNumberOfTapiDevice;
INT		dwIDTapiDevices = 0;
LONG	lRet=0;
LINEINITIALIZEEXPARAMS		sInitExParams;
HANDLE	hThreadMessageTapi = NULL;
DWORD	dwThreadMessageTapi;
DWORD dwNegoceVersion;
CHAR   pszSem[MAX_PATH];
DWORD   dwNoExtension =0;
DWORD   dwNoCallBack =0;
LINEDEVCAPS		*psLineDevCaps=NULL;	// Caractéristiques du pilote TAPI (Modem ou non)
CHAR	szProcessName[MAX_PATH+1];
UCHAR  auchAnalyseur[MAX_PATH+1];

	// initialisation des statuts en retour : par défaut, pas de modems...
	pChannelInit->sHeader.sStatus.usBoard = DEVIO_OK;
	pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	pChannelInit->sHeader.sStatus.usChannel = DEVIO_NOT_FOUND;

	sDevIoContext.bScreen = pChannelInit->sChannel.bScreen;

	usErreur = DevIORegistryModemTapiGetParameters(pChannelInit->sChannel.aucAddress, 
											sDevIoContext.achRegistryModemSubKey, 
											&sDevIoContext.sSetupRegistry);
	if(bFirst && sDevIoContext.bScreen)
	{
		sprintf(auchAnalyseur,"%s %s %s ",sDevIoContext.sSetupRegistry.achAttachedTo,
										  sDevIoContext.aucInternalName,pszVersion);

		// l'analyseur ne peut être que du type TX Rx 
//ED31102007	DevIOAnalyserSet(DEVIO_ANALYSER_TXRX,pszVersion);
//ED31102007	PLus facile pour la sélection des fenetres / COM ou nom d'IE !!
		DevIOAnalyserSet(DEVIO_ANALYSER_TXRX,auchAnalyseur);
	
		// affichage ASCII ou HEXA
		if(sDevIoContext.bAscii)
		{
			DevIOAnalyserHexaAscii(DEVIO_ANALYSER_ASCII);
		}
		else
		{
			DevIOAnalyserHexaAscii(DEVIO_ANALYSER_HEXA);

		}

		// intercepter les touches claviers fenêtre analyeur
		DevIOAnalyserSetKeyHandler(CallBackAnalyserKey);

		// initialiser le chemin des log sous le répertoire de la base...
		DevIOAnalyserSetLogPath(DevIOSetGetLogPathFromDataBase(pChannelInit->pszDataBase));

		if(sDevIoContext.bLog)
			DevIOAnalyserLogOpen(DevIOSetGetLogPathFromDataBase(pChannelInit->pszDataBase),TRUE);


		DevIOAnalyserSetup(pChannelInit->sChannelParameters);
		
		// affichage des informations NOM du modem et fabricant, en fonction du port COMx
		DevIOAnalyserInformations(0,"Modem <%s> from <%s> attached to port <%s>",
							sDevIoContext.sSetupRegistry.achFriendlyName,
							sDevIoContext.sSetupRegistry.achManufacturer,
							sDevIoContext.sSetupRegistry.achAttachedTo);
		DevIOAnalyserInformations(1,"      <%s> Driver Version <%s>",
							sDevIoContext.sSetupRegistry.achDriverDesc,
							sDevIoContext.sSetupRegistry.achDriverVersion);
		DevIOAnalyserInformations(2,"      Logs path <%s>",
							sDevIoContext.sSetupRegistry.achLoggingPath);
	}
	if ( bFirst )
	{
		//DDm978 init du timer pour le retry du line open
		usErreur = DevIOTimerAlloc(LineReOpenHandlerTimerWait, // fonction appelée sur expiration
								&sDevIoContext.usIndexTimerReStartLineOpen, // numéro de timer alloué
								10,
								0);

		sDevIoContext.osLecture.hEvent = CreateEvent( NULL, TRUE, FALSE, NULL );
		sDevIoContext.osLecture.Offset = 0;
		sDevIoContext.osLecture.OffsetHigh = 0;

		sDevIoContext.osEcriture.hEvent = CreateEvent( NULL, TRUE, FALSE, NULL );
		sDevIoContext.osEcriture.Offset = 0;
		sDevIoContext.osEcriture.OffsetHigh = 0;
	}

	if(!usErreur)
	{
		if(sDevIoContext.hLineApp)
		{
			// réinit suite à une demande périodique du serveur, afin de controler et rétablir les modems PERDUS...
			// les modems ne peuvent être retrouvés que si et seulement si TOUTES LES APPLI TAPI SONT ARRETEES (et oui merci Bill.;;)
			// donc sur cet ordre, on laisse une fenêtre de  quelques secondes afin que toutes les couches TAPI non en communication puissent
			// être simultanément arrétées...
			DevIOAnalyserMsg("Survy Test..");

			lineShutdown(sDevIoContext.hLineApp);

			Sleep(5000); // fenêtre d'arrêt de l'ensemble des couches TAPI...
		}

		// Initialisation de la couche TAPI
		// Et récupération du nombre de DEVICE possibles. Attention, tous les DEVICES ne sont 
		// pas des modems
		sInitExParams.dwOptions = LINEINITIALIZEEXOPTION_USEEVENT;
		sInitExParams.dwTotalSize = sizeof(LINEINITIALIZEEXPARAMS);

		// Négociation de la version API à utiliser
		sDevIoContext.dwApiVersion =  TAPI_DEFAULT_API_VERSION;

		// Initialisation de l'application TAPI pour connaître le nombre de devices
		sprintf(szProcessName,"DevIOTapi_%x",DevIOGetCurrentPID());
		lRet = lineInitializeEx( &sDevIoContext.hLineApp,                             
								 GetModuleHandle(NULL),
								 NULL,
								 szProcessName,//"DevIOTapi",                        
								 &dwNumberOfTapiDevice,                               
								 &sDevIoContext.dwApiVersion,                       
								 &sInitExParams );
		if(lRet == NO_ERROR)
		{
			if(bFirst)
			{
				// création du sémaphore d'arbitrage entre main et thread tapi et receptin.
				sprintf(pszSem,"TAPI%x",(_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID());

				usErreur = DevIOMutexCreate(pszSem,FALSE,&sDevIoContext.hMutex);
			}
			else
				usErreur = DEVIO_OK ;

			if(!usErreur)
			{
				// mettre le mutex à "disponible"...
				DevIOMutexRelease(sDevIoContext.hMutex);

				if(bFirst)
				{
					// création du sémaphore d'arbitrage entre main et thread tapi et receptin.
					sprintf(pszSem,"TACX%x",(_DEVIO_CLIENT_HANDLE)DevIOGetCurrentPID());

					usErreur = DevIOMutexCreate(pszSem,FALSE,&sDevIoContext.hCnxSynchrone);
				}
				else
					usErreur = DEVIO_OK ;

				if(!usErreur)
				{
					// mettre le mutex à "disponible"...
					DevIOMutexRelease(sDevIoContext.hCnxSynchrone);

					// Démarage du thread de reception des messages venant de Tapi, pour l'application
					hThreadMessageTapi = DevIOCreateThread(NULL,0,TapiThreadHandlerMessage,
															NULL,0,&dwThreadMessageTapi);
        
					if(hThreadMessageTapi != NULL)
					{
						// Pour tous les DEVICE on test s'il y a des pilotes de modems
						for(dwIDTapiDevices=0;dwIDTapiDevices <(INT) dwNumberOfTapiDevice; dwIDTapiDevices++ )
						{
							dwNegoceVersion = TAPI_DEFAULT_API_VERSION ;
							// on indique les version min / max attendue. on récupère la version courante.
							lRet = lineNegotiateAPIVersion (sDevIoContext.hLineApp, // application TAPI
																dwIDTapiDevices,	// ID du DEVICE = son rang
																TAPI_LOW_API_VERSION, 
																TAPI_HIGH_API_VERSION,
																&dwNegoceVersion, // version négociée..
																&sDevIoContext.sLineExtensionID); 
							if(lRet == NO_ERROR)
							{
								// version du pilote
								sDevIoContext.dwNegoceVersion = dwNegoceVersion;

								// Récupération des capacités du Device
								psLineDevCaps = DevIoTapiGetDevCaps(sDevIoContext.hLineApp,
															dwIDTapiDevices,&dwNegoceVersion);
								
								// Capacités valides et le Device est un Modem
								if(psLineDevCaps && (psLineDevCaps->dwMediaModes & LINEMEDIAMODE_DATAMODEM) )
								{
									// c'est un modem..
									// est-ce le modem dont le nom est identique à celui associé au 
									// Port COM précisé dans l'adresse du cannal DEVIO ?

									if(_stricmp(sDevIoContext.sSetupRegistry.achFriendlyName,
											((PCHAR)(psLineDevCaps)) + psLineDevCaps->dwLineNameOffset) == 0)
									{
										// c'est notre modem

										// ok le pilote ayant ce rang dans la liste existe, et est un modem..
										pChannelInit->sHeader.sStatus.usChannel = DEVIO_OK ;

										// mémoriser l'ID du pilote TAPI asssocié à cette ligne
										sDevIoContext.dwIDTapiDevices= dwIDTapiDevices ;
										// version du pilote
										sDevIoContext.dwNegoceVersion = dwNegoceVersion;
											
										//DDM978: on arrete un eventuel retry
										DevIOTimerStop(sDevIoContext.usIndexTimerReStartLineOpen);
										// on positionne les commandes HAYES par défaut, souhaitées hors connexion..
										usErreur = DevIOTapiLineOpen(pChannelInit->sChannelParameters.aucParameters,
														sDevIoContext.sSetupRegistry.sSettings.achTerminator,
														FALSE);	// ce n'est pas une connexion sortante


										if(usErreur)
										{
											DevIOAnalyserMsg("Open Line error => error waiting Incoming Call..");
											//DDM 978 retry dans 10 s
											DevIOTimerStart(sDevIoContext.usIndexTimerReStartLineOpen,FALSE,10000);
										}
										// on ne s'octroit pas le modem par défaut...
									
									break; // on a trouvé le modem ligne que l'on doit gére

									} // else : c'est pas notre modem...
								}

								if(psLineDevCaps)
								{
									// libérer les caractéristiques de ce pilote.
									DevIOMemFree((PCHAR)psLineDevCaps);
									psLineDevCaps = NULL;
								}
							}
							else
							{
								// PB dans la négociation des versions
								// l'interface tourne toujours
								pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;
								// ce canal est estimé en erreur
								pChannelInit->sHeader.sStatus.usChannel = DEVIO_AUTHENTICATION_FAILURE ;
							}
						}
					} // else : PB lancement thread réception des messages TAPI
				
				} // else : PB création MUTEX de synchro des connexions / échecs / succès
				
			} // else : PB création MUTEX de partage des accès

			// on mémorise tous les paramètres liés au canal, à l'interface... ces derniers
			// influenceront les connexions, déconnexions, replis par défaut..
			sDevIoContext.sChannelInit = *pChannelInit;

			// extraire l'éventuel prefixe téléphonique associé au canal
			DevIoTapiPrefixeTelephonique();
		}
		else
		{
			// une erreur lors de l'ouvertire de l'application TAPI
			// de DEVICES / MODEM dans le PC => on ne peut rien faire...
			pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_ERROR_OPEN;
			pChannelInit->sHeader.sStatus.usChannel = DEVIO_ERROR_OPEN ;
			DevIOAnalyserMsg("TAPI Initialisation failed...");
		}
	}

return(usErreur);
}


HANDLE DevIOTapihCall2hPortComm(HCALL hCall)
{
HANDLE hPortComm = NULL ; // Hnadle au sens des ports COM classique de WINDOWS (CreateFile,WriteFile..)
LPVARSTRING lpDeviceID;
LONG lRet;

    lpDeviceID = malloc(sizeof(VARSTRING));

	if(lpDeviceID)
	{
	    lpDeviceID->dwTotalSize = sizeof(VARSTRING);
		
		// on obtient les infos sur la connexion
		lRet = lineGetID(0, 0, hCall, LINECALLSELECT_CALL, lpDeviceID,
				  "comm/datamodem"); //Retourne la taille de la structure de données

		if(lRet == NO_ERROR)
		{
			if (lpDeviceID->dwNeededSize > lpDeviceID->dwTotalSize) //si taille requise > taille utilisée
				{
				lpDeviceID = realloc(lpDeviceID, lpDeviceID->dwNeededSize);//allocation d'espace mémoire suffisante

				lpDeviceID->dwTotalSize = lpDeviceID->dwNeededSize;

				lRet = lineGetID(0, 0, hCall, LINECALLSELECT_CALL, lpDeviceID,
						  "comm/datamodem");  //Renvoie l'identificateur du composant correspondant à la ligne sélectionnée
				}
		
			if(lRet == NO_ERROR)
			{
				hPortComm = *((LPHANDLE)((char *)lpDeviceID + sizeof(VARSTRING)));

				free(lpDeviceID);
			}
		}
	}

return(hPortComm);
}

VOID DevIOTapiConnectionRelease(VOID)
{
	USHORT usErreur;
	DevIOAnalyserMsg(" Connection ressources release !! ");

	// Déconnexion (entrante, sortante, sur échec de connexion...
	if(sDevIoContext.hPortCom)
	{
		// libérer le port de communication virtuel
		SetEvent( sDevIoContext.osLecture.hEvent );
		PurgeComm( sDevIoContext.hPortCom, PURGE_RXABORT | PURGE_TXABORT );
		CloseHandle( sDevIoContext.hPortCom );
		sDevIoContext.hPortCom = NULL ;
	}

	// on libère la connexion si elle était établie.
	if(sDevIoContext.hCall)
	{
		// libéréer les ressources
		lineDeallocateCall(sDevIoContext.hCall);
		sDevIoContext.hCall = 0 ;

	}

	//ED le 20/12/2007:  Transmettre une demande de déconnexio au serveur

	sDevIoContext.sCnx.sHeader.sStatus.usBoard = DEVIO_OK;
	sDevIoContext.sCnx.sHeader.sStatus.usChannelInterface = DEVIO_OK;

	sDevIoContext.sCnx.sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;

	DevIOReqSend(sDevIoContext.aucServerName,
								DEVIO_RID_UNSOLLICITED_DISCONNECTION,&(sDevIoContext.sCnx),sizeof(DEVIO_SRV_DCNX),
								DEVIO_PRIORITY_HIGHT);


	// la connexion n'a pas eu lieu. on libère pour DEVIO
	DevIOCnxFree(&sDevIoContext.sCnx,sDevIoContext.usIdCnx);

	// on rebascule sur les paramètres par défaut
	DevIOAnalyserSetup(sDevIoContext.sChannelInit.sChannelParameters);
	//DDM978: on arrete un eventuel retry
	DevIOTimerStop(sDevIoContext.usIndexTimerReStartLineOpen);
	// on positionne les commandes HAYES souhaitées par défaut..
	usErreur = DevIOTapiLineOpen(sDevIoContext.sChannelInit.sChannelParameters.aucParameters,
								sDevIoContext.sSetupRegistry.sSettings.achTerminator,
								FALSE);	// ce n'est pas une connexion sortante

	if(usErreur)
	{
		//DDM 978 retry dans 10 s
		DevIOTimerStart(sDevIoContext.usIndexTimerReStartLineOpen,FALSE,10000);
	}

	sDevIoContext.bCallInProcess = FALSE;
}


/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICTapi									*
*	 Nom Fonction			: DevIOTapiIdleDetected							*
*																			*
*****************************************************************************
*																			*
*	 Description  :	Gère les constats de déconnexion : la déconnexion		*
*	peut être établie suite à une demande de connexion en echec issue du	*
*	serveur	cf DevIOTapiConnection( PDEVIO_SRV_CNX pCnx ) ou suite à une	*
*	déconnexion non sollicitée (suite connexion entrante ou sortante établie)*
*	la fonction est appelée dans le Handler Tapi (TapiHdl.c)				*
*																			*
*****F1**********************************************************************/
USHORT DevIOTapiIdleDetected(VOID)
{
USHORT usStatusConnection = DEVIO_DISCONNECTION ;
_DEVIO_STATUS sDevIOStatus;

	// Gère les constats de déconnexion : la déconnexion			
	// peut être établie suite à une demande de connexion en echec issue du	
	// serveur	cf DevIOTapiConnection( PDEVIO_SRV_CNX pCnx ) ou suite à une	
	// déconnexion non sollicitée (suite connexion entrante ou sortante étabie)
	// la fonction est appelée dans le Handler Tapi (TapiHdl.c)				
	DevIOAnalyserMsg(" Idle detected (%u)!! Notify <%s>",
					sDevIoContext.bCnxEtablished,sDevIoContext.sCnx.aucEquipmentInterfaceName);

	sDevIoContext.bCallInProcess = FALSE;
	//JR et fred 04/04/2008
	sDevIoContext.bConnection2Release = TRUE;

	// prévenir l'interface IE "connectée"
	// Si on a accepter une connexion, c'est qu'elle était sortante 
	// (donc en lien avec une IE) ou entrante (et accepter, donc avec une IE destinatrice 
	// paramétrée (cf Handler TAPI).
	memset(&sDevIOStatus,0,sizeof(sDevIOStatus));
	sDevIOStatus.usChannel = DEVIO_DISCONNECTION ;

	if(sDevIoContext.bCnxEtablished )
	{
		if ( sDevIoContext.usIncomingMode == 1 || sDevIoContext.usIncomingMode == 2 ||
			( sDevIoContext.usIncomingMode == 3 && sDevIoContext.sCnx.aucEquipmentCallAddress[0] != 0 ) )
		{
			DevIOReqSend(sDevIoContext.aucServerName,DEVIO_RID_UNSOLLICITED_DISCONNECTION,
								&sDevIoContext.sCnx,
								sizeof(sDevIoContext.sCnx),
								DEVIO_PRIORITY_MIDLE_LOW);
		}

		if ( sDevIoContext.usIncomingMode == 0 || sDevIoContext.usIncomingMode == 1 ||
			( sDevIoContext.usIncomingMode == 3 && sDevIoContext.sCnx.aucEquipmentCallAddress[0] == 0 ) )
		{
			// ED 30/11/2007 : ne remonter aux IE la déconnexion que si l'on était connecté...cela évite des basculement de statut
			// équipement lors d'une phase de connexion qui mais en jeu plusieurs modem et pour laquelle la connexion échoue sur les premiers
			// modems de la liste.
			DevIOLnkEvent(sDevIoContext.sCnx.aucEquipmentInterfaceName,
				sDevIoContext.sChannelInit.sChannel.aucAddress,	// canal
				"" /*sDevIoContext.sCnx.aucEquipmentCallAddress*/,
				0,
				NULL,// pas de données
				0L, // flag control
				sDevIOStatus);
		}
	}

	sDevIoContext.bCnxEtablished  = FALSE ; // pour constat de la non connexion

	if( sDevIoContext.bDcnxSrvRequest || sDevIoContext.bCnxSrvRequest)
	{
		// déconnexion faite suite à une demande issue du serveur
		DevIOMutexRelease(sDevIoContext.hCnxSynchrone);

		// la relache des ressources de connexion et le retour à la normal est effectué dans la
		// fonction de déconnexion....
	}

	// toute les ressources de la connexion sont relachée après émission d'un message vers 
	// le Main().. cf DevIOTapiConnectionRelease()....
	// On ne touche pas la ligne sous le Handler TAPI...
	DevIOReqSend(sDevIoContext.aucInternalName,DEVIO_RID_USER_LINERELEASE,
					&sDevIoContext.sCnx,sizeof(sDevIoContext.sCnx),	DEVIO_PRIORITY_HIGHT);

return(usStatusConnection);
}

USHORT DevIOTapiDisconnectionDetected(VOID)
{
	if ( !sDevIoContext.bDcnxSrvRequest )
	{
		DevIOAnalyserMsg( " Disconnection detected. Requesting line drop" );

		DevIOReqSend(sDevIoContext.aucInternalName,DEVIO_RID_USER_LINEDROP,
						&sDevIoContext.sCnx,sizeof(sDevIoContext.sCnx),	DEVIO_PRIORITY_HIGHT);
	}
	else
		DevIOAnalyserMsg( " Disconnection en cours" );

	return DEVIO_OK;
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICTapi									*
*	 Nom Fonction			: DevIOTapiConnectionDetected			        *
*																			*
*****************************************************************************
*																			*
*	 Description  :	Gère les constats de connexion établie : la connexion	*
*	peut être établie suite à une demande de connexion issue du serveur		*
*	cf DevIOTapiConnection( PDEVIO_SRV_CNX pCnx ) ou suite à une connexion  *
*	entrante.																*
*	la fonction est appelée dans le Handler Tapi (TapiHdl.c)				*																	*
*																			*
*****F1**********************************************************************/
USHORT DevIOTapiConnectionDetected(VOID)
{
USHORT usStatusConnection;
_DEVIO_STATUS sDevIOStatus;
HANDLE	hThreadReceive = NULL;

	// Gère les constats de connexion établie : la connexion
	// peut être établie suite à une demande de connexion issue du serveur
	// cf DevIOTapiConnection( PDEVIO_SRV_CNX pCnx ) ou suite à une connexion
	// entrante.												
	// la fonction est appelée dans le Handler Tapi (TapiHdl.c)	

	// les handles de hCall et hPort on été initialisés dans le Handler TAPI..

	sDevIoContext.bCnxEtablished = TRUE ;
	// le statut sera émis en fin de handler TAPI
	usStatusConnection = DEVIO_CONNECTION;

	if(sDevIoContext.bCnxSrvRequest)
	{
		DevIOAnalyserMsg(" Connection detected !! ");
		// la connexion est établie suite à une demande issue de l'application...
		
		// on débloque le sémaphore de synchronisation des appels sortants..
		DevIOMutexRelease(sDevIoContext.hCnxSynchrone);
	}
	else
	{
		BOOL bSignaled = FALSE;

		// Connection établie suite à un appel entrant...
		// Normalement, il doit y avoir un destinataire car sinon, on n'aurait pas accepté
		// le LISTEN... (cf plus bas)...
		if( sDevIoContext.psIncomingCallDestination && sDevIoContext.psIncomingCallDestination->usNumberOfEquipmentInterface &&
			( sDevIoContext.usIncomingMode == 0 || sDevIoContext.usIncomingMode == 1 ||
			( sDevIoContext.usIncomingMode == 3 && sDevIoContext.sCnx.aucEquipmentCallAddress[0] == 0 ) ))
		{
			DevIOAnalyserMsg(" Incoming connection detected !! ");
			
			// un appel entrant, et donc pas de sémaphore.
			// le statut sera émis en fin de handler TAPI
			sDevIOStatus.usChannel = DEVIO_INCOMING_CALL;
			// faire suivre le status vers le serveur
			DevIOTapiNotifyStatus(DEVIO_INCOMING_CALL);

			sDevIOStatus.usChannelInterface = DEVIO_OK; // le programme fonctionne !!
			sDevIOStatus.usEquipment = DEVIO_OK;
			sDevIOStatus.iFreeCodification = DEVIO_OK;
			
			// on est connecté... 
			// on mémorise la requête liée à la connexion entrante en créant cette dernière à 
			// notre initiative
			sDevIoContext.sCnx.sChannelInterface = sDevIoContext.sChannelInit.sChannelInterface	 ; // interface .exe du canal de communication.
			sDevIoContext.sCnx.sChannel = sDevIoContext.sChannelInit.sChannel ; // canal de communication.(COM1.. socket...)
			sDevIoContext.sCnx.sChannelParameters = sDevIoContext.sChannelInit.sChannelParameters; // paramètres de communication.

			// on ne connait pas les paramètres équipements puisqu'il s'agit d'un appel entrant 
			//  ( sauf la call address positionnée s'il y a présentation du numéro )
			sDevIoContext.sCnx.hEquipmentHandle = DEVIO_NO_HANDLE ;  // handle de l'objet equipement					
			strcpy(sDevIoContext.sCnx.aucEquipmentName,"");
			strcpy(sDevIoContext.sCnx.aucEquipmentAddress,"");
			strcpy(sDevIoContext.sCnx.aucEquipmentParameters,"");
			
			sDevIoContext.sCnx.usRetryNumber = 0;

			// on utilise en V5.9 uniquement  la première interface IE de la liste
			// on ne sélectionne pas l'IE suivant des "critères".

			strcpy(sDevIoContext.sCnx.aucEquipmentInterfaceName,
				sDevIoContext.psIncomingCallDestination->aucEquipmentInterface[0]);

			DevIOLnkEvent(sDevIoContext.psIncomingCallDestination->aucEquipmentInterface[0],
						 sDevIoContext.sChannelInit.sChannel.aucAddress,	// adresse du canal
						 "" /*sDevIoContext.sCnx.aucEquipmentCallAddress*/,
						0,
						NULL,
						0L, // ulFlagControl : non utilisé
						sDevIOStatus);
			bSignaled = TRUE;
		}
		if ( sDevIoContext.usIncomingMode == 1 || sDevIoContext.usIncomingMode == 2 ||
			( sDevIoContext.usIncomingMode == 3 && sDevIoContext.sCnx.aucEquipmentCallAddress[0] != 0 ) )
		{
			sDevIoContext.sCnx.sHeader.sStatus.usBoard = DEVIO_OK;
			sDevIoContext.sCnx.sHeader.sStatus.usChannelInterface = DEVIO_OK;
			sDevIoContext.sCnx.sHeader.sStatus.usEquipment = DEVIO_CONNECTION;
			sDevIoContext.sCnx.sHeader.sStatus.usChannel = DEVIO_CONNECTION;

			DevIOReqSend(	sDevIoContext.aucServerName,
							DEVIO_RID_UNSOLLICITED_CONNECTION,
							&sDevIoContext.sCnx,
							sizeof(sDevIoContext.sCnx),
							DEVIO_PRIORITY_MIDLE_LOW);
			bSignaled = TRUE;
		}

		if ( bSignaled )
		{
			// on déclenche les timer de surveillance : les paramètres sont ceux par défaut
			// issus de la recopie dans la structure sCnx réalisée quelques lignes plus haut..
			DevIOCnxAlloc(&sDevIoContext.sCnx,	&sDevIoContext.usIdCnx);
		}
	}
 
	// appel entrant ou sortant, on lance le thread de réception thread de reception
	hThreadReceive = DevIOCreateThread(NULL,0,ThreadReceive,
												NULL,0,&sDevIoContext.dwThreadReceive);
	if ( hThreadReceive != NULL )
		CloseHandle( hThreadReceive );

	// on est connecté
	DevIOAnalyserTiming(NULL,sDevIoContext.usIdCnx);

	// on indique le succès de connexion : les temps session et inactivité sont
	// lancé
	DevIOCnxSuccess(&sDevIoContext.sCnx,sDevIoContext.usIdCnx,	(HANDLE)sDevIoContext.hCall); // handle de connexion 
		
	// le statut sera émis en fin de handler TAPI
return(usStatusConnection);
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICTapi									*
*	 Nom Fonction			: DevIOTapiConnection					        *
*																			*
*****************************************************************************
*																			*
*	 Description  :	Gère les demandes de connexion issues du serveur		*
*																			*
*																			*
*****F1**********************************************************************/
USHORT	DevIOTapiConnection( PDEVIO_SRV_CNX pCnx )
{
USHORT	usErreur = DEVIO_OK;
DWORD   dwNoExtension =0;
DWORD   dwNoCallBack =0;
LONG	lRet;
LINECALLPARAMS slineCallParams;//Structure qui définit les paramètres d'une communication avec la fonction lineMakeCall
DWORD dwNegoceVersion=TAPI_DEFAULT_API_VERSION;
CHAR	szCallAddress[DEVIO_LEN_CALL_ADDRESS + 1];
CHAR    aucEquipmentCallAddress[DEVIO_LEN_CALL_ADDRESS + 1];
PSZ		pszLineCallAddress;

	pCnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;

	// Tentative de connexion : on alloue un contexte de connexion DEVIO :
	// réservation des TIMER SESSION et ENVELOPPE. mméorisation des données de connexion
	
	// Si l'on est déja connecté, la fonction echoue... (cas d'un appel entrant en cours)
	if(DevIOCnxAlloc(pCnx,&sDevIoContext.usIdCnx))
	{
		// Par défaut, l'appel ne peut avoir lieu..
		sDevIoContext.usStatusConnection = pCnx->sHeader.sStatus.usChannel = DEVIO_ACCES_DENIED;

		// récupération du prefixe
		memset(szCallAddress,0,sizeof(szCallAddress));
		
		strcpy(szCallAddress,sDevIoContext.pszPrefixeTelephonique);
		// recuperation du numero de telephone dans l'adresse de connexion
		strcpy (aucEquipmentCallAddress, pCnx->aucEquipmentCallAddress);
		
		// ED le 10/4/2007 ; pour possibilité de distinction des canaux / numéro d'appel (idem TCPIP)
		strcpy (sDevIoContext.sCnx.aucEquipmentCallAddress, pCnx->aucEquipmentCallAddress);

		usErreur = DevIOGetICCallAddress (DEVIO_IC_TAPI, aucEquipmentCallAddress);

		if (usErreur == DEVIO_OK)
		{
			// concaténer le prefixe et l'adresse
			strcat(szCallAddress,aucEquipmentCallAddress);

			// indiquer les paramètres d'appel
			DevIOAnalyserSetup(pCnx->sChannelParameters);

			//DDM978: on arrete un eventuel retry
			DevIOTimerStop(sDevIoContext.usIndexTimerReStartLineOpen);

			// on positionne les commandes HAYES souhaitées pour la connexion..
			usErreur = DevIOTapiLineOpen(pCnx->sChannelParameters.aucParameters,
										sDevIoContext.sSetupRegistry.sSettings.achTerminator,
										TRUE);	// c'est  une connexion sortante

			if(!usErreur)
			{
				DevIOAnalyserInformations(1,"Server Call <%s> Tel <%s>",
										  pCnx->aucEquipmentName,	szCallAddress);
				DevIOAnalyserInformations(2,"   for <%s> ",pCnx->aucEquipmentInterfaceName);

				// la ligne est ouverte...
				memset(&slineCallParams, 0, sizeof(LINECALLPARAMS));//Met en place des buffers pour des structures
				// paramètre d'appel
				slineCallParams.dwTotalSize = sizeof(LINECALLPARAMS); //Taille allouée à la structure
				slineCallParams.dwMinRate = pCnx->sChannelParameters.ulSpeed;		//vitesse min en bps
				slineCallParams.dwMaxRate = pCnx->sChannelParameters.ulSpeed; //vitesse max en bps
				
				slineCallParams.dwMediaMode = LINEMEDIAMODE_DATAMODEM;//moyen de communication de l'appel:modem

				if(szCallAddress[0] == 'T')
				{
					// numérotation en mode tonalité :
					// ATTENTION !!!!!!!!!!!!!!! on ne traite pas dans la version actuelle
					pszLineCallAddress = &szCallAddress[1];
				}
				else if(szCallAddress[0] == 'P')
				{
					// numérotation en mode pulse
					// ATTENTION !!!!!!!!!!!!!!! on ne traite pas dans la version actuelle
					pszLineCallAddress = &szCallAddress[1];
				}
				else
				{
					pszLineCallAddress = &szCallAddress[0];
				}

				// appel en cours : l'acquittement aura lieu sur évenement TAPI
				// on mémorise la requête liée à la connexion en cours
				sDevIoContext.sCnx = *pCnx ;

				// pour test des déconnexions non sollicitées dans les handles TAPI
				sDevIoContext.bDcnxSrvRequest = FALSE ;
				sDevIoContext.bCnxSrvRequest  = TRUE  ; // pour distinguer connexion entrante de sortante
														// dans le handler Tapi Msg
				// par défaut time out d'attente de connexion
				sDevIoContext.usStatusConnection = DEVIO_PROCEEDING  ;
				DevIOTapiNotifyStatus(DEVIO_PROCEEDING);

				// on déclenche l'appel..
				sDevIoContext.hCall = 0 ;
				// Positionner le sémaphore d'attente de connexion ou d'échec
				DevIOMutexReserve(sDevIoContext.hCnxSynchrone);

				// la fonction est bloquante tant que l'appel n'a pas aboutit
				lRet  = lineMakeCall(sDevIoContext.hLine, // handle de l'application vue de TAPI, 
							 &sDevIoContext.hCall, pszLineCallAddress,	 0,
							 &slineCallParams);//Place l'appel sur la ligne spécifiée avec l'adresse définie

				// on se place en attente de la fin d'appel.. (5mn)
				usErreur = DevIOMutexRequest(sDevIoContext.hCnxSynchrone,5L*60L*1000L);
											
				if(!usErreur)
				{
					sDevIoContext.bCallInProcess = TRUE; // pour interdire les REINIT Modem périodique (pour perte des modems et arrêt périodique de TAPI)

					// fin de traitement de la demande de connexion sortante.... pour le prochain tour
					// de connexion...
					sDevIoContext.bCnxSrvRequest = FALSE ;  // pour distinguer connexion entrante de sortante
											    			// dans le handler Tapi Msg
					// est-on ou non connecté ?
					//
					if(sDevIoContext.bCnxEtablished)
					{
						DevIOAnalyserInformations(1,"<%s> Connection!! <@Eq %s> for <%s> ",
							pCnx->aucEquipmentName,
							pCnx->aucEquipmentAddress,
							pCnx->aucEquipmentInterfaceName);

						// iniquer le succès au serveur DEVIO
						pCnx->sHeader.sStatus.usChannel = DEVIO_CONNECTION;

						usErreur = DEVIO_OK;
					}
					else
					{
						DevIOAnalyserInformations(1,"<%s> Connection Echec !! <@Eq %s> for <%s> ",
													pCnx->aucEquipmentName,
													pCnx->aucEquipmentAddress,
													pCnx->aucEquipmentInterfaceName);

						pCnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION ;

						// on relache les ressources de connexion..
						DevIOTapiConnectionRelease();
					}
				}
				else
				{
					// Sans doute un timeout. 
					DevIOAnalyserInformations(1,"<%s> Connection Timeout !! <@Eq %s> for <%s> ",
												pCnx->aucEquipmentName,
												pCnx->aucEquipmentAddress,
												pCnx->aucEquipmentInterfaceName);

					pCnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION ;

					// on relache les ressources de connexion..
					DevIOTapiConnectionRelease();
				}
			}
			else
			{
				DevIOAnalyserInformations(1,"Line Open error Call <%s> <Tel %s> <@Eq %s> ",
							pCnx->aucEquipmentName,szCallAddress,
							pCnx->aucEquipmentAddress);

				pCnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION ;
				
				// on relache les ressources de connexion..
				DevIOTapiConnectionRelease();
			}
		}
		else
		{
			DevIOAnalyserInformations(1,"Bad Config !! <%s> <Tel %s> <@Eq %s> ",
							pCnx->aucEquipmentName,	szCallAddress,
							pCnx->aucEquipmentAddress);

			DevIOTapiNotifyStatus(DEVIO_BAD_CONFIG);
			pCnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
		
			// on relache les ressources de connexion..
			DevIOTapiConnectionRelease();
		}
	}
	else
	{
		// connexion impossible  : y-aurait-il trop de connexions..sachant que
		// indisponible pour cette demande.. le serveur passera à l'interface suivante
		DevIOAnalyserInformations(2,"Not Available for <%s> <@Eq %s> <%s> ",
							pCnx->aucEquipmentName,
							pCnx->aucEquipmentAddress,
							pCnx->aucEquipmentCallAddress);

		pCnx->sHeader.sStatus.usChannel = DEVIO_NOT_AVAILABLE;
	}

return(usErreur);
}


/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICTapi									*
*	 Nom Fonction			: DevIOTapiDisconnection				        *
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
*																			*
*****F1**********************************************************************/
USHORT	DevIOTapiDisconnection(USHORT usRid, PDEVIO_SRV_DCNX pDcnx)
{
USHORT usErreur = DEVIO_OK;

	sDevIoContext.bCallInProcess = FALSE;

	// la déconnexion est appelée :
	// sur demande de l'application (le serveur) ou Time out Session / inactivité
	// pour test des déconnexions non sollicitées dans les handles TAPI
	// pour test des déconnexions non sollicitées dans les handles TAPI
	sDevIoContext.bCnxSrvRequest  = FALSE ; // pour distinguer connexion entrante de sortante

	// dans le handler Tapi Msg
	memset(&pDcnx->sHeader.sStatus,0,sizeof(pDcnx->sHeader.sStatus) );
	pDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;

	if(sDevIoContext.bCnxEtablished)
	{
		sDevIoContext.bDcnxSrvRequest = TRUE  ;

		DevIOAnalyserInformations(1,"Server Disconnection <%s><Tel%s><@%s>",
											pDcnx->aucEquipmentName,
											pDcnx->aucEquipmentCallAddress,
											pDcnx->aucEquipmentAddress);

		// Positionner le sémaphore d'attente de connexion ou d'échec
		DevIOMutexReserve(sDevIoContext.hCnxSynchrone);

		// on raccroche...
		lineDrop(sDevIoContext.hCall, NULL, 0); //fin de l'appel

		// on se place en attente de la fin d'appel.. (SEM_INDEFINITE_WAIT)

		// la suite sera traitée (relache des ressources) à partir du handler TAPI...
		usErreur = DevIOMutexRequest(sDevIoContext.hCnxSynchrone,5L*60L*1000L);

		sDevIoContext.bDcnxSrvRequest = FALSE ;

		if ( usErreur )
		{
			DevIOAnalyserInformations(1,"Disconnection timeout <%s><Tel%s><@%s>",
												pDcnx->aucEquipmentName,
												pDcnx->aucEquipmentCallAddress,
												pDcnx->aucEquipmentAddress);
		}
	}
	else
	{
		DevIOAnalyserInformations(1,"Server Disconnection : line is drop.. <%s><Tel%s><@%s>",
											pDcnx->aucEquipmentName,
											pDcnx->aucEquipmentCallAddress,
											pDcnx->aucEquipmentAddress);
	}

return(usErreur);
}


USHORT	DevIOTapiDisconnectionOnTimerInactivityOrSession(PDEVIO_SRV_DCNX pDcnx)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_STATUS sDevioStatus;

	sDevIoContext.bCallInProcess = FALSE;

	// on déconnecte		
	DevIOAnalyserInformations(2,"Inactivity or session time-out <%s><Tel%s><@%s>",
										pDcnx->aucEquipmentName,
										pDcnx->aucEquipmentCallAddress,
										pDcnx->aucEquipmentAddress);

	// indiquer le status : INACTIVITY or SESSION
	DevIOTapiNotifyStatus(pDcnx->sHeader.sStatus.usChannel);


	// prévenir l'interface IE "connectée"
	memset(&sDevioStatus,0,sizeof(sDevioStatus));
	sDevioStatus.usChannel = DEVIO_DISCONNECTION ;

	if ( sDevIoContext.usIncomingMode == 1 || sDevIoContext.usIncomingMode == 2 ||
			( sDevIoContext.usIncomingMode == 3 && sDevIoContext.sCnx.aucEquipmentCallAddress[0] != 0 ) )
	{
		pDcnx->sHeader.sStatus.usBoard = DEVIO_OK;
		pDcnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;

		pDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;

		DevIOReqSend(sDevIoContext.aucServerName,
								DEVIO_RID_UNSOLLICITED_DISCONNECTION,pDcnx,sizeof(DEVIO_SRV_DCNX),
								DEVIO_PRIORITY_HIGHT);
	}

	if ( strlen(sDevIoContext.sCnx.aucEquipmentInterfaceName) && ( sDevIoContext.usIncomingMode == 0 || sDevIoContext.usIncomingMode == 1 ||
			( sDevIoContext.usIncomingMode == 3 && sDevIoContext.sCnx.aucEquipmentCallAddress[0] == 0 ) ) )
	{
		DevIOLnkEvent(sDevIoContext.sCnx.aucEquipmentInterfaceName, // la première interface IE
			pDcnx->sChannel.aucAddress,		// canal
			pDcnx->aucEquipmentCallAddress,	// adresse equipement : néante car appel entrant
			0,
			NULL,// pas de données
			0L, // flag control
			sDevioStatus);
	}

	// on raccroche...
	lineDrop(sDevIoContext.hCall, NULL, 0); //fin de l'appel

	// la suite sera traitée (relache des ressources) à partir du handler TAPI...

return(usErreur);
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICTapi									*
*	 Nom Fonction			: DevIOTapiSend									*
*																			*
*****************************************************************************
*																			*
*	 Description  :	Permet d'écrire des données sur le port					*
*																			*
*	 Valeurs de retour : 													*
*																			*
*	 - USHORT : cette fonction retourne le status de l'interface			*
*																			*
*	 paramètres d'appel :                                                   *
*																			*
*****F1**********************************************************************/

USHORT DevIOTapiSend( USHORT usRid, PDEVIO_SRV_SEND pSend)
{
USHORT		usErreur = DEVIO_OK;
ULONG		ulTaille=0;
INT			iNumPort=0;
DWORD dwHandleSignaled;

	if(!sDevIoContext.hCall)
	{
		// le canal n'est pas connecté
		usErreur = DEVIO_DISCONNECTION;
	}
	else
	{
		if( sDevIoContext.hPortCom)
		{
			// ED le 10/4/2007 ; pour possibilité de distinction des canaux / numéro d'appel (idem TCPIP)
			// la tâche étant mono @Call à un instant donné, car mono modem,
			// on mémorise l'@Call pour similitude avec TCPIP
			strcpy (sDevIoContext.sCnx.aucEquipmentCallAddress, pSend->aucEquipmentCallAddress);

			
/*				//Modif/essai pour modem GSM CF le 9/05/2007 : Pour WIT qui parle en 7 bits sur TAPI..
			if(sDevIoContext.sChannelInit.sChannelParameters.usData == 7 )
			{
				for(iCmpCar = 0 ; iCmpCar < (INT)pSend->ulNumberOfByte ; iCmpCar++)
				{
					// on ajoute la parité
					pSend->abyFrame[iCmpCar] = AddParityBit(pSend->abyFrame[iCmpCar]);
				}
			}
*/
			
			DevIOAnalyserLines(DEVIO_ANALYSER_SEND,
							    	pSend->abyFrame,(USHORT)pSend->ulNumberOfByte,
									FALSE,FALSE,FALSE,FALSE,FALSE,FALSE);
			
			DevIOAnalyserTiming(NULL,sDevIoContext.usIdCnx);
			
			WriteFile(sDevIoContext.hPortCom,
								 pSend->abyFrame, 
								 pSend->ulNumberOfByte,
								 &pSend->ulNumberOfByteSend,
								 &sDevIoContext.osEcriture);
			
			//l'écriture étant asynchrone..on ne sait pas combien de caractères vont 
			// être transmis, à cet instant T.
			pSend->ulNumberOfByteSend = 0L ;

			if( GetLastError() == ERROR_IO_PENDING )
			{
				// émission en cours..
				// on attend la fin. le pilote TAPI est en cours de transfert
				// on attend qu'il libère l'événement associé à l'écriture ASYNCHRONE
				dwHandleSignaled =  WaitForSingleObject( sDevIoContext.osEcriture.hEvent,
															INFINITE ); 

				switch(dwHandleSignaled) 
				{ 
				case WAIT_OBJECT_0:     // Fin d'écriture...
					pSend->sStatus.usChannel = DEVIO_OK ;
					// obtenir le nombre de caractères réellement transmis.
					GetOverlappedResult(sDevIoContext.hPortCom, 
										 &sDevIoContext.osEcriture, 
										 &((DWORD)pSend->ulNumberOfByteSend),FALSE);

					if(pSend->ulNumberOfByteSend != pSend->ulNumberOfByte)
					{
						DevIOAnalyserError("<ErrSendNb>");								
					}
					else
					{
						// on signale de  l'activité pour relancer les DELAI de SURVEILLANCE
						DevIOChannelActivitySuccess(sDevIoContext.sChannelInit.sChannel.aucAddress,DEVIO_UNSIGNIFIANT);
					}
					break;
				default:
					DevIOAnalyserError("<ErrSend>");
					pSend->sStatus.usChannel = DEVIO_SYSTEM_ERROR ;
					usErreur = DEVIO_SYSTEM_ERROR;
					break;
				}
			}
			else
			{
				DevIOAnalyserError("<ErrSend>");

				pSend->sStatus.usChannel = DEVIO_SYSTEM_ERROR ;
				usErreur = DEVIO_SYSTEM_ERROR;
			}
		}
		else
		{
			// étrange : un appel en cours et pas de handle de port VIRTUEL !!! impossible
			// erreur grave !!
			pSend->sStatus.usChannel = DEVIO_SYSTEM_ERROR ;
			usErreur = DEVIO_SYSTEM_ERROR;
		}
	
		// relacher 'événement assocé à l'écriture asynchrone.	
		ResetEvent( sDevIoContext.osEcriture.hEvent );
	}

return(usErreur);
}

/********************************************************************************
*									MAIN										*
********************************************************************************/

VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.
		USHORT	 usAnalyseurLigne = FALSE ; 
		USHORT usTestErreur = 0;
		INT		iNbDevice=0;
		_DEVIO_VERSION sDevIOVersion;
		CHAR  aucDevioVersion[128];
		USHORT usErreurLineOpen;

		// l'interface ne gère qu'une connexion MODEM à la fois
		sDevIoContext.usNumberOfConnectionSupported = 1 ;

		// Lire la version de DEVIO
		DevIOGetVersion(&sDevIOVersion);

		sprintf(aucDevioVersion,"%s %s V%u.%u %s",sDevIOVersion.achId,sDevIOVersion.achName,
											sDevIOVersion.usVersion,sDevIOVersion.usRevision,
											pszVersion);
		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).
		while(usCmp < Argc)
		{
			if(_stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces canaux reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoContext.aucServerName,Argv[usCmp+1]);

			}

			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces canaux reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoContext.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(sDevIoContext.aucInternalName,sDevIoContext.aucServerName);

				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les canaux reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				sDevIoContext.hHandle=atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-ASCII")==0)
			{
				// L'interface chanal peut supportée N connexions simultanées (pour le FUTUR, DEVIO
				// n'exploite pas cette possibilité actuellement...)
				sDevIoContext.bAscii = TRUE;
			}

			if(_stricmp(Argv[usCmp],"-HEXA")==0)
			{
				// L'interface chanal peut supportée N connexions simultanées (pour le FUTUR, DEVIO
				// n'exploite pas cette possibilité actuellement...)
				sDevIoContext.bAscii = FALSE;
			}

			if(_stricmp(Argv[usCmp],"-LOG")==0)
			{
				// L'interface chanal peut supportée N connexions simultanées (pour le FUTUR, DEVIO
				// n'exploite pas cette possibilité actuellement...)
				sDevIoContext.bLog = TRUE;
			}

			if(_stricmp(Argv[usCmp],"-IN_DEVIO")==0)
			{
				// 0: envoi à IE
				// 1: envoi à DevIO et IE
				// 2: envoi à DevIO
				// 3: envoi à DevIO si id ok ou IE sinon
				sDevIoContext.usIncomingMode = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

		usCmp += 1 ;	
		}

		if(!usError)
		{
			usError = DevIOCnxAllocContext(sDevIoContext.usNumberOfConnectionSupported);

			do{
				// on est déclarer dans le systeme DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait(sDevIoContext.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);

				if(sDevIoContext.bConnection2Release)
				{
					DevIOTapiConnectionRelease();
					sDevIoContext.bConnection2Release = FALSE;
				}
									
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(sDevIoContext.aucInternalName,
															pszSource,&usRid,pRequest,
															&usLength,&usPriority,ulId);
					
						if(!usError)
						{
							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_CHANNEL :
								// initialisation du canal

								DevIOTapiInitialisation(TRUE, pRequest); // PREMIERE INIT => TRUE

								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);

								// tous les traitements sont séquentiels. On libère donc systématiquement.
								DevIOMemFree(pRequest);				
								break;

							case DEVIO_RID_RESTART :
								// ré-initialisation du canal
								if(!sDevIoContext.bCallInProcess)
								{
									// on n'est pas en communication....
									// REINIT (sur perte d'un modem dans le système)...
									// On n'acquitte pas le serveur.. les erreurs d'ouverture seront communiquées par NOTIFY STATUS..

									DevIOTapiInitialisation(FALSE, pRequest); 
								}
								else
								{
									DevIOAnalyserMsg("Dialling, so, no Survy Test..");
								}


								// L'init a été faite au moins une fois. Le modem est OK ou NON. Si le modem est NOK (EEROR_OPEN remontée au serveur)
								// le serveur retentera des réinit de l'ENSEMBLE DES COUCHES Tapi afin de retrouver les modems perdus...
								// ON NE PEUT RETROUVER UN MODEM SANS FERMER TOUTES LES APPLIS TAPI !!!! (C'est Bill qui le précise dans la doc)
								// tous les traitements sont séquentiels. On libère donc systématiquement.

								DevIOMemFree(pRequest);				
								break;

								//DDM978 on tente la réouverture de ligne
							case DEVIO_RID_USER_CMD_LINEREOPEN:

								DevIOTimerStop(sDevIoContext.usIndexTimerReStartLineOpen);
								usErreurLineOpen = DevIOTapiLineOpen(sDevIoContext.sChannelInit.sChannelParameters.aucParameters,
									sDevIoContext.sSetupRegistry.sSettings.achTerminator,
									FALSE);	// ce n'est pas une connexion sortante

							if(usErreurLineOpen)
							{
								DevIOAnalyserMsg("ReOpen Line error => error waiting Incoming Call..");
								//on retentera...
								DevIOTimerStart(sDevIoContext.usIndexTimerReStartLineOpen,FALSE,10000);
							}
							else
							{
								DevIOAnalyserMsg("ReOpen Line OK => waiting Incoming Call..");
							}
							DevIOMemFree(pRequest);	
							break;

							case DEVIO_RID_CONNECTION :
								// connexion du canal
								DevIOTapiConnection(pRequest);
								// la connexion est traitée
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// tous les traitements sont séquentiels. On libère donc systématiquement.
								DevIOMemFree(pRequest);				
								break;
							
							case DEVIO_RID_DISCONNECTION :
								// déCONNECTION du canal
								DevIOTapiDisconnection(DEVIO_RID_DISCONNECTION,pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// tous les traitements sont séquentiels. On libère donc systématiquement.
								DevIOMemFree(pRequest);				
								break ;

							case DEVIO_RID_UNSOLLICITED_DISCONNECTION :
								// demande déCONNECTION interne suite à une expiration
								// des TIMER de surveillance de session ou activité
								// il faut déconnecter la ligne
								DevIOTapiDisconnectionOnTimerInactivityOrSession(pRequest);							

								// tous les traitements sont séquentiels. On libère donc systématiquement.
								DevIOMemFree(pRequest);				
								break;

							case DEVIO_RID_USER_LINEDROP:
								lineDrop(sDevIoContext.hCall, NULL, 0);
								DevIOMemFree(pRequest);				
								break;

							case DEVIO_RID_USER_LINERELEASE:
								DevIOMemFree(pRequest);				
								break;

							case DEVIO_RID_SEND_WITH_NO_ACK :
								// demande d'émission de données
								DevIOTapiSend(usRid,pRequest);
								// tous les traitements sont séquentiels. On libère donc systématiquement.
								DevIOMemFree(pRequest);				
								break;

							case DEVIO_RID_SEND_WITH_ACK :
								// avec acquittement
								// demande d'émission de données
								DevIOTapiSend(usRid,pRequest);

								usTestErreur = DevIOLnkAckSend(pszSource,pRequest,usLength);
								// tous les traitements sont séquentiels. On libère donc systématiquement.
								DevIOMemFree(pRequest);				
								break;

							case DEVIO_RID_IOCTRL :
								// pour le futur
								// tous les traitements sont séquentiels. On libère donc systématiquement.
								DevIOMemFree(pRequest);				
								break;

							case DEVIO_RID_INCOMING_CALL_DESTINATION:
								// on mémorise la table des appels entrants -> protocoles.
								sDevIoContext.psIncomingCallDestination = 
									(PDEVIO_SRV_INCOMING_CALL_DESTINATION)pRequest;
								break;

							case DEVIO_RID_STOP :
								// déconnecté, si connecté.
								DevIOTapiDisconnection(DEVIO_RID_DISCONNECTION,pRequest);
								
								// on restaure les commandes HAYES initiales obtenue lors de l'init
								// on positionne les commandes HAYES dans le registre Windows
								DevIORegistryModemTapiSetUserInit(
										sDevIoContext.sSetupRegistry.achKeyIndex,
										sDevIoContext.sSetupRegistry.achUserInit,
										sDevIoContext.sSetupRegistry.sSettings.achTerminator);


								// 
								if(sDevIoContext.hLineApp)
								{
									// Fermeture de l'application TAPI
									lineShutdown(sDevIoContext.hLineApp);
									sDevIoContext.hLineApp = 0;
								}

								// arret de DevIO
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								usError	= DEVIO_WAIT_INIT; // pour sortir de la boucle et arréter le
														   // programme	
								
								DevIOAnalyserInformations(0, "Bye bye...					");
								DevIOAnalyserClose();
								// tous les traitements sont séquentiels. On libère donc systématiquement.
								DevIOMemFree(pRequest);				
								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								usError = DEVIO_NOT_SUPPORTED;
								// tous les traitements sont séquentiels. On libère donc systématiquement.
								DevIOMemFree(pRequest);				
								break;
							}
						}
					}
				}

			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

			// libération des contexte de CONNECTION;
			DevIOCnxFreeContext();

			// on se désenregistre de DEVIO.
			DevIOClose();
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
