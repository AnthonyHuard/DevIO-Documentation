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

#ifndef _icmqtt_EventDisconnection_h
#define _icmqtt_EventDisconnection_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICMqtt {

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de déconnection
	class EventDisconnection : public Event
	{
		public:
			EventDisconnection();
			virtual void clean();

		protected:
			virtual void process();

		};
	}
}

#endif // _icmqtt_EventDisconnection_h
