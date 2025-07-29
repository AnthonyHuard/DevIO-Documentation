//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IEOpPr_ActionConnect_h_
#define _IEOpPr_ActionConnect_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>

#include "EquipmentId.h"
#include "ActionSubscriptions.h"

#include <boost/shared_array.hpp>
#include <list>

#include <gcroot.h>

using namespace System::Threading::Tasks;

namespace DevIO { namespace IEOpenProtocol
{
	class ActionReadOneData;
	class ActionWriteOneData;
	class ActionSubscription;
	class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			void ParseParameters(std::string const& parameters);

			ref class BLMConnect {
			public:
				BLMConnect(EquipmentIdManaged^ id) : equipmentId(id) {};
				Object^ ConnectTo();
				Task<Object^>^ ConnectToAsync(Object^ ci);
				void ProcessConnectionResult(Task<Object^>^ t);

			private:
				Object^ connInfo;
				Object^ deviceInfo;
				EquipmentIdManaged^ equipmentId;
			};

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventBLM& evt);
			virtual Result processEvent(const EventChannel& evt);
			Result subActionWriteTimeCompleted(Result subActionResult, ActionWriteOneData & subAction);
			Result subActionReadToolDataCompleted(Result subActionResult, ActionReadOneData & subAction);
			Result subActionReadObjectCompleted(Result subActionResult, ActionReadOneData & subAction);
			Result subActionSubscriptionCompleted(Result subActionResult, ActionSubscription & subAction);
			gcroot<BLMConnect^> m_currentBLMConnection;

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
			DEVIO_SRV_OBJECT m_object;
			DEVIO_SRV_OBJECT m_timeObject;
			DEVIO_SRV_OBJECT m_toolDataObject;
			std::list<ActionSubscription::Data> m_subscList;
	};

} }

#endif
