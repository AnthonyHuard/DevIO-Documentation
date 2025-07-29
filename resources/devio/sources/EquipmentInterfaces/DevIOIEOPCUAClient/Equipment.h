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

#ifndef _opcuaclient_equipment_h_
#define _opcuaclient_equipment_h_

#include "EquipmentId.h"
#include "Action.h"
#include <gcroot.h>

using namespace System;
using namespace System::Security::Cryptography::X509Certificates;
using namespace Opc::Ua;
using namespace Opc::Ua::Client;

namespace DevIO {namespace OPCUAClientIE {

	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventHttpResponse;
	class EventOnDataChangeCallback;

	ref class SubscribeEventArgs : EventArgs
	{
		public:
			
			String^ getItemAddress() { return m_itemAddress; }
			void setItemAddress(String ^itemAddress) { m_itemAddress = itemAddress; }

			String^ getEquipmentAddress() { return m_equipmentAddress; }
			void setEquipmentAddress(String ^equipmentAddress) { m_equipmentAddress = equipmentAddress; }

			String^ getEquipmentCallAddress() { return m_equipmentCallAddress; }
			void setEquipmentCallAddress(String ^equipmentCallAddress) { m_equipmentCallAddress = equipmentCallAddress; }

			String^ getBlocAddress() { return m_blocAddress; }
			void setBlocAddress(String ^blocAddress) { m_blocAddress = blocAddress; }

			DataValue ^ getItemValue() { return m_itemValue; }
			void setItemValue(DataValue ^ itemValue) { m_itemValue = itemValue; }

			StatusCode getStatusCode() { return m_statusCode; }
			void setStatusCode(StatusCode statusCode) { m_statusCode = statusCode; }

			DevIOTime getItemTime() { return DevIOTime(m_seconds, m_milliSeconds); }
			void setItemTime(time_t seconds, USHORT milliSeconds) { m_seconds = seconds;  m_milliSeconds = milliSeconds; }

			void setBlocNo(UINT blocNo) { m_blocNo = blocNo; }
			UINT getBlocNo() { return m_blocNo; }

			void setItemType(USHORT type) { m_type = type; }
			USHORT getItemType() { return m_type; }

			void setObjectType(USHORT objectType) { m_usObjectType = objectType; }
			USHORT getObjectType() { return m_usObjectType; }

			void setLengthMax(USHORT usLengthMax) { m_usLengthMax = usLengthMax; }
			USHORT getLengthMax() { return m_usLengthMax; }

			void setIndex(USHORT index) { m_index = index; }
			USHORT getIndex() { return m_index; }

			void setHandle(_DEVIO_OBJECT_HANDLE handle) { m_hHandle = handle; }
			_DEVIO_OBJECT_HANDLE getHandle() { return m_hHandle; }

			void setEquipmentHandle(_DEVIO_OBJECT_HANDLE equipmentHandle) { m_hEquipmentHandle = equipmentHandle; }
			_DEVIO_OBJECT_HANDLE getEquipmentHandle() { return m_hEquipmentHandle; }

			void setBlocHandle(_DEVIO_OBJECT_HANDLE blocHandle) { m_hBlocHandle = blocHandle; }
			_DEVIO_OBJECT_HANDLE getBlocHandle() { return m_hBlocHandle; }

		private:
			String ^ m_itemAddress;
			String ^ m_equipmentAddress;
			String ^ m_equipmentCallAddress;
			String ^ m_blocAddress;
			DataValue ^ m_itemValue;
			StatusCode m_statusCode;
			UINT m_blocNo;
			USHORT m_type;
			USHORT m_usObjectType;
			USHORT m_usLengthMax;
			USHORT m_index;
			USHORT m_milliSeconds;
			time_t m_seconds;
			_DEVIO_OBJECT_HANDLE m_hHandle;
			_DEVIO_OBJECT_HANDLE m_hEquipmentHandle;
			_DEVIO_OBJECT_HANDLE m_hBlocHandle;
	};
	delegate void SubscribeEventHandler(Object ^sender, SubscribeEventArgs ^e);
	
	class Equipment
	{
		public:
			struct itemInfo
			{
				std::string dataAddress;
				std::string equipmentAddress;
				std::string equipmentCallAddress;
				std::string blocAddress;
				_DEVIO_VALUE sValue;
				DevIOTime time;
				_DEVIO_OBJECT_HANDLE hHandle;
				_DEVIO_OBJECT_HANDLE hEquipmentHandle;
				_DEVIO_OBJECT_HANDLE hBlocHandle;
				USHORT type;
				USHORT usObjectType;
				USHORT usLengthMax;
				USHORT index;
				USHORT usState;
				UINT blocNo;
				boost::shared_array<BYTE> arrayMemory;
			};

			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;
			typedef Collections::Generic::Dictionary<String ^, MonitoredItem ^> MonitoredItemDictionary;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected);

