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
#pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "EventConnect.h"
#include "EventReadWriteData.h"
#include "EventDiscovery.h"
#include "EventUnsollData.h"
#include "EventReadHistorical.h"

namespace DevIO { namespace DNP3IE {

class InitError : public ServNT::ErrorMessage<InitError> {};

AllBlocList Interface::m_allBlocList;
DevIOMutex Interface::m_allBlocListMutex;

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
	{ ParamIeVerbose,					"-VERBOSE",			DevIOParameterDescription::NoValue },
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue },
	{ ParamIeLinkStatusPeriod,			"-LSP",				DEVIO_PARAMETER_NUMBER(30000) },
	{ ParamIeResponseTimeout,			"-RT",				DEVIO_PARAMETER_NUMBER(9000) },
	{ ParamIeDBQueueSize,				"-DBQ",				DEVIO_PARAMETER_NUMBER(10000) },
	{ ParamIePushPeriod,				"-PP",				DEVIO_PARAMETER_NUMBER(45) },
	{ ParamIeEventPeriod,				"-EP",				DEVIO_PARAMETER_NUMBER(1000) },
	{ ParamIeIntegrityPollInterval,		"-IPI",				DEVIO_PARAMETER_NUMBER(2000) },
	{ ParamIeTraceMask,					"-TM",				DEVIO_PARAMETER_NUMBER(1) },  
	{ ParamIeLogMask,					"-LM",				DEVIO_PARAMETER_NUMBER(255) },
	{ ParamIeCommandQualifier,			"-QUAL16BIT",		DevIOParameterDescription::NoValue },
	{ ParamIeOpenSession,				"-OS",				DevIOParameterDescription::NoValue },
	{ ParamIeCloseSession,				"-CS",				DevIOParameterDescription::NoValue },
	{ ParamIePeriodiqueRequests,		"-PR",				DevIOParameterDescription::NoValue },
	{ ParamIeForceDiscoverAll,			"-FD",				DevIOParameterDescription::NoValue },
	{ ParamIeForceDiscoverOutput,		"-FDO",				DevIOParameterDescription::NoValue },
	{ ParamIeNoDiscoverEvenFamilly,		"-NF",				DevIOParameterDescription::NoValue },
	{ ParamIeEqConfigurationFile,		"-CF",				"" },
	{ ParamCRBOPulseOn,					"-PON",				DevIOParameterDescription::NoValue },
	{ ParamCRBOPulseOff,				"-POFF",			DevIOParameterDescription::NoValue },
	{ ParamCRBOClear,					"-CLR",				DevIOParameterDescription::NoValue },
	{ ParamCRBOTrip,					"-TRIP",			DevIOParameterDescription::NoValue },
	{ ParamCRBOClose,					"-CLOSE",			DevIOParameterDescription::NoValue },
	{ ParamCRBOLatchOn,					"-LON",				DevIOParameterDescription::NoValue },
	{ ParamCRBOLatchOff,				"-LOFF",			DevIOParameterDescription::NoValue },
	{ ParamCRBONull,					"-NULL",			DevIOParameterDescription::NoValue },
	{ ParamOperate,						"-OP",				DevIOParameterDescription::NoValue },
	{ ParamDirectOperate,				"-DOP",				DevIOParameterDescription::NoValue },
	{ ParamDirectOperateNoack,			"-DON",				DevIOParameterDescription::NoValue },
	{ ParamSelect,						"-SL",				DevIOParameterDescription::NoValue},
	{ ParamLast }
};

Interface * DevIO::DNP3IE::Interface::pInterface = 0;
//*************************************************************************************************************
Interface::Interface()
	: parameters(sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription)
	, m_defaultTimeout(5000)
	, m_defaultMaxRetry(3)
	, m_bLog(false)
	, m_verbose(false)
	, m_stopChannelProcessing(false)
	, m_stopThreads(false)
	, m_openSession(false)
	, m_closeSession(false)
	, m_periodiqueRequests(false)
	, m_dualEndPointEnabled(false)
	, m_unsolEnabled(false)
	, m_forceDiscoverAll(false)
	, m_forceDiscoverOutput(false)
	, m_noDiscoverEvenFamilly(false)
	, m_ihdc(false)
	, m_qual16Bit(false)

