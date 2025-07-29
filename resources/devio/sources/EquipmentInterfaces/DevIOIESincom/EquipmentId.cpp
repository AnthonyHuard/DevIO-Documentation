//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "EquipmentId.h"
#include <iostream>

namespace DevIO { namespace Sincom {

EquipmentId::EquipmentId(
	const std::string & aEquipmentAddress,
	const std::string & aEquipmentCallAddress,
	const std::string & aVersion
	)
	: equipmentAddress( aEquipmentAddress )
	, equipmentCallAddress( aEquipmentCallAddress )
	, version( aVersion )
{
}

EquipmentId::EquipmentId(
	const unsigned char * aEquipmentAddress,
	const unsigned char * aEquipmentCallAddress,
	const std::string & aVersion
	)
	: equipmentAddress( reinterpret_cast<const char *>(aEquipmentAddress) )
	, equipmentCallAddress( reinterpret_cast<const char *>(aEquipmentCallAddress) )
	, version(aVersion)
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
		os	<< "/" << rhs.equipmentCallAddress << "/" << rhs.version;
	os	<< ">";
	return os;
}

} }
