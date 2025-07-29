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

#ifndef _lacbusie_ActionGetControlTable_h_
#define _lacbusie_ActionGetControlTable_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "ControlTable.h"

namespace DevIO { namespace LacbusIE
{

	class ActionGetControlTable : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionGetControlTable> Ptr;

			ActionGetControlTable( Equipment & equipment );
			USHORT status() const { return m_status; }

			ControlTable controlTable;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			virtual void keepAlive();

			bool m_first;
			USHORT m_status;

			static USHORT m_controlTableAddress[][4+1][2];

			static const USHORT m_controlTableWordQuantity;
	};

} }

#endif // _lacbusie_ActionGetControlTable_h_