{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "(c) TECHNILOG 1999-2021 %s %s") % "DNP3" % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(m_szInternalName))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		m_bLog = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_verbose = parameters[Interface::ParamIeVerbose].in(argc, argv).isSet();
		m_openSession = parameters[Interface::ParamIeOpenSession].in(argc, argv).isSet();
		m_closeSession = parameters[Interface::ParamIeCloseSession].in(argc, argv).isSet();
		m_periodiqueRequests = parameters[Interface::ParamIePeriodiqueRequests].in(argc, argv).isSet();
		m_forceDiscoverAll = parameters[Interface::ParamIeForceDiscoverAll].in(argc, argv).isSet();
		m_forceDiscoverOutput = parameters[Interface::ParamIeForceDiscoverOutput].in(argc, argv).isSet();
		m_noDiscoverEvenFamilly = parameters[Interface::ParamIeNoDiscoverEvenFamilly].in(argc, argv).isSet();
		m_ihdc = parameters[Interface::ParamIeIhdc].in(argc, argv).isSet();
		m_qual16Bit = parameters[Interface::ParamIeCommandQualifier].in(argc, argv).isSet();
		parameters[Interface::ParamIeLogMask].in(argc, argv).getValue(m_logMask);
		parameters[Interface::ParamIeLinkStatusPeriod].in(argc, argv).getValue(m_linkStatusPeriod);
		parameters[Interface::ParamIeResponseTimeout].in(argc, argv).getValue(m_responseTimeout);
		parameters[Interface::ParamIeDBQueueSize].in(argc, argv).getValue(m_dbQueueSize);
		parameters[Interface::ParamIePushPeriod].in(argc, argv).getValue(m_pushPeriod);
		parameters[Interface::ParamIeEventPeriod].in(argc, argv).getValue(m_eventPeriod);
		parameters[Interface::ParamIeIntegrityPollInterval].in(argc, argv).getValue(m_integrityInterval);
		parameters[Interface::ParamIeTraceMask].in(argc, argv).getValue(m_traceMask);
		parameters[Interface::ParamIeEqConfigurationFile].in(argc, argv).getValue(m_configurationFile);

		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);
		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

		m_eventThread.start(this, &Interface::pushAllRequests);
		m_delayedWriteThread.start(this, &Interface::pushAllData);
		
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
					break;
				case DEVIO_RID_STOP:
					// arret de l'interface
					usErreur = DEVIO_WAIT_INIT;
					stopRequest = request;
					stop();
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
#if TMWCNFG_SUPPORT_DIAG 
	if (isVerbose())
		tmwtargp_registerPutDiagStringFunc(&messageCallback);
#endif

	// Initialize the source code library.
	tmwappl_initSCL();
	// initialize the async database
	tmwdb_init(m_dbQueueSize);
	// initialize application context  
	m_applContext = tmwappl_initApplication();

	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	ULONG ulLogMask = DEVIO_LOG_MASK_REQ_HISTO_HEADER | DEVIO_LOG_MASK_RES_HISTO_HEADER | DEVIO_LOG_MASK_HISTO_RECORD| DEVIO_LOG_MASK_REQ_READ_HEADER | DEVIO_LOG_MASK_RES_READ_HEADER
		| DEVIO_LOG_MASK_REQ_READ_DATA | DEVIO_LOG_MASK_RES_READ_DATA;
	DevIOScreenMsgLogMask(ulLogMask | (m_logMask << 24));
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;
	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	std::string configurationFile = m_configurationFile.empty() ? (std::string(setupRequest->pszDataBase) + "\\" + m_szInternalName + ".ini") : m_configurationFile;	
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Loading configuration from file %s") % configurationFile;
	if (!readConfigurationFile(configurationFile, m_saInfo, m_tlsInfo, m_unsolEnabled, m_dualEndPointEnabled, m_tcpPortListener, m_localUdpPort))
		return;

	if (!m_openSession)
	{
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		return;
	}

	if (setupRequest.length() >= sizeof DEVIO_SRV_INIT_INTERFACE_EQ)
	{
		// on a des équipments et on peut regarder dans setupRequest
		for (USHORT i = 0; i< setupRequest->usNumberOfEquipment; ++i)
		{
			DEVIO_SRV_EQUIPMENT& eq = setupRequest->sEquipment[i];
			std::string eqAddress((PSZ)eq.aucAddress);
			std::string eqCallAddress((PSZ)eq.aucEquipmentCallAddress);
			// equipment not connected && DNP3 session already opened
			auto it = m_sessionMap.find(eqAddress);
			if (it != m_sessionMap.end())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) : DNP3 Session already opened")
					% eqAddress;
				continue;
			}

			// equipment not connected && DNP3 session not found
			boost::smatch mr;
			if (!boost::regex_match(eqAddress, mr, boost::regex("[0-9]+\\/[0-9]+\\/?([A-Za-z0-9]+)?")))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error in equipment address format")
					% eqAddress;
				continue;
			}

			// Open DNP3 shannel & session.
			openDNP3session(eqAddress, eqCallAddress);
		}
	}

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
}

