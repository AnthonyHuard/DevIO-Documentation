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

#ifndef _opcuaclient_ActionConnect_h_
#define _opcuaclient_ActionConnect_h_

#include "Action.h"
#include "Interface.h"

#include <gcroot.h>

using namespace System;
using namespace Opc::Ua;
using namespace Opc::Ua::Client;
using namespace Opc::Ua::Client::Controls;

namespace DevIO { namespace OPCUAClientIE {

	class EventOnReverseConnectCallback;
	class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventOnReverseConnectCallback & event);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

		private:
			bool browseEquipment(String ^parent);
			void serverUrl();
			Result finalize(String^ displayName, String ^serverUrl);

			gcroot<String^> m_serverUrl;
			gcroot<EndpointDescription^> m_selectedEndpoint;
	};

}}

#endif
