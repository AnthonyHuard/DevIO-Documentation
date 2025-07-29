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
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/ActionConnect.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/DataTypes.h"
#include "BACnetIE/DataDevIO.h"
#include "BACnetIE/ApplicationLayer.h"
#include "BACnetIE/EventUnconfServIndication.h"
#include "BACnetIE/Logger.h"
#include <boost/regex.hpp>

namespace DevIO { namespace BACnetIE {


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
	if ( m_equipment.connected() )
	{
		LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: already connected") % m_equipment.id % m_equipment.layerStack()->id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	std::string deviceAddress;
	if (!m_equipment.urlEndpointAddressP().urlEndpoint.empty())
	{
		deviceAddress = m_equipment.id.getDeviceAddress(true);

		try
		{
			ChannelSC::Ptr channelSC = Interface::global().findOrCreateChannelSc(
				m_equipment.id.equipmentAddress,
				m_equipment.urlEndpointAddressP(),
				m_equipment.urlEndpointAddressF());

			if (!channelSC->connected())
			{
				channelSC->webSocketConnect(m_equipment.id.equipmentAddress, m_equipment.direct() ? false : true);
				// Attendre que l'équipement réponde
				m_equipment.startTimer(Interface::global().serverDeviceObject.apduTimeout());
				return StillActive;
			}

			if (m_equipment.direct())
			{
				setInstanceNumber(deviceAddress);
				std::string acceptingNodeVmac = Address::adrToText(channelSC->node().acceptingNodeVmac);
				m_equipment.setDeviceObjectAddress(Address::makeFromVMAC(acceptingNodeVmac));

				// Lire la propriété ProtocolVersion
				return readProtocolVersion();
			}
		}
		catch (Error& e)
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s): %s") % m_equipment.id % e;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}
	}
	else
		deviceAddress = m_equipment.id.getDeviceAddress();

	if ( deviceAddress == "?GET_TOPOLOGY" )
	{
		// Cas d'un équipement virtuel utilisé pour faire une requête de topologie réseau.
		return connectCompleted();
	}

