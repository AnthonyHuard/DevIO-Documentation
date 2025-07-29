//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include <Winsock2.h>
#include <ws2tcpip.h>
#include <Mswsock.h>

#include "SocketManager.h"
#include "EventSocket.h"
#include "EventTimerSocket.h"
#include "Error.h"
#include "Interface.h"
#include "ActionAccept.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace ICSocket {

SocketManager::SocketManager()
	: m_stopSocketProcessing( false )
	, m_ioport(INVALID_HANDLE_VALUE)
	, m_event(INVALID_HANDLE_VALUE)
{
	DevIOAnalyserSetGetValueTimerCallback( &SocketManager::analyserValueTimerCallback );
}

SocketManager::~SocketManager()
{
	stop();
}

volatile DevIOMutex & SocketManager::mutex() volatile
{
	return m_socketMapMutex;
}

void SocketManager::start()
{
	if (Interface::global().overlapped())
	{
		m_ioport = CreateIoCompletionPort(INVALID_HANDLE_VALUE, 0, 0, 0);
		prepareWorkerThreads(Interface::global().nbWorkerThreads());
	}
	else
	{
		m_event = WSACreateEvent();
		m_socketProcessingThread.start( this, &SocketManager::socketProcessing );
	}
}

void SocketManager::prepareWorkerThreads(short tc)
{
	SocketManager::Locked selfLocked( this );

	if (selfLocked->m_workerThreads.size())
		return;

	DWORD nbThread = tc;
	if (nbThread == (DWORD)-1)
	{
		SYSTEM_INFO sysinfo;
		GetSystemInfo( &sysinfo );
		nbThread = sysinfo.dwNumberOfProcessors * 2;
	}

	for (DWORD i = 0; i < nbThread; ++i)
	{
		DevIOSharedPtr<DevIO::kit::Thread> thread( new DevIO::kit::Thread );
		selfLocked->m_workerThreads.push_back(thread);
		thread->start( this, &SocketManager::workerProcessing );
	}
}

#ifndef ERROR_ABANDONED_WAIT_0
#	define ERROR_ABANDONED_WAIT_0 735L
#endif // ERROR_ABANDONED_WAIT_0

