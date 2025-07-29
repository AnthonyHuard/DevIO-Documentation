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

#include "EventWaitCommEventResult.h"
#include "EventComError.h"
#include "EventReadResult.h"
#include "interface.h"
#include "DevIOKitFormat.h"

namespace DevIO { namespace ICModem {


// class EventWaitCommEventResult

DEFINE_DEVIO_ICMODEM_EVENT_DISPATCH( EventWaitCommEventResult )

EventWaitCommEventResult::EventWaitCommEventResult(unsigned long aError, unsigned long aOpenId, unsigned long aEventMask)
	: eventMask( aEventMask )
	, m_error( aError )
	, m_openId( aOpenId )
{
}

void EventWaitCommEventResult::process()
{
	try
	{
		Channel & channel = Interface::global().channel();

		if ( channel.comPortOverlappedResultExpired(m_openId) )
			return;

		DevIOAnalyserLogWrite( DevIO::kit::FormatedString("MSG: EventWaitCommEventResult(%s)") % ServNT::ComPort::eventMaskToText(eventMask) );

		if ( m_error != ERROR_SUCCESS )
		{
			channel.setStatus( DEVIO_SYSTEM_ERROR );
			ServNT::ComPort::ErrorSystem e = ServNT::ComPort::ErrorSystem::create( m_error, "WaitCommEvent()" );
			throw ComError::create( e.why().c_str() );
		}

		channel.updateCommModemStatus();

		COMSTAT comStatus;
		DWORD comErrors = channel.clearCommError( &comStatus );

		if ( eventMask & EV_RXCHAR )
		{
			// Lire les octets reçus
			channel.read( comStatus.cbInQue, eventMask, comErrors, comStatus );
		}
		else
		{
			// Attendre la survenu d'un nouvel évènement en provenance du port com
			channel.waitCommEvent();

			// Traiter l'événement EventReadResult sans octets
			channel.traceData( DEVIO_ANALYSER_RECEIVE, std::string(), &comErrors );

			EventReadResult eventReadResult( m_openId, eventMask, comErrors, comStatus );
			processModemResponseByChannel( eventReadResult );
		}
	}
	catch ( ComError & e )
	{
		// Traiter un événement EventComError
		EventComError eventComError( e );
		processModemResponseByChannel( eventComError );
	}
}


} }
