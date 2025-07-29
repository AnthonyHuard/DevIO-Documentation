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

#ifndef _onetoo_equipment_h_
#define _onetoo_equipment_h_

#include "EquipmentId.h"
#include "ActionData.h"
#include "Value.h"

#include <DevIoKitTime.h>
#include <DevIoKitMemory.h>
#include <DevIoKitAutoRequest.h>
#include <DevIOKitValue.h>

#include <string>
#include <map>
#include <queue>

namespace DevIO { namespace OneTooIE
{
	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventChannel;

	class Equipment
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			explicit Equipment(const EquipmentId & aId);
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
			bool renamed() const { return m_renamed; }
			void renameTo( const EquipmentId& id );
			void renameOk();
			void unsollicitedDisconnect();

			void processEvent(const EventTimerEquipmentInactivity & evnt);
			void processEvent(const EventTimerEquipment & evnt);
			void processEvent(const EventChannel & evnt);
			void processUnsollicitedEvent(const std::string& data);
			void processUnsollicitedEvent();
			void processValues(const char *address, const ValueMap& vl);

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			bool needZero() const { return m_needZero; }
			void needZero(bool n) { m_needZero = n; }

			void setLastStreamingParameter(const std::string& s) { m_lastStreamingParameter = s; }
			void getParameters(ValueMap& valueList) { valueList = m_sequenceFields; }
			void setParameter(DevIO::kit::Value& val, ActionData::FieldCode c);
			void setParameter(BYTE val, ActionData::FieldCode c);
			void setParameter(USHORT val, ActionData::FieldCode c);
			void setParameter(ULONG val, ActionData::FieldCode c);
			void setParameter(FLOAT val, ActionData::FieldCode c);
			void setParameter(const std::string& val, ActionData::FieldCode c);

			USHORT sequenceNumber() const { return m_sequenceNumber; }
			std::string sequenceName() const { return m_sequenceName; }
			std::string notification() const { return m_notification; }
			short version() const { return m_version; }

			void setDuration(const DevIODuration& d);

			double torqueCompensationFactor() const { return m_torqueCompensationFactor; }
			void torqueCompensationFactor(double d) { m_torqueCompensationFactor = d; }

			const EquipmentId id;
			EquipmentId newId;

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & evnt);
			void onPeriodicTimer(const DevIOTimerEvent & evnt);
			void startInactivityTimer();
			void stopInactivityTimer();
			void publishCurrentRoundTrip();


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
			bool m_needZero;
			short m_version;
			std::string m_lastStreamingParameter;
			std::string m_unsolicitedBufferRaw;
			double m_torqueCompensationFactor;

			// Pour écrire une séquence
			ValueMap m_sequenceFields;
			USHORT m_sequenceNumber;
			std::string m_sequenceName;
			std::string m_notification;

			bool m_hasDuration;
			DevIODuration m_duration;
	};

} }
#endif 