DWORD SocketManager::workerProcessing(LPVOID unused)
{
	while (true)
	{
		try {
			DWORD bytesTransferred = 0;
			ULONG_PTR completionKey = 0;
			LPOVERLAPPED pOverlapped = 0;

			BOOL ret = GetQueuedCompletionStatus(m_ioport, &bytesTransferred, &completionKey, &pOverlapped, INFINITE);
			int rc = ::GetLastError();

			if (Interface::global().iocpLog())
				Socket::AnalyserLogWrite(boost::format("DBG: OverlappedResult  :     request : %016llX, "
																		"bytesTransferred : %4lu, "
																		"completionKey : %016llX, "
																		"return : %d, "
																		"lastError : " PRERROR "")
														% ((ULONG_PTR)pOverlapped)
														% bytesTransferred
														% completionKey
														% ret
														% FORMAT_ERROR_MESSAGE(ret == 0 ? rc : 0) );

			if (bytesTransferred == 0 && completionKey == 0 && pOverlapped == 0)
			{
				PostQueuedCompletionStatus( m_ioport, 0, 0, 0 ); // Stop next thread
				return 0;
			}
			else if (rc == WSA_OPERATION_ABORTED)
			{
				// déclenché par le destructeur du socket. Les pointeurs sont certainement mauvais
				continue;
			}

			OpenedSocketDataPtr socketData = OpenedSocketDataPtr::attach((OpenedSocketData*)completionKey);
			if (ret == FALSE)
			{
				if (completionKey != 0)
				{
					Socket::OverlappedRequest* ol = (Socket::OverlappedRequest*)pOverlapped;
					if (ol->eventType == EventSocket::Write)
						Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::WriteComplete, socketData->socketId, rc, pOverlapped ) );
					else if (ol->eventType == EventSocket::Connect)
						Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Connect, socketData->socketId, rc, pOverlapped ) );
					else if (ol->eventType == EventSocket::Read && rc == ERROR_CONNECTION_ABORTED)
						Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Close, socketData->socketId, 0, pOverlapped ) );
					else if (ol->eventType == EventSocket::Read)
						Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::ReadComplete, socketData->socketId, rc, pOverlapped ) );
					else if (ol->eventType == EventSocket::Accept)
						Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::AcceptComplete, socketData->socketId, rc, pOverlapped ) );
					else
						Socket::AnalyserLogWrite(boost::format("DBG: SocketManager : invalid event type : %s") % ol->eventType );

					if (m_stopSocketProcessing)
						return 0;

					continue;
				}
				else if (rc == ERROR_ABANDONED_WAIT_0)
					return 0;
				Socket::AnalyserLogWrite(boost::format("DBG: SocketManager : error on GetQueuedCompletionStatus : %s") % rc );
				continue;
			}

			Socket::OverlappedRequest* ol = (Socket::OverlappedRequest*)pOverlapped;
			if (bytesTransferred == 0 && (ol->eventType == EventSocket::Read || ol->eventType == EventSocket::Write))
			{
				Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Close, socketData->socketId, 0, pOverlapped ) );
				continue;
			}

			int error = 0;
			DWORD flags;
			if (WSAGetOverlappedResult( socketData->socket, pOverlapped, &bytesTransferred, TRUE, &flags ) == FALSE)
			{
				error = WSAGetLastError();

				Socket::AnalyserLogWrite(boost::format("DBG: OverlappedResult 2:     request : %016llX, "
																		"bytesTransferred : %4lu, "
																		"completionKey : %016llX, "
																		"flags : %08lX, "
																		"socket : %u, "
																		"eventType : %d, "
																		"lastError : " PRERROR "")
														% ((ULONG_PTR)pOverlapped)
														% bytesTransferred
														% completionKey
														% flags
														% socketData->socket
														% ol->eventType
														% FORMAT_ERROR_MESSAGE(ret == 0 ? error : 0) );
			}

			if (ol->eventType == EventSocket::Accept)
			{
				if (error != 0)
					Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::AcceptComplete, socketData->socketId, error, pOverlapped ) );
				else
				{
					static LPFN_GETACCEPTEXSOCKADDRS GetAcceptExSockaddrs = 0;
					if (GetAcceptExSockaddrs == 0)
					{
						DWORD bytesReturned;
						GUID guid = WSAID_GETACCEPTEXSOCKADDRS;
						WSAIoctl(ol->acceptSocket, SIO_GET_EXTENSION_FUNCTION_POINTER, &guid, sizeof(guid), &GetAcceptExSockaddrs, sizeof GetAcceptExSockaddrs, &bytesReturned, 0, 0);
					}

					size_t addressSize = sizeof(sockaddr_in) + 16;
					sockaddr_in *from, *local;
					int fromlen, locallen;
					GetAcceptExSockaddrs(ol->dataBuffer, 0, (DWORD)addressSize, (DWORD)addressSize, (sockaddr**)&local, &locallen, (sockaddr**)&from, &fromlen);
/*
					std::string hostname = (boost::format("%u.%u.%u.%u")
														% (unsigned int)from->sin_addr.S_un.S_un_b.s_b1
														% (unsigned int)from->sin_addr.S_un.S_un_b.s_b2
														% (unsigned int)from->sin_addr.S_un.S_un_b.s_b3
														% (unsigned int)from->sin_addr.S_un.S_un_b.s_b4).str();
					Socket::AnalyserLogWrite(boost::format("DBG: SocketManager(%s) : acceptex indication %s") % socketData->socketId % hostname );
*/
					std::string eventData((char*)&ol->acceptSocket, sizeof(SOCKET));
					eventData.append((PSZ)from, fromlen);

					Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::AcceptComplete, socketData->socketId, eventData, pOverlapped ) );
				}
			}
			else if (ol->eventType == EventSocket::Connect)
			{
				Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Connect, socketData->socketId, error, pOverlapped ) );
			}
			else if (ol->eventType == EventSocket::Write)
			{
				if (error == 0)
					Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::WriteComplete, socketData->socketId, std::string(ol->dataBuffer, bytesTransferred), std::string(ol->fromBuffer, ol->fromLen), pOverlapped ) );
				else
					Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::WriteComplete, socketData->socketId, error, pOverlapped ) );
			}
			else if (ol->eventType == EventSocket::Read)
			{
				if (error == 0)
					Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::ReadComplete, socketData->socketId, std::string(ol->dataBuffer, bytesTransferred), std::string(ol->fromBuffer, ol->fromLen), pOverlapped ) );
				else
					Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::ReadComplete, socketData->socketId, error, pOverlapped ) );
			}
			else
				Socket::AnalyserLogWrite(boost::format("DBG: SocketManager : invalid event type : %s") % ol->eventType );
		}
		catch (...)
		{
			// Activer l'option des exception SEH avec /EHa dans la génération de code C++
			DevIOAnalyserLogWrite("DBG: SocketManager : unknown exception in worker thread");
		}
	}

	return 0;
}

