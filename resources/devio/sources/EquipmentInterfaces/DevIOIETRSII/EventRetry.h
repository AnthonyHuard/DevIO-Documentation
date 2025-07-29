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

#ifndef _trsiiie_EventRetry_h
#define _trsiiie_EventRetry_h

#include "Event.h"
#include "EquipmentId.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace TrsIIIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventRetry : public Event
	{
		public:
			enum EventKind {
				TO_RETRY,
				TO_MAX_RETRY
			};

			EventRetry(
				const EquipmentId & aId,
				EventKind k);

			const EquipmentId id;
			const EventKind kind;

		protected:
			virtual void process();
	};

} }

#endif
