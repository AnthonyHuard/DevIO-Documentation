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

#ifndef _TBoxie_EquipmentId_h_
#define _TBoxie_EquipmentId_h_

#include <string>

namespace DevIO { namespace TBoxIE
{

	class EquipmentId
	{
		public:
			EquipmentId(
				const std::string & aEquipmentAddress,
				const std::string & aEquipmentCallAddress
				);
		
			EquipmentId(
				const unsigned char * aEquipmentAddress,
				const unsigned char * aEquipmentCallAddress
				);
		
			EquipmentId(
				const char * aEquipmentAddress,
				const unsigned char * aEquipmentCallAddress
				);
		
			bool operator<(const EquipmentId & rhs) const;
			
			std::string equipmentAddress;
			std::string equipmentCallAddress;

		friend std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs);
	};

} }

#endif // _TBoxie_EquipmentId_h_
