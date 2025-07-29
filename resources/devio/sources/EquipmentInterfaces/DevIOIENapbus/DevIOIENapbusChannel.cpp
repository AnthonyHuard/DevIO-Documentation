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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIENapbusChannel.h"
#include "DevIOIENapbusEvents.h"
#include "DevIOIENapbusInterface.h"
#include "DevIOKit.h"
#include <sstream>
#include <iomanip>


//-----------------------------------------------------------------------------
// class DevIOIENapbusChannel
//-----------------------------------------------------------------------------

DevIOIENapbusChannel::DevIOIENapbusChannel(const DevIOIENapbusChannelId & id)
	: m_id(id)
	, m_nbConnectedEquipments(0)
	, m_state(StateInit)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n Opening channel %s - %s%s%s",
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str(),
		m_id.useCallAdd ? " ":"",
		m_id.useCallAdd ?  m_id.callAddress.c_str():"");

	m_timer.setCallBack(this, &DevIOIENapbusChannel::timerTimeout);
}

DevIOIENapbusChannel::~DevIOIENapbusChannel()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n Closing channel %s - %s%s%s",
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str(),
		m_id.useCallAdd ? " ":"",
		m_id.useCallAdd ?  m_id.callAddress.c_str():"");

	m_timer.stop();
}

const DevIOIENapbusChannelId & DevIOIENapbusChannel::id() const
{
	return m_id;
}

bool DevIOIENapbusChannel::connectEquipment()
{
	switch (m_state)
	{
		case StateInit:
		{
			setState( StateMasterIdle );
			break;
		}

		case StateSlaveIdle:
		{
			DevIOScreenMsg( DEVIO_SCR_RED,
				"\n Channel %s - %s%s%S is in state %s. Can't connect equipment",
				m_id.channelInterface.c_str(),
				m_id.channelAddress.c_str(),
				m_id.useCallAdd ? " ":"",
				m_id.useCallAdd ?  m_id.callAddress.c_str():"",
				stateToText(m_state) );

			return false;
		}
	}

	++m_nbConnectedEquipments;

	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n %u equipments on channel %s - %s",
		m_nbConnectedEquipments,
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str() );

	return true;
}

bool DevIOIENapbusChannel::disconnectEquipment()
{
	if ( m_nbConnectedEquipments > 0 ) --m_nbConnectedEquipments;

	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n %u equipments on channel %s - %s%s%s",
		m_nbConnectedEquipments,
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str(),
		m_id.useCallAdd ? " ":"",
		m_id.useCallAdd ?  m_id.callAddress.c_str():"");

	return m_nbConnectedEquipments == 0;
}

USHORT DevIOIENapbusChannel::sendRequest(PDevIOIENapbusSendReceive pSend)
{
	switch (m_state)
	{
		case StateMasterIdle:
		{
			if ( pSend->bModbusSlaveReponse )
			{
				DevIOScreenMsg( DEVIO_SCR_RED,
					"\n Channel %s - %s is in state %s%s%s. Can't send slave frame",
					m_id.channelInterface.c_str(),
					m_id.channelAddress.c_str(),
					m_id.useCallAdd ? " ":"",
					m_id.useCallAdd ?  m_id.callAddress.c_str():"",
					stateToText(m_state) );

				return DEVIO_NO_OK;
			}

			pushRequest(pSend);
			pullNextRequest();
			sendCurrentRequest();
			return DEVIO_OK;
		}

		case StateMasterWaitResponse:
		case StateMasterWaitEndFrame:
		case StateMasterWaitEndFrameMore:
		case StateMasterWaitInterFrame:
		case StateMasterWaitBeforeVideotext:
		case StateMasterWaitBeforeIdle:
		{
			if ( pSend->bModbusSlaveReponse )
			{
				DevIOScreenMsg( DEVIO_SCR_RED,
					"\n Channel %s - %s is in state %s%s%s. Can't send slave frame",
					m_id.channelInterface.c_str(),
					m_id.channelAddress.c_str(),
					m_id.useCallAdd ? " ":"",
					m_id.useCallAdd ?  m_id.callAddress.c_str():"",
					stateToText(m_state) );

				return DEVIO_NO_OK;
			}

			pushRequest(pSend);
			return DEVIO_OK;
		}

		case StateSlaveIdle:
		{
			if ( !pSend->bModbusSlaveReponse )
			{
				DevIOScreenMsg( DEVIO_SCR_RED,
					"\n Channel %s - %s is in state %s%s%s. Can't send master frame",
					m_id.channelInterface.c_str(),
					m_id.channelAddress.c_str(),
					m_id.useCallAdd ? " ":"",
					m_id.useCallAdd ?  m_id.callAddress.c_str():"",
					stateToText(m_state) );

				return DEVIO_NO_OK;
			}

			USHORT usErreur;

			if ( sendFrame( computeSendBuffer(pSend) ) )
			{
				ackRequest(pSend, DEVIO_OK);
				usErreur = DEVIO_OK;
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR;
			}

			if ( !pSend->bModbusProcessUnsollicitedData )
			{
				// Dernière trame émise en mode esclave. La prochaine sera en mode maître
				setState( StateMasterWaitBeforeIdle );
				startTimer( DevIOIENapbusInterface::global().slaveToMasterTimeout() );
			}

			return usErreur;
		}
	}

	DevIOScreenMsg( DEVIO_SCR_RED,
		"\n Channel %s - %s%s%s is in state %s. Can't send frame",
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str(),
		m_id.useCallAdd ? " ":"",
		m_id.useCallAdd ?  m_id.callAddress.c_str():"",
		stateToText(m_state) );

	return DEVIO_NO_OK;
}

