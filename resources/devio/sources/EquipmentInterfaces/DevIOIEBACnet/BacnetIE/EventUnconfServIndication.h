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

#ifndef _bacnetie_EventUnconfServIndication_h
#define _bacnetie_EventUnconfServIndication_h

#include "BACnetIE/Event.h"
#include "BACnetIE/LayerStackId.h"
#include "BACnetIE/Address.h"
#include "BACnetIE/FixedPartApdu.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement UNCONF_SERV_indication
	class EventUnconfServIndication : public Event
	{
		public:
			EventUnconfServIndication(
				const LayerStackId & aLayerStackId,
				const Address & aSource,
				const BACnetUnconfirmedRequestPdu & unconfirmedRequestPdu
				);

			const LayerStackId layerStackId;
			const Address source;
			const ASN::BACnetUnconfirmedServiceChoice::ValueType serviceChoice;
			const std::string serviceRequest;

		protected:
			virtual void process();
			void trace();
	};

} }

#endif // _bacnetie_EventUnconfServIndication_h
