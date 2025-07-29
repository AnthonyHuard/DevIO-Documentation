//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _jsonmqttie_ActionReadData_h_
#define _jsonmqttie_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "Equipment.h"

namespace DevIO { namespace JsonMQTTIE
{
	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment& event);

			virtual Result processEvent(const EventIncomingCall& evt);

		private:
			void sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid);
			void requestReadData(const std::string& blocAddress);
			void requestReadOneData(const std::string& blocAddress, const std::string& dataName);
			void registerData(const std::string& dataAddress, const std::string& blocAddress, UINT blocNo, USHORT type, USHORT usObjectType, USHORT index, USHORT usLengthMax);
			bool dataReadArray(json_spirit::mArray values, DevIO::kit::RefValue& devioValue, DEVIO_SRV_OBJECT& object);

			Result readData(json_spirit::mObject& data, bool connSynch = false);
	};
}}

#endif