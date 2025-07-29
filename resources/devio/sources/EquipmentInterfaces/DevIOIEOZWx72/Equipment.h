//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ozwx72ie_equipment_h_
#define _ozwx72ie_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace OZWx72IE {

	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventHttpResponse;

	class Equipment
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;
			typedef std::map<CHAR, std::string> SpecialCharactersMap;
			typedef std::map<CHAR, std::string>::iterator i_specialCharactersMap;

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

			void setSessionId(const std::string& sessionId){ m_sessionId = sessionId;}
			std::string getSessionId(){ return m_sessionId;}

			std::string getTreeName(){ return m_treeName;}
			std::string getDeviceIP(){ return m_deviceIP;}

			std::string user(){ return m_user;}
			std::string pwd(){ return m_passwordBase64;}

			void setDeviceAddr(const std::string& addr) { m_deviceAddr = addr;}
			std::string getDeviceAddr() {return m_deviceAddr;}

			bool indirectAccess() const { return m_indirectAccess;}
			bool noHistorical() const { return m_noHistorical;}
			bool noData() const { return m_noData;}

			void setInactivityTimeout(unsigned long timeout);
			
			void startTimer(unsigned long delay);
			void stopTimer();

			void startAction(Action * pAction);
			void unsollicitedDisconnect();
			void cleanName(std::string& name);
			bool isUnneeded() const;
			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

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
			void replaceAll(std::string& str, const std::string& from, const std::string& to);

			_DEVIO_OBJECT_HANDLE m_EquipmentHandle;
			ActionQueue m_actions;

			bool m_connected;
			bool m_indirectAccess;
			bool m_noHistorical;
			bool m_noData;

			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			INT m_retryMax;
			INT m_timeOut;

			std::string m_sessionId;
			std::string m_treeName;
			std::string m_deviceIP;
			std::string m_deviceAddr;
			std::string m_user;
			std::string m_passwordBase64;

			static const SpecialCharactersMap m_specialCharactersMap;
	};
} }
#endif 
