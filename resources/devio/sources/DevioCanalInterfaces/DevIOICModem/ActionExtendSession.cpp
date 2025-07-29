//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "ActionExtendSession.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionConnection

ActionExtendSession::ActionExtendSession(DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> extendedSessionRequest)
	: m_extendedSessionRequest( extendedSessionRequest )
{
}



ActionResult ActionExtendSession::start()
{
	Channel & channel = Interface::global().channel();


	if ( channel.state() != Channel::Connected )
		return ActionResult::Failed;
	
	if(!channel.timerSession.isRunning())
		return ActionResult::Failed;

	channel.timerSession.restart();
	channel.setStatus( DEVIO_CONNECTION );
	return ActionResult::Completed;
	

}









} }
