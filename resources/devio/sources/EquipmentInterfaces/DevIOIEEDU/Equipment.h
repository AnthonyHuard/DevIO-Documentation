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

#ifndef _edu_equipment_h_
#define _edu_equipment_h_

#include "EquipmentId.h"
#include "Action.h"
#include "Login.h"

#include <DevIoKitTime.h>
#include <DevIoKitMemory.h>
#include <DevIoKitAutoRequest.h>

#include <string>
#include <map>
#include <queue>

namespace DevIO { namespace EDUIE
{
	class EventTimerEquipmentPeriodic;
	class EventTimerEquipment;
	class EventChannel;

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

			void setInactivityTimeout(unsigned long timeout);

			void startTimer(unsigned long delay = 0);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;
			void unsollicitedDisconnect();

			void processEvent(const EventTimerEquipmentPeriodic & evnt);
			void processEvent(const EventTimerEquipment & evnt);
			void processEvent(const EventChannel & evnt);
			void processUnsollicitedEvent(const std::string &response);

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			const EquipmentId id;
			EquipmentId newId;

			const LogInfo& logInfo() const { return m_loginfo; }
			DevIO::kit::Session& session() { return m_session; }

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & evnt);
			void onPeriodicTimer(const DevIOTimerEvent & evnt);
			void startInactivityTimer();
			void stopInactivityTimer();
			void sendUnsollicitedData(size_t descNo, USHORT devioType, const std::string& parameter, const std::string& formattedString);
			std::string errorCodeToText(unsigned long aErrorCode);

			bool m_connected;
			bool m_renamed;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			unsigned long m_inactivityCounter;
			bool m_inactivityEnabled;
			DevIOTimer * m_periodicTimer;
			INT m_retryMax;
			INT m_timeOut;
			ActionQueue m_actions;
			std::string m_path;
			std::string m_backupPath;
			std::string m_fileType;

			LogInfo m_loginfo;
			DevIO::kit::Session m_session;
			DevIO::kit::Session m_sessionBackup;
	};

} }
#endif 
