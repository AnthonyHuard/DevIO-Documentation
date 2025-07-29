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
#include "BACnetIE/DataLinkLayer.h"
#include "BACnetIE/EventDataLinkIndication.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE
{

const char * const DataLinkLayer::broadcastAddress = "";

DataLinkLayer::DataLinkLayer(LayerStack & layerStack)
	: layerStack( layerStack )
{
}

DataLinkLayer::~DataLinkLayer()
{
}

void DataLinkLayer::UNITDATA_request(
	const std::string & destination,
	const std::string & npdu )
{
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayer(%s).UNITDATA_request for %s\n%s")
		% layerStack.id
		% Address::adrToText( destination )
		% DevIO::kit::dump(npdu, "   ");
}

void DataLinkLayer::processEvent(const EventChannelIP& event)
{
}

void DataLinkLayer::processEvent(const EventChannelSC& event)
{
}

void DataLinkLayer::UNITDATA_indication(
	const std::string & source,
	bool multicastOrBroadcast,
	const std::string & npdu )
{
	Interface::global().eventManager.pushEvent(
		new EventDataLinkIndication(
			layerStack.id,
			source,
			multicastOrBroadcast,
			npdu )
		);
}

} }
