//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _orangeie_EventIncomingCall_h
#define _orangeie_EventIncomingCall_h

#include "Event.h"
#include "Equipment.h"

namespace DevIO { namespace OrangeIE {

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance d'un canal

	class EventIncomingCall : public Event
	{
		public:
			EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_SEND> channelData);

		protected:
			virtual void process();
			void trace();

			bool decodeChannelData();
			bool getmsgInfos();
			bool getdevEui(std::string & deveui,json_spirit::mObject obj);
			bool getTags(json_spirit::mObject obj);

		private:
			const DevIOAutoRequest<DEVIO_SRV_SEND> m_data;
			std::vector<std::string> m_vectAddr;
			Equipment::s_msgInfo  m_msgInfo;
	};
} }

#endif