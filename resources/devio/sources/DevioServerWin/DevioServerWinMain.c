/****************************************************************************
 *                    Liste des Declarations globales                       *
 ****************************************************************************/

#include <windows.h>
#include "resource.h"


#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "nsecure.h"

#include "DevIOCreateThread.h"
#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIOKit.h"

// Arguments de lancement du serveur
#define MAX_ARGUMENTS	50		// 50 arguments max
#define MAX_MSG			1024	// loongeur maxi d'un message dans les journaux
#define MAX_DATETIME	50		// lo,heur maxi d'une date time en ASCII "JJ/MM/AAAA HH:MN:SS"
#define	TAILLE_MAX_LISTE 100		// nombre de lignes de chaque fenêtre

#define DEVIO_SERVER_VERSION	"1.2"

HWND    g_hwndDlg ;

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
	BOOL	bQuit;
	BOOL	bNoRegistryRecord;
}sDevIOServerSetup;

PCHAR	pszArguments = 0;
PCHAR	pszArgumentsFile = 0;

USHORT      usNbreLigneJ1 =0;// Nombre de ligne affichées

enum _DevIOText{
	ID_MSG_START_THREAD_EVENT,
	ID_MSG_START_HOT,
	ID_MSG_START_COLD,
	ID_MSG_START_DEFAULT,
	ID_MSG_START_CONFIGURATION,
	ID_MSG_ERROR_THREAD_EVENT,
	ID_MSG_START_SERVER,
	ID_MSG_QUIT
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

					// encore de la place...creer l'affichage de l avaleur de cet octet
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
		pszMsg = "Start server OPC DA / DDE / SNMP ...";
		break;
	case ID_MSG_QUIT :
		pszMsg = "Do you really want to stop the server ?";
		break;
	default:
		pszMsg = "unknowed text";
		break;
	}
	if(pusLenMsg)
		*pusLenMsg = (USHORT)strlen(pszMsg) ;

return(pszMsg);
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
	}

	// ED le 20/11/2007 : le dernier argument n'est pas vu...
	// CT 05/02/2008: attention quand le dernier argument est compose d'1 seul caractere !!!
	//if(pcArg < &(pszArguments[iLenTotale-1]))
	if(pcArg <= &(pszArguments[iLenTotale-1]))
		sDevIOServerSetup.pcArg[sDevIOServerSetup.iArgc++] =pcArg;
}

