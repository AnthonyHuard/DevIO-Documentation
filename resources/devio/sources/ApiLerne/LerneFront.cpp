#pragma warning( disable: 4786 4275 4251)
// LerneFront.cpp : Defines the entry point for the DLL application.
//
#define _INTERFSERVOPC_

#include "LerneFront.h"
#include "EventLerne.h"



#define TCPIP_SOCKETVERSION_H	1  // Version H.L attendue des  DLL socket NT.
#define TCPIP_SOCKETVERSION_L	1

bool isNumber( std::string str )
{
	bool bRet = false;
	std::string::iterator it;
	for ( it = str.begin();it!=str.end();it++)
	{
		if (isdigit(*it)) 
		{
			bRet = true;
		}
		else  
		{	
			bRet = false;
			break;
		}
	}
	return bRet;
}



bool DevioLernData::UpDateData( const OPCINFOVAR &aInfoVar, _POPCDEVIO_VALUE pLasValue)
{
	bool bRet=false;

	sInfoVar.usEtat = aInfoVar.usEtat;
	if(pLasValue)
		*pLasValue = sInfoVar.Valeur;
	sInfoVar.Valeur = aInfoVar.Valeur;
	sInfoVar.fTime = aInfoVar.fTime;
	bRet = chekValue();
	if(bRet)
		bRet = chekTime();
	

	return bRet;
}
bool DevioLernData::chekTime()
{
	bool bRet = false;
	_SYSTEMTIME sysTime;
	bRet = FileTimeToSystemTime(&sInfoVar.fTime,&sysTime);
	if(bRet)
	{
		sprintf(sInfoLerne.Date, "%02d%02d%02d",	(sysTime.wYear%100),
														sysTime.wMonth,
														sysTime.wDay); 
		sprintf(sInfoLerne.Heure, "%02d%02d%02d", sysTime.wHour,
														sysTime.wMinute,
														sysTime.wSecond);

	}
	return bRet;
}
bool DevioLernData::chekValue()
{
	bool bRet=false;
	std::ostringstream oss;
	switch(sInfoVar.iFormat)
	{
		case OPCDEVIO_DATA_BOOL:
			if(sInfoVar.Valeur.b)
				oss << "1";
			else
				oss << "0";
			bRet = true;
			break;
		case OPCDEVIO_DATA_CHAR:	
		case OPCDEVIO_DATA_BYTE:
			oss << sInfoVar.Valeur.by;
			bRet = true;
			break;
		case OPCDEVIO_DATA_SHORT:
			oss << sInfoVar.Valeur.s;
			bRet = true;
			break;
		case OPCDEVIO_DATA_USHORT:
			oss << sInfoVar.Valeur.us;
			bRet = true;
			break;
		case OPCDEVIO_DATA_INT:
			oss << sInfoVar.Valeur.i;
			bRet = true;
			break;
		case OPCDEVIO_DATA_UINT:
			oss << sInfoVar.Valeur.ui;
			bRet = true;
			break;
		case OPCDEVIO_DATA_LONG:
			oss << sInfoVar.Valeur.l;
			bRet = true;
			break;
		case OPCDEVIO_DATA_ULONG:;
			oss << sInfoVar.Valeur.ul;
			bRet = true;
			break;
		case OPCDEVIO_DATA_FLOAT:
			oss << std::setprecision(LG_VALEUR-2) << sInfoVar.Valeur.f;
			if(oss.str().size() > LG_VALEUR)
			{
				oss.str("");
				oss << std::scientific << std::setprecision(LG_VALEUR-3-5) << sInfoVar.Valeur.f;
			}
			bRet = true;
			break;
		case OPCDEVIO_DATA_DOUBLE:		
			oss << std::setprecision(LG_VALEUR-2) <<sInfoVar.Valeur.d;
			if(oss.str().size() > LG_VALEUR)
			{
				oss.str("");
				oss << std::scientific << std::setprecision(LG_VALEUR-3-5) << sInfoVar.Valeur.d;
			}
			bRet = true;
			break;
	}
	if(!bRet)
		return bRet;

	std::string value = oss.str();
	if(value.length() <= LG_VALEUR)
	{
		memset(&sInfoLerne.Valeur,0,LG_VALEUR);
		bRet = true;
		value.copy(sInfoLerne.Valeur,value.length());
	}
	return bRet;
}

void DevioLernData::checkSatellite( std::string Sat )
{
	size_t pos = Sat.find(":");
	if(pos != std::string::npos)
		Sat.erase(pos);
			
	Sat.copy( sInfoLerne.Satellite, min(Sat.length(),LG_SAT) );	
}
std::string DevioLernData::chekHisto( std::string name )
{
	std::string::size_type pos = name.rfind("_H");
	bHisto = false;
	if(pos != std::string::npos )
	{
		if((pos+2) == name.length())
		{
			bHisto = true;
			name = name.erase(pos);
		}
	}
	if(bHisto)
		sInfoLerne.FlagTR = '0';
	else
		sInfoLerne.FlagTR = '1';

	if(!bHisto)
	{
		pos = name.rfind("_AH");
		if(pos != std::string::npos )
		{
			if((pos+3) == name.length())
			{
				bHisto = true;
				name = name.erase(pos);
			}
		}	
	}
	

	return name;
}
bool DevioLernData::chekNameData( std::string name )
{
	bool bFound=false;

	if(name == std::string(NAME_CNX_CMD) )
	{
		sprintf(sInfoLerne.TypeInfo,"%02d",CNX_CMD);
		strcpy(sInfoLerne.Voie,"xxxxx");
		bInterne = true;
		bFound = true;
	}
	else if(name == std::string(NAME_CNX) )
	{
		sprintf(sInfoLerne.TypeInfo,"%02d",CNX_STATE);
		strcpy(sInfoLerne.Voie,"xxxxx");
		bInterne = true;
		bFound = true;
		bCnx = true;
	}
	else if(name == std::string(NAME_IOCTRL_STATE)  )
	{
		sprintf(sInfoLerne.TypeInfo,"%02d",IOCTRL_STATE);
		strcpy(sInfoLerne.Voie,"xxxxx");
		bInterne = true;
		bFound = true;
		bIoCtrlState = true;
	}
	else if(name == std::string(NAME_IOCTRL) )
	{
		sprintf(sInfoLerne.TypeInfo,"%02d",IOCTRL_CMD);
		strcpy(sInfoLerne.Voie,"xxxxx");
		bInterne = true;
		bFound = true;
	}
	else if(name == std::string(NAME_STATE) )
	{
		std::string chemin = std::string(sInfoVar.aucChemin);
		size_t pos = chemin.find(":");
		if(pos == std::string::npos)
		{
			sprintf(sInfoLerne.TypeInfo,"%02d",STATE);
			strcpy(sInfoLerne.Voie,"xxxxx");
			bInterne = true;
			bFound = true;
			bState = true;
		}
	}
	else
	{
		if(name.rfind(NAME_TS) != std::string::npos)
		{
			name = name.substr(name.rfind(NAME_TS));
			if(name.length() > 3 && name.length() <= 8)
			{
				name.erase( 0,3);
				sprintf(sInfoLerne.TypeInfo,"%02d",ETAT_TOR);			
				if( isNumber( name ) )
				{
					if(atoi( name.c_str())< 100000)
					{
						sprintf(sInfoLerne.Voie,"%05d",atoi( name.c_str() ));
						return true;
					}
				}			
			}
		}
		if(name.rfind(NAME_TC) != std::string::npos)
		{
			name = name.substr(name.rfind(NAME_TC));
			if(name.length() > 3 && name.length() <= 8)
			{
				name.erase( 0,3);
				sprintf(sInfoLerne.TypeInfo,"%02d",ETAT_TC);		
				if( isNumber( name ) )
				{
					if(atoi( name.c_str())< 100000)
					{
						sprintf(sInfoLerne.Voie,"%05d",atoi( name.c_str() ));
						return true;
					}
				}			
			}
		}
		if(name.rfind(NAME_TM) != std::string::npos)
		{
			name = name.substr(name.rfind(NAME_TM));
			if(name.length() > 3 && name.length() <= 8)
			{
				name.erase( 0,3);
				sprintf(sInfoLerne.TypeInfo,"%02d",VAL_MES_ANA);			
				if( isNumber( name ) )
				{
					if(atoi( name.c_str())< 100000)
					{
						sprintf(sInfoLerne.Voie,"%05d",atoi( name.c_str() ));
						return true;
					}
				}		
			}
		}
		if(name.rfind(NAME_TR) != std::string::npos)
		{
			name = name.substr(name.rfind(NAME_TR));
			if(name.length() > 3 && name.length() <= 8)
			{
				name.erase( 0,3);
				sprintf(sInfoLerne.TypeInfo,"%02d",VAL_ANA);			
				if( isNumber( name ) )
				{
					if(atoi( name.c_str())< 100000)
					{
						sprintf(sInfoLerne.Voie,"%05d",atoi( name.c_str() ));
						return true;
					}
				}			
			}
		}
		if(name.rfind(NAME_TL) != std::string::npos)
		{
			name = name.substr(name.rfind(NAME_TL));
			if(name.length() > 3 && name.length() <= 8)
			{
				name.erase( 0,3);
				sprintf(sInfoLerne.TypeInfo,"%02d",VAL_INDEX);			
				if( isNumber( name ) )
				{
					if(atoi( name.c_str())< 100000)
					{
						sprintf(sInfoLerne.Voie,"%05d",atoi( name.c_str() ));
						return true;
					}
				}		
			}
		}
		if(name.rfind(NAME_TI) != std::string::npos)
		{
			name = name.substr(name.rfind(NAME_TI));
			if(name.length() > 3 && name.length() <= 8)
			{
				name.erase( 0,3);
				sprintf(sInfoLerne.TypeInfo,"%02d",VAL_CPT_IMP);			
				if( isNumber( name ) )
				{
					if(atoi( name.c_str())< 100000)
					{
						sprintf(sInfoLerne.Voie,"%05d",atoi( name.c_str() ));
						return true;
					}
				}			
			}
		}
		if(name.rfind(NAME_TH) != std::string::npos)
		{
			name = name.substr(name.rfind(NAME_TH));
			if(name.length() > 3 && name.length() <= 8)
			{
				name.erase( 0,3);
				sprintf(sInfoLerne.TypeInfo,"%02d",VAL_CPT_HOR);			
				if( isNumber( name ) )
				{
					if(atoi( name.c_str())< 100000)
					{
						sprintf(sInfoLerne.Voie,"%05d",atoi( name.c_str() ));
						return true;
					}
				}			
			}
		}
	}
	return bFound;
}	





