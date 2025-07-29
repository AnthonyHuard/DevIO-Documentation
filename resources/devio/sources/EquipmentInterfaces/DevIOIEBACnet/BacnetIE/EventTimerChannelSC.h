//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _bacnetie_EventTimerChannelSC_h
#define _bacnetie_EventTimerChannelSC_h

#include "BACnetIE/Event.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer

	class EventTimerChannelSC : public Event, public DevIOTimerEvent
	{
		public:
			EventTimerChannelSC(const DevIOTimerEvent& timerEvent, const std::string& urlEndpoint);

		protected:
			virtual void process();

			std::string m_urlEndpoint;
	};

	class EventTimerWebsocketClient : public Event, public DevIOTimerEvent
	{
		public:
			EventTimerWebsocketClient(const DevIOTimerEvent& timerEvent, HTTP_CONNECTION_ID& connectionId);

		protected:
			virtual void process();

			HTTP_CONNECTION_ID m_connectionId;
	};

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un websocket close

	class EventCloseWebsocketClient : public Event
	{
		public:
			EventCloseWebsocketClient(HTTP_CONNECTION_ID& connectionId);

		protected:
			virtual void process();

			HTTP_CONNECTION_ID m_connectionId;
	};

	

} }

#endif // _bacnetie_EventTimerChannelSC_h
