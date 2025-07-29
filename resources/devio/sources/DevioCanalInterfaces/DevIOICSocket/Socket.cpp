//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4355 4251 )
#endif

#include <Winsock2.h>
#include <Ws2tcpip.h>
#include <Mstcpip.h>
#include <Mswsock.h>

#include "Socket.h"
#include "Error.h"
#include "Interface.h"
#include "ActionAccept.h"
#include "EventSocket.h"
#include "EventTimerSocket.h"
#include "DevIOKitTrace.h"
#include "ActionDisconnection.h"

namespace DevIO { namespace ICSocket {

//-----------------------------------------------------------------------------
// class AutoAddrInfo
class AutoAddrInfo
{
	public:
		AutoAddrInfo()
			: m_addrinfo(0)
		{
		}

		~AutoAddrInfo()
		{
			if ( m_addrinfo )
				freeaddrinfo( m_addrinfo );
		}

		const addrinfo * get() const
		{
			return m_addrinfo;
		}

		addrinfo * * put()
		{
			if ( m_addrinfo )
			{
				freeaddrinfo( m_addrinfo );
				m_addrinfo = 0;
			}

			return & m_addrinfo;
		}

	private:
		addrinfo * m_addrinfo;
};

typedef void (Socket::*StartNextAction)();

template<class Event>
void processEventForSocket(const Event & event, Socket & socket, Socket::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Socket.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		Socket::AnalyserError(boost::format(" Unexpected event for Socket(%s)") % socket.id );
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction( event );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd( result );
	}
	catch ( Error & e )
	{
		Socket::AnalyserError(boost::format(" Error while processing event for Socket(%s)\n %s")
			% socket.id
			% e );

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(socket.*startNextAction)();
}

long Socket::m_nextHandle = 0;
Socket::ErrorMessageCacheMap Socket::errorMessageCache;
DevIOMutex Socket::errorMessageCacheMutex;

Socket::Socket(const SocketId & aId)
	: id( aId )
	, m_connected( false )
	, m_disconnecting( false )
	, m_failed( false )
	, m_accept(false)
	, m_renegotiate(false)
	, m_realSocket( INVALID_SOCKET )
	, m_socketOwner( false )
	, m_status( DEVIO_NO_OK )
	, m_dontNotifyStatusCount( 0 )
	, m_port(0)
	, m_kind(Unknown)
	, m_istls(false)
	, m_renamed(false)
	, m_retryListen(0)
	, m_bound(false)
	, m_ignored(false)
	, m_cert("")
{
	Socket::AnalyserLogWrite(boost::format( "DBG: Socket(%s) : constructor called")
		% id );

	memset( &m_currentConnectionInfos, 0, sizeof m_currentConnectionInfos );
	if (id.callAddress.find("-TCP") != std::string::npos)
		m_kind = Stream;
	else if (id.callAddress.find("-UDP") != std::string::npos)
		m_kind = Datagram;

	m_timerActivity.setCallBack(this, &Socket::timerActivity);
	m_timerSession.setCallBack(this, &Socket::timerSession);

	if (Interface::global().overlapped())
	{
		m_readRequest.reset( new OverlappedRequest );
		m_writeRequest.reset( new OverlappedRequest );
	}
}

Socket::~Socket()
{
	Socket::AnalyserLogWrite(boost::format( "DBG: Socket(%s) : destructor called")
		% id );

	bool cancel = false;
	if (m_readRequest.get() != 0 && !HasOverlappedIoCompleted(&m_readRequest->overlapped))
	{
		Socket::AnalyserLogWrite(boost::format("DBG: Socket(%s) : read request(%s) not completed") % id % m_readRequest->eventType);
#if _MSC_VER >= 1400
		CancelIoEx((HANDLE)m_realSocket, &m_readRequest->overlapped);
		cancel = true;
#endif
	}

	if (m_writeRequest.get() != 0 && !HasOverlappedIoCompleted(&m_writeRequest->overlapped))
	{
		Socket::AnalyserLogWrite(boost::format("DBG: Socket(%s) : write request(%s) not completed") % id % m_writeRequest->eventType);
#if _MSC_VER >= 1400
		CancelIoEx((HANDLE)m_realSocket, &m_writeRequest->overlapped);
		cancel = true;
#endif
	}

	if (cancel)
		SleepEx(0, TRUE); // the completion will be called here

	if (m_retryListen != 0)
	{
		delete m_retryListen;
		m_retryListen = 0;
	}

	m_destination = "";
	if (m_connected)
	{
		this->close();
		SleepEx(0, TRUE); // the completion will be called here
	}
	else
	{
		Interface::global().socketManager().closeSocket(m_realSocket, id);
	}

#if _MSC_VER >= 1400
	if ((m_readRequest.get() != 0 && !HasOverlappedIoCompleted(&m_readRequest->overlapped)) ||
		(m_writeRequest.get() != 0 && !HasOverlappedIoCompleted(&m_writeRequest->overlapped)))
		Socket::AnalyserLogWrite(boost::format("DBG: Socket(%s) : request still pending") % id);
#endif

	m_timerActivity.stop();
	m_timerSession.stop();

	cleanActions();
}

void Socket::cleanActions()
{
	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

void Socket::timeoutDisconnect()
{
	//cleanActions();
	startAction( new ActionDisconnectionOnTimeout(*this) );
}

bool Socket::connected() const
{
	return m_connected;
}

void Socket::setConnected(bool connected, bool stop)
{
	m_connected = connected;
}

bool Socket::doReadFailed() const
{
	return m_failed;
}

void Socket::setDoReadFailed(bool failed)
{
	m_failed = failed;
}

bool Socket::accept() const
{
	return m_accept;
}

void Socket::setAccept(bool accept)
{
	m_accept = accept;
}

bool Socket::renegotiate() const
{
	return m_renegotiate;
} 

void Socket::setRenegotiate(bool renegotiate)
{
	m_renegotiate = renegotiate;
}

Action::Result Socket::connect(const DEVIO_SRV_CNX & connectionInfos, bool canStartTimers)
{
	if (m_connected)
		return Action::Completed;

	m_equipmentAddress = (LPCSTR)connectionInfos.aucEquipmentAddress;

	if(m_kind == Stream)
	{
		if( &Interface::global().socketManager() == NULL )
			return Action::Failed;

		m_realSocket	= Interface::global().socketManager().openStreamSocket(id, m_istls);
		m_socketOwner	= true;
	}
	else if (m_kind == Datagram)
	{
		size_t pos = id.callAddress.rfind(' ');
		std::string serverAddress = std::string("-UDP") + id.callAddress.substr(pos);
		SocketAutoErasePtr server = Interface::global().sockets.find(SocketId(serverAddress));
		if (!server)
			return Action::Failed;

		m_realSocket = server->m_realSocket;
		m_port = server->m_port;
		m_socketOwner = false;
	}
	else
		return Action::Failed;

	if (m_realSocket == INVALID_SOCKET)
		return Action::Failed;

	if (!Interface::global().overlapped())
	{
		unsigned long mode = 1;
		::ioctlsocket(m_realSocket, FIONBIO, &mode);
	}

	m_currentConnectionInfos = connectionInfos;
	m_currentConnectionInfos.ulContext = id.handle;

	if (m_kind == Datagram)
	{
		if (canStartTimers)
			startTimers();
		return Action::Completed;
	}

	AutoAddrInfo to;
	if (!setSocketDestinationAddress( to ))
		return Action::Failed;

	bool error;
	int err;
	if (Interface::global().overlapped())
	{
		static LPFN_CONNECTEX ConnectEx = 0;
		if (ConnectEx == 0)
		{
			DWORD bytesReturned;
			GUID guid = WSAID_CONNECTEX;
			WSAIoctl(m_realSocket, SIO_GET_EXTENSION_FUNCTION_POINTER, &guid, sizeof(guid), &ConnectEx, sizeof ConnectEx, &bytesReturned, 0, 0);
		}

		m_writeRequest.reset( new OverlappedRequest );
		m_writeRequest->eventType = EventSocket::Connect;

		struct sockaddr_in local;
		memset(&local, 0, sizeof(local));
		local.sin_family = AF_INET;
		local.sin_addr.s_addr = INADDR_ANY;
		local.sin_port = 0;
		int rc = ::bind(m_realSocket, (SOCKADDR*) &local, sizeof(local));
		if (rc == NO_ERROR)
			m_bound = true;

		SocketManager::OpenedSocketDataPtr reserve = Interface::global().socketManager().getSocketData(m_realSocket);
		error = ConnectEx(m_realSocket, to.get()->ai_addr, (int)to.get()->ai_addrlen, NULL, 0, NULL, &m_writeRequest->overlapped) == 0;
		err = WSAGetLastError();
		if (Interface::global().iocpLog())
			Socket::AnalyserLogWrite(boost::format("DBG: ConnectEx         :     request : %016llX, "
				"bytesTransferred : %4lu, "
				"completionKey : %16llX, "
				"return : %d, "
				"lastError : " PRERROR "")
				% ((ULONG_PTR)&m_writeRequest->overlapped)
				% (int)to.get()->ai_addrlen
				% Interface::global().socketManager().getCompletionKey(m_realSocket)
				% error
				% FORMAT_ERROR_MESSAGE(err));
		if (error && err == WSA_IO_PENDING)
			reserve.detach();
	}
	else
	{
		error = ::connect(m_realSocket, to.get()->ai_addr, (int)to.get()->ai_addrlen) == SOCKET_ERROR;
		if(error)
			err = WSAGetLastError();
	}

	if (error)
	{
		if (err == WSA_IO_PENDING)
		{
			Socket::AnalyserLogWrite(boost::format( "DBG: Socket(%s) : connection io pending") % id );
			return Action::StillActive;
		}

		m_port = ntohs( reinterpret_cast<sockaddr_in *>(to.get()->ai_addr)->sin_port );
		if (err == WSAEWOULDBLOCK)
		{
			Socket::AnalyserLogWrite(boost::format( "DBG: Socket(%s) : connection would block : " PRERROR "") % id % FORMAT_ERROR_MESSAGE(err) );
			return Action::StillActive;
		}

		Socket::AnalyserError(boost::format( "Socket(%s) : Error connecting : %s") % id % err );
		close();
		return Action::Failed;
	}

	if (canStartTimers)
		startTimers();
	return Action::Completed;
}

void Socket::startTimers()
{
	ULONG ulWarningTimeOut = DevIOFindTimeOutRatio((PSZ) m_currentConnectionInfos.sChannelParameters.aucParameters,
													  (PSZ) DEVIO_ARGUMENT_WARNING_SESSION,
													  m_currentConnectionInfos.sChannelParameters.ulTimeOutSession);
	if(ulWarningTimeOut)	
		m_timerSession.setWarningCallBack(this,&Socket::timerWarningSessionCallback, ulWarningTimeOut);

	if ( m_currentConnectionInfos.sChannelParameters.ulTimeOutSession )
		m_timerSession.start( m_currentConnectionInfos.sChannelParameters.ulTimeOutSession * 1000U );

	ulWarningTimeOut = DevIOFindTimeOutRatio((PSZ) m_currentConnectionInfos.sChannelParameters.aucParameters,
													  (PSZ) DEVIO_ARGUMENT_WARNING_INACTIVITY,
													  m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay);
	if(ulWarningTimeOut)	
		m_timerActivity.setWarningCallBack(this,&Socket::timerWarningInactivityCallback, ulWarningTimeOut);

	if ( m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay )
		m_timerActivity.start( m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay * 1000U );
}

void Socket::restartTimers()
{
	if ( m_currentConnectionInfos.sChannelParameters.ulTimeOutSession )
		m_timerSession.restart();

	if ( m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay )
		m_timerActivity.restart();
}

Action::Result Socket::send(const std::string &data)
{
	m_dataToSend += data;

	return doWrite();
}

bool Socket::close()
{
	if ( !m_socketOwner || !(m_bound || m_connected) || !m_destination.empty() )
	{
		m_connected = false;
		return false;
	}

	if (&Interface::global().socketManager() != NULL)
		Interface::global().socketManager().closeSocket(m_realSocket, id);

	m_realSocket = INVALID_SOCKET;
	m_connected = false;
	m_bound = false;
	m_socketOwner = false;
	return true;
}

void Socket::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push( action );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

bool Socket::isUnneeded() const
{
	bool unNeeded = !m_connected && !(m_disconnecting && Interface::global().overlapped()) && m_actions.empty();
	Socket::AnalyserLogWrite(boost::format( "DBG: Socket::isUnneeded(%s) : connected:%d, disconnecting:%d, actions size:%d => unneeded:%d")
		% id
		% (m_connected ? 1 : 0)
		% (m_disconnecting ? 1 : 0)
		% m_actions.size()
		% (unNeeded ? 1 : 0) );
	return unNeeded;
}

void Socket::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if ( result == Action::StillActive )
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd( result );
		}
		catch ( Error & e )
		{
			Socket::AnalyserError(boost::format( "\n Error while processing event for Socket(%s)\n %s")
				% id
				% e );

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Socket::processEvent(const EventSocket & evnt)
{
	if (m_actions.empty() || evnt.kind == EventSocket::Accept || evnt.kind == EventSocket::AcceptComplete)
		socketNotification(evnt);
	else
		processEventForSocket(evnt, *this, m_actions, &Socket::startNextAction);
}

void Socket::processEvent(const EventEndResolve & evnt)
{
	processEventForSocket(evnt, *this, m_actions, &Socket::startNextAction);
}

void Socket::processEvent(const EventTimerSocket & evnt)
{
	if (m_actions.empty())
	{
		switch (evnt.kind)
		{
		case EventTimerSocket::ActivityWarning:
			setStatus( DEVIO_WARNING_INACTIVITY_TIME );
			break;
		case EventTimerSocket::Activity:
			setStatus( DEVIO_TIMEOUT_ACTIVITY );
			timeoutDisconnect();
			break;
		case EventTimerSocket::SessionWarning:
			setStatus( DEVIO_WARNING_SESSION_TIME );
			break;
		case EventTimerSocket::Session:
			setStatus( DEVIO_TIMEOUT_SESSION );
			timeoutDisconnect();
			break;
		default:
			break;
		}
	}
	else
		processEventForSocket(evnt, *this, m_actions, &Socket::startNextAction);
}

void Socket::timerActivity(const DevIOTimerEvent & event)
{
	Socket::AnalyserError(boost::format("Socket(%s): inactivity timeout (%d)")
		% id % m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay );
	Interface::global().eventManager.pushEvent(
		new EventTimerSocket( id, event, EventTimerSocket::Activity )
		);
}

void Socket::timerSession(const DevIOTimerEvent & event)
{
	Socket::AnalyserError(boost::format("Socket(%s): session timeout (%d)")
		% id % m_currentConnectionInfos.sChannelParameters.ulTimeOutSession );
	Interface::global().eventManager.pushEvent(
		new EventTimerSocket( id, event, EventTimerSocket::Session )
		);
}

void Socket::timerWarningSessionCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerSocket( id, event, EventTimerSocket::SessionWarning )
		);
}

void Socket::timerWarningInactivityCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerSocket( id, event, EventTimerSocket::ActivityWarning )
		);
}

