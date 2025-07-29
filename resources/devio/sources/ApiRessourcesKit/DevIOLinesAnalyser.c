/******************************************************************************/
//
// NOM DU FICHIER: DevIOICTapiAnaliseur.C			
//								
//   COMMENTAIRES:				
//
//	Interface Canal 
//
//	Gestion des CONNEXIONS / DECONNECTIONS de type Tapi.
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
#define _DEVIO_KIT_

#include <windows.h>	      
#include <DIRECT.H>
#include <tapi.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>
#include <sys/types.h>
#include <sys/timeb.h>

#include "servren.h"	
#include "serv.h"         

#include "DevIO.h"
#include "DevIOKit.h"


#include "Lnk.h"            // Fichier de déclaration de l'API LNK
#include "LnkScc.h"          // Définition des prototypes des fonctions
                            // définies dans le fichiers .
#include "NTSAISIE.h"        // Gestion de l'affichage
#include "attribut.h"       // Attributs de couleur.
#include "DevIOKitinternal.h"


#define TXRX		  1
#define TXRX_JUNCTION 2

static USHORT usDevIOTypeAnalyser = 0 ;

static CHAR  aucDevIOTextVideEspaces[128];

// Log File
static CHAR  achDevIOAnalyserPathLog[MAX_PATH+1];
static CHAR  achDevIOAnalyserDirFilePfx[MAX_PATH+1];
static CHAR  achDevIOAnalyserDirFileLog[MAX_PATH+1];
static FILE *hDevIoAnalyserFileLog;
static BOOL  bDevIOAnalyserLog;
static BOOL  bDevIoAnalyserFlipFlop;
static INT iDevIOAnalyserHitKey;
static ULONG ulLogNbMsg = 0UL;
static USHORT ulLogNbLog = 0;
static time_t ulStartLog = 0UL;
static PCSTR szReceivePrefix = "\nRECEIVE:";
static PCSTR szSendPrefix = "\nSEND:";

// Timing
static ULONG ulTimeTx;
static ULONG ulTimeRx;

static ULONG ulDiffTimeTxTx;
static ULONG ulDiffTimeTxRx;
static ULONG ulDiffTimeRxTx;
static ULONG ulDiffTimeRxRx;

static GetValueTimerCallback getValueTimerCallback = 0;

// Protection réentrance trace.
static BOOL				bAnalyserSectionCritique = 0;
static CRITICAL_SECTION	sAnalyserTraceSection;

typedef struct _DevIoAnalyserJunction{
	BOOL	bRts;    
	BOOL	bCts;   
	BOOL    bDtr;
	BOOL    bDsr;										
	BOOL	bCd ;
	BOOL    bRing;
}DEVIO_Analyser_JUNCTION;

static BOOL bMenuInhibition = FALSE;

static DEVIO_Analyser_JUNCTION sDevIoAnalyserJunction ;

static PLNKDBGCTXT pDevIOAnalyser;

static PDEVIOCALLBACKANALYSERKEY pDevIOAnalyserHdlKey;	//


PSZ DevIOAnalyserTimeT(PSZ pszHoro, USHORT usLen)
{
struct tm*  pstTime;
time_t Time;

	time(&Time);
	// Lire la date et l'heure.
	pstTime = localtime(&Time);

	if(pstTime)
		{
		// Formater.
		pszHoro[usLen-1] = '\0';
		_snprintf(pszHoro,usLen-1,
				"%02d/%02d/%d %02d:%02d:%02d",
				pstTime->tm_mday,
				pstTime->tm_mon+1,
				pstTime->tm_year+1900,
				pstTime->tm_hour,
				pstTime->tm_min,
				pstTime->tm_sec);
		}
	else
		{
		// Retourner une chaîne vide.
		strcpy(pszHoro,"");
		}

return(pszHoro);
}

static void newLogFile()
{
	sprintf(achDevIOAnalyserDirFileLog,"%s_log%04u.log",
										achDevIOAnalyserDirFilePfx,
										ulLogNbLog );
	ulLogNbLog += 1;

	// Protection réentrance.
	EnterCriticalSection(&sAnalyserTraceSection);

	if ( hDevIoAnalyserFileLog )
		fclose( hDevIoAnalyserFileLog );

	hDevIoAnalyserFileLog = fopen(achDevIOAnalyserDirFileLog,"w+");

	if(hDevIoAnalyserFileLog != NULL)
	{
		CHAR  aucDevIOTextAnalyser[160];
		bDevIOAnalyserLog = TRUE ; 

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"LOGS ON ");
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
						37,4,NULL_HVIO);
	}
	// fin Protection réentrance.
	LeaveCriticalSection(&sAnalyserTraceSection);
}

DEVIO_KIT BOOL DevIOAnalyserLogOpen( PSZ pszDirFileLog, ULONG ulMode )
{
BOOL createDir = FALSE;

	if ( ulStartLog == 0UL )
		ulStartLog = time(0);

	bDevIOAnalyserLog = FALSE;

	if ( pszDirFileLog )
	{
		sprintf(achDevIOAnalyserDirFilePfx,"%s\\%s_%llu",
											pszDirFileLog,
											aucDevIOInternalName,
											ulStartLog );
	}
	else if ( strcmp( achDevIOAnalyserDirFilePfx, "" ) == 0 )
	{
		createDir = TRUE;
		sprintf(achDevIOAnalyserDirFilePfx,"\\%s\\%s_%llu",
											DEVIO_ANALYSER,
											aucDevIOInternalName,
											ulStartLog );
	}

	if ( createDir )
		mkdir( "\\" DEVIO_ANALYSER );

	if (!bAnalyserSectionCritique)
	{
		bAnalyserSectionCritique = TRUE;
		// Initialisation de la section critique
		InitializeCriticalSection(&sAnalyserTraceSection);
	}

	newLogFile();

return(bDevIOAnalyserLog);
}

