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

#ifndef _dynasam_equipment_h_
#define _dynasam_equipment_h_

#include "EquipmentId.h"
#include "ActionData.h"

#include <DevIoKitTime.h>
#include <DevIoKitMemory.h>
#include <DevIoKitAutoRequest.h>

#include <string>
#include <map>
#include <queue>

namespace DevIO { namespace DynaSAMIE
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
			void processUnsollicitedEvent(size_t descNo, const std::string& parameter, const ActionData::TextValues &response);

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			bool needZero() const { return m_needZero; }
			void needZero(bool n);

			void setLastStreamingParameter(const std::string& s) { m_lastStreamingParameter = s; }

			const EquipmentId id;
			EquipmentId newId;

			void setDuration(const DevIODuration& d) { m_duration = d; m_hasDuration = true; }

			short buttonEnable() const;
			short buttonCount() const;

			bool streamingOn() const { return m_streamingOn; }

			void sendUnsollicitedData(std::string const& address, USHORT type, _DEVIO_VALUE const& sValue);

			bool RecvWrenchMode(ActionData* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, ActionData::TextValues const& textValues, USHORT& e);

			bool SendStartStreaming(ActionData const* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& param, std::string& command, USHORT& e);
			bool RecvStartStreaming(ActionData* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, ActionData::TextValues const& textValues, USHORT& e);

			bool RecvTorquingValues(ActionData* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, ActionData::TextValues const& textValues, USHORT& e);
			bool RecvCurrentValue(ActionData* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, ActionData::TextValues const& textValues, USHORT& e);
			bool RecvStopStreaming(ActionData* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, ActionData::TextValues const& textValues, USHORT& e);

			_DEVIO_OBJECT_HANDLE handle() const { return m_handle; }
			void handle(_DEVIO_OBJECT_HANDLE h) { m_handle = h; }
			ULONG streamingDuration() const { return m_streamingDuration; }

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & evnt);
			void onPeriodicTimer(const DevIOTimerEvent & evnt);
			void startInactivityTimer();
			void stopInactivityTimer();
			void publishCurrentRoundTrip();
			void sendUnsollicitedData(size_t descNo, USHORT devioType, const std::string& parameter, const std::string& formattedString);

			_DEVIO_OBJECT_HANDLE m_handle;
			bool m_connected;
			bool m_renamed;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			unsigned long m_inactivityCounter;
			bool m_inactivityEnabled;
			std::string m_inputBuffer;
			DevIOTimer * m_periodicTimer;
			INT m_retryMax;
			INT m_timeOut;
			ActionQueue m_actions;	
			bool m_needZero;
			std::string m_lastStreamingParameter;

			bool m_hasDuration;
			DevIODuration m_duration;

			short m_buttonEnable;
			short m_buttonCount;
			USHORT m_buttonCounter[2];

			USHORT m_wrenchMode;
			bool m_streamingOn;
			ULONG m_streamingDuration;
			USHORT m_streamingPeriod;
			bool m_streamTorque;
			ULONG m_streamingCount;
	};

} }
#endif 