e_DEVIO_Status Socket::setStatus( e_DEVIO_Status s )
{
	if ( m_status != s )
	{
		m_status = s;
//		traceStatus();

		if ( m_dontNotifyStatusCount == 0 )
		{

			DEVIO_SRV_STATUS srvStatus;
			memset( &srvStatus, 0, sizeof(srvStatus) );
			srvStatus.sObjectId.usObjectType = DEVIO_CHANNEL;
			srvStatus.sObjectId.hObjectHandle = Interface::global().handle();
			srvStatus.sStatus.usChannel = m_status;
			strcpy((PSTR) srvStatus.aucEquipmentCallAddress,(PSTR) id.callAddress.c_str());

			USHORT reqSendResult = DevIOReqSend(
				(PSTR) Interface::global().serverName().c_str(),
				DEVIO_RID_STATUS,
				&srvStatus,
				sizeof(srvStatus),
				DEVIO_PRIORITY_MIDDLE_LOW
				);
		}
	}

	return m_status;
}

bool Socket::setSocketDestinationAddress(AutoAddrInfo& servinfo)
{
	size_t	pos1 = id.callAddress.find(' '),
			pos2 = id.callAddress.rfind(' ');

	struct addrinfo hints;

	memset(&hints, 0, sizeof hints);
	hints.ai_family = AF_INET;
	hints.ai_socktype = m_kind;

	if (pos1 == std::string::npos || pos2 == std::string::npos || pos1 == pos2 )
		return false;

	if (id.callAddress[pos1+1] != 'S' && id.callAddress[pos1+2] != ' ')
		return false;

	pos1 += 2;

	std::string server = id.callAddress.substr(pos1+1, pos2 - pos1 - 1);
	std::string port;
	if (m_port != 0)
		port = ( boost::format("%s") % m_port ).str();
	else
		port = id.callAddress.substr(pos2+1);

	int status = ::getaddrinfo(server.c_str(), port.c_str(), &hints, servinfo.put());

	return status == 0;
}

