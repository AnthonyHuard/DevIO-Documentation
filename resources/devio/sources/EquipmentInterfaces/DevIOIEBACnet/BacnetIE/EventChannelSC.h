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

#ifndef _bacnetie_EventChannelSC_h
#define _bacnetie_EventChannelSC_h

#include "BACnetIE/Event.h"
#include "BACnetIE/LayerStackId.h"

namespace DevIO { namespace BACnetIE {

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance du canal SC
	class EventChannelSC : public Event
	{
		public:
			EventChannelSC(
				const LayerStackId& aLayerStackId,
				const std::string& aSource,
				const std::string& aData,
				const bool aMulticastOrBroadcast);

			const LayerStackId layerStackId;
			const std::string source;
			const std::string data;
			const bool multicastOrBroadcast;

		protected:
			virtual void process();
	};
}}

#endif // _bacnetie_EventChannelSC_h

