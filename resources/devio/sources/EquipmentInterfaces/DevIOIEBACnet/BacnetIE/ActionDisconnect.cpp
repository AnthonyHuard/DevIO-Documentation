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

#include "BACnetIE/interface.h"
#include "BACnetIE/ActionDisconnect.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/DataTypes.h"
#include "BACnetIE/ApplicationLayer.h"
#include "BACnetIE/EventUnconfServIndication.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {

ActionDisconnect::ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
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
	if (!m_equipment.connected())
	{
		LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: already disconnected") % m_equipment.id % m_equipment.layerStack()->id;
	}
	else
	{
		m_equipment.setConnected(false);
	}

	if (m_equipment.closeSecureConnexion())
	{
		ChannelSC::Ptr channelSC = Interface::global().findChannelSc(m_equipment.urlEndpointAddressP().urlEndpoint);
		channelSC->bacnetSecureEquipments.erase(m_equipment.id.equipmentAddress);
		if (channelSC->bacnetSecureEquipments.empty())
		{
			if(channelSC->connected()) channelSC->websocketClose();
			Interface::global().eraseChannelSc(m_equipment.urlEndpointAddressP().urlEndpoint);
		}
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Completed;
}

} }
