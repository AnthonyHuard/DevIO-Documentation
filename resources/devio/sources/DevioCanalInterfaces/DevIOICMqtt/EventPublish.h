//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icmqtt_EventPublish_h
#define _icmqtt_EventPublish_h

#include "Event.h"

namespace DevIO {
	namespace ICMqtt {

		class EventPublish : public Event
		{
			public:
				EventPublish(DevIOAutoRequest<DEVIO_SRV_SEND> publishRequest);
				virtual void clean();

			protected:
				virtual void process();
				DevIOAutoRequest<DEVIO_SRV_SEND> m_publishRequest;

				void decodeMsg(std::string& buffer, std::string& topicName, std::string& qos, std::string& msgId, std::string& ackMsg, bool& sendAck);
		};

	}
}
#endif // _icmqtt_EventPublish_h