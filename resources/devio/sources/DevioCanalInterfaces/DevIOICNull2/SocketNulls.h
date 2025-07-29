//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_SocketNulls_h_
#define _icnull2_SocketNulls_h_

#include "SocketNull.h"
#include "DevIoKitNonCopiable.h"
#include <map>

namespace DevIO { namespace ICNull2
{

	class SocketNulls;

	class SocketNullInListPtr : public SocketNull::Ptr
	{
		typedef SocketNull::Ptr BaseClass;

		public:
			SocketNullInListPtr(SocketNulls & aList, SocketNull::Ptr socket);
			void operator=(SocketNullInListPtr &rhs);

			SocketNulls & list;
	};

	class SocketNulls
	{
		private:
			typedef std::map<SocketNullId, SocketNull::Ptr> SocketNullMap;

		public:
			typedef SocketNullMap::iterator iterator;

			SocketNullInListPtr findOrCreate(const SocketNullId & id);
			SocketNullInListPtr find(const SocketNullId & id);
			bool exist();
			void erase(const SocketNullId & id);
			void clear();
			SocketNullInListPtr rename(const SocketNullId & id1, const SocketNullId & id2);
			iterator begin();
			iterator end();

		private:
			SocketNullMap m_sockets;
	};

	class SocketNullAutoErasePtr : private DevIONonCopiable
	{
		public:
			SocketNullAutoErasePtr(SocketNullInListPtr socket);
			~SocketNullAutoErasePtr();

			operator bool() const;
			SocketNull & operator*() const;
			SocketNull * operator->() const;
			void operator=(SocketNullInListPtr socket);

		private:
			SocketNullInListPtr m_socket;
	};

} }

#endif // _icsocket_Sockets_h_
