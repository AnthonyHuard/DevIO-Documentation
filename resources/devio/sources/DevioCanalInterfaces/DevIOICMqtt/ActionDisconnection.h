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

#ifndef _icmqtt_ActionDisconnection_h_
#define _icmqtt_ActionDisconnection_h_

#include "stdafx.h"
#include "Interface.h"
#include "ActionMqttClient.h"

namespace DevIO { namespace ICMqtt {

		class ActionDisconnection : public ActionMqttClient
		{
			public:
				ActionDisconnection(MqttClient & mqttClient);

			protected:
				virtual std::string traceName() const;
				virtual void clean();
				virtual Result start();

				virtual Result processEvent(const EventCbRcnxListener & event);
		};
	}
}
#endif // _icmqtt_ActionDisconnect_h_