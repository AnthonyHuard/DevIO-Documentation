//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4355 4251)
#endif

#include <Winsock2.h>
#include <Ws2tcpip.h>

#include "SocketNull.h"
#include "Error.h"
#include "Interface.h"
#include "EventSocketNull.h"
#include "EventTimerSocketNull.h"
#include "DevIOKitTrace.h"

#include <boost/lexical_cast.hpp>

namespace DevIO { namespace ICNull2 {

typedef void (SocketNull::*StartNextAction)();

template<class Event>
void processEventForSocketNull(const Event & event, SocketNull & channel, SocketNull::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Socket.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIOAnalyserLinesError( DevIO::kit::FormatedString(" Unexpected event for SocketNull(%s)") % channel.id );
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
		DevIOAnalyserLinesError( DevIO::kit::FormatedString(" Error while processing event for SocketNull(%s)\n %s")
			% channel.id
			% e );

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(channel.*startNextAction)();
}


SocketNull::SocketNull(const SocketNullId & aId)
	: id( aId )
	, m_connected( false )
	, m_incomingCall(false)
	, m_status( DEVIO_NO_OK )
	, m_dontNotifyStatusCount( 0 )
{
	DevIOAnalyserMsg( DevIO::kit::FormatedString("SocketNull(%s): constructor called")
		% id );

	m_timerActivity.setCallBack(this, &SocketNull::timerActivity);
	m_timer.setCallBack(this, &SocketNull::timer);
	m_timerSession.setCallBack(this, &SocketNull::timerSession);
}

SocketNull::~SocketNull()
{
	DevIOAnalyserMsg( DevIO::kit::FormatedString("Socket(%s): destructor called")
		% id );

	m_destination = "";
	if (m_connected)
		this->close();

	m_timerActivity.stop();
	m_timer.stop();
	m_timerSession.stop();

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

bool SocketNull::connected() const
{
	return m_connected;
}

void SocketNull::setConnected(bool connected)
{
	m_connected = connected;
}

Action::Result SocketNull::connect(const DEVIO_SRV_CNX & connectionInfos)
{
	m_currentConnectionInfos = connectionInfos;
	ULONG b = Interface::global().defaultChannelParameters().ulTimeOutSession;

	ULONG ulWarningTimeOut = DevIOFindTimeOutRatio((PSZ) Interface::global().defaultChannelParameters().aucParameters,
													  (PSZ) DEVIO_ARGUMENT_WARNING_SESSION,
													  Interface::global().defaultChannelParameters().ulTimeOutSession);
	if(ulWarningTimeOut)	
		m_timerSession.setWarningCallBack(this,&SocketNull::timerWarningSessionCallback, ulWarningTimeOut);

	if ( Interface::global().defaultChannelParameters().ulTimeOutSession )
		m_timerSession.start( Interface::global().defaultChannelParameters().ulTimeOutSession * 1000U );

	ulWarningTimeOut = DevIOFindTimeOutRatio((PSZ) Interface::global().defaultChannelParameters().aucParameters,
													  (PSZ) DEVIO_ARGUMENT_WARNING_INACTIVITY,
													  Interface::global().defaultChannelParameters().ulInactivityDetectionDelay);
	if(ulWarningTimeOut)	
		m_timerActivity.setWarningCallBack(this,&SocketNull::timerWarningInactivityCallback, ulWarningTimeOut);

	if ( Interface::global().defaultChannelParameters().ulInactivityDetectionDelay )
		m_timerActivity.start( Interface::global().defaultChannelParameters().ulInactivityDetectionDelay * 1000U );
	
	return Action::Completed;
}

Action::Result SocketNull::send(const std::string &data)
{
	m_dataToSend += data;

	return doWrite();
}

void SocketNull::close()
{
	m_connected = false;
}

void SocketNull::startAction(Action * pAction)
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

bool SocketNull::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void SocketNull::startNextAction()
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
			DevIOAnalyserLinesError( DevIO::kit::FormatedString( "\n Error while processing event for Socket(%s)\n %s")
				% id
				% e );

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void SocketNull::processEvent(const EventSocketNull & event)
{
	processEventForSocketNull(event, *this, m_actions, &SocketNull::startNextAction);
}

void SocketNull::processEvent(const EventTimerSocketNull & event)
{
	processEventForSocketNull(event, *this, m_actions, &SocketNull::startNextAction);
}


void SocketNull::timerActivity(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerSocketNull( id, event, EventTimerSocketNull::Activity )
		);
}

void SocketNull::timerSession(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerSocketNull( id, event, EventTimerSocketNull::Session )
		);
}

void SocketNull::timerWarningSessionCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerSocketNull( id, event, EventTimerSocketNull::SessionWarning )
		);
}