void DevIOIENapbusChannel::processEvent(const DevIOIENapbusEventChannel & channelEvent)
{
	if ( channelEvent.isOk() )
	{
		switch (m_state)
		{
			case StateMasterWaitResponse:
			case StateMasterWaitEndFrame:
			case StateMasterWaitEndFrameMore:
			{
				m_receiveBuffer.append( (PCSTR) channelEvent.data->abyFrame, channelEvent.data->ulNumberOfByte );

				if ( m_receiveBuffer.size() < NAPBUS_MAX_BYTES_EXTENDED_PDU )
				{
					setState( StateMasterWaitEndFrame );
					startTimer( m_requests.front()->ulEndFrameTimeout );
				}
				else
				{
					m_timer.stop();
					checkReceivedMasterFrame();
				}

				break;
			}

			case StateSlaveIdle:
			case StateSlaveWaitEndFrame:
			case StateSlaveWaitEndFrameMore:
			{
				m_receiveBuffer.append( (PCSTR) channelEvent.data->abyFrame, channelEvent.data->ulNumberOfByte );

				if ( m_receiveBuffer.size() < NAPBUS_MAX_BYTES_EXTENDED_PDU )
				{
					setState( StateSlaveWaitEndFrame );
					startTimer( DevIOIENapbusInterface::global().endFrameTimeout() );
				}
				else
				{
					m_timer.stop();
					checkReceivedSlaveFrame();
				}

				break;
			}
		}
	}
	else if ( channelEvent.isIncomingCall() )
	{
		switch (m_state)
		{
			case StateInit:
			{
				setState( StateSlaveIdle );
				break;
			}

			default:
			{
				DevIOScreenMsg( DEVIO_SCR_RED,
					"\n BUG: Channel %s - %s%s%s is in state %s. Can't process incoming call",
					m_id.channelInterface.c_str(),
					m_id.channelAddress.c_str(),
					m_id.useCallAdd ? " ":"",
					m_id.useCallAdd ?  m_id.callAddress.c_str():"",
					stateToText(m_state) );
			}
		}
	}
	else if ( channelEvent.isError() )
	{
		switch (m_state)
		{
			case StateMasterWaitResponse:
			case StateMasterWaitEndFrame:
			case StateMasterWaitEndFrameMore:
			{
				m_timer.stop();
				retry( m_requests.front()->ulEndFrameTimeout * m_requests.front()->ulEndFrameRetry );
				break;
			}

			case StateSlaveWaitEndFrame:
			case StateSlaveWaitEndFrameMore:
			{
				m_timer.stop();
				m_receiveBuffer.erase();
				setState( StateSlaveIdle );
				break;
			}
		}
	}
}

