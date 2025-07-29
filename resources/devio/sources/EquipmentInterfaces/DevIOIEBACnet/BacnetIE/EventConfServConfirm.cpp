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
#include "BACnetIE/EventConfServConfirm.h"
#include "BACnetIE/PendingConfirmedRequests.h"
#include "BACnetIE/DataTypes.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {


// class EventConfServConfirm

EventConfServConfirm::EventConfServConfirm(
	const LayerStackId & aLayerStackId,
	const ApplicationLayerTsm::Id & aTsmId
	)
	: layerStackId( aLayerStackId )
	, tsmId( aTsmId )
{
}

void EventConfServConfirm::process()
{
	try
	{
		trace();
	}
	catch ( Error & e )
	{
		LoggerBACnet(DEVIO_SCR_RED, "\n Processing EventConfServConfirm from ApplicationLayerTsm(%s, %s): Can't trace event\n %s")
			% layerStackId
			% tsmId
			% e;
	}

	LayerStack::Ptr layerStack = Interface::global().layerStacks.find( layerStackId );
	if ( !layerStack.get() )
	{
		return;
	}

	PendingConfirmedRequests::iterator pendingConfirmedRequestIt = layerStack->pendingConfirmedRequests().find( tsmId );
	if ( pendingConfirmedRequestIt == layerStack->pendingConfirmedRequests().end() )
	{
		return;
	}

	EquipmentId equipmentId = pendingConfirmedRequestIt->second;
	layerStack->pendingConfirmedRequests().erase(pendingConfirmedRequestIt);

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( equipment )
	{
		processOnEquipment( *equipment );
	}
}


// class EventConfServConfirmPositive

EventConfServConfirmPositive::EventConfServConfirmPositive(
	const LayerStackId & aLayerStackId,
	const ApplicationLayerTsm::Id & aTsmId
	)
	: EventConfServConfirm( aLayerStackId, aTsmId )
{
}

EventConfServConfirmPositive::EventConfServConfirmPositive(
	const LayerStackId & aLayerStackId,
	const ApplicationLayerTsm::Id & aTsmId,
	ASN::BACnetConfirmedServiceChoice::ValueType aServiceChoice,
	const std::string & aServiceAck
	)
	: EventConfServConfirm( aLayerStackId, aTsmId )
	, serviceAck( aServiceAck )
{
	m_serviceChoice = aServiceChoice;
}

const ASN::BACnetConfirmedServiceChoice & EventConfServConfirmPositive::serviceChoice() const
{
	return m_serviceChoice;
}

template<class AsnProduction>
void traceEventConfServConfirmPositive(AsnProduction & asnProduction, const EventConfServConfirmPositive & event)
{
	asnProduction.decode( event.serviceAck );

	LoggerBACnet(DEVIO_SCR_GREEN, "\n Processing EventConfServConfirmPositive from ApplicationLayerTsm(%s, %s): %s")
		% event.layerStackId
		% event.tsmId
		% asnProduction;
}

#define TRACE_EVENT_CONF_SERV_CONFIRM_POSITIVE(choice, Tag) \
	case ASN::BACnetConfirmedServiceChoice::choice: { ASN::Tag t; traceEventConfServConfirmPositive(t, *this); break; }

void EventConfServConfirmPositive::trace()
{
	if ( !m_serviceChoice.hasValue() )
	{
		LoggerBACnet(DEVIO_SCR_GREEN, "\n Processing EventConfServConfirmPositive from ApplicationLayerTsm(%s, %s): Simple ack")
			% layerStackId
			% tsmId;
		return;
	}

	switch ( m_serviceChoice )
	{
		TRACE_EVENT_CONF_SERV_CONFIRM_POSITIVE( ReadProperty,			ReadPropertyAck )
		TRACE_EVENT_CONF_SERV_CONFIRM_POSITIVE( ReadPropertyMultiple,	ReadPropertyMultipleAck )
		TRACE_EVENT_CONF_SERV_CONFIRM_POSITIVE( ReadRange,				ReadRangeAck )

		default:
		{
			LoggerBACnet(DEVIO_SCR_GREEN, "\n Processing EventConfServConfirmPositive from ApplicationLayerTsm(%s, %s): serviceChoice = %s")
				% layerStackId
				% tsmId
				% m_serviceChoice;
		}
	}
}

void EventConfServConfirmPositive::processOnEquipment(Equipment & equipment)
{
	equipment.processEvent( *this );
}


// class EventConfServConfirmNegative

EventConfServConfirmNegative::EventConfServConfirmNegative(
	const LayerStackId & aLayerStackId,
	const ApplicationLayerTsm::Id & aTsmId
	)
	: EventConfServConfirm( aLayerStackId, aTsmId )
{
}

e_DEVIO_Status EventConfServConfirmNegative::status() const
{
	return DEVIO_NO_OK;
}


// class EventConfServConfirmNegativeError

