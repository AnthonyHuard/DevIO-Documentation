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

#ifndef _bacnetie_EventChannelIP_h
#define _bacnetie_EventChannelIP_h

#include "BACnetIE/Event.h"
#include "BACnetIE/LayerStackId.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance du canal IP
	class EventChannelIP : public Event
	{
		public:
			EventChannelIP(	
				const LayerStackId & aLayerStackId,
				const std::string & aSource,
				const unsigned short aActualPort,
				const std::string & aData );

			const LayerStackId layerStackId;
			const std::string source;
			const std::string data;
			const unsigned short actualPort;

		protected:
			virtual void process();
	};

} }

#endif // _bacnetie_EventChannelIP_h