void DevIOIENapbusChannel::processEvent(const DevIOTimerEvent & timerEvent)
{
	if ( timerEvent.isGeneratedBy(m_timer) )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK,
			"\n timeout in channel %s - %s%s%s",
			m_id.channelInterface.c_str(),
			m_id.channelAddress.c_str(),
			m_id.useCallAdd ? " ":"",
			m_id.useCallAdd ?  m_id.callAddress.c_str():"");

		switch (m_state)
		{
			case StateMasterWaitResponse:
			case StateMasterWaitEndFrameMore:
			{
				retry( 0 );
				break;
			}

			case StateMasterWaitEndFrame:
			{
				checkReceivedMasterFrame();
				break;
			}

			case StateMasterWaitInterFrame:
			{
				sendCurrentRequest();
				break;
			}

			case StateMasterWaitBeforeVideotext:
			{
				sendVideotext();
				break;
			}

			case StateMasterWaitBeforeIdle:
			{
				if ( pullNextRequest() )
				{
					sendCurrentRequest();
				}
				else
				{
					setState( StateMasterIdle );
				}
				break;
			}

			case StateSlaveWaitEndFrame:
			{
				checkReceivedSlaveFrame();
				break;
			}

			case StateSlaveWaitEndFrameMore:
			{
				m_receiveBuffer.erase();
				setState( StateSlaveIdle );
				break;
			}
		}
	}
}

void DevIOIENapbusChannel::pushRequest(PDevIOIENapbusSendReceive pSend)
{
	RequestPtr request( new DevIOIENapbusSendReceive(*pSend) );
	m_requests.push(request);

	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n %u requests in channel %s - %s%s%s",
		m_requests.size(),
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str(),
		m_id.useCallAdd ? " ":"",
		m_id.useCallAdd ?  m_id.callAddress.c_str():"");
}

bool DevIOIENapbusChannel::pullNextRequest()
{
	if ( m_requests.empty() ) return false;

	m_sendBuffer = computeSendBuffer( m_requests.front().get() );
	m_nbSendRetry = 0;
	m_nbVideotextRetry = 0;

	return true;
}

void DevIOIENapbusChannel::sendCurrentRequest()
{
	do
	{
		if ( sendFrame(m_sendBuffer) )
		{
			m_receiveBuffer.erase();
			setState( StateMasterWaitResponse );
			startTimer( m_requests.front()->ulResponseTimeout );
			return;
		}

		ackCurrentRequest(DEVIO_SYSTEM_ERROR);
	}
	while ( pullNextRequest() );

	setState( StateMasterIdle );
}

void DevIOIENapbusChannel::sendVideotext()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n Switching from videotext on channel %s - %s%s%s",
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str(),
		m_id.useCallAdd ? " ":"",
		m_id.useCallAdd ?  m_id.callAddress.c_str():"");

	std::string videotextFrame = "\x1B\x39\xC6"; // trame de fin de videotext

	if ( sendFrame(videotextFrame) )
	{
		setState( StateMasterWaitInterFrame );
		startTimer( DevIOIENapbusInterface::global().slaveToMasterTimeout() );
		return;
	}

	ackCurrentRequest(DEVIO_SYSTEM_ERROR);

	if ( pullNextRequest() )
	{
		sendCurrentRequest();
	}
	else
	{
		setState( StateMasterIdle );
	}
}

bool DevIOIENapbusChannel::sendFrame(const std::string & frame) const
{
	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n Sending to channel %s - %s%s%s:\n%s",
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str(),
		m_id.useCallAdd ? " ":"",
		m_id.useCallAdd ?  m_id.callAddress.c_str():"",
		dump(frame, "   ").c_str() );

	USHORT usErreur = DevIOLnkSend(	(PSZ) m_id.channelInterface.c_str(),
									(PSZ) m_id.channelAddress.c_str(),
									(PSZ) m_id.callAddress.c_str(),
									DEVIO_RID_SEND_WITH_NO_ACK,
									static_cast<ULONG>( frame.size() ),
									(PBYTE) frame.data(),
									0 );
	if ( usErreur != DEVIO_OK )
	{
		DevIOScreenMsg( DEVIO_SCR_RED,
			"\n Error in DevIOLnkSend(channel %s - %s%s%s): %s",
			m_id.channelInterface.c_str(),
			m_id.channelAddress.c_str(),
			m_id.useCallAdd ? " ":"",
			m_id.useCallAdd ?  m_id.callAddress.c_str():"",
			DevIOStatus2Text((e_DEVIO_Status) usErreur) );
		return false;
	}

	return true;
}

