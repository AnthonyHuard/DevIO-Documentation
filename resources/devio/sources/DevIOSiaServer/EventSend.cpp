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

#pragma warning(disable: 4005 4251)

#include "EventSend.h"
#include "ActionSend.h"

namespace DevIO { namespace SiaServer {

EventSend::EventSend(const std::string& frame, FrameInfo& frameInfo)
	: m_frame(frame)
	, m_frameInfo(frameInfo)
{
}

void EventSend::clean()
{
}

void EventSend::process()
{
	SiaServer::global().startAction(new ActionSend(m_frame, m_frameInfo));
}
}}