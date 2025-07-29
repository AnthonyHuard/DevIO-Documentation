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

#ifndef _bacnetie_Equipments_h_
#define _bacnetie_Equipments_h_

#include "BACnetIE/Equipment.h"
#include "DevIoKitNonCopiable.h"
#include <map>

namespace DevIO { namespace BACnetIE
{

	class Equipments;

	class EquipmentInListPtr : public Equipment::Ptr
	{
		typedef Equipment::Ptr BaseClass;

		public:
			EquipmentInListPtr(Equipments & aList, Equipment::Ptr equipment);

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
			void erase(const EquipmentId & id);
			void clear();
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

		private:
			EquipmentInListPtr m_equipment;
	};

} }

#endif // _bacnetie_Equipments_h_
