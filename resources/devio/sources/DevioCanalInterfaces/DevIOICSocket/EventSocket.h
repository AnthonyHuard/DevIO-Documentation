//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_EventSocket_h
#define _icsocket_EventSocket_h

#include "Event.h"
#include "SocketId.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICSocket
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de socket
	class EventSocket : public Event
	{
		public:
			enum Kind
			{
				Unspecified,
				Read,
				ReadWithData,
				Write,
				WriteWithData,
				Accept,
				Connect,
				Close,
				ReadComplete,
				WriteComplete,
				AcceptComplete
			};

			EventSocket( Kind k, const SocketId& id, int e, void *ov = 0 );
			EventSocket( Kind k, const SocketId& id, const std::string &d, void *ov = 0 );
			EventSocket( Kind k, const SocketId& id, const std::string &d, const std::string &f, void *ov = 0 );
			virtual void clean();

			char* kindText() const { return kindText(kind); }
			static char* kindText(int k);

			Kind kind;
			int error;
			SocketId socketId;
			std::string data;
			std::string from;
			void* overlapped;
			long serial;
			
		protected:
			virtual void process();
			static long nextSerial;
	};

} }

#endif // _icsocket_EventSocket_h
