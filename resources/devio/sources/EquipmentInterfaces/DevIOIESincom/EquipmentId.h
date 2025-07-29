//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sincom_EquipmentId_h_
#define _sincom_EquipmentId_h_

#include <string>
#include "SoftwareVersion.h"

namespace DevIO { namespace Sincom
{

	class EquipmentId
	{
		public:
			EquipmentId(
				const std::string & aEquipmentAddress,
				const std::string & aEquipmentCallAddress = "",
				const std::string & aVersion = "3"
				);

			EquipmentId(
				const unsigned char * aEquipmentAddress,
				const unsigned char * aEquipmentCallAddress,
				const std::string & aVersion = "3"
				);

			bool operator<(const EquipmentId & rhs) const;

			std::string equipmentAddress;
			std::string equipmentCallAddress;
			SoftwareVersion version;

		friend std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs);
	};

} }

#endif // _sincom_EquipmentId_h_
