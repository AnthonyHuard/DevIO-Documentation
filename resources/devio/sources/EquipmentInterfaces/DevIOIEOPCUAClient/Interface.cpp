//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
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
#include "EventReadWriteFile.h"
#include "EventCallbacks.h"

#include <ServRegistry.h>

#ifdef StartService
// StartService defini en StartServiceA ou StartServiceW dans windows.h !!!!
#	undef StartService
#endif

using namespace System::Collections::Generic;
using namespace System::IO;

namespace DevIO { namespace OPCUAClientIE {

const std::set<std::string> Interface::m_addressSeparator = boost::assign::list_of<std::string>(".");
class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V1.0";
DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER"			},
	{ ParamIeName,						"-NAME"				},
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue },
	{ ParamIeServerOPC,					"-SERVEROPC"		},
	{ ParamIeUseSecurity,				"-SEC",				DevIOParameterDescription::NoValue	},
	{ ParamIeAddressID,					"-AID",				DevIOParameterDescription::NoValue	},
	{ ParamIeProperties,				"-DP",				DevIOParameterDescription::NoValue	},
	{ ParamIeEvents,					"-DE",				DevIOParameterDescription::NoValue	},
	{ ParamIeMethods,					"-DM",				DevIOParameterDescription::NoValue	},
	{ ParamIePublishInterval,			"-PI",				DEVIO_PARAMETER_NUMBER(1000)		},
	{ ParamIeInactivityTimeout,			"-IT",				DEVIO_PARAMETER_NUMBER(0)			},
	{ ParamIeSeparator,					"-SEP",				"."									},
	{ ParamIePushPeriod,				"-PP",				DEVIO_PARAMETER_NUMBER(45)			},
	{ ParamIeAbsolutePath,				"-APATH",			""									},
	{ ParamIeMaxDay,					"-MAXD",			DEVIO_PARAMETER_NUMBER(30)			},
	{ ParamIeMaxReturned,				"-MR",				DEVIO_PARAMETER_NUMBER(10100)		},
	{ ParamIeTraceMask,					"-TM",				DEVIO_PARAMETER_NUMBER(1)			},
	{ ParamIeCheckDomain,				"-CD",				DevIOParameterDescription::NoValue	},
	{ ParamIeAcceptUntrusted,			"-AU",				DevIOParameterDescription::NoValue	},
	{ ParamIeEqNamespaceIndex,			"-NINDEX",			"2" },
	{ ParamIeEqNodeID,					"-NID",				DevIOParameterDescription::NoValue	},
	{ ParamIeCloseSession,				"-CS",				DevIOParameterDescription::NoValue	},
	{ ParamIeDiscoverTimeout,			"-DT",				DEVIO_PARAMETER_NUMBER(15000)		},
	{ ParamIeEqQueueSize,				"-QS",				DEVIO_PARAMETER_NUMBER(0)			},
	{ ParamIeCertStorePath,				"-SPATH",			"" },
	{ ParamIeEqRead,					"-READ",			DevIOParameterDescription::NoValue	},
	{ ParamEqURLDirectory,				"-UD",				"" },
	{ ParamEqReverseConnect,			"-R",				DevIOParameterDescription::NoValue  },
	{ ParamEqGetReverseConnectEndpoint,	"-RE",				DevIOParameterDescription::NoValue  },
	{ ParamEqBranch,					"-B",				"" },
	{ ParamEqProtocol,					"-P",				"" },
	{ ParamEqSecurityMode,				"-SM",				"None_1"},
	{ ParamEqSecurityPolicy,			"-SP",				"None"	},
	{ ParamEqServerCertificate,			"-SC",				"" },
	{ ParamEqCertStoreW,				"-SW",				DevIOParameterDescription::NoValue	},
	{ ParamEqCurrentUser,				"-CU",				DevIOParameterDescription::NoValue	},
	{ ParamMethod,						"-M",				DevIOParameterDescription::NoValue	},
	{ ParamEvent,						"-EVT",				DevIOParameterDescription::NoValue	},
	{ ParamFileMethodIndex,				"-FMI",				"0"	},
	{ ParamLast }
};

