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
   #pragma warning( disable : 4786 4275 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/ServerDeviceObject.h"
#include "BACnetIE/ApplicationLayer.h"
#include "BACnetIE/EventConfServIndication.h"
#include "BACnetIE/EventUnconfServIndication.h"
#include "BACnetIE/DataDevIO.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


void sendError(
	LayerStack::Ptr layerStack,
	const ApplicationLayerTsm::Id & tsmId,
	ASN::BACnetConfirmedServiceChoice::ValueType errorChoice,
	ASN::Error::ErrorClass errorClass,
	ASN::Error::ErrorCode errorCode )
{
	ASN::Error error;
	error.errorClass = errorClass;
	error.errorCode = errorCode;

	LoggerBACnet(DEVIO_SCR_RED, "\n ServerDeviceObject: Sending %s")
		% error;

	layerStack->applicationLayer().CONF_SERV_response( tsmId, errorChoice, error.encode() );
}


// class ServerDeviceObject

const BACnetObjectIdentifierTag ServerDeviceObject::localDeviceObjectIdentifier(ASN::BACnetObjectType::Device, 0x3FFFFF);
const unsigned long ServerDeviceObject::minApduTimeoutParam = 10000;
const unsigned long ServerDeviceObject::minApduSegmentTimeoutParam = 2000;

ServerDeviceObject::ServerDeviceObject()
	: maxApduLengthAccepted( BACnetConfirmedRequestPdu::UpToIso8802_3Frame )
	, maxSegmentsAccepted( BACnetConfirmedRequestPdu::NbSegmentsAcceptedGreaterThan64 )
	, m_apduTimeoutParam( minApduTimeoutParam )
	, m_apduSegmentTimeoutParam( minApduSegmentTimeoutParam )
	, m_numberOfApduRetriesParam( 3 )
{
	_DEVIO_VERSION sDevIOVersion;
	DevIOGetVersion( &sDevIOVersion );

	m_objectType = ASN::BACnetObjectType::Device;
	m_systemStatus = ASN::BACnetDeviceStatus::Operational;
	m_vendorName.setAnsiX34( "TECHNILOG" );
	m_vendorIdentifier = 253;
	m_modelName.setAnsiX34( PRODUCT_NAME );
	m_firmwareRevision.setAnsiX34( Interface::szVersion );
	m_applicationSoftwareVersion.setAnsiX34( DevIO::kit::FormatedString("V%u.%02u Pack[%s]")
		% sDevIOVersion.usVersion
		% sDevIOVersion.usRevision
		% sDevIOVersion.achPackNumber );
	m_protocolVersion = 1;
	m_protocolRevision = 4;
	m_protocolServicesSupported[ ASN::BACnetServicesSupported::ConfirmedEventNotification ] = true;
	m_protocolServicesSupported[ ASN::BACnetServicesSupported::ReadProperty ] = true;
	m_protocolServicesSupported[ ASN::BACnetServicesSupported::ReadPropertyMultiple ] = true;
	m_protocolServicesSupported[ ASN::BACnetServicesSupported::UnconfirmedEventNotification ] = true;
	m_protocolServicesSupported[ ASN::BACnetServicesSupported::WhoHas ] = true;
	m_protocolServicesSupported[ ASN::BACnetServicesSupported::WhoIs ] = true;
	m_protocolObjectTypesSupported[ ASN::BACnetObjectTypesSupported::Device ] = true;
	m_objectList.push_back( m_objectIdentifier );
	m_maxApduLengthAccepted = BACnetConfirmedRequestPdu::maxTransmittableLength( maxApduLengthAccepted );
	m_segmentationSupported = ASN::BACnetSegmentation::SegmentedBoth;
	m_maxSegmentsAccepted = BACnetConfirmedRequestPdu::maxTransmittableSegments( maxSegmentsAccepted );
	m_apduSegmentTimeout = m_apduSegmentTimeoutParam;
	m_apduTimeout = m_apduTimeoutParam;
	m_numberOfApduRetries = static_cast<unsigned long>(m_numberOfApduRetriesParam);
	m_deviceAddressBinding = EmptyValue; // TODO: remplir m_deviceAddressBinding
	m_databaseRevision = 0;

	servePropertyScalar( ASN::BACnetPropertyIdentifier::ObjectIdentifier,				m_objectIdentifier );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::ObjectName,						m_objectName );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::ObjectType,						m_objectType );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::SystemStatus,					m_systemStatus );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::VendorName,						m_vendorName );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::VendorIdentifier,				m_vendorIdentifier );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::ModelName,						m_modelName );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::FirmwareRevision,				m_firmwareRevision );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::ApplicationSoftwareVersion,		m_applicationSoftwareVersion );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::ProtocolVersion,				m_protocolVersion );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::ProtocolRevision,				m_protocolRevision );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::ProtocolServicesSupported,		m_protocolServicesSupported );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::ProtocolObjectTypesSupported,	m_protocolObjectTypesSupported );
	servePropertyArray(  ASN::BACnetPropertyIdentifier::ObjectList,						m_objectList );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::MaxApduLengthAccepted,			m_maxApduLengthAccepted );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::SegmentationSupported,			m_segmentationSupported );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::MaxSegmentsAccepted,			m_maxSegmentsAccepted );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::ApduSegmentTimeout,				m_apduSegmentTimeout );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::ApduTimeout,					m_apduTimeout );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::NumberOfApduRetries,			m_numberOfApduRetries );
	servePropertyArray(  ASN::BACnetPropertyIdentifier::DeviceAddressBinding,			m_deviceAddressBinding );
	servePropertyScalar( ASN::BACnetPropertyIdentifier::DatabaseRevision,				m_databaseRevision );
}

