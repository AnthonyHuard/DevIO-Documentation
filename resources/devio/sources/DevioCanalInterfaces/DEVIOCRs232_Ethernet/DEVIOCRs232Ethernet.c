/******************************************************************************/
//
// NOM DU FICHIER: DevIOICRs232Ex.C			
//								
//   COMMENTAIRES:				
//
//	Interface Canal utilisant les Ports Rs232
// Gestion des Connexion, déconnexion, émission, réception d'octets
//
// Permet la communication sur les liaisons séries RS232, Rs485, RS422 
//
// Les équipements mis en jeu dans la configuration DEVIO présentent une adresse
// de connexion ou non. L'interface Rs232 n'exploite pas cette adresse qui reste l'adresse
// en regard de la réelle interface canal utilisée (exemple le TEL pour un canal TAPI).
//
// l'Adresse d'un canal est l'adresse au sens du PC : "COM1", "COM2"...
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

#include <windows.h>	      
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include "Devio.h"
#include "Deviokit.h"

#define TXT_ANALYSEUR "DEVIO RS232/485/422 " 
#define TXT_VERSION	"5.00"

#define DEVIO_ICMAX_COMX 8	// gestion de huits ports simultanément

// Dimensionnement des buffers d'entrée et de sortie du driver.
#define     SIZE_INPUT_BUFFER   ((DWORD)4096)
#define     SIZE_OUTPUT_BUFFER  ((DWORD)4096)

#define COM_WRITE_TIMEOUT_CONSTANT	5000

#define PREFIXE_ADR_CANAL_RSXXX "COM"

typedef struct _DevIOICComX{
	// interlocuteur IE du canal pour communiquer les réceptions de caractères et états Jonction
	UCHAR aucEquipmentInterface[DEVIO_NAME_LAYER+1];// nom de l'IE avec laquelle communiquer
	//
	// Numéro de port dans le PC exemple 32 pour COM32
	//
	INT	 iNumeroPort;
	INT  iIndicePort;
	FILE *hFileCom;
    OVERLAPPED      osEcriture;   // Ecriture et réception asycnhrone sur le port série
	OVERLAPPED      osLecture;
	HANDLE hThread;
	DWORD  dwThreadID;
	// Paramètres par défaut
	DEVIO_SRV_INIT_INTERFACE_CHANNEL sChannelSetup; 
	//
	// simulation des signaux de jonction
	BOOL bDtr;
	BOOL bDsr;
	BOOL bRing;
	BOOL bCd;
	BOOL bRts;
	BOOL bCts;
	//
}DEVIO_COMX_INFOS, *PDEVIO_COMX_INFOS ;

// struture d'informations globales du l'Interface Canal (IC)
typedef struct _sDevIoIC{
	UCHAR aucName[DEVIO_NAME_LAYER+1];		// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];		// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE hHandle;
	
	USHORT usNbMaxConnect;							// nombre de CONNECTION simultanées suportées.
	USHORT usNbConnection;							// Nombre de connexion en cours
	// paramètres des canaux supportés	
	DEVIO_COMX_INFOS sComX[DEVIO_ICMAX_COMX] ;		// Attention les indices ne sont pas les numéros de port
	//												// Exemple COM32.. et 	DEVIO_ICMAX_CHANNEL < 32					
   DEVIO_SRV_CNX	 sSrvCnx;
	//
	BOOL bAcsii;		// pour analyseur de ligne
	//
	USHORT  usModuloDisturbation;
	BOOL	bDisorder;
	BOOL	bOpen;
	BOOL	bConnect;
}DEVIO_CONTEXT_IC,PDEVIO_CONTEXT_IC;

DEVIO_CONTEXT_IC sDevIoIC;	// struture d'informations globales du l'Interface Canal (IC)


#define DEVIO_MAX_CAR_RECEIVE 1024

USHORT usLastChannelStatus = DEVIO_OK;
BOOL G_bClose = FALSE;

///*****

//%MODIF
VOID DcnxIntern()
{
   //sDevIoIC.sComX[*piIndicePort].hFileCom = INVALID_HANDLE_VALUE;
   sDevIoIC.bConnect = sDevIoIC.bOpen = FALSE;
}


VOID DevIONotifyChannelStatus(USHORT usStatus)
{
DEVIO_SRV_STATUS sSrvStatus;

	if(usLastChannelStatus != usStatus)
	{
		memset(&sSrvStatus,0,sizeof(sSrvStatus));

		// identité de l'objet pour le serveur
		sSrvStatus.sObjectId.hObjectHandle		= sDevIoIC.hHandle ;
		sSrvStatus.sObjectId.usObjectType	= DEVIO_CHANNEL ;
		strcpy(sSrvStatus.sObjectId.aucName,sDevIoIC.aucName);
		
		sSrvStatus.bHeritage = FALSE ;

		sSrvStatus.sStatus.usChannel = usStatus ;

		DevIOAnalyserMsg("<%s>             ",DevIOStatus2Text(usStatus) );

		// et faire suivre au serveur
		DevIOReqSend(sDevIoIC.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
								DEVIO_PRIORITY_MIDLE_LOW);
	
		// pour changement de status suivant
		usLastChannelStatus = usStatus ;
	}
}


VOID DevioDisplayGetLastError(PSZ pszMessage)
{
LPVOID lpMsgBuf;

	FormatMessage( 
		FORMAT_MESSAGE_ALLOCATE_BUFFER | 
		FORMAT_MESSAGE_FROM_SYSTEM | 
		FORMAT_MESSAGE_IGNORE_INSERTS,
		NULL,
		GetLastError(),
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
		(LPTSTR) &lpMsgBuf,
		0,
		NULL 
	);
	// Process any inserts in lpMsgBuf.
	// ...
	// Display the string.
	DevIOAnalyserMsg("%s Error (%s)",pszMessage,lpMsgBuf);				

	Sleep(10000);

	// Free the buffer.
	LocalFree( lpMsgBuf );
}