DEVIO_KIT BOOL DevIOAnalyserLogWrite(PSZ pszFormat,...)
{
va_list argp;
BOOL  bSuccess = FALSE ;
struct timeb sFTime;
struct tm *psTime;
CHAR  aucDevIOTextLogAnalyser[1024];
int nb;

	va_start(argp,pszFormat);

	// sans commentaires, on écrit !
	if(bDevIOAnalyserLog)
	{
		if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
		{
			ulLogNbMsg += 1;
			if ( ulLogNbMsg >= 32768 )
			{
				ulLogNbMsg = 0;
				newLogFile();
			}

			ftime(&sFTime);
			psTime = localtime(&sFTime.time);

			aucDevIOTextLogAnalyser[sizeof aucDevIOTextLogAnalyser - 1] = '\0';
			nb = _snprintf(aucDevIOTextLogAnalyser,sizeof aucDevIOTextLogAnalyser - 1,"\n%02u/%02u %02u:%02u:%02u %03u|%5lu|",
						psTime->tm_mday,psTime->tm_mon+1,
						psTime->tm_hour,psTime->tm_min,psTime->tm_sec,sFTime.millitm,
						GetCurrentThreadId());

			_vsnprintf(&aucDevIOTextLogAnalyser[nb],sizeof aucDevIOTextLogAnalyser - 1 - nb,pszFormat,argp);

			// Protection réentrance.
			EnterCriticalSection(&sAnalyserTraceSection);

			if(hDevIoAnalyserFileLog)
			{
				fputs(aucDevIOTextLogAnalyser, hDevIoAnalyserFileLog);
				fflush(hDevIoAnalyserFileLog);
				// indiquer l'activité
				if(bDevIoAnalyserFlipFlop)
				{
					VioWrtCharStr("|",1,37,2,NULL_HVIO);
				}
				else
				{
					VioWrtCharStr("-",1,37,2,NULL_HVIO);				
				}

				bDevIoAnalyserFlipFlop = !bDevIoAnalyserFlipFlop ;

				bSuccess = TRUE ;
			}

			// fin Protection réentrance.
			LeaveCriticalSection(&sAnalyserTraceSection);


		}
	}

return(bSuccess);
}

DEVIO_KIT BOOL DevIOAnalyserLogWriteAppend(PSZ pszFormat,...)
{
va_list argp;
BOOL  bSuccess = FALSE ;
CHAR  aucDevIOTextLogAnalyser[1024];
	
	va_start(argp,pszFormat);

	// sans commentaires, on écrit !
	if(bDevIOAnalyserLog)
	{
		if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
		{
			aucDevIOTextLogAnalyser[ sizeof aucDevIOTextLogAnalyser - 1 ] = '\0';
			_vsnprintf(aucDevIOTextLogAnalyser,sizeof aucDevIOTextLogAnalyser - 1,pszFormat,argp);

			// Protection réentrance.
			EnterCriticalSection(&sAnalyserTraceSection);

			if(hDevIoAnalyserFileLog)
			{
				fputs(aucDevIOTextLogAnalyser, hDevIoAnalyserFileLog);
				fflush(hDevIoAnalyserFileLog);
				// indiquer l'activité
				if(bDevIoAnalyserFlipFlop)
				{
					VioWrtCharStr("|",1,37,2,NULL_HVIO);
				}
				else
				{
					VioWrtCharStr("-",1,37,2,NULL_HVIO);				
				}

				bDevIoAnalyserFlipFlop = !bDevIoAnalyserFlipFlop ;

				bSuccess = TRUE ;
			}
			// fin Protection réentrance.
			LeaveCriticalSection(&sAnalyserTraceSection);

		}
	}

return(bSuccess);
}

DEVIO_KIT VOID DevIOAnalyserLogClose(VOID)
{
CHAR  aucDevIOTextAnalyser[128];

	// Rideau !!

	// Protection réentrance.
	EnterCriticalSection(&sAnalyserTraceSection);
	
	if(hDevIoAnalyserFileLog)
	{
		fclose(hDevIoAnalyserFileLog);
		bDevIOAnalyserLog = FALSE ;

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"LOGS OFF");
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
						37,4,NULL_HVIO);	
	}

	// fin Protection réentrance.
	LeaveCriticalSection(&sAnalyserTraceSection);
}

DEVIO_KIT VOID DevIOAnalyserChangeHexaAscii(VOID)
{
	if(pDevIOAnalyser->sModeAffichage==LNKDBG_MODE_ASCII)
	{
		pDevIOAnalyser->sModeAffichage=LNKDBG_MODE_HEXA;
	}
	else
	{
		pDevIOAnalyser->sModeAffichage=LNKDBG_MODE_ASCII;
	}
}

