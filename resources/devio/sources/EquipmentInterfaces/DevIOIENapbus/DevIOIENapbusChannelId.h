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

#ifndef DevIOIENapbusChannelId_h
#define DevIOIENapbusChannelId_h

#include <string>

class DevIOIENapbusChannelId
{
	public:
		DevIOIENapbusChannelId();
		
		DevIOIENapbusChannelId(
			const std::string & szChannelInterface,
			const std::string & szChannelAddress,
			const std::string & szCallAddress
			);
	
		DevIOIENapbusChannelId(
			const unsigned char * pszChannelInterface,
			const unsigned char * pszChannelAddress,
			const unsigned char * pszCallAddress
			);
	
		DevIOIENapbusChannelId(
			const char * pszChannelInterface,
			const unsigned char * pszChannelAddress,
			const unsigned char * pszCallAddress
			);
	
		bool operator<(const DevIOIENapbusChannelId & rhs) const;
		
		std::string channelInterface;
		std::string channelAddress;
		std::string callAddress;
		bool useCallAdd;
};

#endif // DevIOIENapbusChannelId_h
