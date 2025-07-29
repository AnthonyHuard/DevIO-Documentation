//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 26444 26812)
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/EventConnect.h"
#include "BACnetIE/EventReadWriteData.h"
#include "BACnetIE/EventReadHistorical.h"
#include "BACnetIE/EventReadWriteFile.h"
#include "BACnetIE/EventDiscovery.h"
#include "BACnetIE/EventChannel.h"
#include "BACnetIE/DataLinkLayer.h"
#include "BACnetIE/ChannelIP.h"
#include "BACnetIE/Logger.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h> 
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include <memory>

namespace DevIO { namespace BACnetIE {

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::szVersion = "V1.10";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeLogLevel,					"-LOGLEVEL",		DEVIO_PARAMETER_NUMBER( 1 ) },

	// Paramètres de l'interface équipement
	{ ParamIeRouterBusyTimeout,			"-RBT",				DEVIO_PARAMETER_NUMBER( 30000 ) },
	{ ParamIeUdpPort,					"-UDP",				DEVIO_PARAMETER_NUMBER( 0xBAC0 ) },
	{ ParamIeBindIP,					"-BIND",			"" },
	{ ParamIeHistoChunkSize,			"-HCS",				DEVIO_PARAMETER_NUMBER( 1000 ) },
	{ ParamIeAddressType,				"-AT",				"InstanceNumberDec" },
	{ ParamIeNAT,						"-NAT",				"" },
	{ ParamIeBBMD,						"-BBMD",			"" },
	{ ParamIeNatMap,					"-NATMAP",			DevIOParameterDescription::NoValue },
	{ ParamIePortForward,				"-PFW",				"" },
	{ ParamIeDeviceObjectIdentifier,	"-DOI",				DEVIO_PARAMETER_NUMBER( 0xDEF10 ) },
	{ ParamIeDeviceObjectName,			"-DON",				"DevIO" },
	{ ParamIeDeviceObjectSegTimeout,	"-DST",				DEVIO_PARAMETER_NUMBER( 5000 ) },
	{ ParamIeNoUnsolAlarmHistorical,	"-NOUAH",			DevIOParameterDescription::NoValue },
	{ ParamIeNoUnsolAlarmCnx,			"-NOUAC",			DevIOParameterDescription::NoValue },
	{ ParamIeForceUnsolAlarmCnx,		"-FUAC",			DevIOParameterDescription::NoValue },
	{ ParamIeMaxClockDifference,		"-MCD",				DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamIeMaxBvlcLength,				"-BVLC",			DEVIO_PARAMETER_NUMBER(2000) },
	{ ParamIeMaxNpduLength,				"-NPDU",			DEVIO_PARAMETER_NUMBER(2000) },
	{ ParamIeUUID,						"-UUID",			"b7a15e4b-aa18-4a40-938e-cb6a22a079bd"},
	{ ParamIeDirectConnectBindURI,		"-DURI",			"wss://+:443/api/devio/bacnet/sc/direct"},
	{ ParamIeAllowDirectConnections,	"-DC",				DevIOParameterDescription::NoValue },
	{ ParamIeNoIP,						"-NIP",				DevIOParameterDescription::NoValue },
	{ ParamIeCloseSecureConnexion,		"-CSC",				DevIOParameterDescription::NoValue },
	{ ParamIeReconnexionRetry,			"-R",				DevIOParameterDescription::NoValue },
	{ ParamIeReconnexionDelay,			"-RD",				DEVIO_PARAMETER_NUMBER(30000) },
	{ ParamIeReconnexionRetryCount,		"-RC",				DEVIO_PARAMETER_NUMBER(1) },
	{ ParamIeBacnetPacketCount,			"-PC",				DEVIO_PARAMETER_NUMBER(10) },

