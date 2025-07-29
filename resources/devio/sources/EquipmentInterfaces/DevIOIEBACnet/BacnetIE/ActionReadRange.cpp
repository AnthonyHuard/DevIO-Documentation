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

#include "BACnetIE/ActionReadRange.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/EventConfServConfirm.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


// class ActionReadRangeAny

ActionReadRangeAny::ActionReadRangeAny(
	Equipment & equipment,
	const BACnetObjectIdentifierTag & objectIdentifier,
	const ASN::BACnetPropertyIdentifier & propertyIdentifier,
	const UnsignedIntegerTag & propertyArrayIndex,
	const ASN::ReadRangeRequest::Range & range )
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_objectIdentifier( objectIdentifier )
	, m_propertyIdentifier( propertyIdentifier )
	, m_propertyArrayIndex( propertyArrayIndex )
	, m_range( range )
	, m_requestPending( false )
{
}

ActionReadRangeAny::ActionReadRangeAny(
	Equipment & equipment,
	const BACnetObjectIdentifierTag & objectIdentifier,
	const ASN::BACnetPropertyIdentifier & propertyIdentifier,
	const ASN::ReadRangeRequest::Range & range )
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_objectIdentifier( objectIdentifier )
	, m_propertyIdentifier( propertyIdentifier )
	, m_range( range )
	, m_requestPending( false )
{
}

USHORT ActionReadRangeAny::status() const
{
	return m_status;
}

const ASN::BACnetResultFlags & ActionReadRangeAny::resultFlags() const
{
	return m_resultFlags;
}

unsigned long ActionReadRangeAny::itemCount() const
{
	return m_itemCount;
}

const AnyTag & ActionReadRangeAny::anyValue() const
{
	return m_itemData;
}

const UnsignedIntegerTag & ActionReadRangeAny::firstSequenceNumber() const
{
	return m_firstSequenceNumber;
}

ActionReadRangeAny::ValueTracer ActionReadRangeAny::traceValue()
{
	return ActionReadRangeAny::ValueTracer( *this );
}

void ActionReadRangeAny::traceValueTo(std::ostream & os) const
{
	os << m_itemData;
}

std::string ActionReadRangeAny::traceName() const
{
	return "reading range";
}

void ActionReadRangeAny::clean()
{
	Action::clean();

	if ( m_requestPending )
		m_equipment.ABORT_request(m_tsmId, ASN::BACnetAbortReason::Other);
}

Action::Result ActionReadRangeAny::start()
{
	ASN::ReadRangeRequest readRangeRequest;
	readRangeRequest.objectIdentifier = m_objectIdentifier;
	readRangeRequest.propertyIdentifier = m_propertyIdentifier;
	readRangeRequest.propertyArrayIndex = m_propertyArrayIndex;
	readRangeRequest.range = m_range;

	LoggerBACnet(DEVIO_SCR_GREEN, "\n Equipment(%s) on %s: Sending %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% readRangeRequest;

	m_tsmId = m_equipment.CONF_SERV_request( ASN::BACnetConfirmedServiceChoice::ReadRange, readRangeRequest.encode() );
	m_requestPending = true;
	return StillActive;
}

Action::Result ActionReadRangeAny::processEvent(const EventConfServConfirmPositive & event)
{
	m_requestPending = false;

	if ( !event.serviceChoice().hasValue() || event.serviceChoice() != ASN::BACnetConfirmedServiceChoice::ReadRange )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	ASN::ReadRangeAck readRangeAck;
	readRangeAck.decode( event.serviceAck );
	m_resultFlags = readRangeAck.resultFlags;
	m_itemCount = readRangeAck.itemCount;
	m_itemData = readRangeAck.itemData;
	m_firstSequenceNumber = readRangeAck.firstSequenceNumber;
	setTagValue();

	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Equipment(%s) on %s: %s, value = %s")
		% m_equipment.id
		% m_equipment.layerStack()->id
		% traceName()
		% traceValue();

	return Completed;
}

Action::Result ActionReadRangeAny::processEvent(const EventConfServConfirmNegative & event)
{
	m_requestPending = false;
	m_status = event.status();
	return Failed;
}

Action::Result ActionReadRangeAny::processEvent(const EventConfServConfirmNegativeError & event)
{
	processEvent( static_cast<const EventConfServConfirmNegative &>(event) );

	if ( event.errorChoice != ASN::BACnetConfirmedServiceChoice::ReadRange )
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

void ActionReadRangeAny::setTagValue()
{
}


// struct ActionReadRangeAny::ValueTracer

ActionReadRangeAny::ValueTracer::ValueTracer( const ActionReadRangeAny & aActionReadRangeAny )
	: actionReadRangeAny( aActionReadRangeAny )
{
}


std::ostream & operator<<(std::ostream & os, const ActionReadRangeAny::ValueTracer & rhs)
{
	rhs.actionReadRangeAny.traceValueTo( os );
	return os;
}

} }
