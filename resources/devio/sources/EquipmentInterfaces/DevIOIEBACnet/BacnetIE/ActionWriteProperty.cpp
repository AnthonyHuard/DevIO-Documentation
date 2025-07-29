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

#include "BACnetIE/ActionWriteProperty.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/EventConfServConfirm.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


// class ActionWritePropertyAny

ActionWritePropertyAny::ActionWritePropertyAny(
	Equipment & equipment,
	const BACnetObjectIdentifierTag & objectIdentifier,
	const ASN::BACnetPropertyIdentifier & propertyIdentifier,
	const UnsignedIntegerTag & propertyArrayIndex,
	const UnsignedIntegerTag & priority )
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_objectIdentifier( objectIdentifier )
	, m_propertyIdentifier( propertyIdentifier )
	, m_propertyArrayIndex( propertyArrayIndex )
	, m_priority( priority )
	, m_requestPending( false )
{
}

USHORT ActionWritePropertyAny::status() const
{
	return m_status;
}

void ActionWritePropertyAny::setAnyValue(const AnyTag & rhs)
{
	m_propertyValue = rhs;
}

ActionWritePropertyAny::ValueTracer ActionWritePropertyAny::traceValue()
{
	return ActionWritePropertyAny::ValueTracer( *this );
}

void ActionWritePropertyAny::traceValueTo(std::ostream & os) const
{
	os << m_propertyValue;
}

std::string ActionWritePropertyAny::traceName() const
{
	return "writing property";
}

void ActionWritePropertyAny::clean()
{
	Action::clean();

	if ( m_requestPending )
		m_equipment.ABORT_request(m_tsmId, ASN::BACnetAbortReason::Other);
}

Action::Result ActionWritePropertyAny::start()
{
	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: %s, value = %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% traceName()
		% traceValue();

	ASN::WritePropertyRequest writePropertyRequest;
	writePropertyRequest.objectIdentifier = m_objectIdentifier;
	writePropertyRequest.propertyIdentifier = m_propertyIdentifier;
	writePropertyRequest.propertyArrayIndex = m_propertyArrayIndex;
	writePropertyRequest.propertyValue = m_propertyValue;
	writePropertyRequest.priority = m_priority;

	LoggerBACnet(DEVIO_SCR_GREEN, "\n Equipment(%s) on %s: Sending %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% writePropertyRequest;

	m_tsmId = m_equipment.CONF_SERV_request( ASN::BACnetConfirmedServiceChoice::WriteProperty, writePropertyRequest.encode() );
	m_requestPending = true;
	return StillActive;
}

Action::Result ActionWritePropertyAny::processEvent(const EventConfServConfirmPositive & event)
{
	m_requestPending = false;

	if ( event.serviceChoice().hasValue() )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	return Completed;
}

Action::Result ActionWritePropertyAny::processEvent(const EventConfServConfirmNegative & event)
{
	m_requestPending = false;
	m_status = event.status();
	return Failed;
}

Action::Result ActionWritePropertyAny::processEvent(const EventConfServConfirmNegativeError & event)
{
	processEvent( static_cast<const EventConfServConfirmNegative &>(event) );

	if ( event.errorChoice != ASN::BACnetConfirmedServiceChoice::WriteProperty )
		return Failed;

	ASN::Error error;
	error.decode( event.error );

	switch ( error.errorCode )
	{
		case ASN::Error::ErrorCode::UnknownObject:
		case ASN::Error::ErrorCode::UnknownProperty:
		case ASN::Error::ErrorCode::InvalidArrayIndex:
			m_status = DEVIO_NOT_FOUND; break;

		case ASN::Error::ErrorCode::WriteAccessDenied:
			m_status = DEVIO_ACCES_DENIED; break;
	}

	return Failed;
}


// struct ActionWritePropertyAny::ValueTracer
ActionWritePropertyAny::ValueTracer::ValueTracer( const ActionWritePropertyAny & aActionWritePropertyAny )
	: actionWritePropertyAny( aActionWritePropertyAny )
{
}


std::ostream & operator<<(std::ostream & os, const ActionWritePropertyAny::ValueTracer & rhs)
{
	rhs.actionWritePropertyAny.traceValueTo( os );
	return os;
}

} }