void DevIOIENapbusChannel::retry(ULONG delai)
{
	USHORT nbRetry;
	bool videotext = false;

	if ( m_requests.front()->bSwitchFromVideotext && !m_receiveBuffer.empty() )
	{
		nbRetry = ++m_nbVideotextRetry;
		videotext = true;
	}
	else
	{
		nbRetry = ++m_nbSendRetry;
	}

	if ( nbRetry < m_requests.front()->usMaxRetry )
	{
		if ( videotext )
		{
			DevIOScreenMsg( DEVIO_SCR_BLACK,
				"\n nb videotext retry for channel %s - %s%s%s: %lu/%lu",
				m_id.channelInterface.c_str(),
				m_id.channelAddress.c_str(),
				m_id.useCallAdd ? " ":"",
				m_id.useCallAdd ?  m_id.callAddress.c_str():"",
				nbRetry + 1,
				m_requests.front()->usMaxRetry );

			setState( StateMasterWaitBeforeVideotext );
		}
		else
		{
			DevIOScreenMsg( DEVIO_SCR_BLACK,
				"\n nb retry for channel %s - %s%s%s: %lu/%lu",
				m_id.channelInterface.c_str(),
				m_id.channelAddress.c_str(),
				m_id.useCallAdd ? " ":"",
				m_id.useCallAdd ?  m_id.callAddress.c_str():"",
				nbRetry + 1,
				m_requests.front()->usMaxRetry );

			setState( StateMasterWaitInterFrame );
		}
	}
	else
	{
		ackCurrentRequest(DEVIO_MAX_ECHANGES);

		if ( pullNextRequest() )
		{
			setState( StateMasterWaitInterFrame );
		}
		else
		{
			setState( StateMasterWaitBeforeIdle );
		}
	}

	startTimer( delai );
}

void DevIOIENapbusChannel::ackCurrentRequest(e_DEVIO_Status status)
{
	ackRequest(m_requests.front().get(), status);

	m_requests.pop();

	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n %u requests in channel %s - %s%s%s",
		m_requests.size(),
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str(),
		m_id.useCallAdd ? " ":"",
		m_id.useCallAdd ?  m_id.callAddress.c_str():"");
}

void DevIOIENapbusChannel::checkReceivedMasterFrame()
{
	FrameState frameState = checkReceivedFrame(true);

	if ( frameState == GoodFrame )
	{
		RequestPtr request = m_requests.front();
		request->byModbusFunction = m_receiveBuffer[NAPBUS_PDU_OFFSET_FUNCTION];

		request->usPDULen = static_cast<USHORT>(m_receiveBuffer.size() - 4);
		m_receiveBuffer.copy( (PSTR) request->abyPDU, request->usPDULen, NAPBUS_PDU_OFFSET_DATA_LIAISON );

		ackCurrentRequest(DEVIO_OK);

		if ( pullNextRequest() )
		{
			setState( StateMasterWaitInterFrame );
		}
		else
		{
			setState( StateMasterWaitBeforeIdle );
		}

		startTimer( DevIOIENapbusInterface::global().interFrameTimeout() );
	}
	else if ( frameState == IncompleteFrame )
	{
		setState( StateMasterWaitEndFrameMore );
		startTimer( m_requests.front()->ulEndFrameTimeout * m_requests.front()->ulEndFrameRetry );
	}
	else // frameState == BadFrame
	{
		retry( m_requests.front()->ulEndFrameTimeout * m_requests.front()->ulEndFrameRetry );
	}
}

void DevIOIENapbusChannel::checkReceivedSlaveFrame()
{
	FrameState frameState = checkReceivedFrame(false);

	if ( frameState == GoodFrame )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK,
			"\n Unsolicited request received by channel %s - %s%s%s",
			m_id.channelInterface.c_str(),
			m_id.channelAddress.c_str(),
			m_id.useCallAdd ? " ":"",
			m_id.useCallAdd ?  m_id.callAddress.c_str():"");

		DevIOIENapbusSendReceive receiveUnsolicited;

		memset( &receiveUnsolicited, 0, sizeof(receiveUnsolicited) );

		m_id.channelInterface.copy( (PSTR) receiveUnsolicited.aucChannelInterface, DEVIO_LEN_ADDRESS );
		m_id.channelAddress.copy( (PSTR) receiveUnsolicited.aucChannelAddress, DEVIO_LEN_ADDRESS );

		receiveUnsolicited.byModbusAddress = m_receiveBuffer[NAPBUS_PDU_OFFSET_ADR];
		receiveUnsolicited.byModbusFunction = m_receiveBuffer[NAPBUS_PDU_OFFSET_FUNCTION];

		receiveUnsolicited.usPDULen = static_cast<USHORT>(m_receiveBuffer.size() - 4);

		m_receiveBuffer.copy( (PSTR) receiveUnsolicited.abyPDU, receiveUnsolicited.usPDULen, NAPBUS_PDU_OFFSET_DATA_LIAISON );

		DevIOIENapbusInterface::global().sendReceiveCallBack( &receiveUnsolicited );

		m_receiveBuffer.erase();
		setState( StateSlaveIdle );
	}
	else if ( frameState == IncompleteFrame )
	{
		setState( StateSlaveWaitEndFrameMore );
		startTimer( DevIOIENapbusInterface::global().endFrameTimeout() * DevIOIENapbusInterface::global().endFrameRetry() );
	}
	else // frameState == BadFrame
	{
		DevIOScreenMsg( DEVIO_SCR_RED,
			"\n Ignoring unsolicited bad PDU received by channel %s - %s%s%s",
			m_id.channelInterface.c_str(),
			m_id.channelAddress.c_str(),
			m_id.useCallAdd ? " ":"",
			m_id.useCallAdd ?  m_id.callAddress.c_str():"");

		m_receiveBuffer.erase();
		setState( StateSlaveIdle );
	}
}

