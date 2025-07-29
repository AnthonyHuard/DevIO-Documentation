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

#include "ActionModemResponseLine.h"
#include "EventReadResult.h"
#include "EventTimerModemResponse.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionModemResponseLine

ActionModemResponseLine::ActionModemResponseLine(std::string & receivedData)
	: m_receivedData( receivedData )
{
}

ActionResult ActionModemResponseLine::start()
{
	return parseData( m_receivedData.begin(), m_receivedData.end() );
}

ActionResult ActionModemResponseLine::processEventReadResult(EventReadResult & event)
{
	detectModemUnplugged(event.eventMask);

	if ( event.comErrors || m_modemUnplugged )
	{
		// Vider m_receivedData
		m_receivedData.erase();

		return ActionResult::Failed;
	}

	if ( event.data.empty() )
		return ActionResult::StillActive;

	m_receivedData += event.data;
	return parseData( event.data.begin(), event.data.end() );
}

ActionResult ActionModemResponseLine::processEventTimerModemResponse(EventTimerModemResponse & event)
{
	if ( !event.isGeneratedBy(m_timerModemResponse) )
		return ActionResult::StillActive;

	event.trace();

	// Vider m_receivedData
	m_receivedData.erase();

	traceInLog("Incomplete modem response");
	return ActionResult::Failed;
}

ActionResult ActionModemResponseLine::parseData(std::string::const_iterator first, std::string::const_iterator last)
{
	std::string::const_iterator it = first;

	// Trouver la fin de la ligne
	while ( it != last )
	{
		if ( *it == '\r' )
		{
			m_line.append( first, it );

			// Enlever les data consommées de m_receivedData
			m_receivedData.erase( 0, m_line.size() );

			return ActionResult::Completed;
		}
		else
			++it;
	}

	m_line.append( first, last );

	startTimerModemResponse( Interface::global().channel().modemResponseTimeout() );
	return ActionResult::StillActive;
}


} }