void Socket::notifyUnsolicitedConnectionError()
{/*
	_DEVIO_ID sObjectId;
	memset( &sObjectId, 0, sizeof sObjectId );
	sObjectId.hObjectHandle	= Interface::global().handle();
	sObjectId.usObjectType = DEVIO_CHANNEL ;

	std::string callAddress = "-PSTN ";
	callAddress += m_incomingCallId;

	DevIOAnalyserMsg("DevIOIncomingConnectionError( sDevIoContext.aucServerName, &sObjectId, %s, <%s> )",DevIOStatus2Text(m_status),callAddress.c_str());
	DevIOIncomingConnectionError( (PSZ)Interface::global().serverName().c_str(), &sObjectId, m_status, (PSZ)callAddress.c_str() );
*/}

void Socket::notifyUnsolicitedConnection( const std::string &callAddress, long handle )
{
	if (m_ignored)
	{
		Socket::AnalyserMsg(boost::format("Socket(%s): Unsolicited connection ignored for %s (%s)")
			% id % callAddress % handle);
		return;
	}
	Socket::AnalyserMsg(boost::format("Socket(%s): notifyUnsolicitedConnection %s (%s) => <%s>")
		% id % callAddress % handle
		% (m_destination.empty() ? (PSZ) m_currentConnectionInfos.aucEquipmentInterfaceName : m_destination.c_str()));
	setStatus( DEVIO_INCOMING_CALL );

	// Construire m_currentConnectionInfos
//	memset( &m_currentConnectionInfos, 0, sizeof(m_currentConnectionInfos) );
	m_currentConnectionInfos.sChannelInterface = Interface::global().channelInterface();
	m_currentConnectionInfos.sChannel = Interface::global().channel();
	m_currentConnectionInfos.sChannelParameters = m_currentConnectionInfos.sChannelParameters;
	m_currentConnectionInfos.hEquipmentHandle = DEVIO_NO_HANDLE;
	m_currentConnectionInfos.ulContext = handle;
	if (!m_destination.empty())
		m_destination.copy( (PSZ) m_currentConnectionInfos.aucEquipmentInterfaceName, DEVIO_LEN_OBJECT_NAME );
	callAddress.copy( (PSZ) m_currentConnectionInfos.aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS );

	if (Interface::global().incomingMode() == Interface::IncomingModeIE ||
		Interface::global().incomingMode() == Interface::IncomingModeDevioAndIE /* ||
		Interface::global().incomingMode() == Interface::IncomingModeDevioIfCallIdOrIE && m_currentConnectionCallId.empty() */ )
	{
		_DEVIO_STATUS devioStatus;
		memset( &devioStatus, 0, sizeof(devioStatus) );
		devioStatus.usChannel = m_status;

		USHORT lnkEventResult = DevIOLnkEvent(
			(PSTR) m_currentConnectionInfos.aucEquipmentInterfaceName,
			const_cast<char *>( Interface::global().channelAddress().c_str() ),
			(PSTR) m_currentConnectionInfos.aucEquipmentCallAddress,
			0,
			0,
			handle,
			devioStatus
			);
	}

	if (Interface::global().incomingMode() == Interface::IncomingModeDevioAndIE ||
		Interface::global().incomingMode() == Interface::IncomingModeDevio /* ||
		Interface::global().incomingMode() == Interface::IncomingModeDevioIfCallIdOrIE && !m_currentConnectionCallId.empty() */ )
	{
		m_currentConnectionInfos.sHeader.sStatus.usChannel = DEVIO_CONNECTION;

		USHORT reqSendResult = DevIOReqSend(
			const_cast<char *>( Interface::global().serverName().c_str() ),
			DEVIO_RID_UNSOLLICITED_CONNECTION,
			&m_currentConnectionInfos,
			sizeof( m_currentConnectionInfos ),
			DEVIO_PRIORITY_MIDLE_LOW
			);
	}
}

void Socket::notifyUnsolicitedDisconnection()
{
	if (m_ignored)
	{
		Socket::AnalyserMsg(boost::format("Socket(%s): Unsolicited disconnection ignored") % id);
		return;
	}

	Socket::AnalyserLogWrite(boost::format( "DBG: Socket(%s): notifyUnsolicitedDisconnection") % id );

	DontNotifyChannelStatus dontNotifyChannelStatus(*this);
	setStatus( DEVIO_DISCONNECTION );

	if (Interface::global().incomingMode() == Interface::IncomingModeIE ||
		Interface::global().incomingMode() == Interface::IncomingModeDevioAndIE /* ||
		Interface::global().incomingMode() == Interface::IncomingModeDevioIfCallIdOrIE && m_currentConnectionCallId.empty() */ )
	{
		_DEVIO_STATUS devioStatus;
		memset( &devioStatus, 0, sizeof(devioStatus) );
		devioStatus.usChannel = m_status;
		devioStatus.usEquipment = m_status;

		USHORT lnkEventResult = DevIOLnkEvent(
			(PSTR) m_currentConnectionInfos.aucEquipmentInterfaceName,
			const_cast<char *>( Interface::global().channelAddress().c_str() ),
			(PSTR) m_currentConnectionInfos.aucEquipmentCallAddress,
			0,
			0,
			id.handle,
			devioStatus
			);
/*		if ( lnkEventResult != DEVIO_OK )
		{
			ErrorStatus errorStatus = ErrorStatus::create( lnkEventResult, "DevIOLnkEvent()" );
			DevIOAnalyserError( const_cast<char *>( errorStatus.why().c_str() ) );
		}
*/	}

	m_currentConnectionInfos.sHeader.sStatus.usChannel = m_status;

	USHORT reqSendResult = DevIOReqSend(
		const_cast<char *>( Interface::global().serverName().c_str() ),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		&m_currentConnectionInfos,
		sizeof( m_currentConnectionInfos ),
		DEVIO_PRIORITY_MIDLE_LOW
		);
/*	if ( reqSendResult != DEVIO_OK )
	{
		ErrorStatus errorStatus = ErrorStatus( reqSendResult, "DevIOReqSend()" );
		DevIOAnalyserError( const_cast<char *>( errorStatus.why().c_str() ) );
	}*/
}

