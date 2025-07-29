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

#include "TBoxIE/hFileAlternateChannelId.h"
#include <iostream>

namespace DevIO { namespace TBoxIE {

FileAlternateChannelId::FileAlternateChannelId(
	const std::string & aChannelInterface,
	const std::string & aChannelAddress,
	const std::string & aEquipmentCallAddress
	)
	: channelInterface( aChannelInterface) 
	, channelAddress( aChannelAddress )
	, equipmentCallAddress( aEquipmentCallAddress )
{
}

FileAlternateChannelId::FileAlternateChannelId(
	const unsigned char * aChannelInterface,
	const unsigned char * aChannelAddress,
	const unsigned char * aEquipmentCallAddress
	)
	: channelInterface( reinterpret_cast<const char *>(aChannelInterface))
	, channelAddress( reinterpret_cast<const char *>(aChannelAddress) )
	, equipmentCallAddress( reinterpret_cast<const char *>(aEquipmentCallAddress) )
{
}

FileAlternateChannelId::FileAlternateChannelId(
	const char * aChannelInterface,
	const char * aChannelAddress,
	const unsigned char * aEquipmentCallAddress
	)
	: channelInterface( aChannelInterface)
	, channelAddress( aChannelAddress )
	, equipmentCallAddress( reinterpret_cast<const char *>(aEquipmentCallAddress) )
{
}

bool FileAlternateChannelId::operator<(const FileAlternateChannelId & rhs) const
{
	int compare = channelAddress.compare( rhs.channelAddress );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = equipmentCallAddress.compare( rhs.equipmentCallAddress );
	if ( compare < 0 ) return true;
	return false;
}

std::ostream & operator<<(std::ostream & os, const FileAlternateChannelId & rhs)
{
	os	<< "channelInterface=" << rhs.channelInterface
		<< "channelAddress=" << rhs.channelAddress
		<< ", equipmentCallAddress=" << rhs.equipmentCallAddress;
	return os;
}

} }
