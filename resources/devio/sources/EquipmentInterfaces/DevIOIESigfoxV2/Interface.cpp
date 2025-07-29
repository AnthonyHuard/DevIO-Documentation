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
#include "EventConnect.h"
#include "EventReadWriteData.h"
#include "EventReadHistorical.h"
#include "EventDiscovery.h"
#include "EventCallBack.h"
#include "EventMiscApi.h"
#include "CommonMessage.h"

using namespace System;	//FOR ETRE GOOD


namespace DevIO { namespace SigFoxIE {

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
	{ ParamIeBaseUrl,					"-BASEURL",			"https://api.sigfox.com/v2/" },
	{ ParamIeBackUrl,					"-BACKURL",			"" },
	{ ParamIeListenUrl,					"-LISTEN",			"" },
	{ ParamIeNoUnsolicitedData,			"-NUD",				DevIOParameterDescription::NoValue },
	{ ParamIeUser,						"-USER"},
	{ ParamIePwd,						"-PWD"},
	{ ParamIeGroup,						"-GRP",             ""},
	{ ParamIeVerbose,					"-VERBOSE",			DevIOParameterDescription::NoValue },
	{ ParamIEPayload,					"-PL",				DevIOParameterDescription::NoValue },
	{ ParamIEBoolAreAlarms,				"-ALM",				DevIOParameterDescription::NoValue },
	{ ParamIeMISC,						"-MISC",			DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamIeEqInactivityTimeout,		"-IT",				DEVIO_PARAMETER_NUMBER( 60 ) },
	{ ParamIeCallBackService,           "-CBS",				DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamIeCallBackData,				"-CBD",				DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamEqSigfox,					"-SIGFOX"},	// chemin complet du fichier d'import
	{ ParamEqFr,						"-FR",				DevIOParameterDescription::NoValue },	//description en français 
	{ ParamMaxDay,						"-MAXD",			DEVIO_PARAMETER_NUMBER(0) },
	{ ParamIeMaxRecordDay,				"-MAXR",			DEVIO_PARAMETER_NUMBER(0)			},
	{ ParamIeNoGarbage,					"-NG",				DevIOParameterDescription::NoValue },
	{ ParamIeEqOneDevice,				"-ONE",				DevIOParameterDescription::NoValue	},	// un device par équipement 
	{ ParamIeEqForceOneDevice,			"-FORCEONE",		DevIOParameterDescription::NoValue	},	// un device par équipement même si fichier valide
	{ ParamIeBidir,						"-BIDIR",			DevIOParameterDescription::NoValue	},
	{ ParamIeBackendId,					"-BID",             ""}, //Identifiant pour la réorganisation du backend si non vide les sondes sont rangés dans un devicetype par type de sonde ex "identifiant"_ACW-v2-TM2
	{ ParamEqType,						"-ETYPE"												},	// type d'équipement
	{ ParamBlocModel,					"-M",				"" },
	{ ParamIeProxy,						"-PROXY",			""									},
	// Dernier paramètre
	{ ParamLast }
};

Interface * DevIO::SigFoxIE::Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_defaultMaxDay(0)
	, m_bLog(false)
	, m_bNoUnsolicitedData(false)
	, m_Ihdc(false)
	, m_verbose(false)
	, m_payload(false)
	, m_boolAreAlarms(true)
	, m_noGarbage(false)
	, m_oneDevice(false)
	, m_bidir(false)
	, m_stopChannelProcessing( false )
	, decoderFactory("sigfox")
	, EncoderFactory("sigfox")
	, m_SetupDo(false)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2017 %s %s" ) % "SIGFOX" % m_szVersion;

