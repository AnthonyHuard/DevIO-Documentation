
/******************************************************************************/
//
// NOM DU FICHIER: DevIOICTapiReceive.C			
//								
//   COMMENTAIRES:				
//
//	Interface Canal TAPI DEVIO
//
//	Gestion des réception de caractères sur un por TAPI connecté.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	DevIOApi, DevIOKit, ServNT
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette - E.DECKE - 03/06/03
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

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOICTapi.h"

#define     SIZE_INPUT_BUFFER   ((DWORD)4096)
#define     SIZE_OUTPUT_BUFFER  ((DWORD)4096)

#define COM_WRITE_TIMEOUT_CONSTANT	5000

#define DEVIO_MAX_CAR_RECEIVE	256	// buffer de recéption interne

extern UCHAR AddParityBit(UCHAR in);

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
	DevIOAnalyserMsg(" %s Error (%s) ",pszMessage,lpMsgBuf);				

	// Free the buffer.
	LocalFree( lpMsgBuf );
}



VOID DevIOSignalJunction(DWORD dwSignalState)
{
_DEVIO_STATUS	sDevIOStatus;	

	// tout à zéro pour ne pas avoir de status aberrant.
	memset(&sDevIOStatus,0,sizeof(sDevIOStatus) );

	if((dwSignalState & MS_DSR_ON ) &&
		!sDevIoContext.abySigJunction[DEVIO_DSR])
	{
		sDevIoContext.abySigJunction[DEVIO_DSR] = TRUE ;
		DevIOAnalyserMsg(" DSR_ON ");
	}
	else if(sDevIoContext.abySigJunction[DEVIO_DSR])
	{
		if(sDevIoContext.bScreen)
		DevIOAnalyserMsg(" DSR_OFF ");
	}

	if((dwSignalState & MS_CTS_ON ) &&
		!sDevIoContext.abySigJunction[DEVIO_CTS])
	{
		sDevIoContext.abySigJunction[DEVIO_CTS] = TRUE ;
		DevIOAnalyserMsg(" CTS_ON ");
	}
	else if(sDevIoContext.abySigJunction[DEVIO_CTS])
	{
		sDevIoContext.abySigJunction[DEVIO_CTS] = FALSE ;
		DevIOAnalyserMsg(" CTS_OFF ");
	}

	if( ( dwSignalState & MS_RING_ON ) && 
		!sDevIoContext.abySigJunction[DEVIO_RING])
	{
		sDevIoContext.abySigJunction[DEVIO_RING] = TRUE ;
		DevIOAnalyserMsg(" RING_ON ");
	}
	else if(!sDevIoContext.abySigJunction[DEVIO_RING])
	{
		sDevIoContext.abySigJunction[DEVIO_RING] = FALSE ;
		DevIOAnalyserMsg(" RING_OFF ");
	}

	if (( dwSignalState & MS_RLSD_ON )&& !sDevIoContext.abySigJunction[DEVIO_CD])
	{
		sDevIoContext.abySigJunction[DEVIO_CD] = TRUE ;
		DevIOAnalyserMsg(" RLSD_ON");
	}
	else if(!sDevIoContext.abySigJunction[DEVIO_CD])
	{
		sDevIoContext.abySigJunction[DEVIO_CD] = FALSE ;
		DevIOAnalyserMsg(" RLSD_OFF");
	}
}

USHORT usLastChannelStatus;

VOID DevIONotifyChannelStatus(USHORT usStatus)
{
DEVIO_SRV_STATUS sSrvStatus;

	if(usLastChannelStatus != usStatus)
	{
		memset(&sSrvStatus,0,sizeof(sSrvStatus));

		// identité de l'objet pour le serveur
		sSrvStatus.sObjectId.hObjectHandle		= sDevIoContext.hHandle ;
		sSrvStatus.sObjectId.usObjectType	= DEVIO_CHANNEL ;
		strcpy(sSrvStatus.sObjectId.aucName,"");
		
		sSrvStatus.bHeritage = FALSE ;

		sSrvStatus.sStatus.usChannel = usStatus ;

		DevIOAnalyserMsg(" Status: <%s> ",DevIOStatus2Text(usStatus) );

		// et faire suivre au serveur
		DevIOReqSend(sDevIoContext.aucServerName,DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
								DEVIO_PRIORITY_MIDLE_LOW);
	
		// pour changement de status suivant
		usLastChannelStatus = usStatus ;
	}
}