DevIOIENapbusChannel::FrameState DevIOIENapbusChannel::checkReceivedFrame(bool checkAddressAndFunction)
{
	if ( m_receiveBuffer.size() > NAPBUS_MAX_BYTES_EXTENDED_PDU )
	{
		DevIOScreenMsg( DEVIO_SCR_RED,
			"\n Bad PDU (too large) received by channel %s - %s%s%s",
			m_id.channelInterface.c_str(),
			m_id.channelAddress.c_str(),
			m_id.useCallAdd ? " ":"",
			m_id.useCallAdd ?  m_id.callAddress.c_str():"");

		return BadFrame;
	}

	if ( m_receiveBuffer.size() < 4 )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK,
			"\n Incomplete PDU (too small) received by channel %s - %s%s%s",
			m_id.channelInterface.c_str(),
			m_id.channelAddress.c_str(),
			m_id.useCallAdd ? " ":"",
			m_id.useCallAdd ?  m_id.callAddress.c_str():"");

		return IncompleteFrame;
	}

	if ( checkAddressAndFunction )
	{
		if ( m_receiveBuffer[NAPBUS_PDU_OFFSET_ADR] != m_requests.front()->byModbusAddress )
		{
			DevIOScreenMsg( DEVIO_SCR_RED,
				"\n Bad PDU (address) received by channel %s - %s%s%s",
				m_id.channelInterface.c_str(),
				m_id.channelAddress.c_str(),
				m_id.useCallAdd ? " ":"",
				m_id.useCallAdd ?  m_id.callAddress.c_str():"");

			return BadFrame;
		}

		BYTE pduFunction = m_receiveBuffer[NAPBUS_PDU_OFFSET_FUNCTION];

		if ( (pduFunction & ~NAPBUS_ERROR_ON_FCT) != m_requests.front()->byModbusFunction )
		{
			DevIOScreenMsg( DEVIO_SCR_RED,
				"\n Bad PDU (function) received by channel %s - %s%s%s",
				m_id.channelInterface.c_str(),
				m_id.channelAddress.c_str(),
				m_id.useCallAdd ? " ":"",
				m_id.useCallAdd ?  m_id.callAddress.c_str():"");

			return BadFrame;
		}
	}

	USHORT crc16 = modbusCRC16( m_receiveBuffer.data(), static_cast<USHORT>(m_receiveBuffer.size() - 2) );

	// poids faible du CRC
	BYTE crcLow = m_receiveBuffer[m_receiveBuffer.size() - 2];

	// poids fort du CRC
	BYTE crcHigh = m_receiveBuffer[m_receiveBuffer.size() - 1];

	if ( crcLow != crc16 % 256 || crcHigh != crc16 / 256 )
	{
		if ( m_receiveBuffer.size() < NAPBUS_MAX_BYTES_EXTENDED_PDU )
		{
			DevIOScreenMsg( DEVIO_SCR_BLACK,
				"\n Incomplete PDU (crc) received by channel %s - %s%s%s",
				m_id.channelInterface.c_str(),
				m_id.channelAddress.c_str(),
				m_id.useCallAdd ? " ":"",
				m_id.useCallAdd ?  m_id.callAddress.c_str():"");

			return IncompleteFrame;
		}
		else
		{
			DevIOScreenMsg( DEVIO_SCR_RED,
				"\n Bad PDU (crc) received by channel %s - %s%s%s",
				m_id.channelInterface.c_str(),
				m_id.channelAddress.c_str(),
				m_id.useCallAdd ? " ":"",
				m_id.useCallAdd ?  m_id.callAddress.c_str():"");

			return BadFrame;
		}
	}

	return GoodFrame;
}

