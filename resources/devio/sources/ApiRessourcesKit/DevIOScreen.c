/******************************************************************************/
//
// NOM DU FICHIER: devioScreen.C			
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'affichages de messages écrans IE et IC.
// et liaisons.
//	//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/11/2001
//
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_KIT_

#define INCL_BASE

#include <windows.h>	       // déclarations 
#include "nsecure.h"
#include <DIRECT.H>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys/types.h>
#include <sys/timeb.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"
#include "DevIOKitinternal.h"

#include "attribut.h"       // Attributs de couleur.

static BOOL bDevIOScreen;			// traces écran demandées.
static ULONG ulDevIOLogMask = DEVIO_LOG_MASK_ALL;
static FILE *hFileScreenMsgLog;
static UCHAR   auchDevioPathLog[MAX_PATH+1];
static UCHAR   auchDevioPathFileLog[MAX_PATH+1];

// Protection réentrance trace.
static BOOL				bSectionCritique;
static CRITICAL_SECTION	sTraceSection;

#define MAX_LOG_MSG		65535L
#define MAX_LOG_FILE	2
static ULONG  ulLogNbMsg;
static ULONG  ulLogMaxMsg;
static USHORT usLogId;

static time_t ulStartLog = 0UL;

VOID DevIOScreenMsgInternal(USHORT usAttributes, PSZ pszFormat, ...);

static const char* achLevels[] = {
	"BLACK ",
	"BLUE  ",
	"GREEN ",
	"      ",
	"RED   ",
	"      ",
	"YELLOW",
	"GREY  ",
	"LBLUE ",
	"LGREEN",
	"      ",
	"LRED  ",
	"      ",
	"      ",
	"      ",
	"WHITE ",
};

VOID DevIOLogWrite(USHORT usAttributes, PSZ pszMsg, BOOL bflush)
{
CHAR   achPath[MAX_PATH+1];
struct tm *psTime;
struct timeb sFTime;
CHAR aucTime[50];

	// a-t-on paramétré le LOG ?
	if(ulLogMaxMsg)
	{
		if ( ulStartLog == 0UL )
			ulStartLog = time(0);

		ftime(&sFTime);
		psTime = localtime(&sFTime.time);

		sprintf(aucTime,"\n%02u/%02u %02u:%02u:%02u %03u|%5lu|%s|",
					psTime->tm_mday,psTime->tm_mon+1,
					psTime->tm_hour,psTime->tm_min,psTime->tm_sec,sFTime.millitm,
					GetCurrentThreadId(),
					achLevels[usAttributes & 0xf]);

		// Oui.. faut-il tourner..
		if(ulLogNbMsg > ulLogMaxMsg)
		{
			ulLogNbMsg = 0L ;

			// gestion tournante
			if(hFileScreenMsgLog)
			{
				usLogId += 1 ;
				fclose(hFileScreenMsgLog);
				hFileScreenMsgLog = NULL;
			}
		}

		if(hFileScreenMsgLog == NULL )
		{
			// création ou changement de fichier
			sprintf(achPath,"%s_%llu_log%04u.txt",auchDevioPathFileLog,ulStartLog,usLogId);
			hFileScreenMsgLog = fopen(achPath,"wt");
		}

		if(hFileScreenMsgLog)	
		{
			ulLogNbMsg += 1L ;
			// écriture du message
			if(pszMsg[0] == 0xa)
			{
				// retour chariot, donc nouvelle ligne, donc datée au début..
				fprintf(hFileScreenMsgLog,"%s %s",aucTime,&pszMsg[1]);
			}
			else
			{
				fprintf(hFileScreenMsgLog,"%s",pszMsg);
			}

			if (bflush)
				fflush(hFileScreenMsgLog);
		}
	}
}

DEVIO_KIT VOID DevIOScreenMsgLog(BOOL bOn,PSZ pszNameFile,ULONG ulSize)
{
CHAR   achPath[MAX_PATH+1];

	if ( ulStartLog == 0UL )
		ulStartLog = time(0);

	if(bOn)
	{
		if((ulSize > MAX_LOG_MSG) && (ulSize != DEVIO_DEFAULT_LOG_SIZE))
		{
			ulLogMaxMsg = ulSize ;
		}
		else
		{
			// retour au minimum de lignes
			ulLogMaxMsg = MAX_LOG_MSG;
		}

		if(hFileScreenMsgLog)
		{
			fclose(hFileScreenMsgLog);
		}

		sprintf(auchDevioPathFileLog,"%s\\%s",auchDevioPathLog,pszNameFile);

		if(hFileScreenMsgLog == NULL )
		{
			// création ou changement de fichier
			sprintf(achPath,"%s_%llu_log%04u.txt",auchDevioPathFileLog,ulStartLog,usLogId);
			hFileScreenMsgLog = fopen(achPath,"wt");
		}

		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n Log file:  <%s> ",auchDevioPathFileLog);
	}
	else
	{
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n No Log file.. ");

		ulLogMaxMsg = 0L;

		if(hFileScreenMsgLog)
		{
			fclose(hFileScreenMsgLog);
		}
	}
}

DEVIO_KIT VOID DevIOScreenMsgLogMask(ULONG ulMask)
{
	ulDevIOLogMask = ulMask;
}

VOID  DevIOScreenTTY(SHORT   sNbColonne,SHORT   sNbLigne,    WORD    wAttribut,
                              LPSTR   lpstrTitre)
    {
    HANDLE                     hConsole;            /* Handle de la console */
	COORD	                   coordSize ;
    CONSOLE_SCREEN_BUFFER_INFO csbiInfo;            /* Console information */
	DWORD	                   dwDummy;
	COORD	                   coordHome = { 0, 0 };
    SMALL_RECT                 srRect; 


    /* Obtention du handle de la console */
    hConsole = GetStdHandle( STD_OUTPUT_HANDLE );


    /* Définition de la taille de l'écran */
    coordSize.X = sNbColonne;
    coordSize.Y = sNbLigne  ;
    SetConsoleScreenBufferSize( hConsole,coordSize );

    /* affichage plein écran  */        
    srRect.Left      = 0 ;  
    srRect.Right     = sNbColonne -1;
    srRect.Top       = 0 ;
    srRect.Bottom    = sNbLigne   -1;
    SetConsoleWindowInfo(hConsole,TRUE,&srRect );

    /* Obtention de la struture  csbiInfo */
    GetConsoleScreenBufferInfo( hConsole, &csbiInfo );


    /* Affichage du fond de l'écran */     
	FillConsoleOutputAttribute( hConsole,
                                wAttribut,
                                csbiInfo.dwSize.X * csbiInfo.dwSize.Y,
                                coordHome,
                                &dwDummy );

	FillConsoleOutputCharacter( hConsole,
	                            ' ',
	                            csbiInfo.dwSize.X * csbiInfo.dwSize.Y,
	                            coordHome,
	                            &dwDummy );

    if(lpstrTitre != NULL)
    {    
        SetConsoleTitle( lpstrTitre );
    }
}

DEVIO_KIT VOID DevIOScreenSet(BOOL bScreen)
{
	// mémorise le besoin de trace.
	bDevIOScreen = bScreen;

	if(!bSectionCritique)
	{
		bSectionCritique = TRUE ;
		// Initialisation de la section critique
		InitializeCriticalSection(&sTraceSection);
	}
}

