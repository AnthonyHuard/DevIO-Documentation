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

#ifndef _jsonmqttie_ActionDiscovery_h_
#define _jsonmqttie_ActionDiscovery_h_

#include "Action.h"

namespace DevIO { namespace JsonMQTTIE
{
	class ActionDiscovery : public Action
	{
		
		public:
			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			virtual Result processEvent(const EventIncomingCall & evt);

		private:
			Action::Result sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, Action::Result res);

			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
	};
}}
#endif