VOID ThreadDevIOReceiveRs232(PDEVIO_COMX_INFOS psComX)
{
UCHAR	auchDataReceive[DEVIO_MAX_CAR_RECEIVE+1]; // buffer de réception
_DEVIO_STATUS sDevIOStatus;
USHORT usErreur;
DWORD   dwNbCarMaxRead,dwNbByteRead;
COMSTAT sComStatut;
DWORD dwErrCom,dwEvenement,dwJunction ;
BOOL	bSucces;
COMMTIMEOUTS  sCommTimeOuts ;

	// se placer en attente de réception d'octets
    // Gestion des événements de type : 
    //  - réception d'un caractère
    //  - erreur de communication                
    //  - changement de valeur du CTS
    //  - changement de valeur du DSR
    //  - changement de valeur du RLSD
    SetCommMask( psComX->hFileCom,
                 EV_RXCHAR | EV_ERR | EV_CTS | EV_DSR | EV_RLSD);

    // Dimensionnements des buffers du driver:
    SetupComm(psComX->hFileCom, SIZE_INPUT_BUFFER , SIZE_OUTPUT_BUFFER  ) ;
        
    // Définition des valeurs de timeouts du driver pour un 
    // fonctionnement de type "OVERLAPPED", c'est à dire non
    // bloquant
    sCommTimeOuts.ReadIntervalTimeout         = (-1 );
    sCommTimeOuts.ReadTotalTimeoutMultiplier  = 0 ;
    sCommTimeOuts.ReadTotalTimeoutConstant    = 0 ;
    sCommTimeOuts.WriteTotalTimeoutMultiplier = 0 ;
    sCommTimeOuts.WriteTotalTimeoutConstant   = COM_WRITE_TIMEOUT_CONSTANT ;
    SetCommTimeouts( psComX->hFileCom, &sCommTimeOuts ) ;

	// Reste t'il des caractères à lire ?
   ClearCommError(psComX->hFileCom,&dwErrCom, &sComStatut ) ;

	do{
		dwEvenement = 0 ;
	
		if(!sComStatut.cbInQue)
		{
			// pas de caractères reçus
			// On se met en attente bloquante de caractères sur la voie de communication:
			bSucces = WaitCommEvent( psComX->hFileCom,&dwEvenement,&psComX->osLecture);

			if(bSucces == FALSE)
			{
				// Il n'y a pas d'événement en attente:
				// Attente bloquante de caractères sur la voie de communication.
				bSucces = GetOverlappedResult(psComX->hFileCom,
									&psComX->osLecture,
									&dwNbByteRead,
									TRUE);
				// Reste t'il des caractères à lire ?
			   ClearCommError(psComX->hFileCom,&dwErrCom, &sComStatut ) ;
			}
			else
			{
				// Reste t'il des caractères à lire ?
			   ClearCommError(psComX->hFileCom,&dwErrCom, &sComStatut ) ;
			}
		}
		else
		{
			// Reste t'il des caractères à lire ?
		   ClearCommError(psComX->hFileCom,&dwErrCom, &sComStatut ) ;
		}

		if(!dwErrCom)
		{
			DevIOAnalyserMsg("Receive ok         ");								
			sDevIOStatus.usChannel = DEVIO_OK;
		}
		else  if (dwErrCom & CE_RXPARITY)   
		{
			DevIOAnalyserLinesError("<Parity error>        ");								
			sDevIOStatus.usChannel = DEVIO_PARITY_ERROR;
		}
		else if (dwErrCom & CE_OVERRUN)   
		{
			DevIOAnalyserLinesError("<Overrun error>        ");								
			sDevIOStatus.usChannel = DEVIO_OVERRUN_ERROR;
		}
		else if (dwErrCom & CE_FRAME)   
		{
			DevIOAnalyserLinesError("<Framing error>        ");								
			sDevIOStatus.usChannel = DEVIO_FRAMING_ERROR;
		}
		else
		{
			DevIOAnalyserLinesError("<Receive error ?>       ");								
			sDevIOStatus.usChannel = DEVIO_NO_OK;
		}

		DevIONotifyChannelStatus(sDevIOStatus.usChannel );

        bSucces = GetCommModemStatus(psComX->hFileCom,&dwJunction);

		if(bSucces)
		{
			psComX->bRing	=   (dwJunction & MS_RING_ON) ? TRUE:FALSE; 
			psComX->bCts	=	(dwJunction & MS_CTS_ON)  ? TRUE:FALSE;       
			psComX->bDsr	=	(dwJunction & MS_DSR_ON)  ? TRUE:FALSE;       
			psComX->bCd		=	(dwJunction & MS_RLSD_ON) ? TRUE:FALSE;       
		}	

		DevIOAnalyserMsg("               ");										

		if(sComStatut.fCtsHold)
		{
			DevIOAnalyserMsg("Wait CTS..");										
		}

		if(sComStatut.fDsrHold)
		{
			DevIOAnalyserMsg("Wait DSR..");										
		}

		if(sComStatut.fXoffHold)
		{
			DevIOAnalyserMsg("Wait Xoff..");										
		}

		if(sComStatut.fXoffSent)
		{
			DevIOAnalyserMsg("Xoff Sent..");										
		}

		if(sComStatut.cbInQue)
		{
			dwNbCarMaxRead = (DWORD) min(DEVIO_MAX_CAR_RECEIVE,sComStatut.cbInQue ) ;

			// Positionnement de hEvent
			bSucces= WaitCommEvent( psComX->hFileCom,&dwEvenement,&psComX->osLecture);
		}
		else
		{
			dwNbCarMaxRead = (DWORD) DEVIO_MAX_CAR_RECEIVE;
		}
			// on lit les caractères
			bSucces = ReadFile(psComX->hFileCom,
								auchDataReceive,
								dwNbCarMaxRead,
								(LPDWORD)&dwNbByteRead,
								&psComX->osLecture);
			if(dwNbByteRead)
			{
				// affichage des caractères
				DevIOAnalyserLines(DEVIO_ANALYSER_RECEIVE,auchDataReceive,
									(USHORT)dwNbByteRead,
									psComX->bDtr,
									psComX->bDsr,
									psComX->bRing,
									psComX->bCd,
									psComX->bRts,
									psComX->bCts);
				// afficher les temps entre réception et émission
				DevIOAnalyseurTiming(psComX->sChannelSetup.sChannel.aucAddress,DEVIO_UNSIGNIFIANT);

				// on signale de  l'activité pour relancer les DELAI de SURVEILLANCE
				DevIOChannelActivitySuccess(psComX->sChannelSetup.sChannel.aucAddress,DEVIO_UNSIGNIFIANT);

				// copier les caractères  reçus dans un buffer global : 
				// la trame arrive de manière asynchrone donc peut ne pas être complète 
				// en un seul appel : c'est le PB du protocole

				sDevIOStatus.usChannelInterface = DEVIO_OK; // le programme fonctionne !!
				sDevIOStatus.usChannel = DEVIO_OK;

				//Envoi de la requête de retour à l'interface equipement
				usErreur = DevIOLnkEvent(psComX->aucEquipmentInterface,
										 psComX->sChannelSetup.sChannel.aucAddress,
										(ULONG)dwNbByteRead,
										auchDataReceive,
										0L, // ulFlagControl : non utilisé
										sDevIOStatus);

				dwNbByteRead = 0 ; // prochain tour
			}

	}while(TRUE);
}


