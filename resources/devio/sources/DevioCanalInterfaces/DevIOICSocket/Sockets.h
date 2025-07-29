//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_Sockets_h_
#define _icsocket_Sockets_h_

#include "Socket.h"
#include "DevIoKitNonCopiable.h"
#include <map>

namespace DevIO { namespace ICSocket
{

	class Sockets;

	class SocketInListPtr : public Socket::Ptr
	{
		typedef Socket::Ptr BaseClass;

		public:
			SocketInListPtr(Sockets & aList, Socket::Ptr socket);
			void operator=(SocketInListPtr &rhs);

			Sockets & list;
	};

	class Sockets
	{
		private:
			typedef std::map<SocketId, Socket::Ptr> SocketMap;

		public:
			typedef SocketMap::iterator iterator;

			SocketInListPtr findOrCreate(const SocketId & id);
			SocketInListPtr find(const SocketId & id);
			void erase(const SocketId & id);
			void clear();
			SocketInListPtr rename(const SocketId & id1, const SocketId & id2);
			iterator begin();
			iterator end();

		private:
			SocketMap m_sockets;
	};

	class SocketAutoErasePtr : private DevIONonCopiable
	{
		public:
			SocketAutoErasePtr(SocketInListPtr socket);
			~SocketAutoErasePtr();

			operator bool() const;
			Socket & operator*() const;
			Socket * operator->() const;
			void operator=(SocketInListPtr socket);

			template <typename T>
			T* as(T&) const { return reinterpret_cast<T*>(m_socket.get()); }

		private:
			SocketInListPtr m_socket;
	};

} }

#endif // _icsocket_Sockets_h_