	// Paramètres de l'interface équipement, ou des équipements
	{ ParamIeEqInactivityTimeout,		"-IT",				DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamIeEqProposedWindowSize,		"-PWSZ",			DEVIO_PARAMETER_NUMBER( 1 ) },
	{ ParamIeEqBlocMaxSize,				"-BMS",				DEVIO_PARAMETER_NUMBER( 40 ) },
	{ ParamIeEqDiscoMaxSize,			"-DMS",				DEVIO_PARAMETER_NUMBER( 20 ) },
	{ ParamIeEqDiscoBloc,				"-DB",				DevIOParameterDescription::NoValue },
	{ ParamIeEqDiscoDataPeriod,			"-DDP",				DEVIO_PARAMETER_NUMBER( 1000 ) },
	{ ParamIeEqDiscoHistoAlarmPeriod,	"-DHP",				DEVIO_PARAMETER_NUMBER( 1000 ) },
	{ ParamIeEqDiscoStringSize,			"-DSS",				DEVIO_PARAMETER_NUMBER( 128 ) },
	{ ParamIeEqDiscoWithDesc,			"-DESC",			DevIOParameterDescription::NoValue },
	{ ParamIeEqDiscoIHDC,				"-IHDC",			DevIOParameterDescription::NoValue },
	{ ParamIeEqDiscoNoEventState,		"-NOEVS",			DevIOParameterDescription::NoValue },
	{ ParamIeEqCurrentUser,				"-CU",				DevIOParameterDescription::NoValue },
	{ ParamIeEqAcceptUntrusted,			"-AU",				DevIOParameterDescription::NoValue },
	{ ParamIeDefaultSecureProtocols,	"-DSP",				DevIOParameterDescription::NoValue },
	{ ParamIeEqCertName,				"-CN",				""},

	// Paramètres de l'équipement
	{ ParamEqIP,						"-IP" },
	{ ParamEqSC,						"-SC",				""},
	{ ParamEqEndpointPATH,				"-PATH",			""},
	{ ParamEqReadArrayOnebyOne,			"-AOBO",			DevIOParameterDescription::NoValue },
	{ ParamEqNoConnectAtStart,			"-NCS",				DevIOParameterDescription::NoValue },

	// Adresses des données
	{ ParamDataObjectType,				"-OT" },
	{ ParamDataObjectNumber,			"-ON" },
	{ ParamDataPropertyIdentifier,		"-PI" },
	{ ParamDataPropertyArrayIndex,		"-PAI" },

	// Paramètres des données
	{ ParamDataPropertyType,			"-PT" },
	{ ParamDataWritePriority,			"-WP" },
	{ ParamDataReadReliability,			"-RR",				DevIOParameterDescription::NoValue },

	// Adresses des données historiques
	{ ParamHistoValue,					"-HV",				DevIOParameterDescription::NoValue },
	{ ParamHistoAlarm,					"-HA",				DevIOParameterDescription::NoValue },
	{ ParamHistoValueIsAlarm,			"-HVA",				DevIOParameterDescription::NoValue },

	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_layerStackMode( DirectMode )
	, m_stopChannelProcessing( false )
	, m_currentUser(false)
	, m_acceptUntrusted(false)
	, m_allowDirectConnections(false)
	, m_noIP(false)
	, m_defaultSecureProtocols(false)
	, m_closeSecureConnexion(false)
	, m_reconnexionRetry(false)
	, m_channelIP( 0 )
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		LoggerDevIO( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2008 BACNET %s" ) % szVersion;

		setupBinPath();

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError();
		}

		Initializer initializer(m_szInternalName, m_szServerName);

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();
		m_closeSecureConnexion = parameters[ParamIeCloseSecureConnexion].in(argc, argv).isSet();
		m_reconnexionRetry = parameters[ParamIeReconnexionRetry].in(argc, argv).isSet();
		parameters[ParamIeReconnexionDelay].in(argc, argv).getValue(m_reconnexionDelay);
		parameters[ParamIeReconnexionRetryCount].in(argc, argv).getValue(m_reconnexionRetryCount);
		parameters[ParamIeBacnetPacketCount].in(argc, argv).getValue(m_bacnetPacketCount);

