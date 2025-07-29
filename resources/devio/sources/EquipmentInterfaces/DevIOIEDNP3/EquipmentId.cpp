//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "EquipmentId.h"

namespace DevIO { namespace DNP3IE {

EquipmentId::EquipmentId(
	const std::string & aEquipmentAddress,
	const std::string & aEquipmentCallAddress

)
	: equipmentAddress(aEquipmentAddress)
	, equipmentCallAddress(aEquipmentCallAddress)
{
}

EquipmentId::EquipmentId(
	const unsigned char * aEquipmentAddress,
	const unsigned char * aEquipmentCallAddress
)
	: equipmentAddress(reinterpret_cast<const char *>(aEquipmentAddress))
	, equipmentCallAddress(reinterpret_cast<const char *>(aEquipmentCallAddress))
{
}

bool EquipmentId::operator<(const EquipmentId & rhs) const
{
	int compare = _stricmp(equipmentCallAddress.c_str(), rhs.equipmentCallAddress.c_str());
	if (compare < 0) return true;
	if (compare > 0) return false;

	compare = _stricmp(equipmentAddress.c_str(), rhs.equipmentAddress.c_str());
	if (compare < 0) return true;

	return false;
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	if (rhs.equipmentCallAddress.empty())
		os << "[<" << rhs.equipmentAddress << ">]";
	else
		os << "[<" << rhs.equipmentAddress << "><" << rhs.equipmentCallAddress << ">]";
	return os;
}
}}
