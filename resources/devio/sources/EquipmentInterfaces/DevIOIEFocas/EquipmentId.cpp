//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "EquipmentId.h"
#include <iostream>

namespace DevIO { namespace Focas {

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

bool EquipmentId::operator<(const EquipmentId & rhs) const
{
	int compare = equipmentAddress.compare( rhs.equipmentAddress );
	if ( compare < 0 ) return true;
	return false;
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	os	<< "<" << rhs.equipmentAddress;
	if (!rhs.equipmentCallAddress.empty())
		os	<< "/" << rhs.equipmentCallAddress;
	os	<< ">";
	return os;
}

} }
