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

#ifndef _bacnetie_EventDataLinkIndication_h
#define _bacnetie_EventDataLinkIndication_h

#include "BACnetIE/Event.h"
#include "BACnetIE/LayerStackId.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance du DataLinkLayer
	class EventDataLinkIndication : public Event
	{
		public:
			EventDataLinkIndication(	
				const LayerStackId & aLayerStackId,
				const std::string & aSource,
				bool aMulticastOrBroadcast,
				const std::string & aNpdu );

			const LayerStackId layerStackId;
			const std::string source;
			const bool multicastOrBroadcast;
			const std::string npdu;

		protected:
			virtual void process();
	};

} }

#endif // _bacnetie_EventDataLinkIndication_h
