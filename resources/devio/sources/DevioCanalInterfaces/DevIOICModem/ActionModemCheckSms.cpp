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

#include "ActionModemCheckSms.h"
#include "ActionModemExecCmd.h"
#include "EventComError.h"
#include "SmsPdu.h"
#include "interface.h"
#include <boost/regex.hpp>

namespace DevIO { namespace ICModem {


// class ActionModemCheckSms

ActionModemCheckSms::ActionModemCheckSms()
	: m_atLeastOneItemFail( false )
{
}

ActionResult ActionModemCheckSms::start()
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() != Channel::Disconnected )
		return ActionResult::Failed;

	channel.timerRetryCheckSms.stop();

	return startSubAction(
		new ActionModemExecCmd( "GetSmsList", channel.modem.getSmsListCommand() ),
		this, &ActionModemCheckSms::subActionGetSmsListCompleted
		);
}

ActionResult ActionModemCheckSms::subActionGetSmsListCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return handleCheckSmsError( RetryAfterModemReset );

	if ( subAction.responseState() == Modem::Ok )
		return handleCheckSmsCompletion();

	if ( subAction.responseState() != Modem::SmsListItem )
	{
		channel.setStatus( DEVIO_NO_OK );
		return handleCheckSmsError( RetryAfterModemReset );
	}

	m_responseLines = subAction.responseLines();
	m_currentLineIt = m_responseLines.begin();

	if ( m_currentLineIt == m_responseLines.end() )
		return handleCheckSmsCompletion();

	return handleCurrentSms();
}

ActionResult ActionModemCheckSms::handleCurrentSms()
{
	try
	{
		decodeCurrentSms();
	}
	catch ( ComError & )
	{
		throw;
	}
	catch ( ServNT::Error & e )
	{
		DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );
		m_atLeastOneItemFail = true;
	}

	try
	{
		return deleteCurrentSms();
	}
	catch ( ComError & )
	{
		throw;
	}
	catch ( ServNT::Error & e )
	{
		DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );
		m_atLeastOneItemFail = true;

		return handleNextSms();
	}
}

void ActionModemCheckSms::decodeCurrentSms()
{
	Channel & channel = Interface::global().channel();

	if ( channel.smsDestinationIE().empty() )
	{
		traceInLog( "No SMS destination defined. SMS ignored" );
		return;
	}

	EventModemResponse::Lines::const_iterator lineIt = m_currentLineIt;

	++lineIt;
	if ( lineIt == m_responseLines.end() )
		throw NoSmsItemDataError::create("Error: no SMS item data");

	SmsDeliverPdu smsDeliverPdu;
	smsDeliverPdu.decode( *lineIt );

	std::string callAddress = "-PSTN ";
	callAddress += smsDeliverPdu.tpOriginatingAddress.value;

	_DEVIO_STATUS devioStatus;
	memset( &devioStatus, 0, sizeof(devioStatus) );
	devioStatus.usChannel = DEVIO_OK;

	USHORT lnkEventResult = DevIOLnkEvent(
		const_cast<char *>( channel.smsDestinationIE().c_str() ),
		const_cast<char *>( channel.comPortName().c_str() ),
		const_cast<char *>( callAddress.c_str() ),
		(ULONG)smsDeliverPdu.tpUserData.size(),
		reinterpret_cast<unsigned char *>( const_cast<char *>( smsDeliverPdu.tpUserData.data() ) ),
		0,
		devioStatus
		);
	if ( lnkEventResult != DEVIO_OK )
		throw ErrorStatus::create( lnkEventResult, "DevIOLnkEvent()" );
}

ActionResult ActionModemCheckSms::deleteCurrentSms()
{
	Channel & channel = Interface::global().channel();

	return startSubAction(
		new ActionModemExecCmd( "DelSms", channel.modem.delSmsCommand( smsIndex( *m_currentLineIt ) ) ),
		this, &ActionModemCheckSms::subActionDelSmsCompleted
		);
}

ActionResult ActionModemCheckSms::subActionDelSmsCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
	{
		if ( channel.state() != Channel::Disconnected )
			return handleCheckSmsError( RetryAfterModemReset );

		m_atLeastOneItemFail = true;
	}

	if ( subAction.responseState() != Modem::Ok )
		m_atLeastOneItemFail = true;

	return handleNextSms();
}

ActionResult ActionModemCheckSms::handleNextSms()
{
	Channel & channel = Interface::global().channel();

	++m_currentLineIt;
	if ( m_currentLineIt == m_responseLines.end() )
	{
		channel.setStatus( DEVIO_NO_OK );
		return handleCheckSmsError( RetryLater );
	}

	++m_currentLineIt;
	if ( m_currentLineIt == m_responseLines.end() )
	{
		if ( m_atLeastOneItemFail )
		{
			channel.setStatus( DEVIO_NO_OK );
			return handleCheckSmsError( DontRetry );
		}
		else
		{
			return handleCheckSmsCompletion();
		}
	}

	return handleCurrentSms();
}

ActionResult ActionModemCheckSms::handleCheckSmsCompletion() const
{
	Channel & channel = Interface::global().channel();

	DevIOAnalyserClearError();
	channel.setStatus( DEVIO_OK );
	return ActionResult::Completed;
}

ActionResult ActionModemCheckSms::handleCheckSmsError(RetryMode retryMode) const
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() != Channel::Disconnected )
	{
		channel.doPostModemDisconnectionTask();
		return ActionResult::Failed;
	}

	if ( retryMode == RetryLater )
	{
		channel.timerRetryCheckSms.start( channel.comErrorTimeout() );
	}
	else if ( retryMode == RetryAfterModemReset )
	{
		channel.setState( Channel::Opened );
		channel.doPostModemDisconnectionTask();
	}

	return ActionResult::Failed;
}

std::string ActionModemCheckSms::smsIndex(const std::string & smsItemInfo)
{
	Channel & channel = Interface::global().channel();

	const boost::regex itemInfoFilter(channel.modem.smsIndexFilter());

	boost::smatch what;
	if ( !boost::regex_match(smsItemInfo, what, itemInfoFilter) )
		throw BadSmsItemInfoError::create("Error: bad SMS item info: <%s>") % smsItemInfo;

	return what[1];
}


} }
