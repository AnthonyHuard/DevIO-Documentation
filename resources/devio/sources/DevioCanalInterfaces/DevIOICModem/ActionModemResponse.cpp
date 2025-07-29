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

#include "ActionModemResponse.h"
#include "EventTimerModemResponse.h"
#include "interface.h"
#include "DevIOKitFormat.h"

namespace DevIO { namespace ICModem {


// class ActionModemResponse

void ActionModemResponse::trace(const std::string & text) const
{
	traceInLog( text );
}


// class SubActionModemResponse

SubActionModemResponse::SubActionModemResponse()
	: m_modemUnplugged( false )
{
	m_timerModemResponse.setCallBack(this, &SubActionModemResponse::timerModemResponseCallback);
}

SubActionModemResponse::~SubActionModemResponse()
{
	m_timerModemResponse.stop();
}

void SubActionModemResponse::startTimerModemResponse(unsigned long delai)
{
	{
	std::string msg = DevIO::kit::FormatedString("TimerModemResponse: Waiting %d ms") % delai;
	traceInLog( msg );
	}

	m_timerModemResponse.start( delai );
}

void SubActionModemResponse::stopTimerModemResponse()
{
	traceInLog("TimerModemResponse: stopped");
	m_timerModemResponse.stop();
}

void SubActionModemResponse::timerModemResponseCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerModemResponse(event) );
}

void SubActionModemResponse::detectModemUnplugged(unsigned long eventMask)
{
	Channel & channel = Interface::global().channel();

	// On detecte l'absence du modem sur front descendant du signal DSR
	if (eventMask & EV_DSR &&
		!channel.dsr() &&
		channel.detectModem() &&
		!channel.currentChannelParameters().bDsrFlowControl &&
		!channel.currentChannelParameters().bDsrSensitivity)
	{
		traceInLog("Modem unplugged");
		m_modemUnplugged = true;
	}
}


} }
