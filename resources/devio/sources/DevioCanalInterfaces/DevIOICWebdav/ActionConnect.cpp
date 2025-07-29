//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif
#include "DevIoKitTime.h"
#include "ActionConnect.h"
#include "EventWebDrv.h"
#include "WebDrv.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "ActionCheckDir.h"


namespace DevIO { namespace ICWebd {

ActionConnect::ActionConnect(Webdavdrv & webdrv, DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest)
	: Action(webdrv)
	, m_connectionRequest(connectionRequest)
{
}

std::string ActionConnect::traceName() const
{
	return "connection";
}

void ActionConnect::clean()
{
}

Action::Result ActionConnect::start()
{

	auto CheckDrive = this->SubActionCheckDir();
	Action::Result result = m_webdrv.connect(*m_connectionRequest.data());

	if(CheckDrive == Action::Completed) {
			if (result == Action::Completed)
			{
				m_webdrv.setConnected(true);
				m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
				m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
				m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_CONNECTION;
				return Completed;
			}
			if (result == Action::Failed)
			{
				m_webdrv.setConnected(false);
				m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
				m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
				m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
				return Failed;
			}
	}else{

				m_webdrv.setConnected(false);
				m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
				m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
				m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
				return Failed;
	}

	return Action::StillActive;
}

Action::Result ActionConnect::SubActionCheckDir()
{
		 Action::Result resultAction;
		 resultAction = this->startSubAction(new ActionCheckDir(m_webdrv,m_connectionRequest));
		 return resultAction;
}


} }
