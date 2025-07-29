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

#include "BACnetIE/ActionReadProperty.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/EventConfServConfirm.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


// class ActionReadPropertyAny

ActionReadPropertyAny::ActionReadPropertyAny(
	Equipment & equipment,
	const BACnetObjectIdentifierTag & objectIdentifier,
	const ASN::BACnetPropertyIdentifier & propertyIdentifier,
	const UnsignedIntegerTag & propertyArrayIndex )
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_objectIdentifier( objectIdentifier )
	, m_propertyIdentifier( propertyIdentifier )
	, m_propertyArrayIndex( propertyArrayIndex )
	, m_requestPending( false )
{
}

USHORT ActionReadPropertyAny::status() const
{
	return m_status;
}

const ASN::BACnetAbortReason & ActionReadPropertyAny::abortReason() const
{
	return m_abortReason;
}

const AnyTag & ActionReadPropertyAny::anyValue() const
{
	return m_propertyValue;
}

ActionReadPropertyAny::ValueTracer ActionReadPropertyAny::traceValue()
{
	return ActionReadPropertyAny::ValueTracer( *this );
}

void ActionReadPropertyAny::traceValueTo(std::ostream & os) const
{
	os << m_propertyValue;
}

std::string ActionReadPropertyAny::traceName() const
{
	return "reading property";
}

void ActionReadPropertyAny::clean()
{
	Action::clean();

	if ( m_requestPending )
		m_equipment.ABORT_request(m_tsmId, ASN::BACnetAbortReason::Other);
}

Action::Result ActionReadPropertyAny::start()
{
	ASN::ReadPropertyRequest readPropertyRequest;
	readPropertyRequest.objectIdentifier = m_objectIdentifier;
	readPropertyRequest.propertyIdentifier = m_propertyIdentifier;
	readPropertyRequest.propertyArrayIndex = m_propertyArrayIndex;

	LoggerBACnet(DEVIO_SCR_GREEN, "\n Equipment(%s) on %s: Sending %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% readPropertyRequest;

	m_tsmId = m_equipment.CONF_SERV_request( ASN::BACnetConfirmedServiceChoice::ReadProperty, readPropertyRequest.encode() );
	m_requestPending = true;
	return StillActive;
}

Action::Result ActionReadPropertyAny::processEvent(const EventConfServConfirmPositive & event)
{
	m_requestPending = false;

	if ( !event.serviceChoice().hasValue() || event.serviceChoice() != ASN::BACnetConfirmedServiceChoice::ReadProperty )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	ASN::ReadPropertyAck readPropertyAck;
	readPropertyAck.decode( event.serviceAck );
	m_propertyValue = readPropertyAck.propertyValue;
	setTagValue();

	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: %s, value = %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% traceName()
		% traceValue();

	return Completed;
}

Action::Result ActionReadPropertyAny::processEvent(const EventConfServConfirmNegative & event)
{
	m_requestPending = false;
	m_status = event.status();
	return Failed;
}

Action::Result ActionReadPropertyAny::processEvent(const EventConfServConfirmNegativeError & event)
{
	processEvent( static_cast<const EventConfServConfirmNegative &>(event) );

	if ( event.errorChoice != ASN::BACnetConfirmedServiceChoice::ReadProperty )
		return Failed;

	ASN::Error error;
	error.decode( event.error );

	switch ( error.errorCode )
	{
		case ASN::Error::ErrorCode::UnknownObject:
		case ASN::Error::ErrorCode::UnknownProperty:
		case ASN::Error::ErrorCode::InvalidArrayIndex:
			m_status = DEVIO_NOT_FOUND;
	}

	return Failed;
}

Action::Result ActionReadPropertyAny::processEvent(const EventAbortIndication & event)
{
	processEvent( static_cast<const EventConfServConfirmNegative &>(event) );

	switch ( event.abortReason )
	{
		case ASN::BACnetAbortReason::BufferOverflow:
		case ASN::BACnetAbortReason::SegmentationNotSupported:
			m_status = DEVIO_TOO_SMALL;
	}

	m_abortReason = event.abortReason;

	return Failed;
}

void ActionReadPropertyAny::setTagValue()
{
}


// struct ActionReadPropertyAny::ValueTracer

ActionReadPropertyAny::ValueTracer::ValueTracer( const ActionReadPropertyAny & aActionReadPropertyAny )
	: actionReadPropertyAny( aActionReadPropertyAny )
{
}


std::ostream & operator<<(std::ostream & os, const ActionReadPropertyAny::ValueTracer & rhs)
{
	rhs.actionReadPropertyAny.traceValueTo( os );
	return os;
}

} }
