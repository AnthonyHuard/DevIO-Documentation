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

#include "ActionIdle.h"
#include "EventModemData.h"
#include "EventModemCheckSms.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionIdle

void ActionIdle::trace(const std::string & text) const
{
	// Pas de trace
}

ActionResult ActionIdle::start()
{
	return ActionResult::StillActive;
}

ActionResult ActionIdle::processEventModemResponse(EventModemResponse & event)
{
	Channel & channel = Interface::global().channel();

	switch ( event.responseState )
	{
		case Modem::Ring:
		{
			channel.handleRing();
			break;
		}

		case Modem::Number:
		{
			channel.handleCallNumber( event.lines().front() );
			break;
		}

		case Modem::GsmNumber:
		{
			channel.handleGsmCallNumber( event.lines().front() );
			break;
		}

		case Modem::IsdnNumber:
		{
			channel.handleIsdnCallNumber( event.lines().front() );
			break;
		}

		case Modem::SmsReceived:
		{
			if ( channel.state() == Channel::Disconnected )
				Interface::global().eventManager.pushEvent( new EventModemCheckSms() );
			break;
		}

		case Modem::Disconnected:
		{
			if ( channel.state() == Channel::Connected )
			{
				channel.notifyUnsolicitedDisconnection();
				channel.setState( Channel::Disconnected );
				channel.doPostModemDisconnectionTask();
			}

			break;
		}

		case Modem::Unplugged:
		{
			if ( channel.state() >= Channel::Disconnected )
			{
				channel.handleModemUnplugged();
				channel.doPostModemDisconnectionTask();
			}

			break;
		}
	}

	return ActionResult::StillActive;
}

ActionResult ActionIdle::processEventModemData(EventModemData & event)
{
	if ( Interface::global().channel().state() == Channel::Connected )
		Interface::global().channel().sendDataToIE( event.data, event.comErrors );

	return ActionResult::StillActive;
}


} }
