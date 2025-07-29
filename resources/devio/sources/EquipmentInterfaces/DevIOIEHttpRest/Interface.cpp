//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "EventConnect.h"
#include "EventReadHistorical.h"
#include "EventReadWriteData.h"
#include "EventCallBacks.h"

using namespace System;	//FOR ETRE GOOD


namespace DevIO { namespace GeneriqueIE {

class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER"},
	{ ParamIeName,						"-NAME"  },
	{ ParamIeListen,					"-LISTEN",			""									},
	{ ParamIeBackUrl,					"-BACKURL",			""									},
	{ ParamIeVerbose,					"-VERBOSE",			DevIOParameterDescription::NoValue	},
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue	},
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue	},
	{ ParamIeEqInactivityTimeout,		"-IT",				DEVIO_PARAMETER_NUMBER( 60 )		},
	{ ParamIeProxy,						"-PROXY",			""									},
	{ ParamIeDeviceIdKey,				"-E",				"deviceId"							},
	{ ParamIeSensorIdKey,				"-D",				"stateId"							},
	{ ParamIeValueKey,					"-V",				"value"								},
	{ ParamIeTsmpKey,					"-T",				"updateTime"						},
	{ ParamIeMode,						"-MODE",			""									},
	{ ParamIeBaseUrl,					"-BASEURL",			"https://apigamtest.groupe-atlantic.com:8243/"},
	{ ParamIeAuthorization,				"-AUTH",			""									},
	{ ParamIeSecret,					"-SECRET",			""									},
	{ ParamIeNoIP,						"-NOIP",			DevIOParameterDescription::NoValue	},
	{ ParamEqCnxGetFile,				"-CNXGETFILE",		DevIOParameterDescription::NoValue	},
	{ ParamCached,						"-CACHED",			DevIOParameterDescription::NoValue	},
	{ ParamStringData,					"-STR",				DevIOParameterDescription::NoValue	},

	// Dernier paramètre
	{ ParamLast }
};

Interface * DevIO::GeneriqueIE::Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_bLog(false)
	, m_Ihdc(false)
	, m_verbose(false)
	, m_noIp(false)
	, m_stopChannelProcessing( false )
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2017 %s %s" ) % ( "NULL" ) % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		parameters[ Interface::ParamIeDeviceIdKey ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_deviceIdKey));
		parameters[ Interface::ParamIeSensorIdKey ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_sensorIdKey));
		parameters[ Interface::ParamIeValueKey ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_valueKey));
		if (m_deviceIdKey.empty() || m_sensorIdKey.empty() || m_valueKey.empty())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters deviceId Key/sensorId Key/value Key");
			throw InitError::create("Error: Bad parameters deviceId Key/sensorId Key/value Key");
		}

		parameters[ Interface::ParamIeListen ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_listen));
		parameters[ Interface::ParamIeBackUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_backUrl));
		parameters[ Interface::ParamIeEqInactivityTimeout ].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[ Interface::ParamIeProxy ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_Proxy));
		parameters[ Interface::ParamIeTsmpKey ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_tsmpKey));
		parameters[ Interface::ParamIeMode ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_mode));

		if (_stricmp (m_mode.c_str(),"ATLANTIC") == 0 || _stricmp (m_mode.c_str(),"ATLANTICV2") == 0)
		{
			parameters[ Interface::ParamIeBaseUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_baseUrl));
			parameters[ Interface::ParamIeAuthorization ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_authorizationFile));
			parameters[ Interface::ParamIeSecret ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_secret));
			m_noIp  = parameters[Interface::ParamIeNoIP].in(argc, argv).isSet();
		}

		m_bLog  = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_verbose  = parameters[Interface::ParamIeVerbose].in(argc, argv).isSet();
	
		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		DevIOTimerInitializer timerInitializer( TRUE );
		std::auto_ptr<HttpClient> pHttpClient(new HttpClient());
		m_pHttpClient = pHttpClient.get();
		EquipmentsInitializer equipmentsInitializer(equipments);
		EventManagerStarter eventManagerStarter(eventManager);
		ChannelInitializer channelInitialize(m_channelProcessingThread);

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

	if (_stricmp (m_mode.c_str(),"ATLANTIC") == 0 || _stricmp (m_mode.c_str(),"ATLANTICV2") == 0)
	{
		//Initialisation de l'autorisation Atlantic(pour les connexions sortantes).
		AtlanticAuthorization();
		//Initialisation de la liste des strings Atlantic.
		AtlanticString();
	}

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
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