void ServerDeviceObject::setIdentity(unsigned long objectInstanceNumber, const std::string & objectName)
{
	m_objectList.remove( m_objectIdentifier );

	m_objectIdentifier.setValue(ASN::BACnetObjectType::Device, objectInstanceNumber);
	m_objectName.setIso88591( objectName );
	
	m_objectList.push_back( m_objectIdentifier );
	m_databaseRevision = m_databaseRevision + 1;
}

void ServerDeviceObject::setApduParameters(unsigned long newApduTimeout, unsigned long newApduSegmentTimeout, unsigned char newNumberOfApduRetries)
{
	m_apduTimeoutParam = newApduTimeout;
	if (m_apduTimeoutParam < minApduTimeoutParam)
		m_apduTimeoutParam = minApduTimeoutParam;
	m_apduTimeout = m_apduTimeoutParam;

	m_apduSegmentTimeoutParam = newApduSegmentTimeout;
	if (m_apduSegmentTimeoutParam < minApduSegmentTimeoutParam)
		m_apduSegmentTimeoutParam = minApduSegmentTimeoutParam;
	m_apduSegmentTimeout = m_apduSegmentTimeoutParam;

	m_numberOfApduRetriesParam = newNumberOfApduRetries;
	m_numberOfApduRetries = static_cast<unsigned long>(m_numberOfApduRetriesParam);

	m_databaseRevision = m_databaseRevision + 1;
}

void ServerDeviceObject::processEvent(const EventConfServIndication & event)
{
	switch ( event.serviceChoice )
	{
		case ASN::BACnetConfirmedServiceChoice::ConfirmedEventNotification:
		{
			confirmedEventNotification( event );
			break;
		}

		case ASN::BACnetConfirmedServiceChoice::ReadProperty:
		{
			readProperty( event );
			break;
		}

		case ASN::BACnetConfirmedServiceChoice::ReadPropertyMultiple:
		{
			readPropertyMultiple( event );
			break;
		}
	}
}

void ServerDeviceObject::processEvent(const EventUnconfServIndication & event)
{
	switch ( event.serviceChoice )
	{
		case ASN::BACnetUnconfirmedServiceChoice::UnconfirmedEventNotification:
		{
			unconfirmedEventNotification(event);
			break;
		}

		case ASN::BACnetUnconfirmedServiceChoice::WhoIs:
		{
			whoIs( event );
			break;
		}

		case ASN::BACnetUnconfirmedServiceChoice::WhoHas:
		{
			whoHas( event );
			break;
		}
	}
}

