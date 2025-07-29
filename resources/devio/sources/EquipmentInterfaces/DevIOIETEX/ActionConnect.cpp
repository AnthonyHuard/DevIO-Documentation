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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "ModbusSender.h"


namespace DevIO { namespace TexIE {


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
	if ( m_equipment.connected() && m_connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	// Maj des paramètres de l'équipement
	if ( !m_equipment.setEquipmentParameters(m_connectRequest->sEquipment[0].aucParameters) )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		return Failed;
	}
	//déja fait sur l'indent

	// Connecter la couche basse modbus
	/*DEVIOIEDLLCNX sCnx;
	memset( &sCnx, 0, sizeof sCnx );
	m_equipment.setEquipmentCallAddress( m_connectRequest->sEquipment[0].aucEquipmentCallAddress );
	sCnx.byModbusAddress = m_equipment.modbusAddress();
	sCnx.psEqCnx = m_connectRequest.data();

	const Interface::DllEntry &entry = Interface::global().getModbusDll( m_equipment.id.channelInterface );
	USHORT usErreur = entry.modbusDllFctCnxDcnx(DEVIO_CNX, &sCnx);
	if ( usErreur != DEVIO_OK )
	{
		// m_modbusDllFctCnxDcnx met à jour le status de l'équipement
		return Failed;
	}*/
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	m_equipment.setConnected(true);
	
	return Completed;	
}




} }
