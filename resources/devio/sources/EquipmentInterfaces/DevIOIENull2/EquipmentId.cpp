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

#include "EquipmentId.h"
#include <iostream>

namespace DevIO { namespace IENull {

EquipmentId::EquipmentId(
	const std::string & aChannelAddress,
	const std::string & aEquipmentCallAddress,
	const std::string & aChannelInterface,
	const std::string & aEquipmentAddress

	)
	: channelAddress( aChannelAddress )
	, equipmentCallAddress( aEquipmentCallAddress )
	, channelInterface( aChannelInterface )
	, equipmentAddress( aEquipmentAddress )
{
}

EquipmentId::EquipmentId(
	const unsigned char * aChannelAddress,
	const unsigned char * aEquipmentCallAddress,
	const unsigned char * aChannelInterface,
	const unsigned char * aEquipmentAddress
	)
	: channelAddress( reinterpret_cast<const char *>(aChannelAddress) )
	, equipmentCallAddress( reinterpret_cast<const char *>(aEquipmentCallAddress) )
	, channelInterface( reinterpret_cast<const char *>(aChannelInterface) )
	, equipmentAddress( reinterpret_cast<const char *>(aEquipmentAddress) )
{
}

bool EquipmentId::operator<(const EquipmentId & rhs) const
{
	int compare = channelAddress.compare( rhs.channelAddress );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = channelInterface.compare( rhs.channelInterface );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = equipmentAddress.compare( rhs.equipmentAddress );
	if ( compare < 0 ) return true;
	return false;
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	os	<< "<" << rhs.channelAddress
		<< "><" << rhs.channelInterface << "><" << rhs.equipmentCallAddress 
		<< "><" << rhs.equipmentAddress << ">";
	return os;
}

} }