DEVIO_KIT VOID DevIOScreenLine(VOID)
{
HANDLE  hConsole;
static BOOL bInit = FALSE;
static UCHAR uchLine[DEVIO_SCREEN_MAX_CAR_LINE+1];
DWORD dwNumberOfCharsWritten;

	if (!bDevIOScreen && ulLogMaxMsg == 0)
		return;

	// Protection réentrance.
	EnterCriticalSection(&sTraceSection);

	if (!bInit)
	{
		uchLine[0] = ' ' ;
		uchLine[1] = 0x0a ;

		memset(&uchLine[2],'_',DEVIO_SCREEN_COLONNES);
		
		uchLine[DEVIO_SCREEN_COLONNES-1] = 0x0a ;
		uchLine[DEVIO_SCREEN_COLONNES] = 0 ;

		bInit = TRUE;
	}

	if(bDevIOScreen)
	{
		/* Obtention du handle de la console */
		hConsole = GetStdHandle( STD_OUTPUT_HANDLE );
		
		SetConsoleTextAttribute(
					hConsole,  // handle to screen buffer
					DEVIO_SCR_WHITE); // text and background colors

		WriteConsole(hConsole,           // handle to screen buffer
					uchLine,            // write buffer
					(DWORD)strlen(uchLine),     // number of characters to write
					&dwNumberOfCharsWritten,  // number of characters written
					NULL);                // reserved
	}

	if (ulLogMaxMsg != 0)
		DevIOLogWrite(DEVIO_SCR_WHITE, uchLine, TRUE);

	// Protection réentrance.
	LeaveCriticalSection(&sTraceSection);
}

VOID DevIOScreenBuffer(USHORT usAttributes, PSZ pszBuffer, BOOL bflush)
{
HANDLE  hConsole;
DWORD dwNumberOfCharsWritten;

	if (!bDevIOScreen && ulLogMaxMsg == 0)
		return;

	EnterCriticalSection(&sTraceSection);

	if (bDevIOScreen)
	{
		// Protection réentrance.
		/* Obtention du handle de la console */
		hConsole = GetStdHandle( STD_OUTPUT_HANDLE );
		
		SetConsoleTextAttribute(
					hConsole,					// handle to screen buffer
					usAttributes);				// text and background colors

		WriteConsole(hConsole,					// handle to screen buffer
					pszBuffer,						// write buffer
					(DWORD)strlen(pszBuffer),		// number of characters to write
					&dwNumberOfCharsWritten,	// number of characters written
					NULL);						// reserved
	}

	if (ulLogMaxMsg != 0)
		DevIOLogWrite(usAttributes, pszBuffer, bflush);
	
	// Protection réentrance.
	LeaveCriticalSection(&sTraceSection);
}

VOID DevIOScreenMsgInternal(USHORT usAttributes, PSZ pszFormat, ...)
{
	va_list argp;
	CHAR acMsg[DEVIO_SCREEN_MAX_CAR_LINE + 1];
	PCHAR buffer = 0;
	size_t bufferSize;

	if (!bDevIOScreen && ulLogMaxMsg == 0)
		return;

	va_start(argp, pszFormat);

	bufferSize = DEVIO_SCREEN_MAX_CAR_LINE;
	buffer = acMsg;

	if (_vsnprintf(buffer, bufferSize, pszFormat, argp) == -1)
	{
		do
		{
			if (buffer != acMsg) DevIOMemFree(buffer);

			bufferSize *= 2;
			buffer = DevIOMemAlloc(bufferSize + 1);
		} while (_vsnprintf(buffer, bufferSize, pszFormat, argp) == -1);
	}

	buffer[bufferSize] = '\0';

	DevIOScreenBuffer(usAttributes, buffer, TRUE);

	if (buffer != 0 && buffer != acMsg)
		DevIOMemFree(buffer);
}

DEVIO_KIT VOID DevIOScreenMsg(USHORT usAttributes, LPCSTR pszFormat, ...)
{
va_list argp;
CHAR acMsg[DEVIO_SCREEN_MAX_CAR_LINE+1];
PCHAR buffer = 0;
size_t bufferSize;

	if (!bDevIOScreen && ulLogMaxMsg == 0)
		return;

#define FOREGROUND	(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED)

	switch (usAttributes & FOREGROUND)
	{
	case 0:
		if ((ulDevIOLogMask & DEVIO_LOG_MASK_BLACK) == 0)
			return;
		break;
	case FOREGROUND_RED:
		if ((ulDevIOLogMask & DEVIO_LOG_MASK_RED) == 0)
			return;
		break;
	case FOREGROUND_GREEN:
		if ((ulDevIOLogMask & DEVIO_LOG_MASK_GREEN) == 0)
			return;
		break;
	case FOREGROUND_BLUE:
		if ((ulDevIOLogMask & DEVIO_LOG_MASK_BLUE) == 0)
			return;
		break;
	case FOREGROUND_GREEN | FOREGROUND_RED:
		if ((ulDevIOLogMask & DEVIO_LOG_MASK_YELLOW) == 0)
			return;
		break;
	case FOREGROUND_BLUE | FOREGROUND_RED:
		if ((ulDevIOLogMask & DEVIO_LOG_MASK_MAGENTA) == 0)
			return;
		break;
	case FOREGROUND_BLUE | FOREGROUND_GREEN:
		if ((ulDevIOLogMask & DEVIO_LOG_MASK_CYAN) == 0)
			return;
		break;
	case FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED:
		if ((ulDevIOLogMask & DEVIO_LOG_MASK_WHITE) == 0)
			return;
		break;
	}

	va_start(argp,pszFormat);

	bufferSize = DEVIO_SCREEN_MAX_CAR_LINE;
	buffer = acMsg;

	if ( _vsnprintf(buffer, bufferSize, pszFormat, argp) == -1 )
	{
		do
		{
			if ( buffer != acMsg ) DevIOMemFree(buffer);

			bufferSize *= 2;
			buffer = DevIOMemAlloc(bufferSize + 1);
		}
		while ( _vsnprintf(buffer, bufferSize, pszFormat, argp) == -1 );
	}

	buffer[bufferSize] = '\0';

	DevIOScreenBuffer(usAttributes, buffer, TRUE);

	if ( buffer != 0 && buffer != acMsg )
		DevIOMemFree(buffer);
}


DEVIO_KIT VOID DevIOScreenStatus(_PDEVIO_STATUS psStatus)
{
USHORT usAttributs;

	if (!bDevIOScreen && ulLogMaxMsg == 0)
		return;

	// Protection réentrance.
	EnterCriticalSection(&sTraceSection);

	DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\nStatus : ");
	
	if(psStatus->usBoard != DEVIO_OK)
		usAttributs = DEVIO_SCR_RED ;
	else
		usAttributs = DEVIO_SCR_BLUE ;

	DevIOScreenMsgInternal(usAttributs,              "\nBoard:               %s ",DevIOStatus2Text(psStatus->usBoard ));

	if(psStatus->usChannelInterface != DEVIO_OK)
		usAttributs = DEVIO_SCR_RED ;
	else
		usAttributs = DEVIO_SCR_BLUE ;

	DevIOScreenMsgInternal(usAttributs,              "\nChannel Interface:   %s ",DevIOStatus2Text(psStatus->usChannelInterface ));

	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,           "\nChannel:             %s ",DevIOStatus2Text(psStatus->usChannel ));

	if(psStatus->usEquipmentInterface != DEVIO_OK)
		usAttributs = DEVIO_SCR_RED ;
	else
		usAttributs = DEVIO_SCR_BLUE ;

	DevIOScreenMsgInternal(usAttributs,              "\nEquipment Interface: %s ",DevIOStatus2Text(psStatus->usEquipmentInterface ));

	if(psStatus->usEquipment != DEVIO_OK)
		usAttributs = DEVIO_SCR_RED ;
	else
		usAttributs = DEVIO_SCR_BLUE ;
	
	DevIOScreenMsgInternal(usAttributs,              "\nEquipment:           %s ",DevIOStatus2Text(psStatus->usEquipment) );

	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,           "\nFree Codification:   %i ",psStatus->iFreeCodification );

	// Protection réentrance.
	LeaveCriticalSection(&sTraceSection);
}