			void startTimer(unsigned long delay);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;
			void unsollicitedDisconnect();

			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{
				m_retryMax = retry; m_timeOut = timeout;
			}

			void setEquipmentHandle(_DEVIO_OBJECT_HANDLE aEquipmentHandle) { m_equipmentHandle = aEquipmentHandle; }
			_DEVIO_OBJECT_HANDLE getEquipmentHandle() { return m_equipmentHandle; }

			const bool read() { return m_read; };

			const std::string & serverName() {return m_serverName; }
			void setServerName(std::string serverName) { m_serverName = serverName;}

			const std::string& equipmentBranch() { return m_equipmentBranch; }
			void setEquipmentBranch(std::string equipmentBranch) { m_equipmentBranch = equipmentBranch; }

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			std::string getEquipmentIndex() const { return m_equipmentIndex; }
			std::string securityPolicy() const { return m_securityPolicy; }
			bool nodeID() const { return m_nodeID; }
			bool reverseConnect() const { return m_reverseConnect; }
			bool getReverseConnectEndpoint() const { return m_getReverseConnectEndpoint; }

			ULONG queueSize() const;

			void startInactivityTimer();
			void stopInactivityTimer();

			gcroot<IUserIdentity^>& identity() { return m_identity; }
			gcroot<array<unsigned char>^>& serverCertificate() { return m_serverCertificate; }
			gcroot<MessageSecurityMode>& securityMode() { return m_securityMode; }

			void processEvent(const EventTimerEquipmentInactivity& event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(EventOnDataChangeCallback & evnt);
			void processEvent(EventOnReverseConnectCallback & evnt);

			const EquipmentId id;

			void unSubscribe();
			static void callback(Object ^o, SubscribeEventArgs ^ea);

			gcroot<Subscription ^> m_subscription;
			gcroot<MonitoredItemDictionary ^> m_monitoredItemsClientHandle = gcnew MonitoredItemDictionary();
			gcroot<MonitoredItemNotificationEventHandler ^> m_MonitoredItem_Notification;
			gcroot<ISession ^> &session() { return m_session; }
			gcroot<array<NodeId^>^>& knownEventTypes() {
				m_knownEventTypes = gcnew array<NodeId^>
				{
					ObjectTypeIds::BaseEventType,
					ObjectTypeIds::ConditionType,
					ObjectTypeIds::DialogConditionType,
					ObjectTypeIds::AlarmConditionType,
					ObjectTypeIds::ExclusiveLimitAlarmType,
					ObjectTypeIds::NonExclusiveLimitAlarmType,
					ObjectTypeIds::AuditEventType,
					ObjectTypeIds::AuditUpdateMethodEventType
				};
				return m_knownEventTypes;
			}
			
			typedef Collections::Generic::Dictionary<NodeId ^, NodeId ^> evtTypeDictionary;
			gcroot<evtTypeDictionary ^> m_eventTypeDictionary = gcnew evtTypeDictionary();

			typedef boost::shared_ptr<DEVIO_SRV_READ> ReadRequestPtr;
			typedef std::set<USHORT> DataPresence;
			struct BlocDesc {
				USHORT numberOfData;
				ULONG additionalLength;
			};
			typedef boost::shared_ptr<BlocDesc> BlocDescPtr;
			typedef boost::weak_ptr<BlocDesc> BlocDescWeakPtr;
			struct Bloc {
				BlocDescWeakPtr blocDesc;
				ReadRequestPtr request;
				ULONG currentAdditionalLength;
				DataPresence presence;
			};
			typedef boost::shared_ptr<Bloc> BlocPtr;
			typedef std::vector<BlocDescPtr> BlocDescList;
			typedef std::map<size_t, BlocPtr> BlocList;
			typedef std::map<EquipmentId, BlocList> AllBlocList;

			size_t registerBloc(PDEVIO_SRV_READ readRequest);
			static USHORT opcVariantToDevio(USHORT usDevIOObjectType, USHORT usObjectType, USHORT usLengthMax, Variant ^variant, _DEVIO_VALUE& sValue);
			static void getAllBlocList(AllBlocList& allBlocList);
			static void opcStatusCodeToDevio(USHORT& usState, StatusCode statusCode);
			static bool readBloc(BlocPtr bloc);
			static bool setObjectValue(DEVIO_SRV_OBJECT& object, EventOnDataChangeCallback & evnt, PCHAR requestTail, ULONG& currentAdditionalLength);

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent& event);
			void unsollicitedRead(EventOnDataChangeCallback & evnt);
			void setSecurityMode(const std::string& securityMode);
			bool setServerCertificate(const std::string& cnOrFileName);

