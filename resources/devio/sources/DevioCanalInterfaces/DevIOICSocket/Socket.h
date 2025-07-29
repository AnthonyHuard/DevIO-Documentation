//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_Socket_h_
#define _icsocket_Socket_h_


#include "SocketId.h"
#include "Action.h"
#include <DevIoKitTime.h>
#include <DevIoKitMutex.h>

#include <boost/shared_ptr.hpp>
#include <boost/lexical_cast.hpp>
#include <queue>
#include <map>
#include <set>
#include <list>

#define SECURITY_WIN32
#include <security.h>
#include <sspi.h>

#if 0
#define FORMAT_ERROR_MESSAGE(a)		Socket::formatErrorMessage(a)
#define PRERROR						"%s"
#else
#define FORMAT_ERROR_MESSAGE(a)		(a)
#define PRERROR						"%u"
#endif

namespace DevIO { namespace ICSocket
{

	class EventTimerSocket;
	class EventEndResolve;
	class AutoAddrInfo;

	class Socket
	{
		friend class ActionSend;
		friend class DontNotifyChannelStatus;

		public:
			typedef DevIOSharedPtr<Socket> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

#ifdef _WINSOCK2API_
			// On a besoin de cette structure que dans socket.cpp et socketmanager.cpp
#define DATA_BUFFER_SIZE	1024
			struct OverlappedRequest {
				OverlappedRequest();
				~OverlappedRequest();

				WSAOVERLAPPED overlapped;
				int eventType;
				SOCKET acceptSocket;
				WSABUF buffer;
				char dataBuffer[DATA_BUFFER_SIZE];
				INT fromLen;
				char fromBuffer[DATA_BUFFER_SIZE];
			};
#else
			struct OverlappedRequest;
#endif

			enum Kind
			{
				Unknown = 0,
				Stream = SOCK_STREAM,
				Datagram = SOCK_DGRAM
			};

			Socket(const SocketId & aId);
			virtual ~Socket();

			bool connected() const;
			void setConnected(bool connected, bool stop = true);
			void setDisconnecting(bool d) { if (m_kind == Datagram && d) m_connected = true; else m_disconnecting = d; }
			void timeoutDisconnect();
			bool doReadFailed() const;
			void setDoReadFailed(bool failed);
			bool accept() const;
			void setAccept(bool accept);
			bool renegotiate() const;
			void setRenegotiate(bool renegotiate);
			bool initialize(const std::string &destination, const std::string &cert);
			void initialize(const Socket &s, unsigned short port);
			void initialize(const Socket &s, unsigned short port, SOCKET so);
			virtual bool close();
			void socketNotification(const EventSocket &event);

			void startAction(Action * pAction);
			void processEvent(const EventSocket & event);
			void processEvent(const EventEndResolve & event);
			void processEvent(const EventTimerSocket & event);
			bool isUnneeded() const;
			void traceData(int line, const char *callAddress, const char *data, USHORT nb);

			void sessionRestart() { if (m_currentConnectionInfos.sChannelParameters.ulTimeOutSession) m_timerSession.restart(); }
			e_DEVIO_Status setStatus( e_DEVIO_Status s );
			void notifyUnsolicitedConnectionError();
			void notifyUnsolicitedConnection( const std::string &callAddress, long handle );
			void notifyUnsolicitedDisconnection();

			void setChannelParameters( const _DEVIO_CHANNEL_PARAMETERS &channelParameters )
				{ m_currentConnectionInfos.sChannelParameters = channelParameters; }
			void setConnectionInfos( const std::string &ieName, const std::string &callAddress );

			const SocketId id;
	
			void startNextAction();
			void timerActivity(const DevIOTimerEvent & event);
			void timerSession(const DevIOTimerEvent & event);
			void timerWarningSessionCallback(const DevIOTimerEvent & event);
			void timerWarningInactivityCallback(const DevIOTimerEvent & event);	
			void startTimers();
			void restartTimers();

