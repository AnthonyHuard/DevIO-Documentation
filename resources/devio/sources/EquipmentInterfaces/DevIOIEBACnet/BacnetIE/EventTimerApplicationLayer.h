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

#ifndef _bacnetie_EventTimerApplicationLayer_h
#define _bacnetie_EventTimerApplicationLayer_h

#include "BACnetIE/Event.h"
#include "BACnetIE/LayerStackId.h"
#include "BACnetIE/ApplicationLayerTsm.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimerApplicationLayer : public Event, public DevIOTimerEvent
	{
		public:
			EventTimerApplicationLayer(
				const LayerStackId & aLayerStackId,
				const ApplicationLayerTsm::Id & aTsmId,
				const DevIOTimerEvent & timerEvent );

			const LayerStackId layerStackId;
			const ApplicationLayerTsm::Id tsmId;

		protected:
			virtual void process();
	};

} }

#endif // _bacnetie_EventTimerApplicationLayer_h
