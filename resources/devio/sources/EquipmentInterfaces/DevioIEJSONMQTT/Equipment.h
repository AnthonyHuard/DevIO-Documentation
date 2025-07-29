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
			
			struct s_msgInfo
			{
				std::string qos;
				std::string topicName;
				std::string msgid;
				std::string frame;
				std::string blocAddress;
				json_spirit::mArray dataArray;
			};

			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			bool UnsollicitedCnx() const;
			bool isUnneeded() const;
			void setConnected(bool connected);
			void setKnownByDevio(bool KnownByDevio){m_KnownByDevio=KnownByDevio;}
			bool getKnownByDevio(){return m_KnownByDevio;}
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
			
			void unsolReadData(PDEVIO_SRV_WRITE request);
			void unsolData(PDEVIO_SRV_WRITE request, json_spirit::mArray& dataArray, std::string& acknowledgeMsg, USHORT& objectNumber);
			void mqttAck(const std::string& msgAck);
			void pushBackMsgInfo(s_msgInfo& msgInfo);
			void pushBackHistoricalMsgInfo(s_msgInfo& msgInfo);
			std::vector<s_msgInfo>* getMsgInfo(){return &m_mesg;}
			std::vector<s_msgInfo>* getHistoricalMsgInfo(){return &m_hmesg;}

			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{
				m_retryMax = retry; m_timeOut = timeout;
			}

			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventIncomingCall & evnt);
	
			const EquipmentId id;

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void stopInactivityTimer();
			void sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& msg);
			
			ActionQueue m_actions;	

			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			DevIOTimer * m_timer;
			bool m_connected;
			bool m_KnownByDevio;
			std::vector<s_msgInfo> m_mesg;
			std::vector<s_msgInfo> m_hmesg;

			INT m_timeOut;
			INT m_retryMax;
			_DEVIO_OBJECT_HANDLE m_EquipmentHandle;
	};

} }
#endif 
