//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventConnect.h"
#include "Interface.h"
#include "ActionConnect.h"
#include "DevIOKitTrace.h"
#include "devio.h"
#include "ActionCheckDir.h"

namespace DevIO { namespace ICWebd {


//-----------------------------------------------------------------------------
// class EventConnection
//-----------------------------------------------------------------------------
EventConnection::EventConnection(DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest)
	: m_connectionRequest( connectionRequest )
{
}

void EventConnection::clean()
{
	m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
}

void EventConnection::process()
{
	WebdavdrvId webdrvId(m_connectionRequest->aucEquipmentCallAddress );
	WebDrvAutoErasePtr webdrv = Interface::global().webdrvs.findOrCreate( webdrvId );
	webdrv->startAction( new ActionConnect(*webdrv, m_connectionRequest) );
}


} }
