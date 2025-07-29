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
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Error.h"
#include "BACnetIE/ApplicationLayer.h"
#include "BACnetIE/EventConfServConfirm.h"
#include "BACnetIE/EventTimerEquipment.h"
#include "BACnetIE/PendingConfirmedRequests.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {

typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & event, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		LoggerDevIO(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction( event );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd( result );
	}
	catch ( Error & e )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}


Equipment::Equipment(const EquipmentId & aId)
	: id( aId )
	, m_connected( false )
	, m_inactivityTimeout( Interface::global().inactivityTimeout() )
	, m_proposedWindowSize( Interface::global().proposedWindowSize() )
	, m_blocMaxSize( Interface::global().blocMaxSize() )
	, m_discoMaxSize(Interface::global().discoMaxSize())
	, m_discoBloc( Interface::global().discoBloc() )
	, m_discoveryDataPeriod( Interface::global().discoveryDataPeriod() )
	, m_discoveryHistoAlarmPeriod( Interface::global().discoveryHistoAlarmPeriod() )
	, m_discoveryStringSize( Interface::global().discoveryStringSize() )
	, m_vendorIdentifier( 0xFFFF )
	, m_maxApduLengthAccepted( BACnetConfirmedRequestPdu::maxTransmittableLength(BACnetConfirmedRequestPdu::UpToMinimumMessageSize) )
	, m_maxSegmentsAccepted( 1 )
	, m_targetOfUnconfServIndication( false )
	, m_discoWithDesc( false )
	, m_discoIhdc(false)
	, m_currentUser(false)
	, m_acceptUntrusted(false)
	, m_discoNoEventState(false)
	, m_direct(false)
	, m_closeSecureConnexion(Interface::global().closeSecureConnexion())
	, m_timer( 0 )
	, m_inactivityTimer( 0 )
	, m_instanceNumber(0)
{
}

Equipment::~Equipment()
{
	if ( m_timer )
	{
		delete m_timer;
		m_timer = 0;
	}

	if ( m_inactivityTimer )
	{
		delete m_inactivityTimer;
		m_inactivityTimer = 0;
	}

	while ( !m_actions.empty() )
	{
		try
		{
			m_actions.front()->cleanRecursively();
		}
		catch ( Error & e )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Error while deleting Equipment(%s)\n %s")
				% id
				% e;
		}
		m_actions.pop();
	}
}

bool Equipment::setLayerStack(const LayerStack::Ptr & layerStack)
{
	if ( m_layerStack.get() )
	{
		return m_layerStack.get() == layerStack.get();
	}
	else
	{
		m_layerStack = layerStack;
		return true;
	}
}

void Equipment::resetLayerStack(const LayerStack::Ptr& layerStack)
{
	m_layerStack = layerStack;
}

LayerStack::Ptr Equipment::layerStack() const
{
	return m_layerStack;
}

bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected)
{
	m_connected = connected;

	if ( m_connected )
		startInactivityTimer();
	else
		stopInactivityTimer();
}

const std::string & Equipment::equipmentParameters() const
{
	return m_equipmentParameters;
}

