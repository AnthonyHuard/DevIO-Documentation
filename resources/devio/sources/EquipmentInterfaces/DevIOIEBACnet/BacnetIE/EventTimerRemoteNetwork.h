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

#ifndef _bacnetie_EventTimerRemoteNetwork_h
#define _bacnetie_EventTimerRemoteNetwork_h

#include "BACnetIE/Event.h"
#include "BACnetIE/LayerStackId.h"
#include "BACnetIE/Address.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerRemoteNetwork : public Event, public DevIOTimerEvent
	{
		public:
			EventTimerRemoteNetwork(
				const LayerStackId & aLayerStackId,
				const Address::Net & aNet,
				const DevIOTimerEvent & timerEvent );

			const LayerStackId layerStackId;
			const Address::Net net;

		protected:
			virtual void process();
	};

} }

#endif // _bacnetie_EventTimerRemoteNetwork_h