DEVIO_KIT VOID DevIOAnalyserHexaAscii(USHORT usMode)
{
	static int firstCall = TRUE;

	if ( usMode == DEVIO_ANALYSER_HEXA && pDevIOAnalyser->sModeAffichage != LNKDBG_MODE_HEXA )
	{
		VioWrtCharStr("HEXA ",(USHORT)strlen("HEXA "),
					 37,42,NULL_HVIO);
		pDevIOAnalyser->sModeAffichage=LNKDBG_MODE_HEXA;
		DevIOAnalyserLogWrite("HEXA");
	}
	else if ( usMode == DEVIO_ANALYSER_ASCII && ( pDevIOAnalyser->sModeAffichage != LNKDBG_MODE_ASCII || firstCall ) )
	{
		firstCall = FALSE;
		VioWrtCharStr("ASCII",(USHORT)strlen("ASCII"),
					 37,42,NULL_HVIO);
		pDevIOAnalyser->sModeAffichage=LNKDBG_MODE_ASCII;
		DevIOAnalyserLogWrite("ASCII");
	}
}

DEVIO_KIT VOID DevIOAnalyserSetDataMode(VOID)
{
	if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
	{
		EnterCriticalSection(&pDevIOAnalyser->SectionCritique);

		pDevIOAnalyser->byAttributCar = CAR_GRIS_FOND_BLEU;
		pDevIOAnalyser->byAttributCarInv = CAR_BLEU_FOND_GRIS;

		szReceivePrefix = "\nRECEIVE:";
		szSendPrefix = "\nSEND:";

		LeaveCriticalSection(&pDevIOAnalyser->SectionCritique);
	}
}

DEVIO_KIT VOID DevIOAnalyserSetCommandMode(VOID)
{
	if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
	{
		EnterCriticalSection(&pDevIOAnalyser->SectionCritique);

		pDevIOAnalyser->byAttributCar = CAR_JAUNE_CLAIR_FOND_BLEU;
		pDevIOAnalyser->byAttributCarInv = CAR_BLEU_FOND_JAUNE_CLAIR;

		szReceivePrefix = "\nRECEIVE_CMD:";
		szSendPrefix = "\nSEND_CMD:";

		LeaveCriticalSection(&pDevIOAnalyser->SectionCritique);
	}
}

DEVIO_KIT VOID DevIOAnalyserSetKeyHandler(PDEVIOCALLBACKANALYSERKEY pHdlKey)
{
	// Handler des touches clavier de l'Application
	pDevIOAnalyserHdlKey = pHdlKey ;
}

DEVIO_KIT VOID DevIOAnalyserSetLogPath(PSZ pszPath)
{
	strcpy(achDevIOAnalyserPathLog,pszPath);
}

VOID DevIOAnalyserMenu(VOID)
{
INT iKey;
CHAR achHoro[50];
CHAR  aucDevIOTextAnalyser[128];

	if(bMenuInhibition)
		return;

	if(kbhit())
	{
		iKey = getch();
		switch(iKey)
		{
		case 'H':
		case 'h':
			DevIOAnalyserHexaAscii(DEVIO_ANALYSER_HEXA);
			break;
		case 'A':
		case 'a':
			DevIOAnalyserHexaAscii(DEVIO_ANALYSER_ASCII);
			break;
		case 'T':
		case 't':
		case 'L':
		case 'l':
			// trace dans un fichier ASCII des communications

			if(bDevIOAnalyserLog)
			{
				DevIOAnalyserLogWrite("LOGOFF");
				bDevIOAnalyserLog = FALSE;
				DevIOAnalyserLogClose();
			}
			else
			{
				bDevIOAnalyserLog = TRUE;
				// reprise de l'anayseur en cours ou création par défaut
				if(strlen(achDevIOAnalyserPathLog))
				{
					DevIOAnalyserLogOpen(achDevIOAnalyserPathLog,TRUE);
				}
				else
				{
					DevIOAnalyserLogOpen(NULL,TRUE);
				}
				DevIOAnalyserLogWrite("LOGON");
			}
			break;
		default:
			// pour communiquer si besoin à l'appli
			if(pDevIOAnalyserHdlKey)
			{
				pDevIOAnalyserHdlKey(iKey);
			}

			iDevIOAnalyserHitKey = iKey ;
			break;
		}
	}


	aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
	_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"%s",DevIOAnalyserTimeT(achHoro, sizeof achHoro));
	VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser), 37,20,NULL_HVIO);
	
}

INT DevIOAnalyserGetKey(VOID)
{
INT iKey = DEVIO_UNSIGNIFIANT ;

	if(iDevIOAnalyserHitKey != DEVIO_UNSIGNIFIANT)
	{
		iKey = iDevIOAnalyserHitKey ;
		iDevIOAnalyserHitKey = DEVIO_UNSIGNIFIANT;
	}

return(iKey);
}

