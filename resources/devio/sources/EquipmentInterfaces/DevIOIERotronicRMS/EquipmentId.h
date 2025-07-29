//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _rotronicRMSie_EquipmentId_h_
#define _rotronicRMSie_EquipmentId_h_

namespace DevIO { namespace rotronicRMSIE
{
	class EquipmentId
	{
		public:
			EquipmentId(const std::string & aEquipmentAddress);

			EquipmentId(const unsigned char * aEquipmentAddress);

			bool operator<(const EquipmentId & rhs) const;

			std::string equipmentAddress;
			friend std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs);
	};
}}
#endif