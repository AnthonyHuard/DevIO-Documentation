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
#ifndef _Lerne_ActionLerne_h_
#define _Lerne_ActionLerne_h_

#include "action.h"
#include "LerneFront.h"
#include <string>


class ActionRafraichis : public Action
{
		public:
		//Enumeration of station Identitication
			enum RafraichisState {
				e_WaitingCnx,
				e_WaitingRealTime,
				e_WaitingHisto,
				e_WaitingDcnx,
				e_WaitingRetry,
				e_Waiting2RealTime,
			};
		
			ActionRafraichis(Equipment & equipment,MESSAGE aMsg);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventCnx & event);
			virtual Result processEvent(const EventNotCnx & event);
			virtual Result processEvent(const EventDcnx & event);
			virtual Result processEvent(const EventIoCtrlState & event);
			virtual Result processEvent(const EventTimerRetry & event);
			virtual Result processEvent(const EventTimerRafraichis & event);
			MESSAGE msg;		
			RafraichisState m_state; // Current state 
	
};

class ActionHistorique : public ActionRafraichis 
{
		public:		
			ActionHistorique(Equipment & equipment,MESSAGE aMsg);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventCnx & event);
			virtual Result processEvent(const EventTimerRetry & event);
};
class ActionPoolRadio : public ActionRafraichis 
{
		public:	
				
			ActionPoolRadio(Equipment & equipment,MESSAGE aMsg);

		protected:
			virtual std::string traceName() const;
			virtual Result processEvent(const EventNotCnx & event);
			virtual Result processEvent(const EventIoCtrlState & event);
			virtual Result processEvent(const EventDcnx & event);
			virtual Result processEvent(const EventTimerRafraichis & event);
			virtual Result processEvent(const EventTimerRadio & event);
			virtual Result processEvent(const EventTimerCnxRadio & event);
			
};

class ActionWrite : public Action
{
		public:
			ActionWrite(Equipment & equipment,MESSAGE aMsg);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventCnx & event);
			virtual Result processEvent(const EventNotCnx & event);
			virtual Result processEvent(const EventTimerRetry & event);
			virtual Result processEvent(const EventDcnx & event);
			virtual Result processEvent(const EventIoCtrlState & event);
			virtual Result processEvent(const EventTimerCnxRadio & event);
			virtual Result processEvent(const EventTimerRadio & event);

			MESSAGE msg;		
	
};

class ActionDcnx : public Action
{
		public:
			ActionDcnx(Equipment & equipment);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();		
};


#endif // _Lerne_ActionLerne_h_
