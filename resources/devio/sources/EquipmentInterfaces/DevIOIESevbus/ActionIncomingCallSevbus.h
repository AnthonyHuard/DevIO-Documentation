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

#ifndef _SevbusIE_ActionIncomingCallSevbus_h_
#define _SevbusIE_ActionIncomingCallSevbus_h_

#include "Action.h"
#include "ActionGetControlTable.h"
#include "ActionSendUI_F.h"
#include "DevIoKitAutoRequest.h"

#include <boost/scoped_ptr.hpp>

namespace DevIO { namespace SevbusIE
{

	class ActionIncomingCallSevbus : public Action
	{
		public:
			ActionIncomingCallSevbus(Equipment & equipment);

			static const char *UnknownAddress;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			virtual Result processEvent(const EventTimerEquipment & event);

			boost::scoped_ptr<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			ActionGetControlTable::Ptr m_actionGetControlTable;
			ActionSendUI_F::Ptr m_actionSendUI_F;
	};

} }

#endif // _SevbusIE_ActionIncomingCallSevbus_h_