bool Interface::readConfigurationFile(const std::string& configurationFile, SAInfo& saInfo, TlsInfo& tlsInfo,
	bool& unsolEnabled, bool& dualEndPointEnabled, USHORT& tcpPortListener, USHORT& localUdpPort)
{
	std::ifstream fileIni(configurationFile);
	if (!fileIni.is_open()) {
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n readConfigurationFile: Cannot open DNP3 configuration file %s")
			% configurationFile;
		return false;
	}

	//DNP3-SA
	saInfo.noUserAtStartup = false;
	saInfo.updateKeyChangeSym = true;
	// TLS
	tlsInfo.tlsCertType = "RSA";
	tlsInfo.tlsRenegotiation = 0;
	tlsInfo.tlsRenegotiationCount = 0;
	tlsInfo.tlsRenegotiationTimeout = 0;
	tlsInfo.tlsHandshakeMsTimeout = 2000;
	tlsInfo.tlsDepth = 1;

	int colIndex = 1;
	do {
		std::string line;
		std::getline(fileIni, line);

		if (!line.empty() && fileIni.good())
		{
			if (line[0] == ';')
				continue;

			size_t pos = line.find("TCP_IP_PORT_LISTNER");
			if (pos != std::string::npos)
			{
				tcpPortListener = atoi(line.substr(pos + strlen("TCP_IP_PORT_LISTNER:")).c_str());
				continue;
			}

			pos = line.find("TCP_DUAL_END_POINT_ENABLED");
			if (pos != std::string::npos)
			{
				dualEndPointEnabled = atoi(line.substr(pos + strlen("TCP_DUAL_END_POINT_ENABLED:")).c_str()) != 0;
				continue;
			}

			pos = line.find("TCP_LOCAL_UDP_PORT");
			if (pos != std::string::npos)
			{
				localUdpPort = atoi(line.substr(pos + strlen("TCP_LOCAL_UDP_PORT:")).c_str());
				continue;
			}

			pos = line.find("TCP_ENABLED_UNSOL");
			if (pos != std::string::npos)
			{
				unsolEnabled = atoi(line.substr(pos + strlen("TCP_ENABLED_UNSOL:")).c_str()) != 0;
				continue;
			}

			// DNP3-SA
			pos = line.find("SA_ENABLED");
			if (pos != std::string::npos)
			{
				saInfo.enabled = atoi(line.substr(pos + strlen("SA_ENABLED:")).c_str()) != 0;
				continue;
			}

			pos = line.find("SA_USER_NAME");
			if (pos != std::string::npos)
			{
				saInfo.userName = line.substr(pos + strlen("SA_USER_NAME:")).c_str();
				continue;
			}

			pos = line.find("SA_USER_ROLE");
			if (pos != std::string::npos)
			{
				saInfo.userRole = line.substr(pos + strlen("SA_USER_ROLE:")).c_str();
				continue;
			}

			pos = line.find("SA_USER_NUMBER");
			if (pos != std::string::npos)
			{
				saInfo.userNumber = (USHORT)atoi(line.substr(pos + strlen("SA_USER_NUMBER:")).c_str());
				continue;
			}

			pos = line.find("SA_NO_USER_AT_STARTUP");
			if (pos != std::string::npos)
			{
				saInfo.noUserAtStartup = atoi(line.substr(pos + strlen("SA_NO_USER_AT_STARTUP:")).c_str()) != 0;
				continue;
			}

			pos = line.find("SA_UPDATE_KEY_INTERVAL");
			if (pos != std::string::npos)
			{
				saInfo.updateKeyInterval = (ULONG)atoi(line.substr(pos + strlen("SA_UPDATE_KEY_INTERVAL:")).c_str());
				continue;
			}

			pos = line.find("SA_UPDATE_KEY_CHANGE_SYM");
			if (pos != std::string::npos)
			{
				saInfo.updateKeyChangeSym = atoi(line.substr(pos + strlen("SA_UPDATE_KEY_CHANGE_SYM:")).c_str()) != 0;
				continue;
			}

			pos = line.find("SA_USER_UPDATE_KEY");
			if (pos != std::string::npos)
			{
				saInfo.saUserUpdateKey = line.substr(pos + strlen("SA_USER_UPDATE_KEY:")).c_str();
				continue;
			}

			// DNP3-SA Symmetric Update Key Change
			pos = line.find("SA_AUTH_CERT");
			if (pos != std::string::npos)
			{
				saInfo.saCertAuthority = line.substr(pos + strlen("SA_AUTH_CERT:")).c_str();
				continue;
			}

			// DNP3-SA Asymmetric Update Key Change
			pos = line.find("SA_KEY_CHANGE_METHOD");
			if (pos != std::string::npos)
			{
				saInfo.saKeyChangeMethod = line.substr(pos + strlen("SA_KEY_CHANGE_METHOD:")).c_str();
				continue;
			}

			pos = line.find("SA_OUT_PUB_KEY");
			if (pos != std::string::npos)
			{
				saInfo.saOutPublicKey = line.substr(pos + strlen("SA_OUT_PUB_KEY:")).c_str();
				continue;
			}

			pos = line.find("SA_AUTH_PRIVATE_KEY");
			if (pos != std::string::npos)
			{
				saInfo.saAuthPrivateKey = line.substr(pos + strlen("SA_AUTH_PRIVATE_KEY:")).c_str();
				continue;
			}

			pos = line.find("SA_AUTH_PASSWORD");
			if (pos != std::string::npos)
			{
				std::string saPassword = line.substr(pos + strlen("SA_AUTH_PASSWORD:")).c_str();
				std::string password = "";
				if (!saPassword.empty())
				{
					try
					{
						char pwd[256];
						if (DevIOKitUnscrambleText64(saPassword.c_str(), pwd, 256) == DEVIO_OK)
							password = pwd;
					}
					catch (ServNT::Error& ex)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n SA_AUTH_PASSWORD : password unscramble Error -> %s")
							% ex;
						return false;
					}
				}

				saInfo.saAuthPrivateKeyPassword = password;
				continue;
			}

			pos = line.find("SA_PUB_CERT");
			if (pos != std::string::npos)
			{
				saInfo.saUserPublicKey = line.substr(pos + strlen("SA_PUB_CERT:")).c_str();
				continue;
			}

			pos = line.find("SA_PRIVATE_KEY");
			if (pos != std::string::npos)
			{
				saInfo.saUserPrivateKey = line.substr(pos + strlen("SA_PRIVATE_KEY:")).c_str();
				continue;
			}

			pos = line.find("SA_PASSWORD");
			if (pos != std::string::npos)
			{
				std::string saPassword = line.substr(pos + strlen("SA_PASSWORD:")).c_str();
				std::string password = "";
				if (!saPassword.empty())
				{
					try
					{
						char pwd[256];
						if (DevIOKitUnscrambleText64(saPassword.c_str(), pwd, 256) == DEVIO_OK)
							password = pwd;
					}
					catch (ServNT::Error& ex)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n SA_PASSWORD : password unscramble Error -> %s")
							% ex;
						return false;
					}
				}

				saInfo.saUserPrivateKeyPassword = password;
				continue;
			}

			// TLS
			pos = line.find("TLS_AUTH_CERT");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsCertAuthority = line.substr(pos + strlen("TLS_AUTH_CERT:")).c_str();
				continue;
			}

			pos = line.find("TLS_CRL");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsCRL = line.substr(pos + strlen("TLS_CRL:")).c_str();
				continue;
			}

			pos = line.find("TLS_CERT_TYPE");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsCertType = line.substr(pos + strlen("TLS_CERT_TYPE:")).c_str();
				continue;
			}

			pos = line.find("TLS_COMMON_NAME");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsCommonName = line.substr(pos + strlen("TLS_COMMON_NAME:")).c_str();
				continue;
			}

			pos = line.find("TLS_PUB_CERT");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsCert = line.substr(pos + strlen("TLS_PUB_CERT:")).c_str();
				continue;
			}

			pos = line.find("TLS_PRIVATE_KEY");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsPrivateKey = line.substr(pos + strlen("TLS_PRIVATE_KEY:")).c_str();
				continue;
			}

			pos = line.find("TLS_PASSWORD");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsPassword = line.substr(pos + strlen("TLS_PASSWORD:")).c_str();
				continue;
			}

			pos = line.find("TLS_RENEGOTIATION");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsRenegotiation = (ULONG)atoi(line.substr(pos + strlen("TLS_RENEGOTIATION:")).c_str());
				continue;
			}

			pos = line.find("TLS_RENEGOTIATION_COUNT");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsRenegotiationCount = (ULONG)atoi(line.substr(pos + strlen("TLS_RENEGOTIATION_COUNT:")).c_str());
				continue;
			}

			pos = line.find("TLS_RENEGOTIATION_TIMOUT");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsRenegotiationTimeout = (ULONG)atoi(line.substr(pos + strlen("TLS_RENEGOTIATION_TIMOUT:")).c_str());
				continue;
			}

			pos = line.find("TLS_HANDSHAKE_TIMOUT");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsHandshakeMsTimeout = (ULONG)atoi(line.substr(pos + strlen("TLS_HANDSHAKE_TIMOUT:")).c_str());
				continue;
			}

			pos = line.find("TLS_DEPHT");
			if (pos != std::string::npos)
			{
				tlsInfo.tlsDepth = (USHORT)atoi(line.substr(pos + strlen("TLS_DEPHT:")).c_str());
				continue;
			}
		}

	} while (fileIni.good());
	fileIni.close();
	return true;
}

