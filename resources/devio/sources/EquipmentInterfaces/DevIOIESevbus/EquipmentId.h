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

#ifndef _SevbusIE_EquipmentId_h_
#define _SevbusIE_EquipmentId_h_

#include <string>

namespace DevIO { namespace SevbusIE
{

	class EquipmentId
	{
		public:
			EquipmentId() {}
			EquipmentId(
				const std::string & aChannelInterface,
				const std::string & aChannelAddress,
				const std::string & aEquipmentAddress
				);

			EquipmentId(
				const unsigned char * aChannelInterface,
				const unsigned char * aChannelAddress,
				const unsigned char * aEquipmentAddress
				);

			bool operator<(const EquipmentId & rhs) const;

			std::string channelInterface;
			std::string channelAddress;
			std::string equipmentAddress;

		friend std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs);
	};

} }

#endif // _SevbusIE_EquipmentId_h_
