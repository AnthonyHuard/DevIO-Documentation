//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "EquipmentId.h"

namespace DevIO { namespace ObjeniousIE {

EquipmentId::EquipmentId(const std::string & aEquipmentAddress)
	:equipmentAddress( aEquipmentAddress )
{
}

EquipmentId::EquipmentId(const unsigned char * aEquipmentAddress)
	:equipmentAddress( reinterpret_cast<const char *>(aEquipmentAddress) )
{
}

bool EquipmentId::operator<(const EquipmentId & rhs) const
{
	int compare = _stricmp(equipmentAddress.c_str(), rhs.equipmentAddress.c_str());
	if ( compare < 0 ) return true;
	return false;
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	os	<< rhs.equipmentAddress;
	return os;
}

} }
