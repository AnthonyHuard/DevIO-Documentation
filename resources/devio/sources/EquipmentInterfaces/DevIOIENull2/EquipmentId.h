//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _null_EquipmentId_h_
#define _null_EquipmentId_h_

#include <string>

namespace DevIO { namespace IENull
{

	class EquipmentId
	{
		public:
			EquipmentId(
				const std::string & aChannelAddress,
				const std::string & aEquipmentCallAddress,
				const std::string & aChannelInterface,
				const std::string & aEquipmentAddress
				);

			EquipmentId(
				const unsigned char * aChannelAddress,
				const unsigned char * aEquipmentCallAddress,
				const unsigned char * aChannelInterface,
				const unsigned char * aEquipmentAddress
				);

			bool operator<(const EquipmentId & rhs) const;

			std::string channelAddress;
			std::string equipmentCallAddress;
			std::string channelInterface;
			std::string equipmentAddress;

		friend std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs);
	};

} }

#endif // _trsiiie_EquipmentId_h_
