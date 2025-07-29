//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_SocketId_h_
#define _icnull2_SocketId_h_

#include <string>

namespace DevIO { namespace ICNull2
{

	class SocketNullId
	{
		public:
			SocketNullId(
				const std::string & aCallAddress
				);

			SocketNullId(
				const unsigned char * aCallAddress
				);

			bool operator<(const SocketNullId & rhs) const;
			bool operator==(const SocketNullId & rhs) const;

			std::string callAddress;

		friend std::ostream & operator<<(std::ostream & os, const SocketNullId & rhs);
	};

} }

#endif // _icsocket_SocketId_h_