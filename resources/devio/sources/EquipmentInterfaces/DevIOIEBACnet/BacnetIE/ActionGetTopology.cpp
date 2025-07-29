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
#include "BACnetIE/ActionGetTopology.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/DataTypes.h"
#include "BACnetIE/ApplicationLayer.h"
#include "BACnetIE/EventUnconfServIndication.h"
#include "BACnetIE/Logger.h"
#include <fstream>

namespace DevIO { namespace BACnetIE {


// class ActionGetTopology
ActionGetTopology::ActionGetTopology(Equipment & equipment, const char * topologyFileName)
	: Action( equipment )
	, m_topologyFileName( topologyFileName )
	, m_status( DEVIO_OK )
{
}

USHORT ActionGetTopology::status() const
{
	return m_status;
}

std::string ActionGetTopology::traceName() const
{
	return "building network topology";
}

Action::Result ActionGetTopology::start()
{
	return startSubAction(
		new ActionEnumDevices(m_equipment, *this),
		this, &ActionGetTopology::subActionEnumDevicesCompleted
		);
}

Action::Result ActionGetTopology::subActionEnumDevicesCompleted(Result subActionResult, ActionEnumDevices & subAction)
{
	currentDeviceObject = deviceObjects.begin();
	return getNextDeviceName();
}

Action::Result ActionGetTopology::getNextDeviceName()
{
	if ( currentDeviceObject != deviceObjects.end() )
	{
		return startSubAction(
			new ActionGetDeviceName(m_equipment, *this),
			this, &ActionGetTopology::subActionGetDeviceNameCompleted
			);
	}

	return writeTopologyFile();
}

Action::Result ActionGetTopology::subActionGetDeviceNameCompleted(Result subActionResult, ActionGetDeviceName & subAction)
{
	++currentDeviceObject;
	return getNextDeviceName();
}

Action::Result ActionGetTopology::writeTopologyFile()
{
	std::ofstream file( m_topologyFileName.c_str() );
	if ( !file )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Can't open file \"%s\" for writing")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% m_topologyFileName;
		m_status = DEVIO_SYSTEM_ERROR;
		return Failed;
	}

	file << std::noshowbase << std::uppercase;

	DeviceObjects::const_iterator it;
	for ( it = deviceObjects.begin(); it != deviceObjects.end(); ++it )
	{
		InstanceNumber instanceNumber = it->first;
		const DeviceObject & deviceObject = it->second;

		file	<< std::noshowbase << std::uppercase
				<< "instanceNumber = " << std::dec << instanceNumber << " = 0x" << std::hex << instanceNumber << std::endl
				<< "{" << std::endl
				<< "   name    = \"" << deviceObject.name << "\"" << std::endl
				<< "   address = " << deviceObject.address << std::endl
				<< "}" << std::endl
				<< std::endl;
	}

	return Completed;
}


// class ActionEnumDevices
ActionEnumDevices::ActionEnumDevices(Equipment & equipment, ActionGetTopology & getTopology)
	: Action( equipment )
	, m_getTopology( getTopology )
{
}

std::string ActionEnumDevices::traceName() const
{
	return "enumeration of all device objects";
}

void ActionEnumDevices::clean()
{
	Action::clean();

	m_equipment.setTargetOfUnconfServIndication(false);
	m_equipment.stopTimer();
}

Action::Result ActionEnumDevices::start()
{
	Address address;
	address.setNet( Address::broadcast );

	ASN::WhoIsRequest whoIsRequest;
	whoIsRequest = EmptyValue;

	LoggerBACnet(DEVIO_SCR_GREEN, "\n Equipment(%s) on %s: Sending %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% whoIsRequest;

	m_equipment.layerStack()->applicationLayer().UNCONF_SERV_request(
		address,
		ASN::BACnetUnconfirmedServiceChoice::WhoIs,
		whoIsRequest.encode(),
		NetworkLayer::Normal );
	m_equipment.setTargetOfUnconfServIndication(true);

	// Attendre que tous les équipements répondent
	m_equipment.startTimer( Interface::global().serverDeviceObject.apduTimeout() );
	return StillActive;
}

Action::Result ActionEnumDevices::processEvent(const EventTimerEquipment & event)
{
	// Fin de l'action
	m_equipment.setTargetOfUnconfServIndication(false);
	return Completed;
}

Action::Result ActionEnumDevices::processEvent(const EventUnconfServIndication & event)
{
	try
	{
		if ( event.serviceChoice == ASN::BACnetUnconfirmedServiceChoice::IAm )
		{
			LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: New device object enumerated")
				% m_equipment.id
				% m_equipment.layerStack()->id;

			ASN::IAmRequest iAmRequest;
			iAmRequest.decode( event.serviceRequest );

			ActionGetTopology::InstanceNumber instanceNumber = iAmRequest.iAmDeviceIdentifier.getInstanceNumber();
			ActionGetTopology::DeviceObject & deviceObject = m_getTopology.deviceObjects[ instanceNumber ];
			deviceObject.address = event.source;
		}
	}
	catch ( Error & e )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s) on %s\n %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% e;
	}

