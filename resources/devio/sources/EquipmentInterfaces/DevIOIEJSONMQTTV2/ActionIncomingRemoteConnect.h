//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _jsonmqttie_ActionIncomingRemoteConnect_h_
#define _jsonmqttie_ActionIncomingRemoteConnect_h_

#include "Equipment.h"
#include "Action.h"
namespace DevIO { namespace JsonMQTTIE {

	class ActionIncomingRemoteConnect : public Action
	{
		public:
			ActionIncomingRemoteConnect(Equipment& equipment, bool connect);
			static const std::set<std::string> systemNames;

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			bool m_connect;
	};
}}
#endif