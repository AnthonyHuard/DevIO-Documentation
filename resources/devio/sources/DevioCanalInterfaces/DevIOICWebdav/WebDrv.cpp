//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4355 4251 4996 4018)
#endif
#include "WebDrv.h"
#include "Error.h"
#include "Interface.h"
#include "EventWebDrv.h"
#include "EventTimerWebDrv.h"
#include "DevIOKitTrace.h"
#define BOOST_ALL_NO_LIB
#include <boost/lexical_cast.hpp>

namespace DevIO { namespace ICWebd {

typedef void (Webdavdrv::*StartNextAction)();

template<class Event>

void processEventForWebDrv(const Event & event, Webdavdrv & channel, Webdavdrv::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Socket.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n -> Unexpected event for Webdavdrv ->  %s\n")% channel.id;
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ->Error while processing event for Webdavdrv(%s)-%s")% channel.id% e ;
		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(channel.*startNextAction)();
}

Webdavdrv::Webdavdrv(const WebdavdrvId & aId)
	: id( aId )
	, m_connected( false )
	, m_incomingCall(false)
	, m_status( DEVIO_NO_OK )
	, m_dontNotifyStatusCount( 0 )
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n --> Channel WebDav (%s): constructor called \n")% id;

	m_timerActivity.setCallBack(this, &Webdavdrv::timerActivity);
	m_timer.setCallBack(this, &Webdavdrv::timer);
	m_timerSession.setCallBack(this, &Webdavdrv::timerSession);
}

Webdavdrv::~Webdavdrv()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n --> Channel WebDav (%s): destructor called \n")% id;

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

bool Webdavdrv::connected() const
{
	return m_connected;
}

void Webdavdrv::setConnected(bool connected)
{
	m_connected = connected;
}

Action::Result Webdavdrv::connect(const DEVIO_SRV_CNX & connectionInfos)
{
	m_currentConnectionInfos = connectionInfos;
	ULONG b = Interface::global().defaultChannelParameters().ulTimeOutSession;

	ULONG ulWarningTimeOut = DevIOFindTimeOutRatio((PSZ) Interface::global().defaultChannelParameters().aucParameters,
													  (PSZ) DEVIO_ARGUMENT_WARNING_SESSION,
													  Interface::global().defaultChannelParameters().ulTimeOutSession);
	if(ulWarningTimeOut)	
		m_timerSession.setWarningCallBack(this,&Webdavdrv::timerWarningSessionCallback, ulWarningTimeOut);

	if ( Interface::global().defaultChannelParameters().ulTimeOutSession )
		m_timerSession.start( Interface::global().defaultChannelParameters().ulTimeOutSession * 1000U );

	ulWarningTimeOut = DevIOFindTimeOutRatio((PSZ) Interface::global().defaultChannelParameters().aucParameters,
													  (PSZ) DEVIO_ARGUMENT_WARNING_INACTIVITY,
													  Interface::global().defaultChannelParameters().ulInactivityDetectionDelay);
	if(ulWarningTimeOut)	
		m_timerActivity.setWarningCallBack(this,&Webdavdrv::timerWarningInactivityCallback, ulWarningTimeOut);

	if ( Interface::global().defaultChannelParameters().ulInactivityDetectionDelay )
		m_timerActivity.start( Interface::global().defaultChannelParameters().ulInactivityDetectionDelay * 1000U );
	
	return Action::Completed;
}

/*
Action::Result Webdavdrv::send(const std::string &data)
{
	m_dataToSend += data;
	return doWrite();
}*/

void Webdavdrv::close()
{
	m_connected = false;
}

void Webdavdrv::startAction(Action * pAction)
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

bool Webdavdrv::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Webdavdrv::startNextAction()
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

void Webdavdrv::processEvent(const EventWebDrv & event)
{
	processEventForWebDrv(event, *this, m_actions,&DevIO::ICWebd::Webdavdrv::startNextAction);
}

void Webdavdrv::processEvent(const EventTimerWebDrv & event)
{
	processEventForWebDrv(event, *this, m_actions, &DevIO::ICWebd::Webdavdrv::startNextAction);
}

void Webdavdrv::timerActivity(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerWebDrv( id, event, EventTimerWebDrv::Activity )
		);
}

void Webdavdrv::timerSession(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerWebDrv( id, event, EventTimerWebDrv::Session )
		);
}

void Webdavdrv::timerWarningSessionCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerWebDrv( id, event, EventTimerWebDrv::SessionWarning )
		);
}

void Webdavdrv::timerWarningInactivityCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerWebDrv( id, event, EventTimerWebDrv::ActivityWarning )
		);
}

void Webdavdrv::timer(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerWebDrv( id, event, EventTimerWebDrv::ToResponse)
		);
}

e_DEVIO_Status Webdavdrv::setStatus( e_DEVIO_Status s )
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

void Webdavdrv::notifyUnsolicitedDisconnection()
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

void Webdavdrv::traceData(int line, const char *callAddress, const char *data, USHORT nb)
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

void Webdavdrv::notifyReceivedFile(const std::string FileName )
{
	if ( m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay )
		m_timerActivity.restart();	
		_DEVIO_STATUS sDevioStatus;
	
	if( FileName.size()  != 0)
	{
		sDevioStatus.usChannel = DEVIO_OK;
		sDevioStatus.usChannelInterface = DEVIO_OK;
		DevIOLnkEvent((PSTR)(m_currentConnectionInfos.aucEquipmentInterfaceName), 
								const_cast<char *>(Interface::global().channelAddress().c_str() ),	// canal
								(PSTR) m_currentConnectionInfos.aucEquipmentCallAddress,
								FileName.size(),
								reinterpret_cast<unsigned char *>(const_cast<char *>(FileName.c_str())),// données
								0L, // flag control
								sDevioStatus);
	}
}

void Webdavdrv::setConnectionInfos( const std::string &ieName, const std::string &callAddress )
{
	ieName.copy( (PSZ) m_currentConnectionInfos.aucEquipmentInterfaceName, DEVIO_LEN_OBJECT_NAME );
	callAddress.copy( (PSZ) m_currentConnectionInfos.aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS );
}

// class DontNotifyChannelStatus

DontNotifyChannelStatus::DontNotifyChannelStatus(Webdavdrv &s)
	: m_webdrv(s)
{
	++m_webdrv.m_dontNotifyStatusCount;
}

DontNotifyChannelStatus::~DontNotifyChannelStatus()
{
	--m_webdrv.m_dontNotifyStatusCount;
}

void Webdavdrv::startTimerActivity ( unsigned long delay)
{
	m_timerActivity.start( delay );
}

void Webdavdrv::startTimer ( unsigned long delay)
{
	m_timer.start( delay );
}

} }
