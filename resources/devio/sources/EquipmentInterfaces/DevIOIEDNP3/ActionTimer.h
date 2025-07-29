//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_ActionTimer_h_
#define _dnp3_ActionTimer_h_

#include "Action.h"
#include "EventTimerEquipment.h"

namespace DevIO { namespace DNP3IE
{
	class ActionTimer :public Action
	{
		public:
			ActionTimer(Equipment & equipment, ULONG wait, SessionStruct& sessionStruct);
			virtual Result processEvent(const EventTimerEquipment & event);

			SessionStruct& sessionStruct() { return m_sessionStruct; }
		protected:
			virtual void clean();
			virtual std::string traceName() const;
			virtual Result start();

			ULONG m_wait;
			SessionStruct m_sessionStruct;
	};
}}
#endif

