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

#ifndef _trsiiie_equipments_h_
#define _trsiiie_equipments_h_

#include "Equipment.h"
#include "DevIoKitNonCopiable.h"
#include <map>

namespace DevIO { namespace TrsIIIE
{

	class Equipments;

	class EquipmentInListPtr : public Equipment::Ptr
	{
		typedef Equipment::Ptr BaseClass;

		public:
			EquipmentInListPtr(Equipments & aList, Equipment::Ptr equipment);
			void operator=(EquipmentInListPtr &rhs);

			Equipments & list;
	};

	class Equipments
	{
		private:
			typedef std::map<EquipmentId, Equipment::Ptr> EquipmentMap;

		public:
			typedef EquipmentMap::iterator iterator;

			EquipmentInListPtr findOrCreate(const EquipmentId & id);
			EquipmentInListPtr find(const EquipmentId & id);
			EquipmentInListPtr find(const unsigned char * channelAddress, const unsigned char * channelInterface, const unsigned char * CallAddress);
			void erase(const EquipmentId & id);
			void clear();
			EquipmentInListPtr rename(const EquipmentId & id1, const EquipmentId & id2);
			iterator begin();
			iterator end();

		private:
			EquipmentMap m_equipments;
	};

	class EquipmentAutoErasePtr : private DevIONonCopiable
	{
		public:
			EquipmentAutoErasePtr(EquipmentInListPtr equipment);
			~EquipmentAutoErasePtr();

			operator bool() const;
			Equipment & operator*() const;
			Equipment * operator->() const;
			void operator=(EquipmentInListPtr equipment);

		private:
			EquipmentInListPtr m_equipment;
	};

} }

#endif // _trsiiie_Equipements_h_