void SocketNull::timerWarningInactivityCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerSocketNull( id, event, EventTimerSocketNull::ActivityWarning )
		);
}

void SocketNull::timer(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerSocketNull( id, event, EventTimerSocketNull::ToResponse)
		);
}

void SocketNull::notifyUnsolicitedConnectionError()
{/*
	_DEVIO_ID sObjectId;
	memset( &sObjectId, 0, sizeof sObjectId );
	sObjectId.hObjectHandle	= Interface::global().handle();
	sObjectId.usObjectType = DEVIO_CHANNEL ;

	std::string callAddress = "-PSTN ";
	callAddress += m_incomingCallId;

	DevIOAnalyserMsg("DevIOIncomingConnectionError( sDevIoContext.aucServerName, &sObjectId, %s, <%s> )",DevIOStatus2Text(m_status),callAddress.c_str());
	DevIOIncomingConnectionError( (PSZ)Interface::global().serverName().c_str(), &sObjectId, m_status, (PSZ)callAddress.c_str() );
*/}
e_DEVIO_Status SocketNull::setStatus( e_DEVIO_Status s )
{
	if ( m_status != s )
	{
		m_status = s;
		DEVIO_SRV_STATUS srvStatus;

		memset( &srvStatus, 0, sizeof(srvStatus) );

		srvStatus.sObjectId.usObjectType = DEVIO_CHANNEL;
		srvStatus.sObjectId.hObjectHandle = Interface::global().handle();
		srvStatus.sStatus.usChannel = m_status;
		strcpy((PSTR) srvStatus.aucEquipmentCallAddress,(PSTR) id.callAddress.c_str());
		strcpy((PCHAR)srvStatus.sObjectId.aucName, Interface::global().channelInterfaceName().c_str());

		USHORT reqSendResult = DevIOReqSend(
			(PSTR) Interface::global().serverName().c_str(),
			m_status,
			&srvStatus,
			sizeof(srvStatus),
			DEVIO_PRIORITY_MIDDLE_LOW
			);
	}

	return m_status;
}

void SocketNull::notifyUnsolicitedConnection( const std::string interfaceName , USHORT iTouche )
{
	std::string empty="";
	setStatus( DEVIO_INCOMING_CALL );

	// Construire m_currentConnectionInfos
	memset( &m_currentConnectionInfos, 0, sizeof(m_currentConnectionInfos) );
	m_currentConnectionInfos.sChannelInterface = Interface::global().channelInterface();
	m_currentConnectionInfos.sChannel = Interface::global().channel();
	m_currentConnectionInfos.sChannelParameters = m_currentConnectionInfos.sChannelParameters;
	m_currentConnectionInfos.hEquipmentHandle = DEVIO_NO_HANDLE;
	strcpy((PSTR) m_currentConnectionInfos.aucEquipmentCallAddress,(PSTR) empty.c_str());
	strcpy((PSTR) m_currentConnectionInfos.aucEquipmentInterfaceName,(PSTR) interfaceName.c_str());


	_DEVIO_STATUS devioStatus;
	memset( &devioStatus, 0, sizeof(devioStatus) );
	devioStatus.usChannel = m_status;
	connect(m_currentConnectionInfos);

	USHORT lnkEventResult = DevIOLnkEvent(
		(PSTR) m_currentConnectionInfos.aucEquipmentInterfaceName,
		const_cast<char *>( Interface::global().channelAddress().c_str() ),
		(PSTR)m_currentConnectionInfos.aucEquipmentCallAddress,
		0,
		0,
		0,
		devioStatus
		);
	
	m_currentConnectionInfos.sHeader.sStatus.usChannel = DEVIO_CONNECTION;

}

