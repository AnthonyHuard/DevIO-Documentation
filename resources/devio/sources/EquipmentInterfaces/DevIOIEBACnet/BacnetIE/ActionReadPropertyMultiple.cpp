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

#include "BACnetIE/ActionReadPropertyMultiple.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/EventConfServConfirm.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


// class ActionReadPropertyMultiple::PropertyAny

ActionReadPropertyMultiple::PropertyAny::PropertyAny(
	USHORT & aStatus,
	const ASN::BACnetPropertyIdentifier & aPropertyIdentifier,
	const UnsignedIntegerTag & aPropertyArrayIndex )
	: status( aStatus )
	, propertyIdentifier( aPropertyIdentifier )
	, propertyArrayIndex( aPropertyArrayIndex )
{
}

ActionReadPropertyMultiple::PropertyAny::~PropertyAny()
{
}

void ActionReadPropertyMultiple::PropertyAny::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	os << std::endl << indent << addIndent << "{";

	os << std::endl << indent << addIndent << "propertyIdentifier = ";
	propertyIdentifier.traceTo(os, indent + addIndent, addIndent);

	os << std::endl << indent << addIndent << "propertyArrayIndex = ";
	propertyArrayIndex.traceTo(os, indent + addIndent, addIndent);

	if ( status == DEVIO_OK )
	{
		os << std::endl << indent << addIndent << "value = ";
		traceValueTo(os, indent + addIndent, addIndent);
	}
	else
	{
		os << std::endl << indent << addIndent << "status = " << DevIOStatus2Text( static_cast<e_DEVIO_Status>(status) );
	}

	os << std::endl << indent << addIndent << "}";
}


// class ActionReadPropertyMultiple::Properties

void ActionReadPropertyMultiple::Properties::populateListOfReadAccessSpecs(ASN::ReadAccessSpecification::ListOfPropertyReferences & listOfPropertyReferences) const
{
	for ( const_iterator propertiesIt = begin(); propertiesIt != end(); ++propertiesIt )
	{
		ASN::BACnetPropertyReference bacnetPropertyReference;
		bacnetPropertyReference.propertyIdentifier = (*propertiesIt)->propertyIdentifier;
		bacnetPropertyReference.propertyArrayIndex = (*propertiesIt)->propertyArrayIndex;

		listOfPropertyReferences.push_back( bacnetPropertyReference );
	}
}

void ActionReadPropertyMultiple::Properties::setStatus(USHORT status)
{
	for ( iterator propertiesIt = begin(); propertiesIt != end(); ++propertiesIt )
	{
		(*propertiesIt)->status = status;
	}
}

bool ActionReadPropertyMultiple::Properties::setValues(const ASN::ReadAccessResult::ListOfResults & listOfResults)
{
	bool mismatchError = false;
	ASN::ReadAccessResult::ListOfResults::const_iterator resultsIt = listOfResults.begin();

	for ( iterator propertiesIt = begin(); propertiesIt != end(); ++propertiesIt )
	{
		PropertyAny & property = **propertiesIt;

		if ( resultsIt == listOfResults.end() )
		{
			mismatchError = true;
			property.status = DEVIO_NO_OK;
			continue;
		}

		if ( resultsIt->propertyIdentifier != property.propertyIdentifier || resultsIt->propertyArrayIndex != property.propertyArrayIndex )
		{
			mismatchError = true;
			property.status = DEVIO_NO_OK;
			++resultsIt;
			continue;
		}

		if ( resultsIt->readResult.propertyValue.hasValue() )
		{
			property.setValue( resultsIt->readResult.propertyValue );
			property.status = DEVIO_OK;
		}
		else if ( resultsIt->readResult.propertyAccessError.hasValue() )
		{
			switch ( resultsIt->readResult.propertyAccessError.errorCode )
			{
				case ASN::Error::ErrorCode::UnknownObject:
				case ASN::Error::ErrorCode::UnknownProperty:
				case ASN::Error::ErrorCode::InvalidArrayIndex:
					property.status = DEVIO_NOT_FOUND;
					break;

				default:
					property.status = DEVIO_NO_OK;
			}
		}
		else
		{
			property.status = DEVIO_NO_OK;
		}

		++resultsIt;
	}

	return mismatchError;
}

