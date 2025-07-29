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

#include "EventReadResult.h"
#include "EventComError.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventReadResult

DEFINE_DEVIO_ICMODEM_EVENT_DISPATCH( EventReadResult )

EventReadResult::EventReadResult(unsigned long aOpenId, unsigned long aEventMask, unsigned long aComErrors, const COMSTAT & aComStatus)
	: eventMask( aEventMask )
	, comErrors( aComErrors )
	, comStatus( aComStatus )
	, m_error( ERROR_SUCCESS )
	, m_openId( aOpenId )
{
}

EventReadResult::EventReadResult(unsigned long aError, unsigned long aOpenId, unsigned long aEventMask, unsigned long aComErrors, const COMSTAT & aComStatus, unsigned long aNumberOfBytesTransferred, const char * aData)
	: eventMask( aEventMask )
	, comErrors( aComErrors )
	, comStatus( aComStatus )
	, data( aData, aNumberOfBytesTransferred )
	, m_error( aError )
	, m_openId( aOpenId )
{
}

void EventReadResult::process()
{
	try
	{
		Channel & channel = Interface::global().channel();

		if ( channel.comPortOverlappedResultExpired(m_openId) )
			return;

		DevIOAnalyserLogWrite( "MSG: EventReadResult" );

		if ( m_error != ERROR_SUCCESS )
		{
			channel.setStatus( DEVIO_SYSTEM_ERROR );
			ServNT::ComPort::ErrorSystem e = ServNT::ComPort::ErrorSystem::create( m_error, "ReadFile()" );
			throw ComError::create( e.why().c_str() );
		}

		// Attendre la survenu d'un nouvel évènement en provenance du port com
		channel.waitCommEvent();

		// Traiter l'événement EventReadResult
		channel.traceData( DEVIO_ANALYSER_RECEIVE, data, &comErrors );

		processModemResponseByChannel( *this );
	}
	catch ( ComError & e )
	{
		// Traiter un événement EventComError
		EventComError eventComError( e );
		processModemResponseByChannel( eventComError );
	}
}


} }
