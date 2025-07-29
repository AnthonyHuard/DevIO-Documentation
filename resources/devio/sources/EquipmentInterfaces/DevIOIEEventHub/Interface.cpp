//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "EventConnect.h"
#include "EventIncomingCall.h"
#include "EventReadWriteData.h"
#include "EventReadHistorical.h"

namespace DevIO { namespace EventHubIE {

class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V1.0";
DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER"												},
	{ ParamIeName,						"-NAME"													},
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue	},
	{ ParamIeHisto,		        		"-H",				DevIOParameterDescription::NoValue	},
	{ ParamIePushPeriod,				"-PP",				DEVIO_PARAMETER_NUMBER(45) },
	{ ParamIeDeviceIdKey,				"-E",				"equipmentName" },
	{ ParamIeBlocIdKey,					"-B",				"blocName"	},
	{ ParamIeSensorIdKey,				"-D",				"dataName"	},
	{ ParamIeValueKey,					"-V",				"dataValue" },
	{ ParamIeStateKey,					"-S",				"dataState" },
	{ ParamIeTsmpKey,					"-T",				"timestamp"	},
	{ ParamIeConfigurationFile,		    "-CF",				"" },
	{ ParamIqConfigurationName,			"-CN",				"" },
	{ ParamLast }
};

Interface * DevIO::EventHubIE::Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_defaultMaxDay(0)
	, m_inactivityTimeout(0)
	, m_lastWriteTime(0)
	, m_bLog(false)
	, m_histo(false)
	, m_stopThreads(false)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2020 %s %s" ) % "EVENTHUB" % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		m_bLog  = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_histo = parameters[Interface::ParamIeHisto].in(argc, argv).isSet();
		parameters[Interface::ParamIePushPeriod].in(argc, argv).getValue(m_pushPeriod);
		parameters[Interface::ParamIeDeviceIdKey].in(argc, argv).getValue(m_deviceIdKey);
		parameters[Interface::ParamIeBlocIdKey].in(argc, argv).getValue(m_blocIdKey);
		parameters[Interface::ParamIeSensorIdKey].in(argc, argv).getValue(m_sensorIdKey);
		parameters[Interface::ParamIeValueKey].in(argc, argv).getValue(m_valueKey);
		parameters[Interface::ParamIeStateKey].in(argc, argv).getValue(m_stateKey);
		parameters[Interface::ParamIeTsmpKey].in(argc, argv).getValue(m_timestampKey);

		if (!parameters[Interface::ParamIeConfigurationFile].in(argc, argv).getValue(m_configurationFileName))
			throw InitError::create("Error: Configuration file name not found");
		
		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);
		m_thread.reset(new DevIO::kit::Thread);
		m_thread->start(this, &Interface::pushAllProperties);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		DevIOTimerInitializer timerInitializer( TRUE );
		EquipmentsInitializer equipmentsInitializer(equipments);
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

	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	m_pathBase = setupRequest->pszDataBase;
	m_configurationFilePath = (boost::format("%1%/%2%.json") % m_pathBase % m_configurationFileName).str();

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

void Interface::getConfiguration(json_spirit::mObject & configuration, eventHubConfiguration& eventHubConf)
{
	std::string eventHubsNamespace = "", sharedAccessKeyName = "", sharedAccessKey = "";
	std::string storageAccountName = "", storageAccountKey = "";
	json_spirit::mObject::iterator it = configuration.find("eventHubsNamespace");
	if (it == configuration.end() || it->second.type() != json_spirit::str_type)
		return;

	eventHubsNamespace = it->second.get_str();
	it = configuration.find("sharedAccessKeyName");
	if (it == configuration.end() || it->second.type() != json_spirit::str_type)
		return;

	sharedAccessKeyName = it->second.get_str();
	it = configuration.find("sharedAccessKey");
	if (it == configuration.end() || it->second.type() != json_spirit::str_type)
		return;

	sharedAccessKey = it->second.get_str();
	eventHubConf.eventHubConnectionString = (boost::format("Endpoint=sb://%1%.servicebus.windows.net/;SharedAccessKeyName=%2%;SharedAccessKey=%3%")
		% eventHubsNamespace
		% sharedAccessKeyName
		% sharedAccessKey).str();

	it = configuration.find("eventHubName");
	if (it == configuration.end() || it->second.type() != json_spirit::str_type)
		return;
	eventHubConf.eventHubName = it->second.get_str();
	it = configuration.find("storageAccountName");
	if (it == configuration.end() || it->second.type() != json_spirit::str_type)
		return;

	storageAccountName = it->second.get_str();
	it = configuration.find("storageAccountKey");
	if (it == configuration.end() || it->second.type() != json_spirit::str_type)
		return;

	storageAccountKey = it->second.get_str();
	eventHubConf.storageConnectionString = (boost::format("DefaultEndpointsProtocol=https;AccountName=%1%;AccountKey=%2%")
		% storageAccountName
		% storageAccountKey).str();

	it = configuration.find("storageContainerName");
	if (it == configuration.end() || it->second.type() != json_spirit::str_type)
		return;

	eventHubConf.storageContainerName = it->second.get_str();
	it = configuration.find("consumerGroup");
	if (it != configuration.end() && it->second.type() == json_spirit::str_type)
		eventHubConf.consumerGroup = it->second.get_str();
}