Interface * DevIO::OPCUAClientIE::Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters(sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription)
	, m_defaultTimeout(5000)
	, m_defaultMaxRetry(3)
	, m_defaultMaxDay(0)
	, m_maxReturned(100)
	, m_bLog(false)
	, m_useSecurity(false)
	, m_addressID(false)
	, m_nodeID(false)
	, m_stopChannelProcessing(false)
	, m_stopThreads(false)
	, m_discoverProperties(false)
	, m_discoverEvents(false)
	, m_discoverMethods(false)
	, m_closeSession(false)
	, m_certificateStore(false)
	, m_currentUser(false)
	, m_read(false)
	, m_ihdc(false)
{
}

void Interface::OpcTrace(System::Object^ sender, Opc::Ua::TraceEventArgs^ e)
{
	if ((e->TraceMask & Interface::global().m_traceMask) == 0)
		return;
	std::string msg = msclr::interop::marshal_as<std::string>(System::String::Format(e->Format, e->Arguments));
	DevIO::kit::ScreenMsg((e->TraceMask & Opc::Ua::Utils::TraceMasks::Error) != 0 ? DEVIO_SCR_RED : DEVIO_SCR_YELLOW, "\n%04.4X %s\n") % e->TraceMask % msg;
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	//while(true)
	//	Sleep(1000);

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "(c) TECHNILOG 1999-2023 %s %s") % "OPCUAClient" % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(m_szInternalName))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		if (!parameters[Interface::ParamIeServerOPC].in(argc, argv).getValue(m_szServerOPCUrl))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n OPCUA Server url not found");
			throw InitError::create("Error: OPCUA Server url not found");
		}

		m_ihdc = parameters[Interface::ParamIeIhdc].in(argc, argv).isSet();
		m_bLog = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_useSecurity = parameters[Interface::ParamIeUseSecurity].in(argc, argv).isSet();
		m_addressID = parameters[Interface::ParamIeAddressID].in(argc, argv).isSet();
		m_nodeID = parameters[Interface::ParamIeEqNodeID].in(argc, argv).isSet();
		m_discoverProperties = parameters[Interface::ParamIeProperties].in(argc, argv).isSet();
		m_discoverEvents = parameters[Interface::ParamIeEvents].in(argc, argv).isSet();
		m_discoverMethods = parameters[Interface::ParamIeMethods].in(argc, argv).isSet();
		m_checkDomain = parameters[Interface::ParamIeCheckDomain].in(argc, argv).isSet();
		m_acceptUntrusted = parameters[Interface::ParamIeAcceptUntrusted].in(argc, argv).isSet();
		m_closeSession = parameters[Interface::ParamIeCloseSession].in(argc, argv).isSet();
		m_read = parameters[Interface::ParamIeEqRead].in(argc, argv).isSet();
		parameters[Interface::ParamIePublishInterval].in(argc, argv).getValue(m_publishingInterval);
		parameters[Interface::ParamIeEqQueueSize].in(argc, argv).getValue(m_queueSize);
		parameters[Interface::ParamIeSeparator].in(argc, argv).getValue(m_separator);
		parameters[Interface::ParamIePushPeriod].in(argc, argv).getValue(m_pushPeriod);
		parameters[Interface::ParamIeAbsolutePath].in(argc, argv).getValue(m_absolutePath);
		parameters[Interface::ParamIeEqNamespaceIndex].in(argc, argv).getValue(m_namespaceIndex);
		parameters[Interface::ParamIeMaxDay].in(argc, argv).getValue(m_defaultMaxDay);
		parameters[Interface::ParamIeMaxReturned].in(argc, argv).getValue(m_maxReturned);
		parameters[Interface::ParamIeTraceMask].in(argc, argv).getValue(m_traceMask);
		parameters[Interface::ParamIeDiscoverTimeout].in(argc, argv).getValue(m_discoverTimeout);
		parameters[Interface::ParamIeCertStorePath].in(argc, argv).getValue(m_certStorePath);
		parameters[Interface::ParamIeInactivityTimeout].in(argc, argv).getValue(m_inactivityTimeout);

		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		m_delayedWriteThread.start(this, &Interface::pushAllProperties);
		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

		DevIOTimerInitializer timerInitializer(TRUE);
		EquipmentsInitializer equipmentsInitializer(equipments);
		EventManagerStarter eventManagerStarter(eventManager);
		e_DEVIO_Status usErreur;

		do
		{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur);

			if (usErreur == DEVIO_OK)
			{
				// on traite la demande.
				switch (request.rid())
				{
				case DEVIO_RID_INIT_INTERFACE_EQUIPMENT:
					// initialisation de l'interface equipement	
					setup(request);
					break;
				case DEVIO_RID_EQUIPMENT:
					// commande de connexion/déconnexion logique équipement
					connectOrDisconnect(request);
					break;
				case DEVIO_RID_READ:
				case DEVIO_RID_WRITE:
					// lecture/écriture de données
					eventManager.pushEvent(new EventReadWriteData(request));
					break;
				case DEVIO_RID_HISTORICAL:
					// lecture d'historique
					eventManager.pushEvent(new EventReadHistorical(request));
					break;
				case DEVIO_RID_DISCOVERY:
					// auto-découverte
					eventManager.pushEvent(new EventDiscovery(request));
					break;
				case DEVIO_RID_FILE:
					// lecture/écriture de fichier
					eventManager.pushEvent(new EventReadWriteFile(request));
					break;
				case DEVIO_RID_STOP:
					// arret de l'interface
					usErreur = DEVIO_WAIT_INIT;
					stopRequest = request;
					closeAll();
					break;

				default:
					// la demande est inconnue : on signale l'erreur dans le statut
					request->sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
				}

				if (request->sStatus.usEquipmentInterface != DEVIO_OK)
				{
					// arret de l'interface
					usErreur = DEVIO_WAIT_INIT;
				}
			}
		} while ((usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA));
	}
	catch (const ServNT::Error &e)
	{
		// en erreur de lancement !!
		std::cout << std::endl << " " << e << std::endl;
		Beep(1000, 1000);
		Sleep(5000);
	}
	catch (const std::exception &e)
	{
		std::cout << std::endl << " " << e.what() << std::endl;
		Beep(1000, 1000);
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

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	Utils::Tracing->TraceEventHandler += gcnew System::EventHandler<TraceEventArgs^>(&Interface::OpcTrace);

	m_applicationInstance = gcnew Opc::Ua::Configuration::ApplicationInstance();
	m_applicationInstance->ApplicationType = Opc::Ua::ApplicationType::Client;

	char environment[MAX_PATH + 50];
	memset(environment, 0, sizeof environment);
	//sprintf(environment, "DEVIO_PATH_BIN=%s", setupRequest->);
	//_putenv(environment); // Passer l'environnement a CreateProcess ne marche pas (Plante du serveur UA)
	sprintf(environment, "DEVIO_PATH_BASE=%s", setupRequest->pszDataBase);
	_putenv(environment); // Passer l'environnement a CreateProcess ne marche pas (Plante du serveur UA)

	ApplicationConfiguration^ configuration;
	if (!m_configFile.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Loading configuration from file <%s>") % m_configFile;
		configuration = m_applicationInstance->LoadApplicationConfiguration(msclr::interop::marshal_as<String^>(m_configFile), true)->Result;
	}
	else
	{
		std::string defaultConfigFilePath = std::string(setupRequest->pszDataBase) + "\\" + m_szInternalName + ".config.xml";
		if (File::Exists(msclr::interop::marshal_as<String^>(defaultConfigFilePath)))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Loading configuration from file <%s>") % defaultConfigFilePath;
			configuration = m_applicationInstance->LoadApplicationConfiguration(msclr::interop::marshal_as<String^>(defaultConfigFilePath), true)->Result;
			m_configFile = defaultConfigFilePath;
		}
		else
		{
			std::string binPath = ServNT::Registry::Key::HKLM
				.openSubKey("Software\\TECHNILOG\\DevIOParameters", KEY_QUERY_VALUE)
				.queryValueString("PATH_BIN");

			if (!binPath.empty() && *binPath.rbegin() != '\\')
			{
				binPath += '\\';
			}

			defaultConfigFilePath = binPath + "DevIOIEOPCUAClient.config.xml";
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Loading configuration from file <%s>") % defaultConfigFilePath;
			//m_applicationInstance->ConfigSectionName = gcnew String("DevIOIEOPCUAClient");
			configuration = m_applicationInstance->LoadApplicationConfiguration(msclr::interop::marshal_as<String^>(defaultConfigFilePath), true)->Result;
		}
	}
	m_applicationInstance->CheckApplicationInstanceCertificate(true, 0)->Wait();

	if (configuration->ClientConfiguration->ReverseConnect != nullptr)
	{
		reverseConnectManager = gcnew ReverseConnectManager();
		reverseConnectManager->StartService(m_applicationInstance->ApplicationConfiguration);
	}

	// Configuration
	configuration->CertificateValidator->CertificateValidation += gcnew CertificateValidationEventHandler(&Interface::certificateValidator_CertificateValidation);

	// Obtenir le certificat du serveur depuis TrustList
	// Le magasin Windows doit commencer avec LocalMachine, CurrentUser
	if (!m_certStorePath.empty())
		return;

	if (configuration->SecurityConfiguration->TrustedPeerCertificates == nullptr)
		return;

	String^ storePath = configuration->SecurityConfiguration->TrustedPeerCertificates->StorePath;
	if (storePath->StartsWith("LocalMachine"))
		m_certificateStore = true;
	else if (storePath->StartsWith("CurrentUser"))
	{
		m_certificateStore = true;
		m_currentUser = true;
	}
	else
	{
		m_certStorePath = msclr::interop::marshal_as<std::string>(storePath);
		m_certStorePath += "\\certs";
	}
		
}

