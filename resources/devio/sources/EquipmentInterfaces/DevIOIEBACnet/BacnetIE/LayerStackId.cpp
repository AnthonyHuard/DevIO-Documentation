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

#ifdef _MSC_VER
   #pragma warning( disable : 4786 )
#endif

#include "BACnetIE/LayerStackId.h"
#include "BACnetIE/Address.h"

namespace DevIO { namespace BACnetIE {

LayerStackId LayerStackId::Local("");

LayerStackId::LayerStackId(const std::string & aNatAddress, std::string urlEndpoint)
	: m_natAddress( aNatAddress )
	, m_urlEndpoint( urlEndpoint )
{
}

bool LayerStackId::operator<(const LayerStackId & rhs) const
{
	int compare = m_urlEndpoint.compare(rhs.m_urlEndpoint);
	if (compare < 0) return true;
	if (compare > 0) return false;

	return m_natAddress < rhs.m_natAddress;
}

bool LayerStackId::operator==(const LayerStackId & rhs) const
{
	bool compare = m_urlEndpoint == rhs.m_urlEndpoint;
	if (!compare) return false;

	return m_natAddress == rhs.m_natAddress;
}

bool LayerStackId::operator!=(const LayerStackId & rhs) const
{
	return !(*this == rhs);
}

std::ostream & operator<<(std::ostream & os, const LayerStackId & rhs)
{
	if (!rhs.m_urlEndpoint.empty())
	{
		os << "SC";
	}
	else if ( rhs == LayerStackId::Local )
	{
		os << "Direct";
	}
	else if(!rhs.m_natAddress.empty())
	{
		os << "NAT:";
		Address::writeAdrTo(os, rhs.m_natAddress);
	}

	return os;
}

} }