void SocketNull::notifyUnsolicitedDisconnection()
{
	_DEVIO_STATUS devioStatus;
	memset( &devioStatus, 0, sizeof(devioStatus) );
	devioStatus.usChannel = DEVIO_DISCONNECTION;
	devioStatus.usEquipment = DEVIO_DISCONNECTION;

	USHORT lnkEventResult = DevIOLnkEvent(
		(PSTR) m_currentConnectionInfos.aucEquipmentInterfaceName,
		const_cast<char *>( Interface::global().channelAddress().c_str() ),
		(PSTR) m_currentConnectionInfos.aucEquipmentCallAddress,
		0,
		0,
		0,
		devioStatus
		);

	m_currentConnectionInfos.sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;

	SHORT reqSendResult = DevIOReqSend(
		const_cast<char *>( Interface::global().serverName().c_str() ),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		&m_currentConnectionInfos,
		sizeof( m_currentConnectionInfos ),
		DEVIO_PRIORITY_MIDLE_LOW
		);
}
void SocketNull::traceData(int line, const char *callAddress, const char *data, USHORT nb)
{
	std::string header = DevIO::kit::FormatedString("<%s>")
		% callAddress;
	DevIOAnalyserLinesID(
		line,
		(PSZ) header.c_str(),
		(PSTR) data,
		nb,
		false, false, false, false, false, false);
}

Action::Result SocketNull::doRead()
{
	if ( m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay )
		m_timerActivity.restart();	
	
	std::string dataSendedHex = asciiToHex(m_dataToSend);

	_DEVIO_STATUS sDevioStatus;
	std::string stringTrame;

	stringTrame = Interface::global().getTrameToReceive(dataSendedHex);
	m_dataToSend.erase(0, m_dataToSend.size());

	if( stringTrame.size()  != 0)
	{
		stringTrame = hexToAscii(stringTrame);
		DevIOAnalyserMsg( DevIO::kit::FormatedString( "RECEIVE: %s") %stringTrame);
		DevIOAnalyserLines(
			DEVIO_ANALYSER_RECEIVE,
			(PSTR) stringTrame.c_str(),
			static_cast<USHORT>(stringTrame.size()),
			false,
			false,
			false,
			false,
			false,
			false
			);


		sDevioStatus.usChannel = DEVIO_OK;
		sDevioStatus.usChannelInterface = DEVIO_OK;
		DevIOLnkEvent((PSTR)(m_currentConnectionInfos.aucEquipmentInterfaceName), // l'interface IESMS
								const_cast<char *>( Interface::global().channelAddress().c_str() ),	// canal
								(PSTR) m_currentConnectionInfos.aucEquipmentCallAddress,
								(ULONG)stringTrame.size(),
								reinterpret_cast<unsigned char *>(const_cast<char *>(stringTrame.c_str())),// données
								0L, // flag control
								sDevioStatus);
	}

	m_dataToSend.erase(0, m_dataToSend.size());
	return Action::Completed; 
}



Action::Result SocketNull::doWrite()
{ 
	traceData(DEVIO_ANALYSER_SEND, id.callAddress.c_str(), m_dataToSend.data(), static_cast<USHORT>(m_dataToSend.size()));
	DevIOAnalyserMsg( DevIO::kit::FormatedString( " SEND(%s)")
	% m_dataToSend.data() );
	return Action::Completed;
}


void SocketNull::setConnectionInfos( const std::string &ieName, const std::string &callAddress )
{
	ieName.copy( (PSZ) m_currentConnectionInfos.aucEquipmentInterfaceName, DEVIO_LEN_OBJECT_NAME );
	callAddress.copy( (PSZ) m_currentConnectionInfos.aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS );
}

// class DontNotifyChannelStatus

DontNotifyChannelStatus::DontNotifyChannelStatus(SocketNull &s)
	: m_socket(s)
{
	++m_socket.m_dontNotifyStatusCount;
}
DontNotifyChannelStatus::~DontNotifyChannelStatus()
{
	--m_socket.m_dontNotifyStatusCount;
}

void SocketNull::startTimerActivity ( unsigned long delay)
{
	m_timerActivity.start( delay );
}
void SocketNull::startTimer ( unsigned long delay)
{
	m_timer.start( delay );
}
std::string SocketNull::hexToAscii(std::string trame)
{
	std::string trameHex;
	const char *c = trame.c_str();
	unsigned int x;
	while(*c != 0) 
	{
		sscanf(c, "%2X", &x);
		trameHex += x;
		c += 2;
	}
	return trameHex;
}
std::string SocketNull::asciiToHex( std::string trame)
{
	std::ostringstream oss;

	for ( size_t i = 0 ; i < trame.size(); i++)
	{
		oss  << std::setw( 2 ) << std::setfill( '0' ) << std::hex << (int)(static_cast<unsigned char>(trame[i]));
	}
	return oss.str();
}

} }
