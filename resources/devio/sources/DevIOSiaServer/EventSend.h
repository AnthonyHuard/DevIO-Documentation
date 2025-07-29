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

#ifndef _mopcs_EventSend_h
#define _mopcs_EventSend_h

#include "Event.h"
#include "SiaServer.h"

namespace DevIO { namespace SiaServer {

	class EventSend : public Event
	{
		public:
			EventSend(const std::string& frame, FrameInfo& frameInfo);
			virtual void clean();
			virtual void process();

		private:
			std::string m_frame;
			FrameInfo m_frameInfo;
	};
}}
#endif // _mopcs_EventSend_h
