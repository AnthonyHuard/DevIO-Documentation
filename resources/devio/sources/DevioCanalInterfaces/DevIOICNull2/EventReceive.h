//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_EventReceive_h
#define _icnull2_EventReceive_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICNull2
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de mise à jour des destinations d'appel entrant
	class EventReceive : public Event
	{
		public:
			EventReceive(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingSmsRequest, USHORT iTouche);
			
		protected:
			virtual void process();
			DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> m_incomingSmsRequest;

		private:
			USHORT m_iTouche;
	};

} }

#endif // _icsocket_EventIncomingCallDestination_h