	if ( Interface::global().equipmentAddressType() == Interface::AddressIsObjectName )
	{
		// Obtenir l'instanceNumber du device object
		return startSubAction(
			new ActionGetDeviceInstanceNumber(m_equipment),
			this, &ActionConnect::subActionGetDeviceInstanceNumberCompleted
			);
	}
	else
	{
		setInstanceNumber(deviceAddress);

		std::string ipAndPort = m_equipment.ipAndPort();
		if (!ipAndPort.empty())
		{
			m_equipment.setDeviceObjectAddress( Address::makeFromIpAndPort( ipAndPort ) );

			// Lire la propriété ProtocolVersion
			return readProtocolVersion();
		}
		else
		{
			// Obtenir l'adresse du device object
			return startSubAction(
				new ActionGetDeviceObjectAddress(m_equipment),
				this, &ActionConnect::subActionGetDeviceObjectAddressCompleted
				);
		}
	}
}

Action::Result ActionConnect::processEvent(const EventRequestChannelSC& evnt)
{
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n Equipment(%s) on %s: processEvent EventRequestChannelSC")
		% m_equipment.id
		% m_equipment.layerStack()->id;

	m_equipment.stopTimer();

	std::string deviceAddress = m_equipment.id.getDeviceAddress(true);
	try
	{
		if (strcmp(evnt.data.c_str(), "DIRECT") == 0)
		{
			setInstanceNumber(deviceAddress);
			m_equipment.setDeviceObjectAddress(Address::makeFromVMAC(evnt.source));

			// Lire la propriété ProtocolVersion
			return readProtocolVersion();
		}
	}
	catch (Error& e)
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: %s") % m_equipment.id % m_equipment.layerStack()->id % e;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if (Interface::global().equipmentAddressType() == Interface::AddressIsObjectName)
	{
		// Obtenir l'instanceNumber du device object
		return startSubAction(
			new ActionGetDeviceInstanceNumber(m_equipment),
			this, &ActionConnect::subActionGetDeviceInstanceNumberCompleted
		);
	}
	else
	{
		setInstanceNumber(deviceAddress);	
		// Obtenir l'adresse du device object
		return startSubAction(
			new ActionGetDeviceObjectAddress(m_equipment),
			this, &ActionConnect::subActionGetDeviceObjectAddressCompleted
		);	
	}
}

void ActionConnect::setInstanceNumber(const std::string& deviceAddress)
{
	std::stringstream ss;
	ss << deviceAddress;

	if (Interface::global().equipmentAddressType() == Interface::AddressIsInstanceNumberHex ||
		Interface::global().equipmentAddressType() == Interface::AddressIsObjectIdentifierHex)
	{
		ss >> std::hex;
	}

	unsigned long instanceNumber;
	ss >> instanceNumber;
	if (!ss)
		throw ErrorBadInstanceNumberAddress("Error: bad instance number in address: %s") % deviceAddress;

	if (Interface::global().equipmentAddressType() == Interface::AddressIsObjectIdentifierHex ||
		Interface::global().equipmentAddressType() == Interface::AddressIsObjectIdentifierDec)
	{
		BACnetObjectIdentifierTag objectIdentifier(instanceNumber);
		if (objectIdentifier.getObjectType() != ASN::BACnetObjectType::Device)
			throw ErrorBadInstanceNumberAddress("Error: bad object type in address: %s") % deviceAddress;

		instanceNumber = objectIdentifier.getInstanceNumber();
	}

	m_equipment.setInstanceNumber(instanceNumber);
}

Action::Result ActionConnect::subActionGetDirectUrlCompleted(Result subActionResult, ActionGetDirectUrl& subAction)
{
	if (subActionResult == Failed)
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	try
	{
		ChannelSC::Ptr channelSC = Interface::global().findOrCreateChannelSc(
			m_equipment.id.equipmentAddress,
			m_equipment.urlEndpointAddressP(),
			m_equipment.urlEndpointAddressF());

		if (!channelSC->connected())
		{
			channelSC->webSocketConnect(m_equipment.id.equipmentAddress, false);
			// Attendre que l'équipement réponde
			m_equipment.startTimer(Interface::global().serverDeviceObject.apduTimeout());		
			return StillActive;
		}
	}
	catch (Error& e)
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n %s") % e;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	// Lire la propriété ProtocolVersion
	return readProtocolVersion();
}

Action::Result ActionConnect::subActionGetDeviceInstanceNumberCompleted(Result subActionResult, ActionGetDeviceInstanceNumber & subAction)
{
	if ( subActionResult == Failed )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	// Lire la propriété ProtocolVersion
	return readProtocolVersion();
}

Action::Result ActionConnect::subActionGetDeviceObjectAddressCompleted(Result subActionResult, ActionGetDeviceObjectAddress & subAction)
{
	if ( subActionResult == Failed )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if (m_equipment.addressResolution())
	{
		return startSubAction(
			new ActionGetDirectUrl(m_equipment),
			this, &ActionConnect::subActionGetDirectUrlCompleted
		);
	}

	// Lire la propriété ProtocolVersion
	return readProtocolVersion();
}

Action::Result ActionConnect::readProtocolVersion()
{
	// Lire la propriété ProtocolVersion
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::ProtocolVersion;

	return startSubAction(
		new ActionReadPropertyUnsigned(m_equipment, objectIdentifier, propertyIdentifier),
		this, &ActionConnect::subActionReadProtocolVersionCompleted
		);
}

Action::Result ActionConnect::subActionReadProtocolVersionCompleted(Result subActionResult, ActionReadPropertyUnsigned & subAction)
{
	if ( subAction.status() != DEVIO_OK )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	ProtocolVersion protocolVersion = m_equipment.protocolVersion();
	protocolVersion.version = subAction.value();
	m_equipment.setProtocolVersion( protocolVersion );

	// Lire la propriété ProtocolRevision
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::ProtocolRevision;

	return startSubAction(
		new ActionReadPropertyUnsigned(m_equipment, objectIdentifier, propertyIdentifier),
		this, &ActionConnect::subActionReadProtocolRevisionCompleted
		);
}

Action::Result ActionConnect::subActionReadProtocolRevisionCompleted(Result subActionResult, ActionReadPropertyUnsigned & subAction)
{
	if ( subAction.status() == DEVIO_OK )
	{
		ProtocolVersion protocolVersion = m_equipment.protocolVersion();
		protocolVersion.revision = subAction.value();
		m_equipment.setProtocolVersion( protocolVersion );
	}
	else if ( subAction.status() == DEVIO_NOT_FOUND && m_equipment.protocolVersion().version == 1 )
	{
		LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Ignoring missing optional ProtocolRevision property")
			% m_equipment.id
			% m_equipment.layerStack()->id;
	}
	else
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if ( m_equipment.vendorIdentifier() == 0xFFFF )
	{
		// Lire la propriété VendorIdentifier
		BACnetObjectIdentifierTag objectIdentifier;
		objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

		ASN::BACnetPropertyIdentifier propertyIdentifier;
		propertyIdentifier = ASN::BACnetPropertyIdentifier::VendorIdentifier;

		return startSubAction(
			new ActionReadPropertyUnsigned(m_equipment, objectIdentifier, propertyIdentifier),
			this, &ActionConnect::subActionReadVendorIdentifierCompleted
			);
	}
	else
	{
		// Lire la propriété MaxApduLengthAccepted
		return readMaxApduLengthAccepted();
	}
}

Action::Result ActionConnect::subActionReadVendorIdentifierCompleted(Result subActionResult, ActionReadPropertyUnsigned & subAction)
{
	if ( subAction.status() == DEVIO_OK )
	{
		m_equipment.setVendorIdentifier( subAction.value() );
	}
	else if ( subAction.status() == DEVIO_NOT_FOUND )
	{
		LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Ignoring missing optional VendorIdentifier property")
			% m_equipment.id
			% m_equipment.layerStack()->id;
	}
	else
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	// Lire la propriété MaxApduLengthAccepted
	return readMaxApduLengthAccepted();
}

Action::Result ActionConnect::readMaxApduLengthAccepted()
{
	// Lire la propriété MaxApduLengthAccepted
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::MaxApduLengthAccepted;

	return startSubAction(
		new ActionReadPropertyUnsigned(m_equipment, objectIdentifier, propertyIdentifier),
		this, &ActionConnect::subActionReadMaxApduLengthAcceptedCompleted
		);
}

Action::Result ActionConnect::subActionReadMaxApduLengthAcceptedCompleted(Result subActionResult, ActionReadPropertyUnsigned & subAction)
{
	if ( subAction.status() != DEVIO_OK )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	unsigned long maxApduLengthAccepted = subAction.value();
	if (maxApduLengthAccepted > 0xFFFF)
		maxApduLengthAccepted = 0xFFFF;
	m_equipment.setMaxApduLengthAccepted( static_cast<unsigned short>(maxApduLengthAccepted) );

	// Lire la propriété SegmentationSupported
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::SegmentationSupported;

	return startSubAction(
		new ActionReadPropertyBACnetSegmentation(m_equipment, objectIdentifier, propertyIdentifier),
		this, &ActionConnect::subActionReadSegmentationSupportedCompleted
		);
}

Action::Result ActionConnect::subActionReadSegmentationSupportedCompleted(Result subActionResult, ActionReadPropertyBACnetSegmentation & subAction)
{
	if ( subAction.status() != DEVIO_OK )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if ( subAction.value() == ASN::BACnetSegmentation::NoSegmentation )
	{
		return setEquipmentClock();
	}

	// Lire la propriété MaxSegmentsAccepted
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::MaxSegmentsAccepted;

	return startSubAction(
		new ActionReadPropertyUnsigned(m_equipment, objectIdentifier, propertyIdentifier),
		this, &ActionConnect::subActionReadMaxSegmentsAcceptedCompleted
		);
}

Action::Result ActionConnect::subActionReadMaxSegmentsAcceptedCompleted(Result subActionResult, ActionReadPropertyUnsigned & subAction)
{
	if ( subAction.status() != DEVIO_OK )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	m_equipment.setMaxSegmentsAccepted( subAction.value() );

	return setEquipmentClock();
}

Action::Result ActionConnect::setEquipmentClock()
{
	if ( Interface::global().maxClockDifference() == 0 )
	{
		return connectCompleted();
	}

	// Lire les propriétés LocalDate et LocalTime
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

	ActionReadPropertyMultiple::Ptr readAction( new ActionReadPropertyMultiple(m_equipment) );
	createReadTimePropertiesAction(readAction, objectIdentifier);

	return startSubAction(
		readAction,
		this, &ActionConnect::subActionReadTimePropertiesCompleted
		);
}

void ActionConnect::createReadTimePropertiesAction(ActionReadPropertyMultiple::Ptr readAction, const BACnetObjectIdentifierTag & objectIdentifier)
{
	// Fonction isolée pour contourner un crash du compilateur

	(*readAction)[objectIdentifier].add(localDate, localDateStatus, ASN::BACnetPropertyIdentifier::LocalDate);
	(*readAction)[objectIdentifier].add(localTime, localTimeStatus, ASN::BACnetPropertyIdentifier::LocalTime);
}

Action::Result ActionConnect::subActionReadTimePropertiesCompleted(Result subActionResult, ActionReadPropertyMultiple & subAction)
{
	if ( subAction.status() == DEVIO_OK && localDateStatus == DEVIO_OK && localTimeStatus == DEVIO_OK )
	{
		ASN::BACnetDateTime localDateTime;
		localDateTime.date = localDate;
		localDateTime.time = localTime;

		_DEVIO_TIME devioDateTime;

		if ( localTimeToDevioTime(localDateTime, devioDateTime) == DEVIO_OK )
		{
			time_t now = time(0);
			unsigned long difference = abs(devioDateTime.ulTimeT - now);

			if ( difference <= Interface::global().maxClockDifference() )
			{
				LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Clock on time")
					% m_equipment.id
					% m_equipment.layerStack()->id;

				return connectCompleted();
			}
			else
			{
				// Mettre l'équipement à l'heure
				devioDateTime.ulTimeT = now;
				devioDateTime.usMs = 0;

				if ( devioTimeToLocalTime(devioDateTime, localDateTime) == DEVIO_OK )
				{
					ASN::TimeSynchronizationRequest timeSynchronizationRequest;
					timeSynchronizationRequest.time = localDateTime;

					LoggerBACnet(DEVIO_SCR_GREEN, "\n Equipment(%s) on %s: Sending %s")
						% m_equipment.id
						% m_equipment.layerStack()->id
						% timeSynchronizationRequest;

					m_equipment.layerStack()->applicationLayer().UNCONF_SERV_request(
						m_equipment.deviceObjectAddress(),
						ASN::BACnetUnconfirmedServiceChoice::TimeSynchronization,
						timeSynchronizationRequest.encode(),
						NetworkLayer::Normal );

					return connectCompleted();
				}
			}
		}
	}

	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Skipping setting equipment clock")
		% m_equipment.id
		% m_equipment.layerStack()->id;

	return connectCompleted();
}

Action::Result ActionConnect::connectCompleted()
{
	// Indiquer que l'équipement est connecté
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	m_equipment.setConnected(true);
	return Completed;
}

Action::Result ActionConnect::processEvent(const EventTimerEquipment& event)
{
	// Fin de l'action sans réponse
	LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: No answer")
		% m_equipment.id
		% m_equipment.layerStack()->id;

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
}

// class ActionGetDeviceInfoByBroadcast
ActionGetDeviceInfoByBroadcast::ActionGetDeviceInfoByBroadcast(Equipment & equipment)
	: Action( equipment )
	, deviceAddress( equipment.id.getDeviceAddress(m_equipment.urlEndpointAddressP().urlEndpoint.empty() ? false : true) )
{
}

void ActionGetDeviceInfoByBroadcast::clean()
{
	Action::clean();

	m_equipment.setTargetOfUnconfServIndication(false);
	m_equipment.stopTimer();
}

Action::Result ActionGetDeviceInfoByBroadcast::processEvent(const EventTimerEquipment & event)
{
	// Fin de l'action sans réponse
	LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: No answer from device object \"%s\"")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% deviceAddress;

