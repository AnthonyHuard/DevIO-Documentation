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

#ifndef _sms_EventTimerInterface_h
#define _sms_EventTimerInterface_h

#include "Event.h"
#include "DevIoKitTime.h"
#include "Interface.h"
#include <map>
#include <string>

namespace DevIO { namespace IESMS
{


	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerInterface : public Event, public DevIOTimerEvent
	{
		public:

			EventTimerInterface(const DevIOTimerEvent & timerEvent);

		protected:
			virtual void process();

	};

} }
#endif
