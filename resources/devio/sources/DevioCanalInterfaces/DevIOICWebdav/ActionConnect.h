//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ICWebd_ActionConnection_h_
#define _ICWebd_ActionConnection_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICWebd
{

	class ActionConnect : public Action
	{
		public:

			ActionConnect(Webdavdrv & webdrv, DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest);
			
		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result SubActionCheckDir();
			DevIOAutoRequest<DEVIO_SRV_CNX> m_connectionRequest;
	};

} }

#endif // _ICWebd_ActionConnection_h_
