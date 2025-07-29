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
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "EventConnect.h"
#include "EventReadWriteData.h"
#include "EventReadHistorical.h"
#include "EventDiscovery.h"
#include "EventCallBack.h"
#include "JSON.h"

namespace DevIO { namespace ObjeniousIE {

class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER"													},
	{ ParamIeName,						"-NAME"														},
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,		DevIOParameterDescription::NoValue	},
	{ ParamIeIhdc,						"-IHDC",				DevIOParameterDescription::NoValue	},
	{ ParamIeBaseUrl,					"-BASEURL",				"https://api.objenious.com/v1/"		},
	{ ParamIeListenUrl,					"-LISTEN",				""									},
	{ ParamIeApiKey,					"-APIKEY"													},
	{ ParamIeVerbose,					"-VERBOSE",				DevIOParameterDescription::NoValue	},
	{ ParamIEPayLoad,					"-PL",					DevIOParameterDescription::NoValue },
	{ ParamIeEqInactivityTimeout,		"-IT",					DEVIO_PARAMETER_NUMBER(0)			},
	{ ParamIeMaxDay,					"-MAXD",				DEVIO_PARAMETER_NUMBER(0)			},
	{ ParamIeMaxRecordDay,				"-MAXR",				DEVIO_PARAMETER_NUMBER(0)			},
	{ ParamEqType,						"-ETYPE"													},	// type d'équipement objenious
	{ ParamIeEqLimit,					"-LIMIT"													},	// limit  des échantillons reçus par requete
	{ ParamEqPort,						"-PORT",				DEVIO_PARAMETER_NUMBER(2)			},  // Port utile pour le downink des sondes LoRa
	{ ParamEqFr,						"-FR",					DevIOParameterDescription::NoValue	},	// description en français 
	{ ParamIeProxy,						"-PROXY",			""									},
	// Dernier paramètre
	{ ParamLast }
};

Interface * DevIO::ObjeniousIE::Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_defaultMaxDay(0)
	, m_defaultMaxRecordDay(0)
	, m_itemsLimit(100)
	, m_bLog(false)
	, m_Ihdc(false)
	, m_verbose(false)
	, m_payLoad(false)
	, m_stopChannelProcessing(false)
	, decoderFactory("objenious")
	, encoderFactory("objenious")
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2017 %s %s" ) % ( "OBJENIOUS" ) % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		m_bLog  = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_verbose  = parameters[Interface::ParamIeVerbose].in(argc, argv).isSet();
		m_payLoad = parameters[Interface::ParamIEPayLoad].in(argc, argv).isSet();

		if( !parameters[ Interface::ParamIeApiKey].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_apiKey))   ||
			!parameters[ Interface::ParamIeBaseUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_baseUrl)) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters Host/ApiKey");
			throw InitError::create("Error: Bad parameters Host/ApiKey");
		}
		
		parameters[ Interface::ParamIeEqInactivityTimeout ].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[Interface::ParamIeMaxDay].in(argc, argv).getValue(m_defaultMaxDay);
		parameters[Interface::ParamIeMaxRecordDay].in(argc, argv).getValue(m_defaultMaxRecordDay);
		parameters[ Interface::ParamIeListenUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_backUrl));
		parameters[ ParamIeProxy ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_proxy));

		USHORT limit = 0;
		if(parameters[Interface::ParamIeEqLimit].in(argc, argv).getValue(limit))
			m_itemsLimit = limit;
		
		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

		DevIOTimerInitializer timerInitializer( TRUE );
		std::auto_ptr<HttpClient> pHttpClient(new HttpClient(m_baseUrl, m_apiKey));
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

//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2017 OBJENIOUS %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}
//-----------------------------------------------------------------------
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

#pragma managed
using namespace System;	//FOR ETRE GOOD

#pragma warning( push )
#pragma warning( disable: 4477 )

