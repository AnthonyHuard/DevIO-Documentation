//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _S7_EquipmentId_h_
#define _S7_EquipmentId_h_

namespace DevIO { namespace S7IE
{
	class EquipmentId
	{
		public:
			EquipmentId(
				const std::string & aEquipmentAddress,
				const std::string & aEquipmentCallAddress = ""
				);

			EquipmentId(
				const unsigned char * aEquipmentAddress,
				const unsigned char * aEquipmentCallAddress
				);

			bool operator<(const EquipmentId & rhs) const;

			std::string equipmentAddress;
			std::string equipmentCallAddress;

		friend std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs);
	};
} }

#endif