//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4251 4275 4786 4503 4482)
#endif

#include "stdafx.h"
#include "EventCallBacks.h"
#include "Interface.h"


namespace DevIO { namespace OPCUAClientIE {

EventOnDataChangeCallback::EventOnDataChangeCallback(Equipment::itemInfo& item)
	: m_item(item)
{
}

void EventOnDataChangeCallback::process()
{
	EquipmentId equipmentId(m_item.equipmentAddress, m_item.equipmentCallAddress);
	EquipmentAutoErasePtr equipment = Interface::global().equipments.find(equipmentId);
	if (!equipment)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventOnDataChangeCallback :: Equipment (%s) not found") % equipmentId;
		return;
	}
	
	if (!equipment->connected())
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n EventOnDataChangeCallback :: Equipment (%s) not Connected") % equipmentId;
		return;
	}

	if (!equipment->session()->Connected)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventOnDataChangeCallback :: session not Connected");
		return;
	}

	equipment->processEvent(*this);
}

void EventOnDataChangeCallback::setPvData(DEVIO_SRV_OBJECT& object, PCHAR data)
{
	object.sValue.sBuffer.usObjectType = m_item.sValue.sBuffer.usObjectType;
	object.sValue.sBuffer.usLengthMax = m_item.sValue.sBuffer.usLengthMax;
	object.sValue.sBuffer.usLength = m_item.sValue.sBuffer.usLength;
	object.sValue.sBuffer.pvData = data;
	memcpy(object.sValue.sBuffer.pvData, m_item.sValue.sBuffer.pvData, object.sValue.sBuffer.usLength);
}

void EventOnReverseConnectCallback::process()
{
	EquipmentId equipmentId(address, callAddress);
	EquipmentAutoErasePtr equipment = Interface::global().equipments.find(equipmentId);
	if (!equipment)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventOnReverseConnectCallback :: Equipment (%s) not found") % equipmentId;
		return;
	}

	equipment->processEvent(*this);
}

}}