DEVIO_KIT VOID DevIOScreenState(USHORT usState)
{
USHORT usAttributs;

	if (!bDevIOScreen && ulLogMaxMsg == 0)
		return;

	if(usState != DEVIO_OK)
		usAttributs = DEVIO_SCR_RED ;
	else
		usAttributs = DEVIO_SCR_BLUE ;

	DevIOScreenMsgInternal(usAttributs,              "\nState:               %s ",DevIOStatus2Text(usState));
}

DEVIO_KIT PSZ DevIOSetGetLogPathFromDataBase(PSZ pszDataBase)
{
USHORT  usCmpCar;

	strcpy(auchDevioPathLog,pszDataBase);

	for(usCmpCar = (USHORT)(strlen(auchDevioPathLog)) ; usCmpCar > 0 ; usCmpCar--)
	{
		if(auchDevioPathLog[usCmpCar] == '\\')
		{
			auchDevioPathLog[usCmpCar] = 0 ; // enlever le chemin des binaires.
			break;
		}
	}
		
	strcat(auchDevioPathLog,"\\log");
	mkdir(auchDevioPathLog);

return(auchDevioPathLog);
}

static VOID
PrintRequestHandleAndTimes(USHORT usTypeEchange, PDEVIO_SRV_HEADER psHeader)
{
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,    "\nRequestHandle: <%08X> ", psHeader->hHandleRequest);
	if (usTypeEchange == DEVIO_REQUEST)
	{
		_DEVIO_TIME delta;
		DevIOGetTimeDelta(&psHeader->sTimeRequest, &psHeader->sTimeRecept, &delta);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nTime issued:   <%lu.%03hu> ", psHeader->sTimeRequest.ulTimeT, psHeader->sTimeRequest.usMs);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nWaiting time:  <%lu.%03hu> ", delta.ulTimeT, delta.usMs);
	}
	else
	{
		_DEVIO_TIME delta;
		DevIOGetTimeDelta(&psHeader->sTimeRecept, &psHeader->sTimeResponse, &delta);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nProcessing:    <%lu.%03hu> ", delta.ulTimeT, delta.usMs);
	}
}

VOID DevIOScreenInitInterfaceEquipment(USHORT usTypeEchange, PDEVIO_SRV_INIT_INTERFACE_EQ psSetup)
{
	switch(usTypeEchange)
	{
		case DEVIO_REQUEST :
		{
		DevIOSetGetLogPathFromDataBase(psSetup->pszDataBase);

		DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n=> REQUEST: SETUP ");		
		PrintRequestHandleAndTimes(usTypeEchange, &psSetup->sHeader);
		// demande de devio
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n Log path  :  <%s> ",DevIOSetGetLogPathFromDataBase(psSetup->pszDataBase));

		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n Data Base :  <%s> ",psSetup->pszDataBase);
		// 
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n Name/Handle	:  <%s> <%lu>", psSetup->sEquipmentInterface.sHeader.aucName,
													psSetup->sEquipmentInterface.sHeader.hHandle);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n PathFile		:  <%s> ", psSetup->sEquipmentInterface.aucDirFile);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n Arguments		:  <%s> ", psSetup->sEquipmentInterface.aucArguments);

		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n Max Services		:  <%u> ", psSetup->sEquipmentInterface.usNbMaxServices);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n @Slave(s)		:  <%s> ", psSetup->sEquipmentInterface.aucSlaves);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n DefaultTimeOut		:  <%lu> ",psSetup->sEquipmentInterface.ulTimeOut);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n DefaultMaxRetry	:  <%u> ", psSetup->sEquipmentInterface.usMaxRetry);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n Debug on Screen	:  <%s> ", 
									((psSetup->sEquipmentInterface.bScreen == TRUE)?"ON":"OFF"));
		break;
		}
	default:
		{
		DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n<= RESPONSE: SETUP ");		
		PrintRequestHandleAndTimes(usTypeEchange, &psSetup->sHeader);
		// réponse de l'interface
		DevIOScreenStatus(&psSetup->sHeader.sStatus);
		}
		break;
	}
}


VOID DevIOScreenIoCtrlEquipment(USHORT usTypeEchange,PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usCmp;

	switch(usTypeEchange)
	{
	case DEVIO_REQUEST :
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n=> REQUEST %p: IOCTRL EQUIPMENT ",psReqEquipment);		
			PrintRequestHandleAndTimes(usTypeEchange, &psReqEquipment->sHeader);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nAcces: <%s> ",DevIOAcces2Text(psReqEquipment->sHeader.usAcces));

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nNumber of equipment(s): %u",psReqEquipment->usNumberOfEquipment);
			
			for(usCmp = 0 ; usCmp < psReqEquipment->usNumberOfEquipment ; usCmp++)
			{
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nEquipment[%03u]: ",usCmp);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n@Equipment/handle:    <%s> %lu ",
																		psReqEquipment->sEquipment[usCmp].aucAddress,
																		psReqEquipment->sEquipment[usCmp].hHandle);				
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n@Call:		<%s>",psReqEquipment->sEquipment[usCmp].aucEquipmentCallAddress);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nEquipment Parameters: <%s> ",psReqEquipment->sEquipment[usCmp].aucParameters);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nTimeOut:              %lu ",psReqEquipment->sEquipment[usCmp].ulTimeOut);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nMax Retry:            %u ",psReqEquipment->sEquipment[usCmp].usMaxRetry);

				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nIO Control Class:     <%s>",DevIOIoCtrl2Text(psReqEquipment->sIoCtrl.usClass));
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nIO Control Function:  <%s>",DevIOIoCtrl2Text(psReqEquipment->sIoCtrl.usFunction));
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nIO Channel         :  <%s><%s>",psReqEquipment->sHeader.aucChannelInterface,
																				psReqEquipment->sHeader.aucChannelAddress);
				
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nIO Control InputLength:  %u",psReqEquipment->sIoCtrl.usInputLength);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nIO Control OutputLength: %u",psReqEquipment->sIoCtrl.usOutputLength);
			}
		}
		break;
	default:
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n<= %s %p: IOCTRL EQUIPMENT ",(usTypeEchange==DEVIO_DROPPED?"DROPPED":"RESPONSE"),psReqEquipment);	
			PrintRequestHandleAndTimes(usTypeEchange, &psReqEquipment->sHeader);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nAcces: <%s> ",DevIOAcces2Text(psReqEquipment->sHeader.usAcces));
			for(usCmp = 0 ; usCmp < psReqEquipment->usNumberOfEquipment ; usCmp++)
			{
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nEquipment[%03u]: ",usCmp);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n@Equipment/handle:    <%s> %lu ",
																		psReqEquipment->sEquipment[usCmp].aucAddress,
																		psReqEquipment->sEquipment[usCmp].hHandle);	
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n@Call:		<%s>",psReqEquipment->sEquipment[usCmp].aucEquipmentCallAddress);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nIO Control Class:     <%s>",DevIOIoCtrl2Text(psReqEquipment->sIoCtrl.usClass));
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nIO Control Function:  <%s>",DevIOIoCtrl2Text(psReqEquipment->sIoCtrl.usFunction));

				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nIO Channel         :  <%s><%s>",psReqEquipment->sHeader.aucChannelInterface,
																				psReqEquipment->sHeader.aucChannelAddress);
				
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nIO Control InputLength:  %u",psReqEquipment->sIoCtrl.usInputLength);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nIO Control OutputLength: %u",psReqEquipment->sIoCtrl.usOutputLength);

				DevIOScreenStatus(&psReqEquipment->sEquipment[usCmp].sStatus);
			}
		}
		break;
	}
}