void ServerDeviceObject::confirmedEventNotification(const EventConfServIndication & event)
{
	LayerStack::Ptr layerStack = Interface::global().layerStacks.find( event.layerStackId );
	if ( !layerStack.get() )
		return;

	ASN::ConfirmedEventNotificationRequest confirmedEventNotificationRequest;

	try
	{
		confirmedEventNotificationRequest.decode( event.serviceRequest );
	}
	catch ( Error & )
	{
		layerStack->applicationLayer().REJECT_request( event.tsmId, ASN::BACnetRejectReason::InvalidTag );
		throw;
	}

	try
	{
		eventNotification(
			layerStack,
			confirmedEventNotificationRequest.initiatingDeviceIdentifier,
			confirmedEventNotificationRequest.eventObjectIdentifier,
			confirmedEventNotificationRequest.timeStamp,
			confirmedEventNotificationRequest.notifyType,
			confirmedEventNotificationRequest.toState
			);

		LoggerBACnet(DEVIO_SCR_GREEN, "\n ServerDeviceObject: Sending simple ack");

		layerStack->applicationLayer().CONF_SERV_response(
			event.tsmId,
			ASN::BACnetConfirmedServiceChoice::ConfirmedEventNotification );
	}
	catch ( Error & )
	{
		sendError( layerStack, event.tsmId,
			ASN::BACnetConfirmedServiceChoice::ConfirmedEventNotification,
			ASN::Error::ErrorClass::Services,
			ASN::Error::ErrorCode::Other );
		throw;
	}
}

void ServerDeviceObject::readProperty(const EventConfServIndication & event)
{
	LayerStack::Ptr layerStack = Interface::global().layerStacks.find( event.layerStackId );
	if ( !layerStack.get() )
		return;

	ASN::ReadPropertyRequest readPropertyRequest;

	try
	{
		readPropertyRequest.decode( event.serviceRequest );
	}
	catch ( Error & )
	{
		layerStack->applicationLayer().REJECT_request( event.tsmId, ASN::BACnetRejectReason::InvalidTag );
		throw;
	}

	try
	{
		if (readPropertyRequest.objectIdentifier != m_objectIdentifier &&
			readPropertyRequest.objectIdentifier != localDeviceObjectIdentifier)
		{
			ASN::Error error;
			error.errorClass = ASN::Error::ErrorClass::Object;
			error.errorCode = ASN::Error::ErrorCode::UnknownObject;
			throw error;
		}
		else
		{
			ServerProperties::const_iterator propertyIt = m_serverProperties.find( readPropertyRequest.propertyIdentifier );
			if ( propertyIt == m_serverProperties.end() )
			{
				ASN::Error error;
				error.errorClass = ASN::Error::ErrorClass::Property;
				error.errorCode = ASN::Error::ErrorCode::UnknownProperty;
				throw error;
			}
			else
			{
				ASN::ReadPropertyAck readPropertyAck;

				readPropertyAck.propertyValue = propertyIt->second->getValue( readPropertyRequest.propertyArrayIndex );

				readPropertyAck.objectIdentifier = readPropertyRequest.objectIdentifier;
				readPropertyAck.propertyIdentifier = readPropertyRequest.propertyIdentifier;
				readPropertyAck.propertyArrayIndex = readPropertyRequest.propertyArrayIndex;

				LoggerBACnet(DEVIO_SCR_GREEN, "\n ServerDeviceObject: Sending %s")
					% readPropertyAck;

				layerStack->applicationLayer().CONF_SERV_response(
					event.tsmId,
					ASN::BACnetConfirmedServiceChoice::ReadProperty,
					readPropertyAck.encode(),
					Interface::global().proposedWindowSize(),
					event.segmentedResponseAccepted,
					BACnetConfirmedRequestPdu::maxTransmittableLength(event.maxApduLengthAccepted),
					BACnetConfirmedRequestPdu::maxTransmittableSegments(event.maxSegmentsAccepted) );
			}
		}
	}
	catch ( const ASN::Error & error )
	{
		sendError( layerStack, event.tsmId,
			ASN::BACnetConfirmedServiceChoice::ReadProperty,
			error.errorClass,
			error.errorCode );
	}
	catch ( Error & )
	{
		sendError( layerStack, event.tsmId,
			ASN::BACnetConfirmedServiceChoice::ReadProperty,
			ASN::Error::ErrorClass::Services,
			ASN::Error::ErrorCode::Other );
		throw;
	}
}

