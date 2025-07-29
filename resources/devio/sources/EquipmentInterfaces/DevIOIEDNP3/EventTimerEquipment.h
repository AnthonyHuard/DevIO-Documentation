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

#ifndef _dnp3_EventTimerEquipment_h
#define _dnp3_EventTimerEquipment_h

#include "Event.h"
#include "Interface.h"

namespace DevIO {namespace DNP3IE
{
	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerEquipment : public Event, public DevIOTimerEvent
	{
		public:
			EventTimerEquipment(const EquipmentId &id, const DevIOTimerEvent & timerEvent);

		protected:
			virtual void process();
			EquipmentId m_id;
	};

}}
#endif