DEVIO_KIT VOID DevIOAnalyserSet(PSZ pszAnalyser, PSZ pszVersion)
{           
_DEVIO_VERSION sDevIOVersion;
CHAR  achHoro[50];
CHAR  aucDevIOTextAnalyser[1024];

	ulTimeTx = ulTimeRx = GetTickCount();
    
	// Lire la version de DEVIO
	DevIOGetVersion(&sDevIOVersion);

	aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
	_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"%s %s %s V%u.%02u ",pszVersion,
		sDevIOVersion.achId,sDevIOVersion.achName,
		sDevIOVersion.usVersion,sDevIOVersion.usRevision);

	if((_stricmp(pszAnalyser,DEVIO_ANALYSER_TXRX) == 0 )||
		(_stricmp(pszAnalyser,DEVIO_ANALYSER_TXRX_LOG) == 0 ))
	{
		//38,80
        EcranInitMode(38,80,FOND_GRIS,aucDevIOTextAnalyser);
		memset(aucDevIOTextVideEspaces,' ',78);

		CurseurMode(10,FALSE);
        /* Initialisation du deboggue de l'api lnk */
        pDevIOAnalyser = LnkDbgEnLigneInit(
                                      CAR_GRIS_FOND_BLEU,
                                      CAR_GRIS_FOND_BLEU, 
                                      CAR_BLEU_FOND_GRIS,   
                                      2,14,78,34,
                                      LNKDBG_MODE_ASCII,
                                      LNKDBG_CADRE_DOUBLE);

		usDevIOTypeAnalyser = TXRX ;

		if(_stricmp(pszAnalyser,DEVIO_ANALYSER_TXRX_LOG) == 0 )
		{
			bDevIOAnalyserLog = TRUE;
			// reprise de l'anayseur en cours ou création par défaut
			if(strlen(achDevIOAnalyserPathLog))
			{
				DevIOAnalyserLogOpen(achDevIOAnalyserPathLog,TRUE);
			}
			else
			{
				DevIOAnalyserLogOpen(NULL,TRUE);
			}
		}
	}
	else if((_stricmp(pszAnalyser,DEVIO_ANALYSER_TXRXSIG) == 0 )||
		(_stricmp(pszAnalyser,DEVIO_ANALYSER_TXRXSIG_LOG) == 0 ))
	{
		//38,80
        EcranInitMode(38,80,FOND_GRIS,aucDevIOTextAnalyser);
		memset(aucDevIOTextVideEspaces,' ',78);

        CurseurMode(10,FALSE);
        /* Initialisation du deboggue de l'api lnk */
        pDevIOAnalyser = LnkDbgSignauxEnLigneInit( 
                                      CAR_GRIS_FOND_BLEU,
                                      CAR_GRIS_FOND_BLEU, 
                                      CAR_BLEU_FOND_GRIS,   
                                      2,12,77,
                                      LNKDBG_CADRE_DOUBLE);
		
		usDevIOTypeAnalyser = TXRX_JUNCTION ;

		if(_stricmp(pszAnalyser,DEVIO_ANALYSER_TXRXSIG_LOG) == 0 )
		{
			bDevIOAnalyserLog = TRUE;
			// reprise de l'anayseur en cours ou création par défaut
			if(strlen(achDevIOAnalyserPathLog))
			{
				DevIOAnalyserLogOpen(achDevIOAnalyserPathLog,TRUE);
			}
			else
			{
				DevIOAnalyserLogOpen(NULL,TRUE);
			}
		}

	}
	// recréer pour la trace, car le buffer a été modifé par lOPEN LOG
	aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
	_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"%s %s %s V%u.%u ",pszVersion,
		sDevIOVersion.achId,sDevIOVersion.achName,
		sDevIOVersion.usVersion,sDevIOVersion.usRevision);

	DevIOAnalyserLogWrite("START %s %s",DevIOAnalyserTimeT( achHoro, sizeof achHoro ),
											aucDevIOTextAnalyser);
}

DEVIO_KIT VOID DevIOAnalyserLines(INT iLine,PCHAR pucBuffer,USHORT usNbre, 
						BOOL bDtr,BOOL bDsr,
						BOOL bRing,BOOL bCd, BOOL bRts, BOOL bCts)
{
	DevIOAnalyserLinesID(iLine, "", pucBuffer, usNbre, 
						bDtr, bDsr,
						bRing, bCd, bRts, bCts);
}

