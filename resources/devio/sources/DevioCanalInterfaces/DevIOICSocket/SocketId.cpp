//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifdef _MSC_VER
#pragma warning( disable : 4251 )
#endif

#include "SocketId.h"
#include <iostream>

namespace DevIO { namespace ICSocket {

SocketId::SocketId(
	const std::string & aCallAddress,
	long h
	)
	: callAddress( aCallAddress )
	, handle(h)
{
}

SocketId::SocketId(
	const unsigned char * aCallAddress,
	long h
	)
	: callAddress( reinterpret_cast<const char *>(aCallAddress) )
	, handle(h)
{
}

bool SocketId::operator<(const SocketId & rhs) const
{
	int compare = callAddress.compare( rhs.callAddress );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	return handle < rhs.handle;
}

bool SocketId::operator==(const SocketId & rhs) const
{
	return callAddress == rhs.callAddress && handle == rhs.handle;
}

std::ostream & operator<<(std::ostream & os, const SocketId & rhs)
{
	os	<< "<" << rhs.callAddress << "," << rhs.handle << ">";
	return os;
}

} }