static VOID
PrintSrvObject( USHORT usCmp, PDEVIO_SRV_OBJECT pObj, BOOL bDesc )
{
UCHAR pszDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1];
CHAR achBufferDate[30];
time_t ulTime = pObj->sTime.ulTimeT;
struct tm *psTime = localtime ( &ulTime );
CHAR acMsg[DEVIO_SCREEN_MAX_CAR_LINE+1], achValeur[8192+1], achBuffer[8192+1];
PCHAR buffer = 0;
size_t bufferSize;
int written;

	if ( psTime )
	{
		sprintf( achBufferDate, "%02d/%02d/%04d-%02d:%02d:%02d.%03d",
				psTime->tm_mday, psTime->tm_mon + 1, psTime->tm_year + 1900, psTime->tm_hour, psTime->tm_min, psTime->tm_sec,
				pObj->sTime.usMs);
	}
	else
	{
		sprintf( achBufferDate, "%llu.%03d", pObj->sTime.ulTimeT,
				pObj->sTime.usMs );
	}
	if (bDesc)
		DevIOGetDescription(NULL,pObj->hHandle,pszDescription);
	else
		pszDescription[0] = '\0';

	bufferSize = DEVIO_SCREEN_MAX_CAR_LINE;
	buffer = acMsg;

	if (pObj->usType != DEVIO_DATA_STRING)
		strcpy(achValeur, DevIOValue2Text(pObj->usType, pObj->sValue));
	else
	{
		int n = sprintf(achValeur,"<%u><%u>	\"", DevIOMaxNumberOfValueInBuffer(&pObj->sValue), DevIONumberOfValueInBuffer(&pObj->sValue));
		if (pObj->sValue.sBuffer.usLength > 0 && pObj->sValue.sBuffer.pvData != 0)
		{
			memcpy(achBuffer, pObj->sValue.sBuffer.pvData, pObj->sValue.sBuffer.usLength);
			wcscpy((wchar_t*)&achBuffer[pObj->sValue.sBuffer.usLength], L"");
			n += wcstombs(&achValeur[n], (wchar_t*)achBuffer, sizeof achValeur - n);
		}
		strcpy(&achValeur[n], "\"");
	}
	while ( (written = _snprintf(buffer, bufferSize, "\nData[%03u]:%s%s%s <%s>/%lu %s%s%s <%s> <%s> <%s> <%s> <%s>", usCmp,
						bDesc ? "<" : "",
						pszDescription,
						bDesc ? ">" : "",
						pObj->aucAddress,
						pObj->hHandle,
						bDesc ? "<" : "",
						bDesc ? pObj->aucParameters : "",
						bDesc ? ">" : "",
						DevIOIoType2Text(pObj->usTypeIO),
						DevIOObjectType2Text(pObj->usType),
						achBufferDate,
						DevIOState2Text(pObj->usState),
						achValeur)) == -1 || written >= (int)bufferSize )
	{
		if ( buffer != acMsg )
			DevIOMemFree(buffer);

		if (written == -1)
			bufferSize *= 2;
		else
			bufferSize = written + 1;
		buffer = DevIOMemAlloc(bufferSize + 1);
	}

	buffer[written] = '\0';

	DevIOScreenBuffer(DEVIO_SCR_BLUE, buffer, FALSE);

	if ( buffer != acMsg )
		DevIOMemFree(buffer);
}

VOID DevIOScreenReadWriteData(USHORT usTypeEchange,USHORT usRid,PDEVIO_SRV_READWRITE pReadWriteData)
{
UCHAR auchReadWrite[20];
USHORT usCmp;

	switch(usRid)
	{
	case DEVIO_RID_READ :
	case DEVIO_RID_UNSOLLICITED_READ:
		strcpy(auchReadWrite,"READ DATA");
		break;
	case DEVIO_RID_WRITE :
		strcpy(auchReadWrite,"WRITE DATA");	
		break;
	}

	switch(usTypeEchange)
	{
	case DEVIO_REQUEST :
		if ((usRid != DEVIO_RID_WRITE && (ulDevIOLogMask & DEVIO_LOG_MASK_REQ_READ_HEADER) != 0)
			|| (usRid == DEVIO_RID_WRITE && (ulDevIOLogMask & DEVIO_LOG_MASK_REQ_WRITE_HEADER) != 0))
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n=> REQUEST %p : %s", pReadWriteData, auchReadWrite);
			PrintRequestHandleAndTimes(usTypeEchange, &pReadWriteData->sHeader);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nAcces: <%s> ", DevIOAcces2Text(pReadWriteData->sHeader.usAcces));

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nChannelInterface:         <%s> ", pReadWriteData->sHeader.aucChannelInterface);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nChannelInterface adress:  <%s> ", pReadWriteData->sHeader.aucChannelAddress);

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nObject Name:              <%s> ", pReadWriteData->sHeader.sPassport.sId.aucName);
			DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\n@Equipment/Handle:        <%s>/(%u)", pReadWriteData->aucEquipmentAddress,
				pReadWriteData->hEquipmentHandle);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nEquipment parameters:     <%s> ", pReadWriteData->aucEquipmentParameters);

			DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\n@Bloc/Handle:             <%s>/(%u)", pReadWriteData->aucBlocAddress,
				pReadWriteData->hBlocHandle);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nBloc	parameters:          <%s> ", pReadWriteData->aucBlocParameters);

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nBloc I/O Type:            <%s> ", DevIOIoType2Text(pReadWriteData->usBlocTypeIO));
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nData Number:              <%u> ", pReadWriteData->usNumberOfData);
		}

		
		if ((usRid != DEVIO_RID_WRITE && (ulDevIOLogMask & DEVIO_LOG_MASK_REQ_READ_DATA_ONLY) != 0)
			|| (usRid == DEVIO_RID_WRITE && (ulDevIOLogMask & DEVIO_LOG_MASK_REQ_WRITE_DATA_ONLY) != 0))
		{
			for (usCmp = 0; usCmp < pReadWriteData->usNumberOfData; usCmp++)
			{
				PrintSrvObject(usCmp, &pReadWriteData->sObject[usCmp], TRUE);
			}
		}

		DevIOScreenBuffer(DEVIO_SCR_BLUE, "", TRUE);
		break;
	default:
		if ((usRid != DEVIO_RID_WRITE && (ulDevIOLogMask & DEVIO_LOG_MASK_RES_READ_HEADER) != 0)
			|| (usRid == DEVIO_RID_WRITE && (ulDevIOLogMask & DEVIO_LOG_MASK_RES_WRITE_HEADER) != 0))
		{
			if (usTypeEchange == DEVIO_RESPONSE)
			{
				DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= RESPONSE %p : %s", pReadWriteData, auchReadWrite);
			}
			else if (usTypeEchange == DEVIO_UNSOLLICITED)
			{
				DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= UNSOLLICITED %p : %s", pReadWriteData, auchReadWrite);
			}
			else
			{
				DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= DROPPED %p : %s", pReadWriteData, auchReadWrite);
			}
			PrintRequestHandleAndTimes(usTypeEchange, &pReadWriteData->sHeader);

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nAcces: <%s> ", DevIOAcces2Text(pReadWriteData->sHeader.usAcces));
			DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\nObject Name:       <%s> ", pReadWriteData->sHeader.sPassport.sId.aucName);
			DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\n@Equipment/Handle: <%s>/(%u)", pReadWriteData->aucEquipmentAddress,
				pReadWriteData->hEquipmentHandle);
			DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\n@Bloc/Handle:       <%s>/(%u)", pReadWriteData->aucBlocAddress,
				pReadWriteData->hBlocHandle);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nData Number:        <%u> ", pReadWriteData->usNumberOfData);
		}

		if ((usRid != DEVIO_RID_WRITE && (ulDevIOLogMask & DEVIO_LOG_MASK_RES_READ_DATA_ONLY) != 0)
			|| (usRid == DEVIO_RID_WRITE && (ulDevIOLogMask & DEVIO_LOG_MASK_RES_WRITE_DATA_ONLY) != 0))
		{
			for (usCmp = 0; usCmp < pReadWriteData->usNumberOfData; usCmp++)
			{
				PrintSrvObject(usCmp, &pReadWriteData->sObject[usCmp], FALSE);
			}
		}

		DevIOScreenStatus(&pReadWriteData->sHeader.sStatus);
		break;
	}
}

