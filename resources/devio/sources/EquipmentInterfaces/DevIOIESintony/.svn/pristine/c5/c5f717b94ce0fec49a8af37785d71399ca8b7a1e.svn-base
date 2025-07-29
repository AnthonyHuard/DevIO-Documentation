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

#include "stdafx.h"

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "IESintonyEquipment.h"
#include "IESintonyAction.h"
#include "IESintonyData.h"
#include "IESintonyInterface.h"
#include "DevIoKit.h"

IESintonyEquipment::IESintonyEquipment(const IESintonyEquipmentId & id)
	: m_id(id)
	, m_state(StateIdle)
	, m_connected(false)
	, m_frameId(0)
	, m_sessionTimeoutDelay(0)
{
	m_timer.setCallBack(this, &IESintonyEquipment::timerTimeout);
	m_sessionTimer.setCallBack(this, &IESintonyEquipment::timerTimeout);
}

IESintonyEquipment::~IESintonyEquipment()
{
	m_timer.stop();
	m_sessionTimer.stop();
	
	while ( !m_actionQueue.empty() )
	{
		m_actionQueue.front()->clean();
		delete m_actionQueue.front();
		m_actionQueue.pop();
	}
	
	if ( m_state == StateUnsollicitedDisconnection )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Sending DEVIO_RID_UNSOLLICITED_DISCONNECTION for equipment");
		
		USHORT usErreur = DevIOReqUnsollicitedCall(
			(PSZ) IESintonyInterface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
			(PSZ) m_id.channelInterface.c_str(),
			(PSZ) m_id.channelAddress.c_str(),
			(PSZ) m_equipmentAddress.c_str(),
			(PSZ) m_id.equipmentCallAddress.c_str() );
		
		if ( usErreur != DEVIO_OK )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error %s in DevIOReqUnsollicitedCall(DEVIO_RID_UNSOLLICITED_DISCONNECTION)",
				DevIOStatus2Text((e_DEVIO_Status) usErreur) );
		}
	}
}

void IESintonyEquipment::startAction(IESintonyAction * pAction)
{
	// Empiler l'action
	m_actionQueue.push(pAction);

	if ( m_actionQueue.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

void IESintonyEquipment::startNextAction()
{
	while ( !m_actionQueue.empty() )
	{
		IESintonyAction * pAction = m_actionQueue.front();
		pAction->start(*this);

		if ( pAction->active() )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		// L'action est terminée. Dépiler l'action, et commencer l'action suivante
		m_actionQueue.pop();
		delete pAction;
	}
}

void IESintonyEquipment::processAction(e_DEVIO_Status status)
{
	DevIOScreenMsg( status == DEVIO_OK ? DEVIO_SCR_BLACK : DEVIO_SCR_RED,
		"\n Process action with status %s",
		DevIOStatus2Text(status) );
	
	m_dataToSend.clear();
	
	if ( m_actionQueue.empty() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n BUG: no action to process");
		return;
	}

	IESintonyAction * pAction = m_actionQueue.front();
	pAction->process(*this, status);

	if ( pAction->active() )
	{
		// L'action se poursuivra à la réception du prochain évenement
		return;
	}

	// L'action est terminée. Dépiler l'action
	m_actionQueue.pop();
	delete pAction;

	// Commencer l'action suivante
	startNextAction();
}

bool IESintonyEquipment::mustBeDeleted() const
{
	return m_state == StateUnsollicitedDisconnection || !m_connected && m_actionQueue.empty();
}

const std::string & IESintonyEquipment::equipmentAddress() const
{
	return m_equipmentAddress;
}

const std::string & IESintonyEquipment::equipmentParameters() const
{
	return m_equipmentParameters;
}

bool IESintonyEquipment::setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	m_equipmentAddress = (PCSTR) connectRequest->sEquipment[0].aucAddress;
	m_equipmentParameters = (PCSTR) connectRequest->sEquipment[0].aucParameters;
	
	m_maxRetry = connectRequest->sEquipment[0].usMaxRetry;
	if ( m_maxRetry == 0 ) m_maxRetry = IESintonyInterface::defaultMaxRetry;
	
	m_waitResponseDelay = connectRequest->sEquipment[0].ulTimeOut;
	if ( m_waitResponseDelay == 0 ) m_waitResponseDelay = IESintonyInterface::defaultWaitResponseDelay;
	
	DevIOParameter interGoodFrameTimeoutParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamInterGoodFrameTimeout ]
		.in( m_equipmentParameters.c_str() );
		
	if ( !interGoodFrameTimeoutParam.getValue(m_interGoodFrameDelay) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", interGoodFrameTimeoutParam.formal().key);
		return false;
	}
	
	DevIOParameter interBadFrameTimeoutParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamInterBadFrameTimeout ]
		.in( m_equipmentParameters.c_str() );
		
	if ( !interBadFrameTimeoutParam.getValue(m_interBadFrameDelay) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", interBadFrameTimeoutParam.formal().key);
		return false;
	}
	
	DevIOParameter sessionTimeoutParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamSessionTimeout ]
		.in( m_equipmentParameters.c_str() );
		
	if ( sessionTimeoutParam.isSet() && !sessionTimeoutParam.getValue(m_sessionTimeoutDelay) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", sessionTimeoutParam.formal().key);
		return false;
	}
	
	return true;
}