void ActionReadPropertyMultiple::Properties::traceTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	os << std::endl << indent << addIndent << "[";

	size_t index = 0;

	for ( const_iterator propertiesIt = begin(); propertiesIt != end(); ++propertiesIt, ++index )
	{
		os << std::endl << indent << addIndent << "<" << std::dec << index << "> = ";
		(*propertiesIt)->traceTo(os, indent + addIndent, addIndent);
	}

	os << std::endl << indent << addIndent << "]";
}


// class ActionReadPropertyMultiple

ActionReadPropertyMultiple::ActionReadPropertyMultiple(Equipment & equipment)
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_requestPending( false )
{
}

ActionReadPropertyMultiple::Properties & ActionReadPropertyMultiple::operator[](const BACnetObjectIdentifierTag & objectIdentifier)
{
	return m_objectsProperties[ objectIdentifier ];
}

USHORT ActionReadPropertyMultiple::status() const
{
	return m_status;
}

ActionReadPropertyMultiple::ValuesTracer ActionReadPropertyMultiple::traceValues()
{
	return ActionReadPropertyMultiple::ValuesTracer( *this );
}

void ActionReadPropertyMultiple::traceObjectsValuesTo(std::ostream & os, std::string indent, std::string addIndent) const
{
	os << std::endl << indent << addIndent << "[";

	size_t index = 0;

	for ( ObjectsProperties::const_iterator objectsPropertiesIt = m_objectsProperties.begin(); objectsPropertiesIt != m_objectsProperties.end(); ++objectsPropertiesIt, ++index )
	{
		os << std::endl << indent << addIndent << "<" << std::dec << index << "> = ";
		traceObjectValuesTo(os, indent + addIndent, addIndent, objectsPropertiesIt);
	}

	os << std::endl << indent << addIndent << "]";
}

void ActionReadPropertyMultiple::traceObjectValuesTo(std::ostream & os, std::string indent, std::string addIndent, ObjectsProperties::const_iterator objectsPropertiesIt) const
{
	os << std::endl << indent << addIndent << "{";

	os << std::endl << indent << addIndent << "object = ";
	objectsPropertiesIt->first.traceTo(os, indent + addIndent, addIndent);

	os << std::endl << indent << addIndent << "properties = ";
	objectsPropertiesIt->second.traceTo(os, indent + addIndent, addIndent);

	os << std::endl << indent << addIndent << "}";
}

std::string ActionReadPropertyMultiple::traceName() const
{
	return "reading property multiple";
}

void ActionReadPropertyMultiple::clean()
{
	Action::clean();

	if ( m_requestPending )
		m_equipment.ABORT_request(m_tsmId, ASN::BACnetAbortReason::Other);
}

