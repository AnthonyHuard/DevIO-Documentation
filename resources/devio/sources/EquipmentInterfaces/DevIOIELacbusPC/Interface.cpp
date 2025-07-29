//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "Vortex.h"
#include "EventWriteData.h"



namespace DevIO { namespace LacbusPCIE {

class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue },
	{ ParamIeAdFr1000,				    "-FR1000"  }, 
	{ ParamIeAdFr4000,				    "-FR4000"  }, 
	{ ParamIePCFr1000,				    "-PC",				"1"  }, 
	{ ParamIeNoUnsollCnx,				"-NUC",				DevIOParameterDescription::NoValue },
	{ ParamIeCnxTime,                   "-CT",				DEVIO_PARAMETER_NUMBER(60)},
	// Dernier paramètre
	{ ParamLast }
};

Interface * DevIO::LacbusPCIE::Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 1000 )
	, m_defaultMaxRetry( 4 )
	, m_bLog(false)
	, m_Ihdc(false)
	, m_stopped(false)
	, m_NoUnsollCnx(false)
	, m_CnxCmdTime(60)
{
}

time_t Interface::filetime_to_timet(const FILETIME& ft)
{
   ULARGE_INTEGER ull;
   ull.LowPart = ft.dwLowDateTime;
   ull.HighPart = ft.dwHighDateTime;

   return ull.QuadPart / 10000000ULL - 11644473600ULL;
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2017 %s %s" ) % ( "LACBUS-PC" ) % m_szVersion;

		std::string AdFR1000, AdFR4000;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)) ||
			!(	parameters[Interface::ParamIeAdFr1000].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(AdFR1000)) ||
				parameters[Interface::ParamIeAdFr4000].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(AdFR4000))
				) ||
			!parameters[Interface::ParamIePCFr1000].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_numPCFr1000)))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Missing parameters");
			throw InitError::create("Error: Missing parameters");
		}
		if (parameters[Interface::ParamIeAdFr1000].in(argc, argv).isSet() && parameters[Interface::ParamIeAdFr4000].in(argc, argv).isSet())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -FR1000 & -FR4000 cannot be set at the same time");
			throw InitError::create("Error: -FR1000 & -FR4000 cannot be set at the same time");
		}
		if (AdFR1000.empty())
			AdFR1000 = AdFR4000;
		size_t found;
		found = AdFR1000.find(":");
		if (found == std::string::npos)
		{
			m_adFr1000 = AdFR1000; 
			m_portFr1000 = "1503";
		}
		else
		{
			m_adFr1000 = AdFR1000.substr(0, found);
			m_portFr1000 = AdFR1000.substr(found + 1);
		}
		if((atoi(m_numPCFr1000.c_str()) < 1)||(atoi(m_numPCFr1000.c_str()) > 4))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Invalid PC number");
			throw InitError::create("Invalid PC number");
		}

		m_bLog  = parameters[Interface::ParamIeLog].in(argc, argv).isSet();

		m_NoUnsollCnx = parameters[Interface::ParamIeNoUnsollCnx].in(argc, argv).isSet();

		parameters[ParamIeCnxTime].in(argc, argv).getValue(m_CnxCmdTime);

		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

		DevIOTimerInitializer timerInitializer( TRUE );	
		EventManagerStarter eventManagerStarter(eventManager);

		e_DEVIO_Status usErreur;

		do
		{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur );

			if ( usErreur == DEVIO_OK )
			{
				// on traite la demande.
				switch ( request.rid() )
				{
					case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
						// initialisation de l'interface equipement	
						setup(request);		
						break;

					case DEVIO_RID_EQUIPMENT:
						// commande de connexion/déconnexion logique équipement
						connectOrDisconnect( request );
						break;

					case DEVIO_RID_WRITE:
						// écriture de données
						eventManager.pushEvent( new EventWriteData( request ) );
						break;

					case DEVIO_RID_STOP :
						// arret de l'interface
						Stop(); //pour ne pas déclencher d'evenement ShutDown
						GLswVortex.get()->eventManagerVortex.pushEvent(new EventDisconnect((int)1));
						GLswVortex.reset();
						usErreur = DEVIO_WAIT_INIT; 
						stopRequest = request;
						break;
					case DEVIO_RID_READ:
						{
							DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest = (DevIOAutoRequest<DEVIO_SRV_READWRITE>)request;
							DevIOTime now = DevIOTime::now();
							for ( USHORT usDataIndex = 0; usDataIndex < readWriteRequest->usNumberOfData; usDataIndex++ )
							{
								readWriteRequest->sObject[usDataIndex].usState = DEVIO_NO_BD_REFRESH;
								readWriteRequest->sObject[usDataIndex].sTime = now;
							}
						}
						break;
					case DEVIO_RID_HISTORICAL:
						{
							DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest = (DevIOAutoRequest<DEVIO_SRV_HISTORICAL>)request;
							historicalRequest->usState = DEVIO_NO_DATA;
							historicalRequest->sTime = DevIOTime::now();
						}
						break;

					default :
						// la demande est inconnue : on signale l'erreur dans le statut
						request->sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
				}

				if ( request->sStatus.usEquipmentInterface != DEVIO_OK )
				{
					// arret de l'interface
					usErreur = DEVIO_WAIT_INIT;
				}
			}
		}
		while( (usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA) );
	}
	catch (const ServNT::Error &e)
	{
		// en erreur de lancement !!
		std::cout << std::endl << " " << e << std::endl;
		Beep(1000,1000);
		Sleep(5000);
	}
	catch (const std::exception &e)
	{
		std::cout << std::endl << " " << e.what() << std::endl;
		Beep(1000,1000);
		Sleep(5000);
	}
}

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;

	if( setupRequest->sEquipmentInterface.ulTimeOut)
		m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	if(setupRequest->sEquipmentInterface.usMaxRetry)
		m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	m_Ihdc = parameters[ Interface::ParamIeIhdc ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	GLswVortex = ptrVortex(new DevIOVortex());
	bool vortexIsInit = GLswVortex.get()->init();

	if(vortexIsInit)
	{
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		GLswVortex.get()->eventManagerVortex.pushEvent(new EventConnectFull((int)1, adFr1000(), portFr1000(),numPCFr1000(), (DWORD)defaultTimeout()));
	}
	else
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_SYSTEM_ERROR;

		
}
void Interface::EncodeCnxCmd(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	
	DevIOFR1000 * pFR1000;
	pFR1000 = Interface::global().pInterface->GLswVortex.get()->findFR1000(1);
	if(!pFR1000)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Interface::EncodeCnxCmd: critical Error not FR1000 ctx @eq:%s ")% (PSZ) connectRequest->sEquipment[0].aucAddress;
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;				
		return;	
	}
	int numRTU;
	std::string eqAddr = std::string((PSZ)connectRequest->sEquipment[0].aucAddress);
	const boost::regex rtuFilter("([0-9]+)");
	boost::smatch what;
	if ( boost::regex_search(eqAddr, what, rtuFilter ) )
	{
		numRTU = atoi(what[1].str().c_str());
		if(numRTU > 500)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Interface::EncodeCnxCmd:  @eq:%s > 500")%  eqAddr;
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;				
			return;	
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Interface::EncodeCnxCmd: invalid @eq:%s ")%  eqAddr;
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;	
	}
	PtrLacbusPCMsg lacbusPCMsg;
	LacbusPCMsg::BlockPtr BlockD;
	LacbusPCMsg::BlockList Blocks;

	Blocks.clear();
	BlockD.reset( new LacbusPCMsg::BlockD(Interface::global().getCnxCmdTime()));
	Blocks.push_back(BlockD);
	lacbusPCMsg.reset( new LacbusPCMsg(Blocks,numRTU));
	try{	
		(*lacbusPCMsg.get()) << Blocks;
	}
	catch ( LacbusPCMsg::MissingData & )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Interface::EncodeCnxCmd: error Missing Data @eq:%s ")%  eqAddr;
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;	
	}
	if(!lacbusPCMsg.get()->isReadyToSend())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Interface::EncodeCnxCmd: lacbusPCMsg is not ready to be send@eq:%s")%  eqAddr;
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}
	pFR1000->PushLacbusPCMsgEqCNX(lacbusPCMsg,connectRequest);
	if(pFR1000->connected())
	{
		if(pFR1000->HaveMsgsToSend() == 1)
			Interface::global().GLswVortex.get()->eventManagerVortex.pushEvent(new EventSendMsgs(pFR1000->m_numFR1000));
	}
		
}

