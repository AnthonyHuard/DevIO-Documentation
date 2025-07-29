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
#include "BACnetIE/EventConnect.h"
#include "BACnetIE/ActionConnect.h"
#include "BACnetIE/ActionDisconnect.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


//-----------------------------------------------------------------------------
// class EventConnectDisconnect
//-----------------------------------------------------------------------------
EventConnectDisconnect::EventConnectDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: m_connectRequest( connectRequest )
{
}

void EventConnectDisconnect::clean()
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}


//-----------------------------------------------------------------------------
// class EventConnect
//-----------------------------------------------------------------------------
EventConnect::EventConnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: EventConnectDisconnect(connectRequest)
{
}

void EventConnect::process()
{
	EquipmentId equipmentId(m_connectRequest->sEquipment[0].aucAddress);

	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Processing EventConnect for Equipment(%s)")
		% equipmentId;

	Interface::global().incomingCallEquipmentIds.erase(equipmentId);

	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate(equipmentId);
	// Maj des paramètres de l'équipement
	if (!equipment->setEquipmentParameters(m_connectRequest->sEquipment[0].aucParameters))
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment Parameters Error for Equipment(%s)")
			% equipmentId;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	if (m_connectRequest->sEquipment[0].aucCallAddress[0][0] != '\0')
		equipment->setIP((PSZ)m_connectRequest->sEquipment[0].aucCallAddress[0]);

	if (!equipment->urlEndpointAddressP().urlEndpoint.empty() && m_connectRequest->sEquipment[0].aucCallAddress[1][0] != '\0')
		equipment->setHubUrlEndpointF((PSZ)m_connectRequest->sEquipment[0].aucCallAddress[1]);

	bool sc = equipment->urlEndpointAddressP().urlEndpoint.empty() ? false : true;
	std::string natAddress = !sc ? equipmentId.getNatIP() : std::string();
	if ( natAddress.empty() )
	{
		if ( Interface::global().layerStackMode() == Interface::NatMode && !sc)
		{
			LoggerDevIO( DEVIO_SCR_RED,
				"\n Equipment(%s) must provide a NAT IP when in NAT mode" )
				% equipmentId;
			clean();
			return;
		}
	}
	else
	{
		if ( Interface::global().layerStackMode() == Interface::DirectMode )
		{
			LoggerDevIO( DEVIO_SCR_RED,
				"\n Equipment(%s) must not provide a NAT IP when not in NAT mode" )
				% equipmentId;
			clean();
			return;
		}

		natAddress += Interface::global().publicIP()[4];
		natAddress += Interface::global().publicIP()[5];
	}

	LayerStackId layerStackId(natAddress, equipment->urlEndpointAddressP().urlEndpoint);

	LayerStack::Ptr layerStack = Interface::global().layerStacks.findOrCreate( layerStackId);
	if ( !equipment->setLayerStack( layerStack ) )
	{
		LoggerDevIO( DEVIO_SCR_RED,
			"\n Equipment(%s) already connected on %s: connection refused" )
			% equipmentId
			% equipment->layerStack()->id;
		clean();
		return;
	}

	equipment->startAction( new ActionConnect(*equipment, m_connectRequest) );
}

//-----------------------------------------------------------------------------
// class EventDisconnect
//-----------------------------------------------------------------------------
EventDisconnect::EventDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: EventConnectDisconnect(connectRequest)
{
}

void EventDisconnect::process()
{
	EquipmentId equipmentId(m_connectRequest->sEquipment[0].aucAddress);

	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Processing EventDisconnect for Equipment(%s)")
		% equipmentId;

	Interface::global().incomingCallEquipmentIds.erase( equipmentId );

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		LoggerDevIO( DEVIO_SCR_RED, "\n Equipment(%s) already disconnected" ) % equipmentId;
		clean();
		return;
	}

	equipment->startAction( new ActionDisconnect(*equipment, m_connectRequest) );
}


} }