	m_equipment.setTargetOfUnconfServIndication(false);
	return Failed;
}


// class ActionGetDeviceInstanceNumber
ActionGetDeviceInstanceNumber::ActionGetDeviceInstanceNumber(Equipment & equipment)
	: ActionGetDeviceInfoByBroadcast( equipment )
{
}

std::string ActionGetDeviceInstanceNumber::traceName() const
{
	std::ostringstream oss;
	oss << "getting device object instanceNumber of \"" << deviceAddress << "\"";
	return oss.str();
}

Action::Result ActionGetDeviceInstanceNumber::start()
{
	Address address;
	address.setNet( Address::broadcast );

	ASN::WhoHasRequest whoHasRequest;
	whoHasRequest.object.objectName.setAnsiX34( deviceAddress );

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

Action::Result ActionGetDeviceInstanceNumber::processEvent(const EventUnconfServIndication & event)
{
	try
	{
		if ( event.serviceChoice == ASN::BACnetUnconfirmedServiceChoice::IHave )
		{
			ASN::IHaveRequest iHaveRequest;
			iHaveRequest.decode( event.serviceRequest );

			if ( iHaveRequest.objectName.asIso88591() == deviceAddress )
			{
				if ( iHaveRequest.objectIdentifier.getObjectType() != ASN::BACnetObjectType::Device )
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Object \"%s\" is not a device object")
						% m_equipment.id
						% m_equipment.layerStack()->id
						% deviceAddress;

					m_equipment.setTargetOfUnconfServIndication(false);
					m_equipment.stopTimer();
					return Failed;
				}

				m_equipment.setDeviceObjectAddress( event.source );
				m_equipment.setInstanceNumber( iHaveRequest.objectIdentifier.getInstanceNumber() );

				LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Device object instanceNumber of \"%s\" is 0x%X at %s")
					% m_equipment.id
					% m_equipment.layerStack()->id
					% deviceAddress
					% m_equipment.instanceNumber()
					% m_equipment.deviceObjectAddress();

				m_equipment.setTargetOfUnconfServIndication(false);
				m_equipment.stopTimer();
				return Completed;
			}
		}
	}
	catch ( Error & e )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s) on %s\n %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% e;
	}

	// Attendre que l'équipement réponde
	return StillActive;
}