VOID DevIOScreenDateTime(USHORT usTypeEchange,USHORT usRid,PDEVIO_SRV_TIME pReadWriteTime)
{
UCHAR auchReadWrite[20];
USHORT usAttributs;

	switch(usRid)
	{
	case  DEVIO_RID_READ_DAYTIME :
		strcpy(auchReadWrite,"READ DAYTIME");	
		break;
	case DEVIO_RID_WRITE_DAYTIME :
		strcpy(auchReadWrite,"WRITE DAYTIME");	
		break;
	}

	switch(usTypeEchange)
	{
	case DEVIO_REQUEST :
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n=> REQUEST %p : %s",pReadWriteTime,auchReadWrite);		
			PrintRequestHandleAndTimes(usTypeEchange, &pReadWriteTime->sHeader);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nAcces: <%s> ",DevIOAcces2Text(pReadWriteTime->sHeader.usAcces));
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nChannelInterface:       <%s> ",pReadWriteTime->sHeader.aucChannelInterface);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nChannelInterface adress:<%s> ",pReadWriteTime->sHeader.aucChannelAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nAcces:                  <%s> ",DevIOAcces2Text(pReadWriteTime->sHeader.usAcces));
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nName/Handle:            <%s>/%lu ",pReadWriteTime->sHeader.sPassport.sId.aucName,
																		pReadWriteTime->sHeader.sPassport.sId.hObjectHandle);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n@Equipment:             <%s> ",pReadWriteTime->aucEquipmentAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nEquipment parameters:   <%s> ",pReadWriteTime->aucEquipmentParameters);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nDate Time parameters:   <%s> ",pReadWriteTime->aucParameters);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nGeneric Address:        <%s> ",pReadWriteTime->aucAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nDay Address:            <%s> ",pReadWriteTime->aucDayAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nMonth Address:          <%s> ",pReadWriteTime->aucMonthAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nYear Address:           <%s> ",pReadWriteTime->aucYearAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nHour Address:           <%s> ",pReadWriteTime->aucHourAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nMinute Address:         <%s> ",pReadWriteTime->aucMinuteAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nSecond Address:         <%s> ",pReadWriteTime->aucSecondAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nNumDayInWeek Address:   <%s> ",pReadWriteTime->aucNumDayInWeek);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nNumWeek Address:        <%s> ",pReadWriteTime->aucNumWeekAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nLast State:             <%s> ",DevIOState2Text(pReadWriteTime->usState));
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nLast Time               %lu(sec) %u(ms)",pReadWriteTime->sTime.ulTimeT,
																			pReadWriteTime->sTime.usMs) ;
			if(usRid == DEVIO_RID_READ_DAYTIME)
			{
				DevIOScreenMsgInternal(DEVIO_SCR_YELLOW,"\nLast DayTime             %lu(sec) %u(ms)",
					pReadWriteTime->sDayTime.sTime.ulTimeT, pReadWriteTime->sDayTime.sTime.usMs) ;
			}
			else
			{
				DevIOScreenMsgInternal(DEVIO_SCR_YELLOW,"\nNew DayTime              %lu(sec) %u(ms)",
					pReadWriteTime->sDayTime.sTime.ulTimeT, pReadWriteTime->sDayTime.sTime.usMs) ;
			}
		}
		break;
	default:
		{
			if(usTypeEchange == DEVIO_RESPONSE)
			{
				DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= RESPONSE %p : %s",pReadWriteTime,auchReadWrite);		
			}
			else if ( usTypeEchange == DEVIO_UNSOLLICITED )
			{
				DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= UNSOLLICITED %p : %s",pReadWriteTime,auchReadWrite);		
			}
			else
			{
				DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= DROPPED %p : %s",pReadWriteTime,auchReadWrite);		
			}
			PrintRequestHandleAndTimes(usTypeEchange, &pReadWriteTime->sHeader);

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nAcces: <%s> ",DevIOAcces2Text(pReadWriteTime->sHeader.usAcces));
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nName:           <%s> ",pReadWriteTime->sHeader.sPassport.sId.aucName);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nEquipment:      <%s> ",pReadWriteTime->aucEquipmentAddress);

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nName/Handle:    <%s> %lu ",pReadWriteTime->sHeader.sPassport.sId.aucName,
																		pReadWriteTime->sHeader.sPassport.sId.hObjectHandle);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nGeneric Address:     <%s> ",pReadWriteTime->aucAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nDay Address:         <%s> ",pReadWriteTime->aucDayAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nMonth Address:       <%s> ",pReadWriteTime->aucMonthAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nYear Address:        <%s> ",pReadWriteTime->aucYearAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nHour Address:        <%s> ",pReadWriteTime->aucHourAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nMinute Address:      <%s> ",pReadWriteTime->aucMinuteAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nSecond Address:      <%s> ",pReadWriteTime->aucSecondAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nNumDayInWeek Address:<%s> ",pReadWriteTime->aucNumDayInWeek);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nNumWeek Address:     <%s> ",pReadWriteTime->aucNumWeekAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nNew Time             %lu (sec) %u (ms)",pReadWriteTime->sTime.ulTimeT,
														 pReadWriteTime->sTime.usMs) ;
			if(pReadWriteTime->usState != DEVIO_OK)
				usAttributs = DEVIO_SCR_RED ;
			else
				usAttributs = DEVIO_SCR_YELLOW ;
			
			DevIOScreenMsgInternal(usAttributs,"\nNew State:           <%s> ",
									DevIOState2Text(pReadWriteTime->usState));
			DevIOScreenMsgInternal(DEVIO_SCR_YELLOW,"\nNew DayTime:         %lu (sec) %u (ms)",
								pReadWriteTime->sDayTime.sTime.ulTimeT, pReadWriteTime->sDayTime.sTime.usMs) ;
			DevIOScreenStatus(&pReadWriteTime->sHeader.sStatus);
		}
		break;
	}
}