bool Equipment::setEquipmentParameters(PUCHAR pszEquipmentParameters)
{
	m_equipmentParameters = (PCSTR) pszEquipmentParameters;

	// Obtenir l'option InactivityTimeout
	DevIOParameter inactivityTimeoutParam =
		Interface::global().parameters[ Interface::ParamIeEqInactivityTimeout ]
		.in( m_equipmentParameters.c_str() );

	if ( inactivityTimeoutParam.isSet() )
	{
		if ( !inactivityTimeoutParam.getValue(m_inactivityTimeout) )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
				% id
				% m_equipmentParameters;
			return false;
		}
	}

	// Obtenir l'option ProposedWindowSize
	DevIOParameter proposedWindowSizeParam =
		Interface::global().parameters[ Interface::ParamIeEqProposedWindowSize ]
		.in( m_equipmentParameters.c_str() );

	if ( proposedWindowSizeParam.isSet() )
	{
		if ( !proposedWindowSizeParam.getValue(m_proposedWindowSize) )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
				% id
				% m_equipmentParameters;
			return false;
		}
	}

	// Obtenir l'option BlocMaxSize
	DevIOParameter blocMaxSizeParam =
		Interface::global().parameters[ Interface::ParamIeEqBlocMaxSize ]
		.in( m_equipmentParameters.c_str() );

	if ( blocMaxSizeParam.isSet() )
	{
		if ( !blocMaxSizeParam.getValue(m_blocMaxSize) )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
				% id
				% m_equipmentParameters;
			return false;
		}
	}

	// Obtenir l'option DiscoMaxSize
	DevIOParameter discoMaxSizeParam =
		Interface::global().parameters[ Interface::ParamIeEqDiscoMaxSize ]
		.in( m_equipmentParameters.c_str() );

	if ( discoMaxSizeParam.isSet() )
	{
		if ( !discoMaxSizeParam.getValue(m_discoMaxSize) )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
				% id
				% m_equipmentParameters;
			return false;
		}
	}

	// Obtenir l'option DiscoBloc
	m_discoBloc |= Interface::global().parameters[ Interface::ParamIeEqDiscoBloc ]
		.in( m_equipmentParameters.c_str() )
		.isSet();

	// Obtenir l'option DiscoDataPeriod
	DevIOParameter discoveryDataPeriodParam =
		Interface::global().parameters[ Interface::ParamIeEqDiscoDataPeriod ]
		.in( m_equipmentParameters.c_str() );

	if ( discoveryDataPeriodParam.isSet() )
	{
		if ( !discoveryDataPeriodParam.getValue(m_discoveryDataPeriod) )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
				% id
				% m_equipmentParameters;
			return false;
		}
	}

	// Obtenir l'option DiscoHistoAlarmPeriod
	DevIOParameter discoveryHistoAlarmPeriodParam =
		Interface::global().parameters[ Interface::ParamIeEqDiscoHistoAlarmPeriod ]
		.in( m_equipmentParameters.c_str() );
	if ( discoveryHistoAlarmPeriodParam.isSet() )
	{
		if ( !discoveryHistoAlarmPeriodParam.getValue(m_discoveryHistoAlarmPeriod) )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
				% id
				% m_equipmentParameters;
			return false;
		}
	}

	// Obtenir l'option closeSecureConnexion
	DevIOParameter closeSecureConnexion =
		Interface::global().parameters[Interface::ParamIeCloseSecureConnexion]
		.in(m_equipmentParameters.c_str());
	if (closeSecureConnexion.isSet()) m_closeSecureConnexion = true;

	m_currentUser = Interface::global().parameters[Interface::ParamIeEqCurrentUser]
		.in(m_equipmentParameters.c_str())
		.isSet();

	m_acceptUntrusted = Interface::global().parameters[Interface::ParamIeEqAcceptUntrusted]
		.in(m_equipmentParameters.c_str())
		.isSet();

	Interface::global().parameters[Interface::ParamIeEqCertName]
		.in(m_equipmentParameters.c_str())
		.getValue(m_certName);

	// Obtenir l'option DiscoStringSize
	DevIOParameter discoveryStringSizeParam =
		Interface::global().parameters[ Interface::ParamIeEqDiscoStringSize ]
		.in( m_equipmentParameters.c_str() );

	if ( discoveryStringSizeParam.isSet() )
	{
		if ( !discoveryStringSizeParam.getValue(m_discoveryStringSize) )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
				% id
				% m_equipmentParameters;
			return false;
		}
	}

	m_discoWithDesc = Interface::global().parameters[ Interface::ParamIeEqDiscoWithDesc ].in( m_equipmentParameters.c_str()).isSet();
	m_discoIhdc = Interface::global().parameters[ Interface::ParamIeEqDiscoIHDC ].in( m_equipmentParameters.c_str()).isSet();
	m_discoNoEventState = Interface::global().parameters[ Interface::ParamIeEqDiscoNoEventState].in( m_equipmentParameters.c_str()).isSet();

	return true;
}

unsigned long Equipment::inactivityTimeout() const
{
	return m_inactivityTimeout;
}

unsigned char Equipment::proposedWindowSize() const
{
	return m_proposedWindowSize;
}

unsigned long Equipment::blocMaxSize() const
{
	return m_blocMaxSize;
}

unsigned long Equipment::discoMaxSize() const
{
	return m_discoMaxSize;
}

bool Equipment::discoBloc() const
{
	return m_discoBloc;
}

unsigned long Equipment::discoveryDataPeriod() const
{
	return m_discoveryDataPeriod;
}

unsigned long Equipment::discoveryHistoAlarmPeriod() const
{
	return m_discoveryHistoAlarmPeriod;
}

unsigned short Equipment::discoveryStringSize() const
{
	return m_discoveryStringSize;
}

Address Equipment::deviceObjectAddress() const
{
	return m_deviceObjectAddress;
}

void Equipment::setDeviceObjectAddress(Address aDeviceObjectAddress)
{
	m_deviceObjectAddress = aDeviceObjectAddress;
}

Address Equipment::urlEndpointAddressP() const
{
	return m_urlEndpointAddressP;
}

void Equipment::setUrlEndpointAddressP(Address aurlEndpointAddressP)
{
	m_urlEndpointAddressP = aurlEndpointAddressP;
}

