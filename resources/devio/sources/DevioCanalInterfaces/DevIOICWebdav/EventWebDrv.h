//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ICWebd_EventWebDrv_h
#define _ICWebd_EventWebDrv_h

#include "Event.h"
#include "WebDrvId.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICWebd
{

	class EventWebDrv : public Event
	{
		public:
			enum Kind
			{
				Read,
				ReadWithData,
				Write,
				Accept,
				Connect,
				Close
			};

			EventWebDrv( Kind k, const WebdavdrvId& id, int e );
			EventWebDrv( Kind k, const WebdavdrvId& id, const std::string &d );
			virtual void clean();

			Kind kind;
			int error;
			WebdavdrvId webdrvId;
			std::string data;
			
		protected:
			virtual void process();
	};

} }

#endif // _ICWebd_EventWebDrv_h
