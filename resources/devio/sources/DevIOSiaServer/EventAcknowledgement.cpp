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

#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4251 )
#endif

#include "EventAcknowledgement.h"

namespace DevIO { namespace SiaServer {

EventAcknowledgement::EventAcknowledgement(const std::string& frame, const sockaddr_in& sockaddr, bool fromBackup)
	: m_frame(frame)
	, m_sockaddr(sockaddr)
	, m_fromBackup(fromBackup)
{
}

void EventAcknowledgement::process()
{
	SiaServer::global().processEvent(*this);
}
}}