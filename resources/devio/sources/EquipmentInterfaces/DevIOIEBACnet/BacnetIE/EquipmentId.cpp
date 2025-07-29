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
   #pragma warning( disable : 4786 4275 )
#endif

#include "BACnetIE/EquipmentId.h"
#include "BACnetIE/Address.h"
#include <boost/regex.hpp>

namespace DevIO { namespace BACnetIE {

EquipmentId::EquipmentId(const std::string & aEquipmentAddress)
	: equipmentAddress( aEquipmentAddress )
{
}

EquipmentId::EquipmentId(const unsigned char * aEquipmentAddress)
	: equipmentAddress( reinterpret_cast<const char *>(aEquipmentAddress) )
{
}

EquipmentId::EquipmentId(const char * aEquipmentAddress)
	: equipmentAddress( aEquipmentAddress )
{
}

bool EquipmentId::operator<(const EquipmentId & rhs) const
{
	int compare = equipmentAddress.compare( rhs.equipmentAddress );
	if ( compare < 0 ) return true;
	return false;
}

void EquipmentId::getNatAndDeviceAddress(std::string & natIP, std::string & deviceAddress) const
{
	static const boost::regex natAndDeviceFilter("(?:(\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+)/)?(.*)");

	natIP = "";
	deviceAddress = "";

	boost::smatch what;
	if ( !boost::regex_match(equipmentAddress, what, natAndDeviceFilter) )
		throw ErrorBadIpAddress("Error: bad NAT address: %s") % equipmentAddress;

	if ( what[1].matched )
	{
		natIP += static_cast<char>(Address::ipComponentToInt( what[1], 0xFF ));
		natIP += static_cast<char>(Address::ipComponentToInt( what[2], 0xFF ));
		natIP += static_cast<char>(Address::ipComponentToInt( what[3], 0xFF ));
		natIP += static_cast<char>(Address::ipComponentToInt( what[4], 0xFF ));
	}

	deviceAddress = what[5];
}

std::string EquipmentId::getNatIP() const
{
	std::string natIP, unused;
	getNatAndDeviceAddress(natIP, unused);
	return natIP;
}

std::string EquipmentId::getDeviceAddress(bool sc) const
{
	std::string deviceAddress, unused;
	bool dUnused, rUnsued;
	if (sc)
		deviceAddress = equipmentAddress;
	else
		getNatAndDeviceAddress(unused, deviceAddress);
	return deviceAddress;
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	os << rhs.equipmentAddress;
	return os;
}

} }
