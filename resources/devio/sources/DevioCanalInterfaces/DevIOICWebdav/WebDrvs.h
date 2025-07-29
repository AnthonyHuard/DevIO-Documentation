//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ICWebd_WebDrvs_h_
#define _ICWebd_WebDrvs_h_

#include "WebDrv.h"
#include "DevIoKitNonCopiable.h"
#include <map>

namespace DevIO { namespace ICWebd
{

	class WebDrvs;

	class WebDrvInListPtr : public Webdavdrv::Ptr
	{
		typedef Webdavdrv::Ptr BaseClass;

		public:
			WebDrvInListPtr(WebDrvs & aList, Webdavdrv::Ptr webdrv);
			void operator=(WebDrvInListPtr &rhs);

			WebDrvs & list;
	};

	class WebDrvs
	{
		private:
			typedef std::map<WebdavdrvId, Webdavdrv::Ptr> WebdrvMap;

		public:
			typedef WebdrvMap::iterator iterator;

			WebDrvInListPtr findOrCreate(const WebdavdrvId & id);
			WebDrvInListPtr find(const WebdavdrvId & id);
			bool exist();
			void erase(const WebdavdrvId & id);
			void clear();
			WebDrvInListPtr rename(const WebdavdrvId & id1, const WebdavdrvId & id2);
			iterator begin();
			iterator end();

		private:
			WebdrvMap m_webdrvs;
	};

	class WebDrvAutoErasePtr : private DevIONonCopiable
	{
		public:
			WebDrvAutoErasePtr(WebDrvInListPtr webdrv);
			~WebDrvAutoErasePtr();

			operator bool() const;
			Webdavdrv & operator*() const;
			Webdavdrv * operator->() const;
			void operator=(WebDrvInListPtr webdrv);

		private:
			WebDrvInListPtr m_webdrv;
	};

} }

#endif // _ICWebd_WebDrvs_h_