// class ActionGetDeviceObjectAddress
ActionGetDeviceObjectAddress::ActionGetDeviceObjectAddress(Equipment & equipment)
	: ActionGetDeviceInfoByBroadcast( equipment )
{
}

std::string ActionGetDeviceObjectAddress::traceName() const
{
	std::ostringstream oss;
	oss << "getting device object address of \"" << deviceAddress << "\"";
	return oss.str();
}

Action::Result ActionGetDeviceObjectAddress::start()
{
	Address address;
	address.setNet( Address::broadcast );

	ASN::WhoIsRequest whoIsRequest;
	whoIsRequest.deviceInstanceRangeLowLimit = m_equipment.instanceNumber();
	whoIsRequest.deviceInstanceRangeHighLimit = m_equipment.instanceNumber();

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

	// Attendre que l'équipement réponde
	m_equipment.startTimer( Interface::global().serverDeviceObject.apduTimeout() );
	return StillActive;
}

Action::Result ActionGetDeviceObjectAddress::processEvent(const EventUnconfServIndication & event)
{
	try
	{
		if ( event.serviceChoice == ASN::BACnetUnconfirmedServiceChoice::IAm )
		{
			ASN::IAmRequest iAmRequest;
			iAmRequest.decode( event.serviceRequest );

			if ( iAmRequest.iAmDeviceIdentifier.getInstanceNumber() == m_equipment.instanceNumber() )
			{
				m_equipment.setDeviceObjectAddress( event.source );
				m_equipment.setVendorIdentifier( iAmRequest.vendorID );

				LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: Device object \"%s\" is at %s")
					% m_equipment.id
					% m_equipment.layerStack()->id
					% deviceAddress
					% m_equipment.deviceObjectAddress();

				m_equipment.setTargetOfUnconfServIndication(false);
				m_equipment.stopTimer();
				return Completed;
			}
		}
	}
	catch ( Error & e )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s) on %s\n %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% e;
	}

	// Attendre que l'équipement réponde
	return StillActive;
}

