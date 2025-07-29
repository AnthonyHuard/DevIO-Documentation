//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "EquipmentId.h"

namespace DevIO { namespace LoRaWANIE {

EquipmentId::EquipmentId(
	const std::string & aChannelInterface,
	const std::string & aChannelAddress,
	const std::string & aEquipmentAddress,
	const std::string & aEquipmentCallAddress

	)
	: channelInterface( aChannelInterface )
	, channelAddress( aChannelAddress )
	, equipmentAddress( aEquipmentAddress )
	, equipmentCallAddress( aEquipmentCallAddress )
{
}

EquipmentId::EquipmentId(
	const unsigned char * aChannelInterface,
	const unsigned char * aChannelAddress,
	const unsigned char * aEquipmentAddress,
	const unsigned char * aEquipmentCallAddress
	)
	: channelInterface( reinterpret_cast<const char *>(aChannelInterface) )
	, channelAddress( reinterpret_cast<const char *>(aChannelAddress) )
	, equipmentAddress( reinterpret_cast<const char *>(aEquipmentAddress) )
	, equipmentCallAddress( reinterpret_cast<const char *>(aEquipmentCallAddress) )
{
}

bool EquipmentId::operator<(const EquipmentId & rhs) const
{
	int compare = channelInterface.compare( rhs.channelInterface );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;
	
	compare = channelAddress.compare( rhs.channelAddress );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	/*compare = _stricmp(equipmentCallAddress.c_str(), rhs.equipmentCallAddress.c_str());
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;*/

	compare = _stricmp(equipmentAddress.c_str(), rhs.equipmentAddress.c_str());
	if ( compare < 0 ) return true;

	return false;
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	if(rhs.equipmentAddress.empty())
		os	<< "[<" << rhs.channelInterface << "><" << rhs.channelAddress
			<< "><" << rhs.equipmentCallAddress << ">]";
	else
		os	<< "[<" << rhs.channelInterface << "><" << rhs.channelAddress
			<< "><" << rhs.equipmentAddress << "><" << rhs.equipmentCallAddress << ">]";
	return os;
}

} }
