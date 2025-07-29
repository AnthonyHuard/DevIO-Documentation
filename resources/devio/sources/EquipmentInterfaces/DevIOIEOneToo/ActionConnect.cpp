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
#include "ActionReadStatus.h"
#include "ActionReadResult.h"
#include "ActionReadWrenchInfo.h"
#include "ActionStartStreaming.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace OneTooIE {


// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: ActionData( equipment )
	, m_connectRequest( connectRequest )
{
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

	if (ActionData::fieldList.find(m_equipment.version()) == fieldList.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): unknown protocol version (%s)") % m_equipment.id.equipmentAddress % m_equipment.version();
		return Failed;
	}

	if (m_equipment.version() >= 2)
		return startSubAction( new ActionReadWrenchInfo(m_equipment, wiNumeroDeSerie), this, &ActionConnect::subActionReadWrenchInfoCompleted);
	else
		return startSubAction( new ActionReadStatus(m_equipment), this, &ActionConnect::subActionReadStatusCompleted);
}

Action::Result ActionConnect::subActionReadStatusCompleted(Result subActionResult, ActionReadStatus & subAction)
{
	addDuration(subAction.getDuration());

	ValueMap::const_iterator it = subAction.valueList().find(ActionData::opWrenchId);
	if (it == subAction.valueList().end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to get wrench id") % m_equipment.id;
		return Failed;
	}
	
	if (it->second->devioValue.us != atoi(m_equipment.id.equipmentAddress.c_str()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): wrong device called : %04u") % m_equipment.id % it->second->devioValue.us;
		return Failed;
	}

	m_equipment.setConnected(true);
	m_equipment.setDuration(m_occurences == 0 ? DevIODuration() : m_duration / m_occurences);

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionConnect::subActionReadWrenchInfoCompleted(Result subActionResult, ActionReadWrenchInfo & subAction)
{
	addDuration(subAction.getDuration());

	ValueMap::const_iterator it = subAction.valueList().find(ActionData::wiNumeroDeSerie);
	if (it == subAction.valueList().end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to get wrench id") % m_equipment.id;
		return Failed;
	}
	
	if (it->second->devioValue.us != atoi(m_equipment.id.equipmentAddress.c_str()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): wrong device called : %04u") % m_equipment.id % it->second->devioValue.us;
		return Failed;
	}

	m_equipment.setConnected(true);
	m_equipment.setDuration(m_occurences == 0 ? DevIODuration() : m_duration / m_occurences);

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

} }
