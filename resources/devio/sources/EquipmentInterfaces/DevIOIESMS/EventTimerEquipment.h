//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IESMS_EventTimerEquipment_h
#define _IESMS_EventTimerEquipment_h

#include "Event.h"
#include "EquipmentId.h"
#include "DevIoKitTime.h"
#include "Interface.h"

namespace DevIO { namespace IESMS
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerEquipment : public Event, public DevIOTimerEvent
	{
		public:
			enum EventKind {
				BEGINING,
				WAIT_SMS,
				RESET_COUNTER,
				CHECK
			};

			EventTimerEquipment(const EquipmentId & aId, const DevIOTimerEvent & timerEvent, EventKind kind);
			USHORT getKind() const{ return m_kind; }

			const EquipmentId id;

		protected:
			virtual void process();
			const EventKind m_kind;
	};

} }

#endif