void ServerDeviceObject::readPropertyMultiple(const EventConfServIndication & event)
{
	LayerStack::Ptr layerStack = Interface::global().layerStacks.find( event.layerStackId );
	if ( !layerStack.get() )
		return;

	ASN::ReadPropertyMultipleRequest readPropertyMultipleRequest;

	try
	{
		readPropertyMultipleRequest.decode( event.serviceRequest );
	}
	catch ( Error & )
	{
		layerStack->applicationLayer().REJECT_request( event.tsmId, ASN::BACnetRejectReason::InvalidTag );
		throw;
	}

	try
	{
		ASN::ReadPropertyMultipleAck readPropertyMultipleAck;

		for (	ASN::ReadPropertyMultipleRequest::ListOfReadAccessSpecs::const_iterator readAccessSpecsIt = readPropertyMultipleRequest.listOfReadAccessSpecs.begin();
				readAccessSpecsIt != readPropertyMultipleRequest.listOfReadAccessSpecs.end();
				++readAccessSpecsIt )
		{
			ASN::ReadAccessResult readAccessResult;
			readAccessResult.objectIdentifier = readAccessSpecsIt->objectIdentifier;

			if (readAccessSpecsIt->objectIdentifier != m_objectIdentifier &&
				readAccessSpecsIt->objectIdentifier != localDeviceObjectIdentifier)
			{
				for (	ASN::ReadAccessSpecification::ListOfPropertyReferences::const_iterator propertyReferencesIt = readAccessSpecsIt->listOfPropertyReferences.begin();
						propertyReferencesIt != readAccessSpecsIt->listOfPropertyReferences.end();
						++propertyReferencesIt )
				{
					ASN::ReadAccessResult::Result result;
					result.propertyIdentifier = propertyReferencesIt->propertyIdentifier;
					result.propertyArrayIndex = propertyReferencesIt->propertyArrayIndex;
					result.readResult.propertyAccessError.errorClass = ASN::Error::ErrorClass::Object;
					result.readResult.propertyAccessError.errorCode = ASN::Error::ErrorCode::UnknownObject;
					readAccessResult.listOfResults.push_back( result );
				}
			}
			else
			{
				for (	ASN::ReadAccessSpecification::ListOfPropertyReferences::const_iterator propertyReferencesIt = readAccessSpecsIt->listOfPropertyReferences.begin();
						propertyReferencesIt != readAccessSpecsIt->listOfPropertyReferences.end();
						++propertyReferencesIt )
				{
					switch ( propertyReferencesIt->propertyIdentifier )
					{
						case ASN::BACnetPropertyIdentifier::All:
						{
							readAllProperty( readAccessResult, propertyReferencesIt->propertyArrayIndex, 0 );
							break;
						}

						case ASN::BACnetPropertyIdentifier::Optional:
						{
							OptionMode optionMode = Optional;
							readAllProperty( readAccessResult, propertyReferencesIt->propertyArrayIndex, & optionMode );
							break;
						}

						case ASN::BACnetPropertyIdentifier::Required:
						{
							OptionMode optionMode = Required;
							readAllProperty( readAccessResult, propertyReferencesIt->propertyArrayIndex, & optionMode );
							break;
						}

						default:
						{
							ASN::ReadAccessResult::Result result;
							result.propertyIdentifier = propertyReferencesIt->propertyIdentifier;
							result.propertyArrayIndex = propertyReferencesIt->propertyArrayIndex;

							ServerProperties::const_iterator propertyIt = m_serverProperties.find( propertyReferencesIt->propertyIdentifier );
							if ( propertyIt == m_serverProperties.end() )
							{
								result.readResult.propertyAccessError.errorClass = ASN::Error::ErrorClass::Property;
								result.readResult.propertyAccessError.errorCode = ASN::Error::ErrorCode::UnknownProperty;
							}
							else
							{
								try
								{
									result.readResult.propertyValue = propertyIt->second->getValue( propertyReferencesIt->propertyArrayIndex );
								}
								catch ( const ASN::Error & error )
								{
									result.readResult.propertyAccessError = error;
								}
							}

							readAccessResult.listOfResults.push_back( result );
						}
					}
				}
			}

			readPropertyMultipleAck.listOfReadAccessResults.push_back( readAccessResult );
		}

		if ( !readPropertyMultipleAck.listOfReadAccessResults.hasValue() )
			readPropertyMultipleAck.listOfReadAccessResults = EmptyValue;

		LoggerBACnet(DEVIO_SCR_GREEN, "\n ServerDeviceObject: Sending %s")
			% readPropertyMultipleAck;

		layerStack->applicationLayer().CONF_SERV_response(
			event.tsmId,
			ASN::BACnetConfirmedServiceChoice::ReadPropertyMultiple,
			readPropertyMultipleAck.encode(),
			Interface::global().proposedWindowSize(),
			event.segmentedResponseAccepted,
			BACnetConfirmedRequestPdu::maxTransmittableLength(event.maxApduLengthAccepted),
			BACnetConfirmedRequestPdu::maxTransmittableSegments(event.maxSegmentsAccepted) );
	}
	catch ( Error & )
	{
		sendError( layerStack, event.tsmId,
			ASN::BACnetConfirmedServiceChoice::ReadPropertyMultiple,
			ASN::Error::ErrorClass::Services,
			ASN::Error::ErrorCode::Other );
		throw;
	}
}

