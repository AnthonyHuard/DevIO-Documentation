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

#ifndef IESintonyEquipmentId_h
#define IESintonyEquipmentId_h

#include <string>

class IESintonyEquipmentId
{
	public:
		IESintonyEquipmentId();
		
		IESintonyEquipmentId(
			unsigned char * pszChannelInterface,
			unsigned char * pszChannelAddress,
			unsigned char * pszEquipmentCallAddress
			);
	
		bool operator<(const IESintonyEquipmentId & rhs) const;
		
		std::string channelInterface;
		std::string channelAddress;
		std::string equipmentCallAddress;
};

#endif // IESintonyEquipmentId_h
