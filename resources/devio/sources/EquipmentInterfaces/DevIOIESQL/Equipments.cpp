//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "Interface.h"
#include "Equipments.h"


namespace DevIO { namespace IESQL {


// class EquipmentInListPtr

EquipmentInListPtr::EquipmentInListPtr(Equipments & aList, Equipment::Ptr equipment)
	: BaseClass( equipment )
	, list( aList )
{
}

void EquipmentInListPtr::operator=(EquipmentInListPtr &rhs)
{
	list = rhs.list;
	this->BaseClass::operator=( rhs );
}

// class Equipments

EquipmentInListPtr Equipments::findOrCreate(const EquipmentId & id)
{
	typedef std::pair<EquipmentMap::iterator, bool> InsertResult;

	InsertResult result = m_equipments.insert( EquipmentMap::value_type( id, Equipment::Ptr() ) );
		
	if ( result.second )
	{
		result.first->second.reset( new Equipment(id) );

	}

	return EquipmentInListPtr( *this, result.first->second );
}

EquipmentInListPtr Equipments::find(const EquipmentId & id)
{
	EquipmentMap::const_iterator it = m_equipments.find(id);
	if ( it != m_equipments.end() )
	{
		return EquipmentInListPtr( *this, it->second );
	}
	return EquipmentInListPtr( *this, Equipment::Ptr() );
}

EquipmentInListPtr Equipments::find(const unsigned char * aEquipmentAddress)
{
	iterator it;
	for ( it = begin(); it != end(); it++ )
	{
		if(!strcmp(it->first.equipmentAddress.c_str(), (const char*)aEquipmentAddress))
		{
			return EquipmentInListPtr( *this, it->second );
		}
	}
	return EquipmentInListPtr( *this, Equipment::Ptr() );
}

void Equipments::erase(const EquipmentId & id)
{
	m_equipments.erase( id );
}

void Equipments::clear()
{
	m_equipments.clear();
}

EquipmentInListPtr Equipments::rename(const EquipmentId & id1, const EquipmentId & id2)
{
	EquipmentMap::const_iterator it = m_equipments.find(id1);
	if ( it != m_equipments.end() )
	{
		Equipment::Ptr eq = it->second;
		m_equipments.erase( id1 );
		typedef std::pair<EquipmentMap::iterator, bool> InsertResult;
		InsertResult result = m_equipments.insert( EquipmentMap::value_type( id2, eq ) );
		return EquipmentInListPtr( *this, result.first->second );
	}
	return EquipmentInListPtr( *this, Equipment::Ptr() );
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

EquipmentAutoErasePtr::EquipmentAutoErasePtr(EquipmentInListPtr equipment)
	: m_equipment( equipment )
{
}

EquipmentAutoErasePtr::~EquipmentAutoErasePtr()
{
	if ( !m_equipment.get() ) return;

	if ( m_equipment->isUnneeded() )
	{
		m_equipment.list.erase( m_equipment->id );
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

void EquipmentAutoErasePtr::operator=(EquipmentInListPtr equipment)
{
	m_equipment = equipment;
}

} }
