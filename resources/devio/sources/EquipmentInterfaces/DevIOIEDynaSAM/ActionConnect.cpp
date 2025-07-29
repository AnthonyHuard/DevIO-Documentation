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

#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "ActionReadOneData.h"
#include "ActionWriteDateTime.h"
#include "ActionWriteButton.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace DynaSAMIE {


// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
	m_equipment.handle(m_connectRequest->sEquipment[0].hHandle);
	memset( &m_objects, 0, sizeof m_objects );

	m_objects[TaskFlags].usType = DEVIO_DATA_USHORT;
	strcpy((PSZ) m_objects[TaskFlags].aucAddress, "#35");

	m_objects[SerialNumber].usType = DEVIO_DATA_ARRAY;
	m_objects[SerialNumber].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	m_objects[SerialNumber].sValue.sBuffer.usLength = 0;
	m_objects[SerialNumber].sValue.sBuffer.usLengthMax = 16;
	m_serialNumberBuffer.reset(new char[m_objects[SerialNumber].sValue.sBuffer.usLengthMax]);
	m_objects[SerialNumber].sValue.sBuffer.pvData = m_serialNumberBuffer.get();
	strcpy((PSZ) m_objects[SerialNumber].aucAddress, "#18");

	m_objects[VersionNumber].usType = DEVIO_DATA_ARRAY;
	m_objects[VersionNumber].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	m_objects[VersionNumber].sValue.sBuffer.usLength = 0;
	m_objects[VersionNumber].sValue.sBuffer.usLengthMax = 16;
	m_versionNumberBuffer.reset(new char[m_objects[VersionNumber].sValue.sBuffer.usLengthMax]);
	m_objects[VersionNumber].sValue.sBuffer.pvData = m_versionNumberBuffer.get();
	strcpy((PSZ) m_objects[VersionNumber].aucAddress, "#19");
}


std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::start()
{
	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);

	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}
	/*
	if (m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED)
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		m_equipment.setConnected(true);
		return Completed;
	}
	*/
	Interface::global().setEqFromAddress(m_equipment.id.equipmentCallAddress, m_equipment.id.handle, m_equipment.id.equipmentAddress);

	m_currentObject = 0;
	return startSubAction( new ActionReadOneData(m_equipment, m_objects[m_currentObject]), this, &ActionConnect::subActionReadObjectCompleted);
}

Action::Result ActionConnect::subActionReadObjectCompleted(Result subActionResult, ActionReadOneData & subAction)
{
	if (m_currentObject == TaskFlags)
	{
		if (subActionResult == Failed)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to get task flags") % m_equipment.id;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}
		else
		{
			m_equipment.needZero( (m_objects[TaskFlags].sValue.us & 1) == 1 );
		}
	}

	if (m_currentObject == SerialNumber)
	{
		if (subActionResult == Failed)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to get wrench id") % m_equipment.id;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}
		else
		{
			std::string wrenchId = std::string(m_serialNumberBuffer.get(), m_objects[m_currentObject].sValue.sBuffer.usLength);
			Interface::global().setEqFromAddress(m_equipment.id.equipmentCallAddress, m_equipment.id.handle, wrenchId);
			if (wrenchId != m_equipment.id.equipmentAddress)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): wrong device called : %s") % m_equipment.id % wrenchId;
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				return Failed;
			}
		}
	}

	++m_currentObject;

	if (m_currentObject < NumberOfObjects)
		return startSubAction( new ActionReadOneData(m_equipment, m_objects[m_currentObject]), this, &ActionConnect::subActionReadObjectCompleted);

	return startSubAction( new ActionWriteDateTime(m_equipment, true), this, &ActionConnect::subActionWriteDateCompleted );
}

Action::Result ActionConnect::subActionWriteDateCompleted(Result subActionResult, ActionWriteDateTime & subAction)
{
	return startSubAction( new ActionWriteDateTime(m_equipment, false), this, &ActionConnect::subActionWriteTimeCompleted );
}

Action::Result ActionConnect::subActionWriteTimeCompleted(Result subActionResult, ActionWriteDateTime & subAction)
{
	if (m_equipment.buttonEnable() == 0)
	{
		m_equipment.setConnected(true);

		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}
	bool shortClick = ((m_equipment.buttonEnable() & 1) != 0);
	return startSubAction( new ActionWriteButton(m_equipment, shortClick), this, shortClick ? &ActionConnect::subActionWriteShortButtonCompleted : &ActionConnect::subActionWriteLongButtonCompleted );
}

Action::Result ActionConnect::subActionWriteShortButtonCompleted(Result subActionResult, ActionWriteButton & subAction)
{
	bool longClick = ((m_equipment.buttonEnable() & 2) != 0);
	if (!longClick)
	{
		m_equipment.setConnected(true);

		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}
	return startSubAction( new ActionWriteButton(m_equipment, false), this, &ActionConnect::subActionWriteLongButtonCompleted );
}

Action::Result ActionConnect::subActionWriteLongButtonCompleted(Result subActionResult, ActionWriteButton & subAction)
{
	m_equipment.setConnected(true);

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

} }