std::string Interface::findAtlanticStringByIndex(int index)
{
	try
	{
		std::string str = m_AtlanticStrList.at(index);
		return str;
	}
	catch (const std::out_of_range & ex)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n index(%d) out_of_range(%s)")
			% index
			% ex.what();
	}

	return "";
}

int Interface::findAtlanticString(const std::string& str)
{
	stringVector::iterator it = std::find(m_AtlanticStrList.begin(), m_AtlanticStrList.end(), str);
	if (it != m_AtlanticStrList.end()) //Récupération de l'index de l'élément de l'itérateur.
		return std::distance(m_AtlanticStrList.begin(), it);
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n string(%s) not found in Atlantic string file")
			% str;
	
	return -1;
}

void Interface::AtlanticString()
{
	std::string fileName = Interface::global().dataBasePath() + "\\AtlanticString.ini";
	std::ifstream atlanticStringFile(fileName);
	if (!atlanticStringFile.is_open()) {
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Cannot open Atlantic string file %s") 
			% fileName;
		return;
	}
	
	std::string line;
	while (getline(atlanticStringFile, line)) 
	{
		if(line.size())
			m_AtlanticStrList.push_back(line);
	}

	atlanticStringFile.close();
}

void Interface::AtlanticAuthorization()
{
	std::string fileName = Interface::global().dataBasePath() + "\\" + m_authorizationFile + ".ini";
	std::ifstream atlanticAuthFile(fileName);
	if (!atlanticAuthFile.is_open()) {
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Cannot open Atlantic Authorization file %s") 
			% fileName;
		return;
	}
	
	std::string line;
	if (getline(atlanticAuthFile, line) && line.size()) 
		m_authorization = line;

	atlanticAuthFile.close();
}
//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2017 %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}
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

volatile DevIOMutex & Interface::mutex() volatile
{
	return m_Mutex;
}

void Interface::SetHttpResponse(unsigned int ctx,unsigned int Http)
{
	Interface::RESPONSE_INFO info;
	info.ctx = ctx;
	info.Http = Http;
	Interface::Locked selfLocked(this);
	selfLocked->m_ResponseInfoList.push_back( info );
}
bool Interface::GetHttpResponse(RESPONSE_INFO *info)
{
	Interface::Locked selfLocked(this);
	if(!selfLocked->m_ResponseInfoList.empty() )
	{
		*info = selfLocked->m_ResponseInfoList.front();
		selfLocked->m_ResponseInfoList.pop_front();
		return true;
	}
	return false;
}


#pragma managed
using namespace System;
bool ServiceCallbackReceiveCallback(System::Object ^sender, RestHttpServer::RestDataArgs ^arg) 
{
	char *Data=0;
	char *Device=0;
	unsigned long ctx;
	bool ret=true;
	try{
		ctx = arg->currentReceive;
		Data = new char[arg->data->Length+1];
		sprintf(Data,"%s",arg->data);
		std::string data(Data);
		Device = new char[arg->deviceId->Length+1];
		sprintf(Device,"%s",arg->deviceId);
		std::string device(Device);
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\n Service Callback Ctx[%d] deviceId:%s data:\n%s ") % ctx % Device % Data;	
		Interface::global().eventManager.pushEvent( new EventServiceCallback(ctx, data, device ) );
	}
	catch(...)
	{
		arg->httpStatus = 400;
		ret=false;
	}
	if(Data)
		delete Data;
	if(Device)
		delete Device;
	return ret;
}