//
// paramétrage du Port COMx
//
/*

DCBlength 
Length, in bytes, of the DCB structure. 
BaudRate 
Baud rate at which the communications device operates. This member can be an actual baud rate value, or one of the following indexes: 
CBR_110 
CBR_19200
CBR_300 
CBR_38400
CBR_600 
CBR_56000
CBR_1200
CBR_57600
CBR_2400
CBR_115200
CBR_4800
CBR_128000
CBR_9600
CBR_256000
CBR_14400 

fBinary 
Indicates whether binary mode is enabled. Windows does not support nonbinary mode transfers, so this member must be TRUE. 
fParity 
Indicates whether parity checking is enabled. If this member is TRUE, parity checking is performed and errors are reported. 
fOutxCtsFlow 
Indicates whether the CTS (clear-to-send) signal is monitored for output flow control. If this member is TRUE and CTS is turned off, output is suspended until CTS is sent again. 
fOutxDsrFlow 
Indicates whether the DSR (data-set-ready) signal is monitored for output flow control. If this member is TRUE and DSR is turned off, output is suspended until DSR is sent again. 
fDtrControl 
DTR (data-terminal-ready) flow control. This member can be one of the following values. Value Meaning 
DTR_CONTROL_DISABLE Disables the DTR line when the device is opened and leaves it disabled. 
DTR_CONTROL_ENABLE Enables the DTR line when the device is opened and leaves it on. 
DTR_CONTROL_HANDSHAKE Enables DTR handshaking. If handshaking is enabled, it is an error for the application to adjust the line by using the EscapeCommFunction function. 


fDsrSensitivity 
Indicates whether the communications driver is sensitive to the state of the DSR signal. If this member is TRUE, the driver ignores any bytes received, unless the DSR modem input line is high. 
fTXContinueOnXoff 
Indicates whether transmission stops when the input buffer is full and the driver has transmitted the XoffChar character. If this member is TRUE, transmission continues after the input buffer has come within XoffLim bytes of being full and the driver has transmitted the XoffChar character to stop receiving bytes. If this member is FALSE, transmission does not continue until the input buffer is within XonLim bytes of being empty and the driver has transmitted the XonChar character to resume reception. 
fOutX 
Indicates whether XON/XOFF flow control is used during transmission. If this member is TRUE, transmission stops when the XoffChar character is received and starts again when the XonChar character is received. 
fInX 
Indicates whether XON/XOFF flow control is used during reception. If this member is TRUE, the XoffChar character is sent when the input buffer comes within XoffLim bytes of being full, and the XonChar character is sent when the input buffer comes within XonLim bytes of being empty. 
fErrorChar 
Indicates whether bytes received with parity errors are replaced with the character specified by the ErrorChar member. If this member is TRUE and the fParity member is TRUE, replacement occurs. 
fNull 
Indicates whether null bytes are discarded. If this member is TRUE, null bytes are discarded when received. 
fRtsControl 
RTS (request-to-send) flow control. This member can be one of the following values. Value Meaning 
RTS_CONTROL_DISABLE Disables the RTS line when the device is opened and leaves it disabled. 
RTS_CONTROL_ENABLE Enables the RTS line when the device is opened and leaves it on. 
RTS_CONTROL_HANDSHAKE Enables RTS handshaking. The driver raises the RTS line when the "type-ahead" (input) buffer is less than one-half full and lowers the RTS line when the buffer is more than three-quarters full. If handshaking is enabled, it is an error for the application to adjust the line by using the EscapeCommFunction function. 
RTS_CONTROL_TOGGLE Windows NT/2000/XP: Specifies that the RTS line will be high if bytes are available for transmission. After all buffered bytes have been sent, the RTS line will be low. 


fAbortOnError 
Indicates whether read and write operations are terminated if an error occurs. If this member is TRUE, the driver terminates all read and write operations with an error status if an error occurs. The driver will not accept any further communications operations until the application has acknowledged the error by calling the ClearCommError function. 
fDummy2 
Reserved; do not use. 
wReserved 
Reserved; must be zero. 
XonLim 
Minimum number of bytes allowed in the input buffer before flow control is activated to inhibit the sender. Note that the sender may transmit characters after the flow control signal has been activated, so this value should never be zero. This assumes that either XON/XOFF, RTS, or DTR input flow control is specified in fInX, fRtsControl, or fDtrControl. 
XoffLim 
Maximum number of bytes allowed in the input buffer before flow control is activated to allow transmission by the sender. This assumes that either XON/XOFF, RTS, or DTR input flow control is specified in fInX, fRtsControl, or fDtrControl. The maximum number of bytes allowed is calculated by subtracting this value from the size, in bytes, of the input buffer. 
ByteSize 
Number of bits in the bytes transmitted and received. 
Parity 
Parity scheme to be used. This member can be one of the following values. Value Meaning 
EVENPARITY Even 
MARKPARITY Mark 
NOPARITY No parity 
ODDPARITY Odd 
SPACEPARITY Space 

StopBits 
Number of stop bits to be used. This member can be one of the following values. Value Meaning 
ONESTOPBIT 1 stop bit 
ONE5STOPBITS 1.5 stop bits 
TWOSTOPBITS 2 stop bits 

XonChar 
Value of the XON character for both transmission and reception. 
XoffChar 
Value of the XOFF character for both transmission and reception. 
ErrorChar 
Value of the character used to replace bytes received with a parity error. 
EofChar 
Value of the character used to signal the end of data. 
EvtChar 
Value of the character used to signal an event. 
wReserved1 
Reserved; do not use. 
Remarks
When a DCB structure is used to configure the 8250, the following restrictions apply to the values specified for the ByteSize and StopBits members: 

The number of data bits must be 5 to 8 bits. 
The use of 5 data bits with 2 stop bits is an invalid combination, as is 6, 7, or 8 data bits with 1.5 stop bits. 


*/