bool Interface::ioCnfg(const std::string& equipmentAddress, const std::string& equipmentCallAddress, TMWTARGIO_CONFIG& IOCnfg)
{
	boost::smatch mr;
	if (!boost::regex_match(equipmentCallAddress, mr, boost::regex("\\-([^ ]+) S ([^ ]+) ([0-9]+)")))
	{
		return false;
	}

	bool isTls = false;
	bool isUdp = false;
	std::string protocole = mr[1].str();
	if (protocole == "TLS") isTls = true;
	else if (protocole == "UDP") isUdp = true;

	tmwtargio_initConfig(&IOCnfg);
	IOCnfg.targTCP.disconnectOnNewSyn = true;
	IOCnfg.type = isUdp ? TMWTARGIO_TYPE_UDP_TCP : TMWTARGIO_TYPE_TCP;
	strcpy(reinterpret_cast<char*>(IOCnfg.targTCP.chnlName), equipmentCallAddress.c_str());
	strcpy(reinterpret_cast<char*>(IOCnfg.targTCP.ipAddress), mr[2].str().c_str());

	boost::regex numeric("[0-9]+");
	std::string port = mr[3].str();
	if (port == "" || !boost::regex_match(port, numeric))
	{
		return false;
	}

	IOCnfg.targTCP.mode = TMWTARGTCP_MODE_CLIENT;
	IOCnfg.targTCP.role = TMWTARGTCP_ROLE_MASTER;

	int dnp3Port = atoi(port.c_str());
	if (m_dualEndPointEnabled)
	{
		/* Configure the channel for Dual End Point mode
		 * Which is both a Client AND Server
		 * It will both listen and try to connect to the remote device when
		 * it has data to send. This mode should be used on both ends.
		 */

		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment([<%s><%s>]): Open DNP3 channel TMWTARGTCP_MODE_DUAL_ENDPOINT")
			% equipmentAddress % equipmentCallAddress;
		IOCnfg.targTCP.mode = TMWTARGTCP_MODE_DUAL_ENDPOINT;
		IOCnfg.targTCP.dualEndPointIpPort = dnp3Port;
		IOCnfg.targTCP.ipPort = m_tcpPortListener;
	}
	else if (isUdp)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment([<%s><%s>]): Open DNP3 channel TMWTARG_UDP_PORT_ANY")
			% equipmentAddress % equipmentCallAddress;
		IOCnfg.targTCP.mode = TMWTARGTCP_MODE_UDP;
		IOCnfg.targTCP.destUDPPort = dnp3Port;
		IOCnfg.targTCP.localUDPPort = m_localUdpPort;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment([<%s><%s>]): Open DNP3 channel TMWTARGTCP_MODE_CLIENT")
			% equipmentAddress % equipmentCallAddress;
		IOCnfg.targTCP.ipPort = dnp3Port;
	}

	// Polled or Event Driven Receive TCP / UDP data mode
	IOCnfg.targTCP.polledMode = TMWDEFS_FALSE;
	// TLS Configuration
	IOCnfg.targTCP.useTLS = isTls ? TMWDEFS_TRUE : TMWDEFS_FALSE;
	if (isTls) initTls(IOCnfg);
	return true;
}

