//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mopcs_EventTimer_h
#define _mopcs_EventTimer_h

#include <DevIoKitTime.h>

#include "Event.h"
namespace DevIO { namespace SiaServer {

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimer : public Event, public DevIOTimerEvent
	{
		public:
			EventTimer(const DevIOTimerEvent & timerEvent);

		protected:
			virtual void process();
	};

}}
#endif


