//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventTimerWebDrv.h"
#include "Interface.h"
#include "ActionDeconnect.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICWebd {


//-----------------------------------------------------------------------------
// class EventSocket
//-----------------------------------------------------------------------------
EventTimerWebDrv::EventTimerWebDrv( const WebdavdrvId& id, const DevIOTimerEvent & timerEvent, Kind k )
	: DevIOTimerEvent(timerEvent)
	, kind(k)
	, webdrvId(id)
{
}

void EventTimerWebDrv::clean()
{
	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void EventTimerWebDrv::process()
{
	WebDrvAutoErasePtr webdrv = Interface::global().webdrvs.find(webdrvId);
	if (!webdrv)
		return;

	switch (kind)
	{
	case ActivityWarning:
		webdrv->setStatus( DEVIO_WARNING_INACTIVITY_TIME );
		break;
	case Activity:
		webdrv->setStatus( DEVIO_TIMEOUT_ACTIVITY );
		webdrv->startAction( new ActionDeconnectOnTimeout(*webdrv) );
		break;
	case SessionWarning:
		webdrv->setStatus( DEVIO_WARNING_SESSION_TIME );
		break;
	case Session:
		webdrv->setStatus( DEVIO_TIMEOUT_SESSION );
		webdrv->startAction( new ActionDeconnectOnTimeout(*webdrv) );
		break;
	case ToResponse:
		webdrv->processEvent(*this);
		break;
	default:
		break;
	}

}

} }
