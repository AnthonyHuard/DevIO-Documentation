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

#ifndef _hs_technik_Equipements_h_
#define _hs_technik_Equipements_h_

#include "Equipment.h"

#include <map>

namespace DevIO { namespace HSTechnikIE
{

	class Equipments;

	class Equipments
	{
		private:
			typedef std::map<EquipmentId, Equipment::Ptr> EquipmentMap;

		public:
			typedef EquipmentMap::iterator iterator;

			Equipment::Ptr findOrCreate(const EquipmentId & id);
			Equipment::Ptr find(const EquipmentId & id);
			void erase(const EquipmentId & id);
			void rename(const EquipmentId & id, const EquipmentId & newId);
			void clear();
			iterator begin();
			iterator end();

		private:
			EquipmentMap m_equipments;
	};

	class EquipmentAutoErasePtr : private DevIONonCopiable
	{
		public:
			EquipmentAutoErasePtr(Equipment::Ptr equipment);
			~EquipmentAutoErasePtr();

			operator bool() const;
			Equipment & operator*() const;
			Equipment * operator->() const;
			void operator=(Equipment::Ptr equipment);

		private:
			Equipment::Ptr m_equipment;
	};

} }

#endif
