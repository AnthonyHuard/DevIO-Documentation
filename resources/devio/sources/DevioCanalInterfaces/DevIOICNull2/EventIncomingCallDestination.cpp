//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventIncomingCallDestination.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICNull2 {


//-----------------------------------------------------------------------------
// class EventConnection
//-----------------------------------------------------------------------------
EventIncomingCallDestination::EventIncomingCallDestination(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingCallDestinationRequest)
	: m_incomingCallDestinationRequest( incomingCallDestinationRequest )
{
}

void EventIncomingCallDestination::process()
{
	DevIOAnalyserLogWrite( "MSG: <<<<<<   Initialisation >>>>>>>");

	Interface::global().setRequest(m_incomingCallDestinationRequest); // Sauvegarde les données pour les IncomingCalls
}


} }
