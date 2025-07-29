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
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "Equipments.h"
#include "Interface.h"

namespace DevIO { namespace TrsIIIE {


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
		// Si l'Equipment n'existe pas, on l'ajoute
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

EquipmentInListPtr Equipments::find(const unsigned char * channelAddress, const unsigned char * channelInterface, const unsigned char * CallAddress)
{
	iterator it;
	EquipmentInListPtr result = EquipmentInListPtr(*this, Equipment::Ptr());
	for ( it = begin(); it != end(); it++ )
	{
		if (strcmp(it->first.channelAddress.c_str(), (const char*)channelAddress) == 0 &&
			strcmp(it->first.channelInterface.c_str(), (const char*)channelInterface) == 0 &&
			strcmp(it->second->equipmentCallAddress().c_str(), (const char*)CallAddress) == 0)
		{
			result = EquipmentInListPtr(*this, it->second);
			if (result->hasActions())
				return result;
		}
	}
	return result;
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
	if (it != m_equipments.end())
	{
		Equipment::Ptr eq = it->second;
		m_equipments.erase(id1);
		typedef std::pair<EquipmentMap::iterator, bool> InsertResult;
retry:	InsertResult result = m_equipments.insert(EquipmentMap::value_type(id2, eq));
		if (!result.second)
		{
			m_equipments.erase(id2);
			goto retry;
		}
		eq->renameOk();
		return EquipmentInListPtr(*this, result.first->second);
	}
	return EquipmentInListPtr(*this, Equipment::Ptr());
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
	else if (m_equipment->renamed())
	{
		Interface::global().equipments.rename(m_equipment->id, m_equipment->newId);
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
