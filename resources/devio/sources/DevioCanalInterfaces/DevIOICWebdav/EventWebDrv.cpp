//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventWebDrv.h"
#include "Interface.h"
#include "ActionConnect.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICWebd {


//-----------------------------------------------------------------------------
// class EventSocket
//-----------------------------------------------------------------------------
EventWebDrv::EventWebDrv(Kind k, const WebdavdrvId& id, int e)
	: kind(k)
	, error(e)
	, webdrvId(id)
{
}

EventWebDrv::EventWebDrv(Kind k, const WebdavdrvId& id, const std::string &d)
	: kind(k)
	, error(0)
	, webdrvId(id)
	, data(d)
{
}

void EventWebDrv::clean()
{
	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void EventWebDrv::process()
{
	WebDrvAutoErasePtr webdrv = Interface::global().webdrvs.find(webdrvId);
	if (webdrv)
		webdrv->processEvent (*this);
	else
	{
		// Error
	}
}

} }