void Interface::connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	if (connectRequest->usNumberOfEquipment != 1)
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	switch (connectRequest->sIoCtrl.usClass)
	{
	case DEVIO_CNX:
	{
		eventManager.pushEvent(new EventConnect(connectRequest));
		break;
	}

	case DEVIO_DISCNX:
	{
		eventManager.pushEvent(new EventDisconnect(connectRequest));
		break;
	}

	default:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");
		connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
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

Action::Result Interface::initializeClientServer(String ^serverUrl, IUserIdentity^ identity, bool reverse, bool getReverseEndpoint, std::string const& address, std::string const& callAddress, ULONG ulTimeOut)
{
	// Initialisation d'une session OPCUA client
	try
	{
		if (reverse)
		{
			System::Threading::Tasks::Task<ITransportWaitingConnection^>^ waitForConnectionTask = nullptr;
			waitForConnectionTask = reverseConnectManager->WaitForConnection(gcnew Uri(serverUrl), nullptr, (gcnew System::Threading::CancellationTokenSource(ulTimeOut))->Token);

			Interface::EquipmentCallback^ cb = gcnew Interface::EquipmentCallback(getReverseEndpoint, address, callAddress);
			waitForConnectionTask->ContinueWith(gcnew System::Action<Threading::Tasks::Task<ITransportWaitingConnection^>^>(cb, &Interface::EquipmentCallback::endWaitingForConnection));

			return Action::StillActive;
		}

		EndpointDescription^ selectedEndpoint = CoreClientUtils::SelectEndpoint(serverUrl, m_useSecurity, discoverTimeout());

		String^ equipmentAddress = gcnew String(address.c_str());
		Interface::global().sessionInit(serverUrl, identity, equipmentAddress, selectedEndpoint);
	}
	catch (ServiceResultException ^e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Error: Initializing an OPCUA client session(%s)")
			% msclr::interop::marshal_as<std::string>(e->ToString());
		return Action::Failed;
	}
	catch (Exception ^e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Error: Initializing an OPCUA client session(%s)")
			% msclr::interop::marshal_as<std::string>(e->ToString());
		return Action::Failed;
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Error: Initializing an OPCUA client session");
		return Action::Failed;
	}

	return Action::Completed;
}

void Interface::closeAll()
{
	for (auto it = global().sessionDictionary->GetEnumerator(); it.MoveNext();)
	{
		for (auto it1 = it.Current.Value->GetEnumerator(); it1.MoveNext();)
		{
			// close the session
			try

			{
				if (it1.Current.Value->session != nullptr && 
					it1.Current.Value->session->Connected)
				{
					it1.Current.Value->session->Close(1000);
				}		
			}
			catch (ObjectDisposedException^)
			{
			}	
		}
	}
}

void Interface::disconnectAll(ISession ^session)
{
	for (Equipments::iterator it = equipments.begin(); it != equipments.end(); ++it)
	{
		if (Object::Equals(it->second->session(), session))
			it->second->unsollicitedDisconnect();
	}

	// remove the session from the dictionary.
	for (auto it = global().sessionDictionary->GetEnumerator(); it.MoveNext();)
	{
		for (auto it1 = it.Current.Value->GetEnumerator(); it1.MoveNext();)
		{
			if (!Object::Equals(it1.Current.Value, session))
				continue;

			it.Current.Value->Remove(it1.Current.Key);
			return;
		}
	}
}

void Interface::sessionKeepAlive(ISession ^session, KeepAliveEventArgs ^e)
{
	if (ServiceResult::IsBad(e->Status))
	{
		// disconnect all equipments.
		disconnectAll(session);

		// close the session.
		try
		{
			session->Close(10000);
		}
		catch (ObjectDisposedException^)
		{
		}
		session = nullptr;
		return;
	}
}

void Interface::sessionKeepAliveEvent(ISession ^session, KeepAliveEventArgs ^e)
{
	try
	{
		// check for events from discarded sessions.
		if (!foundSession(session))
			return;

		global().sessionKeepAlive(session, e);
	}
	catch (Exception ^exception)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n %s")
			% msclr::interop::marshal_as<std::string>(exception->ToString());
	}
}