// class ActionGetDirectUrl
ActionGetDirectUrl::ActionGetDirectUrl(Equipment& equipment)
	: Action(equipment)
	, deviceObjectAddress(equipment.deviceObjectAddress())
{
}

void ActionGetDirectUrl::clean()
{
	Action::clean();

	m_equipment.stopTimer();
}

std::string ActionGetDirectUrl::traceName() const
{
	std::ostringstream oss;
	oss << "getting direct url of \"" << Address::adrToText(deviceObjectAddress.adr) << "\"";
	return oss.str();
}

Action::Result ActionGetDirectUrl::start()
{
	// Lire la liste des urls Websocket - Direct connect
	ChannelSC::Ptr channelSC = Interface::global().findChannelSc(m_equipment.urlEndpointAddressP().urlEndpoint);
	if (!channelSC->bacnetSCAddressResolution(m_equipment.id.equipmentAddress, deviceObjectAddress.adr))
		return Failed;

	// Attendre que l'équipement réponde
	m_equipment.startTimer(Interface::global().serverDeviceObject.apduTimeout());
	return StillActive;
}

Action::Result ActionGetDirectUrl::processEvent(const EventTimerEquipment& event)
{
	// Fin de l'action sans réponse
	LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: No answer from device \"%s\"")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% Address::adrToText(deviceObjectAddress.adr);

	return Failed;
}

