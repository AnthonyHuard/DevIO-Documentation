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
#include "BACnetIE/EventUnconfServIndication.h"
#include "BACnetIE/DataTypes.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {

EventUnconfServIndication::EventUnconfServIndication(
	const LayerStackId & aLayerStackId,
	const Address & aSource,
	const BACnetUnconfirmedRequestPdu & unconfirmedRequestPdu
	)
	: layerStackId( aLayerStackId )
	, source( aSource )
	, serviceChoice( unconfirmedRequestPdu.serviceChoice() )
	, serviceRequest( unconfirmedRequestPdu.serviceRequest() )
{
}

void EventUnconfServIndication::process()
{
	try
	{
		trace();
	}
	catch ( Error & e )
	{
		LoggerBACnet(DEVIO_SCR_RED, "\n Processing EventUnconfServIndication for LayerStack(%s) from %s: Can't trace event\n %s")
			% layerStackId
			% source
			% e;
		return;
	}

	try
	{
		Interface::global().serverDeviceObject.processEvent( *this );
	}
	catch ( Error & e )
	{
		LoggerBACnet(DEVIO_SCR_RED, "\n Error while processing EventUnconfServIndication for LayerStack(%s) from %s\n %s")
			% layerStackId
			% source
			% e;
	}

	Equipments::iterator first = Interface::global().equipments.begin();
	Equipments::iterator last = Interface::global().equipments.end();

	for ( Equipments::iterator it = first; it != last; ++it )
	{
		Equipment & equipment = *it->second;

		if ( equipment.layerStack()->id != layerStackId ) continue;
		if ( !equipment.targetOfUnconfServIndication() ) continue;

		try
		{
			equipment.processEvent( *this );
		}
		catch ( Error & e )
		{
			LoggerBACnet(DEVIO_SCR_RED, "\n Error while processing EventUnconfServIndication for Equipment(%s) on %s\n %s")
				% it->first
				% layerStackId
				% e;
		}
	}
}

template<class AsnProduction>
void traceEventUnconfServIndication(AsnProduction & asnProduction, const EventUnconfServIndication & event)
{
	asnProduction.decode( event.serviceRequest );

	LoggerBACnet(DEVIO_SCR_GREEN, "\n Processing EventUnconfServIndication for LayerStack(%s) from %s: %s")
		% event.layerStackId
		% event.source
		% asnProduction;
}

#define TRACE_EVENT_UNCONF_SERV_INDICATION(choice, Tag) \
	case ASN::BACnetUnconfirmedServiceChoice::choice: { ASN::Tag t; traceEventUnconfServIndication(t, *this); break; }

void EventUnconfServIndication::trace()
{
	switch ( serviceChoice )
	{
		TRACE_EVENT_UNCONF_SERV_INDICATION( IAm,							IAmRequest )
		TRACE_EVENT_UNCONF_SERV_INDICATION( IHave,							IHaveRequest )
		TRACE_EVENT_UNCONF_SERV_INDICATION( UnconfirmedEventNotification,	UnconfirmedEventNotificationRequest )
		TRACE_EVENT_UNCONF_SERV_INDICATION( WhoHas,							WhoHasRequest )
		TRACE_EVENT_UNCONF_SERV_INDICATION( WhoIs,							WhoIsRequest )

		default:
		{
			ASN::BACnetUnconfirmedServiceChoice serviceChoiceTag;
			serviceChoiceTag = serviceChoice;

			LoggerBACnet(DEVIO_SCR_GREEN, "\n Processing EventUnconfServIndication for LayerStack(%s) from %s: serviceChoice = %s")
				% layerStackId
				% source
				% serviceChoiceTag ;
		}
	}
}

} }
