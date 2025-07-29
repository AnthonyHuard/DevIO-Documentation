//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_EquipmentId_h_
#define _opcuaclient_EquipmentId_h_

namespace DevIO { namespace OPCUAClientIE
{
	class EquipmentId
	{
		public:
			EquipmentId(const std::string & aEquipmentAddress,
				const std::string & aEquipmentCallAddress = std::string());

			EquipmentId(const unsigned char * aEquipmentAddress,
				const unsigned char * aEquipmentCallAddress);

			bool operator<(const EquipmentId & rhs) const;

			std::string equipmentAddress;
			std::string equipmentCallAddress;

			friend std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs);
	};

}}
#endif
