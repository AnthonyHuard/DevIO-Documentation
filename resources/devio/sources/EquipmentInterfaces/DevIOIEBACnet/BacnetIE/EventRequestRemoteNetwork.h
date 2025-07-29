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

#ifndef _bacnetie_EventRequestRemoteNetwork_h
#define _bacnetie_EventRequestRemoteNetwork_h

#include "BACnetIE/Event.h"
#include "BACnetIE/LayerStackId.h"
#include "BACnetIE/Address.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement indiquant qu'une requête est prete à être
	/// envoyée vers un RemoteNetwork
	class EventRequestRemoteNetwork : public Event
	{
		public:
			EventRequestRemoteNetwork(
				const LayerStackId & aLayerStackId,
				const Address::Net & aNet );

			const LayerStackId layerStackId;
			const Address::Net net;

		protected:
			virtual void process();
	};

} }

#endif // _bacnetie_EventRequestRemoteNetwork_h
