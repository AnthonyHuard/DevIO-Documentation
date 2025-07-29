//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "ActionConnect.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Database.h"


namespace DevIO { namespace IESQL {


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
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Connection Processing ........");
	std::string mode = Interface::global().getMode();

	if (mode == "Kerwin" || mode == "Topkapi" || mode == "Total")
		return m_equipment.connect(m_connectRequest.data());

	if (m_equipment.getTableName() != "" && m_equipment.getTableName().length() <= 40 )
		return m_equipment.connect(m_connectRequest.data());

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	m_equipment.setConnected(false);
	return Failed;
}

} }