bool Interface::openDNP3session(const std::string& equipmentAddress, const std::string& equipmentCallAddress)
{
	SessionStruct sessionStruct;
	sessionStruct.dualEndPointEnabled = m_dualEndPointEnabled;
	sessionStruct.useSecureAuthentication = m_saInfo.enabled;
	// DNP3-SA.
	// Using SA does not preclude using Transport Layer Security (TLS).
	if (sessionStruct.useSecureAuthentication)
		sessionStruct.saInfo = m_saInfo;

	TMWTARGIO_CONFIG IOCnfg;
	if (!ioCnfg(equipmentAddress, equipmentCallAddress, IOCnfg)) return false;

	TMWTARG_CONFIG targConfig;
	tmwtarg_initConfig(&targConfig);

	/* Initialize the Channel config Structure
	 * Call dnpchnl_initConfig to initialize with default values,
	 * then overwrite values as needed.
	 */

	DNPCHNL_CONFIG chnlConfig;
	// Currently there is not configuration specifically for the transport layer
	DNPTPRT_CONFIG tprtConfig;
	DNPLINK_CONFIG lnkConfig;
	TMWPHYS_CONFIG physConfig;
	dnpchnl_initConfig(&chnlConfig, &tprtConfig, &lnkConfig, &physConfig);
	lnkConfig.networkType = (IOCnfg.type == TMWTARGIO_TYPE_UDP_TCP) ? DNPLINK_NETWORK_UDP_ONLY : DNPLINK_NETWORK_TCP_ONLY;
	sessionStruct.channel = dnpchnl_openChannel(Interface::global().applContext(),
		&chnlConfig,
		&tprtConfig,
		&lnkConfig,
		&physConfig,
		&IOCnfg,
		&targConfig);

	if (sessionStruct.channel == TMWDEFS_NULL)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment([<%s><%s>]): Failed to open DNP3 channel")
			% equipmentAddress % equipmentCallAddress;
		return false;
	}

	try
	{
		MDNPSESN_CONFIG sesnConfig;
		mdnpsesn_initConfig(&sesnConfig);
		// Enable automatic generation of application layer confirmations
		// Time Synchronization
		sesnConfig.autoRequestMask = MDNPSESN_AUTO_CONFIRM
			| MDNPSESN_AUTO_TIME_SYNC;
		// linkStatusPeriod : Keep Alive Interval.
		sesnConfig.linkStatusPeriod = Interface::global().linkStatusPeriod();
		sesnConfig.defaultResponseTimeout = Interface::global().responseTimeout();

		boost::smatch mr;
		if (!boost::regex_match(equipmentAddress, mr, boost::regex("([0-9]+)\\/([0-9]+)\\/?([A-Za-z0-9]+)?")))
			return false;

		// The destination address specifies which DNP3 device should process the data.default is 4(TriangleMicroWorks).
		sesnConfig.destination = static_cast<unsigned short>(std::atoi(mr[2].str().c_str()));
		// The source address identifies which DNP3 device sent the message.default is 3(TriangleMicroWorks).
		sesnConfig.source = static_cast<unsigned short>(std::atoi(mr[1].str().c_str()));

#if DNPCNFG_SUPPORT_AUTHENTICATION
		if (sessionStruct.useSecureAuthentication)
		{
			sessionStruct.firstKeyUpdate = true;
			sesnConfig.authConfig.operateInV2Mode = TMWDEFS_FALSE;
			// Enable DNP3 Secure Authentication support.
			sesnConfig.authenticationEnabled = TMWDEFS_TRUE;
			sesnConfig.authConfig.extraDiags = TMWDEFS_TRUE;
			// Aggressive Mode Support.
			sesnConfig.authConfig.aggressiveModeSupport = TMWDEFS_TRUE;
			//	Specifies the number of transmitted authentication messages at which the master changes session keys(0 to 65535).
			sesnConfig.authConfig.maxKeyChangeCount = 1000;
			// This may be set to zero, using only the maxKeyChangeCount to determine when to update keys.
			sesnConfig.authConfig.keyChangeInterval = 0;
		}
#endif

		sessionStruct.session = mdnpsesn_openSession(sessionStruct.channel, &sesnConfig, TMWDEFS_NULL);
		if (sessionStruct.session == TMWDEFS_NULL)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment([<%s><%s>]): Failed to open DNP3 session")
				% equipmentAddress % equipmentCallAddress;
			return false;
		}