Action::Result ActionReadPropertyMultiple::start()
{
	ASN::ReadPropertyMultipleRequest readPropertyMultipleRequest;

	for ( ObjectsProperties::const_iterator objectsPropertiesIt = m_objectsProperties.begin(); objectsPropertiesIt != m_objectsProperties.end(); ++objectsPropertiesIt )
	{
		ASN::ReadAccessSpecification readAccessSpecification;
		readAccessSpecification.objectIdentifier = objectsPropertiesIt->first;
		objectsPropertiesIt->second.populateListOfReadAccessSpecs( readAccessSpecification.listOfPropertyReferences );

		readPropertyMultipleRequest.listOfReadAccessSpecs.push_back( readAccessSpecification );
	}

	LoggerBACnet(DEVIO_SCR_GREEN, "\n Equipment(%s) on %s: Sending %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% readPropertyMultipleRequest;

	m_tsmId = m_equipment.CONF_SERV_request( ASN::BACnetConfirmedServiceChoice::ReadPropertyMultiple, readPropertyMultipleRequest.encode() );
	m_requestPending = true;
	return StillActive;
}

Action::Result ActionReadPropertyMultiple::processEvent(const EventConfServConfirmPositive & event)
{
	m_requestPending = false;

	if ( !event.serviceChoice().hasValue() || event.serviceChoice() != ASN::BACnetConfirmedServiceChoice::ReadPropertyMultiple )
	{
		m_status = DEVIO_NO_OK;
		setObjectsPropertiesStatus( m_status );
		return Failed;
	}

	ASN::ReadPropertyMultipleAck readPropertyMultipleAck;
	readPropertyMultipleAck.decode( event.serviceAck );

	bool mismatchError = false;
	ASN::ReadPropertyMultipleAck::ListOfReadAccessResults::const_iterator readAccessResultsIt = readPropertyMultipleAck.listOfReadAccessResults.begin();

	for ( ObjectsProperties::iterator objectsPropertiesIt = m_objectsProperties.begin(); objectsPropertiesIt != m_objectsProperties.end(); ++objectsPropertiesIt )
	{
		if ( readAccessResultsIt == readPropertyMultipleAck.listOfReadAccessResults.end() )
		{
			mismatchError = true;
			objectsPropertiesIt->second.setStatus( DEVIO_NO_OK );
			continue;
		}

		if ( readAccessResultsIt->objectIdentifier != objectsPropertiesIt->first )
		{
			mismatchError = true;
			objectsPropertiesIt->second.setStatus( DEVIO_NO_OK );
			++readAccessResultsIt;
			continue;
		}

		mismatchError |= objectsPropertiesIt->second.setValues( readAccessResultsIt->listOfResults );
		++readAccessResultsIt;
	}

	if ( mismatchError )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: ReadPropertyMultipleAck does not match ReadPropertyMultipleRequest")
			% m_equipment.id
			% m_equipment.layerStack()->id;
	}

	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: %s, values = %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% traceName()
		% traceValues();

	return Completed;
}

Action::Result ActionReadPropertyMultiple::processEvent(const EventConfServConfirmNegative & event)
{
	m_requestPending = false;
	m_status = event.status();
	setObjectsPropertiesStatus( m_status );
	return Failed;
}

Action::Result ActionReadPropertyMultiple::processEvent(const EventConfServConfirmNegativeError & event)
{
	processEvent( static_cast<const EventConfServConfirmNegative &>(event) );

	if ( event.errorChoice != ASN::BACnetConfirmedServiceChoice::ReadPropertyMultiple )
		return Failed;

	ASN::Error error;
	error.decode( event.error );

	switch ( error.errorCode )
	{
		case ASN::Error::ErrorCode::UnknownObject:
		case ASN::Error::ErrorCode::UnknownProperty:
		case ASN::Error::ErrorCode::InvalidArrayIndex:
			m_status = DEVIO_NOT_FOUND;
			setObjectsPropertiesStatus( m_status );
	}

	return Failed;
}

void ActionReadPropertyMultiple::setObjectsPropertiesStatus(USHORT status)
{
	for ( ObjectsProperties::iterator objectsPropertiesIt = m_objectsProperties.begin(); objectsPropertiesIt != m_objectsProperties.end(); ++objectsPropertiesIt )
	{
		objectsPropertiesIt->second.setStatus( status );
	}
}


// struct ActionReadPropertyMultiple::ValueTracer

ActionReadPropertyMultiple::ValuesTracer::ValuesTracer( const ActionReadPropertyMultiple & aActionReadPropertyMultiple )
	: actionReadPropertyMultiple( aActionReadPropertyMultiple )
{
}


std::ostream & operator<<(std::ostream & os, const ActionReadPropertyMultiple::ValuesTracer & rhs)
{
	rhs.actionReadPropertyMultiple.traceObjectsValuesTo( os, "", "   " );
	return os;
}


} }