bool AtlanticSecret(unsigned long& ctx, const std::string& secret, unsigned int& ip) 
{
	std::string secretFileName = Interface::global().dataBasePath() + "\\" + Interface::global().secret() + ".txt";
	std::ifstream secretFile(secretFileName);
	if (!secretFile.is_open()) {
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Data Callback Ctx[%d] cannot open secret file %s") 
			% ctx
			% secretFileName;
		return false;
	}
	
	bool found = false;
	std::string line;
	while (getline(secretFile, line)) 
	{
		if(!Interface::global().noIp())
		{
			const boost::regex itemInfoFilter("(.+)\t(\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+)\\/([0-9]+)");
			const boost::regex itemInfoFilter1("(.+)\t(\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+)");
			boost::smatch what;
			if (boost::regex_search(line, what, itemInfoFilter))
			{
				// Format de l'adresse ip dans le fichier de secret : Adresse IP/CIDR
				unsigned int uNetwork_Address = atoi( what[2].str().c_str()) << 24;
							uNetwork_Address |= atoi( what[3].str().c_str()) << 16;
							uNetwork_Address |= atoi( what[4].str().c_str()) << 8;
							uNetwork_Address |= atoi( what[5].str().c_str());

				int cidr = atoi( what[6].str().c_str());
				if (cidr < 0 || cidr > 32) {
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Data Callback Ctx[%d] CIDR out of range %d") % ctx %cidr;
					return false;
				}

				// Création du masque réseau
				// Vérifiez si ip est à l'intérieur de ipAddress/cidr (ip & masque == network_Address)
				int mask = (-1) << (32 - cidr);
				if((_stricmp (secret.c_str(),what[1].str().c_str()) == 0) && ((ip & mask) == uNetwork_Address))
				{
					found = true;
					break;
				}
			}
			else if(boost::regex_search(line, what, itemInfoFilter1))
			{
				// Format de l'adresse ip dans le fichier de secret : Adresse IP
				unsigned int uIP_Address = atoi( what[2].str().c_str()) << 24;
							uIP_Address |= atoi( what[3].str().c_str()) << 16;
							uIP_Address |= atoi( what[4].str().c_str()) << 8;
							uIP_Address |= atoi( what[5].str().c_str());

				if((_stricmp (secret.c_str(), what[1].str().c_str()) == 0) && (ip == uIP_Address))
				{
					found = true;
					break;
				}
			}
		}
		else
		{
			const boost::regex itemInfoFilter("(.+)");
			boost::smatch what;
			if (boost::regex_search(line, what, itemInfoFilter) && (_stricmp (secret.c_str(), what[1].str().c_str()) == 0))
			{
				found = true;
				break;
			}
		}
	}

	secretFile.close();
	if(!found)
	{
		if(!Interface::global().noIp())
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Data Callback Ctx[%d] The header secret or ip address not found in secret file") % ctx;
		else
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n Data Callback Ctx[%d] The header secret not found in secret file") % ctx;
		return false;
	}

	return true;
}
bool FileReceiveCallback(System::Object ^sender, RestHttpServer::RestDataArgs ^arg) 
{
	char *Data=0;
	char *Device=0;
	unsigned long ctx;
	bool ret = true;
	try{
		ctx = arg->currentReceive;
		Device = new char[arg->deviceId->Length+1];
		sprintf(Device,"%s",arg->deviceId);
		std::string device(Device);

		bool atlantic = false;
		if(_stricmp (Interface::global().mode().c_str(),"ATLANTIC") == 0)
			atlantic = true;

		bool atlanticv2 = false;
		if(_stricmp (Interface::global().mode().c_str(),"ATLANTICV2") == 0)
			atlanticv2 = true;

		if(atlantic || atlanticv2)
		{	
			std::auto_ptr<char> Secret(new char[arg->secret->Length+1]);
			sprintf(Secret.get(),"%s",arg->secret);
			std::string s_secret(Secret.get());

			unsigned int uip = arg->ip;
			if(!AtlanticSecret(ctx, s_secret, uip)) // Verify the validity of x-DevIO-Secret& ip adresse(Read the secret file line by line)
			{
				arg->httpStatus = 400;

				if(Device)
					delete Device;
			
				return false;
			}

			Data = new char[arg->data->Length+1];
			sprintf(Data,"%s",arg->data);
			std::string data(Data);
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\n Data Callback Ctx[%d] data:\n%s ") % ctx % data;

			if(atlantic)
				Interface::global().eventManager.pushEvent( new EventDataCallback(ctx, data, device ) );
			else
				Interface::global().eventManager.pushEvent( new EventHistoricalCallback(ctx, data, device ) );
		}
		else if(arg->contentType->StartsWith("application/json"))
		{
			Data = new char[arg->data->Length+1];
			sprintf(Data,"%s",arg->data);
			std::string data(Data);
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\n Data Callback Ctx[%d] data:\n%s ") % ctx % data;
			Interface::global().eventManager.pushEvent( new EventDataCallback(ctx, data, device ) );
		}
		else
		{
			try
			{
				array<System::Byte> ^base64EncodedBytes = Convert::FromBase64String(arg->data);
				System::String ^decodedata = System::Text::Encoding::UTF8->GetString(base64EncodedBytes);
				Data = new char[decodedata->Length+1];
				sprintf(Data,"%s",decodedata);
				std::string data(Data);
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\n File Callback Ctx[%d] deviceId:%s data:\n%s ") % ctx % Device % data;
				Interface::global().eventManager.pushEvent( new EventFileCallback(ctx, data, device ) );
			}
			catch(...)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n File Callback Ctx[%d] deviceId:%s file not encoded in base64 ") % ctx % Device;
				arg->httpStatus = 400;
				ret = false;
			}	
		}
	}
	catch(...)
	{
		arg->httpStatus = 400;
		ret = false;
	}

	if(Data)
		delete Data;
	if(Device)
		delete Device;
	return ret;
}
void Logreceive(System::Object ^sender, RestHttpServer::Log ^arg) 
{
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n%s",arg->info);	
}
DWORD Interface::ChannelInitializer::channelProcessing(LPVOID unused)
{
	std::string url = Interface::global().listenUrl();
	std::string mode = Interface::global().mode();
	bool noIp = Interface::global().noIp();
	if(url != "")
	{
		do{
			RestHttpServer::SimpleHTTPServer ^ ServHttp = gcnew RestHttpServer::SimpleHTTPServer(gcnew System::String(url.c_str()), gcnew System::String(mode.c_str()), noIp);
			RestHttpServer::ReceiveServiceCallbackEventHandler ^ServiceCallbackHttp = gcnew RestHttpServer::ReceiveServiceCallbackEventHandler(&ServiceCallbackReceiveCallback);
			ServHttp->ServiceCallbackReceived::add(ServiceCallbackHttp);
			RestHttpServer::ReceiveFileEventHandler ^FileHttp = gcnew RestHttpServer::ReceiveFileEventHandler(&FileReceiveCallback);
			ServHttp->FileReceived::add(FileHttp);
			RestHttpServer::LogEventHandler ^logHttp = gcnew RestHttpServer::LogEventHandler(&Logreceive);
			ServHttp->Logged::add(logHttp);	
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Start Http Server" );
			ServHttp->Start();
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Http Server %s" ) % ((ServHttp->IsListening()) ? "Listening":"Not Listening");
			do
			{
				Interface::RESPONSE_INFO info;
				while(Interface::global().GetHttpResponse(&info))
				{
					ServHttp->UnsollResponse(info.ctx,info.Http);
				}
				Sleep(100);
			}while(!m_stopChannelProcessing && ServHttp->IsListening());
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Stop Http Server" );
			ServHttp->ServiceCallbackReceived::remove(ServiceCallbackHttp); 
			delete ServiceCallbackHttp;
			ServHttp->FileReceived::remove(FileHttp);
			delete FileHttp;
			ServHttp->Logged::remove(logHttp);
			delete logHttp;
			ServHttp->Stop();
			
		}while ( !m_stopChannelProcessing );
	}
	return 0;
}
#pragma unmanaged


}}
