//----------------------------------------------------------------------------|
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |

#ifndef _qowisio_ActionTimer_h_
#define _qowisio_ActionTimer_h_

#include "Action.h"
#include "EventTimerEquipment.h"

namespace DevIO { namespace QowisioIE
{
	class ActionTimer :public Action
	{

	public:
		ActionTimer(Equipment & equipment,ULONG wait);
		virtual Result processEvent(const EventTimerEquipment & event);
	protected:
		ULONG m_wait;
		virtual void clean();
		virtual std::string traceName() const;
		virtual Result start();
	};
}}
#endif