bool IESintonyEquipment::connected() const
{
	return m_connected;
}

void IESintonyEquipment::connected(bool isConnected)
{
	m_connected = isConnected;
}

e_DEVIO_Status IESintonyEquipment::sendRequest(IESintonyFrame::TypeTag frameType, const std::string & data)
{
	switch ( m_state )
	{
		case StateIdle:
		{
			m_frameType = frameType;
			m_dataToSend = data;
			m_nbRetry = 0;
			
			return sendFrame();
		}
		
		case StateWaitInterGoodFrame:
		case StateWaitInterBadFrame:
		{
			m_frameType = frameType;
			m_dataToSend = data;
			m_nbRetry = 0;
			
			return DEVIO_OK;
		}
	}
	
	DevIOScreenMsg( DEVIO_SCR_RED,
		"\n Equipment <%s> is in state %s. Can't send frame",
		m_equipmentAddress.c_str(),
		stateToText(m_state) );
		
	return DEVIO_NO_OK;
}

void IESintonyEquipment::processEvent(const IESintonyEventChannel & channelEvent)
{
	if ( channelEvent.isOk() )
	{
		switch ( m_state )
		{
			case StateWaitResponse:
			{
				m_receivedFrame.append( (PCSTR) channelEvent.data->abyFrame, channelEvent.data->ulNumberOfByte );
				checkReceivedFrame();
				break;
			}
		}
	}
	else if ( channelEvent.isError() )
	{
		switch ( m_state )
		{
			case StateWaitResponse:
			{
				setState( StateWaitInterBadFrame );
				startTimer( m_interBadFrameDelay );
				break;
			}
		}
	}
	else if ( channelEvent.isDisconnection() )
	{
		setState( StateUnsollicitedDisconnection );
	}
}

void IESintonyEquipment::processEvent(const DevIOTimerEvent & timerEvent)
{
	if ( timerEvent.isGeneratedBy(m_timer) )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK,
			"\n Timeout for equipment <%s>",
			m_equipmentAddress.c_str() );
		
		switch ( m_state )
		{
			case StateWaitResponse:
			{
				retry();
				break;
			}
			
			case StateWaitInterGoodFrame:
			{
				if ( m_dataToSend.empty() )
				{
					setState( StateIdle );
				}
				else
				{
					if ( sendFrame() == DEVIO_SYSTEM_ERROR )
					{
						processAction( DEVIO_SYSTEM_ERROR );
					}
				}
				
				break;
			}
			
			case StateWaitInterBadFrame:
			{
				retry();
				break;
			}
		}
	}
	else if ( timerEvent.isGeneratedBy(m_sessionTimer) )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK,
			"\n Session expired for equipment <%s>",
			m_equipmentAddress.c_str() );
		
		setState( StateUnsollicitedDisconnection );
	}
}

e_DEVIO_Status IESintonyEquipment::sendFrame()
{
	++m_frameId;
	if ( m_frameId > 126 ) m_frameId = 1;
	
	std::ostringstream os;
	os	<< IESintonyFrame::STX
		<< static_cast<unsigned char>( m_frameType | m_frameId )
		<< static_cast<unsigned char>( m_dataToSend.size() )
		<< m_dataToSend
		<< IESintonyFrame::checksum(m_dataToSend);
	
	std::string fullFrame = os.str();
	
	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n Sending to equipment <%s>:\n%s",
		m_equipmentAddress.c_str(),
		IESintonyFrame::dump(fullFrame, "   ").c_str() );
	
	USHORT usErreur = DevIOLnkSend(	(PSZ) m_id.channelInterface.c_str(),
									(PSZ) m_id.channelAddress.c_str(),
									(PSZ) m_id.equipmentCallAddress.c_str(),
									DEVIO_RID_SEND_WITH_NO_ACK,
									static_cast<ULONG>( fullFrame.size() ),
									(PBYTE) fullFrame.data(),
									0 );
	
	if ( usErreur != DEVIO_OK )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error in DevIOLnkSend: %s", DevIOStatus2Text((e_DEVIO_Status) usErreur) );
		setState( StateIdle );
		return DEVIO_SYSTEM_ERROR;
	}
	else
	{
		setState( StateWaitResponse );
		startTimer( m_waitResponseDelay );
		m_receivedFrame.clear();
		return DEVIO_OK;
	}
}

