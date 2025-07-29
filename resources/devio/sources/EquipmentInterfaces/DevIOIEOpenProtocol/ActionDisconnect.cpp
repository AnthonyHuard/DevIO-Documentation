//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "ActionDisconnect.h"

#include "Equipment.h"
#include "Interface.h"
#include "ActionReadOneData.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace IEOpenProtocol {

ActionDisconnect::ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
	, m_object({ 0 })
{
}

std::string ActionDisconnect::traceName() const
{
	return "disconnecting equipment";
}

void ActionDisconnect::clean()
{
	Action::clean();
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionDisconnect::start()
{
	if ( !m_equipment.connected() )
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): already disconnected") % m_equipment.id;

	if (m_connectRequest->sIoCtrl.usFunction != DEVIO_DCNX_UNSOLLICITED)
	{
		m_object.usType = DEVIO_DATA_USHORT;
		strcpy((PSZ)m_object.aucAddress, "MID0003");
		m_object.sValue.s = 1;
		return startSubAction(new ActionReadOneData(m_equipment, m_object), this, &ActionDisconnect::subActionReadOneDataCompleted);
	}

	endConnection();
	return Completed;
}

Action::Result ActionDisconnect::subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData& subAction)
{
	endConnection();

	return Completed;
}

void ActionDisconnect::endConnection()
{
	if (m_equipment.blmDeviceId() != -1)
	{
		int deviceId = m_equipment.blmDeviceId();
		Object^ devInfo = Interface::global().BLMApiMgr()->findDeviceById(deviceId);
		if (devInfo != nullptr)
		{
			Interface::global().BLMApiMgr()->Disconnect(devInfo);
			Interface::global().resetBLMDevice(deviceId);
		}
	}

	m_equipment.setConnected(false);

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

} }