DWORD WINAPI ThreadReceive(LPVOID lpParameter)
{
UCHAR	auchDataReceive[DEVIO_MAX_CAR_RECEIVE+1]; // buffer de réception
_DEVIO_STATUS sDevIOStatus;
USHORT usErreur;
DWORD   dwNbCarMaxRead,dwNbByteRead;
COMSTAT sComStatut;
DWORD dwErrCom,dwEvenement,dwJunction ;
BOOL	bSucces;
DWORD dwHandleSignaled;
INT i;
	
	dwJunction = 0 ;

	DevIOAnalyserMsg("Reception started !! ");

    bSucces = SetCommMask( sDevIoContext.hPortCom,
					EV_RXCHAR | EV_RX80FULL);     

	// Reste t'il des caractères à lire ?
	ClearCommError(sDevIoContext.hPortCom,&dwErrCom, &sComStatut ) ;

	do{
		dwEvenement = 0 ;
	
		// On se met en attente bloquante de caractères sur la voie de communication:
		
		// on amorce les événements...
		bSucces = WaitCommEvent( sDevIoContext.hPortCom,&dwEvenement,&sDevIoContext.osLecture);

		if((!bSucces)&&(GetLastError() == ERROR_IO_PENDING))
		{
			// Il n'y a pas d'événement en attente:
			// Attente bloquante de caractères sur la voie de communication.
			dwHandleSignaled =  WaitForSingleObject( sDevIoContext.osLecture.hEvent,
														INFINITE ); 
			switch(dwHandleSignaled) 
			{ 
			case WAIT_OBJECT_0:
				bSucces = GetOverlappedResult(sDevIoContext.hPortCom,
									&sDevIoContext.osLecture,
									&dwNbByteRead,
									FALSE );
				ResetEvent( sDevIoContext.osEcriture.hEvent );
				break;
			}
		}

		if ( !bSucces )
		{
			DevIOAnalyserMsg("WaitCommEvent Fail  %u",GetLastError());
			break;
		}
		while (1)
		{
			// Reste t'il des caractères à lire ?
			if(ClearCommError(sDevIoContext.hPortCom,&dwErrCom, &sComStatut ) )
			{

				DevIOAnalyserMsg("Event %lu..  dwNbByteRead %lu (WaitCommEvent or GetOverlappedResult=%u)",
					dwErrCom,dwNbByteRead,bSucces);										

				if(!dwErrCom)
				{
					sDevIOStatus.usChannel = DEVIO_OK;
				}
				else  if (dwErrCom & CE_RXPARITY)   
				{
					DevIOAnalyserError("<Parity error>        ");								
					sDevIOStatus.usChannel = DEVIO_PARITY_ERROR;
				}
				else if (dwErrCom & CE_OVERRUN)   
				{
					DevIOAnalyserError("<Overrun error>        ");								
					sDevIOStatus.usChannel = DEVIO_OVERRUN_ERROR;
				}
				else if (dwErrCom & CE_FRAME)   
				{
					DevIOAnalyserError("<Framing error>        ");								
					sDevIOStatus.usChannel = DEVIO_FRAMING_ERROR;
				}
				else
				{
					DevIOAnalyserError("<Receive error ?>       ");								
					sDevIOStatus.usChannel = DEVIO_NO_OK;
				}

				DevIONotifyChannelStatus(sDevIOStatus.usChannel );

				//bSucces = GetCommModemStatus(sDevIoContext.hPortCom,&dwJunction);
				bSucces = TRUE;

				if(bSucces)
				{
					sDevIoContext.bRing	=   (dwJunction & MS_RING_ON) ? TRUE:FALSE; 
					sDevIoContext.bCts	=	(dwJunction & MS_CTS_ON)  ? TRUE:FALSE;       
					sDevIoContext.bDsr	=	(dwJunction & MS_DSR_ON)  ? TRUE:FALSE;       
					sDevIoContext.bCd		=	(dwJunction & MS_RLSD_ON) ? TRUE:FALSE;       
				}	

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

					// on lit les caractères
					bSucces = ReadFile(sDevIoContext.hPortCom,
										auchDataReceive,
										dwNbCarMaxRead,
										(LPDWORD)&dwNbByteRead,
										&sDevIoContext.osLecture);

					dwHandleSignaled =  WaitForSingleObject( sDevIoContext.osLecture.hEvent,
																INFINITE ); 
					switch(dwHandleSignaled) 
					{ 
					case WAIT_OBJECT_0:
						bSucces = GetOverlappedResult(sDevIoContext.hPortCom,
											&sDevIoContext.osLecture,
											&dwNbByteRead,
											FALSE );
						ResetEvent( sDevIoContext.osEcriture.hEvent );
						break;
					}

					if(bSucces && dwNbByteRead > 0)
					{
						// affichage des caractères
						DevIOAnalyserLines(DEVIO_ANALYSER_RECEIVE,auchDataReceive,
											(USHORT)dwNbByteRead,
											sDevIoContext.bDtr,
											sDevIoContext.bDsr,
											sDevIoContext.bRing,
											sDevIoContext.bCd,
											sDevIoContext.bRts,
											sDevIoContext.bCts);

						// afficher les temps entre réception et émission
						DevIOAnalyserTiming(sDevIoContext.sChannelInit.sChannel.aucAddress,DEVIO_UNSIGNIFIANT);

						// on signale de  l'activité pour relancer les DELAI de SURVEILLANCE
						DevIOChannelActivitySuccess(sDevIoContext.sChannelInit.sChannel.aucAddress,DEVIO_UNSIGNIFIANT);

						// copier les caractères  reçus dans un buffer global : 
						// la trame arrive de manière asynchrone donc peut ne pas être complète 
						// en un seul appel : c'est le PB du protocole

						for ( i = 0; i <= (INT)dwNbByteRead - 14; ++i )
						{
							if ( strncmp( &auchDataReceive[i], "\r\nNO CARRIER\r\n", 14 ) == 0 )
							{
								DevIOTapiDisconnectionDetected();
								break;
							}
						}

						sDevIOStatus.usChannelInterface = DEVIO_OK; // le programme fonctionne !!

						if ( sDevIoContext.b7pair )
						{
							DWORD i;
							for ( i = 0; i < dwNbByteRead; ++i )
							{
								auchDataReceive[ i ] = ( auchDataReceive[ i ] & 0x7F );
							}
						}

						usErreur = DevIOLnkEvent(sDevIoContext.sCnx.aucEquipmentInterfaceName,
												 sDevIoContext.sChannelInit.sChannel.aucAddress,
												 sDevIoContext.sCnx.aucEquipmentCallAddress,
												(ULONG)dwNbByteRead,
												auchDataReceive,
												0L, // ulFlagControl : non utilisé
												sDevIOStatus);

						dwNbByteRead = 0 ; // prochain tour
					}
					else if(!bSucces)
					{
						DevioDisplayGetLastError("Read ");
					}
				}
				else 
				{
					if ( sDevIOStatus.usChannel != DEVIO_OK )
					{
						usErreur = DevIOLnkEvent(	sDevIoContext.sCnx.aucEquipmentInterfaceName,
													sDevIoContext.sChannelInit.sChannel.aucAddress,
													sDevIoContext.sCnx.aucEquipmentAddress,
													0L,
													auchDataReceive,
													0L, // ulFlagControl : non utilisé
													sDevIOStatus);
					}
					break;
				}
			}
			else
			{
				DevIOAnalyserMsg ("ClearCommError Fail  %u",GetLastError());
				break;
			}
		}
	
	}while(sDevIoContext.hPortCom);

	DevIOAnalyserMsg("Reception release !! ");

return(DEVIO_OK);
}
