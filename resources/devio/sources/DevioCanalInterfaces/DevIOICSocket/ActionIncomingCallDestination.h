//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_ActionIncomingCallDestination_h_
#define _icsocket_ActionIncomingCallDestination_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICSocket
{

	class ActionIncomingCallDestination : public Action
	{
		public:
			ActionIncomingCallDestination(Socket &socket, const std::string &destination, const std::string &cert = "");

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			std::string m_destination;
			std::string m_cert;
	};
}}
#endif // _icsocket_ActionIncomingCallDestination_h_
