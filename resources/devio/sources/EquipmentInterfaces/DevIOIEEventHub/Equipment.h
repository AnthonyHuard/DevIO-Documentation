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

#ifndef _eventhubie_equipment_h_
#define _eventhubie_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace EventHubIE {

	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventIncomingCall;
	class EventCallbackConnect;

	class Equipment
	{
		public:
			
			struct s_msgInfo
			{
				std::string frame;
				std::string blocAddress;
				json_spirit::mArray dataArray;
			};

			struct registrationInfo
			{
				std::string dataAddress;
				std::string blocAddress;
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
				boost::shared_array<BYTE> arrayMemory;
			};
			typedef std::list<registrationInfo> registrationDataList;
			typedef std::list<registrationInfo>::iterator iregistrationDataList;
			typedef std::map<std::string, std::list<registrationInfo>> registrationDataMap;
			typedef std::map<std::string, std::list<registrationInfo>>::iterator iregistrationDataMap;
			typedef std::pair<std::string, std::list<registrationInfo>> registrationDataMap_pair;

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

			ActionQueue getAction();

			bool connected() const;
			bool isUnneeded() const;
			void setConnected(bool connected);
			void restartInactivityTimer();

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }
			void setEquipmentHandle(_DEVIO_OBJECT_HANDLE aEquipmentHandle){m_EquipmentHandle=aEquipmentHandle;}
			_DEVIO_OBJECT_HANDLE getEquipmentHandle() { return m_EquipmentHandle; }

			void startTimer(unsigned long delay = 0);
			void stopTimer();
			void startInactivityTimer();

			void startAction(Action * pAction);
			void unsollicitedDisconnect();
			void setInactivityTimeout(unsigned long timeout);

			std::string configurationName() { return m_configurationName; }
			
			void pushBackMsgInfo(s_msgInfo& msgInfo);
			std::vector<s_msgInfo>* getMsgInfo(){return &m_mesg;}

			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{
				m_retryMax = retry; m_timeOut = timeout;
			}

			size_t registerBloc(PDEVIO_SRV_READ readRequest);
			static void getAllBlocList(AllBlocList& allBlocList);
			static bool readBloc(BlocPtr bloc);
			void unsollicitedRead(registrationInfo& item);
			registrationDataMap m_registrationDataMap;

			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventCallbackConnect & event);

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			const EquipmentId id;

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void stopInactivityTimer();
			void setPvData(DEVIO_SRV_OBJECT& object, PCHAR data, registrationInfo& item);

			bool setObjectValue(DEVIO_SRV_OBJECT& object, registrationInfo & registration, PCHAR requestTail, ULONG& currentAdditionalLength);
			
			ActionQueue m_actions;	

			std::string m_configurationName;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			DevIOTimer * m_timer;
			bool m_connected;
			std::vector<s_msgInfo> m_mesg;

			INT m_timeOut;
			INT m_retryMax;
			_DEVIO_OBJECT_HANDLE m_EquipmentHandle;

			BlocDescList m_blocList;
			DevIOMutex m_blocListMutex;

			static AllBlocList m_allBlocList;
			static DevIOMutex m_allBlocListMutex;
	};
} }
#endif 
