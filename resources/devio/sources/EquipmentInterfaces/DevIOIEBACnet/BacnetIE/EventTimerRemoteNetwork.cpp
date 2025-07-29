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
#include "BACnetIE/EventTimerRemoteNetwork.h"
#include "BACnetIE/NetworkLayer.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {

EventTimerRemoteNetwork::EventTimerRemoteNetwork(
	const LayerStackId & aLayerStackId,
	const Address::Net & aNet,
	const DevIOTimerEvent & timerEvent )
	: DevIOTimerEvent( timerEvent )
	, layerStackId( aLayerStackId )
	, net( aNet )
{
}

void EventTimerRemoteNetwork::process()
{
	LoggerNetworkLayer(DEVIO_SCR_BLACK, "\n Processing EventTimerRemoteNetwork for RemoteNetwork(%s, %s)")
		% layerStackId
		% net;

	LayerStack::Ptr layerStack = Interface::global().layerStacks.find( layerStackId );
	if ( layerStack.get() )
	{
		layerStack->networkLayer().processEvent( *this );
	}
}

} }
