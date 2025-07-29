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

#ifndef _sigfox_equipment_h_
#define _sigfox_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace SigFoxIE
{
	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventHttpResponse;

	class Equipment
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			struct s_BIDIR{
				int ctx;
				std::string message;
			};

			typedef std::map<std::string,s_BIDIR>::iterator itDownlinkToDo;
			typedef std::pair<std::string,s_BIDIR> DownlinkToDo_Pair;
			std::map<std::string,s_BIDIR> m_DownlinkToDo;
			typedef std::set<std::string>::iterator itDevicesCallback;
			std::set<std::string> m_devicesCallback;

			void setCnxIn(bool b){ m_cnxIn = b; }
			bool isCnxIn(){ return m_cnxIn; }

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected);

			void setOneDevice(bool aOneDevice) { m_oneDevice = aOneDevice;}
			bool oneDevice() const;
			void setForceOneDevice(bool aForceOneDevice) { m_forceOneDevice = aForceOneDevice;}
			bool forceOneDevice() const;
			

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

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			std::string equipmentType() const { return m_sEquipmentType; }
			std::string equipmentParameters() const { return m_parameters; }

			bool bidir() const
			{ return m_bidir; }

			const EquipmentId id;
			void reStartInactivityTimer() { startInactivityTimer(); }

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void startInactivityTimer();
			void stopInactivityTimer();

			bool m_oneDevice;
			bool m_forceOneDevice;
			bool m_connected;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			INT m_retryMax;
			INT m_timeOut;
			ActionQueue m_actions;	
			std::string m_sEquipmentType;
			std::string m_parameters;
			bool m_bidir;
			bool m_cnxIn;
	};

} }
#endif 
