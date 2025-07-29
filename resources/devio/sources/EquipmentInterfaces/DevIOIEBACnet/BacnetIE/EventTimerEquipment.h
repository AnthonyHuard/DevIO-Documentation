//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _bacnetie_EventTimerEquipment_h
#define _bacnetie_EventTimerEquipment_h

#include "BACnetIE/Event.h"
#include "BACnetIE/EquipmentId.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerEquipment : public Event, public DevIOTimerEvent
	{
		public:
			EventTimerEquipment(
				const EquipmentId & aId,
				const DevIOTimerEvent & timerEvent );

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

#endif // _bacnetie_EventTimerEquipment_h
