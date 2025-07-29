//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4715)
#endif

#include "EventDeconnect.h"
#include "Interface.h"
#include "ActionDeconnect.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICWebd {


//-----------------------------------------------------------------------------
// class EventDisconnection
//-----------------------------------------------------------------------------
EventDeconnect::EventDeconnect(DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest)
	: m_disconnectionRequest( disconnectionRequest )
{
}

void EventDeconnect::clean()
{
	
}

void EventDeconnect::process()
{
	
		WebdavdrvId webdrvId(m_disconnectionRequest->aucEquipmentCallAddress );
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ->EventDisconnection - disconnecting <%s> for <%s><%s> \n")
				% m_disconnectionRequest->aucEquipmentCallAddress
				% m_disconnectionRequest->aucEquipmentName
				% m_disconnectionRequest->aucEquipmentAddress ;
		
		WebDrvAutoErasePtr webdrv = Interface::global().webdrvs.find( webdrvId );
		
		if (!webdrv)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ->Webdrv (%s)disconnection \n")%webdrvId;
			return;
		}
		webdrv->startAction( new ActionDeconnect(*webdrv, m_disconnectionRequest) );
	
}


} }