bool Interface::foundSession(ISession ^session)
{
	for (SessionDictionary::Enumerator it = global().sessionDictionary->GetEnumerator(); it.MoveNext();)
	{
		SessionIdentityMap^ value = (SessionIdentityMap^)it.Current.Value;
		for (SessionIdentityMap::Enumerator it2 = value->GetEnumerator(); it2.MoveNext();)
		{
			SessionData^ v2 = (SessionData^)it2.Current.Value;
			if (v2->session != nullptr && v2->session->Equals(session))
				return true;
		}
	}

	return false;
}

void Interface::certificateValidator_CertificateValidation(CertificateValidator ^sender, CertificateValidationEventArgs ^e)
{
	e->Accept = (e->Error->StatusCode == StatusCodes::BadCertificateUntrusted ? Interface::global().acceptUntrusted() : false);
}

void Interface::sessionInit(String^ serverUrl, IUserIdentity^ identity, String^ equipmentAddress, EndpointDescription^ selectedEndpoint, ITransportWaitingConnection^ connection)
{
	ApplicationConfiguration^ configuration = m_applicationInstance->ApplicationConfiguration;
	EndpointConfiguration^ endpointConfiguration = EndpointConfiguration::Create(configuration);
	ConfiguredEndpoint ^ endpoint = gcnew ConfiguredEndpoint(nullptr, selectedEndpoint, endpointConfiguration);

	ISession ^session = nullptr;
	try {
		if (connection == nullptr)
			session = Session::Create(configuration,
				endpoint,
				false,
				m_checkDomain,
				configuration->ApplicationName,
				0,
				identity,
				nullptr)->Result;
		else
			session = Session::Create(configuration,
				connection,
				endpoint,
				false,
				m_checkDomain,
				configuration->ApplicationName,
				0,
				identity,
				nullptr)->Result;
	}
	catch (AggregateException^ex)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Exception creating session: <%s>") % msclr::interop::marshal_as<std::string>(ex->Message);
		IEnumerator<Exception^>^ iex = ex->Flatten()->InnerExceptions->GetEnumerator();
		while (iex->MoveNext())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n     <%s>") % msclr::interop::marshal_as<std::string>(iex->Current->Message);
		}
		return;
	}
	catch (Exception^ex)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Exception creating session: <%s>") % msclr::interop::marshal_as<std::string>(ex->Message);
		return;
	}

	// set up keep alive callback.
	KeepAliveEventHandler ^sessionKeepAlive = gcnew KeepAliveEventHandler(&Interface::sessionKeepAliveEvent);
	session->KeepAlive += sessionKeepAlive;

	String^ displayName = gcnew String("Anonymous");
	if (!Object::Equals(identity, nullptr))
		displayName = identity->DisplayName;

	SessionIdentityMap ^ sessionIdentityDictionary = nullptr;
	if (!global().sessionDictionary->TryGetValue(serverUrl, sessionIdentityDictionary))
	{
		sessionIdentityDictionary = gcnew SessionIdentityMap();
		global().sessionDictionary->Add(serverUrl, sessionIdentityDictionary);
	}

	SessionData^ sessionData = nullptr;
	if (!sessionIdentityDictionary->TryGetValue(displayName, sessionData))
	{
		sessionData = gcnew SessionData();
		sessionData->session = session;
		sessionData->reverseConnectManager = reverseConnectManager;

		if (global().closeSession())
		{
			sessionData->equipments = gcnew Collections::Generic::List<String^>();
			sessionData->equipments->Add(equipmentAddress);
		}

		sessionIdentityDictionary->Add(displayName, sessionData);
	}

	Utils::SetTraceOutput(Utils::TraceOutput::Off);
	Utils::SetTraceMask(0); // Rien dans le fichier standard
}

