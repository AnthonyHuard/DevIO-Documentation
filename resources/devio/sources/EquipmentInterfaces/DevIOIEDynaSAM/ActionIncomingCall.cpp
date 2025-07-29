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

#include "ActionIncomingCall.h"
#include "Equipment.h"
#include "ActionReadOneData.h"
#include "Interface.h"
#include "EventTimerEquipment.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace DynaSAMIE {

ActionIncomingCall::ActionIncomingCall(Equipment & equipment)
	: Action( equipment )
{
	memset( &m_objects, 0, sizeof m_objects );

	m_objects[SerialNumber].usType = DEVIO_DATA_ARRAY;
	m_objects[SerialNumber].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	m_objects[SerialNumber].sValue.sBuffer.usLength = 0;
	m_objects[SerialNumber].sValue.sBuffer.usLengthMax = 16;
	m_serialNumberBuffer.reset(new char[m_objects[SerialNumber].sValue.sBuffer.usLengthMax]);
	m_objects[SerialNumber].sValue.sBuffer.pvData = m_serialNumberBuffer.get();
	strcpy((PSZ) m_objects[SerialNumber].aucAddress, "#18");
}

std::string ActionIncomingCall::traceName() const
{
	return "unsolicited call";
}

Action::Result ActionIncomingCall::start()
{
	m_equipment.setEquipmentRetryMaxAndTimeout(Interface::global().defaultMaxRetry(), Interface::global().defaultTimeout());

	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}

//	Interface::global().eventManager.pushEvent( new EventTimerEquipment(m_equipment.id,  );
//	return StillActive;

	m_nbRetry = -1; // ne pas compter la premiere tempo à vide
	m_currentObject = 0;
	return startSubAction( new ActionReadOneData(m_equipment, m_objects[m_currentObject], false, true), this, &ActionIncomingCall::subActionReadObjectCompleted);
}

Action::Result ActionIncomingCall::processEvent(const EventTimerEquipment & evt)
{
	m_currentObject = 0;
	return startSubAction( new ActionReadOneData(m_equipment, m_objects[m_currentObject]), this, &ActionIncomingCall::subActionReadObjectCompleted);
}

Action::Result ActionIncomingCall::subActionReadObjectCompleted(Result subActionResult, ActionReadOneData & subAction)
{
	if (subActionResult == Failed && m_nbRetry < m_equipment.getRetryMax())
	{
		m_nbRetry += 1;
		return startSubAction( new ActionReadOneData(m_equipment, m_objects[m_currentObject]), this, &ActionIncomingCall::subActionReadObjectCompleted);
	}

	m_nbRetry = 0;
	if (m_currentObject == SerialNumber)
	{
		if (subActionResult == Failed)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to get wrench id") % m_equipment.id;
//			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			DevIOLnkDisconnect((PSZ) m_equipment.id.channelInterface.c_str(), (PSZ)m_equipment.id.equipmentCallAddress.c_str(), m_equipment.id.handle);
			return Failed;
		}
		else
		{
			std::string wrenchId = std::string(m_serialNumberBuffer.get(), m_objects[m_currentObject].sValue.sBuffer.usLength);

			Equipments& eqts = Interface::global().equipments;
			for (auto it = eqts.begin(); it != eqts.end(); ++it)
			{
				EquipmentId const& id = it->first;
				if (id.equipmentAddress == wrenchId && id.equipmentCallAddress == m_equipment.id.equipmentCallAddress && it->second->connected())
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): new connection for already connected wrench => <%d>") % m_equipment.id % m_equipment.id.handle;

					Interface::global().resetEqFromAddress(it->second->id.equipmentCallAddress, it->second->id.handle);
					Interface::global().setEqFromAddress(it->second->id.equipmentCallAddress, it->second->id.handle, wrenchId);

					EquipmentAutoErasePtr ptr = it->second;
					EquipmentId newId = ptr->id;
					newId.handle = m_equipment.id.handle;
					ptr->renameTo(newId);

					return Completed;
				}
			}

			Interface::global().setEqFromAddress(m_equipment.id.equipmentCallAddress, m_equipment.id.handle, wrenchId);
			DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_CONNECTION, 
										Interface::global().checkCallAddress() ? (PSZ)m_equipment.id.channelInterface.c_str() : "",
										Interface::global().checkCallAddress() ? (PSZ)m_equipment.id.channelAddress.c_str() : "",
										(PSZ)wrenchId.c_str(),
										"");

			m_equipment.renameTo(EquipmentId((PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										(PSZ)wrenchId.c_str(),
										m_equipment.id.equipmentCallAddress,
										m_equipment.id.handle));
		}
	}

	++m_currentObject;

	if (m_currentObject < NumberOfObjects)
		return startSubAction( new ActionReadOneData(m_equipment, m_objects[m_currentObject]), this, &ActionIncomingCall::subActionReadObjectCompleted);

	m_equipment.setConnected(true);

	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Completed;
}

} }
