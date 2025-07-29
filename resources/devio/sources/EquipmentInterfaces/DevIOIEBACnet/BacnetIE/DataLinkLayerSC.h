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

#ifndef _bacnetie_DataLinkLayerSC_h_
#define _bacnetie_DataLinkLayerSC_h_

#include "BACnetIE/DataLinkLayer.h"

namespace DevIO { namespace BACnetIE {

	class DataLinkLayerSC : public DataLinkLayer
	{
		public:
			DataLinkLayerSC(LayerStack& layerStack);
			~DataLinkLayerSC();

			virtual void UNITDATA_request(const std::string& destination,
				const std::string& npdu);

			virtual void processEvent(const EventChannelSC& event);
	};

}}

#endif // _bacnetie_DataLinkLayerSC_h_