void Socket::traceData(int line, const char *callAddress, const char *data, USHORT nb)
{
	char buffer[10];
	std::string header = (boost::format("%s%s")
		% (Interface::global().quiet() ? std::string() : std::string("<") + callAddress + ">/")
		% (Interface::global().reallyQuiet() ? "" : _itoa((int)m_realSocket,buffer,10))).str();
	DevIOAnalyserLinesID(
		line,
		(PSZ) header.c_str(),
		(PSTR) data,
		nb,
		false, false, false, false, false, false);
}

Action::Result Socket::doRead()
{
	char buffer[DATA_BUFFER_SIZE];
	int nb,err;
	struct sockaddr_in from;
	int fromlen = sizeof from;
	if (Interface::global().overlapped())
	{
		m_readRequest.reset( new OverlappedRequest );
		m_readRequest->eventType = EventSocket::Read;
		m_readRequest->buffer.len = DATA_BUFFER_SIZE;
		m_readRequest->buffer.buf = m_readRequest->dataBuffer;
		m_readRequest->fromLen = 0;
	}
	if (m_kind == Socket::Stream && m_readRequest.get() != 0)
	{
		DWORD flags = 0;
		if (Interface::global().iocpLog())
			Socket::AnalyserLogWrite(boost::format("DBG: WSARecv           :     request : %016llX, "
				"bytesTransferred : %4lu, "
				"completionKey : %016llX, ")
				% ((ULONG_PTR)&m_readRequest->overlapped)
				% m_readRequest->buffer.len
				% Interface::global().socketManager().getCompletionKey(m_realSocket));
		SocketManager::OpenedSocketDataPtr reserve = Interface::global().socketManager().getSocketData(m_realSocket);
		nb = WSARecv(m_realSocket, &m_readRequest->buffer, 1, 0, &flags, &m_readRequest->overlapped, 0);
		err = WSAGetLastError();
		if ((nb != 0 || err != 0) && err != ERROR_IO_PENDING && Interface::global().iocpLog())
			Socket::AnalyserLogWrite(boost::format("DBG: WSARecv           :     request : %016llX, "
				"bytesTransferred : %4lu, "
				"completionKey : %16llX, "
				"return : %d, "
				"lastError : " PRERROR "")
				% ((ULONG_PTR)&m_readRequest->overlapped)
				% m_readRequest->buffer.len
				% Interface::global().socketManager().getCompletionKey(m_realSocket)
				% nb
				% FORMAT_ERROR_MESSAGE(err));

		if (nb == 0 || err == WSA_IO_PENDING)
		{
			nb = 0; // Overlapped / différé
			reserve.detach();
		}
	}
	else if (m_kind == Socket::Stream)
	{
		nb = ::recv( m_realSocket, buffer, sizeof buffer, 0 );
		if(nb == SOCKET_ERROR)
			err = WSAGetLastError();
	}
	else if (m_readRequest.get() != 0)
	{
		DWORD flags = 0;
		m_readRequest->fromLen = sizeof m_readRequest->fromBuffer;

		SocketManager::OpenedSocketDataPtr reserve = Interface::global().socketManager().getSocketData(m_realSocket);
		nb = WSARecvFrom(m_realSocket, &m_readRequest->buffer, 1, 0, &flags,
							reinterpret_cast<struct sockaddr *>( &m_readRequest->fromBuffer ), &m_readRequest->fromLen,
							&m_readRequest->overlapped, 0);
		err = WSAGetLastError();
		if (Interface::global().iocpLog())
			Socket::AnalyserLogWrite(boost::format("DBG: WSARecvFrom       :     request : %016llX, "
				"bytesTransferred : %4lu, "
				"completionKey : %16llX, "
				"return : %d, "
				"lastError : " PRERROR "")
				% ((ULONG_PTR)&m_readRequest->overlapped)
				% m_readRequest->buffer.len
				% Interface::global().socketManager().getCompletionKey(m_realSocket)
				% nb
				% FORMAT_ERROR_MESSAGE(err));

		if (nb == 0 || err == WSA_IO_PENDING)
		{
			nb = 0; // Overlapped / différé
			reserve.detach();
		}
	}
	else 
	{
		nb = ::recvfrom( m_realSocket, buffer, sizeof buffer, 0, reinterpret_cast<struct sockaddr *>( &from ), &fromlen );
		if(nb == SOCKET_ERROR)
			err = WSAGetLastError();
	}

	if (nb == SOCKET_ERROR)
	{
		if (err != WSAEWOULDBLOCK)
		{
			Socket::AnalyserLinesError(boost::format("<%s: Error %s>") % id % err );
			m_readRequest.reset();
			Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Close, id, err ) );
		}
		return Action::Failed;
	}

	std::string callAddress = id.callAddress;
	if (!Interface::global().overlapped() && m_kind == Socket::Datagram)
	{
		callAddress = ( boost::format("-UDP S %u.%u.%u.%u %u")
						% (unsigned int)from.sin_addr.S_un.S_un_b.s_b1
						% (unsigned int)from.sin_addr.S_un.S_un_b.s_b2
						% (unsigned int)from.sin_addr.S_un.S_un_b.s_b3
						% (unsigned int)from.sin_addr.S_un.S_un_b.s_b4
						% (unsigned int)ntohs( from.sin_port ) ).str();
	}

	if (!Interface::global().overlapped() && m_kind == Socket::Datagram )
	{
		SocketAutoErasePtr socket = Interface::global().sockets.find( SocketId( callAddress, id.handle ) );
		if (!socket)
		{
			std::string callAddress2 = ( boost::format("-UDP S %u.%u.%u.%u %u")
							% (unsigned int)from.sin_addr.S_un.S_un_b.s_b1
							% (unsigned int)from.sin_addr.S_un.S_un_b.s_b2
							% (unsigned int)from.sin_addr.S_un.S_un_b.s_b3
							% (unsigned int)from.sin_addr.S_un.S_un_b.s_b4
							% (unsigned int)m_port ).str();
			socket = Interface::global().sockets.find( SocketId( callAddress2, id.handle ) ); // Socket entrant en conversation
			if (!socket)
			{
				socket = Interface::global().sockets.findOrCreate( SocketId( callAddress2, id.handle ) ); // Premier message
				socket->initialize( *this, ntohs( from.sin_port ) );

				UINT32 ignoredAddress, ignoredAddressMask;
				Interface::global().ignoredCallers(ignoredAddress, ignoredAddressMask);
				if (ignoredAddress != 0 && (from.sin_addr.S_un.S_addr & ignoredAddressMask) == ignoredAddress)
					socket->ignored(true);

				if (socket->ignored())
				{
					Socket::AnalyserMsg(boost::format("Socket(%s): Unsolicited connection ignored for %s")
						% id % socket->id.callAddress % socket->id.handle);
				}
				else
					notifyUnsolicitedConnection( callAddress2, ++m_nextHandle );
			}
		}
		if (socket)
		{
			Interface::global().eventManager.pushEvent( new EventSocket(EventSocket::ReadWithData, socket->id, std::string(buffer, nb)) );
		}

		traceData(DEVIO_ANALYSER_RECEIVE, callAddress.c_str(), buffer, nb);
		DevIOAnalyserClearError();
		return Action::Completed;
	}
	else if (nb > 0)
	{
		char buf[20];
		std::string idString = callAddress + "," + _itoa(id.handle, buf, 10);
		traceData(DEVIO_ANALYSER_RECEIVE, idString.c_str(), buffer, nb);
		DevIOAnalyserClearError();
	}

	if (nb > 0)
		doRead( std::string( buffer, nb ) );

	return Action::StillActive;
}