USHORT DevIoICComXSetup(FILE *hFileCom,PDEVIO_COMX_INFOS psComX,
						_DEVIO_CHANNEL_PARAMETERS sComXParameters)
{
USHORT usErreur = DEVIO_OK;
DCB    sControlBlock ;
BOOL   bSucces;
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
			psComX->bDtr = FALSE ;
			break;
		case DEVIO_DTR_CONTROL_ENABLE :
			sControlBlock.fDtrControl = DTR_CONTROL_ENABLE ;
			psComX->bDtr = TRUE ;
			break;
		case DEVIO_DTR_CONTROL_HANDSHAKE :
			sControlBlock.fDtrControl = DTR_CONTROL_HANDSHAKE ;
			break;
		default:
			sControlBlock.fDtrControl = DTR_CONTROL_ENABLE ;
			psComX->bDtr = TRUE ;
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
			psComX->bRts = FALSE ;
			break;
		case DEVIO_RTS_CONTROL_ENABLE :
			sControlBlock.fRtsControl = RTS_CONTROL_ENABLE ;
			psComX->bRts = TRUE ;
			break;
		case DEVIO_RTS_CONTROL_HANDSHAKE :
			sControlBlock.fRtsControl = RTS_CONTROL_HANDSHAKE ;
			psComX->bRts = FALSE ;
			break;
		case DEVIO_RTS_CONTROL_TOGGLE :
			sControlBlock.fRtsControl = RTS_CONTROL_TOGGLE ;
			psComX->bRts = FALSE ;
			break;
		default:
			sControlBlock.fRtsControl = RTS_CONTROL_TOGGLE ;
			psComX->bRts = FALSE ;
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
		DevIOAnalyseurSetup(sComXParameters);

		// programmation du pilote COMx
		if(!SetCommState(hFileCom, &sControlBlock ) )
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
			
			// affichage de l'erreur avec tempo pour lecture
			DevioDisplayGetLastError("Setup set driver ");
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
		
		// affichage de l'erreur avec tempo pour lecture
		DevioDisplayGetLastError("Setup get driver state ");
	}

return(usErreur);
}

//
// Obtenir l'indice d'un ComX en fonction de son X.. (X n'est pas l'indice dans le contexte de l'IC
//
PDEVIO_COMX_INFOS DevIoICGetInfosComX(PSZ pszAddressChannel)
{
INT		iIndicePort;
PSZ		pszComX;
INT     iNumeroPort;
 PDEVIO_COMX_INFOS psInfosComX;

	psInfosComX = NULL;

	// on extrait le numéro de port (attention le 0 n'existe pas)
	pszComX = strstr(pszAddressChannel,PREFIXE_ADR_CANAL_RSXXX);

	if(pszComX)
	{
		// 
		iNumeroPort = atoi((pszComX + strlen(PREFIXE_ADR_CANAL_RSXXX)));

		// rechercher un indice de port libre.
		iIndicePort =0 ;
		while((sDevIoIC.sComX[iIndicePort].iNumeroPort != iNumeroPort ) && (iIndicePort < DEVIO_ICMAX_COMX ) )
		{
			iIndicePort++;
		}

		if(iIndicePort < DEVIO_ICMAX_COMX )
		{
			psInfosComX = &sDevIoIC.sComX[iIndicePort];
		}
	}

return(psInfosComX);
}