void IESintonyEquipment::checkReceivedFrame()
{
	if ( m_receivedFrame.size() < 3 )
	{
		waitForMoreData();
		return;
	}
	
	// Verifier le STX
	if ( m_receivedFrame[0] != IESintonyFrame::STX )
	{
		waitBeforeRetry("no STX");
		return;
	}
	
	// Verifier le frameId
	if ( m_receivedFrame[1] != (m_frameType | m_frameId) )
	{
		waitBeforeRetry("bad ID");
		return;
	}
	
	// Verifier que l'on a reçu toutes les données
	const unsigned char & dataSize = m_receivedFrame[2];
	const unsigned char fullFrameSize = dataSize + 5U;
	
	if ( m_receivedFrame.size() < fullFrameSize )
	{
		waitForMoreData();
		return;
	}
	
	// Verifier le CHK16
	std::string data = m_receivedFrame.substr(3, dataSize);
	IESintonyWORD computedCHK16 = IESintonyFrame::checksum(data);

	IESintonyWORD receivedCHK16;
	std::istringstream is( m_receivedFrame.substr(3 + dataSize, 2) );
	is >> std::noskipws >> receivedCHK16;
	
	if ( !is || receivedCHK16 != computedCHK16 )
	{
		waitBeforeRetry("bad CHK16");
		return;
	}
	
	// Verifier la longueur max
	if ( m_receivedFrame.size() > IESintonyFrame::MaxSize + 5U )
	{
		waitBeforeRetry("too large");
		return;
	}
	
	// Acquitter la requête
	setState( StateWaitInterGoodFrame );
	startTimer( m_interGoodFrameDelay );
	restartSessionTimer();
	
	answerData.clear();
	answerData.str(data);
	answerData >> std::noskipws;
	
	processAction( DEVIO_OK );
}

void IESintonyEquipment::waitForMoreData()
{
	startTimer( m_waitResponseDelay );
}

void IESintonyEquipment::waitBeforeRetry(const char * reason)
{
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Bad Frame received (%s)", reason);
	setState( StateWaitInterBadFrame );
	startTimer( m_interBadFrameDelay );
}

void IESintonyEquipment::retry()
{
	++m_nbRetry;
	
	if ( m_nbRetry < m_maxRetry )
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n nb retry: %lu/%lu", m_nbRetry + 1, m_maxRetry);
		
		if ( sendFrame() == DEVIO_SYSTEM_ERROR )
		{
			processAction( DEVIO_SYSTEM_ERROR );
		}
	}
	else
	{
		setState( StateIdle );
		processAction( DEVIO_MAX_ECHANGES );
	}
}

void IESintonyEquipment::startTimer(ULONG delai)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Waiting %lu ms", delai );
	m_timer.start(delai);
}

void IESintonyEquipment::restartSessionTimer()
{
	if ( m_sessionTimeoutDelay )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Restarting session timer for %lu s", m_sessionTimeoutDelay );
		m_sessionTimer.start(m_sessionTimeoutDelay * 1000);
	}
}

void IESintonyEquipment::timerTimeout(const DevIOTimerEvent & event)
{
	IESintonyInterface::global().eventManager().pushEvent( new IESintonyEventTimer(m_id, event) );
}

void IESintonyEquipment::setState(State newState)
{
	if ( m_state != newState )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK,
			"\n New equipment state: %s -> %s",
			stateToText(m_state),
			stateToText(newState) );
		
		m_state = newState;
	}
}

const char * IESintonyEquipment::stateToText(State state)
{
	#define TRACE_CHANNEL_STATE( state ) case state: return #state;
	
	switch (state)
	{
		FOR_EACH_CHANNEL_STATE( TRACE_CHANNEL_STATE )
		default: return "Unknown";
	}
	
	#undef TRACE_CHANNEL_STATE
}
