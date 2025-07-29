//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sql_eventtimerequipment_h
#define _sql_eventtimerequipment_h

#include "Event.h"
#include "EquipmentId.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace IESQL
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerEquipment : public Event, public DevIOTimerEvent
	{
		public:

			EventTimerEquipment(const EquipmentId & aId, const DevIOTimerEvent & timerEvent);

			const EquipmentId id;

		protected:
			virtual void process();
	};

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer d'inactivité
	class EventTimerEquipmentInactivity : public Event, public DevIOTimerEvent
	{
		public:
			EventTimerEquipmentInactivity(
				const EquipmentId & aId,
				const DevIOTimerEvent & timerEvent );

			const EquipmentId id;

		protected:
			virtual void process();
	};

} }

#endif
