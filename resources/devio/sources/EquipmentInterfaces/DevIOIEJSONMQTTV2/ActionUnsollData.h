//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _jsonmqttie_ActionUnsollData_h_
#define _jsonmqttie_ActionUnsollData_h_

#include "Equipment.h"
#include "Action.h"
#include "DevioOPCServer.h"
namespace DevIO { namespace JsonMQTTIE {

	class ActionUnsollData : public Action
	{
		public:
			ActionUnsollData(Equipment& equipment, Equipment::s_msgInfo&  msgInfo);
			static const std::set<std::string> systemNames;

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			bool readData(bool& readHisto);
			bool setItems(const std::string& dataAddress, const std::string& blocAddress, json_spirit::mObject& dataObject);
			bool dataReadArray(json_spirit::mArray values, DevIO::kit::RefValue& devioValue, Equipment::registrationInfo& item);
			void sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& acknowledgeMsg);

			Equipment::s_msgInfo m_msgInfo;
	};
}}
#endif