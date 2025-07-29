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

#include "stdafx.h"
#include "IESintonyEquipmentId.h"

IESintonyEquipmentId::IESintonyEquipmentId(
	unsigned char * pszChannelInterface,
	unsigned char * pszChannelAddress,
	unsigned char * pszEquipmentCallAddress
	)
	: channelInterface( (const char *) pszChannelInterface )
	, channelAddress( (const char *) pszChannelAddress )
	, equipmentCallAddress( (const char *) pszEquipmentCallAddress )
{
}

bool IESintonyEquipmentId::operator<(const IESintonyEquipmentId & rhs) const
{
	int compare = channelInterface.compare( rhs.channelInterface );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = channelAddress.compare( rhs.channelAddress );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = equipmentCallAddress.compare( rhs.equipmentCallAddress );
	if ( compare < 0 ) return true;
	return false;
}
