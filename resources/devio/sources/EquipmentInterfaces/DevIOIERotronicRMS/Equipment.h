//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _rotronicRMSie_equipment_h_
#define _rotronicRMSie_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace rotronicRMSIE {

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

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }

			void setToken(std::string accessToken);
			std::string getToken();

			std::string getUser() { return m_user; }
			std::string getPwd() { return m_pwd; }	
			std::string getUserId() { return m_userId; }
			
			std::string getRequestType() { return m_requestType; }
			
			void setInactivityTimeout(unsigned long timeout);
			
			void startTimer(unsigned long delay);
			void stopTimer();

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			void startAction(Action * pAction);
			bool isUnneeded() const;
			void unsollicitedDisconnect();

			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventHttpResponse & event);

			const EquipmentId id;

			void setEquipmentHandle(_DEVIO_OBJECT_HANDLE aEquipmentHandle){m_EquipmentHandle=aEquipmentHandle;}
			_DEVIO_OBJECT_HANDLE getEquipmentHandle(){return m_EquipmentHandle;}

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void startInactivityTimer();
			void stopInactivityTimer();

			_DEVIO_OBJECT_HANDLE m_EquipmentHandle;
			bool m_connected;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			INT m_retryMax;
			INT m_timeOut;
			std::string m_token;
			std::string m_user;
			std::string m_pwd;
			std::string m_userId;
			std::string m_requestType;
			ActionQueue m_actions;
	};
}}
#endif 
