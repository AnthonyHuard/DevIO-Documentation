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

#ifndef _null_EventTimerInterface_h
#define _null_EventTimerInterface_h

#include "ActionIncomingCall.h"
#include "Event.h"
#include "Interface.h"
#include "DevIoKitTime.h"
#include <map>

namespace DevIO { namespace IENull
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerInterface : public Event, public DevIOTimerEvent
	{
		public:

			EventTimerInterface(const DevIOTimerEvent & timerEvent);

		protected:
			time_t resetTimeToWait(std::multimap<time_t, class InfoIncomingCall> mapIncomingcall);
			virtual void process();
			std::multimap<time_t, class InfoIncomingCall> m_mapIncomingcall;
			bool m_test;
	};

} }

#endif