Action::Result ActionGetDirectUrl::processEvent(const EventRequestChannelSC& event)
{
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n Equipment(%s) on %s: processEvent EventRequestChannelSC")
		% m_equipment.id
		% m_equipment.layerStack()->id;

	m_equipment.stopTimer();
	// Fermer la connexion sécurisée HUB
	ChannelSC::Ptr channelSC = Interface::global().findChannelSc(m_equipment.urlEndpointAddressP().urlEndpoint);
	channelSC->bacnetSecureEquipments.erase(m_equipment.id.equipmentAddress);
	if (channelSC->bacnetSecureEquipments.empty())
	{
		if(channelSC->connected()) channelSC->websocketClose();
		Interface::global().eraseChannelSc(m_equipment.urlEndpointAddressP().urlEndpoint);
	}


	if (event.data.empty())
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: No WebSocket URIs found for BACnet/SC direct connections")
			% m_equipment.id
			% m_equipment.layerStack()->id;
		return Failed;
	}

	std::vector<unsigned char> directUrls;
	directUrls.insert(directUrls.begin(), event.data.begin(), event.data.end());
	std::string urls(directUrls.begin(), directUrls.end());
	LoggerDevIO(DEVIO_SCR_GREEN, "\n Equipment(%s) on %s: WebSocket URIs for BACnet/SC direct connections \n %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% urls;

	Address address;
	m_equipment.setUrlEndpointAddressP(address);
	m_equipment.setUrlEndpointAddressF(address);

	std::string spaceDelimiter = " ";
	const boost::regex urlEndpointFilter("((\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+))(?::(?:([0-9][0-9]+)|0[xX]([0-9A-Fa-f]+)))?(\\/.*)?");
	boost::smatch what;

	while(!urls.empty())
	{
		std::string directUrlEndpoint;
		std::size_t pos = urls.find(spaceDelimiter);
		if (pos != std::string::npos)
		{
			directUrlEndpoint = urls.substr(0, pos);
			directUrlEndpoint.erase(0, 6);
			urls.erase(0, pos + spaceDelimiter.length());
		}	
		else
		{
			directUrlEndpoint = urls;
			directUrlEndpoint.erase(0, 6);
			urls.clear();
		}

		if (!boost::regex_match(directUrlEndpoint, what, urlEndpointFilter)) 
			continue;

		// URL Endpoint
		m_equipment.setUrlEndpointAddressP(Address::makeFromUrlEndpoint(
			directUrlEndpoint,
			m_equipment.certName(),
			m_equipment.currentUser(),
			m_equipment.acceptUntrusted()));
		break;
	}

	LayerStackId layerStackId(std::string(), m_equipment.urlEndpointAddressP().urlEndpoint);
	LayerStack::Ptr layerStack = Interface::global().layerStacks.findOrCreate(layerStackId);
	m_equipment.resetLayerStack(layerStack);
	return Completed;
}
} }