DEVIO_KIT VOID DevIOAnalyserLinesID(INT iLine,PCHAR pucId,PCHAR pucBuffer,USHORT usNbre, 
						BOOL bDtr,BOOL bDsr,
						BOOL bRing,BOOL bCd, BOOL bRts, BOOL bCts)
{
USHORT usCmp;
CHAR  aucDevIOTextAnalyser[128];
USHORT usNbreVisible;
PCHAR pucBufferVisible;
BOOL freeBufferVisible = FALSE;

   if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
   {
	   // teste des choix 
		DevIOAnalyserMenu();

		// mémorise rpour affichage permanent
		sDevIoAnalyserJunction.bDtr  = bDtr ;
		sDevIoAnalyserJunction.bDsr  = bDsr ;
		sDevIoAnalyserJunction.bRing = bRing ;
		sDevIoAnalyserJunction.bCd   = bCd ;
		sDevIoAnalyserJunction.bRts  = bRts ;
		sDevIoAnalyserJunction.bCts  = bCts ;

		if ( pDevIOAnalyser->sModeAffichage == LNKDBG_MODE_HEXA )
		{
			pucBufferVisible = pucBuffer;
			usNbreVisible = usNbre;
		}
		else
		{
			// convertir les caractères non imprimables
			USHORT bufferIndex;

			pucBufferVisible = MemAlloc(4 * usNbre + 1);
			freeBufferVisible = TRUE;
			usNbreVisible = 0;

			for ( bufferIndex = 0; bufferIndex < usNbre; ++bufferIndex )
			{
				UCHAR c = pucBuffer[ bufferIndex ];

				if ( c == '<' )
				{
					pucBufferVisible[ usNbreVisible++ ] = '<';
					pucBufferVisible[ usNbreVisible++ ] = 'L';
					pucBufferVisible[ usNbreVisible++ ] = 'T';
					pucBufferVisible[ usNbreVisible++ ] = '>';
				}
				else if ( c == '>' )
				{
					pucBufferVisible[ usNbreVisible++ ] = '<';
					pucBufferVisible[ usNbreVisible++ ] = 'G';
					pucBufferVisible[ usNbreVisible++ ] = 'T';
					pucBufferVisible[ usNbreVisible++ ] = '>';
				}
				else if ( isprint( c ) )
				{
					pucBufferVisible[ usNbreVisible++ ] = c;
				}
				else
				{
					unsigned char msb = c >> 4 & 0x0F;
					unsigned char lsb = c & 0x0F;

					pucBufferVisible[ usNbreVisible++ ] = '<';
					pucBufferVisible[ usNbreVisible++ ] = (msb < 10 ? '0' + msb: 'A' + msb - 10 );
					pucBufferVisible[ usNbreVisible++ ] = (lsb < 10 ? '0' + lsb: 'A' + lsb - 10 );
					pucBufferVisible[ usNbreVisible++ ] = '>';
				}
			}
		}

		if((iLine == DEVIO_ANALYSER_RECEIVE) || (iLine == DEVIO_ANALYSER_RECEIVE_ERROR) )
		{
			// réception
			// afficher le nombre de caractères émis ou transmis
			aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
			_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"RECEIVE %05u",usNbre);
			VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
						 37,50,NULL_HVIO);
			// Timing
			ulDiffTimeRxRx = GetTickCount() - ulTimeRx ;
			ulTimeRx = GetTickCount();
			ulDiffTimeTxRx = ulTimeRx - ulTimeTx ;

			if(usDevIOTypeAnalyser == TXRX )
			{
				if (pucId != 0 && pucId[0] != 0)
				{
					BYTE byAttributCar = pDevIOAnalyser->byAttributCar;
					BYTE byAttributCarInv = pDevIOAnalyser->byAttributCarInv;
					SHORT sModeAffichage = pDevIOAnalyser->sModeAffichage;

					pDevIOAnalyser->byAttributCar = CAR_JAUNE_CLAIR_FOND_BLEU;
					pDevIOAnalyser->byAttributCarInv = CAR_BLEU_FOND_JAUNE_CLAIR;
					pDevIOAnalyser->sModeAffichage = LNKDBG_MODE_ASCII;

					LnkDbgAfficherBuffer( pDevIOAnalyser,
										  pucId,
										  strlen(pucId),
										  LNKDBG_RECEPTION);
					LnkDbgAfficherBuffer( pDevIOAnalyser,
										  ":",
										  1,
										  LNKDBG_RECEPTION);

					pDevIOAnalyser->byAttributCar = byAttributCar;
					pDevIOAnalyser->byAttributCarInv = byAttributCarInv;
					pDevIOAnalyser->sModeAffichage = sModeAffichage;
				}

				// affichage unique des données
				LnkDbgAfficherBuffer( pDevIOAnalyser,
									  pucBufferVisible,
									  usNbreVisible,
									  LNKDBG_RECEPTION);
			}
			else  	if(usDevIOTypeAnalyser == TXRX_JUNCTION )
			{
				// données et signaux
				LnkDbgSignauxAfficherBuffer(pDevIOAnalyser,
											pucBufferVisible,
											usNbreVisible,
											LNKDBG_RECEPTION,
											sDevIoAnalyserJunction.bRts,    
											sDevIoAnalyserJunction.bCts,    
											sDevIoAnalyserJunction.bDsr,    
											sDevIoAnalyserJunction.bCd);
			}
			
			if (pucId != 0 && pucId[0] != 0)
			{
				DevIOAnalyserLogWrite("RECEIVE Nb%u Dtr=%u Dsr=%u Ring=%u Cd=%u Rts=%u Cts=%u ID=%s :",usNbre,
											bDtr,bDsr,bRing,bCd,bRts,bCts,pucId);
			}
			else
			{
				DevIOAnalyserLogWrite("RECEIVE Nb%u Dtr=%u Dsr=%u Ring=%u Cd=%u Rts=%u Cts=%u :",usNbre,
											bDtr,bDsr,bRing,bCd,bRts,bCts);
			}

			if(bDevIOAnalyserLog && usNbreVisible > 0)
			{
				// Protection réentrance.
				EnterCriticalSection(&sAnalyserTraceSection);
				if(iLine == DEVIO_ANALYSER_RECEIVE)
				{
					fputs(szReceivePrefix, hDevIoAnalyserFileLog);
				}
				else
				{
					fputs("\nRECEIVE_ERROR:", hDevIoAnalyserFileLog);
				}

				if(pDevIOAnalyser->sModeAffichage==LNKDBG_MODE_HEXA)
				{
					for(usCmp = 0 ; usCmp < usNbreVisible ; usCmp++)
					{
						fprintf(hDevIoAnalyserFileLog,"%02hx",(BYTE)pucBufferVisible[usCmp]);
					}
				}
				else
				{
					for(usCmp = 0 ; usCmp < usNbreVisible ; usCmp++)
					{
						fprintf(hDevIoAnalyserFileLog,"%c",(BYTE)pucBufferVisible[usCmp]);
					}
				}
				// fin Protection réentrance.
				LeaveCriticalSection(&sAnalyserTraceSection);
			}
		}
		else if(iLine == DEVIO_ANALYSER_SEND)
		{
			// afficher le nombre de caractères émis ou transmis
			aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
			_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"SEND %05u",usNbre);
			VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
						 37,66,NULL_HVIO);

			// Timnig
			ulDiffTimeTxTx = GetTickCount() - ulTimeTx ;
			ulTimeTx = GetTickCount();
			ulDiffTimeRxTx = ulTimeTx - ulTimeRx ;

			if(usDevIOTypeAnalyser == TXRX )
			{
				if (pucId != 0 && pucId[0] != 0)
				{
					BYTE byAttributCar = pDevIOAnalyser->byAttributCar;
					BYTE byAttributCarInv = pDevIOAnalyser->byAttributCarInv;
					SHORT sModeAffichage = pDevIOAnalyser->sModeAffichage;

					pDevIOAnalyser->byAttributCar = CAR_JAUNE_CLAIR_FOND_BLEU;
					pDevIOAnalyser->byAttributCarInv = CAR_BLEU_FOND_JAUNE_CLAIR;
					pDevIOAnalyser->sModeAffichage = LNKDBG_MODE_ASCII;

					LnkDbgAfficherBuffer( pDevIOAnalyser,
										  pucId,
										  strlen(pucId),
										  LNKDBG_EMISSION);
					LnkDbgAfficherBuffer( pDevIOAnalyser,
										  ":",
										  1,
										  LNKDBG_EMISSION);

					pDevIOAnalyser->byAttributCar = byAttributCar;
					pDevIOAnalyser->byAttributCarInv = byAttributCarInv;
					pDevIOAnalyser->sModeAffichage = sModeAffichage;
				}

				// émission
				LnkDbgAfficherBuffer( pDevIOAnalyser,
									  pucBufferVisible,
									  usNbreVisible,
									  LNKDBG_EMISSION);
			}
			else  	if(usDevIOTypeAnalyser == TXRX_JUNCTION )
			{
				// émission
				LnkDbgSignauxAfficherBuffer(pDevIOAnalyser,
											pucBufferVisible,
											usNbreVisible,
											LNKDBG_EMISSION,
											sDevIoAnalyserJunction.bRts,    
											sDevIoAnalyserJunction.bCts,    
											sDevIoAnalyserJunction.bDsr,    
											sDevIoAnalyserJunction.bCd);
			}

			if (pucId != 0 && pucId[0] != 0)
			{
				DevIOAnalyserLogWrite("SEND  Nb%u Dtr=%u Dsr=%u Ring=%u Cd=%u Rts=%u Cts=%u ID=%s :",usNbre,
											bDtr,bDsr,bRing,bCd,bRts,bCts,pucId);
			}
			else
			{
				DevIOAnalyserLogWrite("SEND  Nb%u Dtr=%u Dsr=%u Ring=%u Cd=%u Rts=%u Cts=%u :",usNbre,
											bDtr,bDsr,bRing,bCd,bRts,bCts);
			}

			if(bDevIOAnalyserLog && usNbreVisible > 0)
			{
				// Protection réentrance.
				EnterCriticalSection(&sAnalyserTraceSection);

				fputs(szSendPrefix, hDevIoAnalyserFileLog);
				if(pDevIOAnalyser->sModeAffichage==LNKDBG_MODE_HEXA)
				{
					for(usCmp = 0 ; usCmp < usNbreVisible ; usCmp++)
					{
						fprintf(hDevIoAnalyserFileLog,"%02hx",(BYTE)pucBufferVisible[usCmp]);
					}
				}
				else
				{
					for(usCmp = 0 ; usCmp < usNbreVisible ; usCmp++)
					{
						fprintf(hDevIoAnalyserFileLog,"%c",(BYTE)pucBufferVisible[usCmp]);
					}

				}
				// fin Protection réentrance.
				LeaveCriticalSection(&sAnalyserTraceSection);
			}
		}

		if ( freeBufferVisible )
		{
			MemFree( pucBufferVisible );
		}
   }
}

