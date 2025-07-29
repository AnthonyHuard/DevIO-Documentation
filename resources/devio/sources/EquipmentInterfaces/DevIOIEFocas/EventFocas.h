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

#ifndef _focas_EventFocas_h
#define _focas_EventFocas_h

#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"

#include "Event.h"
#include "ActionFocas.h"
#include <string>

namespace DevIO { namespace Focas
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance des RPC
	class EventFocas : public Event
	{
		public:

			EventFocas(unsigned long o, const std::string &m, ActionFocas::Job::Ptr j, short r);

			bool isUnsolicited() const;

			unsigned long orderNum;
			std::string machine;
			ActionFocas::Job::Ptr job;
			short result;

		protected:
			virtual void process();
	};

} }

#endif // _focas_EventFocas_h
