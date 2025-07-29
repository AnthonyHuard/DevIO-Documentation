//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "ActionDeconnect.h"
#include "EventWebDrv.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICWebd {

ActionDeconnect::ActionDeconnect(Webdavdrv& webdrv, DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest)
	: Action(webdrv)
	, m_disconnectionRequest(disconnectionRequest)
{
}

std::string ActionDeconnect::traceName() const
{
	return "disconnection";
}

void ActionDeconnect::clean()
{
}
int DriveIndex(std::string &sCalladdress)
{
	int retval=-1;
	int brn = Interface::global().spollStack.m_stvStackCid.size()-1;
	for (int idx=0;idx<=brn;idx++){
			if(Interface::global().spollStack.m_stvStackCid[idx]==sCalladdress)	
			{retval=idx;}
	}
	return retval;
}
Action::Result ActionDeconnect::start()
{
	std::string strCaddr = std::string(reinterpret_cast<const char*>(m_disconnectionRequest->aucEquipmentCallAddress));
	int driveidx = DriveIndex(strCaddr);
	
	if(driveidx>=0)
	{
		Interface::global().spollStack.RemWebDrvStack(driveidx);
	}
	
	m_webdrv.close();
	m_webdrv.setConnected(false);
	m_disconnectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	m_disconnectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
	m_disconnectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
	m_webdrv.notifyUnsolicitedDisconnection();

	return Completed;
}


ActionDeconnectOnTimeout::ActionDeconnectOnTimeout(Webdavdrv& webdrv)
	: Action(webdrv)
{
}

std::string ActionDeconnectOnTimeout::traceName() const
{
	return "disconnection on timeout";
}

void ActionDeconnectOnTimeout::clean()
{
}

Action::Result ActionDeconnectOnTimeout::start()
{
	m_webdrv.close();
	m_webdrv.setConnected(false);
	m_webdrv.notifyUnsolicitedDisconnection();
	return Completed;
}

} }