void ServerDeviceObject::readAllProperty(ASN::ReadAccessResult & readAccessResult, const UnsignedIntegerTag & propertyArrayIndex, const OptionMode * optionMode)
{
	for ( ServerProperties::const_iterator propertyIt = m_serverProperties.begin(); propertyIt != m_serverProperties.end(); ++propertyIt )
	{
		if (!optionMode ||
			*optionMode == Optional && propertyIt->second->optional ||
			*optionMode == Required && !propertyIt->second->optional)
		{
			ASN::ReadAccessResult::Result result;
			result.propertyIdentifier = propertyIt->first;
			result.propertyArrayIndex = propertyArrayIndex;

			try
			{
				result.readResult.propertyValue = propertyIt->second->getValue( propertyArrayIndex );
			}
			catch ( const ASN::Error & error )
			{
				result.readResult.propertyAccessError = error;
			}

			readAccessResult.listOfResults.push_back( result );
		}
	}
}

void ServerDeviceObject::unconfirmedEventNotification(const EventUnconfServIndication & event)
{
	LayerStack::Ptr layerStack = Interface::global().layerStacks.find( event.layerStackId );
	if ( !layerStack.get() )
		return;

	ASN::UnconfirmedEventNotificationRequest unconfirmedEventNotificationRequest;
	unconfirmedEventNotificationRequest.decode( event.serviceRequest );

	eventNotification(
		layerStack,
		unconfirmedEventNotificationRequest.initiatingDeviceIdentifier,
		unconfirmedEventNotificationRequest.eventObjectIdentifier,
		unconfirmedEventNotificationRequest.timeStamp,
		unconfirmedEventNotificationRequest.notifyType,
		unconfirmedEventNotificationRequest.toState
		);
}

void ServerDeviceObject::whoIs(const EventUnconfServIndication & event)
{
	LayerStack::Ptr layerStack = Interface::global().layerStacks.find( event.layerStackId );
	if ( !layerStack.get() )
		return;

	ASN::WhoIsRequest whoIsRequest;
	whoIsRequest.decode( event.serviceRequest );

	if ( whoIsRequest.deviceInstanceRangeLowLimit.hasValue() && whoIsRequest.deviceInstanceRangeHighLimit.hasValue() )
	{
		if (m_objectIdentifier.getInstanceNumber() < whoIsRequest.deviceInstanceRangeLowLimit ||
			m_objectIdentifier.getInstanceNumber() > whoIsRequest.deviceInstanceRangeHighLimit)
		{
			return;
		}
	}

	Address address;
	address.setNet( Address::broadcast );

	ASN::IAmRequest iAmRequest;
	iAmRequest.iAmDeviceIdentifier = m_objectIdentifier;
	iAmRequest.maxAPDULengthAccepted = m_maxApduLengthAccepted;
	iAmRequest.segmentationSupported = m_segmentationSupported;
	iAmRequest.vendorID = m_vendorIdentifier;

	LoggerBACnet(DEVIO_SCR_GREEN, "\n ServerDeviceObject: Sending %s")
		% iAmRequest;

	layerStack->applicationLayer().UNCONF_SERV_request(
		address,
		ASN::BACnetUnconfirmedServiceChoice::IAm,
		iAmRequest.encode(),
		NetworkLayer::Normal );
}

