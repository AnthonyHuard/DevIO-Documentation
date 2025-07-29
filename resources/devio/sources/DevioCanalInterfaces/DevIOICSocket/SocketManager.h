//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_SocketManager_h_
#define _icsocket_SocketManager_h_

#include "SocketId.h"
#include <DevIOKitThreads.h>
#include <DevIOKitMemory.h>
#include <DevIoKitTime.h>

#include <vector>
#include <map>

namespace DevIO { namespace ICSocket
{

	class SocketManager
	{
		private:
			struct OpenedSocketData;

		public:
			typedef DevIOScopedLockPtr<SocketManager> Locked;
			class OpenedSocketDataPtr {
			public:
				OpenedSocketDataPtr() : m_impl(0) {}
				OpenedSocketDataPtr(SocketId const& id, SOCKET s, HANDLE e, bool srv) : m_impl(new OpenedSocketData(id, s, e, srv)) { lock(); }
				OpenedSocketDataPtr(OpenedSocketDataPtr const& r) { m_impl = r.m_impl; lock(); }
				~OpenedSocketDataPtr() { unlock(); }

				OpenedSocketData* operator->() { return m_impl; }
				OpenedSocketDataPtr& operator=(OpenedSocketDataPtr const& r) { unlock(); m_impl = r.m_impl; lock(); return *this; }

				static OpenedSocketDataPtr attach(OpenedSocketData* impl);
				OpenedSocketData* detach();
				OpenedSocketData* unlock();
				OpenedSocketData* lock();
				ULONG_PTR get() const { return m_impl != 0 ? (ULONG_PTR)m_impl : (ULONG_PTR)-1; }
			private:
				OpenedSocketDataPtr(OpenedSocketData* i) : m_impl(i) {}
				OpenedSocketData* m_impl;
			};

			SocketManager();
			~SocketManager();

			void start();
			void stop();

			SOCKET openStreamSocket( const SocketId &socketId, bool istls = false, bool server = false) volatile {
				return openSocket( socketId, SOCK_STREAM, 0, istls, server );
			}
			SOCKET openDatagramSocket( const SocketId &socketId ) volatile {
				return openSocket( socketId, SOCK_DGRAM, IPPROTO_UDP );
			}
			void closeSocket( SOCKET s, const SocketId &socketId ) volatile;

			void associateSocket(SOCKET s) volatile {
				SocketManager::Locked selfLocked( this );
				selfLocked->m_socketMap[ s ] = OpenedSocketDataPtr(SocketId(), s, 0, false);
				CreateIoCompletionPort((HANDLE)s, m_ioport, (ULONG_PTR)&selfLocked->m_socketMap[ s ], 0);
			}

			SOCKET accept( SOCKET s, struct sockaddr_in& from ) volatile;
			std::string resolveAddress(const struct sockaddr_in& from) volatile;
			SOCKET registerSocket(SOCKET sa, const std::string& hostname, unsigned short port, SocketId &socketId, bool istls) volatile;

			ULONG_PTR getCompletionKey(SOCKET s) volatile;
			OpenedSocketDataPtr getSocketData(SOCKET s) volatile;
			size_t nbOpenedSockets() volatile;

			volatile DevIOMutex & mutex() volatile;

		private:
			struct OpenedSocketData {
			private:
				ULONG counter;
			public:
				SocketId socketId;
				SOCKET socket;
				HANDLE event;
				bool server;

				OpenedSocketData() : counter(0), socketId(""), socket(INVALID_SOCKET), event(INVALID_HANDLE_VALUE), server(false) {}
				OpenedSocketData( SocketId const&id, SOCKET s, HANDLE e, bool srv ) : counter(0), socketId(id), socket(s), event(e), server(srv) {}
				ULONG increment();
				ULONG decrement();
			};
			typedef std::map<SOCKET, OpenedSocketDataPtr> SocketMap;
			typedef std::vector<HANDLE> Handles;

			DWORD socketProcessing(LPVOID unused);
			SOCKET openSocket( const SocketId &socketId, int type, int protocol = 0, bool istls = false,bool server = false ) volatile;
			void prepareHandleArray( Handles &handles ) volatile;
			static BOOL analyserValueTimerCallback(PCHAR paucChannelAddress, USHORT usIdCnx, PULONG pulTimeSession, PULONG pulTimeInactivity);
			void prepareWorkerThreads(short tc = -1);
			DWORD workerProcessing(LPVOID ioport);

			volatile DevIO::kit::Thread m_socketProcessingThread;
			volatile bool m_stopSocketProcessing;
			volatile DevIOMutex m_socketMapMutex;

			SocketMap m_socketMap;
			HANDLE m_event;

			HANDLE m_ioport;
			typedef std::vector<DevIOSharedPtr<DevIO::kit::Thread> > WorkerThreads;
			WorkerThreads m_workerThreads;
	};

} }

#endif _icsocket_SocketManager_h_