Address Equipment::urlEndpointAddressF() const
{
	return m_urlEndpointAddressF;
}

void Equipment::setUrlEndpointAddressF(Address aurlEndpointAddressF)
{
	m_urlEndpointAddressF = aurlEndpointAddressF;
}

unsigned long Equipment::instanceNumber() const
{
	return m_instanceNumber;
}

void Equipment::setInstanceNumber(unsigned long aInstanceNumber)
{
	m_instanceNumber = aInstanceNumber;
}

const ProtocolVersion & Equipment::protocolVersion() const
{
	return m_protocolVersion;
}

void Equipment::setProtocolVersion(ProtocolVersion aProtocolVersion)
{
	m_protocolVersion = aProtocolVersion;
}

unsigned short Equipment::vendorIdentifier() const
{
	return m_vendorIdentifier;
}

void Equipment::setVendorIdentifier(unsigned short aVendorIdentifier)
{
	m_vendorIdentifier = aVendorIdentifier;
}

unsigned short Equipment::maxApduLengthAccepted() const
{
	return m_maxApduLengthAccepted;
}

void Equipment::setMaxApduLengthAccepted(unsigned short aMaxApduLengthAccepted)
{
	m_maxApduLengthAccepted = aMaxApduLengthAccepted;
}

unsigned long Equipment::maxSegmentsAccepted() const
{
	return m_maxSegmentsAccepted;
}

void Equipment::setMaxSegmentsAccepted(unsigned long aMaxSegmentsAccepted)
{
	m_maxSegmentsAccepted = aMaxSegmentsAccepted;
}

bool Equipment::targetOfUnconfServIndication() const
{
	return m_targetOfUnconfServIndication;
}

void Equipment::setTargetOfUnconfServIndication(bool rhs)
{
	m_targetOfUnconfServIndication = rhs;
}

void Equipment::setIP(const std::string& equipmentCallAddress)
{
	std::string port;
	std::string ip;
	boost::smatch mr;
	size_t found = 0;
	if (boost::regex_match(equipmentCallAddress, mr, boost::regex("-TCP S ([^ ]+) ?([0-9]+)?")) ||
		boost::regex_match(equipmentCallAddress, mr, boost::regex("([^ ]+):([0-9]+)")) || 
		boost::regex_match(equipmentCallAddress, mr, boost::regex("([^ ]+)")))
	{
		ip = mr[1].str();
		port = mr[2].str();

		DevIOParameter secureConnectParam =
			Interface::global().parameters[Interface::ParamEqSC]
			.in(m_equipmentParameters.c_str());

		if (!secureConnectParam.isSet())
		{
			// Adresse IP de l'équipement (utilisée uniquement si ParamIeAddressType != ObjectName). Obsolète.
			std::stringstream ipAndPort;
			ipAndPort << ip << (port.empty() ? "" : (":" + port));
			m_ipAndPort = ipAndPort.str();
		}
		else
		{
			std::string connectionType;
			if (!secureConnectParam.getValue(connectionType))
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameters: \"%s\"")
					% id
					% m_equipmentParameters;
				return;
			}

			if (strcmp(connectionType.c_str(), "D") == 0)
				m_direct = true;

			if (strcmp(connectionType.c_str(), "R") == 0)
				m_addressResolution = true;

			// URL Endpoint Bacnet/SC
			Interface::global().parameters[Interface::ParamEqEndpointPATH]
				.in(m_equipmentParameters.c_str())
				.getValue(m_path);

			std::stringstream hubUrlEndpoint;
			hubUrlEndpoint << ip << ":" << (port.empty() ? "443" : port) << m_path;
			try
			{
				// Hub primaire
				setUrlEndpointAddressP(Address::makeFromUrlEndpoint(
					hubUrlEndpoint.str(),
					certName(),
					currentUser(),
					acceptUntrusted()));
			}
			catch (Error& e)
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): %s")
					% id
					% e;
			}
		}
	}
}

void Equipment::setHubUrlEndpointF(const std::string& equipmentCallAddress)
{
	std::string port = "";
	std::string ip = "";
	boost::smatch mr;
	size_t found = 0;
	if (boost::regex_match(equipmentCallAddress, mr, boost::regex("-TCP S ([^ ]+) ?([0-9]+)?")) ||
		boost::regex_match(equipmentCallAddress, mr, boost::regex("([^ ]+):([0-9]+)")) ||
		boost::regex_match(equipmentCallAddress, mr, boost::regex("([^ ]+)")))
	{
		ip = mr[1].str();
		port = mr[2].str();

		std::stringstream hubUrlEndpoint;
		hubUrlEndpoint << ip << ":" << (port.empty() ? "443" : port) << m_path;
		
		try
		{
			// Hub de basculement
			setUrlEndpointAddressF(Address::makeFromUrlEndpoint(
				hubUrlEndpoint.str(),
				certName(),
				currentUser(),
				acceptUntrusted()));
		}
		catch (Error& e)
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): %s")
				% id
				% e;
		}
	}
}