std::string GetidLerne( MESSAGE msgLerne )
{
	std::string idLerne;
	USHORT usTypeInfo;
	char typeInfo[LEN_NAME + 1];
	memset(typeInfo,0,LEN_NAME+1);
	usTypeInfo = atoi(msgLerne.TypeInfo);
	bool bNumVoie=true;
	
	switch(usTypeInfo )
	{
		case ETAT_TOR:
		case INTERRO_TOR:
			sprintf(typeInfo,"%s",NAME_TS);		
			break;
		case ETAT_TC:
		case EMISSION_TC:
		case INTERRO_TC:
			sprintf(typeInfo,"%s",NAME_TC);
			
		case VAL_CPT_IMP:
		case INTERRO_CPT_IMP:
			sprintf(typeInfo,"%s",NAME_TI);
			break;
		case VAL_CPT_HOR:
		case INTERRO_CPT_HOR:
			sprintf(typeInfo,"%s",NAME_TH);
			break;
		case VAL_MES_ANA:
		case INTERRO_MES_ANA:
			sprintf(typeInfo,"%s",NAME_TM);
			break;
		case VAL_INDEX:
		case INTERRO_INDEX:
		case EMISSION_TC_INDEX:
			sprintf(typeInfo,"%s",NAME_TL);
			break;
		case VAL_ANA:
		case INTERRO_ANA:
		case EMISSION_TC_ANA:
			sprintf(typeInfo,"%s",NAME_TR);
			break;
		case RAFRAICHIS:
		case HISTORIQUE:
		case IOCTRL_CMD:
			sprintf(typeInfo,"%s",NAME_IOCTRL);
			bNumVoie = false;
			break;
		case IOCTRL_STATE:
			sprintf(typeInfo,"%s",NAME_IOCTRL_STATE);
			bNumVoie = false;
			break;
		case CNX_CMD:
			sprintf(typeInfo,"%s",NAME_CNX_CMD);
			bNumVoie = false;
			break;
		case CNX_STATE:
			sprintf(typeInfo,"%s",NAME_CNX);
			bNumVoie = false;
			break;
		case STATE:
			sprintf(typeInfo,"%s",NAME_STATE);
			bNumVoie = false;
			break;	
		default:
			break;
	}
	if(strlen(typeInfo))
	{
		if(bNumVoie)
			idLerne = std::string(msgLerne.Satellite) + std::string(typeInfo) + std::string(msgLerne.Voie);
		else
			idLerne = std::string(msgLerne.Satellite) + std::string(typeInfo);
	}
	else
		idLerne = std::string("");
	return idLerne;
}



LERNE_CONTEXT G_LerneCtx;