void SocketManager::stop()
{
	if (m_stopSocketProcessing)
		return;

	m_stopSocketProcessing = true;
	do {
		SocketManager::Locked selfLocked( this );
		for (SocketMap::iterator ii = selfLocked->m_socketMap.begin(); ii != selfLocked->m_socketMap.end(); ++ii)
			::closesocket( ii->second->socket );
	} while(0);

	if (Interface::global().overlapped())
	{
		//CloseHandle(m_ioport);
		PostQueuedCompletionStatus( m_ioport, 0, 0, 0 );

		WorkerThreads threadList;
		do {
			SocketManager::Locked selfLocked( this );
			threadList.swap(selfLocked->m_workerThreads);
		} while(0);
		for (WorkerThreads::iterator ii = threadList.begin(); ii != threadList.end(); ++ii)
			(*ii)->wait();
		CloseHandle(m_ioport);
	}
	else
	{
		WSASetEvent( m_event );
		m_socketProcessingThread.wait();
		WSACloseEvent( m_event );
	}
}

SOCKET SocketManager::openSocket( const SocketId &socketId, int type, int protocol, bool istls, bool server ) volatile
{
	SOCKET s = ::socket( AF_INET, type, protocol );

	if ( s != INVALID_SOCKET )
	{
		SocketManager::Locked selfLocked( this );

		if (Interface::global().overlapped())
		{
			// Overlapped
			selfLocked->m_socketMap[ s ] = OpenedSocketDataPtr(socketId, s, INVALID_HANDLE_VALUE, server);
			if (Interface::global().iocpLog())
				Socket::AnalyserLogWrite(boost::format("DBG: CreateIoCompletionPort:     completionKey : %016llX, (%d)")
					% Interface::global().socketManager().getCompletionKey(s)
					% selfLocked->m_socketMap.size());
			ULONG_PTR ck = selfLocked->m_socketMap[s].get();
			CreateIoCompletionPort((HANDLE)s, m_ioport, selfLocked->m_socketMap[ s ].get(), 0);
		}
		else
		{
			// EventSelect
			WSAEVENT event = WSACreateEvent();
			if (!istls)
				WSAEventSelect(s, event, FD_ACCEPT | FD_CONNECT | FD_READ | FD_WRITE | FD_CLOSE);
			else
				WSAEventSelect(s, event, FD_ACCEPT | FD_CONNECT | FD_WRITE | FD_CLOSE);
			
			selfLocked->m_socketMap[ s ] = OpenedSocketDataPtr(socketId, s, event, server);
			WSASetEvent( m_event );
		}
	}
	else
	{
		// Trace Erreur
	}

	return s;
}

SOCKET SocketManager::accept( SOCKET s, struct sockaddr_in& from) volatile
{
	int fromlen = sizeof(struct sockaddr_in);
	SOCKET sa = ::accept( s, reinterpret_cast<struct sockaddr *>( &from ), &fromlen );

	DWORD error;
	if (sa == INVALID_SOCKET && (error = WSAGetLastError()) != WSAEWOULDBLOCK)
	{
		Socket::AnalyserError(boost::format( "Socket(%s) : Error on accept : " PRERROR "") % s % FORMAT_ERROR_MESSAGE(error) );
	}
	return sa;
}

