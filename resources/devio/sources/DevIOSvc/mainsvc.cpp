#ifdef _MSC_VER
#pragma warning( disable : 4275 )
#endif

#define _WIN32_WINNT 0x0500
#include <windows.h>
#include <ServError.h>
#include <DevIO.h>
#include <DevIOKit.h>
#include <DevIOCreateThread.h>
extern "C" {
#include "servren.h"
#include "serv.h"
}

#include <nsecure.h>
#include <iostream>
#include <sys/timeb.h>

#include "ntservice.h"

extern "C" DEVIO_API VOID DevIOAbortStart();
extern "C" DEVIO_API BOOL DevIOCheckFileSecurity(LPCSTR pszSourceFile);

extern "C" {
typedef void (*StartingFct)(USHORT usVersion, USHORT usRevision, PCHAR pchPackNumber, PCHAR pszRepBin, PCHAR pszLineArgv, PCHAR pszArguments, PCHAR pszRepBase, USHORT usInitialisationType);
typedef void (*StartedFct)(USHORT usErreur, ULONG ulTime);
typedef void (*ClosingFct)();
typedef void (*ClosedFct)();
typedef void (*EventFct)(_PDEVIO_EVENT psEvent, BOOL bDetails);
}

#define MAX_ARGUMENTS	500		// 500 arguments max
struct _DevIoServerSetup{
	HINSTANCE  hInstance;
	HANDLE  hDevIOThreadEvenements;		// Handle du thread d'événements..
	_DEVIO_CLIENT_HANDLE	hDevIOClient;
	INT		iArgc;			// nombre d'arguments
	PCHAR	pcArg[MAX_ARGUMENTS+1];	// arguments 
	PCHAR	pszLineArgv;
	CHAR	pszServerName[DEVIO_LEN_OBJECT_NAME+1];
	CHAR	szRepBase[MAX_PATH+1];
	CHAR	szRepBin[MAX_PATH+1];
	PCHAR	pszArguments;
	BOOL    bDetails;
	BOOL    bQuiet;
	BOOL	bQuit;
	BOOL	bNoRegistryRecord;
	HINSTANCE hEventDll;
	StartingFct startingFct;
	StartedFct startedFct;
	ClosingFct closingFct;
	ClosedFct closedFct;
	EventFct eventFct;
} sDevIOServerSetup;

BOOL g_FamilyMask[256] = {0};
bool g_Timestamp = false;

PCHAR	pszArguments = 0;
PCHAR	pszArgumentsFile = 0;
PCHAR	pszArgumentsService = 0;

static HANDLE hEventClient;

#define MAX_MSG			1024	// longueur maxi d'un message dans les journaux
#define MAX_DATETIME	50		// longueur maxi d'une date time en ASCII "JJ/MM/AAAA HH:MN:SS"

enum _DevIOText{
	ID_MSG_START_THREAD_EVENT,
	ID_MSG_START_HOT,
	ID_MSG_START_COLD,
	ID_MSG_START_DEFAULT,
	ID_MSG_START_CONFIGURATION,
	ID_MSG_ERROR_THREAD_EVENT,
	ID_MSG_START_SERVER,
	ID_MSG_QUIT,
	ID_MSG_QUIT_2,
	ID_MSG_ALREADY,
};

#define  MAX_TEXTE_VALEURARRAY		 50	    // pour recevoir les valeurs des octets d'array en texte.
#define  MAX_TEXTE_VALEUR2TEXTE		 8192	// pour recevoir les valeurs d'object en texte
CHAR pszValeur2Text2[MAX_TEXTE_VALEUR2TEXTE+1];

