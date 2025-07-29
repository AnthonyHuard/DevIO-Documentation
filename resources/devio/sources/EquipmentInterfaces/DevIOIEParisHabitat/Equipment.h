//----------------------------------------------------------------------------|
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//----------------------------------------------------------------------------|

#ifndef _phabitat_Equipment_h_
#define _phabitat_Equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace PhabitatIE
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

			void setC3auth(const std::string& c3auth, bool bearer);
			std::string getC3auth() const { return m_c3auth; }
			bool useBearerToken() const { return m_useBearerToken; }
			
			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{
				m_retryMax = retry; m_timeOut = timeout;
			}

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }

			void setInactivityTimeout(unsigned long timeout);

			void startTimer(unsigned long delay);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;
			void unsollicitedDisconnect();

			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventHttpResponse & event);
			const EquipmentId id;

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void startInactivityTimer();
			void stopInactivityTimer();

			bool m_connected;
			bool m_useBearerToken;
			std::string m_c3auth;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			INT m_retryMax;
			INT m_timeOut;
			ActionQueue m_actions;	
			
	};
}}
#endif