		if (!parameters[ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		m_bLog  = parameters[ParamIeLog].in(argc, argv).isSet();
		m_verbose  = parameters[ParamIeVerbose].in(argc, argv).isSet();
		m_payload = parameters[ParamIEPayload].in(argc, argv).isSet();
		m_boolAreAlarms = parameters[ParamIEBoolAreAlarms].in(argc, argv).isSet();
		m_noGarbage = parameters[ParamIeNoGarbage].in(argc, argv).isSet();
		m_forceOneDevice = parameters[ParamIeEqForceOneDevice].in(argc, argv).isSet();
		m_oneDevice = m_forceOneDevice || parameters[ParamIeEqOneDevice].in(argc, argv).isSet();
		m_bidir = parameters[ParamIeBidir].in(argc, argv).isSet();

		decoderFactory.boolAreAlarms( parameters[ParamIEBoolAreAlarms].in(argc, argv).isSet() );

		if( !parameters[ ParamIeUser ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_user)) || 
			!parameters[ ParamIePwd ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_pwd))   ||
			!parameters[ ParamIeBaseUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_baseUrl)) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters Host/User/Password");
			throw InitError::create("Error: Bad parameters Host/User/Password");
		}
		parameters[ ParamIeGroup ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_Group));
		parameters[ ParamIeBackendId].in(argc,argv).getValue(DevIOParameter::vc8ToVc6(m_backendId));
		parameters[ ParamIeBackUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_backUrl));
		parameters[ ParamIeListenUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_listenUrl));
		parameters[ ParamIeProxy ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_proxy));
		parameters[ ParamIeEqInactivityTimeout ].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[ ParamIeMISC ].in(argc, argv).getValue(m_miscTimer);
		parameters[ ParamIeCallBackService ].in(argc, argv).getValue(m_callBackService);
		parameters[ ParamIeCallBackData ].in(argc, argv).getValue(m_callBackData);
		parameters[ ParamMaxDay ].in(argc, argv).getValue(m_defaultMaxDay);
		parameters[ ParamIeMaxRecordDay ].in(argc, argv).getValue(m_defaultMaxRecordDay);
		m_bNoUnsolicitedData  = parameters[ParamIeNoUnsolicitedData].in(argc, argv).isSet();

		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

		DevIOTimerInitializer timerInitializer( TRUE );
		std::auto_ptr<HttpClient> pHttpClient(new HttpClient(m_baseUrl, m_user, m_pwd));
		m_pHttpClient = pHttpClient.get();
		EquipmentsInitializer equipmentsInitializer(equipments);
		EventManagerStarter eventManagerStarter(eventManager);
		ChannelInitializer channelInitialize(m_channelProcessingThread);
		MiscInitializer MiscInitializer(m_MiscProcessingThread);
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

					case DEVIO_RID_READ:
					case DEVIO_RID_WRITE:
						// lecture/écriture de données
						eventManager.pushEvent( new EventReadWriteData( request ) );
						break;

					case DEVIO_RID_HISTORICAL:
						// lecture d'historique
						eventManager.pushEvent( new EventReadHistorical( request ) );
						break;

					case DEVIO_RID_DISCOVERY:
						// auto-découverte
						eventManager.pushEvent( new EventDiscovery( request ) );
						break;

					case DEVIO_RID_STOP :
						// arret de l'interface
						usErreur = DEVIO_WAIT_INIT; 
						stopRequest = request;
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

	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	m_Ihdc = parameters[ Interface::ParamIeIhdc ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	initSQLiteDataBase();
	SetupDo();
	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
}

void Interface::initSQLiteDataBase()
{
	std::string path = m_dataBasePath +"\\SQLite_" + m_szInternalName + ".db";
	m_pDataBase.reset(new DataBase(path));
	m_pDataBase->ConnectDB();
}

void Interface::connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	if ( connectRequest->usNumberOfEquipment != 1 )
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	switch ( connectRequest->sIoCtrl.usClass )
	{
		case DEVIO_CNX:
		{
			eventManager.pushEvent( new EventConnect(connectRequest) );
			break;
		}

		case DEVIO_DISCNX:
		{
			eventManager.pushEvent( new EventDisconnect(connectRequest) );
			break;
		}

		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}

//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2017 SIGFOX %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

//-----------------------------------------------------------------------------
// class ChannelInitializer
//-----------------------------------------------------------------------------
Interface::ChannelInitializer::ChannelInitializer(volatile DevIO::kit::Thread& channelProcessingThread)
	: m_channelProcessingThread( channelProcessingThread )
	, m_stopChannelProcessing(false)
{
	m_channelProcessingThread.start(this, &ChannelInitializer::channelProcessing);
}

Interface::ChannelInitializer::~ChannelInitializer()
{
	m_stopChannelProcessing = true;
	m_channelProcessingThread.wait();
}

