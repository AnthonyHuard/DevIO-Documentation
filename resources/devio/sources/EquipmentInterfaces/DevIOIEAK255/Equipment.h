//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _AK255IE_equipment_h_
#define _AK255IE_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace AK255IE
{
	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventHttpResponse;

	class Equipment
	{
		public:

			enum EqVersion
			{
				AK2555,
				AKCS,
				UNKNOWN
			};

			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected);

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

			const std::string & equipmentParameters() const;
			bool setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT request);
			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{
				m_retryMax = retry; m_timeOut = timeout;
			}

			INT			getTimeOut() const { return m_timeOut; }
			INT			getRetryMax() const { return m_retryMax; }
			std::string getUser() const { return m_user; }
			std::string getPwd() const { return m_pwd; }
			EqVersion	getEqVersion() const { return m_eqVersion; }
			INT			getTimeZone() const { return m_timeZone; }
			void		setTimeZone(INT timeZone) { m_timeZone = timeZone; }
			bool		getDayLight() const { return m_dayLight; }
			void		setDayLight(bool bDayLight) { m_dayLight = bDayLight; }

			void					addHistorical(const std::string& historical) { m_historical.insert(historical); }
			std::set<std::string>	getHistorical() const { return m_historical; }

			const EquipmentId id;

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void startInactivityTimer();
			void stopInactivityTimer();

			std::string m_user;
			std::string m_pwd;
			EqVersion	m_eqVersion;
			bool m_connected;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			ActionQueue m_actions;
			INT m_timeZone;
			bool m_dayLight;
			INT m_retryMax;
			INT m_timeOut;
			long m_uploadSize;
			long m_downloadSize;
			long m_nbRequests;

			std::set<std::string> m_historical;
	};

} }
#endif 