/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICRs232									*
*	 Nom Fonction			: DevIORs232Connection					        *
*																			*
*****************************************************************************
*																			*
*	 Description  :	Gère la connexion d'un équipement						*
*	Au sens de la RSxxx, les équipements sont forcément conectés !! sauf	*
*	S'iln'y a pas de câble détecté et détectable !!	(teste du DSR)			*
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
USHORT	DevIoICConnection( PDEVIO_SRV_CNX pCnx, BOOL bDemandSrv )
{
USHORT usErreur = DEVIO_OK;
USHORT usIdCnx;
PDEVIO_COMX_INFOS psComX ;

    //sauvegarde du context de connexion 
   if( bDemandSrv )
	  sDevIoIC.sSrvCnx = *pCnx;

   if( sDevIoIC.bOpen )
   {
		DevIOAnalyserInformations(1,"						");
	  	
		DevIOAnalyserInformations(0,"Connect <%s> @Call<%s> @Eq<%s> on <%s>                    ",
										  pCnx->aucEquipmentName,
										  pCnx->aucEquipmentCallAddress,
										  pCnx->aucEquipmentAddress,
										  pCnx->sChannel.aucAddress);

	  	psComX = DevIoICGetInfosComX(pCnx->sChannel.aucAddress);

	  	if(psComX)
	  	{
	  		// Réserver un contexte de connexion (TIMER TEMPS ENVELOPPE ET INACTIVITE)
	  		if(DevIOCnxAlloc(pCnx,&usIdCnx))
	  		{
				  //Signaler la connection
				  sDevIoIC.bConnect = TRUE ;

				  // Contexte OK
				  // Indiquer de l'activité sur cette connexion : les TIMER s'enclenchent
				  DevIOCnxSuccess(pCnx,DEVIO_UNSIGNIFIANT,NULL);
				  
				  // Status de traitement
				  pCnx->sHeader.sStatus.usBoard = DEVIO_OK;
				  pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
				  pCnx->sHeader.sStatus.usChannel = DEVIO_CONNECTION;

				  // Récupération du nom de l'interface equipement avec laquelle il faut communiquer
				  strcpy(psComX->aucEquipmentInterface, pCnx->aucEquipmentInterfaceName);

				  // adopter les paramètres de la connexion courante
				  // appliquer les paramètres de connexion sur ce port
				  usErreur = DevIoICComXSetup(psComX->hFileCom,psComX,pCnx->sChannelParameters );
	  		}
	  		else
	  		{
				  // pas de contexte de connexion dispo 
				  DevIOAnalyserInformations(1,"Connect Error (1)...   ");								
				  pCnx->sHeader.sStatus.usChannel = DEVIO_NOT_AVAILABLE;
	  		}
	  	}
	  	else
	  	{
	  		DevIOAnalyserInformations(1,"Connect Error (2)...   ");								
	  		// pas de port de ce numéro : Anormal !!
	  		pCnx->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR ;
	  	}

		if( !bDemandSrv && psComX )
		{
			//Remonte de l'etat de la connexion en non solicite
		 	DevIOReqSend(sDevIoIC.aucServerName, DEVIO_RID_UNSOLLICITED_CONNECTION,
						   psComX, sizeof(DEVIO_SRV_CNX), DEVIO_PRIORITY_MIDLE_HIGHT);
		}
   }
   else
   {
	  	DevIOAnalyserInformations(0,"Not Open; Connect <%s> @Call<%s> @Eq<%s> on <%s>       ",
										  pCnx->aucEquipmentName,
										  pCnx->aucEquipmentCallAddress,
										  pCnx->aucEquipmentAddress,
										  pCnx->sChannel.aucAddress);

	  // Status de traitement
	  pCnx->sHeader.sStatus.usBoard = DEVIO_OK;
	  pCnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	  pCnx->sHeader.sStatus.usChannel = DEVIO_CONNECTION;//DEVIO_HARDWARE_FAILURE;
   }

return(usErreur);
}

//
//Ouverture du port
//
VOID ThreadDevIOInit(PINT piIndicePort)
{
USHORT usErreur = DEVIO_OK;

   do
   {
	  do
	  {
		 if(!sDevIoIC.bOpen)
		 {
			sDevIoIC.sComX[*piIndicePort].hFileCom  = 
					 CreateFile(sDevIoIC.sComX[*piIndicePort].sChannelSetup.sChannel.aucAddress,
									GENERIC_READ          // Accès en lecture
								  | GENERIC_WRITE,        // Accès en écriture
									FILE_SHARE_READ       // Accès en lecture permis
								   |FILE_SHARE_WRITE,     // Accès en écriture permis
									NULL,                 // Aucun attributs
									OPEN_EXISTING,
									FILE_ATTRIBUTE_NORMAL 
								  | FILE_FLAG_OVERLAPPED, // Fichier de type
									NULL);                // OVERLAPPED  
					 Sleep(500);
		 }
		 else
		 {
			Sleep(10000);
		 }
	  }while(sDevIoIC.sComX[*piIndicePort].hFileCom == INVALID_HANDLE_VALUE && !G_bClose);

	  if( !sDevIoIC.bOpen )
	  {
		 if(sDevIoIC.sComX[*piIndicePort].hFileCom)
		 {
			// appliquer les paramètres par défaut sur ce port
			usErreur = DevIoICComXSetup(sDevIoIC.sComX[*piIndicePort].hFileCom,
					 &sDevIoIC.sComX[*piIndicePort],
					 sDevIoIC.sComX[*piIndicePort].sChannelSetup.sChannelParameters );

			if(!usErreur)
			{
			   // port ouvert et configuré
			   memset( &sDevIoIC.sComX[*piIndicePort].osLecture ,0, sizeof( OVERLAPPED ) ) ;
			   memset( &sDevIoIC.sComX[*piIndicePort].osEcriture,0, sizeof( OVERLAPPED ) ) ;


			   sDevIoIC.sComX[*piIndicePort].osLecture.hEvent = 
						   CreateEvent(NULL,    // Pas d'attributs de sécurité.
									   TRUE,    // Reset manuel
									   FALSE,   // Etat initial
									   NULL ) ; // Pas de nom.

			   sDevIoIC.sComX[*piIndicePort].osEcriture.hEvent = 
						   CreateEvent(NULL,    // Pas d'attributs de sécurité.
									   TRUE,    // Reset manuel
									   FALSE,   // Etat initial
									   NULL ) ; // Pas de nom.

			   // on lance le thread d'écoute de réception (signaux et caractères)
			   sDevIoIC.sComX[*piIndicePort].hThread = CreateThread( (LPSECURITY_ATTRIBUTES) NULL,
								 0, 
								 (LPTHREAD_START_ROUTINE)ThreadDevIOReceiveRs232,
								 (LPVOID)&sDevIoIC.sComX[*piIndicePort],
								 0,
								 &sDevIoIC.sComX[*piIndicePort].dwThreadID );

			   if(sDevIoIC.sComX[*piIndicePort].hThread)
			   {
					 //Port ouvert
					 sDevIoIC.bOpen = TRUE;

					 // Définition de la priorité du thread : 
					 SetThreadPriority( sDevIoIC.sComX[*piIndicePort].hThread,THREAD_PRIORITY_HIGHEST) ;


					 DevIOAnalyserInformations(0,"OPEN <%s>                     ",
						   sDevIoIC.sComX[*piIndicePort].sChannelSetup.sChannel.aucAddress);
					 
					 sDevIoIC.sComX[*piIndicePort].sChannelSetup.sHeader.sStatus.usChannel = DEVIO_OK;
					 sDevIoIC.sComX[*piIndicePort].sChannelSetup.sHeader.sStatus.usChannelInterface = DEVIO_OK;
			   }
			   else
			   {
					 DevIOAnalyserInformations(1,"Open Error (5)...   ");								
					 sDevIoIC.sComX[*piIndicePort].sChannelSetup.sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
					 sDevIoIC.sComX[*piIndicePort].sChannelSetup.sHeader.sStatus.usChannelInterface = DEVIO_SYSTEM_ERROR;
					 Sleep(3000); // pour temps de lecture...
			   }
			}
			else
			{
			   DevIOAnalyserInformations(1,"Open Error (4)...   ");								
			   sDevIoIC.sComX[*piIndicePort].sChannelSetup.sHeader.sStatus.usChannel = DEVIO_BAD_PARAMETERS;
			   sDevIoIC.sComX[*piIndicePort].sChannelSetup.sHeader.sStatus.usChannelInterface = DEVIO_OK;
			}
		 }
		 else
		 {
			// echec ouverture port
			DevIOAnalyserInformations(1,"Open Error (3)...   ");								
			sDevIoIC.sComX[*piIndicePort].sChannelSetup.sHeader.sStatus.usChannel = DEVIO_ERROR_OPEN;
			sDevIoIC.sComX[*piIndicePort].sChannelSetup.sHeader.sStatus.usChannelInterface = DEVIO_OK;
		 }

		 //
	  	
	  	DevIOReqSend(sDevIoIC.aucServerName, DEVIO_RID_STATUS,
						&sDevIoIC.sComX[*piIndicePort].sChannelSetup, 
						sizeof(DEVIO_SRV_INIT_INTERFACE_CHANNEL), DEVIO_PRIORITY_MIDLE_HIGHT);

		if(!sDevIoIC.bConnect)
			DevIoICConnection(&sDevIoIC.sSrvCnx, FALSE);
	  }

   }while(!G_bClose);
}

