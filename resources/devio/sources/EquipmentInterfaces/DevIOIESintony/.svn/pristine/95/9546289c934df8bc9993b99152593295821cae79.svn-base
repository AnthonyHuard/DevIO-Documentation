//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "IESintonyActionDisconnect.h"
#include "IESintonyEquipment.h"

IESintonyActionDisconnect::IESintonyActionDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: m_active(false)
	, m_connectRequest(connectRequest)
{
}

bool IESintonyActionDisconnect::active()
{
	return m_active;
}

void IESintonyActionDisconnect::clean()
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void IESintonyActionDisconnect::start(IESintonyEquipment & equipment)
{
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment already disconnected");
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	std::ostringstream commandFrame;
	commandFrame << IESintonyFrame::CloseSessionCommand;

	e_DEVIO_Status status = equipment.sendRequest( IESintonyFrame::CommandTag, commandFrame.str() );
	
	if ( status != DEVIO_OK )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		equipment.connected(false);
	}
	
	m_active = true;
}

void IESintonyActionDisconnect::process(IESintonyEquipment & equipment, e_DEVIO_Status status)
{
	m_active = false;
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	equipment.connected(false);
}
