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
#include "BACnetIE/EventChannelIP.h"
#include "BACnetIE/DataLinkLayer.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {

EventChannelIP::EventChannelIP(	
	const LayerStackId & aLayerStackId,
	const std::string & aSource,
	const unsigned short aActualPort,
	const std::string & aData )
	: layerStackId( aLayerStackId )
	, source( aSource )
	, actualPort( aActualPort )
	, data( aData )
{
}

void EventChannelIP::process()
{
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n Processing EventChannelIP for LayerStack(%s) from %s (actual port 0x%X)\n%s")
		% layerStackId
		% Address::adrToText( source )
		% actualPort
		% DevIO::kit::dump(data, "   ");

	LayerStack::Ptr layerStack = Interface::global().layerStacks.findOrCreate( layerStackId );
	layerStack->dataLinkLayer().processEvent( *this );
}

} }