DEVIO_KIT VOID DevIOAnalyserLinesError(PSZ pszFormat,...)
{
va_list argp;
CHAR  aucDevIOTextAnalyser[1024];
BOOL  bModeChanged = FALSE;
BYTE  byAttributCar;
BYTE  byAttributCarInv;

	va_start(argp,pszFormat);

	if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
	{
		// teste des choix 
		DevIOAnalyserMenu();

		EnterCriticalSection(&pDevIOAnalyser->SectionCritique);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_vsnprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,pszFormat,argp);

		if ( pDevIOAnalyser->sModeAffichage != LNKDBG_MODE_ASCII )
		{
			LnkDbgChangeMode( pDevIOAnalyser );
			bModeChanged = TRUE;
		}
		byAttributCar = pDevIOAnalyser->byAttributCar;
		byAttributCarInv = pDevIOAnalyser->byAttributCarInv;
		pDevIOAnalyser->byAttributCar = CAR_ROUGE_CLAIR_FOND_BLEU;
		pDevIOAnalyser->byAttributCarInv = pDevIOAnalyser->byAttributCarInv == (CAR_BLEU_FOND_GRIS) ? CAR_ROUGE_CLAIR_FOND_GRIS : CAR_ROUGE_CLAIR_FOND_JAUNE_CLAIR;
		if(usDevIOTypeAnalyser == TXRX )
		{
			LnkDbgAfficherBuffer( pDevIOAnalyser,
								  aucDevIOTextAnalyser,
								  strlen(aucDevIOTextAnalyser),
								  LNKDBG_RECEPTION);
		}
		else
		{
			LnkDbgSignauxAfficherBuffer(pDevIOAnalyser,
										aucDevIOTextAnalyser,
										strlen(aucDevIOTextAnalyser),
										LNKDBG_RECEPTION,
										sDevIoAnalyserJunction.bRts,    
										sDevIoAnalyserJunction.bCts,    
										sDevIoAnalyserJunction.bDsr,    
										sDevIoAnalyserJunction.bCd);
		}
		pDevIOAnalyser->byAttributCar = byAttributCar;
		pDevIOAnalyser->byAttributCarInv = byAttributCarInv;
		if ( bModeChanged )
		{
			LnkDbgChangeMode( pDevIOAnalyser );
		}

		LeaveCriticalSection(&pDevIOAnalyser->SectionCritique);
		
		DevIOAnalyserLogWrite("ERROR: %s",aucDevIOTextAnalyser);
	}
}

