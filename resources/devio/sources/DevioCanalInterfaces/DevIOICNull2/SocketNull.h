//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_SocketNull_h_
#define _icnull2_SocketNull_h_

#include "SocketNullId.h"
#include "Action.h"
#include "DevIoKitTime.h"

#include <boost/shared_ptr.hpp>

#include <queue>
#include <map>

namespace DevIO { namespace ICNull2
{

	class EventTimerSocketNull;

	class SocketNull
	{
		friend class ActionSend;
		friend class DontNotifyChannelStatus;

		public:
			typedef DevIOSharedPtr<SocketNull> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;


			SocketNull(const SocketNullId & aId);
			~SocketNull();

			bool connected() const;
			void setConnected(bool connected);
			void close();

			void initialize(const SocketNull &s, unsigned short port);

			Action::Result connect(const DEVIO_SRV_CNX & connectionInfos);
			Action::Result send(const std::string &data);

			void startAction(Action * pAction);
			void processEvent(const EventSocketNull & event);
			void processEvent(const EventTimerSocketNull & event);

			bool isUnneeded() const;
			void traceData(int line, const char *callAddress, const char *data, USHORT nb);

			void sessionRestart() { if (m_currentConnectionInfos.sChannelParameters.ulTimeOutSession) m_timerSession.restart(); }
			e_DEVIO_Status setStatus( e_DEVIO_Status s );
			void notifyUnsolicitedConnectionError();
			void notifyUnsolicitedConnection( const std::string callAddress , USHORT iTouche);
			void notifyUnsolicitedDisconnection();

			void setChannelParameters( const _DEVIO_CHANNEL_PARAMETERS &channelParameters )
				{ m_currentConnectionInfos.sChannelParameters = channelParameters; }
			void setConnectionInfos( const std::string &ieName, const std::string &callAddress );

			const SocketNullId id;
			void startTimerActivity ( unsigned long delay);
			void startTimer ( unsigned long delay);

			void setIncomingCall( bool incomingCall) { m_incomingCall = incomingCall ;}
			bool getIncomingCall() const { return m_incomingCall;}

			std::string hexToAscii( std::string trame);
			std::string asciiToHex( std::string trame);

		private:
			void startNextAction();
			void timerActivity(const DevIOTimerEvent & event);
			void timerSession(const DevIOTimerEvent & event);
			void timer(const DevIOTimerEvent & event);
			void timerWarningSessionCallback(const DevIOTimerEvent & event);
			void timerWarningInactivityCallback(const DevIOTimerEvent & event);

			Action::Result doRead();
			Action::Result doRead(const std::string &d);
			Action::Result doWrite();

			bool m_connected;
			bool m_incomingCall;
			e_DEVIO_Status m_status;
			unsigned long m_dontNotifyStatusCount;
	
			std::string m_destination;
			std::string m_incomingCallId;
			std::string m_dataToSend;
			DEVIO_SRV_CNX m_currentConnectionInfos;
			DevIOTimer m_timerActivity;
			DevIOTimer m_timerSession;
			DevIOTimer m_timer;

			ActionQueue m_actions;
	};

	class DontNotifyChannelStatus
	{
		public:
			DontNotifyChannelStatus( SocketNull &s );
			~DontNotifyChannelStatus();

		private:
			SocketNull &m_socket;
	};

} }

#endif // _icsocket_Socket_h_
