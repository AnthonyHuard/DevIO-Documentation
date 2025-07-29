//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_SocketId_h_
#define _icsocket_SocketId_h_

#include <string>

namespace DevIO { namespace ICSocket
{

	class SocketId
	{
		public:
			SocketId() : handle(0) {}
			SocketId(
				const std::string & aCallAddress,
				long h = 0
				);

			SocketId(
				const unsigned char * aCallAddress,
				long h = 0
				);

			bool operator<(const SocketId & rhs) const;
			bool operator==(const SocketId & rhs) const;

			std::string callAddress;
			long handle;

		friend std::ostream & operator<<(std::ostream & os, const SocketId & rhs);
	};

} }

#endif // _icsocket_SocketId_h_