VOID DevIOScreenFile(USHORT usTypeEchange, PDEVIO_SRV_FILE pReqFile)
{
USHORT usCmp;

	switch(usTypeEchange)
	{
	case DEVIO_REQUEST :
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,  "\n\n=> REQUEST %p : FILE IOCTRL",pReqFile);
			PrintRequestHandleAndTimes(usTypeEchange, &pReqFile->sHeader);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nAcces: <%s> ",DevIOAcces2Text(pReqFile->sHeader.usAcces));
			
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nChannelInterface:     <%s> ",pReqFile->sHeader.aucChannelInterface);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nName:                 <%s> ",pReqFile->sHeader.sPassport.sId.aucName);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\n@Equipment:           <%s> ",pReqFile->aucEquipmentAddress);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nEquipment parameters: <%s> ",pReqFile->aucEquipmentParameters);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nI/O Type:             <%s> ",DevIOIoType2Text(pReqFile->usBlocTypeIO));

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nFile Source:          <%s> ",pReqFile->sFile.aucDirFileSource);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nFile Destination:     <%s> ",pReqFile->sFile.aucDirFileEquipment);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nFile Parametres:      <%s> ",pReqFile->aucFileParameters);

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nIOCTRL:               <%s> ",DevIOIoCtrl2Text(pReqFile->sFile.usIoCtrl));
			
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\n@Bloc/handle:         <%s>/(%u) ",pReqFile->aucBlocAddress,
																				  pReqFile->hBlocHandle)	;
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nBloc	parameters:   <%s> ",pReqFile->aucBlocParameters);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nBloc I/O Type:        <%s> ",DevIOIoType2Text(pReqFile->usBlocTypeIO));

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,   "\nData Number:          <%u> ",pReqFile->usNumberOfData);

			
			for(usCmp = 0 ; usCmp < pReqFile->usNumberOfData ; usCmp++)
			{
				PrintSrvObject( usCmp, &pReqFile->sObject[usCmp], TRUE );
			}

			DevIOScreenBuffer(DEVIO_SCR_BLUE, "", TRUE);
		}
		break;
	default :
		{
			if(usTypeEchange == DEVIO_RESPONSE)
			{
				DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= RESPONSE %p : FILE_IOCTRL",pReqFile);		
			}
			else if ( usTypeEchange == DEVIO_UNSOLLICITED )
			{
				DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= UNSOLLICITED %p : FILE_IOCTRL",pReqFile);		
			}
			else
			{
				DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= DROPPED %p : FILE_IOCTRL",pReqFile);		
			}
			PrintRequestHandleAndTimes(usTypeEchange, &pReqFile->sHeader);
			
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nAcces: <%s> ",DevIOAcces2Text(pReqFile->sHeader.usAcces));

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nName:            <%s> ",pReqFile->sHeader.sPassport.sId.aucName);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n@Equipment:      <%s> ",pReqFile->aucEquipmentAddress);

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nFile Source:     <%s> ",pReqFile->sFile.aucDirFileSource);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nFile Destination:<%s> ",pReqFile->sFile.aucDirFileEquipment);
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nFile Parameters: <%s> ",pReqFile->aucFileParameters);

			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nIOCTRL:          <%s> ",DevIOIoCtrl2Text(pReqFile->sFile.usIoCtrl));
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nState:           <%s> ",DevIOState2Text(pReqFile->usState));
			
			DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n@Bloc/Handle:    <%s>/(%u)",pReqFile->aucBlocAddress,
													pReqFile->hBlocHandle)	;
		
			for(usCmp = 0 ; usCmp < pReqFile->usNumberOfData ; usCmp++)
			{
				PrintSrvObject( usCmp, &pReqFile->sObject[usCmp], FALSE );
			}

			DevIOScreenStatus(&pReqFile->sHeader.sStatus);
		}
		break;
	}

}

VOID DevIOScreenHistorical(USHORT usTypeEchange, PDEVIO_SRV_HISTORICAL pReqHisto)
{
USHORT usCmp;

	switch(usTypeEchange)
	{
	case DEVIO_REQUEST :
		{
			if ((ulDevIOLogMask & DEVIO_LOG_MASK_REQ_HISTO_HEADER) != 0)
			{
				DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n=> REQUEST %p : HISTORICAL ", pReqHisto);
				PrintRequestHandleAndTimes(usTypeEchange, &pReqHisto->sHeader);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nAcces: <%s> ", DevIOAcces2Text(pReqHisto->sHeader.usAcces));

				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nChannelInterface:<%s> ", pReqHisto->sHeader.aucChannelInterface);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nName/Handle:<%s>/ <%lu> ", pReqHisto->sHeader.sPassport.sId.aucName, pReqHisto->sHeader.sPassport.sId.hObjectHandle);
				DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\n@Equipment:<%s> ", pReqHisto->aucEquipmentAddress);

				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n Equipment parameters:<%s> ", pReqHisto->aucEquipmentParameters);

				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n I/O Type:<%s> ", DevIOIoType2Text(pReqHisto->usBlocTypeIO));

				DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\n Histo Source:     <%s> ", pReqHisto->sHistorical.aucDirFileSource);
				DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\n Histo Destination:<%s> ", pReqHisto->sHistorical.aucDirFileEquipment);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n Histo Parameters: <%s> ", pReqHisto->aucParameters);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n Histo Context:    <%s> ", pReqHisto->sHistorical.achIEContext);

				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nIOCTRL:<%s> ", DevIOIoCtrl2Text(pReqHisto->sHistorical.usIoCtrl));

				DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\n@Bloc:<%s> ", pReqHisto->aucBlocAddress);

				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nBloc parameters:<%s> ", pReqHisto->aucBlocParameters);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nBloc I/O Type:<%s> ", DevIOIoType2Text(pReqHisto->usBlocTypeIO));

				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nData Number:<%u> ", pReqHisto->usNumberOfData);
			}

			
			if ((ulDevIOLogMask & DEVIO_LOG_MASK_REQ_HISTO_DATA_ONLY) != 0)
			{
				for (usCmp = 0; usCmp < pReqHisto->usNumberOfData; usCmp++)
				{
					PrintSrvObject(usCmp, &pReqHisto->sObject[usCmp], TRUE);
				}
			}

			DevIOScreenBuffer(DEVIO_SCR_BLUE, "", TRUE);
		}
		break;
	default :
		{
			if ((ulDevIOLogMask & DEVIO_LOG_MASK_RES_HISTO_HEADER) != 0)
			{
				if (usTypeEchange == DEVIO_RESPONSE)
				{
					DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= RESPONSE %p : HISTORICAL", pReqHisto);
				}
				else if (usTypeEchange == DEVIO_UNSOLLICITED)
				{
					DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= UNSOLLICITED %p : HISTORICAL", pReqHisto);
				}
				else
				{
					DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= DROPPED %p : HISTORICAL", pReqHisto);
				}
				PrintRequestHandleAndTimes(usTypeEchange, &pReqHisto->sHeader);

				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nAcces: <%s> ", DevIOAcces2Text(pReqHisto->sHeader.usAcces));

				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nName/Handle:     <%s>/ <%lu> ", pReqHisto->sHeader.sPassport.sId.aucName, pReqHisto->sHeader.sPassport.sId.hObjectHandle);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n@Equipment:      <%s> ", pReqHisto->aucEquipmentAddress);

				DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\n Histo Source:     <%s> ", pReqHisto->sHistorical.aucDirFileSource);
				DevIOScreenMsgInternal(DEVIO_SCR_YELLOW, "\n Histo Destination:<%s> ", pReqHisto->sHistorical.aucDirFileEquipment);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n Histo Parameters: <%s> ", pReqHisto->aucParameters);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n Histo Context:    <%s> ", pReqHisto->sHistorical.achIEContext);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n@Bloc:           <%s> ", pReqHisto->aucBlocAddress);
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nIOCTRL: <%s> ", DevIOIoCtrl2Text(pReqHisto->sHistorical.usIoCtrl));
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nState:  <%s> ", DevIOState2Text(pReqHisto->usState));
			}
		

			if ((ulDevIOLogMask & DEVIO_LOG_MASK_RES_HISTO_DATA_ONLY) != 0)
			{
				for (usCmp = 0; usCmp < pReqHisto->usNumberOfData; usCmp++)
				{
					PrintSrvObject(usCmp, &pReqHisto->sObject[usCmp], FALSE);
				}
			}

			DevIOScreenStatus(&pReqHisto->sHeader.sStatus);
		}
		break;
	}
}

