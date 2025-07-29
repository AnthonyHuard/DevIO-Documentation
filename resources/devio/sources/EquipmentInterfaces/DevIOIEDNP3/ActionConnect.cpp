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

#include "stdafx.h"
#include "ActionConnect.h"
#include "Equipment.h"

namespace DevIO { namespace DNP3IE {
// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action(equipment)
	, m_connectRequest(connectRequest)
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::processEvent(const EventTimerEquipment& evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : action time out") % m_equipment.id;
	m_equipment.stopTimer();

	auto it = Interface::global().sessionMap().find(m_equipment.id.equipmentAddress);
	if (it == Interface::global().sessionMap().end())
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		return Failed;
	}

	// close session.
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): close session \n") % m_equipment.id;
	if (it->second.session == TMWDEFS_NULL)
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		return Failed;
	}

	mdnpsesn_closeSession(it->second.session);
	it->second.session = TMWDEFS_NULL;
	// close channel.
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): close channel \n") % m_equipment.id;
	dnpchnl_closeChannel(it->second.channel);
	Interface::global().sessionMap().erase(m_equipment.id.equipmentAddress);

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	m_equipment.setConnected(false);
	return Failed;
}

Action::Result ActionConnect::start()
{
	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);

	if (m_equipment.connected() && m_connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") 
			% m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}
	else
	{
		// equipment not connected && DNP3 session already opened
		auto it = Interface::global().sessionMap().find(m_equipment.id.equipmentAddress);
		if (it != Interface::global().sessionMap().end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) : DNP3 Session already opened")
				% m_equipment.id;

			SessionStruct& sessionStruct = it->second;
			if (sessionStruct.session == TMWDEFS_NULL
				|| sessionStruct.session->online == TMWSESN_STAT_OFFLINE
				|| sessionStruct.session->online == TMWSESN_STAT_ERROR)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : DNP3 Session OFFLINE/ERROR")
					% m_equipment.id;
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				m_equipment.setConnected(false);
				return Failed;
			}

			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			m_equipment.setConnected(true);
			return Completed;
		}

		// equipment not connected && DNP3 session not found
		boost::smatch mr;
		if (!boost::regex_match(m_equipment.id.equipmentAddress, mr, boost::regex("[0-9]+\\/[0-9]+\\/?([A-Za-z0-9]+)?")))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error in equipment address format")
				% m_equipment.id;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			m_equipment.setConnected(false);
			return Failed;
		}

		// Open DNP3 shannel & session.
		if (!openDNP3session())
		{
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			m_equipment.setConnected(false);
			return Failed;
		}
	}
	
	if (m_equipment.dual())
	{
		m_equipment.setConnected(true);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	m_equipment.startTimer();
	return StillActive;
}

Action::Result ActionConnect::processEvent(const EventCallbackConnect& event)
{
	m_equipment.stopTimer();

	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

bool ActionConnect::ioCnfg(TMWTARGIO_CONFIG& IOCnfg)
{
	boost::smatch mr;
	if (!boost::regex_match(m_equipment.id.equipmentCallAddress, mr, boost::regex("\\-([^ ]+) S ([^ ]+) ([0-9]+)")))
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
	strcpy(reinterpret_cast<char*>(IOCnfg.targTCP.chnlName), m_equipment.id.equipmentCallAddress.c_str());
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
	if (m_equipment.dual())
	{
		/* Configure the channel for Dual End Point mode
		 * Which is both a Client AND Server
		 * It will both listen and try to connect to the remote device when
		 * it has data to send. This mode should be used on both ends.
		 */

		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Open DNP3 channel TMWTARGTCP_MODE_DUAL_ENDPOINT")
			% m_equipment.id;
		IOCnfg.targTCP.mode = TMWTARGTCP_MODE_DUAL_ENDPOINT;
		IOCnfg.targTCP.dualEndPointIpPort = dnp3Port;
		IOCnfg.targTCP.ipPort = m_equipment.dualListener();
	}
	else if (isUdp)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Open DNP3 channel TMWTARG_UDP_PORT_ANY")
			% m_equipment.id;
		IOCnfg.targTCP.mode = TMWTARGTCP_MODE_UDP;
		IOCnfg.targTCP.destUDPPort = dnp3Port;
		IOCnfg.targTCP.localUDPPort = m_equipment.localUdpPort();
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Open DNP3 channel TMWTARGTCP_MODE_CLIENT")
			% m_equipment.id;
		IOCnfg.targTCP.ipPort = dnp3Port;
	}

	// Polled or Event Driven Receive TCP / UDP data mode
	IOCnfg.targTCP.polledMode = TMWDEFS_FALSE;
	// TLS Configuration
	IOCnfg.targTCP.useTLS = isTls ? TMWDEFS_TRUE : TMWDEFS_FALSE;
	if (isTls) initTls(IOCnfg);
	return true;
}

bool ActionConnect::openDNP3session()
{
	SessionStruct sessionStruct;
	sessionStruct.dualEndPointEnabled = m_equipment.dual();
	sessionStruct.useSecureAuthentication = m_equipment.saInfo().enabled;
	// DNP3-SA.
	// Using SA does not preclude using Transport Layer Security (TLS).
	if (sessionStruct.useSecureAuthentication)
		sessionStruct.saInfo = m_equipment.saInfo();

	TMWTARGIO_CONFIG IOCnfg;
	if (!ioCnfg(IOCnfg)) return false;
	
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Failed to open DNP3 channel") 
			% m_equipment.id;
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
		if (!boost::regex_match(m_equipment.id.equipmentAddress, mr, boost::regex("([0-9]+)\\/([0-9]+)\\/?([A-Za-z0-9]+)?")))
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
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Failed to open DNP3 session") % m_equipment.id.equipmentAddress;
			return false;
		}

