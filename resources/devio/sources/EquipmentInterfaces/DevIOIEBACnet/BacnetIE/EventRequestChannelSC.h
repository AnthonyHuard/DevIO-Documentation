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

#ifndef _bacnetie_EventRequestChannelSC_h
#define _bacnetie_EventRequestChannelSC_h

#include "BACnetIE/Event.h"
#include "BACnetIE/Equipment.h"

namespace DevIO { namespace BACnetIE
{
	class EventRequestChannelSC : public Event
	{
		public:
			EventRequestChannelSC(
				const std::string& aEquipmentAddress,
				const std::string& aData,
				const std::string& aSource);

			const std::string equipmentAddress;
			const std::string data;
			const std::string source;

		protected:
			virtual void process();
	};

} }

#endif // _bacnetie_EventRequestChannelSC_h
