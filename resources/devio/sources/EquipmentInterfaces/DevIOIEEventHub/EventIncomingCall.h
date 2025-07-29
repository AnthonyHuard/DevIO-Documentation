//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _eventhubie_EventIncomingCall_h
#define _eventhubie_EventIncomingCall_h

#include "Event.h"
#include "Equipment.h"

namespace DevIO { namespace EventHubIE {

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance d'un canal

	class EventIncomingCall : public Event
	{
		public:
			EventIncomingCall(const std::string& data);
			Equipment::s_msgInfo  m_msgInfo;

		protected:
			virtual void process();

		private:
			bool decodeProcessData();
			bool getmsgInfos();
			bool getEquipmentAddress(json_spirit::mObject& obj);
			void getBlocAddress(json_spirit::mObject& obj);
			void getArrayOfData(json_spirit::mArray& a, json_spirit::mObject& obj);
			void decodeArrayData();

			std::string m_data;
			std::string m_equipmentAddress;
	};
} }

#endif