PSZ DevIOValue2Text2(enum e_DEVIO_Objects usObjectType,_DEVIO_VALUE sValue)
{
CHAR pszValeurArray[MAX_TEXTE_VALEURARRAY+1];
USHORT usCmp,usNbValue;
	// raz chaine ;
	pszValeur2Text2[0] = 0 ;

	if(usObjectType != DEVIO_UNSIGNIFIANT)
	{
		if(usObjectType & DEVIO_DATA_TYPE_2_DOUBLE )
		{
			// il s'agit d'une E/S soumise à une formule => le résultat est forcé au
			// format DOUBLE
			sprintf(pszValeur2Text2,"<><%e>",sValue.d);
		}
		else
		{
			switch(usObjectType)
			{
			case DEVIO_SERVER:
				strcpy(pszValeur2Text2,"<Server><>");
				break;
			case DEVIO_CHANNEL_INTERFACE:
				strcpy(pszValeur2Text2,"<><ChannelInterface>");
				break;
			case DEVIO_CHANNEL_PARAMETERS:
				strcpy(pszValeur2Text2,"<><ChannelParameters>");
				break;
			case DEVIO_BOARD:
				sprintf(pszValeur2Text2,"<%x><%u>",sValue.us,sValue.us);
				break;
			case DEVIO_CHANNEL:
				sprintf(pszValeur2Text2,"<%x><%u> ",sValue.us,sValue.us);
				break;
			case DEVIO_EQUIPMENT_INTERFACE:
				sprintf(pszValeur2Text2,"<%x><%u>",sValue.us,sValue.us);
				break;
			case DEVIO_EQUIPMENT:
				sprintf(pszValeur2Text2,"<%x><%u>",sValue.us,sValue.us);
				break;
			case DEVIO_BLOC:
				sprintf(pszValeur2Text2,"<%x><%u>",sValue.us,sValue.us);
				break;
			case DEVIO_DATA_BOOL:
				sprintf(pszValeur2Text2,"<%x><%u>",sValue.b,sValue.b);
				break;
			case DEVIO_DATA_BYTE:
				sprintf(pszValeur2Text2,"<%x><%u>",sValue.by,sValue.by);
				break;
			case DEVIO_DATA_UCHAR:
				sprintf(pszValeur2Text2,"<%x><%c>",sValue.c,sValue.c);
				break;
			case DEVIO_DATA_CHAR:
				sprintf(pszValeur2Text2,"<%x><%c>",sValue.c,sValue.c);
				break;
			case DEVIO_DATA_USHORT:
				sprintf(pszValeur2Text2,"<%x><%hu>",sValue.us,sValue.us);
				break;
			case DEVIO_DATA_SHORT:
				sprintf(pszValeur2Text2,"<%x><%hi>",sValue.s,sValue.s);
				break;
			case DEVIO_DATA_UINT:
				sprintf(pszValeur2Text2,"<%x><%u>",sValue.ui,sValue.ui);
				break;
			case DEVIO_DATA_INT:
				sprintf(pszValeur2Text2,"<%x><%i>",sValue.i,sValue.i);
				break;
			case DEVIO_DATA_ULONG:
				sprintf(pszValeur2Text2,"<%lx><%lu>",sValue.ul,sValue.ul);
				break;
			case DEVIO_DATA_LONG:
				sprintf(pszValeur2Text2,"<%lx><%li>",sValue.l,sValue.l);
				break;
			case DEVIO_DATA_FLOAT:
				sprintf(pszValeur2Text2,"<><%10.10g>",sValue.f);
				break;
			case DEVIO_DATA_DOUBLE:
				sprintf(pszValeur2Text2,"<><%20.20g>",sValue.d);
				break;
			case DEVIO_DATA_DAY_TIME:
				sprintf(pszValeur2Text2,"<><DayTime>");
				break;
			case DEVIO_DATA_STRUCTURE:
				sprintf(pszValeur2Text2,"<%u><%u>	",
							sValue.sBuffer.usLengthMax,sValue.sBuffer.usLength);

				for(usCmp = 0 ; usCmp < sValue.sBuffer.usLength ; usCmp++)
				{
					if((strlen(pszValeur2Text2) + sizeof(pszValeurArray) ) >= MAX_TEXTE_VALEUR2TEXTE)
						break;

					// encore de la place...creer l'affichage de la valeur de cet octet
					sprintf(pszValeurArray,"<%02x>",
						((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
					// ajouter la valeur
					strcat(pszValeur2Text2,pszValeurArray);
				}
				break;
			case DEVIO_DATA_ARRAY:
			case DEVIO_DATA_STRING:
			case DEVIO_DATA_COUNTER:
			case DEVIO_DATA_CHRONOMETER:
				// nombre de valeurs dans le buffer : les chrono et compteurs sont vus comme des tableaux
				usNbValue = DevIONumberOfValueInBuffer(&sValue)	 ;
				// en entete les nombre de valeur max et reelle dans le tableau
				sprintf(pszValeur2Text2,"<%u><%u>	",
						DevIOMaxNumberOfValueInBuffer(&sValue),	usNbValue	);
				// derrière, les valeurs réelle
				for(usCmp = 0 ; usCmp < usNbValue ; usCmp++)
				{
					if((strlen(pszValeur2Text2) + sizeof(pszValeurArray) ) < MAX_TEXTE_VALEUR2TEXTE)
					{
						// encore de la place...creer l'affichage de l avaleur de cet octet
						sprintf(pszValeurArray,"%s",
										DevIOTxtValueInBuffer(&sValue,usCmp));
						// ajouter la valeur
						strcat(pszValeur2Text2,pszValeurArray);
					}
				}
				break;	
			case DEVIO_DATA_HISTORICAL:
				sprintf(pszValeur2Text2,"<><?Historical>");
				break;
			case DEVIO_DATA_HISTORICALS_RECORDS:	
				sprintf(pszValeur2Text2,"<><?HistoricalRecords>");
				break;
			case DEVIO_DATA_FILE:
				sprintf(pszValeur2Text2,"<><?File>");
				break;
			case DEVIO_DATA_PHYSICAL:
				sprintf(pszValeur2Text2,"<><%e>",sValue.d);
				break;
			case DEVIO_DATA_LOGICAL:
			case DEVIO_DATA_ALARM:
				sprintf(pszValeur2Text2,"<%x><%u>",sValue.b,sValue.b);
				break;

			case DEVIO_OBJECTS_LOGICAL:
				return DevIOValue2Text2(DEVIO_DATA_BOOL, sValue);
				break;
			case DEVIO_OBJECTS_ARRAY:
				return DevIOValue2Text2(DEVIO_DATA_ARRAY, sValue);
				break;
			case DEVIO_OBJECTS_INTEGER:
				return DevIOValue2Text2(DEVIO_DATA_LONG, sValue);
				break;
			case DEVIO_OBJECTS_REAL:
				return DevIOValue2Text2(DEVIO_DATA_DOUBLE, sValue);
				break;

			default:
				sprintf(pszValeur2Text2,"<><?ObjectType:%u> ",usObjectType);
				break;
			}
		}
	}
	else
	{
		sprintf(pszValeur2Text2,"<><?ObjectType:%u> ",usObjectType);
	}

return(pszValeur2Text2);
}


PSZ DevIOTextLangage(INT iId, PUSHORT pusLenMsg)
{
PSZ pszMsg;

	switch(iId)
	{
	case ID_MSG_START_THREAD_EVENT :
		pszMsg = "Start events thread...";
		break;
	case ID_MSG_START_HOT :
		pszMsg = "Hot Start...";
		break;
	case ID_MSG_START_COLD :
		pszMsg = "Cold Start...";
		break;
	case ID_MSG_START_DEFAULT :
		pszMsg = "Start with default values ...";
		break;
	case ID_MSG_START_CONFIGURATION :
		pszMsg = "Start with configuration options...";
		break;
	case ID_MSG_ERROR_THREAD_EVENT :
		pszMsg = "error events thread...";
		break;
	case ID_MSG_START_SERVER:
		pszMsg = "Start server ...";
		break;
	case ID_MSG_QUIT :
		pszMsg = "Stop server ...";
		break;
	case ID_MSG_QUIT_2:
		pszMsg = "Server stopped";
		break;
	case ID_MSG_ALREADY:
		pszMsg = "DevIO Already started or Project opened in Read/Write mode in DevIO Studio";
		break;
	default:
		pszMsg = "unknown text";
		break;
	}
	if(pusLenMsg)
		*pusLenMsg = (USHORT)(strlen(pszMsg)) ;

return(pszMsg);
}

VOID DevioTime2Text(time_t ulTime, PSZ pszHoro)
{
struct tm*  pstTime;

    // Lire la date et l'heure.
    pstTime = localtime(&ulTime);

    if(pstTime)
    {
        // Formater.
        sprintf(pszHoro,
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
}

VOID DevIoScreenMsgInternal(BOOL nl, PSZ pszFormat, va_list argp)
{
CHAR aucDevIOMsg[MAX_MSG+1];
	   
	if (NtService::service().mode() != NtService::ConsoleMode || sDevIOServerSetup.bQuiet)
		return;

	int r = _vsnprintf(aucDevIOMsg, MAX_MSG, pszFormat, argp);
	aucDevIOMsg[MAX_MSG] = '\0';
	std::cout << aucDevIOMsg;
	if (r == -1)
		std::cout << " ...";

	if (nl)
		std::cout << std::endl;
}

VOID DevIoScreenMsg(PSZ pszFormat, ...)
{
va_list argp;
	va_start(argp, pszFormat);
	DevIoScreenMsgInternal(TRUE, pszFormat, argp);
}

VOID DevIoScreenMsgNoNL(PSZ pszFormat, ...)
{
va_list argp;
	va_start(argp, pszFormat);
	DevIoScreenMsgInternal(FALSE, pszFormat, argp);
}

void signalMainServiceThread(NtService::SignalReason signalReason)
{
	switch ( signalReason )
	{
		case NtService::Pause:
		{
			NtService::service().state( NtService::Paused );
			break;
		}

		case NtService::Continue:
		{
			// Indique au serveur de relire le fichier de configuration:
			NtService::service().state( NtService::ContinuePending );
		//	std::cout << "break" << std::endl;
			break;
		}

		case NtService::Break:
			if (NtService::service().mode() != NtService::ConsoleMode)
			{
				// Indique au serveur de relire le fichier de configuration:
				NtService::service().state( NtService::ContinuePending );
			//	std::cout << "break" << std::endl;
				break;
			}
		case NtService::Interrupt:
		case NtService::Stop:
		{
			// Indique au serveur de stopper:
			if (sDevIOServerSetup.closingFct != 0)
				sDevIOServerSetup.closingFct();
			else
				DevIoScreenMsg(DevIOTextLangage(ID_MSG_QUIT, 0));
			NtService::service().state( NtService::StopPending );
			sDevIOServerSetup.bQuit = TRUE;
			DevIOAbortStart();
			SetEvent(hEventClient);
			break;
		}
	}
}

BOOL DevioSearchInRegistryDevIOServer(PSZ pszServerName,PSZ pszCle,PSZ *ppszValue)
{
	HKEY	hKeyHandle;
	DWORD   dwTaille;
	BOOL	bParam=FALSE;	
	LONG    lRet;
	CHAR	szPath[MAX_PATH+1];

	// on recherche une clé derrière la clé DEVIO\"serveurX"
	sprintf(szPath,"SOFTWARE\\TECHNILOG\\DEVIOParameters\\%s",pszServerName);

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
					   szPath,
					   0,
					   KEY_QUERY_VALUE,
					   &hKeyHandle);

	if(lRet == ERROR_SUCCESS)
	{
		lRet = RegQueryValueEx(hKeyHandle,
							 pszCle,
							 NULL,
							 NULL,
							 NULL,
							 &dwTaille);

		// si succes de recup 	
		if (lRet == ERROR_SUCCESS)
		{
			*ppszValue = (char*)MemAlloc( dwTaille );
			lRet = RegQueryValueEx(hKeyHandle,
								 pszCle,
								 NULL,
								 NULL,
								 (PUCHAR)*ppszValue,
								 &dwTaille);

			bParam = TRUE;
		}
		else
		{
			bParam = FALSE;
		}
		// Fermer la clé.
		RegCloseKey(hKeyHandle);
	}
	else
	{
		bParam = FALSE;
	}
return bParam;
}

BOOL DevioSearchInRegistryDevIO(PSZ pszCle,PSZ *ppszValue)
{
BOOL bResult;
	
	// on recherche une clé derrière la clé DEVIO
	bResult = DevioSearchInRegistryDevIOServer("",pszCle,ppszValue);

return(bResult);
}


BOOL DevioSetInRegistryDevIOServer(PSZ pszServerName, PSZ pszCle,PSZ pszValue)
{
BOOL bResult = FALSE;
LONG     lRetour;
HKEY     hHandleCle,hHandleCleData;
ULONG    ulDisposition;
USHORT   usRet = SECURE_NOT_OK;
CHAR     acPath[MAX_PATH+1];

	// ouverture de la sous clé dans la registry
	lRetour = RegOpenKeyEx ( SECURE_REG_CLE,
							 "SOFTWARE\\TECHNILOG\\",
							 0,
							 KEY_CREATE_SUB_KEY,
							 &hHandleCle);

	if (lRetour == ERROR_SUCCESS)
	{
		// Création d'une autre sous clé correspondant au server et à la clé
		// (si la sous clé existe déjà, ça revient à une simple ouverture)
		sprintf(acPath,"DEVIOparameters\\%s",pszServerName);

		lRetour = RegCreateKeyEx ( hHandleCle,
								   acPath,
								   0,
								   NULL,
								   REG_OPTION_NON_VOLATILE,
								   KEY_SET_VALUE | KEY_QUERY_VALUE,
								   NULL,
								   &hHandleCleData,
								   &ulDisposition);

		if (lRetour == ERROR_SUCCESS)
		{
			// la sous clé correspondant au produit est ouverte

			// on y met la clé (logicielle)
			lRetour = RegSetValueEx ( hHandleCleData,
									  pszCle,
								      0,
									  REG_SZ,
									  (PUCHAR)pszValue,
									  (DWORD)(strlen(pszValue)+1));
			if (lRetour == ERROR_SUCCESS)
			{
				bResult = TRUE ;
			}
	
			RegCloseKey (hHandleCleData);
		}

		RegCloseKey (hHandleCle);
	}

return(bResult);
}

VOID DevioServerExtractArguments(PSZ pszArguments)
{
INT iLen = 0 ;
INT iLenTotale = 0 ;
PCHAR pcArg,pcGuillemet;
USHORT usCmp;
	iLenTotale = strlen(pszArguments);

	pcArg = pszArguments;

	if(!strchr(pszArguments,' '))
	{
		// un seul argument dans la chaîne car pas de séparateur espace..
		if(strlen(pcArg))
		{
			sDevIOServerSetup.pcArg[sDevIOServerSetup.iArgc++] =pcArg;
		}
	}
	else
	{
		for(usCmp = 0 ; usCmp < iLenTotale ; usCmp++)
		{
			if(pszArguments[usCmp]== '"')
			{
				pcArg = &pszArguments[usCmp+1];
				// début de chaîne entre guillemet
				pcGuillemet = strchr(&pszArguments[usCmp+1],'"');

				if(pcGuillemet)
				{
					// fin de chaîne
					*pcGuillemet= 0 ;

					if(strlen(pcArg))
					{
						sDevIOServerSetup.pcArg[sDevIOServerSetup.iArgc++] =pcArg;
						usCmp += (USHORT)(strlen(pcArg)+1);
					}
					
					// potentiellement un début d'argument suivant
					pcArg = pcGuillemet + 1;
				}

			}
			else if(pszArguments[usCmp]== ' ')
			{
				pszArguments[usCmp]= 0 ;
				// prendre l'argument suivant
				if(strlen(pcArg))
					sDevIOServerSetup.pcArg[sDevIOServerSetup.iArgc++] =pcArg;
				
				// potentiellement un début d'argument suivant
				pcArg = &pszArguments[usCmp+1];
			}
		}

		// ED le 20/11/2007 : le dernier argument n'est pas vu...
		// CT 05/02/2008: attention quand le dernier argument est compose d'1 seul caractere !!!
		//if(pcArg < &(pszArguments[iLenTotale-1]))
		if(pcArg <= &(pszArguments[iLenTotale-1]))
			sDevIOServerSetup.pcArg[sDevIOServerSetup.iArgc++] =pcArg;
	}
}

DWORD WINAPI DevIOThreadFctEventClient(LPVOID unused)
{

	while (!sDevIOServerSetup.bQuit)
	{
		USHORT usNbEventFamilly;
		PUSHORT ausFamilly;

		// Attendre de manière blocante les déclenchements de familles d'événements
		USHORT usErreur = DevIOWaitEvent(&usNbEventFamilly,&ausFamilly);

		if(!usErreur)
		{
			for(USHORT usCmpFamilly = 0 ; usCmpFamilly < usNbEventFamilly ; usCmpFamilly++)
			{
				_PDEVIO_EVENT *ppsEvent;
				PVOID   pIdEvent;
				USHORT  usNumberOfEvent;

				// des événements reçus les lire par familles
				usErreur = DevIOGetEvent(ausFamilly[usCmpFamilly], &usNumberOfEvent, &ppsEvent,
										 &pIdEvent);

				if(!usErreur)
				{
					for(USHORT usCmpEvent = 0 ; usCmpEvent < usNumberOfEvent ; usCmpEvent++)
					{
						_PDEVIO_EVENT psEvent = ppsEvent[usCmpEvent];
						if (psEvent)
						{
							if (sDevIOServerSetup.eventFct != 0)
							{
								sDevIOServerSetup.eventFct(psEvent, sDevIOServerSetup.bDetails);
								continue;
							}

							CHAR	pszDateTime[MAX_DATETIME+1];
							DevioTime2Text(psEvent->sTime.ulTimeT, pszDateTime);

							CHAR	pszNow[MAX_DATETIME+1] = {0};
							if (g_Timestamp)
							{
								struct timeb sFTime;
								ftime(&sFTime);
								DevioTime2Text(sFTime.time, pszNow);
								sprintf(pszNow+strlen(pszNow),".%03u ",sFTime.millitm);
							}

							if (( psEvent->sId.usObjectType & DEVIO_DATA_TYPE_2_DOUBLE ) != 0)
							{
								if(sDevIOServerSetup.bDetails || psEvent->usState)
								{
									DevIoScreenMsg("        %s%s.%03u %s %s %s",
										pszNow,
										pszDateTime,
										psEvent->sTime.usMs,
										psEvent->sId.aucName,
										DevIOState2Text((e_DEVIO_Status)psEvent->usState),
										DevIOValue2Text2((e_DEVIO_Objects)DEVIO_DATA_DOUBLE,
													psEvent->uValue.sData));
								}

								continue;
							}
							switch(psEvent->sId.usObjectType)
							{
								case DEVIO_SERVER:			// server it self
								case DEVIO_CHANNEL_INTERFACE:	// software who drive the channal
								case DEVIO_CHANNEL_PARAMETERS:	// communication parameters
								case DEVIO_BOARD:			// board for loading chanals and equipments interfaces 
								case DEVIO_EQUIPMENT_INTERFACE:	// sofware who drive echanges 
									
									DevIoScreenMsg("%s%s.%03u %s %s ",
										pszNow,
										pszDateTime,
										psEvent->sTime.usMs,
										psEvent->sId.aucName,
										DevIOState2Text((e_DEVIO_Status)psEvent->usState));
									break;
								case DEVIO_EQUIPMENT:		// hardware : PLC, I/O boad...
								case DEVIO_CHANNEL:			// hardware : canal (COMx...)
									DevIoScreenMsg("    %s%s.%03u %s %s %s",
										pszNow,
										pszDateTime,
										psEvent->sTime.usMs,
										psEvent->sId.aucName,
										DevIOState2Text((e_DEVIO_Status)psEvent->usState),
										DevIOValue2Text2((e_DEVIO_Objects)psEvent->sId.usObjectType,
													psEvent->uValue.sData));
									break;
								case DEVIO_BLOC:				// blocs of I/O 
								case DEVIO_DATA_BOOL:		
								case DEVIO_DATA_BYTE:
								case DEVIO_DATA_UCHAR:
								case DEVIO_DATA_CHAR:
								case DEVIO_DATA_USHORT:
								case DEVIO_DATA_SHORT:       
								case DEVIO_DATA_UINT:
								case DEVIO_DATA_INT:
								case DEVIO_DATA_ULONG:
								case DEVIO_DATA_LONG:
								case DEVIO_DATA_FLOAT:
								case DEVIO_DATA_DOUBLE:	
								case DEVIO_DATA_PHYSICAL:	// server internal Physicals datas = Function(I/O) 		
								case DEVIO_DATA_LOGICAL:		// server internal logicals datas = Function(I/O) 		
								case DEVIO_DATA_ALARM:
								case DEVIO_DATA_COUNTER:		// server internal counters datas = Function(I/O) 		
								case DEVIO_DATA_CHRONOMETER: // server internal chronometers datas = Function(I/O) 
								case DEVIO_DATA_ARRAY:		// array of I/O with same type
								case DEVIO_DATA_STRUCTURE:	// structures
								case DEVIO_DATA_STRING:	// structures
									if(sDevIOServerSetup.bDetails || psEvent->usState)
									{
										DevIoScreenMsg("        %s%s.%03u %s %s %s",
											pszNow,
											pszDateTime,
											psEvent->sTime.usMs,
											psEvent->sId.aucName,
											DevIOState2Text((e_DEVIO_Status)psEvent->usState),
											DevIOValue2Text2((e_DEVIO_Objects)psEvent->sId.usObjectType,
														psEvent->uValue.sData));
									}
									break;

								case DEVIO_DATA_DAY_TIME:	// equipment time and day
									if(sDevIOServerSetup.bDetails || psEvent->usState)
									{
										DevIoScreenMsg("        %s%s.%03u %s %s %lu %u %u %u %u %u %u %u %u",
											pszNow,
											pszDateTime,
											psEvent->sTime.usMs,
											psEvent->sId.aucName,
											DevIOState2Text((e_DEVIO_Status)psEvent->usState),
											psEvent->uValue.sDayTime.sTime.ulTimeT,	
											psEvent->uValue.sDayTime.usDay,
											psEvent->uValue.sDayTime.usMonth,
											psEvent->uValue.sDayTime.usYear,
											psEvent->uValue.sDayTime.usHour,
											psEvent->uValue.sDayTime.usMinute,
											psEvent->uValue.sDayTime.usSecond,
											psEvent->uValue.sDayTime.usNumDayInWeek,
											psEvent->uValue.sDayTime.usNumWeekInYear);
									}
									break;

								case DEVIO_DATA_HISTORICAL:	// equipments historicals datas
								case DEVIO_DATA_HISTORICALS_RECORDS:	
								case DEVIO_DATA_FILE:		// files echange with equipments
									if(sDevIOServerSetup.bDetails || psEvent->usState)
									{
										DevIoScreenMsg("        %s%s.%03u %s %s ",
											pszNow,
											pszDateTime,
											psEvent->sTime.usMs,
											psEvent->sId.aucName,
											DevIOState2Text((e_DEVIO_Status)psEvent->usState));
									}
									break;
							}
						}
					}

					// libérer les événements..
					DevIOFreeEvent(usNumberOfEvent, ppsEvent, pIdEvent);			
				}
			}
		}
	}
	return 0;
}

void mainServiceThread(int &argc, char **argv)
{
	PSZ		pszPath;
	CHAR    auchPathFileArg[MAX_PATH+1];
	FILE    *hFileArgv;
	PSZ		pszRegValue;
	CHAR    szStartResult[MAX_PATH+1];
	CHAR    szStartArgs[1024+1];
	INT		iStartArgsSize = 1024;
	bool	bMemory = false;
	bool	bDebug = false;
	bool	bFilter = false;
	std::string dllName;
	std::string name = DEVIO_NAME_SERVEUR;

	// mémoriser l'instance de l'exe pour les fenêtre
//	sDevIOServerSetup.hInstance = hInstance;

	ULONG ulStartTickCount = GetTickCount();

	memset(&sDevIOServerSetup, 0, sizeof sDevIOServerSetup);

	szStartArgs[0] = '\0';

	std::string pathBin;
	sDevIOServerSetup.bDetails = false;
	for (int i = 1; i < argc; ++i)
	{
		if (std::string("-d") == argv[i])
		{
			sDevIOServerSetup.bDetails = true;
			continue;
		}

		if (std::string("-q") == argv[i])
		{
			sDevIOServerSetup.bQuiet = true;
			continue;
		}

		if (std::string("-debug") == argv[i]){
			bDebug = true;
			continue;
		}

		if (std::string("-t") == argv[i]){
			g_Timestamp = true;
			continue;
		}

		if (std::string("-m") == argv[i])
		{
			bMemory = true;
			continue;
		}

		if (std::string("-n") == argv[i] && ++i < argc)
		{
			name = argv[i];
			continue;
		}

		if (std::string("-dll") == argv[i] && ++i < argc)
		{
			dllName = argv[i];
			continue;
		}

		if (std::string("-f") == argv[i] && ++i < argc)
		{
			bFilter = true;
			std::string familles = argv[i];
			while (familles.size() > 0)
			{
				std::string token;
				size_t p = familles.find(',');
				if (p == std::string::npos)
				{
					token = familles;
					familles = "";
				}
				else
				{
					token = familles.substr(0, p);
					familles.erase(0, p+1);
				}

				p = token.find('-');
				if (p == std::string::npos)
				{
					char* pt = 0;
					int f = strtol(token.c_str(), &pt, 10);
					if (pt != 0 && *pt == '\0' && f >= 1 && f <= 255)
						g_FamilyMask[f] = TRUE;
				}
				else
				{
					char* pt = 0;
					std::string s1 = token.substr(0, p), s2 = token.substr(p+1);
					int f1 = strtol(s1.c_str(), &pt, 10);
					if (pt != 0 && *pt == '\0' && f1 >= 1 && f1 <= 255)
					{
						int f2 = strtol(s2.c_str(), &pt, 10);
						if (pt != 0 && *pt == '\0' && f2 > f1 && f2 <= 255)
						{
							for (int f = f1; f <= f2; ++f)
								g_FamilyMask[f] = TRUE;
						}
					}
				}
			}
			continue;
		}

		if (std::string("-b") == argv[i] && i + 1 < argc)
		{
			pathBin = argv[i + 1];
			++i;
			continue;
		}

		if (std::string("-u") == argv[i] && NtService::service().mode() == NtService::ConsoleMode)
		{
			std::cout << "Usage :" << std::endl
				<< "deviosvc <options>" << std::endl
				<< " -d : add details to status messages" << std::endl
				<< " -q : quiet mode" << std::endl
				<< " -m : trace memory to C:\\DevIOMemTrace.txt" << std::endl
				<< " -b : specify alternate binary path (PATH_BIN)" << std::endl
				<< " -n : set instance name" << std::endl
				<< " -dll EventDLL : event dll" << std::endl
				<< " -f a-b,c : mask out event family a to b and c" << std::endl
				<< " -t : display timestamp of reception" << std::endl
				<< " -u : this message" << std::endl
				<< std::endl
				<< " -installService : Installs the service in the Windows registry" << std::endl
				<< " -uninstallService : Uninstalls the service in Windows registry" << std::endl
				<< " -startService : Give the order to start the Windows Service" << std::endl
				<< " -stopService : Give the order to stop Windows service" << std::endl
				<< " -serviceName <name> : Replaces the default service name by <name>" << std::endl
				<< " -serviceDisplayName <visible name> : Replaces the default visible name of the service by <visible name>" << std::endl;
			return;
		}

		INT isize = strlen(argv[i]);
		if (isize < iStartArgsSize)
		{
			if (szStartArgs[0] != '\0')
				strcat(szStartArgs, " ");

			if (strchr(argv[i], ' ') != 0)
			{
				strcat(szStartArgs, "\"");
				strcat(szStartArgs, argv[i]);
				strcat(szStartArgs, "\"");
				isize += 2;
			}
			else
				strcat(szStartArgs, argv[i]);

			iStartArgsSize -= (isize + 1);
		}
	}

	if (bDebug) DevIoScreenMsg("Debug mode. Please attach...");
	while (bDebug)
		Sleep(1000);

//	EnableMenuItem(GetSystemMenu(GetConsoleWindow(), FALSE), SC_CLOSE, MF_BYCOMMAND | MF_GRAYED);
	DeleteMenu(GetSystemMenu(GetConsoleWindow(), FALSE), SC_CLOSE, MF_BYCOMMAND);

	hEventClient = CreateEvent(0,0,0,0); 

	// nom du serveur par défaut.
	strcpy(sDevIOServerSetup.pszServerName, name.c_str());
	sDevIOServerSetup.pszLineArgv = (char*)MemAlloc( 1 );
	sDevIOServerSetup.pszLineArgv[0] = 0;

	if (bMemory)
		MemTrace("c:\\DevIOMemTrace.txt");

	// Modif CF 26/02/07
	// on recherche d'abord la base, utile pour construire le auchPathFileArg
	// trouver la base pour  ce serveur 
	if (!DevioSearchInRegistryDevIOServer(sDevIOServerSetup.pszServerName, "PATH_BASE", &pszRegValue))
	{
		return;
	}

	strncpy( sDevIOServerSetup.szRepBase, pszRegValue, sizeof sDevIOServerSetup.szRepBase - 1 );
	sDevIOServerSetup.szRepBase[sizeof sDevIOServerSetup.szRepBase - 1] = 0;
	MemFree( pszRegValue );

	if( DevioSearchInRegistryDevIOServer( sDevIOServerSetup.pszServerName, "ARGUMENTS", &sDevIOServerSetup.pszArguments ))
	{
		// mémoriser les arguments trouvés dans la registry..
		// sauvegarder pour ne pas casser avec les 0..
		pszArguments = (char*)MemAlloc( strlen( sDevIOServerSetup.pszArguments ) + 1 );
		strcpy(pszArguments,sDevIOServerSetup.pszArguments);
		DevioServerExtractArguments(pszArguments);
	}

	sprintf(auchPathFileArg,"%s\\%s",sDevIOServerSetup.szRepBase,"ServerStartArg.txt");

	hFileArgv = fopen(auchPathFileArg,"r+t" );

	if(hFileArgv)
	{
		PCHAR p;
		size_t n, nb;
		do {
			nb = strlen( sDevIOServerSetup.pszLineArgv );
			sDevIOServerSetup.pszLineArgv = (char*)MemRealloc( sDevIOServerSetup.pszLineArgv, nb + MAX_PATH + 1 );
			p = sDevIOServerSetup.pszLineArgv + nb;
			n = fread( p, 1, MAX_PATH, hFileArgv );
			p[ n ] = 0;
		} while ( n == MAX_PATH );

		// suppr du LF en fin de chaine
		if (sDevIOServerSetup.pszLineArgv[strlen (sDevIOServerSetup.pszLineArgv) - 1] == 0x0a)
		{
			sDevIOServerSetup.pszLineArgv[strlen (sDevIOServerSetup.pszLineArgv) - 1] = 0;
		}

		// Modif CF 26/02/07
		// sauvegarder pour ne pas casser avec les 0..
		pszArgumentsFile = (char*)MemAlloc( strlen( sDevIOServerSetup.pszLineArgv ) + 1 );
		strcpy(pszArgumentsFile,sDevIOServerSetup.pszLineArgv);
		DevioServerExtractArguments(pszArgumentsFile);

		fclose(hFileArgv);
	}

	if (NtService::service().mode() == NtService::ServiceMode)
	{
		pszArgumentsService = (char*)MemAlloc( NtService::service().serviceName().size() + 9 );
		strcpy(pszArgumentsService, "-OPCSVC ");
		strcat(pszArgumentsService, NtService::service().serviceName().c_str());
		DevioServerExtractArguments(pszArgumentsService);
	}

	if (szStartArgs[0] != '\0')
	{
		pszArguments = (char*)MemAlloc(strlen(szStartArgs) + 1);
		strcpy(pszArguments, szStartArgs);
		DevioServerExtractArguments(pszArguments);
	}

	// les binaires de devio sont communs à toutes les instances 
	//	de DevI/O sur une même machine
	// le chemin est enregistré au SETUP dans la registry
	// par défaut on utilise ce chemin qui peut être surpassé par les options de
	// lancement en argument -BIN "pathbin"
	pszRegValue = 0;
	if (pathBin.length() == 0 && DevioSearchInRegistryDevIO("PATH_BIN",&pszRegValue))
	{
		strncpy( sDevIOServerSetup.szRepBin, pszRegValue, sizeof sDevIOServerSetup.szRepBin - 1 );
		sDevIOServerSetup.szRepBin[ sizeof sDevIOServerSetup.szRepBin - 1 ] = 0;

		if(strlen(sDevIOServerSetup.szRepBin) )
			pszPath = DevIOSetGetBinPath(sDevIOServerSetup.szRepBin);
	}
	else
	{
		strncpy(sDevIOServerSetup.szRepBin, pathBin.c_str(), sizeof sDevIOServerSetup.szRepBin - 1);
		sDevIOServerSetup.szRepBin[sizeof sDevIOServerSetup.szRepBin - 1] = 0;

		if (strlen(sDevIOServerSetup.szRepBin))
			pszPath = DevIOSetGetBinPath(sDevIOServerSetup.szRepBin);
	}
	if ( pszRegValue != 0 )
		MemFree( pszRegValue );
	
	
	USHORT usInitialisationType = DEVIO_START_HOT;

	// tenir compte des arguments de lancements
	DevIOArgument(sDevIOServerSetup.iArgc, sDevIOServerSetup.pcArg);


	_DEVIO_VERSION DevIOVersion;
	DevIOGetVersion(&DevIOVersion);

	DevIOLogMsg("DevIOStartServer", "Starting DevIO version %d.%d-%s", DevIOVersion.usVersion, DevIOVersion.usRevision, DevIOVersion.achPackNumber);
	DevIOLogMsg("DevIOStartServer", (PSZ)DevIOVersion.achId);

	DevIOLogMsg( "DevIOStartServer", "Registry arguments: %s", sDevIOServerSetup.pszArguments );

	for(int ii = 0; ii < sDevIOServerSetup.iArgc; ++ii)
	{
		if(strstr(sDevIOServerSetup.pcArg[ii],"START_HOT") )
		{
			usInitialisationType = DEVIO_START_HOT ;
			break;
		}
		else if(strstr(sDevIOServerSetup.pcArg[ii],"START_COLD") )
		{
			usInitialisationType = DEVIO_START_COLD ;
			break;
		}
		else if(strstr(sDevIOServerSetup.pcArg[ii],"START_DEFAULT") )
		{
			usInitialisationType = DEVIO_START_DEFAULT ;
			break;
		}
		else if(strstr(sDevIOServerSetup.pcArg[ii],"START_CONFIGURATION") )
		{
			usInitialisationType = DEVIO_START_CONFIGURATION ;
			break;
		}
	}

	DevIOLogMsg( "DevIOStartServer", "DB arguments (priority): %s", sDevIOServerSetup.pszLineArgv );

	//bool first = true;
	for(USHORT usFamilyNumber = DEVIO_NO_EVENT ; usFamilyNumber <= DEVIO_ALWAY_EVENT ; usFamilyNumber++)
	{
		if (bFilter && g_FamilyMask[usFamilyNumber] == FALSE)
			continue;
		DevIOStartEvent(usFamilyNumber);
		//if (bFilter)
		//{
		//	if (!first)
		//		DevIoScreenMsgNoNL(", ");
		//	DevIoScreenMsgNoNL("%d", usFamilyNumber);
		//	first = false;
		//}
	}
	//if (bFilter)
	//	DevIoScreenMsg("");
	DWORD dwDevIOThreadEvenementID;

	if (!dllName.empty())
	{
		std::ostringstream oss;
		oss << sDevIOServerSetup.szRepBin << "\\" << dllName;
		if (DevIOCheckFileSecurity(oss.str().c_str()))
		{
			sDevIOServerSetup.hEventDll = LoadLibrary(oss.str().c_str());
			if (sDevIOServerSetup.hEventDll != 0)
			{
				sDevIOServerSetup.startingFct = (StartingFct)GetProcAddress(sDevIOServerSetup.hEventDll, "StartingFct");
				sDevIOServerSetup.startedFct = (StartedFct)GetProcAddress(sDevIOServerSetup.hEventDll, "StartedFct");
				sDevIOServerSetup.closingFct = (ClosingFct)GetProcAddress(sDevIOServerSetup.hEventDll, "ClosingFct");
				sDevIOServerSetup.closedFct = (ClosedFct)GetProcAddress(sDevIOServerSetup.hEventDll, "ClosedFct");
				sDevIOServerSetup.eventFct = (EventFct)GetProcAddress(sDevIOServerSetup.hEventDll, "EventFct");
			}
		}
		else
		{
			DevIoScreenMsg("WARNING: DLL <%s> NOT SIGNED OR INVALID SIGNATURE", dllName.c_str() );
		}
	}

	if (sDevIOServerSetup.startingFct != 0)
	{
		sDevIOServerSetup.startingFct(DevIOVersion.usVersion, DevIOVersion.usRevision, (PCHAR)DevIOVersion.achPackNumber,
					sDevIOServerSetup.szRepBin, sDevIOServerSetup.pszLineArgv, sDevIOServerSetup.pszArguments, sDevIOServerSetup.szRepBase, usInitialisationType);
	}
	else
	{
		DevIoScreenMsg("Starting DevIO version %d.%d-%s", DevIOVersion.usVersion, DevIOVersion.usRevision, DevIOVersion.achPackNumber );
		DevIoScreenMsg((PSZ)DevIOVersion.achId);
		DevIoScreenMsg("PATH_BIN=<%s>",sDevIOServerSetup.szRepBin);
		DevIoScreenMsg("ARGUMENTS=<%s>",sDevIOServerSetup.pszLineArgv);
		if (sDevIOServerSetup.pszArguments != 0 && sDevIOServerSetup.pszArguments[0] != 0)
			DevIoScreenMsg("ARGUMENTS=<%s>",sDevIOServerSetup.pszArguments);
		if (szStartArgs[0] != '\0')
			DevIoScreenMsg("ARGUMENTS=<%s>", szStartArgs);
		DevIoScreenMsg("PATH_BASE=<%s>",sDevIOServerSetup.szRepBase);

		DevIoScreenMsg(DevIOTextLangage(ID_MSG_START_THREAD_EVENT, 0));
	}

	// Ecoute des événements protocoles et liaisons
	sDevIOServerSetup.hDevIOThreadEvenements = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
						0, 
						DevIOThreadFctEventClient,
						NULL,		// paramètres du thread
						0,	
						&dwDevIOThreadEvenementID);

	if (sDevIOServerSetup.startingFct == 0)
	{
		switch(usInitialisationType)
		{
		case DEVIO_START_HOT  :
			DevIoScreenMsg(DevIOTextLangage(ID_MSG_START_HOT, 0));
			break;
		case  DEVIO_START_COLD:
			DevIoScreenMsg(DevIOTextLangage(ID_MSG_START_COLD, 0));
			break;
		case DEVIO_START_DEFAULT :
			DevIoScreenMsg(DevIOTextLangage(ID_MSG_START_DEFAULT, 0));
			break;
		case DEVIO_START_CONFIGURATION :
			DevIoScreenMsg(DevIOTextLangage(ID_MSG_START_CONFIGURATION, 0));
			break;
		}
	}

	DevIoScreenMsg("\nCtrl-Pause to stop...\n");

	NtService::service().state( NtService::Running );


	DevIOSetIdentityLongName( TRUE );
	USHORT usErreur = DevIOStart(sDevIOServerSetup.szRepBase, usInitialisationType, &sDevIOServerSetup.hDevIOClient);
	ULONG ulStopTickCount = GetTickCount();

	if (sDevIOServerSetup.startedFct != 0)
	{
		sDevIOServerSetup.startedFct(usErreur, ulStopTickCount-ulStartTickCount);
	}
	else
	{
		sprintf(szStartResult,
				"%s = %s en %lu ms\n%s",DevIOTextLangage(ID_MSG_START_SERVER, 0),
									DevIOStatus2Text((e_DEVIO_Status)usErreur),
									ulStopTickCount-ulStartTickCount,
									usErreur == DEVIO_ALREADY ? DevIOTextLangage(ID_MSG_ALREADY, 0) : "");

		DevIoScreenMsg(szStartResult);
	}

	if (usErreur == DEVIO_OK)
	{

		WaitForSingleObject(hEventClient, INFINITE);
		CloseHandle(hEventClient);
		
		DevIOStop(sDevIOServerSetup.hDevIOClient);
		WaitForSingleObject(sDevIOServerSetup.hDevIOThreadEvenements, INFINITE);

		MemFree(sDevIOServerSetup.pszLineArgv);

		if (bMemory)
			MemTrace("c:\\DevIOMemTraceEnd.txt");
		if (sDevIOServerSetup.closedFct != 0)
			sDevIOServerSetup.closedFct();
		else
			DevIoScreenMsg(DevIOTextLangage(ID_MSG_QUIT_2, 0));
	}

//	EnableMenuItem(GetSystemMenu(GetConsoleWindow(), FALSE), SC_CLOSE, MF_BYCOMMAND | MF_ENABLED);
	GetSystemMenu(GetConsoleWindow(), TRUE);
}

int
main(int argc, char *argv[])
{
	try
	{
		NtServiceRef ntService = makeNtService(
						argc,
						argv,
						NtService::AcceptPause,        // ou NtService::NoPause
						mainServiceThread,             // functor qui accepte argc, argv en arguments
						signalMainServiceThread,       // functor qui accepte NtService::SignalReason en argument
						"DevIOSvc" );

		ntService->start();
	}
	catch (ServNT::Error &)
	{
		// e peut être insérée dans un flux, par example:
		//std::cout << e;
	}
	return 0;
}