Collections::Generic::List<NodeId ^> ^ TranslateBrowsePaths(
	gcroot<ISession ^> session,
	NodeId ^ startNodeId,
	NamespaceTable ^ namespacesUris,
	array<String^> ^ relativePaths)
{
	// collect the list of node ids found.
	Collections::Generic::List<NodeId ^> ^ nodes = gcnew Collections::Generic::List<NodeId ^>();

	// build the list of browse paths to follow by parsing the relative paths.
	BrowsePathCollection ^ browsePaths = gcnew BrowsePathCollection();

	if (relativePaths != nullptr)
	{
		for (int ii = 0; ii < relativePaths->Length; ii++)
		{
			BrowsePath ^ browsePath = gcnew BrowsePath();

			// The relative paths used indexes in the namespacesUris table. These must be 
			// converted to indexes used by the server. An error occurs if the relative path
			// refers to a namespaceUri that the server does not recognize.

			// The relative paths may refer to ReferenceType by their BrowseName. The TypeTree object
			// allows the parser to look up the server's NodeId for the ReferenceType.
			try {
				browsePath->RelativePath = RelativePath::Parse(
					relativePaths[ii],
					session->TypeTree,
					namespacesUris,
					session->NamespaceUris);

				browsePath->StartingNode = startNodeId;
				browsePaths->Add(browsePath);
			}
			catch (ServiceResultException^ex)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Exception Parse path: <%s>") % msclr::interop::marshal_as<std::string>(ex->Message);
				return nodes;
			}
			catch (Exception^ex)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Exception Parse path: <%s>") % msclr::interop::marshal_as<std::string>(ex->Message);
				return nodes;
			}
		}
	}

	// make the call to the server.
	BrowsePathResultCollection ^ results = gcnew BrowsePathResultCollection;
	DiagnosticInfoCollection ^ diagnosticInfos = gcnew DiagnosticInfoCollection;

	ResponseHeader ^ responseHeader = session->TranslateBrowsePathsToNodeIds(
		nullptr,
		browsePaths,
		results,
		diagnosticInfos);

	// ensure that the server returned valid results.
	Session::ValidateResponse(results, browsePaths);
	Session::ValidateDiagnosticInfos(diagnosticInfos, browsePaths);

	for (int ii = 0; ii < results->Count; ii++)
	{
		// check if the start node actually exists.
		if (StatusCode::IsBad(results[ii]->StatusCode))
		{
			nodes->Add(nullptr);
			continue;
		}

		// an empty list is returned if no node was found.
		if (results[ii]->Targets->Count == 0)
		{
			nodes->Add(nullptr);
			continue;
		}

		// Multiple matches are possible, however, the node that matches the type model is the
		// one we are interested in here. The rest can be ignored.
		BrowsePathTarget ^ target = results[ii]->Targets[0];

		if (target->RemainingPathIndex != UInt32::MaxValue)
		{
			nodes->Add(nullptr);
			continue;
		}

		// The targetId is an ExpandedNodeId because it could be node in another server. 
		// The ToNodeId function is used to convert a local NodeId stored in a ExpandedNodeId to a NodeId.
		nodes->Add(ExpandedNodeId::ToNodeId(target->TargetId, session->NamespaceUris));
	}

	// return whatever was found.
	return nodes;
}
NodeId ^Interface::GetNodeId(ISession ^session, String ^nodeName)
{
	if (nodeName->StartsWith("ns="))
		return gcnew NodeId(nodeName);

	array<String^> ^AbsolutePaths = gcnew array<String^>(1);
	String ^namespaceIndex = gcnew String(getNamespaceIndex().c_str());
	String ^absolutePath = gcnew String(getAbsolutePath().c_str());
	String ^ssSeparator = gcnew String(m_separator.c_str());

	std::set<std::string>::iterator it;
	for (it = m_addressSeparator.begin(); it != m_addressSeparator.end(); ++it) 
	{
		String^ sep = gcnew String(it->c_str());
		if (ssSeparator->Equals(sep))
			continue;

		if (absolutePath->Contains(sep))
			absolutePath = absolutePath->Replace(sep, gcnew String("&") + sep);

		if (nodeName->Contains(sep))
			nodeName = nodeName->Replace(sep, gcnew String("&") + sep);
	}

	if (absolutePath != gcnew String(""))
	{
		AbsolutePaths[0] = "/" + namespaceIndex + ":";
		if (absolutePath->Contains(ssSeparator))
		{
			AbsolutePaths[0] += absolutePath->Replace(ssSeparator, "/" + namespaceIndex + ":");
		}
		else
			AbsolutePaths[0] += absolutePath;
	}

	if (nodeName->Contains(ssSeparator))
	{
		AbsolutePaths[0] += nodeName->Replace(ssSeparator, "/" + namespaceIndex + ":");
	}
	else
	{
		AbsolutePaths[0] += nodeName;
	}

	session->FetchNamespaceTables();
	NamespaceTable ^ namespaceUris = gcnew NamespaceTable();
	Collections::Generic::List<NodeId ^> ^  nodeIds = TranslateBrowsePaths(session, ObjectIds::ObjectsFolder, namespaceUris, AbsolutePaths);
	if (nodeIds->Count == 0)
		return nullptr;

	return nodeIds[0];
}
//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status)DevIOOpen((PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str());

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2019 OPCUAClient %s") % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if (usErreur != DEVIO_OK) throw InitError::create("Error: Initialization error");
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

void Interface::EquipmentCallback::endWaitingForConnection(Threading::Tasks::Task<ITransportWaitingConnection^>^ t)
{
	auto a = msclr::interop::marshal_as<std::string>(address());
	auto ca =msclr::interop::marshal_as<std::string>(callAddress());
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n EquipmentCallback::endWaitingForConnection :: Equipment (%s) <%s>") % a % (m_selectEndpoint ? "selecting endpoint" : "creating session");
	try {
		ITransportWaitingConnection^ connection = t->Result;
		if (connection != nullptr)
			Interface::global().eventManager.pushEvent(new EventOnReverseConnectCallback(m_selectEndpoint, a, ca, connection));
		else
			Interface::global().eventManager.pushEvent(new EventOnReverseConnectCallback(m_selectEndpoint, a, ca, "Error with connection"));
	}
	catch (Exception^ e)
	{
		std::string msg = msclr::interop::marshal_as<std::string>(e->ToString());
		Interface::global().eventManager.pushEvent(new EventOnReverseConnectCallback(m_selectEndpoint, a, ca, msg));
	}
}



}}
