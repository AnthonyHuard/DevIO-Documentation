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

#ifndef _hs_technik_EventChannel_h
#define _hs_technik_EventChannel_h

#include "Event.h"
#include <DevIoKitAutoRequest.h>
#include "EquipmentId.h"

#include <vector>

namespace DevIO { namespace HSTechnikIE {

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance d'un canal
	class EventChannel : public Event
	{
		public:
			typedef std::vector<std::string> TelegramIds;
			static const TelegramIds telegramIds;

			EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData);
			EventChannel(const EquipmentId& id);

			bool isOk() const;
			bool isIncomingCall() const;
			bool isDisconnection() const;
			bool isError() const;

			USHORT channelStatus() const;

			const DevIOAutoRequest<DEVIO_SRV_SEND> data;
			EquipmentId equipmentId;

		protected:
			virtual void process();
			void trace();
	};
}}

#endif