VOID DevIOScreenHistoRecords(USHORT usTypeEchange, PDEVIO_SRV_HISTORICAL_RECORD pReqHistoRecords)
{
USHORT usCmpRecords;
USHORT usNbChar = 3;

	if ((ulDevIOLogMask & DEVIO_LOG_MASK_HISTO_RECORD) != 0)
	{
		DevIOScreenMsgInternal(DEVIO_SCR_WHITE, "\n\n<= UNSOLLICITED %p : HISTORICAL RECORDS ", pReqHistoRecords);
		PrintRequestHandleAndTimes(usTypeEchange, &pReqHistoRecords->sHeader);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nAcces: <%s> ", DevIOAcces2Text(pReqHistoRecords->sHistoricalRequest.sHeader.usAcces));

		DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nName/Handle:     <%s>/ <%lu> ", pReqHistoRecords->sHistoricalRequest.sHeader.sPassport.sId.aucName, pReqHistoRecords->sHistoricalRequest.sHeader.sPassport.sId.hObjectHandle);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\n@Equipment:      <%s> ", pReqHistoRecords->sHistoricalRequest.aucEquipmentAddress);

		if (pReqHistoRecords->usNumberOfRecords < 10)
			usNbChar = 1;
		else if (pReqHistoRecords->usNumberOfRecords < 100)
			usNbChar = 2;

		for (usCmpRecords = 0; usCmpRecords < pReqHistoRecords->usNumberOfRecords; usCmpRecords++)
		{
			_PDEVIO_HISTO_RECORD pRec = &pReqHistoRecords->sRecord[usCmpRecords];
			time_t ulTime = pRec->sTime.ulTimeT;
			struct tm *psTime = localtime(&ulTime);

			if (psTime)
			{
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nRecord %*d: <%s>.<%s>.<%s>: <%02d/%02d/%04d-%02d:%02d:%02d> <%s> <%s>",
					usNbChar, usCmpRecords,
					pReqHistoRecords->sHistoricalRequest.sHeader.sPassport.sId.aucName,
					pRec->aucBlocAddress, pRec->aucDataAddress,
					psTime->tm_mday, psTime->tm_mon + 1, psTime->tm_year + 1900, psTime->tm_hour, psTime->tm_min, psTime->tm_sec,
					DevIOState2Text(pRec->usState),
					DevIOValue2Text(pRec->usObjectType, pRec->sValue));
			}
			else
			{
				DevIOScreenMsgInternal(DEVIO_SCR_BLUE, "\nRecord %*d: <%s>.<%s>.<%s>: <%ul> <%s> <%s>",
					usNbChar, usCmpRecords,
					pReqHistoRecords->sHistoricalRequest.sHeader.sPassport.sId.aucName,
					pRec->aucBlocAddress, pRec->aucDataAddress,
					pRec->sTime.ulTimeT,
					DevIOState2Text(pRec->usState),
					DevIOValue2Text(pRec->usObjectType, pRec->sValue));
			}
		}
	}
}

VOID DevIOScreenDiscovery(USHORT usTypeEchange, PDEVIO_SRV_EQUIPMENT_DISCOVERY psReqEqDiscovery)
{
	switch(usTypeEchange)
	{
	case DEVIO_REQUEST :
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n=> REQUEST %p : EQUIPEMENT DISCOVERY ",psReqEqDiscovery);
		}
		break;
	default:
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n<= RESPONSE %p : EQUIPEMENT DISCOVERY ",psReqEqDiscovery);		
		}
		break;
	}
	PrintRequestHandleAndTimes(usTypeEchange, &psReqEqDiscovery->sHeader);

	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nArguments:            <%s> ",psReqEqDiscovery->achDiscoveryArguments);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n@Equipment:           <%s> ",psReqEqDiscovery->aucEquipmentAddress);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nEquipment Parameters: <%s>",psReqEqDiscovery->aucEquipmentParameters);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nDescription           <%s>",psReqEqDiscovery->aucEquipmentDescription);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nCall Address:         <%s>",psReqEqDiscovery->aucEquipmentCallAddress);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nPin Code:             <%s>",psReqEqDiscovery->auchPinCode);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nChannel Interface:    <%s>",psReqEqDiscovery->sHeader.aucChannelInterface);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nChannel Address:      <%s>",psReqEqDiscovery->sHeader.aucChannelAddress);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nTimeOut:              %lu",psReqEqDiscovery->sHeader.ulTimeOut);

	if(usTypeEchange == DEVIO_RESPONSE)
	{
		DevIOScreenStatus(&psReqEqDiscovery->sHeader.sStatus);
	}
}

VOID DevIOScreenDiscoveryRecord(USHORT usTypeEchange,PDEVIO_SRV_EQUIPMENT_DISCOVERY_OBJECTS psReqEqDiscoveryObjects)
{
USHORT usCmp;

	switch(usTypeEchange)
	{
	case DEVIO_REQUEST :
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n=> REQUEST %p : EQUIPEMENT DISCOVERY RECORD",psReqEqDiscoveryObjects);
		}
		break;
	default:
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n<= RESPONSE %p : EQUIPEMENT DISCOVERY RECORD",psReqEqDiscoveryObjects);		
		}
		break;
	}

	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nArguments:            <%s> ",psReqEqDiscoveryObjects->sDiscovery.achDiscoveryArguments);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n@Equipment:           <%s> ",psReqEqDiscoveryObjects->sDiscovery.aucEquipmentAddress);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nEquipment Parameters: <%s>",psReqEqDiscoveryObjects->sDiscovery.aucEquipmentParameters);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nDescription           <%s>",psReqEqDiscoveryObjects->sDiscovery.aucEquipmentDescription);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nCall Address:         <%s>",psReqEqDiscoveryObjects->sDiscovery.aucEquipmentCallAddress);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nPin Code:             <%s>",psReqEqDiscoveryObjects->sDiscovery.auchPinCode);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nChannel Interface:    <%s>",psReqEqDiscoveryObjects->sDiscovery.sHeader.aucChannelInterface);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nChannel Address:      <%s>",psReqEqDiscoveryObjects->sDiscovery.sHeader.aucChannelAddress);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nNumber of objects:    %u",psReqEqDiscoveryObjects->usNumberOfObjects);

	for(usCmp = 0 ; usCmp < psReqEqDiscoveryObjects->usNumberOfObjects ; usCmp++)
	{
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n:Number Of Others Parameters %u ",
											psReqEqDiscoveryObjects->sObject[usCmp].usNumberOfOthersParameters);
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n:Object type                 %u ",
											DevIOObjectType2Text(psReqEqDiscoveryObjects->sObject[usCmp].usObjectType));
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n:Start / Stop                <%s> ",
											DevIOIoCtrl2Text(psReqEqDiscoveryObjects->sObject[usCmp].usStartStop));
		DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n:Status                      %u ",
											DevIOStatus2Text(psReqEqDiscoveryObjects->sObject[usCmp].usStatus));
	}
}