		unsigned short logLevel;
		if ( !parameters[ ParamIeLogLevel ].in(argc, argv).getValue( logLevel ) )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError();
		}
		else
		{
			Logger::maxLevel = static_cast<Logger::Level>(logLevel);
		}

		// Démarrer les threads
		DevIOTimerInit(TRUE);
		eventManager.startEventProcessing();
		m_channelProcessingThread.start(this, &Interface::channelProcessing);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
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

					case DEVIO_RID_FILE:
						// lecture/écriture de fichier
						eventManager.pushEvent( new EventReadWriteFile( request ) );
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

		// Arrêter les threads
		eventManager.stopEventProcessing();
		m_stopChannelProcessing = true;
		m_channelProcessingThread.wait();

		try
		{
			equipments.clear();
			layerStacks.clear();

			if (m_channelIP)
			{
				m_channelIP->disconnect();
				delete m_channelIP;
				m_channelIP = 0;
			}

			if (m_webSocketDirectConnect)
			{
				m_webSocketDirectConnect->stop();
				delete m_webSocketDirectConnect;
				m_webSocketDirectConnect = 0;
			}

			for (ChannelSCMap::const_iterator it = m_channelSCMap.begin(); it != m_channelSCMap.end(); ++it)
			{
				if (it->second->connected()) it->second->websocketClose();
			}
			clearChannelSc();
		}
		catch ( Error & )
		{
		}

		DevIOTimerUninit();
	}
	catch (const InitError &)
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(5000);
	}
}

ChannelSC::Ptr Interface::findOrCreateChannelSc(const std::string & equipmentAddress, const Address& urlAddressP, const Address& urlAddressF)
{
	typedef std::pair<ChannelSCMap::iterator, bool> InsertResult;
	InsertResult result = m_channelSCMap.insert(ChannelSCMap::value_type(urlAddressP.urlEndpoint, ChannelSC::Ptr()));
	if (result.second)
		result.first->second.reset(new ChannelSC(urlAddressP, urlAddressF));

	if (result.first->second->bacnetSecureEquipments.find(equipmentAddress) == result.first->second->bacnetSecureEquipments.end())
	{
		// La liste des équipements utilisant le même URL Endpoint
		result.first->second->bacnetSecureEquipments.insert(equipmentAddress);
	}

	return result.first->second;
}

ChannelSC::Ptr Interface::findChannelSc(const std::string& urlEndpoint) const
{
	ChannelSCMap::const_iterator it = m_channelSCMap.find(urlEndpoint);
	if (it != m_channelSCMap.end())
		return it->second;

	return ChannelSC::Ptr();
}

void Interface::eraseChannelSc(const std::string& urlEndpoint)
{
	m_channelSCMap.erase(urlEndpoint);
}

void Interface::clearChannelSc()
{
	m_channelSCMap.clear();
}