Action::Result Socket::doRead(const std::string &d, const std::string &f)
{
	if (m_kind == Datagram && !m_destination.empty())
	{
		const sockaddr_in &from = *reinterpret_cast<const sockaddr_in *>(f.data());
		std::string callAddress = ( boost::format("-UDP S %u.%u.%u.%u %u")
						% (unsigned int)from.sin_addr.S_un.S_un_b.s_b1
						% (unsigned int)from.sin_addr.S_un.S_un_b.s_b2
						% (unsigned int)from.sin_addr.S_un.S_un_b.s_b3
						% (unsigned int)from.sin_addr.S_un.S_un_b.s_b4
						% (unsigned int)ntohs( from.sin_port ) ).str();

		SocketAutoErasePtr socket = Interface::global().sockets.find( SocketId( callAddress, id.handle ) );
		if (!socket && from.sin_addr.S_un.S_addr != 0)
		{
			std::string callAddress2 = ( boost::format("-UDP S %u.%u.%u.%u %u")
							% (unsigned int)from.sin_addr.S_un.S_un_b.s_b1
							% (unsigned int)from.sin_addr.S_un.S_un_b.s_b2
							% (unsigned int)from.sin_addr.S_un.S_un_b.s_b3
							% (unsigned int)from.sin_addr.S_un.S_un_b.s_b4
							% (unsigned int)m_port ).str();
			socket = Interface::global().sockets.find( SocketId( callAddress2, id.handle ) ); // Socket entrant en conversation
			if (!socket)
			{
				socket = Interface::global().sockets.findOrCreate( SocketId( callAddress2, id.handle ) ); // Premier message
				socket->initialize( *this, ntohs( from.sin_port ) );

				UINT32 ignoredAddress, ignoredAddressMask;
				Interface::global().ignoredCallers(ignoredAddress, ignoredAddressMask);
				if (ignoredAddress != 0 && (from.sin_addr.S_un.S_addr & ignoredAddressMask) == ignoredAddress)
					socket->ignored(true);

				if (socket->ignored())
				{
					Socket::AnalyserMsg(boost::format("Socket(%s): Unsolicited connection ignored for %s")
						% id % socket->id.callAddress % socket->id.handle);
				}
				else
					notifyUnsolicitedConnection( callAddress2, ++m_nextHandle );
			}
		}
		if (socket)
		{
			Interface::global().eventManager.pushEvent( new EventSocket(EventSocket::ReadWithData, socket->id, d) );
		}

		return Action::Completed;
	}
	if ( m_kind == Datagram && Interface::global().overlapped())
	{
		traceData(DEVIO_ANALYSER_RECEIVE, id.callAddress.c_str(), d.data(), d.size());
		DevIOAnalyserClearError();
	}

	if ( m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay && m_timerActivity.isRunning() )
		m_timerActivity.restart();

	if (m_ignored)
	{
		Socket::AnalyserMsg(boost::format("Socket(%s): Incoming data ignored ignored") % id);

		if (Interface::global().mirror())
		{
			send(d);
		}
	}
	else
	{
		_DEVIO_STATUS devioStatus;
		memset(&devioStatus, 0, sizeof(devioStatus));
		devioStatus.usChannel = DEVIO_OK; ///FIXME

		USHORT lnkEventResult = DevIOLnkEvent(
			(PSTR)m_currentConnectionInfos.aucEquipmentInterfaceName,
			const_cast<char*>(Interface::global().channelAddress().c_str()),
			(PSTR)m_currentConnectionInfos.aucEquipmentCallAddress,
			(ULONG)d.size(),
			reinterpret_cast<unsigned char*>(const_cast<char*>(d.data())),
			id.handle,
			devioStatus
		);
		/*	if ( lnkEventResult != DEVIO_OK )
			{
				ErrorStatus errorStatus = ErrorStatus( lnkEventResult, "DevIOLnkEvent()" );
				DevIOAnalyserError( const_cast<char *>( errorStatus.why().c_str() ) );
			}*/
	}
	return Action::StillActive;
}

