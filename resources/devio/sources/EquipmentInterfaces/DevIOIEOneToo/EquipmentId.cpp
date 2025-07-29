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

namespace DevIO { namespace OneTooIE {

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
	if (Interface::global().ignoreCallAddress())
	{
		if (equipmentAddress.empty() || rhs.equipmentAddress.empty())
			return equipmentCallAddress.compare( rhs.equipmentCallAddress ) < 0;
		return equipmentAddress.compare( rhs.equipmentAddress ) < 0;
	}
	else
	{
		int compare = channelInterface.compare( rhs.channelInterface );
		if ( compare < 0 ) return true;
		if ( compare > 0 ) return false;
	
		compare = channelAddress.compare( rhs.channelAddress );
		if ( compare < 0 ) return true;
		if ( compare > 0 ) return false;


		compare = _stricmp(equipmentCallAddress.c_str(), rhs.equipmentCallAddress.c_str());
	//	compare = equipmentCallAddress.compare( rhs.equipmentCallAddress );
		if ( compare < 0 ) return true;
		return false;
	}
}

std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs)
{
	os	<< "[" 
//		<< "<" << rhs.channelInterface << "><" << rhs.channelAddress << ">"
		<< "<" << rhs.equipmentAddress << "><" << rhs.equipmentCallAddress << ">""]";
	return os;
}

} }
