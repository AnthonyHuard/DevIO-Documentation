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

#ifndef _LacbusPC_ActionConnectFr1000_h_
#define _LacbusPC_ActionConnectFr1000_h_

#include "ActionFr1000.h"
#include "FR1000.h"

namespace DevIO { namespace LacbusPCIE
{
	class ActionVortexConnection : public ActionFr1000
	{
		public:
			typedef DevIOSharedPtr<ActionVortexConnection> Ptr;

			ActionVortexConnection( DevIOFR1000 & fr1000 );

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventTimer & event);
			virtual Result processEvent(const EventOnConnected & event);
	};

	class ActionWaitProfiles : public ActionFr1000
	{
		public:
			typedef DevIOSharedPtr<ActionWaitProfiles> Ptr;

			ActionWaitProfiles( DevIOFR1000 & fr1000 );

		protected:
			USHORT m_numWait;
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventTimer & event);
	};

	class ActionCreateChannelIdentPC : public ActionFr1000
	{
		public:
			typedef DevIOSharedPtr<ActionCreateChannelIdentPC> Ptr;
			ActionCreateChannelIdentPC( DevIOFR1000 & fr1000 );

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventOnChannelCreated & event);
			virtual Result processEvent(const EventTimer & event);
			virtual Result processEvent(const EventReceived & event);		
	};

	class ActionConnectFr1000 : public ActionFr1000
	{
		public:
			ActionConnectFr1000(DevIOFR1000 & fr1000);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			ActionVortexConnection::Ptr m_actionVortexConnection;
			ActionWaitProfiles::Ptr m_actionWaitProfiles;
			ActionCreateChannelIdentPC::Ptr m_actionCreateChannelIdentPC; 
	};


} }

#endif // _LSW_ActionConnectFr1000_h_
