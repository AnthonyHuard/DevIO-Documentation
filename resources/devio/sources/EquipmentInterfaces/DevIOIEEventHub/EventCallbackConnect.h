//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _eventhubie_EventCallbackConnect_h
#define _eventhubie_EventCallbackConnect_h

#include "Event.h"
#include "Equipment.h"

namespace DevIO { namespace EventHubIE
{
	class EventCallbackConnect : public Event
	{
		public:
			EventCallbackConnect(Equipment & equipment, bool codeResult);
			virtual void clean();

			bool codeResult() const { return m_codeResult; }

		protected:
			virtual void process();

		private:
			bool m_codeResult;
			Equipment & m_equipment;

	};

}}
#endif
