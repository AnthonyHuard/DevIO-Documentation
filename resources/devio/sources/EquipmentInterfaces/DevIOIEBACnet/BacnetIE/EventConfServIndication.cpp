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
#include "BACnetIE/EventConfServIndication.h"
#include "BACnetIE/ApplicationLayer.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {

EventConfServIndication::EventConfServIndication(
	const LayerStackId & aLayerStackId,
	const ApplicationLayerTsm::Id & aTsmId,
	ASN::BACnetConfirmedServiceChoice::ValueType aServiceChoice,
	const std::string & aServiceRequest,
	bool aSegmentedResponseAccepted,
	BACnetConfirmedRequestPdu::MaxSegmentsAccepted aMaxSegmentsAccepted,
	BACnetConfirmedRequestPdu::MaxApduLengthAccepted aMaxApduLengthAccepted
	)
	: layerStackId( aLayerStackId )
	, tsmId( aTsmId )
	, serviceChoice( aServiceChoice )
	, serviceRequest( aServiceRequest )
	, segmentedResponseAccepted( aSegmentedResponseAccepted )
	, maxSegmentsAccepted( aMaxSegmentsAccepted )
	, maxApduLengthAccepted( aMaxApduLengthAccepted )
{
}

void EventConfServIndication::process()
{
	try
	{
		trace();
	}
	catch ( Error & e )
	{
		LoggerBACnet(DEVIO_SCR_RED, "\n Processing EventConfServIndication from ApplicationLayerTsm(%s, %s): Can't trace event\n %s")
			% layerStackId
			% tsmId
			% e;
	}

	switch ( serviceChoice )
	{
		case ASN::BACnetConfirmedServiceChoice::ConfirmedEventNotification:
		case ASN::BACnetConfirmedServiceChoice::ReadProperty:
		case ASN::BACnetConfirmedServiceChoice::ReadPropertyMultiple:
		{
			Interface::global().serverDeviceObject.processEvent( *this );
			break;
		}

		default:
		{
			LayerStack::Ptr layerStack = Interface::global().layerStacks.find( layerStackId );
			if ( layerStack.get() )
			{
				layerStack->applicationLayer().REJECT_request( tsmId, ASN::BACnetRejectReason::UnrecognizeService );
			}
		}
	}
}

template<class AsnProduction>
void traceEventConfServIndication(AsnProduction & asnProduction, const EventConfServIndication & event)
{
	asnProduction.decode( event.serviceRequest );

	LoggerBACnet(DEVIO_SCR_GREEN, "\n Processing EventConfServIndication from ApplicationLayerTsm(%s, %s): %s")
		% event.layerStackId
		% event.tsmId
		% asnProduction;
}

#define TRACE_EVENT_CONF_SERV_INDICATION(choice, Tag) \
	case ASN::BACnetConfirmedServiceChoice::choice: { ASN::Tag t; traceEventConfServIndication(t, *this); break; }

void EventConfServIndication::trace()
{
	switch ( serviceChoice )
	{
		TRACE_EVENT_CONF_SERV_INDICATION( ConfirmedCOVNotification,		ConfirmedCOVNotificationRequest )
		TRACE_EVENT_CONF_SERV_INDICATION( ConfirmedEventNotification,	ConfirmedEventNotificationRequest )
		TRACE_EVENT_CONF_SERV_INDICATION( ReadProperty,					ReadPropertyRequest )
		TRACE_EVENT_CONF_SERV_INDICATION( ReadPropertyMultiple,			ReadPropertyMultipleRequest )
		TRACE_EVENT_CONF_SERV_INDICATION( ReadRange,					ReadRangeRequest )
		TRACE_EVENT_CONF_SERV_INDICATION( WriteProperty,				WritePropertyRequest )

		default:
		{
			ASN::BACnetConfirmedServiceChoice serviceChoiceTag;
			serviceChoiceTag = serviceChoice;

			LoggerBACnet(DEVIO_SCR_GREEN, "\n Processing EventConfServIndication from ApplicationLayerTsm(%s, %s): serviceChoice = %s")
				% layerStackId
				% tsmId
				% serviceChoiceTag;
		}
	}
}

} }
