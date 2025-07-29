//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ICWebd_SocketId_h_
#define _ICWebd_SocketId_h_

#include <string>

namespace DevIO { namespace ICWebd
{

	class WebdavdrvId
	{
		public:
			WebdavdrvId(
				const std::string & aCallAddress
				);

			WebdavdrvId(
				const unsigned char * aCallAddress
				);

			bool operator<(const WebdavdrvId & rhs) const;
			bool operator==(const WebdavdrvId & rhs) const;

			std::string callAddress;

		friend std::ostream & operator<<(std::ostream & os, const WebdavdrvId & rhs);
	};

} }

#endif // _ICWebd_SocketId_h_