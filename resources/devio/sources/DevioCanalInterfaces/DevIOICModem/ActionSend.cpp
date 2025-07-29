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
   #pragma warning( disable : 4275 4251 )
#endif

#include "ActionSend.h"
#include "EventWriteResult.h"
#include "EventModemData.h"
#include "EventTimerGeneralPurpose.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionSend

ActionSend::ActionSend(DevIOAutoRequest<DEVIO_SRV_SEND> sendRequest)
	: m_sendRequest( sendRequest )
{
	m_timerSend.setCallBack(this, &ActionSend::timerSendCallback);
}

ActionSend::~ActionSend()
{
	m_timerSend.stop();
}

void ActionSend::clean()
{
	m_sendRequest->sStatus.usChannel = Interface::global().channel().status();
}

ActionResult ActionSend::start()
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() < Channel::Connected )
	{
		// Non connecté
		setStatus( DEVIO_DISCONNECTION );
		return ActionResult::Failed;
	}

	if ( channel.currentChannelParameters().ulInactivityDetectionDelay )
		channel.timerInactivity.restart();

	m_writeId = channel.write( std::string(
		reinterpret_cast<char *>( m_sendRequest->abyFrame ),
		m_sendRequest->ulNumberOfByte
		) );

	if ( m_sendRequest.rid() == DEVIO_RID_SEND_WITH_NO_ACK )
	{
		DevIOAnalyserClearError();
		setStatus( DEVIO_OK );
		return ActionResult::Completed;
	}

	m_timerSend.start( channel.modemResponseTimeout() );
	return ActionResult::StillActive;
}

ActionResult ActionSend::processEventWriteResult(EventWriteResult & event)
{
	if ( event.writeId != m_writeId )
		return ActionResult::StillActive;

	m_sendRequest->ulNumberOfByteSend = event.numberOfBytesTransferred;

	m_timerSend.stop();
	DevIOAnalyserClearError();
	setStatus( DEVIO_OK );
	return ActionResult::Completed;
}

ActionResult ActionSend::processEventModemResponse(EventModemResponse & event)
{
	Channel & channel = Interface::global().channel();

	switch ( event.responseState )
	{
		case Modem::Disconnected:
		{
			m_timerSend.stop();
			channel.notifyUnsolicitedDisconnection();
			channel.setState( Channel::Disconnected );
			channel.doPostModemDisconnectionTask();
			m_sendRequest->sStatus.usChannel = channel.status();
			return ActionResult::Failed;
		}

		case Modem::Unplugged:
		{
			m_timerSend.stop();
			channel.handleModemUnplugged();
			channel.doPostModemDisconnectionTask();
			m_sendRequest->sStatus.usChannel = channel.status();
			return ActionResult::Failed;
		}
	}

	return ActionResult::StillActive;
}

ActionResult ActionSend::processEventModemData(EventModemData & event)
{
	Interface::global().channel().sendDataToIE( event.data, event.comErrors );

	return ActionResult::StillActive;
}

ActionResult ActionSend::processEventTimerGeneralPurpose(EventTimerGeneralPurpose & event)
{
	if ( !event.isGeneratedBy(m_timerSend) )
		return ActionResult::StillActive;

	event.trace();

	m_sendRequest->ulNumberOfByteSend = 0;

	setStatus( DEVIO_TIMEOUT_RESPONSE );
	return ActionResult::Failed;
}

void ActionSend::setStatus(e_DEVIO_Status status)
{
	m_sendRequest->sStatus.usChannel = Interface::global().channel().setStatus( status );
}

void ActionSend::timerSendCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerGeneralPurpose(event, "TimerSend") );
}


} }
