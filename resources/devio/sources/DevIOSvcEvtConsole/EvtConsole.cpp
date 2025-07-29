
#include <windows.h>
#include <stdio.h>
#include <time.h>

#include <DevIO.h>

extern "C" {
__declspec(dllexport) void StartingFct(USHORT usVersion, USHORT usRevision, PCHAR pchPackNumber, PCHAR pszRepBin, PCHAR pszLineArgv, PCHAR pszArguments, PCHAR pszRepBase, USHORT usInitialisationType);
__declspec(dllexport) void StartedFct(USHORT usErreur, ULONG ulTime);
__declspec(dllexport) void ClosingFct();
__declspec(dllexport) void ClosedFct();
__declspec(dllexport) void EventFct(_PDEVIO_EVENT psEvent, BOOL bDetails);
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

void StartingFct(USHORT usVersion, USHORT usRevision, PCHAR pchPackNumber, PCHAR pszRepBin, PCHAR pszLineArgv, PCHAR pszArguments, PCHAR pszRepBase, USHORT usInitialisationType)
{
	printf(">--------------------------\n");
	printf(">Starting DevIO version %d.%d-%s\n", usVersion, usRevision, pchPackNumber );
	printf(">PATH_BIN=<%s>\n",pszRepBin);
	printf(">ARGUMENTS=<%s>\n",pszLineArgv);
	if (pszArguments != 0 && pszArguments[0] != 0)
		printf(">ARGUMENTS=<%s>\n",pszArguments);
	printf(">PATH_BASE=<%s>\n",pszRepBase);
	printf(">--------------------------\n");

	printf(">Start events thread...\n");
	printf(">--------------------------\n");

	switch(usInitialisationType)
	{
	case DEVIO_START_HOT  :
		printf(">Hot Start...\n");
		break;
	case  DEVIO_START_COLD:
		printf(">Cold Start...\n");
		break;
	case DEVIO_START_DEFAULT :
		printf(">Start with default values ...\n");
		break;
	case DEVIO_START_CONFIGURATION :
		printf(">Start with configuration options...\n");
		break;
	}
}

void StartedFct(USHORT usErreur, ULONG ulTime)
{
	printf(">%s = %s en %lu ms\n%s\n", "Start server ...",
								DevIOStatus2Text((e_DEVIO_Status)usErreur),
								ulTime,
								usErreur == DEVIO_ALREADY ? "DevIO Already started or Project opened in Read/Write mode in DevIO Studio" : "");
}

void ClosingFct()
{
	printf(">Stop server ...\n");
}

void ClosedFct()
{
	printf(">Server stopped\n");
}

void EventFct(_PDEVIO_EVENT psEvent, BOOL bDetails)
{
	CHAR	pszDateTime[50+1];
	DevioTime2Text(psEvent->sTime.ulTimeT, pszDateTime);

	if (( psEvent->sId.usObjectType & DEVIO_DATA_TYPE_2_DOUBLE ) != 0)
	{
		if(bDetails || psEvent->usState)
		{
			printf(">        %s:%03u %s %s %s\n",
				pszDateTime,
				psEvent->sTime.usMs,
				psEvent->sId.aucName,
				DevIOState2Text((e_DEVIO_Status)psEvent->usState),
				DevIOValue2Text2((e_DEVIO_Objects)DEVIO_DATA_DOUBLE,
							psEvent->uValue.sData));
		}

		return;
	}
	switch(psEvent->sId.usObjectType)
	{
		case DEVIO_SERVER:			// server it self
		case DEVIO_CHANNEL_INTERFACE:	// software who drive the channal
		case DEVIO_CHANNEL_PARAMETERS:	// communication parameters
		case DEVIO_BOARD:			// board for loading chanals and equipments interfaces 
		case DEVIO_EQUIPMENT_INTERFACE:	// sofware who drive echanges 
			
			printf(">%s:%03u %s %s \n",
				pszDateTime,
				psEvent->sTime.usMs,
				psEvent->sId.aucName,
				DevIOState2Text((e_DEVIO_Status)psEvent->usState));
			break;
		case DEVIO_EQUIPMENT:		// hardware : PLC, I/O boad...
		case DEVIO_CHANNEL:			// hardware : canal (COMx...)
			printf(">    %s:%03u %s %s %s\n",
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
			if(bDetails || psEvent->usState)
			{
				printf(">        %s:%03u %s %s %s\n",
					pszDateTime,
					psEvent->sTime.usMs,
					psEvent->sId.aucName,
					DevIOState2Text((e_DEVIO_Status)psEvent->usState),
					DevIOValue2Text2((e_DEVIO_Objects)psEvent->sId.usObjectType,
								psEvent->uValue.sData));
			}
			break;

		case DEVIO_DATA_DAY_TIME:	// equipment time and day
			if(bDetails || psEvent->usState)
			{
				printf(">        %s:%03u %s %s %llu %u %u %u %u %u %u %u %u\n",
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
			if(bDetails || psEvent->usState)
			{
				printf(">        %s:%03u %s %s \n",
					pszDateTime,
					psEvent->sTime.usMs,
					psEvent->sId.aucName,
					DevIOState2Text((e_DEVIO_Status)psEvent->usState));
			}
			break;
	}
}