void DevIOIENapbusChannel::ackRequest(PDevIOIENapbusSendReceive pSend, e_DEVIO_Status equipmentStatus, e_DEVIO_Status channelStatus) const
{
	DevIOScreenMsg( equipmentStatus == DEVIO_OK ? DEVIO_SCR_BLACK : DEVIO_SCR_RED,
		"\n Acknowledge request in channel %s - %s%s%s with status %s",
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str(),
		m_id.useCallAdd ? " ":"",
		m_id.useCallAdd ?  m_id.callAddress.c_str():"",
		DevIOStatus2Text((e_DEVIO_Status) equipmentStatus) );

	memset( &pSend->sStatus, 0, sizeof(pSend->sStatus) );
	pSend->sStatus.usEquipment = equipmentStatus;
	pSend->sStatus.usChannel = channelStatus;

	DevIOIENapbusInterface::global().sendReceiveCallBack( pSend );
}

void DevIOIENapbusChannel::startTimer(ULONG delai)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n Waiting %lu ms on channel %s - %s%s%s",
		delai,
		m_id.channelInterface.c_str(),
		m_id.channelAddress.c_str(),
		m_id.useCallAdd ? " ":"",
		m_id.useCallAdd ?  m_id.callAddress.c_str():"");

	m_timer.start(delai);
}

void DevIOIENapbusChannel::timerTimeout(const DevIOTimerEvent & event)
{
	DevIOIENapbusInterface::global().pushTimerEvent(m_id, event);
}

void DevIOIENapbusChannel::setState(State state)
{
	if ( m_state != state )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK,
			"\n New state for channel %s - %s%s%s: %s -> %s",
			m_id.channelInterface.c_str(),
			m_id.channelAddress.c_str(),
			m_id.useCallAdd ? " ":"",
			m_id.useCallAdd ?  m_id.callAddress.c_str():"",
			stateToText(m_state),
			stateToText(state) );

		m_state = state;
	}
}

const char * DevIOIENapbusChannel::stateToText(State state)
{
	#define TRACE_CHANNEL_STATE( state ) case state: return #state;

	switch (state)
	{
		FOR_EACH_CHANNEL_STATE( TRACE_CHANNEL_STATE )
		default: return "Unknown";
	}

	#undef TRACE_CHANNEL_STATE
}

std::string DevIOIENapbusChannel::computeSendBuffer(const PDevIOIENapbusSendReceive pSend)
{
	std::string sendBuffer;

	sendBuffer = pSend->byModbusAddress;
	sendBuffer += pSend->byModbusFunction;
	sendBuffer.append( (PCSTR) pSend->abyPDU, pSend->usPDULen );

	USHORT crc16 = modbusCRC16( sendBuffer.data(), static_cast<USHORT>(sendBuffer.size()) );

	// poids faible du CRC
	sendBuffer += crc16 % 256;

	// poids fort du CRC
	sendBuffer += crc16 / 256;

	return sendBuffer;
}

USHORT DevIOIENapbusChannel::modbusCRC16(const char * pPDU, USHORT usLenPDU)
{
	USHORT usCrc16 = 0xffff;

	for ( USHORT usCmpByte = 0; usCmpByte < usLenPDU; usCmpByte++ )
	{
		usCrc16 ^= pPDU[usCmpByte] & 0x00ff;

		for ( USHORT usCmpBit=0; usCmpBit < 8; usCmpBit++ )
		{
			BOOL bRetenue = usCrc16 & 0x0001;

			usCrc16 = usCrc16 >> 1;

			if ( bRetenue ) usCrc16 ^= 0xa001;
		}
	}

	return usCrc16;
}

std::string DevIOIENapbusChannel::dump(const std::string & frame, const char * indent)
{
	std::ostringstream result;
	size_t column = 0;
	
	result << std::setfill('0') << std::hex << indent;
	
	for ( std::string::const_iterator it = frame.begin(); it != frame.end(); ++it )
	{
		if ( column == 5 )
		{
			result << " ";
		}

		if ( column == 10 )
		{
			result << std::endl << indent;
			column = 0;
		}
		
		result << std::setw(2) << static_cast<unsigned short>( static_cast<unsigned char>(*it) ) << " ";
		++column;
	}
	
	return result.str();
}
