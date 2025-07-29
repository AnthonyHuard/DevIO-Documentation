//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_EventIncomingCall_h
#define _icnull2_EventIncomingCall_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICNull2
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de mise à jour des destinations d'appel entrant
	class EventIncomingCall : public Event
	{
		public:
			EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingCallRequest, USHORT iTouche);
			
		protected:
			virtual void process();
			DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> m_incomingCallRequest;
			void NotifyStatus(int usStatusConnection);

		private:
			USHORT m_iTouche;
	};

} }

#endif // _icsocket_EventIncomingCallDestination_h
