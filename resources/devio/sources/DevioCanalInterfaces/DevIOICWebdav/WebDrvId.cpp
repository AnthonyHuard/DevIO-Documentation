//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "WebDrvId.h"
#include <iostream>

namespace DevIO { namespace ICWebd {

WebdavdrvId::WebdavdrvId(
	const std::string & aCallAddress
	)
	: callAddress( aCallAddress )
{
}

WebdavdrvId::WebdavdrvId(
	const unsigned char * aCallAddress
	)
	: callAddress( reinterpret_cast<const char *>(aCallAddress) )
{
}

bool WebdavdrvId::operator<(const WebdavdrvId & rhs) const
{
	int compare = callAddress.compare( rhs.callAddress );
	if ( compare < 0 ) return true;
	return false;
}

bool WebdavdrvId::operator==(const WebdavdrvId & rhs) const
{
	return callAddress == rhs.callAddress;
}

std::ostream & operator<<(std::ostream & os, const WebdavdrvId & rhs)
{
	os	<< "<" << rhs.callAddress << ">";
	return os;
}

} }