#if DNPCNFG_SUPPORT_AUTHENTICATION
		if (sessionStruct.useSecureAuthentication)
		{
			// A user is identified by a 16 - bit user number.
			// User Update Key, used to encrypt/decrypt Session Keys when sending from master to Outstation
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment([<%s><%s>]): Add DNP Authentication User")
				% equipmentAddress % equipmentCallAddress;
			if (!SecureAuthentification::addAuthUser(sessionStruct, sesnConfig.authConfig.operateInV2Mode, equipmentCallAddress))
				return false;

			// Initialize SA request descriptors.
			mdnpbrm_initReqDesc(&sessionStruct.SArequest, sessionStruct.session);
		}
#endif			
		// Initialize request descriptors.
		mdnpbrm_initReqDesc(&sessionStruct.request, sessionStruct.session);
	}
	catch (const std::exception& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment([<%s><%s>]): Exception in open DNP3 session\n%s")
			% equipmentAddress 
			% equipmentCallAddress
			% e.what();
		return false;
	}

	if (sessionStruct.dualEndPointEnabled)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment([<%s><%s>]): DNP3 session, successfully listening on port %u")
			% equipmentAddress 
			% equipmentCallAddress 
			% m_tcpPortListener;
	}

	EquipmentId equipmentId(
		equipmentAddress,
		equipmentCallAddress);
	sessionStruct.equipmentId = equipmentId;
	m_sessionMap.insert(std::pair<std::string, SessionStruct >(equipmentAddress, sessionStruct));
	auto it = m_sessionMap.find(equipmentAddress);
	if (it == m_sessionMap.end())
		return false;

	// TMWSESN_UNSOL_CALLBACK
	if (m_unsolEnabled)
	{
		mdnpbrm_unsolEnable(&sessionStruct.request,
			TMWDEFS_TRUE,
			TMWDEFS_TRUE,
			TMWDEFS_TRUE);
		mdnpsesn_setUnsolUserCallback(sessionStruct.session,
			&IncomingCallBack::unsolCallback,
			(void*)it->first.c_str());
	}
	// MDNPSESN_SA_CALLBACK
	/*
	if (sessionStruct.useSecureAuthentication)
	{
		mdnpsesn_setSAUserCallback(sessionStruct.session,
			&IncomingCallBack::saCallBack,
			(void*)it->first.c_str());
	}
	*/
	// TMWSESN_STAT_CALLBACK
	sessionStruct.session->pStatCallbackParam = (void*)it->first.c_str();
	sessionStruct.session->pStatCallbackFunc = &IncomingCallBack::statCallback;

	// Set update callback and parameter
	mdnpsim_setCallback(((MDNPSESN*)it->second.session)->pDbHandle,
		&IncomingCallBack::dataCallBack,
		(void*)it->first.c_str());

	return true;
}

