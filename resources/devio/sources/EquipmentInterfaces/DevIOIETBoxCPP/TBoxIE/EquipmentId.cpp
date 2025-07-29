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

#include "TBoxIE/EquipmentId.h"
#include <iostream>

namespace DevIO { namespace TBoxIE {

EquipmentId::EquipmentId(
	const std::string & aEquipmentAddress,
	const std::string & aEquipmentCallAddress
	)
	: equipmentAddress( aEquipmentAddress )
	, equipmentCallAddress( aEquipmentCallAddress )
{
}

EquipmentId::EquipmentId(
	const unsigned char * aEquipmentAddress,
	const unsigned char * aEquipmentCallAddress
	)
	: equipmentAddress( reinterpret_cast<const char *>(aEquipmentAddress) )
	, equipmentCallAddress( reinterpret_cast<const char *>(aEquipmentCallAddress) )
{
}

EquipmentId::EquipmentId(
	const char * aEquipmentAddress,
	const unsigned char * aEquipmentCallAddress
	)
	: equipmentAddress( aEquipmentAddress )
	, equipmentCallAddress( reinterpret_cast<const char *>(aEquipmentCallAddress) )
{
}

bool EquipmentId::operator<(const EquipmentId & rhs) const
{
	int compare = equipmentAddress.compare( rhs.equipmentAddress );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = equipmentCallAddress.compare( rhs.equipmentCallAddress );
	if ( compare < 0 ) return true;
	return false;
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	os	<< "equipmentAddress=" << rhs.equipmentAddress
		<< ", equipmentCallAddress=" << rhs.equipmentCallAddress;
	return os;
}

} }
