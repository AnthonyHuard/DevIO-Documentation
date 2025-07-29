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

#ifndef _mopcs_EventAcknowledgement_h
#define _mopcs_EventAcknowledgement_h

#include "Event.h"
#include "SiaServer.h"

#include<string>
namespace DevIO { namespace SiaServer {

	class EventAcknowledgement : public Event
	{
		public:
			EventAcknowledgement(const std::string& frame, const sockaddr_in& sockaddr, bool fromBackup);

			std::string frame() const { return m_frame; }
			sockaddr_in sockaddr() const { return m_sockaddr; }
			bool fromBackup() const { return m_fromBackup; }

		protected:
			virtual void process();

		private:
			std::string m_frame;
			sockaddr_in m_sockaddr;
			bool m_fromBackup;
	};
}}
#endif


