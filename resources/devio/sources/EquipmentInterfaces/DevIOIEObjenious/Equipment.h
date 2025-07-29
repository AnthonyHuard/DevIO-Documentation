//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _objenious_equipment_h_
#define _objenious_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace ObjeniousIE
{
	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventHttpResponse;

	class Equipment
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected);

			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{
				m_retryMax = retry; m_timeOut = timeout;
			}

			INT	getRetryMax() const { return m_retryMax; }
			INT	getTimeOut() const { return m_timeOut; }
			std::string getLimit() const { std::ostringstream oss; oss << m_limit; return oss.str(); }
			USHORT getPort() const {  return m_Port; }
			bool usePort() const {  return m_usePort; }
			std::string getDevui() const { return m_devui; }
			std::string getEquipmentType() const { return m_sEquipmentType; }
			void setDeviceId(const std::string& id) { m_deviceID = id; }
			std::string getDeviceId() const  { return m_deviceID; }

			void setInactivityTimeout(unsigned long timeout);

			void startTimer(unsigned long delay);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;
			void unsollicitedDisconnect();

			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventHttpResponse & event);

			

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			const EquipmentId id;

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void startInactivityTimer();
			void stopInactivityTimer();

			bool m_connected;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			INT m_retryMax;
			INT m_timeOut;
			USHORT	m_limit;
			USHORT	m_Port;
			bool m_usePort;
			std::string m_sEquipmentType;
			std::string m_devui;
			std::string m_deviceID;
			ActionQueue m_actions;	
	};
} }
#endif 
