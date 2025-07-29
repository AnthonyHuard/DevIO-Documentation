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

#ifndef _trsiiie_EventIncomingCall_h
#define _trsiiie_EventIncomingCall_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"
#include "ActionCommutTrsII.h"
#include "ActionIdent.h"
#include "ActionAcces.h"
#include "Action.h"

namespace DevIO { namespace TrsIIIE {


class EventIncomingCall : public Event
{
	public:
		EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_SEND> channelData);
		
		const DevIOAutoRequest<DEVIO_SRV_SEND> data;
	
	protected:
		virtual void process();
		void trace();
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
};

}}

#endif
