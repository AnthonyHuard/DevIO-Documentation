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

#ifndef _bacnetie_EquipmentId_h_
#define _bacnetie_EquipmentId_h_

#include <string>

namespace DevIO { namespace BACnetIE
{

	class EquipmentId
	{
		public:
			EquipmentId(const std::string & aEquipmentAddress);
			EquipmentId(const unsigned char * aEquipmentAddress);
			EquipmentId(const char * aEquipmentAddress);
		
			bool operator<(const EquipmentId & rhs) const;

			void getNatAndDeviceAddress(std::string & natIP, std::string & deviceAddress) const;
			std::string getNatIP() const;
			std::string getDeviceAddress(bool sc = false) const;
			
			const std::string equipmentAddress;

		friend std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs);
	};

} }

#endif // _bacnetie_EquipmentId_h_
