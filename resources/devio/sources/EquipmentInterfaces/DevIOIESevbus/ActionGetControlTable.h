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

#ifndef _SevbusIE_ActionGetControlTable_h_
#define _SevbusIE_ActionGetControlTable_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "ControlTable.h"

namespace DevIO { namespace SevbusIE
{

	class ActionGetControlTable : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionGetControlTable> Ptr;

			ActionGetControlTable( Equipment & equipment, void* request );
			USHORT status() const { return m_status; }

			ControlTable controlTable;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			bool m_first;
			USHORT m_status;
			void* m_request;

			static USHORT m_controlTableAddress[][2];

			static const USHORT m_controlTableWordQuantity;
	};

} }

#endif // _SevbusIE_ActionGetControlTable_h_