void JsonReceiveCallback(System::Object ^sender, ObjeniousHttpServer::JSONDataargs ^arg)
{
	try{
		unsigned long ctx = arg->currentReceive;
		boost::shared_ptr<char> Data( new char[arg->data->Length+1] );
		sprintf(Data.get(),"%s",arg->data);
		boost::shared_ptr<char> Model( new char[arg->model->Length+1] );
		sprintf(Model.get(),"%s",arg->model);
	
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN,"\nJsonReceiveCallback Ctx[%d] model[%s] data:\n%s ") % ctx % Model.get() % Data.get();	
		std::string data(Data.get());
		std::string model(Model.get());
		PushUnsolJsonData(ctx,data,model);
	}
	catch(...)
	{

	}
}
#pragma warning( pop )
void Logreceive(System::Object ^sender, ObjeniousHttpServer::Log ^arg)
{
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n%s",arg->info);	
}

DWORD Interface::ChannelInitializer::channelProcessing(LPVOID unused)
{
	std::string url = Interface::global().backUrl();
	if(url != "")
	{
		do{
			ObjeniousHttpServer::SimpleHTTPServer ^ ServHttp = gcnew ObjeniousHttpServer::SimpleHTTPServer(gcnew System::String(url.c_str()));
			ObjeniousHttpServer::ReceiveJSONEventHandler ^receivehttp = gcnew ObjeniousHttpServer::ReceiveJSONEventHandler(&JsonReceiveCallback);
			ServHttp->JSONReceived::add(receivehttp);
			ObjeniousHttpServer::LogEventHandler ^loghttp = gcnew ObjeniousHttpServer::LogEventHandler(&Logreceive);
			ServHttp->Logged::add(loghttp);	
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Start Http Server" );
			ServHttp->Start();
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Http Server %s" ) % ((ServHttp->IsListening()) ? "Listening":"Not Listening");
			do{
				Sleep(100);
			}while(!m_stopChannelProcessing && ServHttp->IsListening());
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n Stop Http Server" );
			ServHttp->JSONReceived::remove(receivehttp); 
			delete receivehttp;
			ServHttp->Logged::remove(loghttp);
			delete loghttp;
			ServHttp->Stop();
			
		}while ( !m_stopChannelProcessing );
	}

	return 0;
}

#pragma unmanaged

bool Interface::PrepareDecode(json_spirit::mObject& obj,DevIO::IoT::IDecoder *pDecoder,DevIO::IoT::CommonMsg & commonMsg)
{
	if(pDecoder->getmodel()!= MODEL_GENERIQUE)
	{
		// Type && Payload_cleartext && Time
		json_spirit::mObject::iterator it = obj.find("type");
		json_spirit::mObject::iterator it2 = obj.find("payload_cleartext");
		json_spirit::mObject::iterator it3 = obj.find("timestamp");

		if (it != obj.end() && it2 != obj.end() && it3 != obj.end())
		{
			std::string type = it->second.get_str();
			std::string payload_cleartext = it2->second.get_str();
			time_t timestamp = DevIO::IoT::DecodeTools::getTimeStampInDateTime(it3->second.get_str());
			//Decode Data
			if(!pDecoder->DecodeOneMessage(type,payload_cleartext,timestamp,commonMsg))
				return false;
		}
		return true;
	}
	else
	{
		// Type && Payload[Data] && Time 
		json_spirit::mObject::iterator it1 = obj.find("type");
		json_spirit::mObject::iterator it2 = obj.find("payload");
		json_spirit::mObject::iterator it3 = obj.find("timestamp");

		if (it1 != obj.end() && it2 != obj.end() && it3 != obj.end())
		{
			std::string type = it1->second.get_str();
			time_t timestamp = DevIO::IoT::DecodeTools::getTimeStampInDateTime(it3->second.get_str());
			json_spirit::mObject payload_decoder;
			json_spirit::mArray dataArray = it2->second.get_array();
			json_spirit::mObject::iterator it = dataArray[0].get_obj().find("data");
			if (it != dataArray[0].get_obj().end())
				payload_decoder = it->second.get_obj();
			else 
				return false;
			std::string strPayload_decoder = json_spirit::write_string( (const json_spirit::mValue &) payload_decoder );
		
			//Decode Data
			if(!pDecoder->DecodeOneMessage("uplink",strPayload_decoder,timestamp,commonMsg))
				return false;
		}
		return true;
	}
}
}}