			std::string m_equipmentIndex;
			std::string m_serverName;
			std::string m_equipmentBranch;
			std::string m_securityPolicy;
			bool m_connected;
			bool m_nodeID;
			bool m_reverseConnect;
			bool m_getReverseConnectEndpoint;
			bool m_certificateStore;
			bool m_currentUser;
			bool m_read;
			ULONG m_queueSize;
			unsigned long m_inactivityTimeout;
			INT m_retryMax;
			INT m_timeOut;
			DevIOTimer * m_timer;
			DevIOTimer * m_inactivityTimer;
			ActionQueue m_actions;

			_DEVIO_OBJECT_HANDLE m_equipmentHandle;

			BlocDescList m_blocList;
			DevIOMutex m_blocListMutex;

			static AllBlocList m_allBlocList;
			static DevIOMutex m_allBlocListMutex;

			gcroot<ISession ^> m_session;
			gcroot<array<NodeId^>^> m_knownEventTypes;
			gcroot<IUserIdentity^> m_identity;
			gcroot<array<unsigned char>^> m_serverCertificate;
			gcroot<MessageSecurityMode> m_securityMode;
	};

	ref struct Data
	{
		String^ address;
		USHORT type;
		USHORT objectType;
		USHORT usLengthMax;
		USHORT index;
		_DEVIO_OBJECT_HANDLE dataHandle;
	};
	typedef Collections::Generic::List<Data^> dataList;
	ref class DevIOMonitoredItem : MonitoredItem
	{
		public:
			DevIOMonitoredItem(Equipment& equipment, MonitoredItem ^templt)
				: MonitoredItem(templt)
				, m_equipment(equipment) {}


			String^ getEquipmentAddress() { return gcnew String(m_equipment.id.equipmentAddress.c_str()); }
			String^ getEquipmentCallAddress() { return gcnew String(m_equipment.id.equipmentCallAddress.c_str()); }

			void BlocAddress(String ^blocAddress) { m_blocAddress = blocAddress; }
			String ^getBlocAddress() { return m_blocAddress; }

			void BlocNo(UINT blocNo) { m_blocNo = blocNo; }
			UINT getBlocNo() { return m_blocNo; }

			void Type(USHORT type) { m_type = type; }
			USHORT getType() { return m_type; }

			void ObjectType(USHORT objectType) { m_usObjectType = objectType; }
			USHORT getObjectType() { return m_usObjectType; }

			void LengthMax(USHORT usLengthMax) { m_usLengthMax = usLengthMax; }
			USHORT getLengthMax() { return m_usLengthMax; }

			void Index(USHORT index) { m_index = index; }
			USHORT getIndex() { return m_index; }

			void DataHandle(_DEVIO_OBJECT_HANDLE dataHandle) { m_hHandle = dataHandle; }
			_DEVIO_OBJECT_HANDLE getDataHandle() { return m_hHandle; }

			void EquipmentHandle(_DEVIO_OBJECT_HANDLE equipmentHandle) { m_hEquipmentHandle = equipmentHandle; }
			_DEVIO_OBJECT_HANDLE getEquipmentHandle() { return m_hEquipmentHandle; }

			void BlocHandle(_DEVIO_OBJECT_HANDLE blocHandle) { m_hBlocHandle = blocHandle; }
			_DEVIO_OBJECT_HANDLE getBlocHandle() { return m_hBlocHandle; }

			dataList^ BlocData() { return m_blocData; }

			Equipment& equipment() { return m_equipment; }
		private:
			Equipment& m_equipment;
			String ^ m_blocAddress;
			UINT m_blocNo;
			USHORT m_type;
			USHORT m_usObjectType;
			USHORT m_usLengthMax;
			USHORT m_index;
			dataList ^ m_blocData = gcnew dataList();
			_DEVIO_OBJECT_HANDLE m_hHandle;
			_DEVIO_OBJECT_HANDLE m_hEquipmentHandle;
			_DEVIO_OBJECT_HANDLE m_hBlocHandle;	
	};
}}
#endif