std::string SocketManager::resolveAddress(const struct sockaddr_in& from) volatile
{
	std::string hostname = (boost::format("%u.%u.%u.%u")
										% (unsigned int)from.sin_addr.S_un.S_un_b.s_b1
										% (unsigned int)from.sin_addr.S_un.S_un_b.s_b2
										% (unsigned int)from.sin_addr.S_un.S_un_b.s_b3
										% (unsigned int)from.sin_addr.S_un.S_un_b.s_b4).str();
	if (Interface::global().resolve() || Interface::global().resolveLong())
	{
		char buffer[NI_MAXHOST];
		int ret = getnameinfo((sockaddr*)&from, sizeof(from), buffer, sizeof(buffer), 0, 0, 0);
		if (ret == 0 && hostname != buffer)
		{
			hostname = buffer;
			if (Interface::global().resolve() && !Interface::global().resolveLong())
			{
				size_t pos = hostname.find('.');
				if (pos != std::string::npos)
					hostname.erase(pos);
			}
		}
	}
	return hostname;
}

SOCKET SocketManager::registerSocket(SOCKET sa, const std::string& hostname, unsigned short port, SocketId &socketId, bool istls) volatile
{
	SocketManager::Locked selfLocked( this );
	WSAEVENT event = INVALID_HANDLE_VALUE;
	if (!Interface::global().overlapped())
		event = WSACreateEvent();

	if(!istls)
	{
		std::string callAddress = (boost::format("-TCP S %s %u")
								% hostname
								% (unsigned int)port).str();

		
		socketId.callAddress = callAddress;
		if (!Interface::global().overlapped())
			WSAEventSelect(sa, event, FD_CONNECT | FD_READ | FD_WRITE | FD_CLOSE);
	}
	else
	{
		std::string callAddress = (boost::format("-TLS S %s %u")
								% hostname
								% (unsigned int)port).str();

		socketId.callAddress = callAddress;
		if (!Interface::global().overlapped())
			WSAEventSelect(sa, event, FD_CONNECT | FD_READ | FD_WRITE | FD_CLOSE);
	}

	selfLocked->m_socketMap[ sa ] = OpenedSocketDataPtr(socketId, sa, event, false);
	if (Interface::global().overlapped())
	{
		if (Interface::global().iocpLog())
			Socket::AnalyserLogWrite(boost::format("DBG: CreateIoCompletionPort:     completionKey : %016llX, ")
				% Interface::global().socketManager().getCompletionKey(sa));
		CreateIoCompletionPort((HANDLE)sa, m_ioport, selfLocked->m_socketMap[ sa ].get(), 0);
	}
	else
		WSASetEvent( m_event );
	return sa;
}

ULONG_PTR SocketManager::getCompletionKey(SOCKET s) volatile
{
	SocketManager::Locked selfLocked( this );
	SocketMap::const_iterator ii = selfLocked->m_socketMap.find(s);
	ULONG_PTR cKey = (ii != selfLocked->m_socketMap.end() ? ii->second.get() : (ULONG_PTR)-1);

	return cKey;
}

SocketManager::OpenedSocketDataPtr SocketManager::getSocketData(SOCKET s) volatile
{
	SocketManager::Locked selfLocked( this );
	SocketMap::const_iterator ii = selfLocked->m_socketMap.find(s);
	return ii != selfLocked->m_socketMap.end() ? ii->second : OpenedSocketDataPtr();
}

void SocketManager::closeSocket( SOCKET s, const SocketId &socketId ) volatile
{
	//Socket::AnalyserError(boost::format( "SocketManager::closeSocket(%s)") % socketId );
	SocketManager::Locked selfLocked( this );

	SocketMap::iterator ii = selfLocked->m_socketMap.find( s );
	if ( ii != selfLocked->m_socketMap.end() && ii->second->socketId == socketId )
	{
		if (!Interface::global().overlapped())
		{
			WSACloseEvent(ii->second->event);
			selfLocked->m_socketMap.erase( ii );
			::closesocket(s);
		}
		else
		{
			if (Interface::global().iocpLog())
				Socket::AnalyserLogWrite(boost::format("DBG: Close IoCompletionPort:     completionKey : %016llX, ")
					% getCompletionKey(s));

			::closesocket(s);
			selfLocked->m_socketMap.erase(ii);
		}
	}
	else if ( ii != selfLocked->m_socketMap.end() )
	{
		// Trace Erreur
	}
	else
	{
		// Trace Erreur
	}
}

