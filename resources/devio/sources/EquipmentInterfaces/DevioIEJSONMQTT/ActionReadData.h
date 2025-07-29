//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _jsonmqttie_ActionReadData_h_
#define _jsonmqttie_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "DevioOPCServer.h"

namespace DevIO { namespace JsonMQTTIE
{
	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & event);

		private:
			void opcState2DevioState(enum e_DEVIO_Status & usDevioStatus, USHORT usOPCState);
			bool readRealData(json_spirit::mArray& dataArray, std::string& acknowledgeMsg);
			bool additionalMessage(json_spirit::mArray& dataArray, std::string& acknowledgeMsg);
			bool setData(const std::string& dataAddress, std::string& acknowledgeMsg, json_spirit::mObject& dataObject);
			bool sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& acknowledgeMsg);

			bool m_readRealDataCompleted;
			PDEVIO_SRV_WRITE m_request;
	};
} }

#endif