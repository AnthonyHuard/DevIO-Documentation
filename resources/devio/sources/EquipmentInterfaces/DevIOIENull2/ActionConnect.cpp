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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "ActionIncomingCall.h"


namespace DevIO { namespace IENull {


// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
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
	m_equipment.startTimer(TIME_CONNECT);
	
	return StillActive;
}

Action::Result ActionConnect::processEvent(const EventTimerEquipment & event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Connection Processing ........ User: <%s> Password: <%s>") % m_connectRequest->sEquipment[0].aucUser % m_connectRequest->sEquipment[0].aucPassword;
	
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	
	m_equipment.setConnected(true);

		
	return Completed;	
}

} }
