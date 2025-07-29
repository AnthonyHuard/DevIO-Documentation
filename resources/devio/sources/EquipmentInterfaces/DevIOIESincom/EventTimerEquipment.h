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

#ifndef _sincom_EventTimerEquipment_h
#define _sincom_EventTimerEquipment_h

#include "Event.h"
#include "EquipmentId.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace Sincom
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerEquipment : public Event, public DevIOTimerEvent
	{
		public:
			enum EventKind {
				TO_RESPONSE,
				TO_CONNECT
			};

			EventTimerEquipment(
				const EquipmentId & aId,
				const DevIOTimerEvent & timerEvent,
				EventKind k);

			EventTimerEquipment(
				const EquipmentId & aId,
				const DevIOTimerEvent & timerEvent,
				long orderNum,
				EventKind k);

			const EquipmentId id;
			const EventKind kind;
			const long orderNum;

		protected:
			virtual void process();
	};

} }

#endif // _sincom_EventTimerEquipment_h