VOID DevIoSendMsg(HANDLE      hLB, PSZ pszFormat,...)
{
va_list argp;
CHAR aucDevIOMsg[MAX_MSG+1];
USHORT		usIdx;
ULONG		ulNbreLigne	=0;
int r;
	

// Modif CF 09/09/05 Purge des traces

// Extraction du nombre d'éléments de la liste:
	ulNbreLigne = SendMessage(hLB,LB_GETCOUNT,0,0);
    
	// Purge des 100 derniers
	if(ulNbreLigne >= (TAILLE_MAX_LISTE+100)) 
    {
		for(usIdx=0;usIdx < 100;usIdx++)
		{
			// Suppression du premier élément de la liste:
			SendMessage(hLB,LB_DELETESTRING,0,0);
			ulNbreLigne--;
		}
     }
	   
	va_start(argp,pszFormat);
	r = _vsnprintf(aucDevIOMsg,MAX_MSG - 4,pszFormat,argp);
	if (r == -1)
		strcpy(&aucDevIOMsg[MAX_MSG - 4], " ...");
	SendMessage(hLB,LB_ADDSTRING,0,(LPARAM)aucDevIOMsg);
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


DWORD WINAPI DevIOThreadFctEventClient(LPVOID unused)
{
USHORT usErreur;
USHORT usNbEventFamilly;
PUSHORT ausFamilly;
USHORT  usCmpFamilly,usCmpEvent,usNumberOfEvent;
_PDEVIO_EVENT *ppsEvent;
PVOID   pIdEvent;
ULONG	ulStartTickCount;
static  HANDLE      hLB1;	// Handle de la liste box pour les exe..
static  HANDLE      hLB2;	// Handle de la liste box de suivi des equipements et canaux
static  HANDLE      hLB3;	// Handle de la liste box de suivi des datas
CHAR	pszDateTime[MAX_DATETIME+1];

    // Handle de la liste:

    hLB1 = GetDlgItem(g_hwndDlg,IDL_JOURNAL1);
	hLB2 = GetDlgItem(g_hwndDlg,IDL_JOURNAL2);
	hLB3 = GetDlgItem(g_hwndDlg,IDL_JOURNAL3);

	ulStartTickCount = GetTickCount();

	while(!sDevIOServerSetup.bQuit)
	{
		// Attendre de manière blocante les déclenchements de familles d'événements
		usErreur = DevIOWaitEvent(&usNbEventFamilly,&ausFamilly);

		if(!usErreur)
		{
			for(usCmpFamilly = 0 ; usCmpFamilly < usNbEventFamilly ; usCmpFamilly++)
			{
				// des événements reçus les lire par familles
				usErreur = DevIOGetEvent(ausFamilly[usCmpFamilly],&usNumberOfEvent,&ppsEvent,
										 &pIdEvent);
				if(!usErreur)
				{
					for(usCmpEvent = 0 ; usCmpEvent < usNumberOfEvent ; usCmpEvent++)
					{
						if(ppsEvent[usCmpEvent])
						{
							DevioTime2Text(ppsEvent[usCmpEvent]->sTime.ulTimeT,pszDateTime);

							switch(ppsEvent[usCmpEvent]->sId.usObjectType)
							{
								case DEVIO_SERVER:			// server it self
								case DEVIO_CHANNEL_INTERFACE:	// software who drive the channal
								case DEVIO_CHANNEL_PARAMETERS:	// communication parameters
								case DEVIO_BOARD:			// board for loading chanals and equipments interfaces 
								case DEVIO_EQUIPMENT_INTERFACE:	// sofware who drive echanges 
									
									DevIoSendMsg(hLB1,"%s:%u %s %s ",
										pszDateTime,
										ppsEvent[usCmpEvent]->sTime.usMs,
										ppsEvent[usCmpEvent]->sId.aucName,
										DevIOState2Text(ppsEvent[usCmpEvent]->usState));
									break;
								case DEVIO_EQUIPMENT:		// hardware : PLC, I/O boad...
								case DEVIO_CHANNEL:			// hardware : canal (COMx...)
									DevIoSendMsg(hLB2,"%s:%u %s %s %s",
										pszDateTime,
										ppsEvent[usCmpEvent]->sTime.usMs,
										ppsEvent[usCmpEvent]->sId.aucName,
										DevIOState2Text(ppsEvent[usCmpEvent]->usState),
										DevIOValue2Text2(ppsEvent[usCmpEvent]->sId.usObjectType,
													ppsEvent[usCmpEvent]->uValue.sData));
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
									if(sDevIOServerSetup.bDetails || ppsEvent[usCmpEvent]->usState)
									{
										DevIoSendMsg(hLB3,"%s:%u %s %s %s",
											pszDateTime,
											ppsEvent[usCmpEvent]->sTime.usMs,
											ppsEvent[usCmpEvent]->sId.aucName,
											DevIOState2Text(ppsEvent[usCmpEvent]->usState),
											DevIOValue2Text2(ppsEvent[usCmpEvent]->sId.usObjectType,
														ppsEvent[usCmpEvent]->uValue.sData));
									}
									break;

								case DEVIO_DATA_DAY_TIME:	// equipment time and day
									if(sDevIOServerSetup.bDetails || ppsEvent[usCmpEvent]->usState)
									{
										DevIoSendMsg(hLB3,"%s:%u %s %s %s %lu %u %u %u %u %u %u %u %u",
											pszDateTime,
											ppsEvent[usCmpEvent]->sTime.usMs,
											ppsEvent[usCmpEvent]->sId.aucName,
											DevIOState2Text(ppsEvent[usCmpEvent]->usState),
											ppsEvent[usCmpEvent]->uValue.sDayTime.sTime.ulTimeT,	
											ppsEvent[usCmpEvent]->uValue.sDayTime.usDay,
											ppsEvent[usCmpEvent]->uValue.sDayTime.usMonth,
											ppsEvent[usCmpEvent]->uValue.sDayTime.usYear,
											ppsEvent[usCmpEvent]->uValue.sDayTime.usHour,
											ppsEvent[usCmpEvent]->uValue.sDayTime.usMinute,
											ppsEvent[usCmpEvent]->uValue.sDayTime.usSecond,
											ppsEvent[usCmpEvent]->uValue.sDayTime.usNumDayInWeek,
											ppsEvent[usCmpEvent]->uValue.sDayTime.usNumWeekInYear);
									}
									break;

								case DEVIO_DATA_HISTORICAL:	// equipments historicals datas
								case DEVIO_DATA_HISTORICALS_RECORDS:	
								case DEVIO_DATA_FILE:		// files echange with equipments
									if(sDevIOServerSetup.bDetails || ppsEvent[usCmpEvent]->usState)
									{
										DevIoSendMsg(hLB3,"%s:%u %s %s ",
											pszDateTime,
											ppsEvent[usCmpEvent]->sTime.usMs,
											ppsEvent[usCmpEvent]->sId.aucName,
											DevIOState2Text(ppsEvent[usCmpEvent]->usState));
									}
									break;
							}
						}
					}
					// libérer les événements..
					usErreur = DevIOFreeEvent(usNumberOfEvent,ppsEvent,pIdEvent);			
				}
			}
		}	
	}

	return 0;
}

BOOL WINAPI InitHandlerRoutine(DWORD dwCtrl)
{
   BOOL  bRc = FALSE;

   switch(dwCtrl)
   {
      case CTRL_C_EVENT:
         bRc = TRUE;
      break;

      case CTRL_BREAK_EVENT:
         bRc = TRUE;
      break;

      case CTRL_CLOSE_EVENT:
         bRc = TRUE;
      break;

      case CTRL_LOGOFF_EVENT:
         bRc = TRUE;
      break;

      case CTRL_SHUTDOWN_EVENT:
         bRc = TRUE;
      break;
   }

   return(bRc);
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
			*ppszValue = DevIOMemAlloc( dwTaille );
			lRet = RegQueryValueEx(hKeyHandle,
								 pszCle,
								 NULL,
								 NULL,
								 *ppszValue,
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
									  pszValue,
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

/****************************************************************************
 *                    Code des fonctions                                    *
 ****************************************************************************/
VOID DevIOStartServer(HWND    hwndDlg)
{
USHORT usErreur ;
DWORD	dwDevIOThreadEvenementID;	// ID du thread d'événements.
USHORT usInitialisationType;
_DEVIO_VERSION sDevIOVersion;
USHORT usFamillyNumber;
ULONG	ulStartTickCount;
ULONG	ulStopTickCount;
BOOL    bStop = FALSE;
USHORT  usCmp=0;
CHAR	szTitre[MAX_PATH+1];
static  HANDLE      hLB;	// Handle de la liste box
CHAR    szStartResult[MAX_PATH+1];

    // Handle de la liste:
    hLB = GetDlgItem(hwndDlg,IDL_JOURNAL1);

	// par défaut pour ne pas saisir.
	//ED CF le 17/05 usInitialisationType = DEVIO_START_HOT ;
	usInitialisationType = DEVIO_START_HOT ;	// par défaut on démarre en fonction de la configuration

	// tenir compte des arguments de lancements
	DevIOArgument(sDevIOServerSetup.iArgc,sDevIOServerSetup.pcArg);

	DevIOLogMsg( "DevIOStartServer", "Registry arguments: %s", sDevIOServerSetup.pszArguments );
	
	if( sDevIOServerSetup.pszArguments )
	{
		if(strstr(sDevIOServerSetup.pszArguments,"START_HOT") )
		{
			usInitialisationType = DEVIO_START_HOT ;
		}
		else if(strstr(sDevIOServerSetup.pszArguments,"START_COLD") )
		{
			usInitialisationType = DEVIO_START_COLD ;
		}
		else if(strstr(sDevIOServerSetup.pszArguments,"START_DEFAULT") )
		{
			usInitialisationType = DEVIO_START_DEFAULT ;
		}
		else if(strstr(sDevIOServerSetup.pszArguments,"START_CONFIGURATION") )
		{
			usInitialisationType = DEVIO_START_CONFIGURATION ;
		}
	}

	DevIOLogMsg( "DevIOStartServer", "DB arguments (priority): %s", sDevIOServerSetup.pszLineArgv );

	// Ajout CF 02/03/07 pour prendre en compte si l'argument est présent dans le fichier
	if( sDevIOServerSetup.pszLineArgv )
	{

		if(strstr(sDevIOServerSetup.pszLineArgv,"START_HOT") )
		{
			usInitialisationType = DEVIO_START_HOT ;
		}
		else if(strstr(sDevIOServerSetup.pszLineArgv,"START_COLD") )
		{
			usInitialisationType = DEVIO_START_COLD ;
		}
		else if(strstr(sDevIOServerSetup.pszLineArgv,"START_DEFAULT") )
		{
			usInitialisationType = DEVIO_START_DEFAULT ;
		}
		else if(strstr(sDevIOServerSetup.pszLineArgv,"START_CONFIGURATION") )
		{
			usInitialisationType = DEVIO_START_CONFIGURATION ;
		}
	}

	usErreur = DevIOGetVersion(&sDevIOVersion);

	sprintf(szTitre,"%s [%s]",
				sDevIOVersion.achId,sDevIOVersion.achPackNumber);

   	//Modif CF 09/09/05 Affichage du Copyright TECHNILOG uniquement pour DEVIOSRV
	if (strcmp(DevIOSetGetServerName(NULL), DEVIO_NAME_SERVEUR)==0 )
		DevIoSendMsg(hLB,szTitre);

	// Init du nom du serveur DevI/O
	sprintf(szTitre,
			"%s V%u.0%u-%s ",DevIOSetGetServerName(NULL),
			sDevIOVersion.usVersion,sDevIOVersion.usRevision,DEVIO_SERVER_VERSION);

	SetWindowText(hwndDlg,szTitre);

	for(usFamillyNumber = DEVIO_NO_EVENT ; usFamillyNumber <= DEVIO_ALWAY_EVENT ; usFamillyNumber++)
	{
		DevIOStartEvent(usFamillyNumber);
	}

	DevIoSendMsg(hLB,"PATH_BIN  =<%s>",sDevIOServerSetup.szRepBin);
	DevIoSendMsg(hLB,"ARGUMENTS=<%s>",sDevIOServerSetup.pszArguments);
	DevIoSendMsg(hLB,"DEVIOSTUDIO_ARGUMENTS=<%s>",sDevIOServerSetup.pszLineArgv);
	DevIoSendMsg(hLB,"PATH_BASE =<%s>",sDevIOServerSetup.szRepBase);

	DevIoSendMsg(hLB,DevIOTextLangage(ID_MSG_START_THREAD_EVENT,NULL));

	// démarrer le thread d'écoute événements pour le client.
	g_hwndDlg = hwndDlg ;	

	// Ecoute des événements protocoles et liaisons
	sDevIOServerSetup.hDevIOThreadEvenements = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
						0, 
						DevIOThreadFctEventClient,
						NULL,		// paramètres du thread
						0,	
						&dwDevIOThreadEvenementID);

	if(sDevIOServerSetup.hDevIOThreadEvenements)
	{
		switch(usInitialisationType)
		{
		case DEVIO_START_HOT  :
			DevIoSendMsg(hLB,DevIOTextLangage(ID_MSG_START_HOT,NULL));
			break;
		case  DEVIO_START_COLD:
			DevIoSendMsg(hLB,DevIOTextLangage(ID_MSG_START_COLD,NULL));
			break;
		case DEVIO_START_DEFAULT :
			DevIoSendMsg(hLB,DevIOTextLangage(ID_MSG_START_DEFAULT,NULL));
			break;
		case DEVIO_START_CONFIGURATION :
			DevIoSendMsg(hLB,DevIOTextLangage(ID_MSG_START_CONFIGURATION,NULL));
			break;
		}

		DevIOSetIdentityLongName( TRUE );

		// lancement de DevIO ou connexion à Devio si un client est déja présent.
		ulStartTickCount = GetTickCount();
		usErreur = DevIOStart(sDevIOServerSetup.szRepBase,usInitialisationType,
								&sDevIOServerSetup.hDevIOClient);				
		ulStopTickCount = GetTickCount();

		sprintf(szStartResult,
				"%s = %s en %lu ms",DevIOTextLangage(ID_MSG_START_SERVER,NULL),
									DevIOStatus2Text(usErreur),
									ulStopTickCount-ulStartTickCount);
		
		DevIoSendMsg(hLB,szStartResult);
	}
	else
	{
		// 
		DevIoSendMsg(hLB,DevIOTextLangage(ID_MSG_ERROR_THREAD_EVENT,NULL));
	}
}

BOOL CALLBACK DialogueStop (HWND    hwndDlg,
                         UINT    uiMsg,
                         WPARAM  Param1,
                         LPARAM  Param2)
{
BOOL		bRc = FALSE;
HWND		hwndBtInstall ;

	switch(uiMsg)
	{
		// Init de la fenêtre
		case WM_INITDIALOG:
			// afficher le message d'invitation à quitter
			SetDlgItemText(hwndDlg,IDC_TEXT_QUIT,DevIOTextLangage(ID_MSG_QUIT,NULL) );
			break;
		case WM_SYSCOMMAND:
			switch(Param1)
			{
				case SC_CLOSE:
					hwndBtInstall = GetDlgItem(hwndDlg,ID_BOUTON_YES);
					EnableWindow(hwndBtInstall , TRUE);
					EndDialog(hwndDlg,1);
					bRc = TRUE;
					break;

				default:
					break;
			}
			break;

		// Commande d'un contrôle...
		case WM_COMMAND:
			switch(LOWORD(Param1))
			{
				// Click sur le bouton pour  quitter
				case ID_BOUTON_YES:
					if(HIWORD(Param1) == BN_CLICKED)
					{
						sDevIOServerSetup.bQuit = TRUE ;
						EndDialog(hwndDlg,1);
						bRc = TRUE;
					}
					break;
				case ID_BOUTON_NO :
					if(HIWORD(Param1) == BN_CLICKED)
					{
						EndDialog(hwndDlg,1);
						bRc = TRUE;
					}
					break;
				default :
					break;
			}
			break;
		
		default:
			break;
	}


return(bRc);
}

BOOL ServiceMode(VOID)
{
   DWORD dwLevel;
   DWORD dwFlags;
   BOOL  bRc;

   // Installation du "Control Handler".
   bRc = SetConsoleCtrlHandler(InitHandlerRoutine,TRUE);

   if(bRc)
   {
      // Récupération des paramètres de shutdown.
      bRc = GetProcessShutdownParameters(&dwLevel,&dwFlags);

      if(bRc)
      {
         // Mise à jour des paramètres de shutdown.
         bRc = SetProcessShutdownParameters(dwLevel,dwFlags | SHUTDOWN_NORETRY);
      }
   }

   return(bRc);
}


BOOL CALLBACK IhmDialog (HWND    hwndDlg,
                         UINT    uiMsg,
                         WPARAM  Param1,
                         LPARAM  Param2)
{
BOOL		bRc = FALSE;
HICON		hIcon;
HMENU       hMenu             ;// handle du menu WINDOWS
//HWND		hwndBtInstall ;
static		USHORT usNbreLigne=0;// Nombre de ligne affichées
static		HANDLE  hLB          ;// Handle de la liste box
BOOL		bSuccess;
DWORD		dwExitCode;
// CHAR		szTitre[MAX_PATH+1];

	// Suivant la commande windows...
	switch(uiMsg)
	{
		// Init de la fenêtre
		case WM_INITDIALOG:

			// Chargement de l'icone et affichage dans le haut de la fenêtre
			hIcon = LoadIcon((HINSTANCE)GetWindowLong(hwndDlg,GWL_HINSTANCE),
							  MAKEINTRESOURCE(IDI_ICON_DEVIO));
			SetClassLong(hwndDlg,GCL_HICON,(LONG)hIcon);
			
			//sprintf(szTitre,"%s V%u.%u Pack %s",pszServerName, sDevIOVersion.
			//SetWindowText(hwndDlg,szTitre);

			// On interdit la fermeture de la boite de dialogue par le menu
			hMenu =GetSystemMenu(hwndDlg,FALSE);
			if(hMenu != NULL)
				{
				EnableMenuItem(hMenu,SC_CLOSE,MF_BYCOMMAND|MF_ENABLED);
				}

			// Affichage de la scroll bar horizontale.
			SendDlgItemMessage(hwndDlg,IDL_JOURNAL1,LB_SETHORIZONTALEXTENT,1000,0);

			// Affichage de la scroll bar horizontale.
			SendDlgItemMessage(hwndDlg,IDL_JOURNAL2,LB_SETHORIZONTALEXTENT,1000,0);

		    // Handle de la liste du journal 1:
			hLB = GetDlgItem(hwndDlg,IDL_JOURNAL1);
			
			// démarrage des ressources et du serveur DEVIO
			DevIOStartServer(hwndDlg);

			// inibition des LOGOFF..
			ServiceMode();

			break;

		// Commande syst
		case WM_SYSCOMMAND:
			switch(Param1)
			{
				case SC_CLOSE:
					if (Param2 == 42) // Magic code from ntservboot
						sDevIOServerSetup.bQuit = TRUE;
					else
						DialogBoxParam(sDevIOServerSetup.hInstance,
										   MAKEINTRESOURCE(IDD_DIALOG_STOP),
	              						   hwndDlg, 
										   (DLGPROC)DialogueStop, 
										   (LPARAM)NULL); 

					if(sDevIOServerSetup.bQuit)
					{
						DevIOStop(sDevIOServerSetup.hDevIOClient);

						// tuer le thread d'événements
						TerminateThread(sDevIOServerSetup.hDevIOThreadEvenements,0);
					
						do{
							bSuccess = GetExitCodeThread(
											sDevIOServerSetup.hDevIOThreadEvenements,// handle to the thread
											&dwExitCode)	;				 // termination status

							Sleep(100); // pour le pauvre CPU

						}while((dwExitCode == STILL_ACTIVE) && bSuccess );
					
						// le thread est arrété
						// on libère le handle
						CloseHandle(sDevIOServerSetup.hDevIOThreadEvenements);
						
						Sleep(2000); // le temps de lire

						EndDialog(hwndDlg,1);
					}

					bRc = TRUE;
					break;

				default:
					break;
			}
			break;

		// Commande d'un contrôle...
		case WM_COMMAND:
			switch(LOWORD(Param1))
			{
				// Click sur le bouton pour  quitter
				case ID_BOUTON_QUITTER:
					if(HIWORD(Param1) == BN_CLICKED)
					{
						DialogBoxParam(sDevIOServerSetup.hInstance,
									   MAKEINTRESOURCE(IDD_DIALOG_STOP),
	              					   hwndDlg, 
									   (DLGPROC)DialogueStop, 
									   (LPARAM)NULL); 

						if(sDevIOServerSetup.bQuit)
						{
							DevIOStop(sDevIOServerSetup.hDevIOClient);

							// tuer le thread d'événements
							TerminateThread(sDevIOServerSetup.hDevIOThreadEvenements,0);
						
							do{
								bSuccess = GetExitCodeThread(
												sDevIOServerSetup.hDevIOThreadEvenements,// handle to the thread
												&dwExitCode)	;				 // termination status

								Sleep(100); // pour le pauvre CPU

							}while((dwExitCode == STILL_ACTIVE) && bSuccess );
						
							// le thread est arrété
							// on libère le handle
							CloseHandle(sDevIOServerSetup.hDevIOThreadEvenements);
							
							Sleep(2000); // le temps de lire

							MemTrace("c:\\DevIOMemTraceEnd.txt");

							EndDialog(hwndDlg,1);
						}

						bRc = TRUE;
					}
					break;

				case IDC_DETAILS:
					sDevIOServerSetup.bDetails =  (BOOL)IsDlgButtonChecked(hwndDlg ,IDC_DETAILS);
					break;

				default :
					break;
			}
			break;

		default:
			break;

  
	}

return(bRc);
}

BOOL DevIoServerAtArguments(PSZ szArgument)
{
BOOL bReturn = FALSE ; 
//PCHAR  pcCarMoins,pcServerName,pcArgument;
USHORT usCmpCarMoins = 0 ;


	if(strstr(szArgument,"-s"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-S"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-BIN"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-BASE"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-SERVER"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-NO_SNMP"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-NO_OPC"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-NO_DDE"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-NO_ARCHIVE"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-NO_INTERPRETER"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-NO_PERIODIC"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-ALL_PERIODIC"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-CHRONO_RESOLUTION"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-DB_SAVE"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-ARCHIVE_XML"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-WD"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-NO_TOTMIN"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-NO_ITPALLMIN"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-PORTCMD"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-CNXALL"))
		bReturn = TRUE;
	// Ajout CF 26/02/07
	else if(strstr(szArgument,"-NO_GROUP_OPC"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-LONGNAME"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-SINGLEWRITE"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-LOG"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-IEFLUX"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-OPCSH"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-OPCWH"))
		bReturn = TRUE;
	else if(strstr(szArgument,"-1970"))
		bReturn = TRUE;
	else
		bReturn = FALSE;

return(bReturn);
}

BOOL DevIOGetArgument(PSZ pszArguments,PSZ pszPrefixe, PSZ pszValue)
{
BOOL bFind = FALSE;
PCHAR pcString,pcSpace;
CHAR achFin;
//CHAR achSaveArguments[MAX_PATH+1];

		// recherche -PREFIXE VALEUR ou -PREFIXE "VALEUR1 VALEURx"
		// ca sert à quoi cette copie ?
		//strcpy(achSaveArguments,pszArguments);

		pcString = strstr(pszArguments,pszPrefixe);

		if(pcString)
		{
			// isoler le nom du serveur qui suit
			pcSpace = strchr(pcString,' ');

			if(pcSpace)
			{
				// on est derrière prefixe -PREFIXE
				*pcSpace = 0;
				pcSpace += 1 ;

				// passer les espace ou les TABULATIONS éventuels
				while((*pcSpace == ' ')|| (*pcSpace == '	'))
					pcSpace += 1 ;

				// on est sur la valeur VALEUR1 derrière le prefixe -PREFIXE
				pcString = pcSpace ;

				if(*pcString == '"')
				{
					// chaîne entre ""
					pcString += 1 ; // on passe le "
					achFin = '"';
				}
				else
				{
					achFin = ' ';
				}

				pcSpace = strchr(pcString,achFin);

				if(pcSpace)
				{
					// on est derrière le nom XXXX
					*pcSpace = 0;
				}

				strcpy(pszValue,pcString);
				
				bFind = TRUE ;
			}
		}

		// ben a rien a priori ! sauf à planter
		//strcpy(pszArguments,achSaveArguments);

return(bFind);
}



INT WINAPI WinMain(HINSTANCE  hInstance,
                   HINSTANCE  hPrecInstance,
                   LPSTR      lpLigneCmde,
                   int        iApparenceFen)
{
	INT iRet;

	__try
	{
		PSZ		pszPath;
		CHAR    auchPathFileArg[MAX_PATH+1];
		FILE    *hFileArgv;
		PSZ		pszRegValue;

		// mémoriser l'instance de l'exe pour les fenêtre
		sDevIOServerSetup.hInstance = hInstance;

		// nom du serveur par défaut.
		strcpy(sDevIOServerSetup.pszServerName,DEVIO_NAME_SERVEUR);
		sDevIOServerSetup.pszLineArgv = DevIOMemAlloc( 1 );
		sDevIOServerSetup.pszLineArgv[0] = 0;

//		MemTrace("c:\\DevIOMemTrace.txt");

		if(strlen(lpLigneCmde))
		{
			sDevIOServerSetup.pszArguments = DevIOMemAlloc( strlen( lpLigneCmde ) + 1 );
			strcpy(sDevIOServerSetup.pszArguments,lpLigneCmde);

			// pour la redondance, ne pas enregistrer dans la base de registre
			// pose problemes dans le cas d'un secours multiserveur
			if (strstr (lpLigneCmde, "-NORECREG"))
			{
				sDevIOServerSetup.bNoRegistryRecord = TRUE;
			}

			// trouver les arguments de lancement propre à ce server, en rappelant que plusieurs
			// serveurs peuvent être lancés simultanément, avec ou sans arguments.
			// le nom du server est passé en argument -SERVER xxxx
			DevIOGetArgument(lpLigneCmde,"-SERVER", sDevIOServerSetup.pszServerName);

			// extraire le nom de la base
			if(DevIOGetArgument(lpLigneCmde,"-BASE", sDevIOServerSetup.szRepBase))
			{
				if (!sDevIOServerSetup.bNoRegistryRecord)
				{
					DevioSetInRegistryDevIOServer(sDevIOServerSetup.pszServerName,
													"PATH_BASE",sDevIOServerSetup.szRepBase);
				}
			}

			if(DevIoServerAtArguments(sDevIOServerSetup.pszArguments) )
			{
				// des arguments sont passés au serveur, en plus du nom du serveur : on les enregistre dans la registry
				// sous le nom spécifique du serveur ou sous le nom par défault DEVIO_SRV...
				if (!sDevIOServerSetup.bNoRegistryRecord)
				{
					DevioSetInRegistryDevIOServer(sDevIOServerSetup.pszServerName,"ARGUMENTS",sDevIOServerSetup.pszArguments);
				}
			}
		}	

		// Modif CF 26/02/07
		// on recherche d'abord la base, utile pour construire le auchPathFileArg
		// trouver la base pour  ce serveur 
		if (!DevioSearchInRegistryDevIOServer(sDevIOServerSetup.pszServerName,"PATH_BASE",&pszRegValue))
		{
			return(1);
		}

		strncpy( sDevIOServerSetup.szRepBase, pszRegValue, sizeof sDevIOServerSetup.szRepBase - 1 );
		sDevIOServerSetup.szRepBase[sizeof sDevIOServerSetup.szRepBase - 1] = 0;
		DevIOMemFree( pszRegValue );

		// trouver les argument de ce serveur : par défaut sous TECHNILOG\DevioParameters\DEVIOSRV;
		if ( sDevIOServerSetup.pszArguments != 0 )
			DevIOMemFree( sDevIOServerSetup.pszArguments );

		if( DevioSearchInRegistryDevIOServer( sDevIOServerSetup.pszServerName, "ARGUMENTS", &sDevIOServerSetup.pszArguments ))
		{
			// mémoriser les arguments trouvés dans la registry..
			// sauvegarder pour ne pas casser avec les 0..
			pszArguments = DevIOMemAlloc( strlen( sDevIOServerSetup.pszArguments ) + 1 );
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
				sDevIOServerSetup.pszLineArgv = DevIOMemReAlloc( sDevIOServerSetup.pszLineArgv, nb + MAX_PATH + 1 );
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
			pszArgumentsFile = DevIOMemAlloc( strlen( sDevIOServerSetup.pszLineArgv ) + 1 );
			strcpy(pszArgumentsFile,sDevIOServerSetup.pszLineArgv);
			DevioServerExtractArguments(pszArgumentsFile);

			fclose(hFileArgv);
		}
		

		// les binaires de devio sont communs à toutes les instances 
		//	de DevI/O sur une même machine
		// le chemin est enregistré au SETUP dans la registry
		// par défaut on utilise ce chemin qui peut être surpassé par les options de
		// lancement en argument -BIN "pathbin"
		pszRegValue = 0;
		if(DevioSearchInRegistryDevIO("PATH_BIN",&pszRegValue))
		{
			strncpy( sDevIOServerSetup.szRepBin, pszRegValue, sizeof sDevIOServerSetup.szRepBin - 1 );
			sDevIOServerSetup.szRepBin[ sizeof sDevIOServerSetup.szRepBin - 1 ] = 0;

			if(strlen(sDevIOServerSetup.szRepBin) )
				pszPath = DevIOSetGetBinPath(sDevIOServerSetup.szRepBin);
		}
		if ( pszRegValue != 0 )
			DevIOMemFree( pszRegValue );

		// appel de la gestion de la fenêtre
		iRet = DialogBoxParam(hInstance,
						  MAKEINTRESOURCE(IDD_DEVIO_SERVER_IHM),
						  NULL ,
						  IhmDialog,
						  (LPARAM)0);

	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return(iRet);
}
