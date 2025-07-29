//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_EventIncomingCallDestination_h
#define _icsocket_EventIncomingCallDestination_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICSocket
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de mise à jour des destinations d'appel entrant
	class EventIncomingCallDestination : public Event
	{
		public:
			EventIncomingCallDestination(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingCallDestinationRequest);
			
		protected:
			virtual void process();
			DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> m_incomingCallDestinationRequest;
	};

} }

#endif // _icsocket_EventIncomingCallDestination_h
