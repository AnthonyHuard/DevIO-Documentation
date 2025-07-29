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
#ifndef _sigfoxie_EventMiscApi_h
#define _sigfoxie_EventMiscApi_h

#include "Event.h"

namespace DevIO { namespace SigFoxIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement d'auto-découverte
	class EventMiscApi : public Event
	{
		public:
			EventMiscApi();
		protected:
			virtual void process();
	};

} }

#endif