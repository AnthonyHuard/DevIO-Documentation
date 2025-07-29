//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/EventChannelSC.h"
#include "BACnetIE/DataLinkLayer.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {

EventChannelSC::EventChannelSC(
	const LayerStackId& aLayerStackId,
	const std::string& aSource,
	const std::string& aData,
	const bool aMulticastOrBroadcast)
	: layerStackId(aLayerStackId)
	, source(aSource)
	, multicastOrBroadcast(aMulticastOrBroadcast)
	, data(aData)
{
}

void EventChannelSC::process()
{
	LayerStack::Ptr layerStack = Interface::global().layerStacks.findOrCreate(layerStackId);
	layerStack->dataLinkLayer().processEvent(*this);
}

}}