std::string Interface::getApiKey()
{
	std::string line = "";
	FILE *hFileTrue;
	std::string file = m_dataBasePath + "\\Http.dvo";
	hFileTrue = fopen(file.c_str(),"rt");
	if(hFileTrue)
	{
		CHAR achBuffer[1024+1];
		PSZ  pszLine = fgets(achBuffer,1024,hFileTrue);
		if(pszLine)
		{
			line = std::string(pszLine);
			size_t cr= line.find("\n");
			if(cr != std::string::npos)
				line = line.substr(0,cr);		
		}
		fclose(hFileTrue);
	}
	return line;
}
std::string Interface::getMiscApisCtx()
{
	std::string line = "";
	FILE *hFileTrue;
	std::string file = m_dataBasePath + "\\MiscApis.dvo";
	hFileTrue = fopen(file.c_str(),"rt");
	if(hFileTrue)
	{
		CHAR achBuffer[1024+1];
		PSZ  pszLine = fgets(achBuffer,1024,hFileTrue);
		if(pszLine)
		{
			line = std::string(pszLine);
			size_t cr= line.find("\n");
			if(cr != std::string::npos)
				line = line.substr(0,cr);		
		}
		fclose(hFileTrue);
	}
	return line;
}
void Interface::setMiscApisCtx(std::string line)
{
	FILE *hFileTrue;
	std::string file = m_dataBasePath + "\\MiscApis.dvo";
	hFileTrue = fopen(file.c_str(),"w+");
	if(hFileTrue)
	{
		fputs (line.c_str(),hFileTrue);
		fclose(hFileTrue);
	}
}

void PushUnsolJsonData(unsigned long ctx,std::string data,std::string model)
{
	if(data.length())
	{
		try{
			Interface::global().eventManager.pushEvent( new EventCallBack(ctx, data, model ) );
		}
		catch(...)
		{
		
		}
	}
}

volatile DevIOMutex & Interface::mutex() volatile
{
	return m_DownlinkMutex;
}

void Interface::setDownlinks(unsigned int ctx,unsigned int Http,std::string data)
{
	Interface::DOWNLINK_INFO info;
	info.ctx = ctx;
	info.Http = Http;
	info.data = data;
	Interface::Locked selfLocked(this);
	selfLocked->m_DownlinkList.push_back( info );
}
bool Interface::GetDownLinks(DOWNLINK_INFO *info)
{
	Interface::Locked selfLocked(this);
	if(!selfLocked->m_DownlinkList.empty() )
	{
		*info = selfLocked->m_DownlinkList.front();
		selfLocked->m_DownlinkList.pop_front();
		return true;
	}

	return false;
}

#pragma managed
using namespace System;	//FOR ETRE GOOD

#pragma warning( push )
#pragma warning( disable: 4477 )

void UpLinkReceiveCallback(System::Object ^sender, TechnilogHttpServer::JSONDataargs ^arg) 
{
	try{
		unsigned long ctx = arg->currentReceive;
		boost::shared_ptr<char> Data( new char[arg->data->Length+1] );
		sprintf(Data.get(),"%s",arg->data);
		boost::shared_ptr<char> Model( new char[arg->model->Length+1] );
		sprintf(Model.get(),"%s",arg->model);
	
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\UpLinkReceiveCallback Ctx[%d] data:\n%s ") % ctx % Data;	
		std::string data(Data.get());
		std::string model(Model.get());
		PushUnsolJsonData(ctx,data,model);
	}
	catch(...)
	{

	}
}
void BiDirReceiveCallback(System::Object ^sender, TechnilogHttpServer::JSONDataargs ^arg) 
{
	try{
		unsigned long ctx = arg->currentReceive;
		boost::shared_ptr<char> Data( new char[arg->data->Length+1] );
		sprintf(Data.get(),"%s",arg->data);
		boost::shared_ptr<char> Model( new char[arg->model->Length+1] );
		sprintf(Model.get(),"%s",arg->model);
	
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\nBiDirReceiveCallback Ctx[%d] data:\n%s ") % ctx % Data;	
		std::string data(Data.get());
		std::string model(Model.get());
		PushUnsolJsonData(ctx,data,model);
	}
	catch(...)
	{

	}
}
void AcknowledgeReceiveCallback(System::Object ^sender, TechnilogHttpServer::JSONDataargs ^arg) 
{
	try{
		unsigned long ctx = arg->currentReceive;
		boost::shared_ptr<char> Data( new char[arg->data->Length+1] );
		sprintf(Data.get(),"%s",arg->data);
		boost::shared_ptr<char> Model( new char[arg->model->Length+1] );
		sprintf(Model.get(),"%s",arg->model);
	
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\nAcknowledgeReceiveCallback Ctx[%d] data:\n%s ") % ctx % Data.get();	
		std::string data(Data.get());
		std::string model(Model.get());
		PushUnsolJsonData(ctx,data,model);
	}
	catch(...)
	{

	}
}
#pragma warning( pop )