USHORT DevIOTCPIPSocketInit( VOID )
{
USHORT usErreur = OPC_OK ;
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
		G_LerneCtx.pLogMsg("DevioLerneFront DevIOTCPIPSocketInit","TCP/IP initialisation error %d",iErreur);								
		usErreur = OPC_ERR_VERSION ;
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
extern bool LERNECtrleMessage(MESSAGE *Message);

bool FindIniInfoFile( VOID )
{
	std::string iniPath = G_LerneCtx.stInit.achPathBin;
	if ( !iniPath.empty() )
			iniPath += "\\";
	iniPath += "DevioLerneFront.ini";
	std::ifstream ifini( iniPath.c_str() );
	std::string line;
	G_LerneCtx.ulLerneWatchDogFrequency = 25000;
	G_LerneCtx.ulDelayRetryCnx = 60000;
	G_LerneCtx.ulDelayTimeOut = 120000;
	G_LerneCtx.ulDelayStayALive = 30000;
	G_LerneCtx.ulDelayRadioNetwork = 22000;
	G_LerneCtx.usRetryCnx = 1;
	memset(&G_LerneCtx.msgSatServerAlive,0,sizeof(MESSAGE));
	sprintf(G_LerneCtx.msgSatServerAlive.Satellite ,"#####");
	sprintf(G_LerneCtx.msgSatServerAlive.Date,"000000");
	sprintf(G_LerneCtx.msgSatServerAlive.Heure,"000000");
	G_LerneCtx.msgSatServerAlive.FlagTR= '1';
	sprintf(G_LerneCtx.msgSatServerAlive.Valeur,"1");
	sprintf(G_LerneCtx.msgSatServerAlive.TypeInfo,"1");
	sprintf(G_LerneCtx.msgSatServerAlive.TypeInfo,"%02d",EMISSION_TC);
	
	while ( std::getline( ifini, line ) )
	{
		if ( line.find( "REPERTOIRE=" ) == 0 )
		{
			G_LerneCtx.dir = line.substr( strlen("REPERTOIRE=") );
		}
		else if ( line.find( "PORT_IP=" ) == 0 )
		{
			G_LerneCtx.iLerneIpPort = atoi( line.substr( strlen( "PORT_IP=") ).c_str() );;
		}
		else if ( line.find( "CHIENDEGARDE=" ) == 0 )
		{
			int iVal = atoi( line.substr( strlen( "CHIENDEGARDE=") ).c_str() );

			G_LerneCtx.ulLerneWatchDogFrequency = iVal*1000;
		}
		else if ( line.find( "NB_REESSAI_CNX=" ) == 0 )
		{
			G_LerneCtx.usRetryCnx = atoi( line.substr( strlen( "NB_REESSAI_CNX=") ).c_str() );
		}
		else if ( line.find( "DELAI_REESSAI_CNX=" ) == 0 )
		{
			int iVal = atoi( line.substr( strlen( "DELAI_REESSAI_CNX=") ).c_str() );

			G_LerneCtx.ulDelayRetryCnx = iVal*1000;
		}
		else if ( line.find( "DELAI_RAFRAICHIS=" ) == 0 )
		{
			int iVal = atoi( line.substr( strlen( "DELAI_RAFRAICHIS=") ).c_str() );

			G_LerneCtx.ulDelayTimeOut = iVal*1000;
		}
		else if ( line.find( "RESTE_EN_CNX=" ) == 0 )
		{
			int iVal = atoi( line.substr( strlen( "RESTE_EN_CNX=") ).c_str() );

			G_LerneCtx.ulDelayStayALive = iVal*1000;
		}
		else if ( line.find( "SAT_SERV_VIVANT=" ) == 0 )
		{
			if(line.substr( strlen( "SAT_SERV_VIVANT=") ).size() <= LG_SAT)
				memset(G_LerneCtx.msgSatServerAlive.Satellite,0,LG_SAT+1);
				memcpy(G_LerneCtx.msgSatServerAlive.Satellite,
					   line.substr( strlen( "SAT_SERV_VIVANT=") ).c_str( ),
					   line.substr( strlen( "SAT_SERV_VIVANT=") ).size());
		}
		else if ( line.find( "TOR_SERV_VIVANT=" ) == 0 )
		{
			if(line.substr( strlen( "TOR_SERV_VIVANT=") ).size() <= LG_VOIE)
				memcpy(G_LerneCtx.msgSatServerAlive.Voie,
					   line.substr( strlen( "TOR_SERV_VIVANT=") ).c_str( ),
					   line.substr( strlen( "TOR_SERV_VIVANT=") ).size());
		}
		else if ( line.find( "RADIO_DELAY=" ) == 0 )
		{
			int iVal = atoi( line.substr( strlen( "RADIO_DELAY=") ).c_str() );

			G_LerneCtx.ulDelayRadioNetwork = iVal*1000;
		}
		else if ( line.find( "RADIO_LIST=" ) == 0 )
		{
			line = line.substr(strlen("RADIO_LIST="));
			PtrRadio radio;
			radio.reset(new Radio);
			std::size_t found;
			do{
				std::string sat;
				found = line.find(",");		
				if(found != std::string::npos)
				{
					sat = line.substr(0,found);
					line = line.erase(0,found+1);
				}
				else
					sat = line;
				if(sat.size() && (sat.size() <= LG_SAT))
				{
					iiRadios iiR = G_LerneCtx.Radios.find(sat);
					if(iiR == G_LerneCtx.Radios.end())
					{
						MESSAGE msg; 
						time_t temps;     
						struct tm sdate;  
						memset((char *)&msg, 0, sizeof(MESSAGE));
						temps = time(&temps);
						if(G_LerneCtx.stInit.bOPCLocalTime)
							sdate = *localtime(&temps);
						else
							sdate = *gmtime(&temps);
						sprintf(msg.Date, "%02d%02d%02d",	(sdate.tm_year%100),
																sdate.tm_mon+1,
																sdate.tm_mday); 
						sprintf(msg.Heure, "%02d%02d%02d", sdate.tm_hour,
																sdate.tm_min,
																sdate.tm_sec);
						memset(msg.Voie, 'x',	   LG_VOIE);
						memset(msg.Valeur, '0', LG_VALEUR);
						msg.FlagTR = '1';
						sprintf(msg.TypeInfo,"%02d",RAFRAICHIS );
						strcpy(msg.Satellite,sat.c_str());
						radio->push_back(msg);
						G_LerneCtx.Radios.insert(Radios_Pair(sat,radio));
					}
				}
			}while(found != std::string::npos);

			if(!radio->empty())
			{
				G_LerneCtx.RadiosList.push_back(radio);
			}
					
		}
	}
	G_LerneCtx.bCallEquipmentServerAlive = LERNECtrleMessage(&G_LerneCtx.msgSatServerAlive);

	if(G_LerneCtx.iLerneIpPort &&  !G_LerneCtx.dir.empty() )
		return true;
	else
		return false;
}

INTERFSERVOPC int OPCInitServer( OPCINIT sInit )
{
	int retour = OPC_OK;
	// Sauvegarde de la structure d'init
	memcpy(&G_LerneCtx.stInit, &sInit, sizeof(sInit));
	G_LerneCtx.bStop = false;
	G_LerneCtx.bLerneConnect = false;
	G_LerneCtx.pLogMsg = (LogMsg) GetProcAddress( GetModuleHandle( "devioapi.dll" ), "DevIOLogMsg" );
	G_LerneCtx.ulHandleCmdLine = 0;
	G_LerneCtx.hThreadListenTCPIP = NULL;
	G_LerneCtx.hThreadReceiveLerne = NULL;
	G_LerneCtx.hThreadSendLerne = NULL;
	G_LerneCtx.skSocketReceive = INVALID_SOCKET;
	G_LerneCtx.skSocketSend = INVALID_SOCKET;
	if(!FindIniInfoFile())
		return OPC_ERR_FCTINIT;
	G_LerneCtx.pQueue = new QUEUE( G_LerneCtx.dir, std::string("LERNE_QUEUE"), 1 ,G_LerneCtx.pLogMsg);
	G_LerneCtx.hLerneActivityWatchDogSem = CreateSemaphore(NULL, 0, 1, "SEMAPHORE_LERNE_ACTIVITY_WATCHDOG");
	DevIOTimerInit(TRUE);
	G_LerneCtx.eventManager.startEventProcessing();
	G_LerneCtx.usDiffSendReceiveWatchDog = 0;
	return DevIOTCPIPSocketInit();

}

VOID ResetLerneCommunication( VOID )
{	
	if( G_LerneCtx.skSocketReceive != INVALID_SOCKET )
	{	
		closesocket(G_LerneCtx.skSocketReceive);
		G_LerneCtx.skSocketReceive = INVALID_SOCKET;
	}
	if( G_LerneCtx.skSocketSend != INVALID_SOCKET )
	{	
		closesocket(G_LerneCtx.skSocketSend);
		G_LerneCtx.skSocketSend = INVALID_SOCKET;
	}
	if( G_LerneCtx.hThreadReceiveLerne )
	{
		WaitForSingleObject(G_LerneCtx.hThreadReceiveLerne,INFINITE );
		CloseHandle(G_LerneCtx.hThreadReceiveLerne);
		G_LerneCtx.hThreadReceiveLerne = NULL;
	}
	if( G_LerneCtx.hThreadSendLerne )
	{
		WaitForSingleObject(G_LerneCtx.hThreadSendLerne,INFINITE );
		CloseHandle(G_LerneCtx.hThreadSendLerne);
		G_LerneCtx.hThreadSendLerne = NULL;
	}	
}

bool TakeTheLerneWatchDogTime(MESSAGE msg)
{
	_SYSTEMTIME LerneServerTime;
	_SYSTEMTIME LerneFrontTime;
	HANDLE      hToken;     /* process token */
	TOKEN_PRIVILEGES tp;    /* token provileges */
	TOKEN_PRIVILEGES oldtp;    /* old token privileges */
	DWORD    dwSize = sizeof (TOKEN_PRIVILEGES);          
	LUID     luid;
	CHAR   TwoThreeChar[4];
	GetLocalTime(&LerneFrontTime);
	memset(&LerneServerTime,0,sizeof(LerneServerTime));
	memset(TwoThreeChar,0,sizeof TwoThreeChar);
	if((msg.Date[LG_DATE]!=0)&&(msg.Date[LG_DATE]!=0x20))
	{
		//année sur 3:
		memcpy(TwoThreeChar,msg.Date,3);
		LerneServerTime.wYear = atoi(TwoThreeChar);
		LerneServerTime.wYear += 1900;	
		memset(TwoThreeChar,0,sizeof TwoThreeChar);
		//moi:
		memcpy(TwoThreeChar,&(msg.Date[3]),2);
		LerneServerTime.wMonth = atoi(TwoThreeChar);
		//jour:
		memcpy(TwoThreeChar,&(msg.Date[5]),2);
		LerneServerTime.wDay = atoi(TwoThreeChar);
		//heure:
		memcpy(TwoThreeChar,msg.Heure,2);
		LerneServerTime.wHour = atoi(TwoThreeChar);
		//minute:
		memcpy(TwoThreeChar,&(msg.Heure[2]),2);
		LerneServerTime.wMinute = atoi(TwoThreeChar);
		//seconde:
		memcpy(TwoThreeChar,&(msg.Heure[4]),2);
		LerneServerTime.wSecond = atoi(TwoThreeChar);
	}
	else
	{
		//année sur 2:
		memcpy(TwoThreeChar,msg.Date,2);
		LerneServerTime.wYear = atoi(TwoThreeChar);
		LerneServerTime.wYear += 2000;	
		//moi:
		memcpy(TwoThreeChar,&(msg.Date[2]),2);
		LerneServerTime.wMonth = atoi(TwoThreeChar);
		//jour:
		memcpy(TwoThreeChar,&(msg.Date[4]),2);
		LerneServerTime.wDay = atoi(TwoThreeChar);
		//heure:
		memcpy(TwoThreeChar,msg.Heure,2);
		LerneServerTime.wHour = atoi(TwoThreeChar);
		//minute:
		memcpy(TwoThreeChar,&(msg.Heure[2]),2);
		LerneServerTime.wMinute = atoi(TwoThreeChar);
		//seconde:
		memcpy(TwoThreeChar,&(msg.Heure[4]),2);
		LerneServerTime.wSecond = atoi(TwoThreeChar);
	}
	if(	(LerneServerTime.wYear == LerneFrontTime.wYear)&&
		(LerneServerTime.wMonth == LerneFrontTime.wMonth)&&
		(LerneServerTime.wDay == LerneFrontTime.wDay)&&
		(LerneServerTime.wHour == LerneFrontTime.wHour)&&
		(LerneServerTime.wMinute == LerneFrontTime.wMinute)&&
		(LerneServerTime.wSecond == LerneFrontTime.wSecond)	)
	{
		G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneWatchDogTime","Server Time = Front TIME"   );
		return true;
	}
	if (!OpenProcessToken (GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY,
		   &hToken))
	{
	   G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneWatchDogTime","OpenProcessToken() failed with code %d\n", GetLastError());
	   return false;
	}
	if (!LookupPrivilegeValue (NULL, SE_SYSTEMTIME_NAME, &luid))
	{
	   G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneWatchDogTime","LookupPrivilege(SE_SYSTEMTIME_NAME) failed with code %d\n", GetLastError());
	   CloseHandle (hToken);
	   return false;
	}

	ZeroMemory (&tp, sizeof (tp));
	tp.PrivilegeCount = 1;
	tp.Privileges[0].Luid = luid;
	tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	
	if (!AdjustTokenPrivileges (hToken, FALSE, &tp, sizeof(TOKEN_PRIVILEGES), 
			 &oldtp, &dwSize))
	{
	   G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneWatchDogTime","AdjustTokenPrivileges(ENABLE) failed with code %d\n", GetLastError());
	   CloseHandle (hToken);
	   return false;
	}
      
	if (!SetLocalTime (&LerneServerTime))
	{	
	   G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneWatchDogTime","SetLocalTime() failed with code %d\n", GetLastError());
	   CloseHandle (hToken);
	   return false;
	}
		
	AdjustTokenPrivileges (hToken, FALSE, &oldtp, dwSize, NULL, NULL);
	if (GetLastError() != ERROR_SUCCESS)
	{
	   G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneWatchDogTime","AdjustTokenPrivileges(oldPrivileges) failed with code %d\n", GetLastError());
	   CloseHandle (hToken);
	   return false;
	}

	CloseHandle (hToken);
	G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneWatchDogTime","OK");
	return true;
}


bool TakeTheLerneServerTime(AR AccuseRec)
{
	_SYSTEMTIME sysTime;
	HANDLE      hToken;     /* process token */
	TOKEN_PRIVILEGES tp;    /* token provileges */
	TOKEN_PRIVILEGES oldtp;    /* old token privileges */
	DWORD    dwSize = sizeof (TOKEN_PRIVILEGES);          
	LUID     luid;
	CHAR   TwoThreeChar[4];
	memset(&sysTime,0,sizeof(sysTime));
	memset(TwoThreeChar,0,sizeof TwoThreeChar);
	if((AccuseRec.Date[LG_DATE]!=0)&&(AccuseRec.Date[LG_DATE]!=0x20))
	{
		//année sur 3:
		memcpy(TwoThreeChar,AccuseRec.Date,3);
		sysTime.wYear = atoi(TwoThreeChar);
		sysTime.wYear += 1900;	
		memset(TwoThreeChar,0,sizeof TwoThreeChar);
		//moi:
		memcpy(TwoThreeChar,&(AccuseRec.Date[3]),2);
		sysTime.wMonth = atoi(TwoThreeChar);
		//jour:
		memcpy(TwoThreeChar,&(AccuseRec.Date[5]),2);
		sysTime.wDay = atoi(TwoThreeChar);
		//heure:
		memcpy(TwoThreeChar,AccuseRec.Heure,2);
		sysTime.wHour = atoi(TwoThreeChar);
		//minute:
		memcpy(TwoThreeChar,&(AccuseRec.Heure[2]),2);
		sysTime.wMinute = atoi(TwoThreeChar);
		//seconde:
		memcpy(TwoThreeChar,&(AccuseRec.Heure[4]),2);
		sysTime.wSecond = atoi(TwoThreeChar);
	}
	else
	{
		//année sur 2:
		memcpy(TwoThreeChar,AccuseRec.Date,2);
		sysTime.wYear = atoi(TwoThreeChar);
		sysTime.wYear += 2000;	
		//moi:
		memcpy(TwoThreeChar,&(AccuseRec.Date[2]),2);
		sysTime.wMonth = atoi(TwoThreeChar);
		//jour:
		memcpy(TwoThreeChar,&(AccuseRec.Date[4]),2);
		sysTime.wDay = atoi(TwoThreeChar);
		//heure:
		memcpy(TwoThreeChar,AccuseRec.Heure,2);
		sysTime.wHour = atoi(TwoThreeChar);
		//minute:
		memcpy(TwoThreeChar,&(AccuseRec.Heure[2]),2);
		sysTime.wMinute = atoi(TwoThreeChar);
		//seconde:
		memcpy(TwoThreeChar,&(AccuseRec.Heure[4]),2);
		sysTime.wSecond = atoi(TwoThreeChar);
	}

	if (!OpenProcessToken (GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY,
		   &hToken))
	{
	   G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneServerTime","OpenProcessToken() failed with code %d\n", GetLastError());
	   return false;
	}
	if (!LookupPrivilegeValue (NULL, SE_SYSTEMTIME_NAME, &luid))
	{
	   G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneServerTime","LookupPrivilege(SE_SYSTEMTIME_NAME) failed with code %d\n", GetLastError());
	   CloseHandle (hToken);
	   return false;
	}

	ZeroMemory (&tp, sizeof (tp));
	tp.PrivilegeCount = 1;
	tp.Privileges[0].Luid = luid;
	tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	
	if (!AdjustTokenPrivileges (hToken, FALSE, &tp, sizeof(TOKEN_PRIVILEGES), 
			 &oldtp, &dwSize))
	{
	   G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneServerTime","AdjustTokenPrivileges(ENABLE) failed with code %d\n", GetLastError());
	   CloseHandle (hToken);
	   return false;
	}
      
	if (!SetLocalTime (&sysTime))
	{	
	   G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneServerTime","SetLocalTime() failed with code %d\n", GetLastError());
	   CloseHandle (hToken);
	   return false;
	}
		
	AdjustTokenPrivileges (hToken, FALSE, &oldtp, dwSize, NULL, NULL);
	if (GetLastError() != ERROR_SUCCESS)
	{
	   G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneServerTime","AdjustTokenPrivileges(oldPrivileges) failed with code %d\n", GetLastError());
	   CloseHandle (hToken);
	   return false;
	}

	CloseHandle (hToken);
	G_LerneCtx.pLogMsg("DevioLerneFront TakeTheLerneServerTime","OK");
	return true;
}

bool LerneAttenteConnexion( VOID )
{
INT iErreur;
BOOL				bOption;
time_t temps;
struct tm sdate;     /* date de l'accuse reception */  
AR AccuseRec;                  /* accuse reception de connexion */ 
int  l,iNbCar;                                                

	/* initialise la connexion sur la socket de reception */
	G_LerneCtx.skSocketReceive = accept(G_LerneCtx.skSocketEcoute,0,0);
	if (G_LerneCtx.skSocketReceive == INVALID_SOCKET)
    {
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
		G_LerneCtx.pLogMsg("DevioLerneFront LerneAttenteConnexion","Error accept skSocketReceive error %d",iErreur);
		return false;
	}
	bOption = TRUE;
	/*initialise la connexion sur la socket de reception */
	if (setsockopt(G_LerneCtx.skSocketReceive,SOL_SOCKET, SO_LINGER, (char *) &bOption,sizeof (bOption)) == SOCKET_ERROR)
    {
		iErreur = WSAGetLastError();
		G_LerneCtx.pLogMsg("DevioLerneFront LerneAttenteConnexion","Error setsockopt skSocketReceive error %d",iErreur);
		return false;
    }
	memset((char *)&AccuseRec, 0, sizeof(AR));
	temps = time(&temps);
	sdate = *localtime(&temps);
	sprintf(AccuseRec.Date, "%02d%02d%02d", (sdate.tm_year%100),
             sdate.tm_mon+1, sdate.tm_mday);
	sprintf(AccuseRec.Heure, "%02d%02d%02d", sdate.tm_hour,
             sdate.tm_min, sdate.tm_sec); 
	
	sprintf(AccuseRec.ChienGarde,"%d",(G_LerneCtx.ulLerneWatchDogFrequency/1000)*2);
	sprintf(AccuseRec.MaxMessage,"%d",MAXMESSAGE);
	/*envoi du message accuse reception */ 
	l = sizeof(AR);
	if (send(G_LerneCtx.skSocketReceive, (char *)&AccuseRec, l, 0) != l)
	{
	  G_LerneCtx.pLogMsg("DevioLerneFront LerneAttenteConnexion","Error send ack reception SocketReceive");
	  return false;
	}
		/* initialise la connexion sur la socket d'emission */
	G_LerneCtx.skSocketSend = accept(G_LerneCtx.skSocketEcoute,0,0);
	if (G_LerneCtx.skSocketSend == INVALID_SOCKET)
    {
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
		G_LerneCtx.pLogMsg("DevioLerneFront LerneAttenteConnexion","Error accept skSocketSend error %d",iErreur);
		return false;
	}
	bOption = TRUE;
	/*initialise la connexion sur la socket de reception */
	if (setsockopt(G_LerneCtx.skSocketSend,SOL_SOCKET, SO_LINGER, (char *) &bOption,sizeof (bOption)) == SOCKET_ERROR)
    {
		iErreur = WSAGetLastError();
		G_LerneCtx.pLogMsg("DevioLerneFront LerneAttenteConnexion","Error setsockopt skSocketSend error %d",iErreur);
		return false;
    }
	temps = time(&temps);
	sdate = *localtime(&temps);
	sprintf(AccuseRec.Date, "%02d%02d%02d", (sdate.tm_year%100),
			sdate.tm_mon+1, sdate.tm_mday); 
	sprintf(AccuseRec.Heure, "%02d%02d%02d", sdate.tm_hour,
			sdate.tm_min, sdate.tm_sec); 
	/*envoi du message accuse reception */ 
	l = sizeof(AR);
	if (send(G_LerneCtx.skSocketSend, (char *)&AccuseRec, l, 0) != l)
	{
		G_LerneCtx.pLogMsg("DevioLerneFront LerneAttenteConnexion","Error send ack reception SocketSend");
		return false;
	}
	/*attente du message accuse reception du frontal */ 
	iNbCar = recv(G_LerneCtx.skSocketSend, (char *)&AccuseRec, sizeof(AR),0);
	if(iNbCar == SOCKET_ERROR) 
	{
		G_LerneCtx.pLogMsg("DevioLerneFront LerneAttenteConnexion","Error recv SocketSend SOCKET_ERROR");
		return false;
	}
	else if(iNbCar != sizeof(AR))
	{
		G_LerneCtx.pLogMsg("DevioLerneFront LerneAttenteConnexion","Error recv SocketSend nb character %d",iNbCar);
		return true;
	}
	else
	{
		G_LerneCtx.pLogMsg("DevioLerneFront LerneAttenteConnexion","recv SocketSend struct AR{%s,%s,%s,%s}",AccuseRec.Date,AccuseRec.Heure,AccuseRec.ChienGarde,AccuseRec.MaxMessage);	
		TakeTheLerneServerTime(AccuseRec);
	}
	
	return true;
}
void SendEquipmentServerAlive(bool bConnected)
{
	if(G_LerneCtx.bCallEquipmentServerAlive)
	{
		struct tm sdate;
		time_t temps;

		temps = time(&temps);
		if(G_LerneCtx.stInit.bOPCLocalTime)
			sdate = *localtime(&temps);
		else
			sdate = *gmtime(&temps);
		sprintf(G_LerneCtx.msgSatServerAlive.Date, "%02d%02d%02d",	(sdate.tm_year%100),
												sdate.tm_mon+1,
												sdate.tm_mday); 
		sprintf(G_LerneCtx.msgSatServerAlive.Heure, "%02d%02d%02d", sdate.tm_hour,
												sdate.tm_min,
												sdate.tm_sec);
		if(bConnected)
			sprintf(G_LerneCtx.msgSatServerAlive.Valeur,"1");
		else
			sprintf(G_LerneCtx.msgSatServerAlive.Valeur,"0");

		G_LerneCtx.eventManager.pushEvent( new EventWrite( G_LerneCtx.msgSatServerAlive )  );
		
	}
}
bool LERNECtrleMessage(MESSAGE *Message)
{
   int i;

   if (strlen(Message->Date) < LG_DATE)
   {
      return false;
   }
   for (i=0; i<LG_DATE; i++)
   {
     if (isdigit(Message->Date[i]) == 0)
	     return false;	 
   }

   if (strlen(Message->Heure) < 1)
   {
	   return false;
   }
   for (i=0; i<LG_HEURE; i++)
   {
      if (isdigit(Message->Heure[i]) == 0)
         return false;
   }

   if (strlen(Message->Satellite) < 1)
   {
	   return false;
   }
   for (i=0; i<LG_SAT; i++)
   {
      if ((isalnum(Message->Satellite[i]) == 0) 
			&& (Message->Satellite[i]!='\0'))
      {
		  return false;
      }
      if (Message->Satellite[i] == '\0')
		  break;
   }

   for (i=0; i<LG_VOIE; i++)
   {
      if ((isalnum(Message->Voie[i]) == 0)
			&& (Message->Voie[i] != '\0'))
      {
		  return false;
      }
      if (Message->Voie[i] == '\0')
		  break;
   }

   for (i=0; i<LG_VALEUR; i++)
   {
      if ((isdigit(Message->Valeur[i]) == 0) &&
			(Message->Valeur[i] != '-') &&
			(Message->Valeur[i] != '.') &&
			(Message->Valeur[i] != 'x') &&
			(Message->Valeur[i] != '\0'))
      {
         return false;
      }
      if (Message->Valeur[i] == '\0')
		  break;
   }


   if ((Message->FlagTR != '0') && (Message->FlagTR != '1'))
   {
      return false;
   }


   if (strlen(Message->TypeInfo) < 1)
   {
      return false;
   }
   for (i=0; i<LG_TYPEINFO; i++)
   {
      if ((isdigit(Message->TypeInfo[i]) == 0)
			&& (Message->TypeInfo[i] != '\0'))
      {
         return false;
      }
      if (Message->TypeInfo[i] == '\0')
		  break;
   }
   int type = atoi(Message->TypeInfo);
   if ((type < EMISSION_TC) || (type > CHIEN_GARDE))
   {
      return false;
   }
  
   return true;
}
bool LERNELireMessage(int SocketRe,MESSAGE *Message)
{
  int partiel, len;
  char *ptrMes;
  partiel = 1;
  ptrMes = (char *)Message;
  
  while (partiel == 1)
  {
      if ((len=recv(SocketRe, (char *)ptrMes, sizeof(MESSAGE), 0)) <= 0)
      {
         return false;
      }
      if ((ptrMes + len -(char *)Message) != sizeof(MESSAGE))
	  {
         partiel = 1;
         ptrMes += len;
	  }
      else
	  {
		  partiel = 0;
		  ptrMes = (char *)Message;
		  if(!LERNECtrleMessage(Message))
		  {
			  return false;
		  }
	  }
   }
   return true;
}
void sendErreur(MESSAGE msg,int iTypeInfo,int iVal=0)
{
	sprintf(msg.TypeInfo,"%02d",iTypeInfo);
	sprintf(msg.Valeur,"%d",iVal);

	if(strlen(msg.Voie)==0)
		memset(msg.Voie, 'x', LG_VOIE);
	time_t temps;     
	struct tm sdate;  
	temps = time(&temps);
	if(G_LerneCtx.stInit.bOPCLocalTime)
		sdate = *localtime(&temps);
	else
		sdate = *gmtime(&temps);
	sprintf(msg.Date, "%02d%02d%02d",	(sdate.tm_year%100),
											sdate.tm_mon+1,
											sdate.tm_mday); 
	sprintf(msg.Heure, "%02d%02d%02d", sdate.tm_hour,
											sdate.tm_min,
											sdate.tm_sec);
	{
		DevIOScopedLock lck( G_LerneCtx.mutex );
		G_LerneCtx.pQueue->saveData( SCPFileRecord( msg ) );
	}
	ReleaseSemaphore(G_LerneCtx.hLerneActivityWatchDogSem, 1, NULL);
}

DWORD WINAPI ThreadLerneReceive( PVOID pVal )
{
	std::string idLerne;
	iiL iil;
	int iType;
	MESSAGE msg;
	do{
		
		G_LerneCtx.bLerneConnect = LERNELireMessage(G_LerneCtx.skSocketReceive, &msg);
		if(G_LerneCtx.bLerneConnect)
		{
			idLerne = GetidLerne(msg);
			if(!idLerne.empty())
			{
				iil = G_LerneCtx.mapLerne.find(idLerne);
				if(iil != G_LerneCtx.mapLerne.end())
				{
					PtrLerneData data = iil->second;
					iType = atoi(msg.TypeInfo);
					switch(iType)
					{
						case INTERRO_TOR:       
						case INTERRO_TC:        
						case INTERRO_CPT_IMP:   
						case INTERRO_CPT_HOR:   
						case INTERRO_MES_ANA:   
						case INTERRO_INDEX:     
						case INTERRO_ANA:
							if(data->sInfoVar.usEtat == OPCDEVIO_QUALITY_GOOD)
							{
								//on retourne la dernière valeur stockée en mémoire
								{
									DevIOScopedLock lck( G_LerneCtx.mutex );
									G_LerneCtx.pQueue->saveData( SCPFileRecord( data->sInfoLerne ) );
								}
								ReleaseSemaphore(G_LerneCtx.hLerneActivityWatchDogSem, 1, NULL);
							}
						break;
						case RAFRAICHIS:
							if( G_LerneCtx.stInit.pFctEcrOPC != NULL && data->isInterne() )
							{
								iiRadios itR = G_LerneCtx.Radios.find(std::string(msg.Satellite));
								if(itR == G_LerneCtx.Radios.end())
									G_LerneCtx.eventManager.pushEvent( new EventRafraichis( msg )  );
								else
									G_LerneCtx.eventManager.pushEvent( new EventSetRadioPriority( std::string(msg.Satellite) )  );
							}
						break;
						case HISTORIQUE:
							if( G_LerneCtx.stInit.pFctEcrOPC != NULL && data->isInterne() )
							{
								G_LerneCtx.eventManager.pushEvent( new EventHistorique( msg )  );
							}
						break;
						case EMISSION_TC:
						case EMISSION_TC_INDEX:
						case EMISSION_TC_ANA:
							if( G_LerneCtx.stInit.pFctEcrOPC != NULL )
							{
								iiRadios itR = G_LerneCtx.Radios.find(std::string(msg.Satellite));
								if(itR == G_LerneCtx.Radios.end())
									G_LerneCtx.eventManager.pushEvent( new EventWrite( msg )  );
								else
									G_LerneCtx.eventManager.pushEvent( new EventRadioWrite( msg )  );
							}
						break;
						break;
						default:
						break;
					}

				}
				else
				{
					//on ne connait pas la donnée
					//MAJ du message avec DEF_TRANS
					sendErreur(msg,ERREUR,ERREUR_DONNEE_NON_TROUVEE);
				}
			}
			else if(atoi(msg.TypeInfo) == DDE_ARRET_LERNE)
			{
				G_LerneCtx.pLogMsg("DevioLerneFront ThreadLerneReceive","receive DDE_ARRET_LERNE");
				if(  G_LerneCtx.stInit.pFctEcrOPC != NULL && G_LerneCtx.ulHandleCmdLine )
				{	
					OPCINFOVAR sInfoVar;
					memset(&sInfoVar,0,sizeof(OPCINFOVAR));
					sInfoVar.ulHandle = G_LerneCtx.ulHandleCmdLine; //DEVIO_CMD_LINE_RESERVED_HANDLE
					sInfoVar.iFormat = OPCDEVIO_DATA_STRING;
					sInfoVar.usEtat = OPCDEVIO_QUALITY_GOOD;
					sInfoVar.bTypeArrayChar = TRUE;
					sInfoVar.Valeur.sBuffer.usLength = 4;
					sInfoVar.Valeur.sBuffer.pvData = new unsigned short(static_cast<unsigned short>(strlen("STOP")+1));
					wsprintfW(PWCHAR (sInfoVar.Valeur.sBuffer.pvData),L"STOP");
					G_LerneCtx.stInit.pFctEcrOPC(&sInfoVar, FALSE);	
				}
			}
			else if(atoi(msg.TypeInfo) == CHIEN_GARDE)
			{
				G_LerneCtx.pLogMsg("DevioLerneFront ThreadLerneReceive","receive WATCHDOG");
				G_LerneCtx.usDiffSendReceiveWatchDog = 0;
				TakeTheLerneWatchDogTime(msg);
				
			}
			else
			{	//on ne connait pas la donnée
				//MAJ du message avec DEF_TRANS
				sendErreur(msg,ERREUR,ERREUR_DONNEE_NON_TROUVEE);	
			}
		}
	}while(G_LerneCtx.bLerneConnect && !G_LerneCtx.bStop);
	return 0;
}
DWORD WINAPI ThreadLerneSend( PVOID pVal )
{
	int iFlag=0;
	do{
		bool bErrorSend=false;
		P_MESSAGE pMsg;
		{
			DevIOScopedLock lck( G_LerneCtx.mutex );
			pMsg = (P_MESSAGE) G_LerneCtx.pQueue->getNextData();
		}
		if(pMsg)
		{
			if( send(G_LerneCtx.skSocketSend, (char *)pMsg, sizeof(MESSAGE), iFlag) != sizeof(MESSAGE))
				bErrorSend = true;
			if(!bErrorSend)
				G_LerneCtx.pQueue->markSent();	
			else
				G_LerneCtx.pQueue->markErrorSent();
			if(atoi(pMsg->TypeInfo) == DDE_ARRET_FRONTAL)
				G_LerneCtx.bStop = true;

		}
		else
		{
			if(WaitForSingleObject(G_LerneCtx.hLerneActivityWatchDogSem,G_LerneCtx.ulLerneWatchDogFrequency) == WAIT_TIMEOUT)
			{
				if(G_LerneCtx.usDiffSendReceiveWatchDog > 2)
				{
					G_LerneCtx.bLerneConnect = false;
					G_LerneCtx.usDiffSendReceiveWatchDog = 0;
					G_LerneCtx.pLogMsg("DevioLerneFront ThreadLerneSend","Too many watchdog sent without any response... Bye bye Server LERNE");
				}
				else
				{
					MESSAGE wafwaf; 
					time_t temps;     
					struct tm sdate;  
					memset((char *)&wafwaf, 0, sizeof(MESSAGE));
					temps = time(&temps);
					if(G_LerneCtx.stInit.bOPCLocalTime)
						sdate = *localtime(&temps);
					else
						sdate = *gmtime(&temps);
					sprintf(wafwaf.Date, "%02d%02d%02d",	(sdate.tm_year%100),
															sdate.tm_mon+1,
															sdate.tm_mday); 
					sprintf(wafwaf.Heure, "%02d%02d%02d", sdate.tm_hour,
															sdate.tm_min,
															sdate.tm_sec);
					memset(wafwaf.Satellite, 'x', LG_SAT);
					memset(wafwaf.Voie, 'x',	   LG_VOIE);
					memset(wafwaf.Valeur, '0', LG_VALEUR);
					wafwaf.FlagTR = '1';
					sprintf(wafwaf.TypeInfo,"%02d",CHIEN_GARDE );
					
					if( send(G_LerneCtx.skSocketSend, (char *)&wafwaf, sizeof(MESSAGE), iFlag) != sizeof(MESSAGE))
						bErrorSend = true;
					else
						G_LerneCtx.usDiffSendReceiveWatchDog++;
				}
			}
		}
		if(bErrorSend)
		{
			int iErreur = WSAGetLastError();
			G_LerneCtx.pLogMsg("DevioLerneFront ThreadLerneSend","Error send = %X",iErreur);
			G_LerneCtx.bLerneConnect = false;
		}
		
	}while(G_LerneCtx.bLerneConnect && !G_LerneCtx.bStop);

	SendEquipmentServerAlive(true);

	return 0;
}

DWORD WINAPI ThreadDevIOListenAcceptTCPIP( PVOID pVal )
{
USHORT				usIndCtx;
SOCKADDR_IN			sinAdresseSocketEcoute;		// Adresse de la socket d'écoute
INT					iErreur;
BOOL				bOption;

#if (_MSC_VER >= 1600)
	usIndCtx = static_cast<USHORT>(reinterpret_cast <uintptr_t>(pVal));
#else
	usIndCtx = (USHORT)(pVal);
#endif

	G_LerneCtx.pLogMsg("DevioLerneFront ThreadDevIOListenAcceptTCPIP","/Listen Thread/ <%u>", usIndCtx);

	
	G_LerneCtx.skSocketEcoute = socket(AF_INET, SOCK_STREAM, 0);
	
	if (G_LerneCtx.skSocketEcoute != INVALID_SOCKET)
	{
		G_LerneCtx.pLogMsg("DevioLerneFront ThreadDevIOListenAcceptTCPIP","creating socket = %u",G_LerneCtx.skSocketEcoute);
		// positionnement de la structure d'adresse 
		sinAdresseSocketEcoute.sin_family = AF_INET;
		sinAdresseSocketEcoute.sin_addr.s_addr = INADDR_ANY;
		sinAdresseSocketEcoute.sin_port = 	htons( G_LerneCtx.iLerneIpPort );		
		memset(sinAdresseSocketEcoute.sin_zero, 0, sizeof sinAdresseSocketEcoute.sin_zero);
		bOption = TRUE;
		iErreur = setsockopt (G_LerneCtx.skSocketEcoute,  SOL_SOCKET,  SO_REUSEADDR,  (char *) &bOption,
							  sizeof (bOption));
		if (iErreur != SOCKET_ERROR)
		{
			/** attachement de la socket à une adresse **/
			iErreur = bind(G_LerneCtx.skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute, 
						sizeof(sinAdresseSocketEcoute));
			if (iErreur != SOCKET_ERROR)
			{
				G_LerneCtx.pLogMsg("DevioLerneFront ThreadDevIOListenAcceptTCPIP","bind socket = %u port = %u",
													G_LerneCtx.skSocketEcoute,
													G_LerneCtx.iLerneIpPort);
				/** création de la file de connexions pendantes **/
				iErreur = listen(G_LerneCtx.skSocketEcoute,1);

				if (iErreur)
				{
					/** on détaille le code de l'erreur **/
					iErreur = WSAGetLastError();
					G_LerneCtx.pLogMsg("DevioLerneFront ThreadDevIOListenAcceptTCPIP","Error %d listen ",iErreur);								
					closesocket(G_LerneCtx.skSocketEcoute);
					G_LerneCtx.skSocketEcoute = INVALID_SOCKET;
				}
				else
				{
					do{

						if(!G_LerneCtx.bLerneConnect)
						{
							ResetLerneCommunication();
							G_LerneCtx.bLerneConnect = LerneAttenteConnexion();
							if(G_LerneCtx.bLerneConnect)
							{
								DWORD	dwThreadIDRec;	// ID du thread .
								// on lance le thread de reception LERNE
								G_LerneCtx.usDiffSendReceiveWatchDog = 0;
								G_LerneCtx.hThreadReceiveLerne = DevIOCreateThread (	NULL,
																					0, 
																					ThreadLerneReceive,
																					0, // paramètres du thread
																					0,&dwThreadIDRec);
								DWORD	dwThreadIDSend;	// ID du thread .
								// on lance le thread d'émission LERNE
								G_LerneCtx.hThreadSendLerne = DevIOCreateThread (	NULL,
																					0, 
																					ThreadLerneSend,
																					0, // paramètres du thread
																					0,&dwThreadIDSend);

								SendEquipmentServerAlive(false);
								

							}
							
						}	
						if(!G_LerneCtx.bStop)
							Sleep(G_LerneCtx.ulLerneWatchDogFrequency);

					}while(!G_LerneCtx.bStop);

				}
			}
		}
	}
	CloseHandle(G_LerneCtx.hThreadListenTCPIP);
	G_LerneCtx.hThreadListenTCPIP = NULL;
	return 0;
}

INTERFSERVOPC int OPCStartServer()
{
	int retour = OPC_OK;
	DWORD	dwThreadID;	// ID du thread .
	// on lance le thread d'écoute des  connexion IP
	G_LerneCtx.hThreadListenTCPIP =	DevIOCreateThread (	NULL,
														0, 
														ThreadDevIOListenAcceptTCPIP,
														0, // paramètres du thread
														0,&dwThreadID);
	if(!G_LerneCtx.hThreadListenTCPIP)
		retour = OPC_ERR_MEM;

	if(!G_LerneCtx.RadiosList.empty())
	{
		EquipmentAutoErasePtr equipment = G_LerneCtx.equipments.findOrCreate( std::string("START_RADIO") );
		equipment->setConnected(true);
		equipment->startTimerRadio();
	}
	/*while(!G_LerneCtx.RadiosList.empty())
	{
		PtrRadio pRadio = G_LerneCtx.RadiosList.front();
		G_LerneCtx.RadiosList.pop_front();
		G_LerneCtx.eventManager.pushEvent( new EventPoolRadio( std::string(pRadio->front().Satellite) )  );
	}*/
	return (retour);
}


//





INTERFSERVOPC int OPCStopServer()
{
	int retour = OPC_OK;
	if(G_LerneCtx.bLerneConnect)
	{
		//envoi d'un message Lerne DDE_ARRET_FRONTAL
		MESSAGE arretFront; 
		time_t temps;     
		struct tm sdate;  
		memset((char *)&arretFront, 0, sizeof(MESSAGE));
		temps = time(&temps);
		if(G_LerneCtx.stInit.bOPCLocalTime)
			sdate = *localtime(&temps);
		else
			sdate = *gmtime(&temps);
		sprintf(arretFront.Date, "%02d%02d%02d",	(sdate.tm_year%100),
												sdate.tm_mon+1,
												sdate.tm_mday); 
		sprintf(arretFront.Heure, "%02d%02d%02d", sdate.tm_hour,
												sdate.tm_min,
												sdate.tm_sec);
		memset(arretFront.Satellite, 'x', LG_SAT);
		memset(arretFront.Voie, 'x',	   LG_VOIE);
		memset(arretFront.Valeur, 'x', LG_VALEUR);
		arretFront.FlagTR = '1';
		sprintf(arretFront.TypeInfo,"%02d",DDE_ARRET_FRONTAL );
		{
			DevIOScopedLock lck( G_LerneCtx.mutex );
			G_LerneCtx.pQueue->saveData( SCPFileRecord( arretFront ) );
		}
	}
	else
	{
		G_LerneCtx.bStop = true;
	}
	ReleaseSemaphore(G_LerneCtx.hLerneActivityWatchDogSem, 1, NULL);
	if( G_LerneCtx.hThreadSendLerne )
	{
		WaitForSingleObject(G_LerneCtx.hThreadSendLerne,20000 ); //on attend au moins 20 seconde que le thread d'emission s'arrete
		CloseHandle(G_LerneCtx.hThreadSendLerne);
		G_LerneCtx.hThreadSendLerne = NULL;
	}
	if( G_LerneCtx.skSocketSend != INVALID_SOCKET )
	{	
		closesocket(G_LerneCtx.skSocketSend);
		G_LerneCtx.skSocketSend = INVALID_SOCKET;
	}
	if( G_LerneCtx.skSocketReceive != INVALID_SOCKET )
	{	
		closesocket(G_LerneCtx.skSocketReceive);
		G_LerneCtx.skSocketReceive = INVALID_SOCKET;
	}
	if( G_LerneCtx.hThreadReceiveLerne )
	{
		WaitForSingleObject(G_LerneCtx.hThreadReceiveLerne,INFINITE );
		CloseHandle(G_LerneCtx.hThreadReceiveLerne);
		G_LerneCtx.hThreadReceiveLerne = NULL;
	}	
	
	closesocket(G_LerneCtx.skSocketEcoute);
	G_LerneCtx.eventManager.stopEventProcessing();
	G_LerneCtx.equipments.clear();
	DevIOTimerUninit();
	return (retour);
} 


bool suppressData( OPCINFOVAR sInfoVar )
{
	bool bRet=false;
	std::string name = std::string(sInfoVar.aucChemin);
	name += std::string(":");
	name += std::string(sInfoVar.aucNomVar);
	iiD iid = G_LerneCtx.mapDevio.find(name);
	if(iid != G_LerneCtx.mapDevio.end())
	{
		iiH iih = G_LerneCtx.mapHdl.find(iid->second);
		if(iih != G_LerneCtx.mapHdl.end())
		{
			if( !(iih->second)->isHisto() )
			{
				std::string idLerne = GetidLerne((iih->second)->sInfoLerne);
				if(!idLerne.empty())
				{
					
					iiL iil  = G_LerneCtx.mapLerne.find(idLerne);
					if(iil != G_LerneCtx.mapLerne.end())
					{
						G_LerneCtx.mapLerne.erase(iil);
						bRet=true;
					}
				}
			}
			else
			{
				bRet=true;
			}
			G_LerneCtx.mapHdl.erase(iih);
		}
			
		G_LerneCtx.mapDevio.erase(iid);
	}

	return bRet;
}

INTERFSERVOPC int OPCRemoveVar ( OPCINFOVAR sInfoVar )
{
	int retour = OPC_OK;
	if(!suppressData(sInfoVar))
		retour = OPC_ERR_VAR_NON_CONFIG;
	return (retour);
} 

INTERFSERVOPC int OPCCreateVar( OPCINFOVAR sInfoVar, PULONG pulIndInfoVar)
{
	int retour = OPC_OK;
	PtrLerneData data;


	if(!G_LerneCtx.ulHandleCmdLine)
	{
		if( strcmp(sInfoVar.aucNomVar,"_CMD_LINE_")==0 &&
			strcmp(sInfoVar.aucChemin,"Server")==0	)
		{
			G_LerneCtx.ulHandleCmdLine = sInfoVar.ulHandle;
			return OPC_OK;
		}
	}
	
	if(suppressData(sInfoVar))
		G_LerneCtx.pLogMsg("DevioLerneFront OPCCreateVar","Suppress existing Data %s:%s",sInfoVar.aucChemin,sInfoVar.aucNomVar);
	data.reset(new DevioLernData(sInfoVar));
	if(!data->isLerne())
		return OPC_OK;
	
	
	if(!data->isHisto())
	{
		std::string idLerne = GetidLerne(data->sInfoLerne);
		if(idLerne.empty())
			return OPC_OK;
		G_LerneCtx.mapLerne.insert( Lerne_Pair( idLerne, data) );
	}

	std::string name = std::string(sInfoVar.aucChemin);
	name += std::string(":");
	name += std::string(sInfoVar.aucNomVar);
	G_LerneCtx.mapDevio.insert( Devio_Pair( name, sInfoVar.ulHandle ) );
	G_LerneCtx.mapHdl.insert( Hdl_Pair( sInfoVar.ulHandle, data) );

	G_LerneCtx.pLogMsg("DevioLerneFront OPCCreateVar","create Data %s",name.c_str());

	if(data->sInfoVar.usEtat == OPCDEVIO_QUALITY_GOOD && !data->isInterne() )
	{
		{
			DevIOScopedLock lck( G_LerneCtx.mutex );
			G_LerneCtx.pQueue->saveData( SCPFileRecord( data->sInfoLerne ) );
		}
		G_LerneCtx.pLogMsg("DevioLerneFront OPCCreateVar","send Data %s",name.c_str());
		ReleaseSemaphore(G_LerneCtx.hLerneActivityWatchDogSem, 1, NULL);
	}

	return retour;
}



INTERFSERVOPC int OPCWriteVar( OPCINFOVAR sInfoVar, ULONG ulIndice)
{
	sInfoVar.ulHandle;
	int retour = OPC_OK;
	iiH iih = G_LerneCtx.mapHdl.find(sInfoVar.ulHandle);
	if(iih != G_LerneCtx.mapHdl.end())
	{	 
		PtrLerneData data = iih->second;
		_OPCDEVIO_VALUE LasValue;
		
		if(data->UpDateData(sInfoVar,&LasValue))
		{
			if( !data->isInterne() && data->sInfoVar.usEtat == OPCDEVIO_QUALITY_GOOD )
			{
				{
					DevIOScopedLock lck( G_LerneCtx.mutex );
					G_LerneCtx.pQueue->saveData( SCPFileRecord( data->sInfoLerne ) );
				}
				ReleaseSemaphore(G_LerneCtx.hLerneActivityWatchDogSem, 1, NULL);
			}
			if( data->isInterne() && data->sInfoVar.usEtat == OPCDEVIO_QUALITY_GOOD)
			{
				if(data->isIoCnx())
				{
					if(data->sInfoVar.Valeur.b == FALSE)
						G_LerneCtx.eventManager.pushEvent( new EventDcnx( std::string(data->sInfoLerne.Satellite) ) );
					else
						G_LerneCtx.eventManager.pushEvent( new EventCnx( std::string(data->sInfoLerne.Satellite) ) );
				}
				else if(data->isIoCtrlState())
				{
					if(data->sInfoVar.Valeur.us != DEVIO_OK)
						G_LerneCtx.eventManager.pushEvent( new EventIoCtrlState( std::string(data->sInfoLerne.Satellite), data->sInfoVar.Valeur.us) ); 
				}
				else if(data->isState())
				{
					if( (	(data->sInfoVar.Valeur.us == DEVIO_DISCONNECTION )||
							(data->sInfoVar.Valeur.us == DEVIO_EQUIPMENT_DISCONNECTION) ||
							(data->sInfoVar.Valeur.us == DEVIO_NOT_AVAILABLE)||
							(data->sInfoVar.Valeur.us == DEVIO_MAX_ECHANGES)	)&&(LasValue.us == DEVIO_BUSY))
					{
						if(data->sInfoVar.Valeur.us == DEVIO_NOT_AVAILABLE)
							G_LerneCtx.eventManager.pushEvent( new EventNotCnx( std::string(data->sInfoLerne.Satellite), true ) );
						else
							G_LerneCtx.eventManager.pushEvent( new EventNotCnx( std::string(data->sInfoLerne.Satellite) ) );
					}
					else if( (data->sInfoVar.Valeur.us == DEVIO_EQUIPMENT_DISCONNECTION)&&((LasValue.us == DEVIO_CONNECTION)||(LasValue.us == DEVIO_OK)))
					{
						G_LerneCtx.eventManager.pushEvent( new EventNotCnx( std::string(data->sInfoLerne.Satellite) ) );
					}
					else if(data->sInfoVar.Valeur.us == DEVIO_INCOMING_CALL)
					{
						iiRadios itR = G_LerneCtx.Radios.find(std::string(data->sInfoLerne.Satellite));
						if(itR != G_LerneCtx.Radios.end())
							G_LerneCtx.eventManager.pushEvent( new EventSetRadioPriority( std::string(data->sInfoLerne.Satellite) )  );
					}
				
				}
			}
		}
	}
	return (retour);
}