	// Attendre que d'autres équipements répondent
	return StillActive;
}


// class ActionGetDeviceName
ActionGetDeviceName::ActionGetDeviceName(Equipment & equipment, ActionGetTopology & getTopology)
	: Action( equipment )
	, m_getTopology( getTopology )
{
}

std::string ActionGetDeviceName::traceName() const
{
	std::ostringstream oss;
	oss << "getting device object name of 0x" << std::hex << std::noshowbase << std::uppercase << m_getTopology.currentDeviceObject->first;
	return oss.str();
}

void ActionGetDeviceName::clean()
{
	Action::clean();

	m_equipment.setTargetOfUnconfServIndication(false);
	m_equipment.stopTimer();
}

Action::Result ActionGetDeviceName::start()
{
	ActionGetTopology::InstanceNumber instanceNumber = m_getTopology.currentDeviceObject->first;

	Address address;
	address.setNet( Address::broadcast );

	ASN::WhoHasRequest whoHasRequest;
	whoHasRequest.limits.deviceInstanceRangeLowLimit = instanceNumber;
	whoHasRequest.limits.deviceInstanceRangeHighLimit = instanceNumber;
	whoHasRequest.object.objectIdentifier.setValue( ASN::BACnetObjectType::Device, instanceNumber );

	LoggerBACnet(DEVIO_SCR_GREEN, "\n Equipment(%s) on %s: Sending %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% whoHasRequest;

	m_equipment.layerStack()->applicationLayer().UNCONF_SERV_request(
		address,
		ASN::BACnetUnconfirmedServiceChoice::WhoHas,
		whoHasRequest.encode(),
		NetworkLayer::Normal );
	m_equipment.setTargetOfUnconfServIndication(true);

	// Attendre que l'équipement réponde
	m_equipment.startTimer( Interface::global().serverDeviceObject.apduTimeout() );
	return StillActive;
}

Action::Result ActionGetDeviceName::processEvent(const EventTimerEquipment & event)
{
	// Fin de l'action sans réponse
	ActionGetTopology::InstanceNumber instanceNumber = m_getTopology.currentDeviceObject->first;

	LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: No answer from device object 0x%X")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% instanceNumber;

	m_equipment.setTargetOfUnconfServIndication(false);
	return Failed;
}

Action::Result ActionGetDeviceName::processEvent(const EventUnconfServIndication & event)
{
	try
	{
		ActionGetTopology::InstanceNumber instanceNumber = m_getTopology.currentDeviceObject->first;
		ActionGetTopology::DeviceObject & deviceObject = m_getTopology.currentDeviceObject->second;

		if ( event.serviceChoice == ASN::BACnetUnconfirmedServiceChoice::IHave && event.source == deviceObject.address )
		{
			ASN::IHaveRequest iHaveRequest;
			iHaveRequest.decode( event.serviceRequest );

			if ( iHaveRequest.objectIdentifier.getInstanceNumber() == instanceNumber )
			{
				deviceObject.name = iHaveRequest.objectName.asIso88591();

				// Fin de l'action avant timeout
				LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Device object name of 0x%X is \"%s\"")
					% m_equipment.id
					% m_equipment.layerStack()->id
					% instanceNumber
					% deviceObject.name;

				m_equipment.stopTimer();
				m_equipment.setTargetOfUnconfServIndication(false);
				return Completed;
			}
		}
	}
	catch ( Error & e )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% m_equipment.id
			% e;
	}

	// Attendre que l'équipement réponde
	return StillActive;
}

} }
