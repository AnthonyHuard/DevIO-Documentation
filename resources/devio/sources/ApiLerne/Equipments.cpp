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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "Equipments.h"
#include "LerneFront.h"
#include "EventLerne.h"
#include <algorithm>


extern LERNE_CONTEXT G_LerneCtx;

// class EquipmentInListPtr

EquipmentInListPtr::EquipmentInListPtr(Equipments & aList, Equipment::Ptr equipment)
	: BaseClass( equipment )
	, list( aList )
{
}


// class Equipments

EquipmentInListPtr Equipments::findOrCreate(const std::string & id)
{
	typedef std::pair<EquipmentMap::iterator, bool> InsertResult;

	InsertResult result = m_equipments.insert( EquipmentMap::value_type( id, Equipment::Ptr() ) );
		
	if ( result.second )
	{
		// Si l'Equipment n'existe pas, on l'ajoute
		result.first->second.reset( new Equipment(id) );
	}
	
	return EquipmentInListPtr( *this, result.first->second );
}

EquipmentInListPtr Equipments::find(const std::string & id)
{
	EquipmentMap::const_iterator it = m_equipments.find(id);
	if ( it != m_equipments.end() )
	{
		return EquipmentInListPtr( *this, it->second );
	}
	return EquipmentInListPtr( *this, Equipment::Ptr() );
}

void Equipments::erase(const std::string & id)
{
	m_equipments.erase( id );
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

EquipmentAutoErasePtr::EquipmentAutoErasePtr(EquipmentInListPtr equipment)
	: m_equipment( equipment )
{
}


EquipmentAutoErasePtr::~EquipmentAutoErasePtr()
{
	if ( !m_equipment.get() ) return;


	if(m_equipment->isRadio()&& m_equipment->isActionEmpty())
	{
		G_LerneCtx.eventManager.pushEvent( new EventPoolRadio(m_equipment->id) );
	}

	if ( m_equipment->isUnneeded() )
		m_equipment.list.erase( m_equipment->id );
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