void Equipment::startTimer(unsigned long delay)
{
	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% id;

	if ( !m_timer )
		m_timer = new DevIOTimer(this, &Equipment::timerTimeout);

	m_timer->start(delay);
}

void Equipment::stopTimer()
{
	if ( m_timer )
	{
		delete m_timer;
		m_timer = 0;
	}
}

void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push( action );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

ApplicationLayerTsm::Id Equipment::CONF_SERV_request(
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceRequest,
	NetworkLayer::Priority priority )
{
	ApplicationLayerTsm::Id tsmId = m_layerStack->applicationLayer().CONF_SERV_request(
		m_deviceObjectAddress,
		serviceChoice,
		serviceRequest,
		priority,
		m_proposedWindowSize,
		m_maxApduLengthAccepted,
		m_maxSegmentsAccepted );

	m_layerStack->pendingConfirmedRequests().insert( PendingConfirmedRequests::value_type(tsmId, id) );

	return tsmId;
}

void Equipment::ABORT_request(
	const ApplicationLayerTsm::Id & tsmId,
	ASN::BACnetAbortReason::ValueType abortReason )
{
	m_layerStack->applicationLayer().ABORT_request(tsmId, abortReason);

	m_layerStack->pendingConfirmedRequests().erase(tsmId);
}

void Equipment::unsollDisconnection()
{
	// Envoyer la demande de déconnexion non sollicitée à DevIO
	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s): unsollicited disconnection") % id;

	USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall2(
		(PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		"",
		"",
		(PSZ)id.equipmentAddress.c_str(),
		"",
		(PSZ)Interface::global().internalName().c_str());
	if (unsollicitedCallResult != DEVIO_OK)
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
	}
	setConnected(false);

	while (!m_actions.empty())
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

void Equipment::processEvent(const EventTimerEquipmentInactivity & event)
{
	if ( !m_inactivityTimer || !event.isGeneratedBy( *m_inactivityTimer ) ) return;

	unsollDisconnection();
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if (!m_timer || !event.isGeneratedBy( *m_timer ) ) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventUnconfServIndication & event)
{
	startInactivityTimer();
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventConfServConfirmPositive & event)
{
	startInactivityTimer();
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventConfServConfirmNegativeError & event)
{
	startInactivityTimer();
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventConfServConfirmNegativeStatus & event)
{
	if ( event.status() != DEVIO_MAX_ECHANGES )
		startInactivityTimer();

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventRejectIndication & event)
{
	startInactivityTimer();
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventAbortIndication & event)
{
	startInactivityTimer();
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventRequestChannelSC& event)
{
	startInactivityTimer();
	processEventForEquipment(event, *this, m_actions, &Equipment::startNextAction);
}

void Equipment::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if ( result == Action::StillActive )
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd( result );
		}
		catch ( Error & e )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipment( id, event )
		);
}

void Equipment::inactivityTimerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipmentInactivity( id, event )
		);
}

void Equipment::startInactivityTimer()
{
	if ( m_inactivityTimeout != 0 )
	{
		LoggerDevIO(DEVIO_SCR_YELLOW, "\n Waiting %d s of inactivity in Equipment(%s)")
			% m_inactivityTimeout
			% id;

		if ( !m_inactivityTimer )
			m_inactivityTimer = new DevIOTimer(this, &Equipment::inactivityTimerTimeout);

		m_inactivityTimer->start(m_inactivityTimeout * 1000UL);
	}
}

void Equipment::stopInactivityTimer()
{
	if ( m_inactivityTimer )
	{
		delete m_inactivityTimer;
		m_inactivityTimer = 0;
	}
}

bool Equipment::discoWithDesc()
{
	return m_discoWithDesc || Interface::global().discoWithDesc();
}

bool Equipment::discoIhdc()
{
	return m_discoIhdc || Interface::global().discoIhdc();
}

bool Equipment::discoNoEventState()
{
	return m_discoNoEventState || Interface::global().discoNoEventState();
}

bool Equipment::currentUser() const
{
	return Interface::global().currentUser() ? Interface::global().currentUser() : m_currentUser;
}

bool Equipment::acceptUntrusted() const
{
	return  Interface::global().acceptUntrusted() ? Interface::global().acceptUntrusted() : m_acceptUntrusted;
}

std::string Equipment::certName() const
{
	return !Interface::global().certName().empty() ? Interface::global().certName() : m_certName;
}
} }