			virtual Action::Result secureConnect(){return Action::Completed;}
			virtual Action::Result secureDisconnection(){return Action::Completed;}
			virtual Action::Result SecureReceive(void* lpBuf,int nBufLen, int& bufferLen, const std::string& data){return Action::Completed;}
			virtual Action::Result decryptReceivedData(void* lpBuf, int nBufLen, int& bufferLen, const std::string& data){return Action::Completed;}
		
			virtual Action::Result doPostAccept(SOCKET s, const std::string& hostname, short localport, sockaddr_in f);
			virtual Action::Result doWrite();
			virtual Action::Result doWrite(const std::string &data);
			virtual Action::Result doRead(const std::string &data, const std::string &from = std::string());
			
			Action::Result connect(const DEVIO_SRV_CNX & connectionInfos, bool canStartTimers = true);
			Action::Result send(const std::string &data);
			Action::Result doConnect(int error);
			Action::Result doClose();
			Action::Result doRead();
			Action::Result doAccept(SOCKET& s, struct sockaddr_in& from);
			void initiateOverlappedAccept();
			
			SOCKET realSocket() const { return m_realSocket; }

			bool hasDataToSend() const { return m_dataToSend.size() != 0; }
			std::string equipmentAddress() const { return m_equipmentAddress; }

			bool ignored() const { return m_ignored; }
			void ignored(bool i) { m_ignored = i; }

			bool renamed() const { return m_renamed; }
			void renameTo( const SocketId& id );
			void renameOk();
			SocketId newId;
			static long nextHandle() { return ++m_nextHandle; }

			typedef void(*ANALYSER_FCT)(PSZ,...);
			static std::string formatErrorMessage(DWORD error);
			static void Analyser(ANALYSER_FCT fct, boost::format& f);
			static void AnalyserLogWrite(boost::format& f);
			static void AnalyserError(boost::format& f);
			static void AnalyserLinesError(boost::format& f);
			static void AnalyserMsg(boost::format& f);

		protected:
			bool m_connected;
			bool m_disconnecting;
			bool m_failed;
			bool m_istls;
			bool m_socketOwner;
			bool m_renamed;
			bool m_renegotiate;
			bool m_accept;
			bool m_bound;
			bool m_ignored;
			
			unsigned short m_port;
			unsigned long m_dontNotifyStatusCount;

			byte m_handshakeCode;

			std::string m_destinationTmp;
			std::string m_destination;
			std::string m_incomingCallId;
			std::string m_dataToSend;
			std::string m_equipmentAddress;
			std::string m_cert;

			Kind m_kind;
			e_DEVIO_Status m_status;
			SOCKET m_realSocket;

			DEVIO_SRV_CNX m_currentConnectionInfos;
			DevIOTimer m_timerActivity;
			DevIOTimer m_timerSession;	
			DevIOTimer* m_retryListen;

			ActionQueue m_actions;

			static long m_nextHandle;

		private:
			bool setSocketDestinationAddress(AutoAddrInfo& toInfo);
			void timerRetryListen(const DevIOTimerEvent & evnt);
			bool endInitialize(AutoAddrInfo& servinfo);
			void cleanActions();

			typedef boost::shared_ptr<OverlappedRequest> OverlappedRequestPtr;
			OverlappedRequestPtr m_readRequest;
			OverlappedRequestPtr m_writeRequest;

			struct Pred {
				Pred(void* ov) : overlapped(ov) {}
				bool operator()(const OverlappedRequestPtr& e) const { return e.get() == overlapped; }
				void* overlapped;
			};
			typedef std::list<OverlappedRequestPtr> OverlappedRequestList;
			OverlappedRequestList m_acceptRequests;

			typedef std::map<DWORD, std::string> ErrorMessageCacheMap;
			static ErrorMessageCacheMap errorMessageCache;
			static DevIOMutex errorMessageCacheMutex;
	};

	class DontNotifyChannelStatus
	{
		public:
			DontNotifyChannelStatus( Socket &s );
			~DontNotifyChannelStatus();

		private:
			Socket &m_socket;
	};

} }

#endif // _icsocket_Socket_h_