void SocketManager::prepareHandleArray( Handles &handles ) volatile
{
	handles.clear();

	SocketManager::Locked selfLocked( this );

	handles.reserve( selfLocked->m_socketMap.size() + 1 );
	handles.push_back( selfLocked->m_event );
	for ( SocketMap::iterator ii = selfLocked->m_socketMap.begin(); ii != selfLocked->m_socketMap.end(); ++ii )
	{
		handles.push_back( ii->second->event );
	}
}

DWORD SocketManager::socketProcessing(LPVOID unused)
{
	Handles handles;
	do {
		int i = 0;

		prepareHandleArray( handles );

		DWORD waitResult = WSAWaitForMultipleEvents( (DWORD)handles.size(), &(*handles.begin()), FALSE, INFINITE, FALSE );

		if ( waitResult == WAIT_FAILED )
		{
			// Tracer erreur
		}

		if ( waitResult >= WAIT_OBJECT_0 + m_socketMap.size() )
		{
			// tracer erreur
		}

		WSAResetEvent( handles[ waitResult - WAIT_OBJECT_0 ] );

		if ( waitResult > WAIT_OBJECT_0 )
		{
			for ( SocketMap::iterator ii = m_socketMap.begin(); ii != m_socketMap.end(); ++ii )
			{
				if (ii->second->event == handles[waitResult - WAIT_OBJECT_0])
				{
					WSANETWORKEVENTS networkEvents;
					WSAEnumNetworkEvents( ii->first, ii->second->event, &networkEvents );

					if ( networkEvents.lNetworkEvents & FD_READ )
						Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Read, ii->second->socketId, networkEvents.iErrorCode[FD_READ_BIT] ) );

					if ( networkEvents.lNetworkEvents & FD_WRITE )
						Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Write, ii->second->socketId, networkEvents.iErrorCode[FD_WRITE_BIT] ) );

					if ( networkEvents.lNetworkEvents & FD_ACCEPT )
						Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Accept, ii->second->socketId, networkEvents.iErrorCode[FD_ACCEPT_BIT] ) );

					if ( networkEvents.lNetworkEvents & FD_CONNECT )
						Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Connect, ii->second->socketId, networkEvents.iErrorCode[FD_CONNECT_BIT] ) );

					if ( networkEvents.lNetworkEvents & FD_CLOSE )
						Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Close, ii->second->socketId, networkEvents.iErrorCode[FD_CLOSE_BIT] ) );

					break;
				}
			}
		}
	}
	while ( !m_stopSocketProcessing );

	return 0;
}

size_t SocketManager::nbOpenedSockets() volatile
{
	SocketManager::Locked selfLocked( this );
	return selfLocked->m_socketMap.size();
}

BOOL SocketManager::analyserValueTimerCallback(PCHAR paucChannelAddress, USHORT usIdCnx, PULONG pulTimeSession, PULONG pulTimeInactivity)
{
	return FALSE;
}

ULONG SocketManager::OpenedSocketData::increment()
{
	return InterlockedIncrement(&counter);
}

ULONG SocketManager::OpenedSocketData::decrement()
{
	return InterlockedDecrement(&counter);
}

SocketManager::OpenedSocketDataPtr SocketManager::OpenedSocketDataPtr::attach(OpenedSocketData* impl)
{
	return OpenedSocketDataPtr(impl);
}

SocketManager::OpenedSocketData* SocketManager::OpenedSocketDataPtr::detach()
{
	OpenedSocketData* tmp = m_impl;
	m_impl = 0;
	return tmp;
}


SocketManager::OpenedSocketData* SocketManager::OpenedSocketDataPtr::lock()
{
	if (m_impl == 0)
		return 0;
	m_impl->increment();
	return m_impl;
}

SocketManager::OpenedSocketData* SocketManager::OpenedSocketDataPtr::unlock()
{
	if (m_impl == 0)
		return 0;

	if (m_impl->decrement() == 0)
	{
		delete m_impl;
		m_impl = 0;
	}
	return m_impl;
}

} }
