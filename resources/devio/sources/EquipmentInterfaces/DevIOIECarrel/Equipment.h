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

#ifndef _carel_equipment_h_
#define _carel_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace CarelIE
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

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }

			void setUser(std::string user){m_user = user;}
			void setPwd(std::string pwd){m_pwd = pwd;}
			void setCipher(std::string cipher){m_cipher = cipher;}
			void setV2(bool V2){m_V2 = V2;}
			std::string getUser(){return m_user;}
			std::string getPwd(){return m_pwd;}
			std::string getCipher(){return m_cipher;}
			bool isV2() {return m_V2;}
			void startTimer(unsigned long delay);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;
			void unsollicitedDisconnect();
			void sendUnsolicitedStatistics(long upl, long dnl);
			void updateStatistics(long upl, long dnl);
			void returnStatistics(DevIOAutoRequest<DEVIO_SRV_READWRITE>& readRequest);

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

			std::string m_user;
			std::string m_pwd;
			bool m_connected;
			bool m_V2;
			std::string m_cipher;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			INT m_retryMax;
			INT m_timeOut;
			ActionQueue m_actions;	
			long m_uploadSize;
			long m_downloadSize;
			long m_nbRequests;
	};

} }
#endif 