//-----------------------------------------------------------------------------
// DNP3 initialisation
//-----------------------------------------------------------------------------
void Interface::initTls(TMWTARGIO_CONFIG& IOCnfg)
{
	strncpy(IOCnfg.targTCP.caCrlFileName, m_tlsInfo.tlsCRL.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
	strncpy(IOCnfg.targTCP.caFileName, m_tlsInfo.tlsCertAuthority.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
	strncpy(IOCnfg.targTCP.dhFileName, "", 1);
	strncpy(IOCnfg.targTCP.tlsCommonName, m_tlsInfo.tlsCommonName.c_str(), TMWTARG_CRYPTO_TLS_NAME_LEN - 1);
	// RSA
	strncpy(IOCnfg.targTCP.tlsRsaCertificateId, "", 1);
	strncpy(IOCnfg.targTCP.tlsRsaPrivateKeyFile, "", 1);
	strncpy(IOCnfg.targTCP.tlsRsaPrivateKeyPassPhrase, "", 1);
	// DSA
	strncpy(IOCnfg.targTCP.tlsDsaCertificateId, "", 1);
	strncpy(IOCnfg.targTCP.tlsDsaPrivateKeyFile, "", 1);
	strncpy(IOCnfg.targTCP.tlsDsaPrivateKeyPassPhrase, "", 1);

	IOCnfg.targTCP.nTlsRenegotiationSeconds = m_tlsInfo.tlsRenegotiation;
	IOCnfg.targTCP.nTlsRenegotiationCount = m_tlsInfo.tlsRenegotiationCount;
	IOCnfg.targTCP.nTlsRenegotiationMsTimeout = m_tlsInfo.tlsRenegotiationTimeout;
	IOCnfg.targTCP.tlsHandshakeMsTimeout = m_tlsInfo.tlsHandshakeMsTimeout;
	IOCnfg.targTCP.nCaVerifyDepth = (UCHAR)m_tlsInfo.tlsDepth;

	std::string password = "";
	if (!m_tlsInfo.tlsPassword.empty())
	{
		try
		{
			char pwd[256];
			if (DevIOKitUnscrambleText64(m_tlsInfo.tlsPassword.c_str(), pwd, 256) == DEVIO_OK)
				password = pwd;
		}
		catch (ServNT::Error& ex)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n TLS_PASSWORD : password unscramble Error -> %s")
				% ex;
			return;
		}
	}

	if (m_tlsInfo.tlsCertType == "RSA")
	{
		strncpy(IOCnfg.targTCP.tlsRsaCertificateId, m_tlsInfo.tlsCert.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
		strncpy(IOCnfg.targTCP.tlsRsaPrivateKeyFile, m_tlsInfo.tlsPrivateKey.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
		if (!password.empty()) strncpy(IOCnfg.targTCP.tlsRsaPrivateKeyPassPhrase, password.c_str(), TMWTARG_CRYPTO_PASSPHRASE_LEN - 1);
	}
	else if (m_tlsInfo.tlsCertType == "DSA")
	{
		strncpy(IOCnfg.targTCP.tlsDsaCertificateId, m_tlsInfo.tlsCert.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
		strncpy(IOCnfg.targTCP.tlsDsaPrivateKeyFile, m_tlsInfo.tlsPrivateKey.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
		if (!password.empty()) strncpy(IOCnfg.targTCP.tlsDsaPrivateKeyPassPhrase, password.c_str(), TMWTARG_CRYPTO_PASSPHRASE_LEN - 1);
	}
}

VOID Interface::stop()
{
	for (auto it = Interface::global().sessionMap().begin(); it != Interface::global().sessionMap().end(); ++it)
	{
		// close all sessions.
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nstop:: close session for Equipment(%s)\n") % it->first;
		if (it->second.session == TMWDEFS_NULL)
			continue;

		mdnpsesn_closeSession(it->second.session);
		it->second.session = TMWDEFS_NULL;

		// close channel.
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nstop:: close channel for Equipment(%s)\n") % it->first;
		dnpchnl_closeChannel(it->second.channel);
	}

	Interface::global().sessionMap().clear();

	DevIOScopedLock sl(m_allBlocListMutex);
	m_allBlocList.clear();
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

bool Interface::timeForIntegrity(SessionStruct& sessionStruct)
{
	TMWTYPES_MILLISECONDS time;
	time = tmwtarg_getMSTime();
	if (time >= (sessionStruct.lastIntegrityPoll + m_integrityInterval))
	{
		sessionStruct.lastIntegrityPoll = time;
		return true;
	}
	
	return false;
}

bool Interface::timeForUpdateKey(SessionStruct& sessionStruct)
{
	TMWTYPES_MILLISECONDS time;
	time = tmwtarg_getMSTime();
	ULONG updateKeyInterval = sessionStruct.saInfo.updateKeyInterval;
	if (time >= (sessionStruct.lastUpdateKey + updateKeyInterval))
	{
		sessionStruct.lastUpdateKey = time;
		return true;
	}

	return false;
}

#if TMWCNFG_SUPPORT_DIAG
void Interface::messageCallback(const TMWDIAG_ANLZ_ID *anlzId, const TMWTYPES_CHAR *msg)
{
	TMWDIAG_ID id = anlzId->sourceId;
	if ((Interface::global().m_traceMask) <= 1 &&
		!(TMWDIAG_ID_ERROR & id))
		return;

	if ((Interface::global().m_traceMask) <= 2 && 
		!(TMWDIAG_ID_ERROR & id) && 
		!(TMWDIAG_ID_TARGET & id))
		return;

	DevIO::kit::ScreenMsg((TMWDIAG_ID_ERROR & id) ? DEVIO_SCR_RED : DEVIO_SCR_BLACK, "%s") % msg;
}
#endif

DWORD Interface::pushAllRequests(LPVOID unused)
{
	while (!m_stopThreads)
	{	
		for (auto it = Interface::global().sessionMap().begin(); it != Interface::global().sessionMap().end(); ++it)
		{
			SessionStruct& sessionStruct = it->second;
			if (sessionStruct.session == TMWDEFS_NULL
				|| sessionStruct.session->online == TMWSESN_STAT_OFFLINE
				|| sessionStruct.session->online == TMWSESN_STAT_ERROR)
				continue;

			if (sessionStruct.dualEndPointEnabled)
				continue;

			if (sessionStruct.discoverRequest)
				continue;

			if (sessionStruct.useSecureAuthentication && timeForUpdateKey(sessionStruct))
			{
				std::string equipmentAddress(it->first.c_str());
				// Both devices also need to be provided with a pre-shared private Update Key.
				if (it->second.saInfo.updateKeyChangeSym)
				{
					// register a callback function to complete the remote update process
					it->second.SArequest.pUserCallbackParam = (void*)it->first.c_str();
					it->second.SArequest.pUserCallback = &SecureAuthentification::updateKeySymCallback;
					SecureAuthentification::symmetricUpdateKey(it->second, equipmentAddress);
				}
				else
				{
					// register a callback function to complete the remote update process
					it->second.SArequest.pUserCallbackParam = (void*)it->first.c_str();
					it->second.SArequest.pUserCallback = &SecureAuthentification::updateKeyAsymCallback;
					SecureAuthentification::asymmetricUpdateKey(it->second, equipmentAddress);
				}
			}	

			if (m_periodiqueRequests)
			{
				// Integrity Class Poll ( class0, class1, class2, class3)
				if (timeForIntegrity(sessionStruct))
				{
					mdnpbrm_integrityPoll(&sessionStruct.request);

					// Store any data that is on the data base queue.
					while (tmwdb_storeEntry(TMWDEFS_TRUE))
						;
				}
			}	
		}

		tmwtarg_sleep(m_eventPeriod);
	}
	return 0;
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

void Interface::getAllBlocList(AllBlocList& allBlocList)
{
	DevIOScopedLock sl(Interface::m_allBlocListMutex);
	std::swap(Interface::m_allBlocList, allBlocList);
}

DWORD Interface::pushAllData(LPVOID unused)
{
	while (!m_stopThreads)
	{
		bool hasMessages = executeDelayedWrites();
		if (hasMessages)
		{
			AllBlocList allBlocList;
			getAllBlocList(allBlocList); // Récupérer la liste des bloc
			for (AllBlocList::iterator it = allBlocList.begin(); it != allBlocList.end(); ++it)
			{
				BlocList& blocListe = it->second;
				for (BlocList::iterator it2 = blocListe.begin(); it2 != blocListe.end(); ++it2)
				{
					BlocPtr bloc = it2->second;
					if (bloc.get() == 0 || bloc->request.get() == 0 || bloc->request->usNumberOfData == 0)
						continue;

					//UNSOLLICITED_READ BLOC
					EventUnsollData::readBloc(bloc);
				}
			}

			getAllBlocList(allBlocList); // La remettre à sa place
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
	e_DEVIO_Status usErreur = (e_DEVIO_Status)DevIOOpen((PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str());

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2021 DNP3 %s") % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if (usErreur != DEVIO_OK) throw InitError::create("Error: Initialization error");
}
Interface::Initializer::~Initializer()
{
	tmwappl_closeApplication(Interface::global().m_applContext, TMWDEFS_FALSE);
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
	: m_channelProcessingThread(channelProcessingThread)
	, m_stopChannelProcessing(false)
{
	m_channelProcessingThread.start(this, &ChannelInitializer::channelProcessing);
}

Interface::ChannelInitializer::~ChannelInitializer()
{
	DEVIO_SRV_SEND req = { 0 };
	char * nameMbxEvent = DevIOGetNameMbxEvent((PSZ)Interface::global().internalName().c_str());
	DevIOReqSendL(nameMbxEvent, DEVIO_RID_STOP, &req, sizeof req, 0);

	m_stopChannelProcessing = true;
	m_channelProcessingThread.wait();
}

DWORD Interface::ChannelInitializer::channelProcessing(LPVOID unused)
{
	char * nameMbxEvent = DevIOGetNameMbxEvent((PSZ)Interface::global().internalName().c_str());
	e_DEVIO_Status usErreur;

	do {
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_WAIT);

		if (usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL)
		{
			try
			{
				switch (channelData->sStatus.usChannel)
				{
				case DEVIO_OK:
				case DEVIO_DISCONNECTION:
					break;
				case DEVIO_INCOMING_CALL:
					DevIOScreenMsg(DEVIO_SCR_BLACK, "\n sStatus.usChannel INCOMING_CALL");
					break;
				default:
					DevIOScreenMsg(DEVIO_SCR_BLACK, "\n sStatus.usChannel %u", channelData->sStatus.usChannel);
					break;
				}
			}
			catch (ServNT::Error &e)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing channel event from %s\n %s")
					% channelData.source()
					% e;
			}
		}
		else if (usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_STOP)
		{
			break;
		}
	} while (!m_stopChannelProcessing);

	return 0;
}
}}
