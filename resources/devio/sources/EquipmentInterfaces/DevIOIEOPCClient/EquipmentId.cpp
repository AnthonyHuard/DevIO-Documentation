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

namespace DevIO { namespace IEOpcClient {

EquipmentId::EquipmentId( const std::string & aEquipmentAddress )
	: equipmentAddress( aEquipmentAddress )
{
}

EquipmentId::EquipmentId( const unsigned char * aEquipmentAddress )
	: equipmentAddress( reinterpret_cast<const char *>(aEquipmentAddress) )
{
}

bool EquipmentId::operator<(const EquipmentId & rhs) const
{
	int compare = equipmentAddress.compare( rhs.equipmentAddress );
	if ( compare < 0 ) return true;
	else return false;
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	os	<< "<" << rhs.equipmentAddress << ">";
	return os;
}

} }