// 
//	Initialisation de l'interface canal Rsxxx
//

USHORT	DevIoICInitialisation( PDEVIO_SRV_INIT_INTERFACE_CHANNEL pChannelInit )
{
USHORT	usErreur = DEVIO_OK;
PSZ		pszComX;
INT		iIndicePort;
HANDLE	hThreadInit;
DWORD	dwThreadIDInit;

	// initialisation des statuts en retour
	pChannelInit->sHeader.sStatus.usBoard = DEVIO_OK;

	// mémorisation des données d'initialisation par défaut
	
	// on extrait le numéro de port (attention le 0 n'existe pas)
	pszComX = strstr(pChannelInit->sChannel.aucAddress,PREFIXE_ADR_CANAL_RSXXX);

	if(pszComX)
	{
		// rechercher un indice de port libre.
		iIndicePort =0 ;
		while((sDevIoIC.sComX[iIndicePort].iNumeroPort != 0 ) && (iIndicePort < DEVIO_ICMAX_COMX ) )
		{
			iIndicePort++;
		}

		if(iIndicePort < DEVIO_ICMAX_COMX )
		{
		   sDevIoIC.sComX[iIndicePort].iIndicePort = iIndicePort;

			// on obtient le Numéro de port  X de "ComX"
			sDevIoIC.sComX[iIndicePort].iNumeroPort = atoi(pszComX + strlen(PREFIXE_ADR_CANAL_RSXXX));

			// mémoriser les données d'initialisation
			sDevIoIC.sComX[iIndicePort].sChannelSetup = *pChannelInit;

			//Lancement d'un thread pour l'ouverture du port
			//Celui ci peut ne pas etre "present"
		 	hThreadInit = CreateThread((LPSECURITY_ATTRIBUTES)NULL, 0, 
							  		   (LPTHREAD_START_ROUTINE)ThreadDevIOInit,
							  		   &sDevIoIC.sComX[iIndicePort].iIndicePort,
							  		   0, &dwThreadIDInit);

			if( hThreadInit == INVALID_HANDLE_VALUE )
			{
			   DevIOAnalyserInformations(1,"Open Error (6)...   ");								
			   pChannelInit->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
			   pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_SYSTEM_ERROR;
			}
			else
			{
			   DevIOAnalyserInformations(1,"Wait Open...   ");
			   usErreur = DEVIO_OK;
			   pChannelInit->sHeader.sStatus.usChannel = DEVIO_OK;//DEVIO_BUSY;
			   pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;
			}
		}
		else
		{
			DevIOAnalyserInformations(1,"Open Error (2)...   ");								
			pChannelInit->sHeader.sStatus.usChannel = DEVIO_TOO_SMALL;
			pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;
		}
	}
	else
	{
		DevIOAnalyserInformations(1,"Open Error (1)...   ");								
		pChannelInit->sHeader.sStatus.usChannel = DEVIO_BAD_CONFIG;
		pChannelInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;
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
PDEVIO_COMX_INFOS psComX ;

	DevIOAnalyserInformations(0,"Disconnect <%s> @Call<%s> @Eq<%s> on <%s>                    ",
									pDcnx->aucEquipmentName,
									pDcnx->aucEquipmentCallAddress,
									pDcnx->aucEquipmentAddress,
									pDcnx->sChannel.aucAddress);

	psComX = DevIoICGetInfosComX( pDcnx->sChannel.aucAddress);

	if(psComX)
	{
	  	 //Signaler la deconnection
	  	 sDevIoIC.bConnect = sDevIoIC.bOpen = FALSE;

		// Status de traitement
		pDcnx->sHeader.sStatus.usBoard = DEVIO_OK;
		pDcnx->sHeader.sStatus.usChannelInterface = DEVIO_OK;

		pDcnx->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;

		// libérer le conacTexte de cette connexion
		DevIOCnxFree(pDcnx,DEVIO_UNSIGNIFIANT);

		// repli par défaut
		DevIOAnalyseurSetup(psComX->sChannelSetup.sChannelParameters);
	}
	else
	{
		// pas de port de ce numéro : Anormal !!
		pDcnx->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR ;

		DevIOAnalyserInformations(1,"Disconnect Error ...   ");								
	}

return(usErreur);
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIOICRs232									*
*	 Nom Fonction			: DevIoICSend									*
*																			*
*****************************************************************************
*																			*
*	 Description  :	Permet d'écrire un flux d''octets vers un ports COMx	*
*	
*																			*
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
DWORD		dwNbreEmis,dwNombre,dwJunction;
BOOL	bSucces=FALSE;
PDEVIO_COMX_INFOS psComX ;


   if( sDevIoIC.bOpen )
   {
	  	DevIOAnalyserMsg("Send.....");

	  	dwNbreEmis = 0 ;

	  	psComX = DevIoICGetInfosComX(pSend->aucChannelAddress);

	  	if(psComX)
	  	{
	  		// l'interface canal indique qu'il y a de l'activité sur le canal
	  		// on précise le canal ou son ID de connexion si connu. dans notre cas, on ne travaille
	  		// qu'avec l'adresse canal.
	  		DevIOChannelActivitySuccess(pSend->aucChannelAddress,DEVIO_UNSIGNIFIANT);

			  bSucces = GetCommModemStatus(psComX->hFileCom,&dwJunction);

	  		if(bSucces)
	  		{
				  psComX->bRing	=   (dwJunction & MS_RING_ON) ? TRUE:FALSE; 
				  psComX->bCts	=	(dwJunction & MS_CTS_ON)  ? TRUE:FALSE;       
				  psComX->bDsr	=	(dwJunction & MS_DSR_ON)  ? TRUE:FALSE;       
				  psComX->bCd		=	(dwJunction & MS_RLSD_ON) ? TRUE:FALSE;       
	  		}	

	  		// Ecriture des données sur le port
	  		bSucces  = WriteFile( psComX->hFileCom, 
									(LPSTR)pSend->abyFrame,
									(DWORD)pSend->ulNumberOfByte,
									(LPDWORD)&dwNbreEmis,
									&psComX->osEcriture) ;

	  		// On attend la fin de l'émission.
	  		GetOverlappedResult(psComX->hFileCom,
							  	 &psComX->osEcriture,
							  	 &dwNombre,
							  	 TRUE) ;

	  		DevIOAnalyserLines(DEVIO_ANALYSER_SEND,pSend->abyFrame,
							  		(USHORT)pSend->ulNumberOfByte,
							  		psComX->bDtr,
							  		psComX->bDsr,
							  		psComX->bRing,
							  		psComX->bCd,
							  		psComX->bRts,
							  		psComX->bCts);
	  		// afficher les temps entre réception et émission
	  		DevIOAnalyseurTiming(psComX->sChannelSetup.sChannel.aucAddress,DEVIO_UNSIGNIFIANT);


	  		if(dwNombre != dwNbreEmis)
	  		{
				  usErreur = DEVIO_HARDWARE_FAILURE ;
	  		}

			  bSucces = GetCommModemStatus(psComX->hFileCom,&dwJunction);

	  		if(bSucces)
	  		{
				  psComX->bRing	=   (dwJunction & MS_RING_ON) ? TRUE:FALSE; 
				  psComX->bCts	=	(dwJunction & MS_CTS_ON)  ? TRUE:FALSE;       
				  psComX->bDsr	=	(dwJunction & MS_DSR_ON)  ? TRUE:FALSE;       
				  psComX->bCd		=	(dwJunction & MS_RLSD_ON) ? TRUE:FALSE;       

				  DevIOAnalyserLines(DEVIO_ANALYSER_SEND,pSend->abyFrame,
							  		(USHORT)0,
							  		psComX->bDtr,
							  		psComX->bDsr,
							  		psComX->bRing,
							  		psComX->bCd,
							  		psComX->bRts,
							  		psComX->bCts);
	  		}

	  	}
	  	else
	  	{
	  		usErreur = DEVIO_ILLEGAL;
	  	}

	  	// l'IE veut un ack de l'émission
	  	if(usRid == DEVIO_RID_SEND_WITH_ACK)
	  	{
	  		// compléter les statuts
	  		pSend->sStatus.usChannelInterface = DEVIO_OK;

	  		// compléter le nombre de caractères émis réellement.
	  		//
	  		pSend->ulNumberOfByteSend = (ULONG)dwNbreEmis ;

	  		pSend->sStatus.usChannel =  usErreur ;
	  	}
   }
   else
   {
	  	// l'IE veut un ack de l'émission
	  	if(usRid == DEVIO_RID_SEND_WITH_ACK)
		{
			pSend->sStatus.usChannelInterface = DEVIO_OK;
			pSend->ulNumberOfByteSend = 0;
			pSend->sStatus.usChannel = DEVIO_HARDWARE_FAILURE;
		}
   }

return(DEVIO_OK); // pour ne pas sortir de la tache
}

/****F0**********************************************************************
*																			*
*	 Nom Module/Sous Module : DevIORs232									*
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

return (usErreur);
}

USHORT DevIoICClose(VOID)
{
USHORT usErreur = DEVIO_OK ;

	DevIOAnalyserMsg("IOCTRL.....");

	// on ferme l'ensemble des ports de communication initialisés.

/*
	// Arrêt du thread de lecture
    TerminateThread(pPortInfo->hThread,0);
    
    // Fermeture du driver:
    CloseHandle(pPortInfo->hFile);
*/

return (usErreur);
}

