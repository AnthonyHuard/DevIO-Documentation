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

#include "EventModemCheckSms.h"
#include "ActionModemCheckSms.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventModemCheckSms

EventModemCheckSms::EventModemCheckSms()
	: m_delayed( false )
{
}

EventModemCheckSms::EventModemCheckSms(const DevIOTimerEvent & timerEvent)
	: m_delayed( true )
	, m_timerEvent( timerEvent )
{
}

void EventModemCheckSms::process()
{
	if ( Interface::global().channel().waitingFirstCheckSms )
		return;

	if ( m_delayed )
	{
		if ( !m_timerEvent.isGeneratedBy( Interface::global().channel().timerRetryCheckSms ) )
			return;
	}

	startActionByChannel( new ActionModemCheckSms() );
}


} }