void Logreceive(System::Object ^sender, TechnilogHttpServer::Log ^arg)
{
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n%s",arg->info);	
}

DWORD Interface::ChannelInitializer::channelProcessing(LPVOID unused)
{
	while (!Interface::global().isSetupDo())
		Sleep(1000);
	std::string url = Interface::global().backUrl();
	if(Interface::global().listenUrl() != "")
		url = Interface::global().listenUrl();
	if(url != "")
	{
		do{
			TechnilogHttpServer::SimpleHTTPServer ^ ServHttp = gcnew TechnilogHttpServer::SimpleHTTPServer(gcnew System::String(url.c_str()));
			TechnilogHttpServer::ReceiveUpLinkEventHandler ^UplinkHttp = gcnew TechnilogHttpServer::ReceiveUpLinkEventHandler(&UpLinkReceiveCallback);
			ServHttp->UpLinkReceived::add(UplinkHttp);
			TechnilogHttpServer::ReceiveBiDirEventHandler ^BiDirHttp = gcnew TechnilogHttpServer::ReceiveBiDirEventHandler(&BiDirReceiveCallback);
			ServHttp->BiDirReceived::add(BiDirHttp);
			TechnilogHttpServer::ReceiveAckEventHandler ^AcknowledgeHttp = gcnew TechnilogHttpServer::ReceiveAckEventHandler(&AcknowledgeReceiveCallback);
			ServHttp->AckReceived::add(AcknowledgeHttp);
			TechnilogHttpServer::LogEventHandler ^logHttp = gcnew TechnilogHttpServer::LogEventHandler(&Logreceive);
			ServHttp->Logged::add(logHttp);	
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Start Http Server" );
			ServHttp->Start();
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Http Server %s" ) % ((ServHttp->IsListening()) ? "Listening":"Not Listening");
			do{
				Interface::DOWNLINK_INFO info;
				while(Interface::global().GetDownLinks(&info))
				{
					System::String ^data = gcnew System::String(info.data.c_str());
					ServHttp->DownlinkResponse(info.ctx,info.Http,data);
				}
				Sleep(100);
			}while(!m_stopChannelProcessing && ServHttp->IsListening());
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Stop Http Server" );
			ServHttp->UpLinkReceived::remove(UplinkHttp); 
			delete UplinkHttp;
			ServHttp->BiDirReceived::remove(BiDirHttp);
			delete BiDirHttp;
			ServHttp->AckReceived::remove(AcknowledgeHttp);
			delete AcknowledgeHttp;
			ServHttp->Logged::remove(logHttp);
			delete logHttp;
			ServHttp->Stop();
			
		}while ( !m_stopChannelProcessing );
	}

	return 0;
}

#pragma unmanaged

//-----------------------------------------------------------------------------
// class EquipmentsInitializer
//-----------------------------------------------------------------------------
Interface::EquipmentsInitializer::EquipmentsInitializer(Equipments& equipments)
	: m_equipments(equipments)
{
}

Interface::EquipmentsInitializer::~EquipmentsInitializer()
{
	m_equipments.clear();
}

//-----------------------------------------------------------------------------
// class MiscInitializer
//-----------------------------------------------------------------------------
Interface::MiscInitializer::MiscInitializer(volatile DevIO::kit::Thread& miscProcessingThread)
	: m_MiscProcessingThread( miscProcessingThread )
	, m_stopMiscProcessing(false)
{
	m_MiscProcessingThread.start(this, &MiscInitializer::MiscProcessing);
}

