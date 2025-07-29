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

#include "EventWriteResult.h"
#include "EventComError.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventWriteResult

DEFINE_DEVIO_ICMODEM_EVENT_DISPATCH( EventWriteResult )

EventWriteResult::EventWriteResult(unsigned long aError, unsigned long aOpenId, unsigned long aNumberOfBytesTransferred, unsigned long aWriteId)
	: numberOfBytesTransferred( aNumberOfBytesTransferred )
	, writeId( aWriteId )
	, m_error( aError )
	, m_openId( aOpenId )
{
}

void EventWriteResult::process()
{
	if ( Interface::global().channel().comPortOverlappedResultExpired(m_openId) )
		return;

	DevIOAnalyserLogWrite( "MSG: EventWriteResult" );

	if ( m_error != ERROR_SUCCESS )
	{
		Interface::global().channel().setStatus( DEVIO_SYSTEM_ERROR );

		// Traiter un événement EventComError
		ServNT::ComPort::ErrorSystem errorSystem = ServNT::ComPort::ErrorSystem::create( m_error, "WriteFile()" );
		ComError comError = ComError::create( errorSystem.why().c_str() );
		EventComError eventComError( comError );
		processByChannel( eventComError );
	}

	processByChannel( *this );
}


} }
