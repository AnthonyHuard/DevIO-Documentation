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

#ifndef _bacnetie_EventNetworkIndication_h
#define _bacnetie_EventNetworkIndication_h

#include "BACnetIE/Event.h"
#include "BACnetIE/LayerStackId.h"
#include "BACnetIE/NetworkLayer.h"
#include "BACnetIE/Address.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance du NetworkLayer
	class EventNetworkIndication : public Event
	{
		public:
			EventNetworkIndication(	
				const LayerStackId & aLayerStackId,
				const Address & aSource,
				bool aMulticastOrBroadcast,
				const std::string & aApdu,
				NetworkLayer::Priority aPriority,
				bool aExpectingReply );

			const LayerStackId layerStackId;
			const Address source;
			const bool multicastOrBroadcast;
			const std::string apdu;
			const NetworkLayer::Priority priority;
			const bool expectingReply;

		protected:
			virtual void process();
	};

} }

#endif // _bacnetie_EventNetworkIndication_h
