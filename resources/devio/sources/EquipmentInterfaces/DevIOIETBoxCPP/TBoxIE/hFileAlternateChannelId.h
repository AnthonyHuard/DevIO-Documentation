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

#ifndef _TBoxie_hFileAlternateChannelId_h_
#define _TBoxie_hFileAlternateChannelId_h_

#include <string>

namespace DevIO { namespace TBoxIE
{

	class FileAlternateChannelId
	{
		public:
			FileAlternateChannelId(
				const std::string & aChannelInterface,
				const std::string & aChannelAddress,
				const std::string & aEquipmentCallAddress
				);
		
			FileAlternateChannelId(
				const unsigned char * aChannelInterface,
				const unsigned char * aChannelAddress,
				const unsigned char * aEquipmentCallAddress
				);
		
			FileAlternateChannelId(
				const char * aChannelInterface,
				const char * aChannelAddress,
				const unsigned char * aEquipmentCallAddress
				);
		
			bool operator<(const FileAlternateChannelId & rhs) const;
			
			std::string channelInterface;
			std::string channelAddress;
			std::string equipmentCallAddress;

		friend std::ostream & operator<<(std::ostream & os, const FileAlternateChannelId & rhs);
	};

} }

#endif // _TBoxie_FileAlternateChannelId_h_