VOID DevIOScreenIOControl(USHORT usTypeEchange, PDEVIO_SRV_IOCTRL pReqIoCtrl)
{
	switch(usTypeEchange)
	{
	case DEVIO_REQUEST :
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n=> REQUEST %p : IOCTRL ",pReqIoCtrl);
		}
		break;
	default:
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n<= RESPONSE %p : IOCTRL ",pReqIoCtrl);		
		}
		break;
	}
	PrintRequestHandleAndTimes(usTypeEchange, &pReqIoCtrl->sHeader);

	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nAcces: <%s> ",DevIOAcces2Text(pReqIoCtrl->sHeader.usAcces));
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nChannelInterface:     <%s> ",pReqIoCtrl->sHeader.aucChannelInterface);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nChannelAddress:       <%s> ",pReqIoCtrl->sHeader.aucChannelAddress);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nPassport:             <%s> ",pReqIoCtrl->sHeader.sPassport.sId.aucName);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\n@Equipment:           <%s> ",pReqIoCtrl->aucEquipmentAddress);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nEquipment parameters: <%s> ",pReqIoCtrl->aucEquipmentParameters);

	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nIO Control Class:			<%s>",DevIOIoCtrl2Text(pReqIoCtrl->sIoCtrl.usClass));
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nIO Control Function:		<%s>",DevIOIoCtrl2Text(pReqIoCtrl->sIoCtrl.usFunction));
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nIO Control InputLength:  %u",pReqIoCtrl->sIoCtrl.usInputLength);
	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,  "\nIO Control OutputLength: %u",pReqIoCtrl->sIoCtrl.usOutputLength);

	if(usTypeEchange == DEVIO_RESPONSE)
	{
		DevIOScreenStatus(&pReqIoCtrl->sHeader.sStatus);
	}
}

VOID DevIOScreenStop(USHORT usTypeEchange, PVOID pReqStop)
{
	switch(usTypeEchange)
	{
	case DEVIO_REQUEST :
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n=> REQUEST  : STOP ! ");
			PrintRequestHandleAndTimes(usTypeEchange, (PDEVIO_SRV_HEADER)pReqStop);
		}
		break;
	default:
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n<= RESPONSE : STOP !... ");		
			PrintRequestHandleAndTimes(usTypeEchange, (PDEVIO_SRV_HEADER)pReqStop);
		}
		break;
	}
}

VOID DevIOScreenUnsollicitedStatus(USHORT usTypeEchange, PDEVIO_SRV_STATUS pReqStatus)
{
	switch(usTypeEchange)
	{
	case DEVIO_UNSOLLICITED :
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n<= UNSOLLICITED  : STATUS ");
		}
		break;
	default:
		{
			DevIOScreenMsgInternal(DEVIO_SCR_WHITE,"\n\n<= ? STATUS ?... ");		
		}
		break;
	}

	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\n@Equipment @<%s> call@ <%s>",
			pReqStatus->aucEquipmentAddress,pReqStatus->aucEquipmentCallAddress);

	DevIOScreenMsgInternal(DEVIO_SCR_BLUE,"\nHerit (%s) State %s",
				(pReqStatus->bHeritage == TRUE)?"Herit":"no Herit",
				DevIOStatus2Text(pReqStatus->usHeritageState));

	// dump du staus
	DevIOScreenStatus(&(pReqStatus->sStatus));
}


DEVIO_KIT VOID DevIOScreenReq(USHORT usTypeEchange, USHORT usRid, PVOID pRequest)
{

// afichage des échanges avec le SERVEUR En mode debug
	if(bDevIOScreen || ulLogMaxMsg != 0)
	{
		// Protection réentrance.
		EnterCriticalSection(&sTraceSection);

		DevIOScreenLine();
		switch(usRid)
		{
		case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
			// initialisation de l'interface equipement
			DevIOScreenInitInterfaceEquipment(usTypeEchange,pRequest);
			break;
		case DEVIO_RID_EQUIPMENT:	// commande de connexion logique équipement
			DevIOScreenIoCtrlEquipment(usTypeEchange,pRequest);
			break;
		case DEVIO_RID_READ :
		case DEVIO_RID_UNSOLLICITED_READ:
		case DEVIO_RID_WRITE :
			DevIOScreenReadWriteData(usTypeEchange,usRid,pRequest);
			break ;
		case DEVIO_RID_READ_DAYTIME:		
		case DEVIO_RID_WRITE_DAYTIME:	
		case DEVIO_RID_UNSOLLICITED_DAYTIME:			
			DevIOScreenDateTime(usTypeEchange,usRid,pRequest);
			break ;
		case DEVIO_RID_FILE:			
		case DEVIO_RID_UNSOLLICITED_FILE:			
			DevIOScreenFile(usTypeEchange,pRequest);
			break ;
		case DEVIO_RID_HISTORICAL:	
		case DEVIO_RID_TASK_HISTORICAL:	
		case DEVIO_RID_UNSOLLICITED_HISTORICAL:
			// Historique en lecture
			DevIOScreenHistorical(usTypeEchange,pRequest);
			break ;
		case DEVIO_RID_HISTORICAL_RECORD:	
			// Record des Historiques
			DevIOScreenHistoRecords(usTypeEchange,pRequest);
			break;
		case DEVIO_RID_IOCTRL :
			DevIOScreenIOControl(usTypeEchange,pRequest);						
			break ;
		case DEVIO_RID_STATUS :
			DevIOScreenUnsollicitedStatus(usTypeEchange,pRequest);
			break ;
		case DEVIO_RID_DISCOVERY :
			DevIOScreenDiscovery(usTypeEchange,pRequest);
			break ;
		case DEVIO_RID_DISCOVERY_RECORD :
			DevIOScreenDiscoveryRecord(usTypeEchange,pRequest);
			break ;
		case DEVIO_RID_STOP :
			// arret de l'interface
			DevIOScreenStop(usTypeEchange,pRequest);
			break;
		default :
			// la demande est inconnue : on signale l'erreur dans le statut
			DevIOScreenMsgInternal(DEVIO_SCR_RED,"Unknown request <%u><%u>",usRid,usTypeEchange);
			break;
		}
		DevIOScreenLine();

		// Protection réentrance.
		LeaveCriticalSection(&sTraceSection);
	}
}