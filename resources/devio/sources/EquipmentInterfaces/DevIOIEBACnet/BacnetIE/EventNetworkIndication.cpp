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
#include "BACnetIE/EventNetworkIndication.h"
#include "BACnetIE/ApplicationLayer.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {

EventNetworkIndication::EventNetworkIndication(
	const LayerStackId & aLayerStackId,
	const Address & aSource,
	bool aMulticastOrBroadcast,
	const std::string & aApdu,
	NetworkLayer::Priority aPriority,
	bool aExpectingReply )
	: layerStackId( aLayerStackId )
	, source( aSource )
	, multicastOrBroadcast( aMulticastOrBroadcast )
	, apdu( aApdu )
	, priority( aPriority )
	, expectingReply( aExpectingReply )
{
}

void EventNetworkIndication::process()
{
	LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n Processing EventNetworkIndication for LayerStack(%s) from %s\n%s")
		% layerStackId
		% source
		% DevIO::kit::dump(apdu, "   ");

	LayerStack::Ptr layerStack = Interface::global().layerStacks.find( layerStackId );
	if ( layerStack.get() )
	{
		layerStack->applicationLayer().processEvent( *this );
	}
}

} }
