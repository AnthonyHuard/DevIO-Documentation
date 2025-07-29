//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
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

namespace DevIO { namespace nexcapIE {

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
	{ ParamIeVerbose,					"-VERBOSE",			DevIOParameterDescription::NoValue	},
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue	},
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue	},
	{ ParamIeEqInactivityTimeout,		"-IT",				DEVIO_PARAMETER_NUMBER(0) },
	{ ParamIeUser,						"-USER",			"" },
	{ ParamIePwd,						"-PWD",				"" },
	{ ParamIeShowRecord,				"-SR",				DevIOParameterDescription::NoValue },
	{ ParamIeLogMask,					"-LM",				DEVIO_PARAMETER_NUMBER(255) },
	{ ParamIeConfigurationFile,			"-CF",				"" },
	{ ParamIeCertificatePassword,		"-CP",				"" },
	{ ParamProperties,					"-P",				DevIOParameterDescription::NoValue },	
	// Dernier paramètre
	{ ParamLast }
};

Interface * DevIO::nexcapIE::Interface::pInterface = 0;
//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_defaultMaxDay(0)
	, m_searchLimit(50)
	, m_bLog(false)
	, m_Ihdc(false)
	, m_verbose(false)
	, m_OAuth2(false)
	, m_stopChannelProcessing( false )
	, m_showRecord(false)
	, m_searchFilterProp("address")
	, m_searchFilterComp("CONTAINS")
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2021 %s %s" ) % ( "Nexcap" ) % m_szVersion;
		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		parameters[Interface::ParamIeEqInactivityTimeout].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[Interface::ParamIeUser].in(argc, argv).getValue(m_user);
		parameters[Interface::ParamIePwd].in(argc, argv).getValue(m_pwd);
		parameters[Interface::ParamIeCertificatePassword].in(argc, argv).getValue(m_oauth2CertPassword);
		parameters[Interface::ParamIeLogMask].in(argc, argv).getValue(m_logMask);
		m_bLog = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_verbose = parameters[Interface::ParamIeVerbose].in(argc, argv).isSet();
		m_showRecord = parameters[ParamIeShowRecord].in(argc, argv).isSet();

		parameters[Interface::ParamIeConfigurationFile].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_configurationFile));	
		if (!m_configurationFile.empty()) readConfigurationFile();
		
		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		DevIOTimerInitializer timerInitializer( TRUE );
		std::auto_ptr<HttpClient> pHttpClient;
		if (m_OAuth2)
			pHttpClient = std::auto_ptr<HttpClient>(new HttpClientOAuth2());
		else
			pHttpClient = std::auto_ptr<HttpClient>(new HttpClient());
		m_pHttpClient = pHttpClient.get();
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

void Interface::readConfigurationFile()
{
	std::string configurationFileName = m_configurationFile;
	std::ifstream fileIni(configurationFileName);
	if (!fileIni.is_open()) {
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Cannot open Nexcap configuration file %s")
			% m_configurationFile;
		return;
	}
	
	int colIndex = 1;
	do {
		std::string line;
		std::getline(fileIni, line);

		if (!line.empty() && fileIni.good())
		{
			if (line[0] == ';')
				continue;

			size_t pos = line.find("BASEURL");
			if (pos != std::string::npos)
			{
				m_baseUrl = line.substr(pos + strlen("BASEURL:")).c_str();
				continue;
			}

			pos = line.find("SIGNATURE");
			if (pos != std::string::npos)
			{
				m_signature = line.substr(pos + strlen("SIGNATURE:")).c_str();
				continue;
			}

			pos = line.find("OAUTH2");
			if (pos != std::string::npos)
			{
				m_OAuth2 = atoi(line.substr(pos + strlen("OAUTH2:")).c_str()) != 0;
				continue;
			}

			pos = line.find("AUTHURL");
			if (pos != std::string::npos)
			{
				m_ssoBrokerUrl = line.substr(pos + strlen("AUTHURL:")).c_str();
				continue;
			}

			pos = line.find("CERTIFICATE");
			if (pos != std::string::npos)
			{
				m_oauth2Certificate = line.substr(pos + strlen("CERTIFICATE:")).c_str();
				continue;
			}

			pos = line.find("SSLKEY");
			if (pos != std::string::npos)
			{
				m_oauth2CertKey = line.substr(pos + strlen("SSLKEY:")).c_str();
				continue;
			}

			pos = line.find("KEYPASSWD");
			if (pos != std::string::npos)
			{
				m_oauth2CertPassword = line.substr(pos + strlen("KEYPASSWD:")).c_str();
				continue;
			}

			pos = line.find("CLIENT_ID");
			if (pos != std::string::npos)
			{
				m_clientId = line.substr(pos + strlen("CLIENT_ID:")).c_str();
				continue;
			}

			pos = line.find("SCOPE");
			if (pos != std::string::npos)
			{
				m_scope = line.substr(pos + strlen("SCOPE:")).c_str();
				continue;
			}

			pos = line.find("USER");
			if (pos != std::string::npos)
			{
				m_user = line.substr(pos + strlen("USER:")).c_str();
				continue;
			}

			pos = line.find("PWD");
			if (pos != std::string::npos)
			{
				m_pwd = line.substr(pos + strlen("PWD:")).c_str();
				continue;
			}

			pos = line.find("SEARCH_FILTER_PROP");
			if (pos != std::string::npos)
			{
				m_searchFilterProp = line.substr(pos + strlen("SEARCH_FILTER_PROP:")).c_str();
				continue;
			}

			pos = line.find("SEARCH_FILTER_COMP");
			if (pos != std::string::npos)
			{
				m_searchFilterComp = line.substr(pos + strlen("SEARCH_FILTER_COMP:")).c_str();
				continue;
			}

			pos = line.find("SEARCH_LIMIT");
			if (pos != std::string::npos)
			{
				m_searchLimit = atoi(line.substr(pos + strlen("SEARCH_LIMIT:")).c_str());
				continue;
			}
		}

	} while (fileIni.good());
	fileIni.close();
	
}

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	ULONG ulLogMask = DEVIO_LOG_MASK_REQ_HISTO_HEADER | DEVIO_LOG_MASK_RES_HISTO_HEADER | DEVIO_LOG_MASK_REQ_WRITE_DATA | DEVIO_LOG_MASK_RES_WRITE_DATA | DEVIO_LOG_MASK_REQ_HISTO_DATA | DEVIO_LOG_MASK_RES_HISTO_DATA;
	if (m_showRecord)
		ulLogMask |= DEVIO_LOG_MASK_HISTO_RECORD;
	DevIOScreenMsgLogMask(ulLogMask | (m_logMask << 24));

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

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2021 Nexcap %s" ) % m_szVersion;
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
}}
