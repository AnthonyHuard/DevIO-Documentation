//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _hs_technik_EquipmentId_h_
#define _hs_technik_EquipmentId_h_

#include <string>

namespace DevIO { namespace HSTechnikIE
{

	class EquipmentId
	{
		public:
			EquipmentId() {}
			EquipmentId(
				const std::string & aChannelInterface,
				const std::string & aChannelAddress,
				const std::string & aEquipmentAddress,
				const std::string & aEquipmentCallAddress,
				long h = 0
				);

			EquipmentId(
				const unsigned char * aChannelInterface,
				const unsigned char * aChannelAddress,
				const unsigned char * aEquipmentAddress,
				const unsigned char * aEquipmentCallAddress,
				long h = 0
				);

			bool operator<(const EquipmentId & rhs) const;

			std::string channelInterface;
			std::string channelAddress;
			std::string equipmentAddress;
			std::string equipmentCallAddress;
			long handle;

		friend std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs);
	};

} }

#endif // _trsiiie_EquipmentId_h_
