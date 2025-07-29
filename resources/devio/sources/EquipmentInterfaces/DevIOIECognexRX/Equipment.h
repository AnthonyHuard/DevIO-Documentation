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

#ifndef _cognex_equipment_h_
#define _cognex_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

#include <DevIoKitTime.h>
#include <DevIoKitMemory.h>
#include <DevIoKitAutoRequest.h>

#include <string>
#include <map>
#include <queue>

namespace DevIO { namespace CognexIE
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
			bool renamed() const { return m_renamed; }
			void renameTo( const EquipmentId& id );
			void renameOk();
			void unsollicitedDisconnect();

			void processEvent(const EventTimerEquipmentPeriodic & evnt);
			void processEvent(const EventTimerEquipment & evnt);
			void processEvent(const EventChannel & evnt);
			void processUnsollicitedEvent(const std::string &response);

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			enum EqType { Cognex, Rx };
			EqType eqType() const { return m_eqType; }

			void setLastStreamingParameter(const std::string& s) { m_lastStreamingParameter = s; }

			const EquipmentId id;
			EquipmentId newId;

			void setDuration(const DevIODuration& d) { m_duration = d; m_hasDuration = true; }

			std::string rxCurrentSerial() const { return m_rxCurrentSerial; }
			void rxCurrentSerial(const std::string &s) { m_rxCurrentSerial = s; }
			std::string rxCurrentReference() const { return m_rxCurrentReference; }
			void rxCurrentReference(const std::string &s) { m_rxCurrentReference = s; }

			void cognexStopCommand();

			void frameReceived();

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & evnt);
			void onPeriodicTimer(const DevIOTimerEvent & evnt);
			void startInactivityTimer();
			void stopInactivityTimer();
			void publishCurrentRoundTrip();
			void sendUnsollicitedData(size_t descNo, USHORT devioType, const std::string& parameter, const std::string& formattedString);
			void processUnsollicitedEventCognex(const std::string &response);
			void processUnsollicitedEventRx(const std::string &response);
			void sendRawBuffer(const std::string &response);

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
			std::string m_lastStreamingParameter;
			EqType m_eqType;
			std::string m_rxCurrentSerial;
			std::string m_rxCurrentReference;
			short m_disconnectAfter;

			bool m_hasDuration;
			DevIODuration m_duration;
	};

} }
#endif 
