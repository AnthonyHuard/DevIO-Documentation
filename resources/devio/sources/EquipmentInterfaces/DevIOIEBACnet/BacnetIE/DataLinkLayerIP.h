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

#ifndef _bacnetie_DataLinkLayerIP_h_
#define _bacnetie_DataLinkLayerIP_h_

#include "BACnetIE/DataLinkLayer.h"

namespace DevIO { namespace BACnetIE
{

	class DataLinkLayerIP : public DataLinkLayer
	{
		public:
			DataLinkLayerIP(LayerStack & layerStack);
			~DataLinkLayerIP();

			virtual void UNITDATA_request(	const std::string & destination,
											const std::string & npdu );

			virtual void processEvent(const EventChannelIP & event);
	};

} }

#endif // _bacnetie_DataLinkLayerIP_h_
