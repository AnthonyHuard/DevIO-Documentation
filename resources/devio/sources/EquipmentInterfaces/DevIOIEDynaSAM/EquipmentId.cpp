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
   #pragma warning( disable : 4251 4275 )
#endif

#include "EquipmentId.h"
#include "Interface.h"

namespace DevIO { namespace DynaSAMIE {

EquipmentId::EquipmentId(
	const std::string & aChannelInterface,
	const std::string & aChannelAddress,
	const std::string & aEquipmentAddress,
	const std::string & aEquipmentCallAddress,
	long h

	)
	: channelInterface( aChannelInterface )
	, channelAddress( aChannelAddress )
	, equipmentAddress( aEquipmentAddress )
	, equipmentCallAddress( aEquipmentCallAddress )
	, handle(h)
{
}

EquipmentId::EquipmentId(
	const unsigned char * aChannelInterface,
	const unsigned char * aChannelAddress,
	const unsigned char * aEquipmentAddress,
	const unsigned char * aEquipmentCallAddress,
	long h
	)
	: channelInterface( reinterpret_cast<const char *>(aChannelInterface) )
	, channelAddress( reinterpret_cast<const char *>(aChannelAddress) )
	, equipmentAddress( reinterpret_cast<const char *>(aEquipmentAddress) )
	, equipmentCallAddress( reinterpret_cast<const char *>(aEquipmentCallAddress) )
	, handle(h)
{
}

bool EquipmentId::operator<(const EquipmentId & rhs) const
{
	if (!Interface::global().checkCallAddress())
		return equipmentAddress.compare( rhs.equipmentAddress ) < 0;

	int compare = equipmentAddress.compare( rhs.equipmentAddress );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;
	
	return _stricmp(equipmentCallAddress.c_str(), rhs.equipmentCallAddress.c_str()) < 0;
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	os	<< "[<" << rhs.equipmentAddress << "><" << rhs.equipmentCallAddress << "," << rhs.handle << ">]";
	return os;
}

} }
