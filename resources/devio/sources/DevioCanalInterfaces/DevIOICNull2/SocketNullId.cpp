//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifdef _MSC_VER
#pragma warning( disable : 4786 4275 4503 4355 4251)
#endif

#include "SocketNullId.h"
#include <iostream>

namespace DevIO { namespace ICNull2 {

SocketNullId::SocketNullId(
	const std::string & aCallAddress
	)
	: callAddress( aCallAddress )
{
}

SocketNullId::SocketNullId(
	const unsigned char * aCallAddress
	)
	: callAddress( reinterpret_cast<const char *>(aCallAddress) )
{
}

bool SocketNullId::operator<(const SocketNullId & rhs) const
{
	int compare = callAddress.compare( rhs.callAddress );
	if ( compare < 0 ) return true;
	return false;
}

bool SocketNullId::operator==(const SocketNullId & rhs) const
{
	return callAddress == rhs.callAddress;
}

std::ostream & operator<<(std::ostream & os, const SocketNullId & rhs)
{
	os	<< "<" << rhs.callAddress << ">";
	return os;
}

} }
