//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "BACnetIE/Version.h"

namespace DevIO { namespace BACnetIE {

ProtocolVersion::ProtocolVersion(unsigned long aVersion, unsigned long aRevision)
	: version( aVersion )
	, revision( aRevision )
{
}

bool ProtocolVersion::operator==(const ProtocolVersion & rhs) const
{
	return version == rhs.version && revision == rhs.revision;
}

bool ProtocolVersion::operator<(const ProtocolVersion & rhs) const
{
	if ( version < rhs.version ) return true;
	if ( version > rhs.version ) return false;

	return revision < rhs.revision;
}

bool ProtocolVersion::operator>(const ProtocolVersion & rhs) const
{
	return rhs < *this;
}

bool ProtocolVersion::operator<=(const ProtocolVersion & rhs) const
{
	return *this < rhs || *this == rhs;
}

bool ProtocolVersion::operator>=(const ProtocolVersion & rhs) const
{
	return rhs < *this || rhs == *this;
}

} }
