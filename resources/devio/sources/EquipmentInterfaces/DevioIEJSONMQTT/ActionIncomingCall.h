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

#ifndef _jsonmqttie_ActionIncomingCall_h_
#define _jsonmqttie_ActionIncomingCall_h_

#include "Action.h"

namespace DevIO { namespace JsonMQTTIE {

	class ActionIncomingCall : public Action
	{
		public:
			ActionIncomingCall(Equipment & equipment);

		protected:

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

	};

} }

#endif