void Interface::connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	if ( connectRequest->usNumberOfEquipment != 1 )
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	switch ( connectRequest->sIoCtrl.usFunction )
	{
		case DEVIO_CNX_UNSOLLICITED:
		{
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			break;
		}
		case DEVIO_CNX:
			EncodeCnxCmd( connectRequest);
		break;
		case DEVIO_DISCNX:
		case DEVIO_DCNX_UNSOLLICITED:
		{
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			break;
		}

		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
			break;
	}
}

void Interface::SetRtuCnxCmdTime(int rtu,USHORT time)
{
	iRtusCnxCmdTime it = rtusCnxCmdTime.find(rtu);
	if(it != rtusCnxCmdTime.end())
		rtusCnxCmdTime.erase(it);
	rtusCnxCmdTime.insert(RtusCnxCmdTime_Pair(rtu,time));
}
USHORT Interface::GetRtuCnxTime(int rtu)
{
	iRtusCnxCmdTime it = rtusCnxCmdTime.find(rtu);
	if(it != rtusCnxCmdTime.end())
		return it->second;
	
	return 0;
}
void Interface::SendLastCommunicationTime(std::string rtu,DevIOTime now)
{
	PDEVIO_SRV_READ pSrvRead;
	ULONG usLen = 0;
	usLen = sizeof(DEVIO_SRV_READ);
	pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
	if(pSrvRead)
	{
		memset(pSrvRead,0,usLen);
		pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
		pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
		pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
		pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
		pSrvRead->usNumberOfData = 1;
		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), rtu.c_str());
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress),AD_DEVICE_STATE);
		pSrvRead->sObject[0].usTypeIO = DEVIO_INPUT;
		pSrvRead->sObject[0].usState = DEVIO_OK;
		pSrvRead->sObject[0].usType = DEVIO_DATA_ULONG;
		pSrvRead->sObject[0].sValue.ul = now.ulTimeT;
		strcpy(reinterpret_cast<char*>(pSrvRead->sObject[0].aucAddress), Ad_LastCommunicationTime);
		
		pSrvRead->sObject[0].sTime = now;

		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					pSrvRead,
					usLen,
					DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
		DevIOMemFree((PCHAR)pSrvRead);
	}
}

void Interface::ResetCnxTimeData(std::string rtu)
{
	SetRtuCnxCmdTime(atoi(rtu.c_str()),0);
	PDEVIO_SRV_READ pSrvRead;
	ULONG usLen = 0;
	usLen = sizeof(DEVIO_SRV_READ);
	pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
	if(pSrvRead)
	{
		memset(pSrvRead,0,usLen);			
		pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
		pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
		pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
		pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
		pSrvRead->usNumberOfData = 1;
		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), rtu.c_str());
		pSrvRead->sObject[0].usTypeIO = DEVIO_INPUT_OUTPUT;
		pSrvRead->sObject[0].usState = DEVIO_OK;
		pSrvRead->sObject[0].usType = DEVIO_DATA_USHORT;
		pSrvRead->sObject[0].sValue.us = 0;
		strcpy(reinterpret_cast<char*>(pSrvRead->sObject[0].aucAddress), AD_CNX_TIME);
		DevIOTime now = DevIOTime::now();
		pSrvRead->sObject[0].sTime = now;

		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					pSrvRead,
					usLen,
					DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
		DevIOMemFree((PCHAR)pSrvRead);
	}
}



//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2017 LACBUS-PC %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

} }