void ServerDeviceObject::whoHas(const EventUnconfServIndication & event)
{
	LayerStack::Ptr layerStack = Interface::global().layerStacks.find( event.layerStackId );
	if ( !layerStack.get() )
		return;

	ASN::WhoHasRequest whoHasRequest;
	whoHasRequest.decode( event.serviceRequest );

	if ( whoHasRequest.limits.hasValue() )
	{
		if (m_objectIdentifier.getInstanceNumber() < whoHasRequest.limits.deviceInstanceRangeLowLimit ||
			m_objectIdentifier.getInstanceNumber() > whoHasRequest.limits.deviceInstanceRangeHighLimit)
		{
			return;
		}
	}

	if ( whoHasRequest.object.objectIdentifier.hasValue() )
	{
		if ( m_objectIdentifier != whoHasRequest.object.objectIdentifier )
			return;
	}
	else
	{
		if ( m_objectName.asIso88591() != whoHasRequest.object.objectName.asIso88591() )
			return;
	}

	Address address;
	address.setNet( Address::broadcast );

	ASN::IHaveRequest iHaveRequest;
	iHaveRequest.deviceIdentifier = m_objectIdentifier;
	iHaveRequest.objectIdentifier = m_objectIdentifier;
	iHaveRequest.objectName = m_objectName;

	LoggerBACnet(DEVIO_SCR_GREEN, "\n ServerDeviceObject: Sending %s")
		% iHaveRequest;

	layerStack->applicationLayer().UNCONF_SERV_request(
		address,
		ASN::BACnetUnconfirmedServiceChoice::IHave,
		iHaveRequest.encode(),
		NetworkLayer::Normal );
}