Action::Result Socket::doWrite()
{
	if (m_dataToSend.empty())
		return Action::Completed;

	int nb = 0;
	if (Interface::global().overlapped())
	{
		m_writeRequest.reset( new OverlappedRequest );
		m_writeRequest->eventType = EventSocket::Write;
		if (m_dataToSend.size() > DATA_BUFFER_SIZE)
			m_writeRequest->buffer.len = DATA_BUFFER_SIZE;
		else
			m_writeRequest->buffer.len = (ULONG)m_dataToSend.size();
		memcpy(m_writeRequest->dataBuffer, m_dataToSend.data(), m_writeRequest->buffer.len);
		m_writeRequest->buffer.buf = m_writeRequest->dataBuffer;
	}

	int error;
	if (m_kind == Datagram)
	{
		AutoAddrInfo to;
		if (!setSocketDestinationAddress( to ))
			return Action::Failed;

		if (m_writeRequest.get() != 0)
		{
			memcpy(m_writeRequest->fromBuffer, id.callAddress.data(), id.callAddress.size());
			m_writeRequest->fromLen = (INT)id.callAddress.size();
			if (Interface::global().socketManager().getCompletionKey(m_realSocket) == (ULONG_PTR)-1)
				nb = 0;
			SocketManager::OpenedSocketDataPtr reserve = Interface::global().socketManager().getSocketData(m_realSocket);
			nb = WSASendTo(m_realSocket, &m_writeRequest->buffer, 1, 0, 0, to.get()->ai_addr, (int)to.get()->ai_addrlen, &m_writeRequest->overlapped, 0);
			error = WSAGetLastError();
			if (Interface::global().iocpLog())
				Socket::AnalyserLogWrite(boost::format("DBG: WSASendTo         :     request : %016llX, "
					"bytesTransferred : %4lu, "
					"completionKey : %16llX, "
					"return : %d, "
					"lastError : " PRERROR "")
					% ((ULONG_PTR)&m_writeRequest->overlapped)
					% m_writeRequest->buffer.len
					% Interface::global().socketManager().getCompletionKey(m_realSocket)
					% nb
					% FORMAT_ERROR_MESSAGE(error));
			if (nb == 0 || error == WSA_IO_PENDING)
			{
				nb = 0; // Overlapped / différé
				reserve.detach();
			}

			if (nb == 0 && (m_writeRequest->buffer.len != 0 && !m_istls))
			{
				size_t p = id.callAddress.rfind(' ');
				std::string callAddress = (boost::format("%s %s,%s")
					% id.callAddress.substr(0, p)
					% m_port
					% id.handle).str();
				traceData(DEVIO_ANALYSER_SEND, callAddress.c_str(), m_writeRequest->dataBuffer, m_writeRequest->buffer.len);
			}
		}
		else
		{
				nb = ::sendto(m_realSocket, m_dataToSend.data(), (int)m_dataToSend.size(), 0, to.get()->ai_addr, (int)to.get()->ai_addrlen);
			if(nb == SOCKET_ERROR)
				error = WSAGetLastError();
		}
	}
	else if (m_writeRequest.get() != 0)
	{
		if (Interface::global().iocpLog())
			Socket::AnalyserLogWrite(boost::format("DBG: WSASend           :     request : %016llX, "
				"bytesTransferred : %4lu, "
				"completionKey : %016llX, ")
				% ((ULONG_PTR)&m_writeRequest->overlapped)
				% m_writeRequest->buffer.len
				% Interface::global().socketManager().getCompletionKey(m_realSocket));
		SocketManager::OpenedSocketDataPtr reserve = Interface::global().socketManager().getSocketData(m_realSocket);
		nb = WSASend(m_realSocket, &m_writeRequest->buffer, 1, 0, 0, &m_writeRequest->overlapped, 0);
		error = (nb == SOCKET_ERROR ? WSAGetLastError() : 0);
		if ((nb != 0 || error != 0) && !(nb == -1 && error == WSA_IO_PENDING) && Interface::global().iocpLog())
			Socket::AnalyserLogWrite(boost::format("DBG: WSASend           :     request : %016llX, "
				"bytesTransferred : %4lu, "
				"completionKey : %16llX, "
				"return : %d, "
				"lastError : " PRERROR "")
				% ((ULONG_PTR)&m_writeRequest->overlapped)
				% m_writeRequest->buffer.len
				% Interface::global().socketManager().getCompletionKey(m_realSocket)
				% nb
				% FORMAT_ERROR_MESSAGE(error));
		if (nb == 0 || error == WSA_IO_PENDING)
		{
			nb = 0; // Overlapped / différé
			reserve.detach();
		}

		if (error == WSAENOTSOCK)
		{
			setConnected(false);
			notifyUnsolicitedDisconnection();
		}

		if (nb == 0 && (m_writeRequest->buffer.len != 0 && !m_istls))
		{
			size_t p = id.callAddress.rfind(' ');
			std::string callAddress = (boost::format("%s %s,%s")
				% id.callAddress.substr(0, p)
				% m_port
				% id.handle).str();
			traceData(DEVIO_ANALYSER_SEND, callAddress.c_str(), m_writeRequest->dataBuffer, m_writeRequest->buffer.len);
		}
	}
	else
	{
		error = NO_ERROR;
		nb = ::send(m_realSocket, m_dataToSend.data(), (int)m_dataToSend.size(), 0);
		if(nb == SOCKET_ERROR)
			error = WSAGetLastError();

		if (error == WSAENOTSOCK)
		{
			setConnected(false);
			notifyUnsolicitedDisconnection();
		}
	}

	if (nb == SOCKET_ERROR)
	{
		Socket::AnalyserLinesError(boost::format("<%s: Error " PRERROR ">") % id % FORMAT_ERROR_MESSAGE(error) );
		m_writeRequest.reset();
		Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::Close, id, error ) );
		return Action::Failed;
	}

	if (nb > 0)
	{
		size_t p = id.callAddress.rfind(' ');
		std::string callAddress = (boost::format("%s %s,%s")
			% id.callAddress.substr(0, p)
			% m_port
			% id.handle).str();
		traceData(DEVIO_ANALYSER_SEND, callAddress.c_str(), m_dataToSend.data(), nb);

		if ( m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay && m_timerActivity.isRunning())
			m_timerActivity.restart();
	}

	if (nb > 0)
		m_dataToSend.erase(0, nb);

	if (m_dataToSend.size())
		return Action::StillActive;

	return Action::Completed;
}

Action::Result Socket::doWrite(const std::string& data)
{
	traceData(DEVIO_ANALYSER_SEND, id.callAddress.c_str(), data.data(), data.size());
	DevIOAnalyserClearError();

	if ( m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay && m_timerActivity.isRunning() )
		m_timerActivity.restart();

	m_dataToSend.erase(0, data.size());

	if (m_dataToSend.size())
		return Action::StillActive;

	return Action::Completed;
}

Action::Result Socket::doAccept(SOCKET& s, struct sockaddr_in& from)
{
	if ( ( s = Interface::global().socketManager().accept( m_realSocket, from ) ) == INVALID_SOCKET )
	{
		if (WSAGetLastError() == WSAEWOULDBLOCK)
			return Action::StillActive;
		return Action::Failed;
	}

	return Action::Completed;
}

Action::Result Socket::doPostAccept(SOCKET s, const std::string& hostname, short localport, sockaddr_in f)
{
	SocketId socketId("", ++m_nextHandle);

	if ( ( s = Interface::global().socketManager().registerSocket( s, hostname, m_port, socketId, m_istls) ) == INVALID_SOCKET )
		return Action::Failed;

 	Socket::AnalyserMsg(boost::format( "Socket(%s) : Accepting new connection on %d => %d (remote port %u)") % socketId % m_realSocket % s % (USHORT)localport );

	SocketAutoErasePtr socket = Interface::global().sockets.findOrCreate( socketId );
	if (socket->connected())
	{
		Socket::AnalyserError(boost::format( "Socket(%s) : Another connection is already active on socket %s") % socketId % socket->m_realSocket );
		Interface::global().socketManager().closeSocket(s, socketId);
		return Action::Failed;
	}
	socket->initialize( *this, m_port, s );

	UINT32 ignoredAddress, ignoredAddressMask;
	Interface::global().ignoredCallers(ignoredAddress, ignoredAddressMask);
	if (ignoredAddress != 0 && (f.sin_addr.S_un.S_addr & ignoredAddressMask) == ignoredAddress)
		socket->ignored(true);

	if (Interface::global().overlapped())
		socket->doRead();

	if (socket->ignored())
	{
		Socket::AnalyserMsg(boost::format("Socket(%s): Unsolicited connection ignored for %s (%s)")
			% id % socketId.callAddress % socketId.handle);
		return Action::Completed;
	}

	socket->notifyUnsolicitedConnection( socketId.callAddress, socketId.handle );

	return Action::Completed;
}

Action::Result Socket::doConnect(int error)
{
	if (error)
	{
		Socket::AnalyserError(boost::format( "Socket(%s) : Error connecting : %s") % id % error );
		close();

		return Action::Failed;
	}

	struct sockaddr_in local;
	memset(&local, 0, sizeof(local));
	int locallen = sizeof(local);
	int rc = getsockname(m_realSocket, (sockaddr*)&local, &locallen);
	if (rc != SOCKET_ERROR)
		Socket::AnalyserMsg(boost::format( "Socket(%s) : connected on local port %u") % id % ntohs(local.sin_port) );

	if (Interface::global().overlapped())
		doRead();

	return Action::Completed;
}

Action::Result Socket::doClose()
{
	notifyUnsolicitedDisconnection();
	close();

	return Action::Completed;
}

