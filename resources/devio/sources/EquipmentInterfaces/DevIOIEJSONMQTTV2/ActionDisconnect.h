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

#ifndef _jsonmqttie_ActionDisconnect_h_
#define _jsonmqttie_ActionDisconnect_h_

#include "Action.h"
#include "EventIncomingCall.h"

namespace DevIO { namespace JsonMQTTIE {

	class ActionDisconnect : public Action
	{
		public:
			ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & evt);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

		private:
			void subActionDisconnect();
			void sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid);
			bool disconnectResponse(std::list<Equipment::s_dataArray>& dataArrayList);
			Result processEvent(const EventIncomingCall & evnt);
	};

} }

#endif