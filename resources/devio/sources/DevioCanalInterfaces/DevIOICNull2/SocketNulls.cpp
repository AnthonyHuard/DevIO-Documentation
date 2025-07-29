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
#pragma warning( disable : 4786 4275 4503 4355 4251)
#endif

#include "SocketNulls.h"

namespace DevIO { namespace ICNull2 {


// class SocketInListPtr

SocketNullInListPtr::SocketNullInListPtr(SocketNulls & aList, SocketNull::Ptr socket)
	: BaseClass( socket )
	, list( aList )
{
}

void SocketNullInListPtr::operator=(SocketNullInListPtr &rhs)
{
	list = rhs.list;
	this->BaseClass::operator=( rhs );
}


// class Sockets

SocketNullInListPtr SocketNulls::findOrCreate(const SocketNullId & id)
{
	typedef std::pair<SocketNullMap::iterator, bool> InsertResult;

	InsertResult result = m_sockets.insert( SocketNullMap::value_type( id, SocketNull::Ptr() ) );
		
	if ( result.second )
	{
		// Si l'Socket n'existe pas, on l'ajoute
		result.first->second.reset( new SocketNull(id) );
	}

	return SocketNullInListPtr( *this, result.first->second );
}

SocketNullInListPtr SocketNulls::find(const SocketNullId & id)
{
	SocketNullMap::const_iterator it = m_sockets.find(id);
	if ( it != m_sockets.end() )
	{
		return SocketNullInListPtr( *this, it->second );
	}
	return SocketNullInListPtr( *this, SocketNull::Ptr() );
}

bool SocketNulls::exist()  // Verifier si il ya  au mois un socket connecté
{
	SocketNullMap::const_iterator it = m_sockets.begin();
	for ( it = m_sockets.begin() ;it != m_sockets.end() ; it++ )
	{
		SocketNullAutoErasePtr socket = SocketNullInListPtr( *this, it->second );
		if(socket->connected())
			return false;
	}
	return true;
}


void SocketNulls::erase(const SocketNullId & id)
{
	m_sockets.erase( id );
}

void SocketNulls::clear()
{
	m_sockets.clear();
}

SocketNullInListPtr SocketNulls::rename(const SocketNullId & id1, const SocketNullId & id2)
{
	SocketNullMap::const_iterator it = m_sockets.find(id1);
	if ( it != m_sockets.end() )
	{
		SocketNull::Ptr eq = it->second;
		m_sockets.erase( id1 );
		typedef std::pair<SocketNullMap::iterator, bool> InsertResult;
		InsertResult result = m_sockets.insert( SocketNullMap::value_type( id2, eq ) );
		return SocketNullInListPtr( *this, result.first->second );
	}
	return SocketNullInListPtr( *this, SocketNull::Ptr() );
}

SocketNulls::iterator SocketNulls::begin()
{
	return m_sockets.begin();
}

SocketNulls::iterator SocketNulls::end()
{
	return m_sockets.end();
}


// class SocketAutoErasePtr

SocketNullAutoErasePtr::SocketNullAutoErasePtr(SocketNullInListPtr socket)
	: m_socket( socket )
{
}

SocketNullAutoErasePtr::~SocketNullAutoErasePtr()
{
	if ( !m_socket.get() ) return;

	if ( m_socket->isUnneeded() )
	{
		m_socket.list.erase( m_socket->id );
	}
}

SocketNullAutoErasePtr::operator bool() const
{
	return m_socket.get() != 0;
}

SocketNull & SocketNullAutoErasePtr::operator*() const
{
	return *m_socket;
}

SocketNull * SocketNullAutoErasePtr::operator->() const
{
	return m_socket.get();
}

void SocketNullAutoErasePtr::operator=(SocketNullInListPtr socket)
{

	m_socket = socket;
}

} }
