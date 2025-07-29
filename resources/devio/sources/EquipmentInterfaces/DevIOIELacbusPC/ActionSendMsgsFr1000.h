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

#ifndef _LacbusPC_ActionSendMsgsFr1000_h_
#define _LacbusPC_ActionSendMsgsFr1000_h_

#include "ActionFr1000.h"
#include "FR1000.h"

namespace DevIO { namespace LacbusPCIE
{
	class ActionCreateChannelPC2FR : public ActionFr1000
	{
		public:
			typedef DevIOSharedPtr<ActionCreateChannelPC2FR> Ptr;
			ActionCreateChannelPC2FR( DevIOFR1000 & fr1000 );

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventOnChannelCreated & event);
			virtual Result processEvent(const EventTimer & event);
			virtual Result processEvent(const EventReceived & event);		
	};

	class ActionSendaMsg : public ActionFr1000
	{
		public:
			typedef DevIOSharedPtr<ActionSendaMsg> Ptr;
			ActionSendaMsg( DevIOFR1000 & fr1000 );
			int icode;
		protected:
			int m_msg_no;
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventTimer & event);
			virtual Result processEvent(const EventReceived & event);	
	};

	class ActionSendMsgsFr1000 : public ActionFr1000
	{
		public:
			ActionSendMsgsFr1000(DevIOFR1000 & fr1000);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			ActionCreateChannelPC2FR::Ptr m_actionCreateChannelPC2FR;
			ActionSendaMsg::Ptr m_actionSendaMsg; 
	};




}}

#endif