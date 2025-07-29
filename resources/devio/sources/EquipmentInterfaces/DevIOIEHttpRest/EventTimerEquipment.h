//-----------------------------------------------------------------------------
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
//-----------------------------------------------------------------------------

#ifndef _generiqueie_EventTimerEquipment_h
#define _generiqueie_EventTimerEquipment_h

#include "Event.h"
#include "Interface.h"

namespace DevIO { namespace GeneriqueIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerEquipment : public Event, public DevIOTimerEvent
	{
		public:

			EventTimerEquipment(const EquipmentId &id,const DevIOTimerEvent & timerEvent);

		protected:
			virtual void process();
			EquipmentId m_id;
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