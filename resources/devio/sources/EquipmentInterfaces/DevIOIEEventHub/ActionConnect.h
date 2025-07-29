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

#ifndef _eventhubie_ActionConnect_h_
#define _eventhubie_ActionConnect_h_

#include "Action.h"
#include "EventCallbackConnect.h"

#pragma managed
#include <gcroot.h>
#include <msclr\marshal_cppstd.h>
#include "EventProcessor.h"

using namespace System;
using namespace System::Threading::Tasks;
using namespace System::Collections::Generic;
using namespace Microsoft::Azure::EventHubs;
using namespace Microsoft::Azure::EventHubs::Processor;

namespace DevIO { namespace EventHubIE {

	class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			Action::Result processEvent(const EventCallbackConnect& event);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

		private:
			bool storageConnection();
	};
} }

#endif