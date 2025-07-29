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

#ifndef _icmqtt_EventReconnection_h
#define _icmqtt_EventReconnection_h

#include "Event.h"

namespace DevIO { namespace ICMqtt {

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de reconnection
	class EventReconnection : public Event
	{
	public:
		EventReconnection();
		virtual void clean();

	protected:
		virtual void process();

	};
}}

#endif // _icmqtt_EventReconnection_h