void Socket::socketNotification(const EventSocket &event)
{
	switch (event.kind)
	{
	case EventSocket::Read:
		doRead();
		break;

	case EventSocket::ReadWithData:
		doRead(event.data);
		break;

	case EventSocket::Write:
		doWrite();
		break;

	case EventSocket::WriteWithData:
		doWrite(event.data);
		break;

	case EventSocket::Accept:
		{
		struct sockaddr_in from;
		SOCKET s;
		Action::Result result = doAccept(s, from);
		if (result == Action::Completed)
			startAction( new ActionAccept(*this, s, from) );
		break;
		}	
	case EventSocket::Connect:
		doConnect(event.error);
		break;

	case EventSocket::Close:
		doClose();
		break;

	case EventSocket::ReadComplete:
		if (event.error == 0 && !event.data.empty() && !m_istls && m_kind != Datagram)
		{
			char buf[20];
			std::string idString = id.callAddress + "," + _itoa(id.handle, buf, 10);
			traceData(DEVIO_ANALYSER_RECEIVE, idString.c_str(), event.data.data(), (USHORT)event.data.size());
			DevIOAnalyserClearError();
		}

		if (event.error == 0)
		{
			doRead(event.data, event.from); // Signaler les data
			doRead(); // Réamorcer l'overlapped
		}
		else
		{
			if (!m_disconnecting)
				close();
			notifyUnsolicitedDisconnection();
			setDisconnecting(false);
		}

		break;

	case EventSocket::WriteComplete:
		if (m_kind == Datagram && !event.from.empty())
		{
			std::string callAddress = event.from;
			SocketAutoErasePtr socket = Interface::global().sockets.find( SocketId( callAddress ) );
			if (socket)
			{
				Interface::global().eventManager.pushEvent( new EventSocket(EventSocket::WriteWithData, socket->id, event.data) );
			}
			break;
		}

		if ( m_currentConnectionInfos.sChannelParameters.ulInactivityDetectionDelay && m_timerActivity.isRunning() )
			m_timerActivity.restart();

		if (event.data.size() < m_dataToSend.size())
			m_dataToSend.erase(0, event.data.size());
		else
			m_dataToSend = "";

		doWrite();
		break;

	case EventSocket::AcceptComplete:
		{
			OverlappedRequestList::iterator ii;
			if ((ii = std::find_if(m_acceptRequests.begin(), m_acceptRequests.end(), Pred(event.overlapped) )) != m_acceptRequests.end())
				m_acceptRequests.erase(ii);

			initiateOverlappedAccept();

			SOCKET s = *(SOCKET *)event.data.data();
			char address[sizeof(sockaddr_in) + 16];
			memcpy(address, event.data.data() + sizeof(SOCKET), sizeof address);
			startAction( new ActionAccept(*this, s, *(struct sockaddr_in*)address));
		}
		break;
	}
}

bool Socket::initialize(const std::string &destination, const std::string &cert)
{
	if (&Interface::global().socketManager() == NULL)
		return false;

	if ( m_realSocket != INVALID_SOCKET )
		return true;

	if (id.callAddress.find("-TCP") != std::string::npos)
	{
		m_realSocket = Interface::global().socketManager().openStreamSocket(id, false, true);
		m_kind = Stream;
	}
	else if(id.callAddress.find("-TLS") != std::string::npos)
	{
		m_realSocket = Interface::global().socketManager().openStreamSocket(id, false, true);
		m_kind = Stream;
		m_istls = true;
		m_cert = cert;
	}
	else if (id.callAddress.find("-UDP") != std::string::npos)
	{
		m_realSocket = Interface::global().socketManager().openDatagramSocket(id);
		m_kind = Datagram;
	}
	else
		return false;

	if (m_realSocket == INVALID_SOCKET)
		return false;

	m_socketOwner = true;

	int status;
	int option = 1;
	if ( ( status = ::setsockopt( m_realSocket,  SOL_SOCKET,  SO_REUSEADDR,  (char *)&option, sizeof(option)) ) != 0 )
	{
		close();

		// Tracer status
		return false;
	}

	struct addrinfo hints;
	memset(&hints, 0, sizeof hints);
	hints.ai_family = AF_INET;
	hints.ai_socktype = m_kind;
	hints.ai_flags = AI_PASSIVE;

	AutoAddrInfo servinfo;
	if ( ( status = ::getaddrinfo(NULL, id.callAddress.substr( 5 ).c_str(), &hints, servinfo.put()) ) != 0 )
	{
		close();

		// Tracer status
		return false;
	}

	m_destinationTmp = destination;

	status = ::bind(m_realSocket, servinfo.get()->ai_addr, (int)servinfo.get()->ai_addrlen);
	if (status == NO_ERROR)
		m_bound = true;

	if ( status == -1 )
	{
		int error = WSAGetLastError();
		Socket::AnalyserError(boost::format( "Socket(%s) : bind error (" PRERROR "). Retrying...") % id % FORMAT_ERROR_MESSAGE(error) );

		if (m_retryListen == 0)
			m_retryListen = new DevIOTimer(this, &Socket::timerRetryListen);

		m_bound = false;
		m_connected = true;
		m_retryListen->start(1000, true);

		// Tracer erreur
		return false;
	}

	return endInitialize(servinfo);
}

bool Socket::endInitialize(AutoAddrInfo& servinfo)
{
	m_port = ntohs( reinterpret_cast<sockaddr_in *>(servinfo.get()->ai_addr)->sin_port );
	if ( m_kind == Stream )
	{
		int status;
		if (Interface::global().keepaliveTime() != 0 && Interface::global().keepaliveInterval())
		{
			struct tcp_keepalive vals;
			
			memset(&vals, 0, sizeof(vals));
			vals.onoff             = 1;    // non-zero means "enable"
			vals.keepalivetime     = Interface::global().keepaliveTime();
			vals.keepaliveinterval = Interface::global().keepaliveInterval();
			DWORD numBytesReturned = 0;  // not really used AFAICT
			if ( ( status = WSAIoctl(m_realSocket, SIO_KEEPALIVE_VALS, &vals, sizeof(vals), NULL, 0, &numBytesReturned, NULL, NULL)) != 0 )
			{
				Socket::AnalyserError(boost::format( "Socket(%s) : Error setting keepalive values (%s). Continuing...") % id % status );
			}
		}

		int option = 1;
		if ( ( status = ::setsockopt( m_realSocket,  SOL_SOCKET,  SO_KEEPALIVE, (char *)&option, sizeof(option)) ) != 0 )
		{
			close();

			// Tracer status
			return false;
		}

		//Sleep(20000);

		status = ::listen( m_realSocket, SOMAXCONN );
		if ( status == -1 )
		{
			close();

			// Tracer erreur
			return false;
		}

		if (Interface::global().overlapped())
			initiateOverlappedAccept();
	}
	else if ( m_kind == Datagram )
	{
		if (Interface::global().overlapped())
			doRead();
	}

	memset( &m_currentConnectionInfos, 0, sizeof m_currentConnectionInfos );
	m_currentConnectionInfos.sChannelParameters = Interface::global().defaultChannelParameters();
	m_destination = m_destinationTmp;
	m_bound = false;
	m_connected = true;

	return true;
}

