//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ICWebd_ActionDeconnect_h_
#define _ICWebd_ActionDeconnect_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICWebd
{

	class ActionDeconnect : public Action
	{
		public:
			ActionDeconnect(Webdavdrv & webdrv, DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			DevIOAutoRequest<DEVIO_SRV_CNX> m_disconnectionRequest;

	};

	class ActionDeconnectOnTimeout : public Action
	{
		public:
			ActionDeconnectOnTimeout(Webdavdrv & webdrv);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

	};

} }

#endif // _ICWebd_ActionDeconnect_h_