VOID Interface::setupBinPath()
{
	HKEY hKey;
	LONG rc = RegOpenKeyEx( HKEY_LOCAL_MACHINE,
		"Software\\TECHNILOG\\DevIOParameters",
		0,
		KEY_QUERY_VALUE,
		&hKey );

	if ( rc != ERROR_SUCCESS )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Can't open HKLM\\Software\\TECHNILOG\\DevIOParameters");
		throw InitError();
	}

	DWORD size = 0;
	rc = RegQueryValueEx( hKey, "PATH_BIN", 0, 0, 0, &size );

	if ( rc != ERROR_SUCCESS && rc != ERROR_MORE_DATA )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError();
	}

	std::auto_ptr<char> buffer( new char[ size ] );

	rc = RegQueryValueEx(   hKey,
							"PATH_BIN",
							0,
							0,
							reinterpret_cast<BYTE *>( buffer.get() ),
							&size );

	if ( (rc != ERROR_SUCCESS) || (size < 1) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError();
	}

	m_binPath = std::string(buffer.get(), size - 1);

	if ( !m_binPath.empty() && *m_binPath.rbegin() != '\\' )
	{
		m_binPath += '\\';
	}

	RegCloseKey(hKey);
}

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;

	if ( !parameters[ ParamIeRouterBusyTimeout ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_routerBusyToNetworkTimeout ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	if ( !parameters[ ParamIeUdpPort ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_udpPort ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	std::string bindIP;
	std::string anIpAndPort;
	if ( !parameters[ ParamIeBindIP ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( anIpAndPort ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}
	else if ( !anIpAndPort.empty() )
	{
		try
		{
			bindIP = Address::makeFromIpAndPort(anIpAndPort, m_udpPort).adr.substr(0, 4);
		}
		catch ( Error & e )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n %s") % e;
			setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
			return;
		}
	}

	if ( !parameters[ ParamIeHistoChunkSize ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_historicalChunkSize ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	std::string addressType;
	if ( !parameters[ ParamIeAddressType ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( addressType ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	if ( addressType == "ObjectName" )
	{
		m_equipmentAddressType = AddressIsObjectName;
	}
	else if ( addressType == "InstanceNumberHex" )
	{
		m_equipmentAddressType = AddressIsInstanceNumberHex;
	}
	else if ( addressType == "InstanceNumberDec" )
	{
		m_equipmentAddressType = AddressIsInstanceNumberDec;
	}
	else if ( addressType == "ObjectIdentifierHex" )
	{
		m_equipmentAddressType = AddressIsObjectIdentifierHex;
	}
	else if ( addressType == "ObjectIdentifierDec" )
	{
		m_equipmentAddressType = AddressIsObjectIdentifierDec;
	}
	else
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	if ( !parameters[ ParamIeNAT ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( anIpAndPort ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}
	else if ( !anIpAndPort.empty() )
	{
		m_layerStackMode = NatMode;

		try
		{
			m_publicIP = Address::makeFromIpAndPort(anIpAndPort, m_udpPort).adr;
		}
		catch ( Error & e )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n %s") % e;
			setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
			return;
		}

		if ( parameters[ ParamIeNatMap ]
			.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
			.isSet() )
		{
			unsigned short setupNatMapResult = natMap.setup( m_dataBasePath, m_szInternalName );
			if (setupNatMapResult != DEVIO_OK)
			{
				setupRequest->sHeader.sStatus.usEquipmentInterface = setupNatMapResult;
				return;
			}
		}
	}

	std::string portForwardIP;
	if ( !parameters[ ParamIePortForward ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( anIpAndPort ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}
	else if ( !anIpAndPort.empty() )
	{
		try
		{
			portForwardIP = Address::makeFromIpAndPort(anIpAndPort, m_udpPort).adr;
		}
		catch ( Error & e )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n %s") % e;
			setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
			return;
		}
	}

	// With BACnet/SC, BBMDs and their configuration are unnecessary.
	if ( !parameters[ ParamIeBBMD ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( anIpAndPort ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}
	else if ( !anIpAndPort.empty() )
	{
		if ( m_layerStackMode == NatMode )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter: %s and %s are mutually exclusive")
				% parameters[ ParamIeNAT ].key
				% parameters[ ParamIeBBMD ].key;
			setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
			return;
		}

		try
		{
			m_publicIP = Address::makeFromIpAndPort(anIpAndPort, m_udpPort).adr;
		}
		catch ( Error & e )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n %s") % e;
			setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
			return;
		}

		unsigned short setupBbmdResult = bbmd.setup( m_dataBasePath, m_szInternalName );
		if ( setupBbmdResult != DEVIO_OK )
		{
			setupRequest->sHeader.sStatus.usEquipmentInterface = setupBbmdResult;
			return;
		}
	}

	unsigned long deviceObjectInstanceNumber;
	if ( !parameters[ ParamIeDeviceObjectIdentifier ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( deviceObjectInstanceNumber ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	std::string deviceObjectName;
	if ( !parameters[ ParamIeDeviceObjectName ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( deviceObjectName ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	m_noUnsolAlarmHistorical = parameters[ParamIeNoUnsolAlarmHistorical].in((PCSTR) setupRequest->sEquipmentInterface.aucArguments).isSet();
	m_noUnsolAlarmCnx = parameters[ParamIeNoUnsolAlarmCnx].in((PCSTR)setupRequest->sEquipmentInterface.aucArguments).isSet();
	m_forceUnsolAlarmCnx = parameters[ParamIeForceUnsolAlarmCnx].in((PCSTR)setupRequest->sEquipmentInterface.aucArguments).isSet();

	serverDeviceObject.setIdentity(deviceObjectInstanceNumber, deviceObjectName);

	unsigned long deviceObjectSegTimeout;
	if ( !parameters[ ParamIeDeviceObjectSegTimeout ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( deviceObjectSegTimeout ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	serverDeviceObject.setApduParameters( setupRequest->sEquipmentInterface.ulTimeOut, deviceObjectSegTimeout, static_cast<unsigned char>(setupRequest->sEquipmentInterface.usMaxRetry) );

	if ( !parameters[ ParamIeMaxClockDifference ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_maxClockDifference ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	if ( !parameters[ ParamIeEqInactivityTimeout ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_inactivityTimeout ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	if ( !parameters[ ParamIeEqProposedWindowSize ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_proposedWindowSize ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	if ( !parameters[ ParamIeEqBlocMaxSize ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_blocMaxSize ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	if ( !parameters[ ParamIeEqDiscoMaxSize ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_discoMaxSize ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	m_discoBloc = parameters[ ParamIeEqDiscoBloc ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	if ( !parameters[ ParamIeEqDiscoDataPeriod ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_discoveryDataPeriod ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	if ( !parameters[ ParamIeEqDiscoHistoAlarmPeriod ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_discoveryHistoAlarmPeriod ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	if ( !parameters[ ParamIeEqDiscoStringSize ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_discoveryStringSize ) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}
	m_discoWithDesc = parameters[ParamIeEqDiscoWithDesc].in((PCSTR) setupRequest->sEquipmentInterface.aucArguments).isSet();
	m_discoIhdc = parameters[ParamIeEqDiscoIHDC].in((PCSTR) setupRequest->sEquipmentInterface.aucArguments).isSet();
	m_discoNoEventState = parameters[ParamIeEqDiscoNoEventState].in((PCSTR) setupRequest->sEquipmentInterface.aucArguments).isSet();
	
	m_defaultSecureProtocols = parameters[ParamIeDefaultSecureProtocols].in((PCSTR)setupRequest->sEquipmentInterface.aucArguments).isSet();
	parameters[ParamIeMaxBvlcLength]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.getValue(m_maxBvlcLength);

	parameters[ParamIeMaxNpduLength]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.getValue(m_maxNpduLength);

	parameters[ParamIeEqCertName]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.getValue(m_certName);

	parameters[ParamIeDirectConnectBindURI]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.getValue(m_directConnectBindURI);

	std::string sUUID;
	parameters[ParamIeUUID]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.getValue(sUUID);
	for (unsigned int i = 0; i < sUUID.length(); i += 2)
	{
		std::string byUUID = sUUID.substr(i, 2);

		unsigned short uuid;
		std::istringstream iss(byUUID);
		iss >> std::hex >> uuid;
		m_uuid += static_cast<unsigned char>(uuid & 0xFF);
	}
	

	m_currentUser = parameters[ParamIeEqCurrentUser].in((PCSTR)setupRequest->sEquipmentInterface.aucArguments).isSet();
	m_acceptUntrusted = parameters[ParamIeEqCurrentUser].in((PCSTR)setupRequest->sEquipmentInterface.aucArguments).isSet();
	m_allowDirectConnections = parameters[ParamIeAllowDirectConnections].in((PCSTR)setupRequest->sEquipmentInterface.aucArguments).isSet();

	// BACnet SC Connexions entrantes
	UUID uuid;
	// creation of UUIDs using the MAC address of a machine's Ethernet card.
	// shall be persistently stored across device restarts, and shall not change over the entire lifetime of a device.
	RPC_STATUS status = UuidCreateSequential(&uuid);
	// status == RPC_S_UUID_LOCAL_ONLY
	// the originating computer does not have an ethernet/token ring (IEEE 802.x) address.
	for (int i = 2; i < 8; i++)
		m_vmac += uuid.Data4[i] & 0xFF;

	if (m_allowDirectConnections)
	{
		try
		{
			m_webSocketDirectConnect = new WebSocketDirectConnect(m_directConnectBindURI, m_vmac, m_uuid,
				m_maxBvlcLength, m_maxNpduLength);
			ULONG retCode = m_webSocketDirectConnect->initHttpListener();
			if (retCode != NO_ERROR)
			{
				setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_NO_OK;
				return;
			}
		}
		catch (Error& e)
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n %s") % e;
			setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_NO_OK;
			return;
		}
	}

	m_noIP = parameters[ParamIeNoIP].in((PCSTR)setupRequest->sEquipmentInterface.aucArguments).isSet();
	// BACnet IP
	if (!m_noIP && !m_channelIP)
	{
		try
		{
			m_channelIP = new ChannelIP(portForwardIP, bindIP);
			m_channelIP->connect();
		}
		catch ( Error & e )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n %s") % e;
			setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_NO_OK;
			return;
		}
	}

	if (setupRequest.length() >= sizeof DEVIO_SRV_INIT_INTERFACE_EQ)
	{
		// on a des équipments et on peut regarder dans setupRequest
		for (USHORT i = 0; i < setupRequest->usNumberOfEquipment; ++i)
		{
			DEVIO_SRV_EQUIPMENT& eq = setupRequest->sEquipment[i];

			std::string equipmentAddress((PSZ)eq.aucAddress);
			std::string equipmentCallAddress((PSZ)eq.aucEquipmentCallAddress);
			std::string equipmentParameters((PSZ)eq.aucParameters);

			DevIOParameter noConnectAtStartParam =
				Interface::global().parameters[Interface::ParamEqNoConnectAtStart]
				.in(equipmentParameters.c_str());
			if (noConnectAtStartParam.isSet())
				continue;

			DevIOParameter secureConnectParam =
				Interface::global().parameters[Interface::ParamEqSC]
				.in(equipmentParameters.c_str());
			if (!secureConnectParam.isSet())
				continue;

			std::string connectionType;
			if (!secureConnectParam.getValue(connectionType))
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Bad parameters: \"%s\" in %s")
					% equipmentParameters
					% equipmentAddress;
				continue;
			}

			bool direct = false;
			if (strcmp(connectionType.c_str(), "D") == 0)
				direct = true;

			bool addressResolution = false;
			if (strcmp(connectionType.c_str(), "R") == 0)
				addressResolution = true;

			bool currentUser = Interface::global().currentUser();
			if (!currentUser)
			{
				currentUser = Interface::global().parameters[Interface::ParamIeEqCurrentUser]
					.in(equipmentParameters.c_str())
					.isSet();
			}

			bool acceptUntrusted = Interface::global().acceptUntrusted();
			if (!acceptUntrusted)
			{
				acceptUntrusted = Interface::global().parameters[Interface::ParamIeEqAcceptUntrusted]
					.in(equipmentParameters.c_str())
					.isSet();
			}

			std::string certName = Interface::global().certName();
			if (certName.empty())
			{
				Interface::global().parameters[Interface::ParamIeEqCertName]
					.in(equipmentParameters.c_str())
					.getValue(certName);
			}

			// URL Endpoint Bacnet/SC
			std::string path;
			Interface::global().parameters[Interface::ParamEqEndpointPATH]
				.in(equipmentParameters.c_str())
				.getValue(path);

			Address urlEndpointAddressP;
			if (eq.aucCallAddress[0][0] != '\0')
			{
				std::string port;
				std::string ip;
				boost::smatch mr;
				size_t found = 0;
				std::string callAddress((PSZ)eq.aucCallAddress[0]);
				if (boost::regex_match(callAddress, mr, boost::regex("-TCP S ([^ ]+) ?([0-9]+)?")) ||
					boost::regex_match(callAddress, mr, boost::regex("([^ ]+):([0-9]+)")) ||
					boost::regex_match(callAddress, mr, boost::regex("([^ ]+)")))
				{
					ip = mr[1].str();
					port = mr[2].str();
				}
				else
					continue;

				std::stringstream hubUrlEndpoint;
				hubUrlEndpoint << ip << ":" << (port.empty() ? "443" : port) << path;
				try
				{
					urlEndpointAddressP = Address::makeFromUrlEndpoint(
						hubUrlEndpoint.str(),
						certName,
						currentUser,
						acceptUntrusted);
				}	
				catch (ErrorBadIpAddress& e)
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n %s in %s")
						% e
						% equipmentAddress;
					continue;
				}
			}

			if (urlEndpointAddressP.urlEndpoint.empty())
				continue;

			Address urlEndpointAddressF;
			if (eq.aucCallAddress[1][0] != '\0')
			{
				std::string port;
				std::string ip;
				boost::smatch mr;
				size_t found = 0;
				std::string callAddress((PSZ)eq.aucCallAddress[1]);
				if (boost::regex_match(callAddress, mr, boost::regex("-TCP S ([^ ]+) ?([0-9]+)?")) ||
					boost::regex_match(callAddress, mr, boost::regex("([^ ]+):([0-9]+)")) ||
					boost::regex_match(callAddress, mr, boost::regex("([^ ]+)")))
				{
					ip = mr[1].str();
					port = mr[2].str();
				}
				else
					continue;

				std::stringstream hubUrlEndpoint;
				hubUrlEndpoint << ip << ":" << (port.empty() ? "443" : port) << path;
				try
				{
					urlEndpointAddressF = Address::makeFromUrlEndpoint(
						hubUrlEndpoint.str(),
						certName,
						currentUser,
						acceptUntrusted);
				}
				catch (ErrorBadIpAddress& e)
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n %s in %s")
						% e
						% equipmentAddress;
					continue;
				}
			}

			ChannelSC::Ptr channelSC = findOrCreateChannelSc(
				equipmentAddress,
				urlEndpointAddressP,
				urlEndpointAddressF);

			if (channelSC->connected()) continue;
			channelSC->webSocketConnect("", direct ? false : true);
		}
	}
	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
}

void Interface::connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	if ( connectRequest->usNumberOfEquipment != 1 )
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		LoggerDevIO(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	switch ( connectRequest->sIoCtrl.usClass )
	{
		case DEVIO_CNX:
		{
			connectRequest->sEquipment[0].sStatus.iFreeCodification = DEVIO_NO_ANSWER;
			eventManager.pushEvent( new EventConnect(connectRequest) );
			break;
		}

		case DEVIO_DISCNX:
		{
			eventManager.pushEvent( new EventDisconnect(connectRequest) );
			break;
		}

		default:
			LoggerDevIO(DEVIO_SCR_RED, "\n Unsupported request");
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}

DWORD Interface::channelProcessing(LPVOID unused)
{
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) m_szInternalName.c_str() );
	e_DEVIO_Status usErreur;
	
	do
	{
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_NO_WAIT );
		
		if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL  )
		{
			eventManager.pushEvent( new EventChannel(channelData) );
		}
	}
	while ( !m_stopChannelProcessing );

	return 0;
}


//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	LoggerDevIO(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError();
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

} }