EventConfServConfirmNegativeError::EventConfServConfirmNegativeError(
	const LayerStackId & aLayerStackId,
	const ApplicationLayerTsm::Id & aTsmId,
	const BACnetErrorPdu & errorPdu
	)
	: EventConfServConfirmNegative( aLayerStackId, aTsmId )
	, errorChoice( errorPdu.serviceChoice() )
	, error( errorPdu.error() )
{
}

template<class AsnProduction>
void traceEventConfServConfirmNegativeError(AsnProduction & asnProduction, const EventConfServConfirmNegativeError & event)
{
	asnProduction.decode( event.error );

	LoggerBACnet(DEVIO_SCR_RED, "\n Processing EventConfServConfirmNegativeError from ApplicationLayerTsm(%s, %s): %s")
		% event.layerStackId
		% event.tsmId
		% asnProduction;
}

#define TRACE_EVENT_CONF_SERV_CONFIRM_NEGATIVE_ERROR(choice, Tag) \
	case ASN::BACnetConfirmedServiceChoice::choice: { ASN::Tag t; traceEventConfServConfirmNegativeError(t, *this); break; }

void EventConfServConfirmNegativeError::trace()
{
	switch ( errorChoice )
	{
		TRACE_EVENT_CONF_SERV_CONFIRM_NEGATIVE_ERROR( ConfirmedCOVNotification,		Error )
		TRACE_EVENT_CONF_SERV_CONFIRM_NEGATIVE_ERROR( ConfirmedEventNotification,	Error )
		TRACE_EVENT_CONF_SERV_CONFIRM_NEGATIVE_ERROR( ReadProperty,					Error )
		TRACE_EVENT_CONF_SERV_CONFIRM_NEGATIVE_ERROR( ReadPropertyMultiple,			Error )
		TRACE_EVENT_CONF_SERV_CONFIRM_NEGATIVE_ERROR( ReadRange,					Error )
		TRACE_EVENT_CONF_SERV_CONFIRM_NEGATIVE_ERROR( WriteProperty,				Error )

		default:
		{
			ASN::BACnetConfirmedServiceChoice errorChoiceTag;
			errorChoiceTag = errorChoice;

			LoggerBACnet(DEVIO_SCR_RED, "\n Processing EventConfServConfirmNegativeError from ApplicationLayerTsm(%s, %s): errorChoice = %s")
				% layerStackId
				% tsmId
				% errorChoiceTag;
		}
	}
}

void EventConfServConfirmNegativeError::processOnEquipment(Equipment & equipment)
{
	equipment.processEvent( *this );
}


// class EventConfServConfirmNegativeStatus

EventConfServConfirmNegativeStatus::EventConfServConfirmNegativeStatus(
	const LayerStackId & aLayerStackId,
	const ApplicationLayerTsm::Id & aTsmId,
	e_DEVIO_Status aStatus
	)
	: EventConfServConfirmNegative( aLayerStackId, aTsmId )
	, m_status( aStatus )
{
}

e_DEVIO_Status EventConfServConfirmNegativeStatus::status() const
{
	return m_status;
}

void EventConfServConfirmNegativeStatus::trace()
{
	LoggerBACnet(DEVIO_SCR_RED, "\n Processing EventConfServConfirmNegativeStatus from ApplicationLayerTsm(%s, %s): status = %s")
		% layerStackId
		% tsmId
		% DevIOStatus2Text(m_status);
}

void EventConfServConfirmNegativeStatus::processOnEquipment(Equipment & equipment)
{
	equipment.processEvent( *this );
}


// class EventRejectIndication

EventRejectIndication::EventRejectIndication(
	const LayerStackId & aLayerStackId,
	const ApplicationLayerTsm::Id & aTsmId,
	ASN::BACnetRejectReason::ValueType aRejectReason
	)
	: EventConfServConfirmNegative( aLayerStackId, aTsmId )
	, rejectReason( aRejectReason )
{
}

void EventRejectIndication::trace()
{
	ASN::BACnetRejectReason rejectReasonTag;
	rejectReasonTag = rejectReason;

	LoggerBACnet(DEVIO_SCR_RED, "\n Processing EventRejectIndication from ApplicationLayerTsm(%s, %s): rejectReason = %s")
		% layerStackId
		% tsmId
		% rejectReasonTag;
}

void EventRejectIndication::processOnEquipment(Equipment & equipment)
{
	equipment.processEvent( *this );
}


// class EventAbortIndication

EventAbortIndication::EventAbortIndication(
	const LayerStackId & aLayerStackId,
	const ApplicationLayerTsm::Id & aTsmId,
	ASN::BACnetAbortReason::ValueType aAbortReason
	)
	: EventConfServConfirmNegative( aLayerStackId, aTsmId )
	, abortReason( aAbortReason )
{
}

void EventAbortIndication::trace()
{
	ASN::BACnetAbortReason abortReasonTag;
	abortReasonTag = abortReason;

	LoggerBACnet(DEVIO_SCR_RED, "\n Processing EventAbortIndication from ApplicationLayerTsm(%s, %s): abortReason = %s")
		% layerStackId
		% tsmId
		% abortReasonTag;
}

void EventAbortIndication::processOnEquipment(Equipment & equipment)
{
	equipment.processEvent( *this );
}


} }
