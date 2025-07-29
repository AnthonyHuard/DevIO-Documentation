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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "Equipments.h"
#include "Interface.h"

namespace DevIO { namespace HSTechnikIE {

// class Equipments

Equipment::Ptr Equipments::findOrCreate(const EquipmentId & id)
{
	typedef std::pair<EquipmentMap::iterator, bool> InsertResult;

	InsertResult result = m_equipments.insert( EquipmentMap::value_type( id, Equipment::Ptr() ) );
		
	if ( result.second )
	{
		result.first->second.reset( new Equipment(id) );
	}

	return result.first->second;
}

Equipment::Ptr Equipments::find(const EquipmentId & id)
{
	EquipmentMap::const_iterator it = m_equipments.find(id);

	if ( it != m_equipments.end() )
	{
		return it->second;
	}

	return Equipment::Ptr();
}

void Equipments::erase(const EquipmentId & id)
{
	m_equipments.erase( id );
}

void Equipments::rename(const EquipmentId & id, const EquipmentId & newId)
{
	EquipmentMap::iterator ii = m_equipments.find( id );
	if (ii == m_equipments.end())
		return;
	Equipment::Ptr eq = ii->second;
	m_equipments.erase( ii );
	m_equipments.insert(std::make_pair(newId, eq));
	eq->renameOk();
}

void Equipments::clear()
{
	m_equipments.clear();
}

Equipments::iterator Equipments::begin()
{
	return m_equipments.begin();
}

Equipments::iterator Equipments::end()
{
	return m_equipments.end();
}


// class EquipmentAutoErasePtr

EquipmentAutoErasePtr::EquipmentAutoErasePtr(Equipment::Ptr equipment)
	: m_equipment( equipment )
{
}

EquipmentAutoErasePtr::~EquipmentAutoErasePtr()
{
	if ( !m_equipment.get() ) return;

	if ( m_equipment->isUnneeded() )
	{
		Interface::global().equipments.erase( m_equipment->id );
		Interface::global().resetEqFromAddress( m_equipment->id.equipmentCallAddress, m_equipment->id.handle );
	}
	else if (m_equipment->renamed())
	{
		Interface::global().equipments.rename( m_equipment->id, m_equipment->newId );
	}
}

EquipmentAutoErasePtr::operator bool() const
{
	return m_equipment.get() != 0;
}

Equipment & EquipmentAutoErasePtr::operator*() const
{
	return *m_equipment;
}

Equipment * EquipmentAutoErasePtr::operator->() const
{
	return m_equipment.get();
}

void EquipmentAutoErasePtr::operator=(Equipment::Ptr equipment)
{
	m_equipment = equipment;
}

} }
