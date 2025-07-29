//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _Lerne_Equipment_h_
#define _Lerne_Equipment_h_

#include "DevIoKitMemory.h"
#include "Action.h"
#include "Lerne.h"
#include "DevIoKitTime.h"

#include <set>
#include <string>

#define MAX_CHAR_USER_NAME 8;

#include <queue>

class EventEndFunction;
class EventCnx;
class EventNotCnx;
class EventDcnx;
class EventIoCtrlState;
class EventTimerRetry;
class EventTimerRafraichis;
class EventTimerCnxRadio;
class EventTimerStayALive;

class Equipment
{
	public:
		typedef DevIOSharedPtr<Equipment> Ptr;
		typedef std::queue<Action::Ptr> ActionQueue;

		Equipment(const std::string & aId);
		~Equipment();

		bool AsAllControlData();
		bool connected() const;
		void setConnected(bool connected);
		bool emissionData(MESSAGE msg);
		bool demandeRealTime();
		bool demandeHisto();
		bool mustDisconnect() const;
		bool demandeCnx(){ m_bDemandeCnx = true; return demandeCnxDcnx(TRUE);}
		bool demandeDcnx(){ return demandeCnxDcnx(FALSE);}
		bool neverconnected();
		USHORT getState();
		USHORT getRetry(){return m_radio ? 0 : m_retry;}
		void removeRetry(){ m_retry--;}
		void startTimerRetry();
		void stopTimerRetry();
		void startTimerTimeout();
		void stopTimerTimeout();
		void startTimerRadio();
		void stopTimerRadio();
		void startTimerCnxRadio();
		void stopTimerCnxRadio();
		void startTimerStayInCnx();
		void stopTimerStayInCnx();
		void startAction(Action * pAction);
		bool isUnneeded() const;
		bool isActionEmpty() const;
		void SetRadio(bool b){m_radio = b;}
		bool isRadio(){return m_radio;}

		void processEvent(const EventEndFunction & event);
		void processEvent(const EventCnx & event);
		void processEvent(const EventNotCnx & event);	
		void processEvent(const EventDcnx & event);	
		void processEvent(const EventIoCtrlState & event);
		void processEvent(const EventTimerRetry & event);
		void processEvent(const EventTimerRafraichis & event);
		void processEvent(const EventTimerRadio & event);
		void processEvent(const EventTimerCnxRadio & event);
		void processEvent(const EventTimerStayALive & event);

		const std::string id;


	private:	
		void startNextAction();
		void timerRetry(const DevIOTimerEvent & event);
		void timerTimeout(const DevIOTimerEvent & event);
		void timerRadio(const DevIOTimerEvent & event);
		void timerCnxRadio(const DevIOTimerEvent & event);
		void timerStayInCnx(const DevIOTimerEvent & event);
		DevIOTimer m_timerRetry;
		DevIOTimer m_timerTimeout;
		DevIOTimer m_timerRadio;
		DevIOTimer m_timerCnxRadio;
		DevIOTimer m_timerStayInCnx;
		bool m_connected;
		bool m_CnxasWork;
		USHORT m_retry;
		std::string idLerneCnx;
		std::string idLerneCnxCmd;
		std::string idLerneIoCtrl;
		std::string idLerneIoCtrlState;
		std::string idLerneState;
		bool m_bDemandeCnx;
		bool demandeCnxDcnx(BOOL bCnxDcnx);
		ActionQueue m_actions;
		bool m_radio;
};


#endif // _Lerne_Equipment_h_
