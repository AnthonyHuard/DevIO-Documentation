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

#include "Sockets.h"
#include "SecureSocket.h"
#include "Interface.h"

namespace DevIO { namespace ICSocket {


// class SocketInListPtr

SocketInListPtr::SocketInListPtr(Sockets & aList, Socket::Ptr socket)
	: BaseClass( socket )
	, list( aList )
{
}

void SocketInListPtr::operator=(SocketInListPtr &rhs)
{
	list = rhs.list;
	this->BaseClass::operator=( rhs );
}


// class Sockets

SocketInListPtr Sockets::findOrCreate(const SocketId & id)
{
	typedef std::pair<SocketMap::iterator, bool> InsertResult;

	InsertResult result = m_sockets.insert( SocketMap::value_type( id, Socket::Ptr()));		
	if ( result.second )
	{
		// Si l'Socket n'existe pas, on l'ajoute
		if (id.callAddress.find("-TLS") == 0)
			result.first->second.reset( new SecureSocket(id) );
		else
			result.first->second.reset( new Socket(id) );

	}
	return SocketInListPtr( *this, result.first->second );
}

SocketInListPtr Sockets::find(const SocketId & id)
{
	if (id.handle != 0)
	{
		SocketMap::const_iterator it = m_sockets.find(id);
		if ( it != m_sockets.end() )
			return SocketInListPtr( *this, it->second );
	}
	else
	{
		SocketMap::const_iterator res = m_sockets.end();
		SocketMap::const_iterator it = m_sockets.lower_bound(id);
		while ( it != m_sockets.end() && it->first.callAddress == id.callAddress )
		{
			res = it;
			++it;
		}
		if (res != m_sockets.end())
			return SocketInListPtr( *this, res->second );
	}
	return SocketInListPtr( *this, Socket::Ptr() );
}

void Sockets::erase(const SocketId & id)
{
	m_sockets.erase( id );
}

void Sockets::clear()
{
	m_sockets.clear();
}

SocketInListPtr Sockets::rename(const SocketId & id1, const SocketId & id2)
{
	SocketMap::const_iterator it = m_sockets.find(id1);
	if ( it != m_sockets.end() )
	{
		Socket::Ptr so = it->second;
		m_sockets.erase( id1 );
		typedef std::pair<SocketMap::iterator, bool> InsertResult;
		InsertResult result = m_sockets.insert( SocketMap::value_type( id2, so ) );
		so->renameOk();
		return SocketInListPtr( *this, result.first->second );
	}
	return SocketInListPtr( *this, Socket::Ptr() );
}

Sockets::iterator Sockets::begin()
{
	return m_sockets.begin();
}

Sockets::iterator Sockets::end()
{
	return m_sockets.end();
}


// class SocketAutoErasePtr

SocketAutoErasePtr::SocketAutoErasePtr(SocketInListPtr socket)
	: m_socket( socket )
{
}

SocketAutoErasePtr::~SocketAutoErasePtr()
{
	if ( !m_socket.get() ) return;

	if ( m_socket->isUnneeded() )
	{
		m_socket.list.erase( m_socket->id );
	}
	else if (m_socket->renamed())
	{
		Interface::global().sockets.rename( m_socket->id, m_socket->newId );
	}
}

SocketAutoErasePtr::operator bool() const
{
	return m_socket.get() != 0;
}

Socket & SocketAutoErasePtr::operator*() const
{
	return *m_socket;
}

Socket * SocketAutoErasePtr::operator->() const
{
	return m_socket.get();
}

void SocketAutoErasePtr::operator=(SocketInListPtr socket)
{
	m_socket = socket;
}

} }