void ServerDeviceObject::eventNotification(
	LayerStack::Ptr layerStack,
	BACnetObjectIdentifierTag initiatingDeviceIdentifier,
	BACnetObjectIdentifierTag eventObjectIdentifier,
	ASN::BACnetTimeStamp timeStamp,
	ASN::BACnetNotifyType notifyType,
	ASN::BACnetEventState toState
	)
{
	// Determiner l'adresse de l'équipement
	if ( Interface::global().equipmentAddressType() == Interface::AddressIsObjectName )
		return;

	std::stringstream equipmentAddress;

	if ( layerStack->id != LayerStackId::Local  && layerStack->id.urlEndpoint().empty())
	{
		Address::writeAdrTo( equipmentAddress, layerStack->id.natAddress().substr(0, 4) );
		equipmentAddress << "/";
	}

	if (Interface::global().equipmentAddressType() == Interface::AddressIsInstanceNumberHex ||
		Interface::global().equipmentAddressType() == Interface::AddressIsObjectIdentifierHex)
	{
		equipmentAddress << std::hex << std::noshowbase << std::uppercase;
	}

	if (Interface::global().equipmentAddressType() == Interface::AddressIsObjectIdentifierHex ||
		Interface::global().equipmentAddressType() == Interface::AddressIsObjectIdentifierDec)
	{
		equipmentAddress << initiatingDeviceIdentifier.getCompositeValue();
	}
	else
	{
		equipmentAddress << initiatingDeviceIdentifier.getInstanceNumber();
	}

	// Determiner l'adresse de l'historique non sollicité
	std::string historicalAddress;
	switch ( notifyType )
	{
		case ASN::BACnetNotifyType::Alarm:
		{
			historicalAddress = UnsolicitedAlarmHistorical::alarmAddress;
			break;
		}

		case ASN::BACnetNotifyType::Event:
		{
			historicalAddress = UnsolicitedAlarmHistorical::eventAddress;
			break;
		}

		default:
			return;
	}

	if (!Interface::global().noUnsolAlarmCnx()) // Ne pas envoyer la demande de connexion non sollicitée
	{
		// Connexion non sollicitée
		EquipmentId equipmentId(equipmentAddress.str());
		EquipmentAutoErasePtr equipment = Interface::global().equipments.find(equipmentId);
		if (!equipment || Interface::global().forceUnsolAlarmCnx())
		{
			if (Interface::global().incomingCallEquipmentIds.find(equipmentId) == Interface::global().incomingCallEquipmentIds.end())
			{
				// Envoyer la demande de connexion non sollicitée à DevIO
				LoggerDevIO(DEVIO_SCR_YELLOW, "\n ServerDeviceObject: unsollicited connection from %s")
					% equipmentId.equipmentAddress;

				USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall2(
					(PSZ)Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_CONNECTION,
					"",
					"",
					(PSZ)equipmentId.equipmentAddress.c_str(),
					"",
					(PSZ)Interface::global().internalName().c_str());
				if (unsollicitedCallResult != DEVIO_OK)
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n ServerDeviceObject: Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_CONNECTION, %s)")
						% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult)
						% equipmentId.equipmentAddress;
				}
				else
				{
					Interface::global().incomingCallEquipmentIds.insert(equipmentId);
				}
			}
		}
	}

	if(Interface::global().noUnsolAlarmHistorical())	// Evol 10910: Ne pas envoyer les historiques non sollicités vers CofelyVision
		return;

	// Historique non sollicité
	UnsolicitedAlarmHistorical unsolicitedAlarmHistorical(equipmentAddress.str(), historicalAddress );

	std::stringstream itemDataAddress;
	itemDataAddress	<< Interface::global().parameters[ Interface::ParamDataObjectType ].key
					<< " " << eventObjectIdentifier.getObjectType()
					<< " " << Interface::global().parameters[ Interface::ParamDataObjectNumber ].key
					<< " " << eventObjectIdentifier.getInstanceNumber();

	USHORT state = toState != ASN::BACnetEventState::Fault ? DEVIO_OK : DEVIO_DATA_ERROR;

	_DEVIO_TIME time;
	if ( timeStamp.dateTime.hasValue() )
	{
		USHORT timestampConversionResult = localTimeToDevioTime( timeStamp.dateTime, time );
		if ( timestampConversionResult != DEVIO_OK )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n ServerDeviceObject: Bad timestamp. Using now instead");
			time = DevIOTime::now();

			if ( state == DEVIO_OK )
			{
				state = timestampConversionResult;
			}
		}
	}
	else
	{
		time = DevIOTime::now();
	}

	unsolicitedAlarmHistorical.setRecord(itemDataAddress.str(), "", toState != ASN::BACnetEventState::Normal, time, state);
}


// class UnsolicitedAlarmHistorical

const std::string UnsolicitedAlarmHistorical::alarmAddress = "UnsolicitedAlarm";
const std::string UnsolicitedAlarmHistorical::eventAddress = "UnsolicitedEvent";

UnsolicitedAlarmHistorical::UnsolicitedAlarmHistorical(const std::string & equipmentAddress, const std::string & historicalAddress)
	: m_historicalHandle( 0 )
{
	DEVIO_SRV_HISTORICAL historicalRequest;
	memset( &historicalRequest, 0, sizeof(historicalRequest) );

	historicalRequest.hEquipmentHandle = DEVIO_NO_HANDLE;
	equipmentAddress.copy( (PSZ) historicalRequest.aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );

	historicalRequest.hHandle = DEVIO_NO_HANDLE;
	historicalAddress.copy( (PSZ) historicalRequest.sHistorical.aucDirFileEquipment, MAX_PATH );

	DevIOStartHistoricalRecord( &historicalRequest, &m_historicalHandle );
}

UnsolicitedAlarmHistorical::~UnsolicitedAlarmHistorical()
{
	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord( m_historicalHandle, DEVIO_OK );
	}
}

void UnsolicitedAlarmHistorical::setRecord(const std::string & itemDataAddress, const std::string & itemBlocAddress, bool value, _DEVIO_TIME time, USHORT state)
{
	_DEVIO_HISTO_RECORD devioHistoRecord;
	memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );

	itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
	itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);

	devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
	devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

	devioHistoRecord.sValue.b = value;
	devioHistoRecord.sTime = time;
	devioHistoRecord.usState = state;

	DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
}
}}
