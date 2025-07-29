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

#ifndef _bacnetie_EventChannel_h
#define _bacnetie_EventChannel_h

#include "BACnetIE/Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un canal
	class EventChannel : public Event
	{
		public:
			EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData);
			
			bool isOk() const;
			bool isIncomingCall() const;
			bool isDisconnection() const;
			bool isError() const;
			
			const DevIOAutoRequest<DEVIO_SRV_SEND> data;
		
		protected:
			virtual void process();
			void trace();
			static const char * channelStatusToText(USHORT channelStatus);
	};

} }

#endif // _bacnetie_EventChannel_h
