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

#ifndef _null_EventTimerSimulation_h
#define _null_EventTimerSimulation_h

#include "Event.h"
#include "EquipmentId.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace IENull
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerSimulation : public Event, public DevIOTimerEvent
	{
		public:

			EventTimerSimulation(const EquipmentId & aId, size_t simId, const DevIOTimerEvent & timerEvent);

			const EquipmentId id;
			size_t simulationId;

		protected:
			virtual void process();
	};

} }

#endif
