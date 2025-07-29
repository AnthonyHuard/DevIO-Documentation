//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _jsonmqttie_EventIncomingCall_h
#define _jsonmqttie_EventIncomingCall_h

#include "Event.h"
#include "Equipment.h"

namespace DevIO { namespace JsonMQTTIE {

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance d'un canal

	class EventIncomingCall : public Event
	{
		public:
			EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_SEND> channelData);

			USHORT incomingCallStatus() const;
			Equipment::s_msgInfo  m_msgInfo;

		protected:
			virtual void process();
			void trace();

		private:
			bool decodeChannelData();
			bool getmsgInfos();
			bool getEquipmentAddress(json_spirit::mObject& obj);
			void getBlocAddress(json_spirit::mObject& obj);
			void getArrayOfData(json_spirit::mArray& a, json_spirit::mObject& obj);
			void sendACK(const std::string& acknowledgeMsg);

			const DevIOAutoRequest<DEVIO_SRV_SEND> m_data;
			
			std::string m_equipmentAddress;
	};
} }

#endif