bool Interface::parseConfigurationFile(const std::string& configurationName, eventHubConfiguration& eventHubConf)
{
	json_spirit::mValue jsonConfiguration;
	std::ifstream ifile(m_configurationFilePath, std::ifstream::in);
	try 
	{
		json_spirit::read_stream_or_throw(ifile, jsonConfiguration);
	}
	catch (const std::exception& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n parseConfigurationFile: configuration file error %s")
			% e.what();
		return false;
	}
	
	if (jsonConfiguration.is_null())
		return false;

	if (jsonConfiguration.type() != json_spirit::obj_type)
		return false;
	
	json_spirit::mObject obj = jsonConfiguration.get_obj();
	//Get the configuration of <configurationName>
	json_spirit::mObject::iterator it = obj.find(configurationName);
	if (it == obj.end() || it->second.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n parseConfigurationFile: configuration name %s not found")
			% configurationName;
		return false;
	}

	getConfiguration(it->second.get_obj(), eventHubConf);
	return true;
}

bool Interface::eventProcessorHostInit(const std::string& configurationName)
{
	eventHubConfiguration eventHubConf;
	if (!parseConfigurationFile(configurationName, eventHubConf))
		return false;
		
	// Enregistrement de l'hôte du processeur d'événements 
	// Réception des événements sur toutes les partitions du groupe de consommateurs
	EventProcessorHost^ eventProcessorHost = gcnew EventProcessorHost(
		gcnew String(eventHubConf.eventHubName.c_str()),
		eventHubConf.consumerGroup.empty() ? PartitionReceiver::DefaultConsumerGroupName : gcnew String(eventHubConf.consumerGroup.c_str()),
		gcnew String(eventHubConf.eventHubConnectionString.c_str()),
		gcnew String(eventHubConf.storageConnectionString.c_str()),
		gcnew String(eventHubConf.storageContainerName.c_str()));

	String^ configuration = gcnew String(configurationName.c_str());
	if (global().eventProcessorHostDictionary()->ContainsKey(configuration))
		global().eventProcessorHostDictionary()->Remove(configuration);

	global().eventProcessorHostDictionary()->Add(configuration, eventProcessorHost);
	return true;
}

void Interface::queueDelayedWrite(Event::Ptr evnt)
{
	DevIOScopedLock sl(m_delayedWriteMutex);
	m_delayedWrite.push(evnt);
}

bool Interface::executeDelayedWrites()
{
	bool ret = false;
	EventQueue delayedWrite;
	{
		DevIOScopedLock sl(m_delayedWriteMutex);
		std::swap(m_delayedWrite, delayedWrite);
	}
	ret = !delayedWrite.empty();
	while (!delayedWrite.empty())
	{
		Event::Ptr evnt = delayedWrite.front();
		evnt->process();
		delayedWrite.pop();
	}
	return ret;
}

DWORD Interface::pushAllProperties(LPVOID unused)
{
	while (!m_stopThreads)
	{
		bool hasMessages = executeDelayedWrites();
		if (hasMessages)
		{
			Equipment::AllBlocList allBlocList;
			Equipment::getAllBlocList(allBlocList); // Récupérer la liste
			for (Equipment::AllBlocList::iterator it = allBlocList.begin(); it != allBlocList.end(); ++it)
			{
				Equipment::BlocList& blocListe = it->second;
				for (Equipment::BlocList::iterator it2 = blocListe.begin(); it2 != blocListe.end(); ++it2)
				{
					Equipment::BlocPtr bloc = it2->second;
					if (bloc.get() == 0 || bloc->request.get() == 0 || bloc->request->usNumberOfData == 0)
						continue;

					//UNSOLLICITED_READ BLOC
					Equipment::readBloc(bloc);
				}
			}

			Equipment::getAllBlocList(allBlocList); // La remettre à sa place
			if (!allBlocList.empty())
			{
				/** problem **/
			}
		}

		Sleep(m_pushPeriod);
	}
	return 0;
}
//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2020 EVENTHUB %s" ) % m_szVersion;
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
} }
