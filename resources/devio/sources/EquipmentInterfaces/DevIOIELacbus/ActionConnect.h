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

#ifndef _lacbusie_ActionConnect_h_
#define _lacbusie_ActionConnect_h_

#include "Action.h"
#include "ActionGetControlTable.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace LacbusIE
{
	class ActionSendAuthentication : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionSendAuthentication> Ptr;

			ActionSendAuthentication( Equipment & equipment );
			USHORT status() const { return m_status; }
			ControlTable controlTable;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			USHORT m_status;
	};

	class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			ActionGetControlTable::Ptr m_actionGetControlTable;
			ActionSendAuthentication::Ptr m_actionSendAuthentication;
	};

} }

#endif // _lacbusie_ActionConnect_h_