#if DNPCNFG_SUPPORT_AUTHENTICATION
		if (sessionStruct.useSecureAuthentication)
		{
			// A user is identified by a 16 - bit user number.
			// User Update Key, used to encrypt/decrypt Session Keys when sending from master to Outstation
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s): Add DNP Authentication User") % m_equipment.id.equipmentAddress;
			if (!SecureAuthentification::addAuthUser(sessionStruct, sesnConfig.authConfig.operateInV2Mode, m_equipment.id.equipmentAddress))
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Exception in open DNP3 session\n%s")
			% m_equipment.id.equipmentAddress
			% e.what();
		return false;
	}

	if (sessionStruct.dualEndPointEnabled)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): DNP3 session, successfully listening on port %u")
			% m_equipment.id % m_equipment.dualListener();
	}

	sessionStruct.equipmentId = m_equipment.id;
	Interface::global().sessionMap().insert(std::pair<std::string, SessionStruct >(m_equipment.id.equipmentAddress, sessionStruct));
	auto it = Interface::global().sessionMap().find(m_equipment.id.equipmentAddress);
	if (it == Interface::global().sessionMap().end())
		return false;

	// TMWSESN_UNSOL_CALLBACK
	if (m_equipment.unsolEnabled())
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
void ActionConnect::initTls(TMWTARGIO_CONFIG& IOCnfg)
{
	strncpy(IOCnfg.targTCP.caCrlFileName, m_equipment.tlsInfo().tlsCRL.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
	strncpy(IOCnfg.targTCP.caFileName, m_equipment.tlsInfo().tlsCertAuthority.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
	strncpy(IOCnfg.targTCP.dhFileName, "", 1);
	strncpy(IOCnfg.targTCP.tlsCommonName, m_equipment.tlsInfo().tlsCommonName.c_str(), TMWTARG_CRYPTO_TLS_NAME_LEN - 1);
	// RSA
	strncpy(IOCnfg.targTCP.tlsRsaCertificateId, "", 1);
	strncpy(IOCnfg.targTCP.tlsRsaPrivateKeyFile, "", 1);
	strncpy(IOCnfg.targTCP.tlsRsaPrivateKeyPassPhrase, "", 1);
	// DSA
	strncpy(IOCnfg.targTCP.tlsDsaCertificateId, "", 1);
	strncpy(IOCnfg.targTCP.tlsDsaPrivateKeyFile, "", 1);
	strncpy(IOCnfg.targTCP.tlsDsaPrivateKeyPassPhrase, "", 1);

	IOCnfg.targTCP.nTlsRenegotiationSeconds = m_equipment.tlsInfo().tlsRenegotiation;
	IOCnfg.targTCP.nTlsRenegotiationCount = m_equipment.tlsInfo().tlsRenegotiationCount;
	IOCnfg.targTCP.nTlsRenegotiationMsTimeout = m_equipment.tlsInfo().tlsRenegotiationTimeout;
	IOCnfg.targTCP.tlsHandshakeMsTimeout = m_equipment.tlsInfo().tlsHandshakeMsTimeout;
	IOCnfg.targTCP.nCaVerifyDepth = (UCHAR)m_equipment.tlsInfo().tlsDepth;

	std::string password = "";
	if (!m_equipment.tlsInfo().tlsPassword.empty())
	{
		try
		{
			char pwd[256];
			if (DevIOKitUnscrambleText64(m_equipment.tlsInfo().tlsPassword.c_str(), pwd, 256) == DEVIO_OK)
				password = pwd;
		}
		catch (ServNT::Error& ex)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n TLS_PASSWORD : password unscramble Error -> %s")
				% ex;
			return;
		}
	}
	
	if (m_equipment.tlsInfo().tlsCertType == "RSA")
	{
		strncpy(IOCnfg.targTCP.tlsRsaCertificateId, m_equipment.tlsInfo().tlsCert.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
		strncpy(IOCnfg.targTCP.tlsRsaPrivateKeyFile, m_equipment.tlsInfo().tlsPrivateKey.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
		if(!password.empty()) strncpy(IOCnfg.targTCP.tlsRsaPrivateKeyPassPhrase, password.c_str(), TMWTARG_CRYPTO_PASSPHRASE_LEN - 1);
	}
	else if (m_equipment.tlsInfo().tlsCertType == "DSA")
	{
		strncpy(IOCnfg.targTCP.tlsDsaCertificateId, m_equipment.tlsInfo().tlsCert.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
		strncpy(IOCnfg.targTCP.tlsDsaPrivateKeyFile, m_equipment.tlsInfo().tlsPrivateKey.c_str(), TMWTARG_CRYPTO_ID_LEN - 1);
		if (!password.empty()) strncpy(IOCnfg.targTCP.tlsDsaPrivateKeyPassPhrase, password.c_str(), TMWTARG_CRYPTO_PASSPHRASE_LEN - 1);
	}
}
}}