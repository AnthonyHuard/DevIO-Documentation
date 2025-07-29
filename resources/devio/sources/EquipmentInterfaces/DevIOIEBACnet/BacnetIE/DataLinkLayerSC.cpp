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
#pragma warning( disable : 4060 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/DataLinkLayerSC.h"
#include "BACnetIE/ChannelSC.h"
#include "BACnetIE/EventChannelSC.h"
#include "BACnetIE/ScPdu.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {
//-----------------------------------------------------------------------------
// class DataLinkLayerSC

DataLinkLayerSC::DataLinkLayerSC(LayerStack& layerStack)
	: DataLinkLayer(layerStack)
{
}

DataLinkLayerSC::~DataLinkLayerSC()
{
}

void DataLinkLayerSC::UNITDATA_request(
	const std::string& destination,
	const std::string& npdu)
{
	DataLinkLayer::UNITDATA_request(destination, npdu);

	ChannelSC::Ptr channelSC = Interface::global().findChannelSc(layerStack.id.urlEndpoint());
	channelSC->sendTo(layerStack.id, destination, npdu);
}

void DataLinkLayerSC::processEvent(const EventChannelSC& event)
{
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n processEvent EventChannelSC for LayerStack(%s)")
		% event.layerStackId;

	UNITDATA_indication(event.source, event.multicastOrBroadcast, event.data);
}
}}
