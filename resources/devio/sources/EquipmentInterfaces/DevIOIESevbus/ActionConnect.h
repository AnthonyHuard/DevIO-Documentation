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

#ifndef _SevbusIE_ActionConnect_h_
#define _SevbusIE_ActionConnect_h_

#include "Action.h"
#include "ActionGetControlTable.h"
#include "DevIoKitAutoRequest.h"
#include "ActionWriteUI_C_blockU.h"


namespace DevIO { namespace SevbusIE
{
	class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			virtual Result processEvent(const EventTimerEquipment & event);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			ActionGetControlTable::Ptr m_actionGetControlTable;
			ActionWriteUI_C_blockU::Ptr m_actionWriteUI_C_blockU;
	};

} }

#endif // _SevbusIE_ActionConnect_h_