void Socket::initiateOverlappedAccept()
{
	while (m_acceptRequests.size() < Interface::global().acceptNumber())
	{
		SOCKET sa;
		if ((sa = WSASocket(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED)) != INVALID_SOCKET)
		{
			static LPFN_ACCEPTEX AcceptEx = 0;
			if (AcceptEx == 0)
			{
				DWORD bytesReturned;
				GUID guid = WSAID_ACCEPTEX;
				WSAIoctl(m_realSocket, SIO_GET_EXTENSION_FUNCTION_POINTER, &guid, sizeof(guid), &AcceptEx, sizeof AcceptEx, &bytesReturned, 0, 0);
			}

			OverlappedRequestPtr acceptRequest( new OverlappedRequest );
			acceptRequest->eventType = EventSocket::Accept;
			acceptRequest->acceptSocket = sa;

			SocketManager::OpenedSocketDataPtr reserve = Interface::global().socketManager().getSocketData(m_realSocket);
			int rc = 0, error = 0;
			if ((rc = AcceptEx(m_realSocket, sa, acceptRequest->dataBuffer, 0, sizeof (sockaddr_in) + 16, sizeof (sockaddr_in) + 16, 0, &acceptRequest->overlapped)) != 0)
			{
				static LPFN_GETACCEPTEXSOCKADDRS GetAcceptExSockaddrs = 0;
				if (GetAcceptExSockaddrs == 0)
				{
					DWORD bytesReturned;
					GUID guid = WSAID_GETACCEPTEXSOCKADDRS;
					WSAIoctl(acceptRequest->acceptSocket, SIO_GET_EXTENSION_FUNCTION_POINTER, &guid, sizeof(guid), &GetAcceptExSockaddrs, sizeof GetAcceptExSockaddrs, &bytesReturned, 0, 0);
				}

				size_t addressSize = sizeof(sockaddr_in) + 16;
				sockaddr_in *from, *local;
				int fromlen, locallen;
				GetAcceptExSockaddrs(acceptRequest->dataBuffer, 0, (DWORD)addressSize, (DWORD)addressSize, (sockaddr**)&local, &locallen, (sockaddr**)&from, &fromlen);

				std::string eventData((char*)&acceptRequest->acceptSocket, sizeof(SOCKET));
				eventData.append((PSZ)from, fromlen);

				Interface::global().eventManager.pushEvent( new EventSocket( EventSocket::AcceptComplete, id, eventData ) );
			}
			else
				error = WSAGetLastError();
			if (rc == 0 && error == WSA_IO_PENDING)
				reserve.detach();
			if (Interface::global().iocpLog())
				Socket::AnalyserLogWrite(boost::format("DBG: AcceptEx          :     request : %016llX, "
					"bytesTransferred : %4lu, "
					"completionKey : %16llX, "
					"return : %d, "
					"lastError : " PRERROR "")
					% ((ULONG_PTR)&m_readRequest->overlapped)
					% 0UL
					% Interface::global().socketManager().getCompletionKey(m_realSocket)
					% rc
					% FORMAT_ERROR_MESSAGE(error));

			m_acceptRequests.push_back(acceptRequest);
		}
	}
}

void Socket::timerRetryListen(const DevIOTimerEvent & evnt)
{
	struct addrinfo hints;
	memset(&hints, 0, sizeof hints);
	hints.ai_family = AF_INET;
	hints.ai_socktype = m_kind;
	hints.ai_flags = AI_PASSIVE;

	int status;
	AutoAddrInfo servinfo;
	if ( ( status = ::getaddrinfo(NULL, id.callAddress.substr( 5 ).c_str(), &hints, servinfo.put()) ) != 0 )
	{
		close();

		// Tracer status
		return ;
	}

	status = ::bind(m_realSocket, servinfo.get()->ai_addr, (int)servinfo.get()->ai_addrlen);
	if (status == NO_ERROR)
		m_bound = true;

	if ( status == -1 )
	{
		return;
	}

	Socket::AnalyserMsg(boost::format("Socket(%s): bind successful. Waiting incoming connections") % id );
	m_retryListen->stop();

	endInitialize(servinfo);
}

void Socket::initialize(const Socket &s, unsigned short port)
{
	m_bound = false;
	m_connected = true;
	m_kind = s.m_kind;
	m_status = s.m_status;
	m_realSocket = s.m_realSocket;
	m_socketOwner = false;
	m_port = port;
	m_currentConnectionInfos = s.m_currentConnectionInfos;
//	m_destination = s.m_destination;
	strncpy( (PSZ) m_currentConnectionInfos.aucEquipmentInterfaceName, s.m_destination.c_str(), DEVIO_LEN_OBJECT_NAME+1 );
	strncpy( (PSZ) m_currentConnectionInfos.aucEquipmentCallAddress, id.callAddress.c_str(), DEVIO_LEN_CALL_ADDRESS+1 );

	startTimers();
}

void Socket::initialize(const Socket &s, unsigned short port, SOCKET so)
{
	m_bound = false;
	m_connected = true;
	m_kind = s.m_kind;
	m_status = s.m_status;
	m_realSocket = so;
	m_socketOwner = true;
	m_port = port;
	m_currentConnectionInfos = s.m_currentConnectionInfos;
//	m_destination = s.m_destination;
	strncpy( (PSZ) m_currentConnectionInfos.aucEquipmentInterfaceName, s.m_destination.c_str(), DEVIO_LEN_OBJECT_NAME+1 );
	strncpy( (PSZ) m_currentConnectionInfos.aucEquipmentCallAddress, id.callAddress.c_str(), DEVIO_LEN_CALL_ADDRESS+1 );

	startTimers();
}

void Socket::setConnectionInfos( const std::string &ieName, const std::string &callAddress )
{
	ieName.copy( (PSZ) m_currentConnectionInfos.aucEquipmentInterfaceName, DEVIO_LEN_OBJECT_NAME );
	callAddress.copy( (PSZ) m_currentConnectionInfos.aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS );
}

void Socket::renameTo( const SocketId& id )
{
	newId = id;
	m_renamed = true;
}

void Socket::renameOk()
{
	m_renamed = false;
	const_cast<SocketId&>(id) = newId;
	newId = SocketId();
}

// class DontNotifyChannelStatus

DontNotifyChannelStatus::DontNotifyChannelStatus(Socket &s)
	: m_socket(s)
{
	++m_socket.m_dontNotifyStatusCount;
}

DontNotifyChannelStatus::~DontNotifyChannelStatus()
{
	--m_socket.m_dontNotifyStatusCount;
}

Socket::OverlappedRequest::OverlappedRequest()
{
	memset(&overlapped, 0, sizeof overlapped);
	eventType = 0;
	acceptSocket = 0;
	memset(&buffer, 0, sizeof buffer);
	memset(&dataBuffer, 0, sizeof dataBuffer);
	fromLen = 0;
	memset(&fromBuffer, 0, sizeof fromBuffer);
}

Socket::OverlappedRequest::~OverlappedRequest()
{
}

std::string Socket::formatErrorMessage(DWORD error)
{
	DevIOScopedLock sl(errorMessageCacheMutex);

	ErrorMessageCacheMap::iterator ii = errorMessageCache.find(error);
	if (ii != errorMessageCache.end())
		return ii->second;

	std::ostringstream oss;
	LPSTR lpBuffer = 0;
	if (FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_MAX_WIDTH_MASK,
						0, error, 0, (LPSTR)&lpBuffer, 0, 0) != 0 && lpBuffer != 0)
	{
		oss << std::dec << error << " (" << lpBuffer << ")";
		errorMessageCache[error] = oss.str();
		LocalFree(lpBuffer);
		return errorMessageCache[error];
	}
	if (lpBuffer != 0)
		LocalFree(lpBuffer);

	oss << std::dec << error;
	errorMessageCache[error] = oss.str();
	return oss.str();
}

typedef void(*ANALYSER_FCT)(PSZ,...);
void Socket::Analyser(ANALYSER_FCT fct, boost::format& f)
{
	DevIOScopedLock sl(errorMessageCacheMutex);

	std::string str = f.str();
	fct((PSZ)str.c_str());
}

void Socket::AnalyserLogWrite(boost::format& f) { Analyser((ANALYSER_FCT)&DevIOAnalyserLogWrite, f); }
void Socket::AnalyserError(boost::format& f)  { Analyser((ANALYSER_FCT)&DevIOAnalyserError, f); }
void Socket::AnalyserLinesError(boost::format& f) { Analyser((ANALYSER_FCT)&DevIOAnalyserLinesError, f); }
void Socket::AnalyserMsg(boost::format& f) { Analyser((ANALYSER_FCT)&DevIOAnalyserMsg, f); }
} }
