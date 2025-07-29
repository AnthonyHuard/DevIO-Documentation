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

#include "stdafx.h"

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "IESintonyEquipments.h"

IESintonyEquipments::EquipmentIterator IESintonyEquipments::find(const IESintonyEquipmentId & id)
{
	return m_equipments.find(id);
}

IESintonyEquipments::GetEquipmentResult IESintonyEquipments::get(const IESintonyEquipmentId & id)
{
	IESintonyEquipments::GetEquipmentResult result = 
		m_equipments.insert( EquipmentList::value_type( id, IESintonyEquipmentPtr() ) );
		
	if ( result.second )
	{
		// Si l'équipement n'existe pas, on l'ajoute
		result.first->second.reset( new IESintonyEquipment(id) );
	}
	
	return result;
}

IESintonyEquipments::EquipmentIterator IESintonyEquipments::erase(EquipmentIterator equipmentIterator)
{
	return m_equipments.erase(equipmentIterator);
}

IESintonyEquipments::EquipmentIterator IESintonyEquipments::begin()
{
	return m_equipments.begin();
}

IESintonyEquipments::EquipmentIterator IESintonyEquipments::end()
{
	return m_equipments.end();
}

bool IESintonyEquipments::empty() const
{
	return m_equipments.empty();
}