DEVIO_KIT VOID DevIOAnalyserMsg(PSZ pszFormat,...)
{
va_list argp;
CHAR  aucDevIOTextAnalyser[1024];

	va_start(argp,pszFormat);

	if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
	{
	   // teste des choix 
		DevIOAnalyserMenu();

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_vsnprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,pszFormat,argp);

		// effacer la ligne
		VioWrtCharStr(aucDevIOTextVideEspaces,(USHORT)strlen(aucDevIOTextVideEspaces),
					 35,2,NULL_HVIO);

		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)min( strlen(aucDevIOTextAnalyser), 80 - 2 ),
					 35,2,NULL_HVIO);

		DevIOAnalyserLogWrite("MSG: %s",aucDevIOTextAnalyser);
	}
}

DEVIO_KIT VOID DevIOAnalyserError(PSZ pszFormat,...)
{
va_list argp;
CHAR  aucDevIOTextAnalyser[1024];
CHAR cNormalAttribute = CAR_BLEU_FOND_GRIS;
CHAR cErrorAttribute = CAR_ROUGE_CLAIR_FOND_GRIS;
USHORT textSize;
   
	va_start(argp,pszFormat);

	if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
	{
	   // teste des choix 
		DevIOAnalyserMenu();

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_vsnprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,pszFormat,argp);

		// effacer la ligne
		textSize = (USHORT)(strlen(aucDevIOTextVideEspaces));
		VioWrtCharStr(aucDevIOTextVideEspaces, textSize, 36, 2, NULL_HVIO);
		VioWrtNAttr(&cNormalAttribute, textSize, 36, 2, NULL_HVIO);

		textSize = (USHORT)(min( strlen(aucDevIOTextAnalyser), 80 - 5 ));
		VioWrtNAttr(&cErrorAttribute, textSize, 36, 5, NULL_HVIO);
		VioWrtCharStr(aucDevIOTextAnalyser, textSize, 36, 5, NULL_HVIO);

		DevIOAnalyserLogWrite("ERROR: %s",aucDevIOTextAnalyser);
	}
}

DEVIO_KIT VOID DevIOAnalyserSetMenuInhibition(BOOL inhibit)
{
	bMenuInhibition = inhibit;
}

DEVIO_KIT VOID DevIOAnalyserClearError()
{
CHAR cNormalAttribute = CAR_BLEU_FOND_GRIS;
USHORT textSize;

	if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
	{
	   // teste des choix 
		DevIOAnalyserMenu();

		// effacer la ligne
		textSize = (USHORT)(strlen(aucDevIOTextVideEspaces));
		VioWrtCharStr(aucDevIOTextVideEspaces, textSize, 36, 2, NULL_HVIO);
		VioWrtNAttr(&cNormalAttribute, textSize, 36, 2, NULL_HVIO);
	}
}

DEVIO_KIT VOID DevIOAnalyserInformations(USHORT usLigne,PSZ pszFormat,...)
{
va_list argp;
CHAR  aucDevIOTextAnalyser[1024];
   
	va_start(argp,pszFormat);

	if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
	{
	   // teste des choix 
		DevIOAnalyserMenu();

		if((usLigne >= 3))
		{
			usLigne = 0 ;
		}

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_vsnprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,pszFormat,argp);

		// effacer la ligne
		VioWrtCharStr(aucDevIOTextVideEspaces,(USHORT)strlen(aucDevIOTextVideEspaces),
					 (USHORT)(usLigne + 7),2,NULL_HVIO);

		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)min( strlen(aucDevIOTextAnalyser), 80 - 2 ),
					 (USHORT)(usLigne + 7),2,NULL_HVIO);

		DevIOAnalyserLogWrite("INFO: %s",aucDevIOTextAnalyser);
	}
}

