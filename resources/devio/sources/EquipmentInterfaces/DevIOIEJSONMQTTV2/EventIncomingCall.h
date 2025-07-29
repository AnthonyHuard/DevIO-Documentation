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

		private:
			bool decodeChannelData();
			bool getMsgInfos();

			bool getEquipmentAddress(json_spirit::mObject& obj);
			bool getEquipmentAddress(std::string topic);
			void getBlocAddress(json_spirit::mObject& obj);

			void getArrayData(std::list<Equipment::s_dataArray>& a, json_spirit::mObject& obj);
			void getIncomingRemoteCnxArrayData();

			void sendACK(const std::string& acknowledgeMsg);
			
			void unsollicitedRead(const std::string& blocAddress, json_spirit::mArray& dataArray, bool& readHisto);
			void unsollicitedHisto(const std::string& blocAddress, json_spirit::mArray& dataArray);
			void unsollicitedReadOneData(json_spirit::mArray& dataArray, bool& readHisto);
			void sendUnsollData();
			bool unsollicitedData(json_spirit::mObject& obj, DEVIO_SRV_OBJECT& object);
			bool unsollicitedRecord(json_spirit::mObject& obj, _DEVIO_HISTO_RECORD& devioHistoRecord);		

			const DevIOAutoRequest<DEVIO_SRV_SEND> m_data;

			std::string m_equipmentAddress;
			bool m_incomingRemoteConnect;
			bool m_incomingRemoteDisconnect;
			bool m_discovering;
	};
} }

#endif