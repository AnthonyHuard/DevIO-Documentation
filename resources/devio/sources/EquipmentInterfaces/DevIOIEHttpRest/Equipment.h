//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _generiqueie_equipment_h_
#define _generiqueie_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace GeneriqueIE {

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
			void setCnxIn(bool b){ m_cnxIn = b; }
			bool isCnxIn(){ return m_cnxIn; }
			void setDefaultCallAdd(std::string call){ m_defaultCallAdd = call; }
			std::string getDefaultCallAdd(){ return m_defaultCallAdd;}
			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{
				m_retryMax = retry; m_timeOut = timeout;
			}

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }

			void setToken(std::string accessToken);
			std::string getToken();

			void setInactivityTimeout(unsigned long timeout);
			void restartInactivityTimer();
			
			void startTimer(unsigned long delay);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;
			bool data();
			void unsollicitedDisconnect();

			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventHttpResponse & event);

			const EquipmentId id;

			struct s_LINE_DATA
			{
				std::string deviceId;
				std::string sensorId;
				std::string value;
				std::string timestamp;
				bool error;
			};
			typedef std::list<s_LINE_DATA> lineData;
			lineData& filedata() {return m_filedata;}
			lineData& pushdata() {return m_pushdata;}
			lineData& historicaldata() {return m_historicaldata;}

			void setEquipmentHandle(_DEVIO_OBJECT_HANDLE aEquipmentHandle){m_EquipmentHandle=aEquipmentHandle;}
			_DEVIO_OBJECT_HANDLE getEquipmentHandle(){return m_EquipmentHandle;}

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void startInactivityTimer();
			void stopInactivityTimer();
			void eraseLineData(const std::string& stateId);

			_DEVIO_OBJECT_HANDLE m_EquipmentHandle;
			bool m_cnxIn;
			bool m_connected;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			INT m_retryMax;
			INT m_timeOut;
			std::string m_defaultCallAdd;
			std::string m_token;
			ActionQueue m_actions;

			lineData m_pushdata;
			lineData m_filedata;
			lineData m_historicaldata;
	};

} }
#endif 
