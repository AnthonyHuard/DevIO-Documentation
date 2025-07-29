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

#ifndef _jsonmqttie_ActionReadHistorical_h_
#define _jsonmqttie_ActionReadHistorical_h_

#include "Action.h"

namespace DevIO { namespace JsonMQTTIE
{

	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			
		private:
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;
			void setState(USHORT usState);

			bool readHistorical(json_spirit::mArray& dataArray, std::string& acknowledgeMsg);
			bool setRecord(const std::string& dataAddress, std::string& acknowledgeMsg, json_spirit::mObject& dataObject);
			bool sRecordTime(std::string& timestamp, _DEVIO_HISTO_RECORD& sRecord);
			bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);
			bool sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& acknowledgeMsg);

			USHORT m_numberOfHistoricalRecord;
			std::string m_timestamp;
			bool m_already;
	};

} }

#endif