DEVIO_KIT VOID DevIOAnalyserSetup(_DEVIO_CHANNEL_PARAMETERS	sChannelParameters)
{
CHAR  aucDevIOTextAnalyser[128];

	if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
	{
	   // teste des choix 
		DevIOAnalyserMenu();

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"Speed  : %07lu",sChannelParameters.ulSpeed);
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
				 1,3,NULL_HVIO);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"Parity : %s   ",DevIoParity2Text(
													sChannelParameters.usParity) );
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
				 2,3,NULL_HVIO);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"Stop   : %s   ",DevIoStopBits2Text(
													sChannelParameters.usStopBits));
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 3,3,NULL_HVIO);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"Data   : %u   ",sChannelParameters.usData);
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 4,3,NULL_HVIO);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"Others : %s                                                            ",
										sChannelParameters.aucParameters);
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 5,3,NULL_HVIO);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"Session:  %06lu ",sChannelParameters.ulTimeOutSession);
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 1,26,NULL_HVIO);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"Activity: %06lu ",sChannelParameters.ulInactivityDetectionDelay);
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 2,26,NULL_HVIO);

		DevIOAnalyserLogWrite(
		"SETUP SPEED %lu PARITY %s STOPBITS %s DATA %u OTHERS %s SESSION %lu ACTIVITY %lu",
			sChannelParameters.ulSpeed,
			DevIoParity2Text(sChannelParameters.usParity),
			DevIoStopBits2Text(sChannelParameters.usStopBits),
			sChannelParameters.usData,
			sChannelParameters.aucParameters,
			sChannelParameters.ulTimeOutSession,
			sChannelParameters.ulInactivityDetectionDelay);
	}
}

DEVIO_KIT VOID DevIOAnalyserCleanSetup()
{
	if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
	{
		CHAR aucDevIOTextCleanSetup[58 + 1];

		// teste des choix 
		DevIOAnalyserMenu();

		// effacer les lignes courtes (jusqu'aux timings exclus)
		memset(aucDevIOTextCleanSetup, ' ', sizeof aucDevIOTextCleanSetup);
		aucDevIOTextCleanSetup[sizeof(aucDevIOTextCleanSetup) - 1] = 0;

		VioWrtCharStr(aucDevIOTextCleanSetup,(USHORT)strlen(aucDevIOTextCleanSetup),
					  1,3,NULL_HVIO);

		VioWrtCharStr(aucDevIOTextCleanSetup,(USHORT)strlen(aucDevIOTextCleanSetup),
					  2,3,NULL_HVIO);

		VioWrtCharStr(aucDevIOTextCleanSetup,(USHORT)strlen(aucDevIOTextCleanSetup),
					  3,3,NULL_HVIO);

		VioWrtCharStr(aucDevIOTextCleanSetup,(USHORT)strlen(aucDevIOTextCleanSetup),
					  4,3,NULL_HVIO);

		// Effacer la ligne complète
		VioWrtCharStr(aucDevIOTextVideEspaces,(USHORT)strlen(aucDevIOTextVideEspaces),
					  5,2,NULL_HVIO);
	}
}

DEVIO_KIT VOID DevIOAnalyserTiming(PSZ paucChannelAddress,USHORT usIdCnx)
{
BOOL  bSucces ;
ULONG ulTimeSession,ulTimeInactivity;
CHAR  aucDevIOTextAnalyser[128];

	if((usDevIOTypeAnalyser == TXRX ) || (usDevIOTypeAnalyser == TXRX_JUNCTION ))
	{
	   // teste des choix 
		DevIOAnalyserMenu();

		if ( getValueTimerCallback )
			bSucces = getValueTimerCallback(paucChannelAddress,  usIdCnx, &ulTimeSession, &ulTimeInactivity);
		else
			bSucces = DevIOChannelGetValueTimer(paucChannelAddress,  usIdCnx, &ulTimeSession, &ulTimeInactivity);

		if ( bSucces && ulTimeSession )
		{
			aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
			_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"=%06lu s",ulTimeSession/1000);
		}
		else
		{
			strcpy( aucDevIOTextAnalyser, "         " );

		}

		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 1,42,NULL_HVIO);

		if ( bSucces && ulTimeInactivity )
		{
			aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
			_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"=%06lu s",ulTimeInactivity/1000);
		}
		else
		{
			strcpy( aucDevIOTextAnalyser, "         " );

		}

		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 2,42,NULL_HVIO);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"TxRx:%08lu ms",ulDiffTimeTxRx);
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 1,61,NULL_HVIO);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"TxTx:%08lu ms",ulDiffTimeTxTx);
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 2,61,NULL_HVIO);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"RxTx:%08lu ms",ulDiffTimeRxTx);
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 3,61,NULL_HVIO);

		aucDevIOTextAnalyser[sizeof aucDevIOTextAnalyser - 1] = '\0';
		_snprintf(aucDevIOTextAnalyser,sizeof aucDevIOTextAnalyser - 1,"RxRx:%08lu ms",ulDiffTimeRxRx);
		VioWrtCharStr(aucDevIOTextAnalyser,(USHORT)strlen(aucDevIOTextAnalyser),
		 		 4,61,NULL_HVIO);
	}
}

DEVIO_KIT VOID DevIOAnalyserClose(VOID)
{
	DevIOAnalyserLogWrite("STOP");
	DevIOAnalyserLogClose();

}

DEVIO_KIT GetValueTimerCallback DevIOAnalyserSetGetValueTimerCallback(GetValueTimerCallback callback)
{
	GetValueTimerCallback oldCallback = getValueTimerCallback;
	getValueTimerCallback = callback;
	return oldCallback;
}