Interface::MiscInitializer::~MiscInitializer()
{
	m_stopMiscProcessing = true;
	m_MiscProcessingThread.wait();
}

DWORD Interface::MiscInitializer::MiscProcessing(LPVOID unused)
{
	while (!Interface::global().isSetupDo())
		Sleep(1000);
	if(Interface::global().miscTimer())
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Start MiscProcessing" );
		unsigned long wait = Interface::global().miscTimer() * 1000 * 60;
		do{
			unsigned long wait2 = 0;
			Interface::global().eventManager.pushEvent( new EventMiscApi() );	
			do {
				wait2 += 1000;
				Sleep(1000);
			} while( !m_stopMiscProcessing && (wait2 < wait));
		}while ( !m_stopMiscProcessing );
		DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Stop MiscProcessing" );
	}
	return 0;
}

bool Interface::PrepareDecode(json_spirit::mObject& obj, DevIO::IoT::IDecoder *pDecoder, DevIO::IoT::CommonMsg & commonMsg)
{
	// Type && Payload_cleartext && Time
	json_spirit::mObject::iterator it2 = obj.find("data");
	json_spirit::mObject::iterator it3 = obj.find("time");
	if (it2 != obj.end() && it3 != obj.end())
	{
		std::string payload_cleartext = it2->second.get_str();
		time_t timestamp = static_cast<time_t>((it3->second.get_int64())/1000);

		//LinkQuality
		json_spirit::mObject::iterator it = obj.find("lqi");
		if (it != obj.end() && it->second.type() == json_spirit::int_type && !it->second.is_null())
		{
			DevIO::IoT::IDecoder::LinkQuality lnkQuality = (DevIO::IoT::IDecoder::LinkQuality) it->second.get_int();	
			commonMsg.setLinkQuality(lnkQuality,static_cast<unsigned long>(timestamp));		
		}
		//seqNumber
		json_spirit::mObject::iterator it4 = obj.find("seqNumber");
		if (it4 != obj.end() && it4->second.type() == json_spirit::int_type && !it4->second.is_null())
		{
			int seqNumber =  it4->second.get_int();	
			commonMsg.setSeqNumber(seqNumber,static_cast<unsigned long>(timestamp));		
		}
		//rssi
		json_spirit::mObject::iterator it5 = obj.find("rssi");
		if (it5 != obj.end() && it5->second.type() == json_spirit::real_type && !it5->second.is_null())
		{	
			commonMsg.setRssi(it5->second.get_real(),static_cast<unsigned long>(timestamp));		
		}
		//snr
		json_spirit::mObject::iterator it6 = obj.find("snr");
		if (it6 != obj.end() && it6->second.type() == json_spirit::real_type && !it6->second.is_null())
		{
			commonMsg.setSnr(it6->second.get_real(),static_cast<unsigned long>(timestamp));		
		}
		//snr
		json_spirit::mObject::iterator it7 = obj.find("downlinkAllowed");
		if (it7 != obj.end() && it7->second.type() == json_spirit::str_type && !it7->second.is_null())
		{
			commonMsg.setDownlinkAllowed(it7->second.get_str(), static_cast<unsigned long>(DevIOTime::now().ulTimeT));
		}
		
		//Decode Data
		if(!pDecoder->DecodeOneMessage("uplink", payload_cleartext, timestamp, commonMsg))
			return false;

	}
	return true;
}

bool Interface::canStoreStates()
{
	return m_pDataBase != 0;
}

json_spirit::mValue Interface::retrieveStates(const std::string& deviceId)
{
	if (m_pDataBase == 0)
		return "";

	std::string value;
	m_pDataBase->ExecuteQueryStates(deviceId, value);
	json_spirit::mValue states;
	if (json_spirit::read_string(value, states))
		return states;
	else
		return value;
}

void Interface::storeStates(const std::string& deviceId, const json_spirit::mValue& states)
{
	if (m_pDataBase == 0)
		return;

	std::string value = json_spirit::write_string(states);
	m_pDataBase->UpdateStates(deviceId, value);
}

} }
