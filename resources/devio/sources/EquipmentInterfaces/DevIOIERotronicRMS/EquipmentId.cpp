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

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "stdafx.h"
#include "EquipmentId.h"

namespace DevIO { namespace rotronicRMSIE {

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
	int compare = equipmentAddress.compare( rhs.equipmentAddress );
	if ( compare < 0 ) return true;
	return false;
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	os	<< rhs.equipmentAddress;
	return os;
}
}}