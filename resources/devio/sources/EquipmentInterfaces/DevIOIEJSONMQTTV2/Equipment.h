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

#ifndef _jsonmqttie_equipment_h_
#define _jsonmqttie_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace JsonMQTTIE {

	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventHttpResponse;
	class EventIncomingCall;

	class Equipment
	{
		public:
			
			struct s_dataArray
			{
				s_dataArray() {}
				s_dataArray(json_spirit::mArray& a, const std::string& b) : dataArray(a), blocAddress(b) {}
				json_spirit::mArray dataArray;
				std::string blocAddress;
			};

			struct s_msgInfo
			{
				std::string qos;
				std::string topicName;
				std::string msgid;
				std::string frame;
				std::string blocAddress;
				std::list<s_dataArray> dataArrayList;
				bool isBlocAddress = false;
			};

			struct registrationInfo
			{
				std::string dataAddress;
				std::string blocAddress;
				std::string qos;
				std::string topicName;
				std::string msgid;
				std::string ack;
				_DEVIO_VALUE sValue;
				_DEVIO_OBJECT_HANDLE hHandle;
				_DEVIO_OBJECT_HANDLE hEquipmentHandle;
				_DEVIO_OBJECT_HANDLE hBlocHandle;
				USHORT type;
				USHORT usObjectType;
				USHORT usLengthMax;
				USHORT index;
				UINT blocNo;
				USHORT usState;
				_DEVIO_TIME sTime;
				boost::shared_array<BYTE> arrayMemory;
			};
			typedef std::list<registrationInfo> RegistrationDataList;
			typedef std::map<std::string, std::list<registrationInfo>> RegistrationDataMap;

			struct BlocDesc {
				USHORT numberOfData;
				ULONG additionalLength;
			};
			typedef boost::shared_ptr<BlocDesc> BlocDescPtr;
			typedef boost::weak_ptr<BlocDesc> BlocDescWeakPtr;

			typedef boost::shared_ptr<DEVIO_SRV_READ> ReadRequestPtr;
			typedef std::set<USHORT> DataPresence;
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

			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			bool isUnneeded() const;
			void setConnected(bool connected);
			void setKnownByDevio(bool knownByDevio){ m_knownByDevio = knownByDevio;}
			bool getKnownByDevio(){return m_knownByDevio;}
			void restartInactivityTimer();

			bool remoteConnect() const {return m_remoteConnect;}
			void setStartRemoteConnect (bool startRemoteconnect){ m_startRemoteConnect = startRemoteconnect;}
			bool startRemoteConnect() const {return m_startRemoteConnect;}

			INT	getTimeOut() const { return m_timeOut;}
			INT	getRetryMax() const { return m_retryMax;}
			void setEquipmentHandle(_DEVIO_OBJECT_HANDLE aEquipmentHandle){m_equipmentHandle=aEquipmentHandle;}
			_DEVIO_OBJECT_HANDLE getEquipmentHandle() { return m_equipmentHandle;}

			void startTimer(unsigned long delay = 0);
			void stopTimer();
			void startInactivityTimer();
			void setInactivityTimeout(unsigned long timeout);

			void startAction(Action * pAction);
			void unsollicitedDisconnect();
			
			void pushBackMsgInfo(s_msgInfo& msgInfo);
			std::vector<s_msgInfo>* getMsgInfo(){return &m_mesg;}

			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout);

			size_t registerBloc(PDEVIO_SRV_READ readRequest);
			static void getAllBlocList(AllBlocList& allBlocList);
			static bool readBloc(BlocPtr bloc);
			void unsollicitedRead(registrationInfo& item);
			void setSynchronizationData(json_spirit::mObject synchronizationData) { m_synchronizationData = synchronizationData; }

			RegistrationDataMap& registereData() {return m_registrationDataMap;}
			json_spirit::mObject& synchronizationData() { return m_synchronizationData; }

			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(EventIncomingCall & evnt);

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			const EquipmentId id;

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void stopInactivityTimer();
			void sendNAK();
			void sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& msg);
			void setPvData(DEVIO_SRV_OBJECT& object, PCHAR data, registrationInfo& item);

			bool setObjectValue(DEVIO_SRV_OBJECT& object, registrationInfo & registration, PCHAR requestTail, ULONG& currentAdditionalLength);

			ActionQueue m_actions;

			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			DevIOTimer * m_timer;
			bool m_connected;
			bool m_knownByDevio;
			bool m_remoteConnect;
			bool m_startRemoteConnect;
			std::vector<s_msgInfo> m_mesg;
			json_spirit::mObject m_synchronizationData;

			INT m_timeOut;
			INT m_retryMax;
			_DEVIO_OBJECT_HANDLE m_equipmentHandle;

			BlocDescList m_blocList;
			DevIOMutex m_blocListMutex;

			static AllBlocList m_allBlocList;
			static DevIOMutex m_allBlocListMutex;

			RegistrationDataMap m_registrationDataMap;
	};
} }
#endif 
