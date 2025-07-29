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

#ifndef _opcuaclient_ActionReadData_h_
#define _opcuaclient_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "Equipment.h"
#include <gcroot.h>

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace Opc::Ua;
using namespace Opc::Ua::Client;

namespace DevIO { namespace OPCUAClientIE {

	class ActionReadOneData;

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			Result subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData& subAction);

			bool eventSubscribe(String ^nodeName, String ^blocAddress, UINT blocNo, ULONG queueSize, SubscribeEventHandler ^callback);
			void subscribe(String ^nodeName, String ^dataAddress, String ^blocAddress, UINT blocNo, ULONG queueSize, USHORT type, USHORT usObjectType, USHORT index, USHORT usLengthMax, SubscribeEventHandler ^callback);
			bool createItems(UINT blocNo);

			bool eventMonitoredItem(ISession^ sessionString, String ^nodeName, String^ blocAddress, UINT blocNo, ULONG queueSize, SubscribeEventHandler ^callback);
			void monitoredItem(ISession^ session, String ^nodeName, String ^dataAddress, String ^blocAddress, UINT blocNo, ULONG queueSize, USHORT type,
				USHORT usObjectType, USHORT index, USHORT usLengthMax, SubscribeEventHandler ^callback);
			static void opcuaTimeToDevIOTime(DateTime^ date, DevIOTime& devioTime);

			static void monitoredItemNotification(MonitoredItem ^mi, MonitoredItemNotificationEventArgs ^e);
			static void monitoredItemNotificationEvent(MonitoredItem ^mi, MonitoredItemNotificationEventArgs ^e);
			static void monitoredItemConditionState(DevIOMonitoredItem^ monitoredItem, ConditionState^ condition);
			static void monitoredItemDialogConditionState(DevIOMonitoredItem^ monitoredItem, DialogConditionState^ state);
			static BaseEventState^ constructEvent(ISession^ session, DevIOMonitoredItem^ monitoredItem,
				EventFieldList^ notification, Dictionary<NodeId^, NodeId^>^ eventTypeDictionary);
			static ReferenceDescriptionCollection^ browse(ISession^ session, BrowseDescription^ nodeToBrowse);
			static NodeId^ findEventType(MonitoredItem^ monitoredItem, EventFieldList^ notification);
			static ReferenceDescriptionCollection^ browseSuperTypes(ISession^ session, NodeId^ typeId);

			size_t m_currentObject;
	};
}}
#endif