/********************************************************************************
*									MAIN										*
********************************************************************************/
VOID main(INT Argc,CHAR *Argv[] )
{
USHORT usCmp =0 ;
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

	// processus "temps réel"
/*	SetPriorityClass(GetCurrentProcess (),        // handle to process
					REALTIME_PRIORITY_CLASS);   // priority class

*/

	// pour la simulation
	sDevIoIC.usNbMaxConnect=1;		// par défaut 1 connexions à la fois

	strcpy(auchModeAnalyseur,DEVIO_ANALYSER_TXRX); // précise le mode ligne Tx Rx par défaut	


	// l'interface est lancée par le serveur DevIO 
	// elle reçoit un ensemble d'arguments prédéfinis et un ensemble d'arguments libres
	// renseignés ans DevIO Studio
	while(usCmp < Argc)
	{
		if(stricmp(Argv[usCmp],"-SERVER")==0)
		{
			// les interfaces canaux reçoivent en argument le nom du serveur DEVIO
			// Ce nom doit être mémorisé. car il peut être dynamique (plusieurs serveurs
			// dur une même machine.
			strcpy(sDevIoIC.aucServerName,Argv[usCmp+1]);

		}

		if(stricmp(Argv[usCmp],"-NAME")==0)
		{
			// les interfaces canaux reçoivent en argument leur nom (spécifié dans la DB
			// en configuration par l'utilisateur).
			// Ce nom doit être mémorisé.
			strcpy(sDevIoIC.aucName,Argv[usCmp+1]);

			// il faut s'enregistrer dans DEVIO. fonction du KIT
			usError = DevIOOpen(sDevIoIC.aucName,sDevIoIC.aucServerName);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-HANDLE")==0)
		{
			// les canaux reçoivent en argument leur handle, pour information
			// Le HANDLE est lisible dans le fichier "Dictionnary.txt", généré sous le 
			// répertoire des binaires de la base.
			// Mémorisation facultative
			sDevIoIC.hHandle=atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-NUMBER")==0)
		{
			// les canaux reçoivent en argument leur indexe dans le type 
			// DEVIO_CHANNEL. Pour information: mémorisation facultative
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-NBCNX")==0)
		{
			// L'interface chanal peut supportée N connexions simultanées (pour le FUTUR, DEVIO
			// n'exploite pas cette possibilité actuellement...)
			sDevIoIC.usNbMaxConnect = atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-ASCII")==0)
		{
			// L'interface chanal peut supportée N connexions simultanées (pour le FUTUR, DEVIO
			// n'exploite pas cette possibilité actuellement...)
			sDevIoIC.bAcsii = TRUE;
		}

		if(stricmp(Argv[usCmp],"-D")==0)
		{
			strcpy(auchModeAnalyseur,Argv[usCmp+1]); // précise le mode ligne Tx Rx par défaut	
			usCmp += 1 ;
		}

		if(stricmp(Argv[usCmp],"-DISORDER")==0)
		{
			sDevIoIC.bDisorder = TRUE ; // précise le mode "perturbations aléatoires", pour tests...
			sDevIoIC.usModuloDisturbation =  atoi(Argv[usCmp+1]);
			usCmp += 1 ;
		}

	usCmp += 1 ;	
	}

	// pour faire joli, un peu de couleurs..
	sprintf(auchAnalyseur,"%s %s",sDevIoIC.aucName,TXT_ANALYSEUR);

	// afficher la fenêtre analyseur de lignes
	DevIOAnalyserSet(auchAnalyseur, TXT_VERSION);
	// afficher la fenêtre analyseur de lignes

	DevIOAnalyserSet(auchModeAnalyseur,auchAnalyseur );

	// affichage ASCII ou HEXA
	if(sDevIoIC.bAcsii)
	{
		DevIOAnalyseurHexaAscii(DEVIO_ANALYSER_ASCII);
	}
	else
	{
		DevIOAnalyseurHexaAscii(DEVIO_ANALYSER_HEXA);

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
							DevIoICInitialisation(pRequest);
							//
							// On émet le compte rendu en retournant la requête complètée
							// Fonction du KIT
							usError = DevIOReqSend(sDevIoIC.aucServerName,
												usRid,pRequest,usLength,usPriority);
							break;
						case DEVIO_RID_CONNECTION :
							//
							// demande de connexion du canal à un équipement distant
							DevIoICConnection(pRequest, TRUE);
							//
							// On émet le compte rendu en retournant la requête complète
							// Fonction du KIT
							usError = DevIOReqSend(sDevIoIC.aucServerName,
												usRid,pRequest,usLength,usPriority);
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
							break;

						case DEVIO_RID_SEND_WITH_NO_ACK :
							//
							// Demande d'émission d'un flux d'octets. L'émission est demandée
							// sans acquittement de fin d'émision.

							// La demande provient d'une interface d'échange : il n'y pas 
							// d'acquittement du serveur DEVIO
							usError = DevIoICSend(usRid,pRequest);
							break;

						case DEVIO_RID_SEND_WITH_ACK :
							//
							// Demande d'émission d'un flux d'octets. L'émission est demandée
							// avec émision d'un acquittement en fin d'émission.

							// La demande provient d'une interface d'échange : il n'y pas 
							// d'acquittement du serveur DEVIO
							usError = DevIoICSend(usRid,pRequest);

							break;

						case DEVIO_RID_IOCTRL :
							//
							// Pour controller le canal avec différents modes de fonctionnement
							//
							// La demande provient d'une interface d'échange : il n'y pas 
							// d'acquittement du serveur DEVIO

							usError =  DevIoICIoControl(usRid,pRequest);						
							break;

						case DEVIO_RID_STOP :
							 //Pour sortir du thread de connexion
						    G_bClose = TRUE;
							//
							// arret de DevIO => arrêt des interfaces
							DevIoICClose();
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
					DevIOMemFree(pRequest);
				}
			}

		}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

		// libération des conacTexte des CONNECTION;
		DevIOCnxFreeContext();

		// on se désenregistre de DEVIO.
		DevIOClose();
	}
}
