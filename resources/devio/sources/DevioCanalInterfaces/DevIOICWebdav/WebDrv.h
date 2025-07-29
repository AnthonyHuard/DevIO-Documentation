//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ICWebd_WebDrv_h_
#define _ICWebd_WebDrv_h_

#include "WebDrvId.h"
#include "Action.h"
#include "DevIoKitTime.h"
#define BOOST_ALL_NO_LIB
#include <boost/shared_ptr.hpp>

#include <queue>
#include <map>

namespace DevIO { namespace ICWebd
{

	class EventTimerWebDrv;

	class Webdavdrv
	{
		friend class ActionSend;
		friend class DontNotifyChannelStatus;

		public:
			typedef DevIOSharedPtr<Webdavdrv> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;


			Webdavdrv(const WebdavdrvId & aId);
			~Webdavdrv();

			bool connected() const;
			void setConnected(bool connected);
			void close();

			void initialize(const Webdavdrv &s, unsigned short port);

			Action::Result connect(const DEVIO_SRV_CNX & connectionInfos);
			Action::Result send(const std::string &data);

			void startAction(Action * pAction);
			void processEvent(const EventWebDrv & event);
			void processEvent(const EventTimerWebDrv & event);

			bool isUnneeded() const;
			void traceData(int line, const char *callAddress, const char *data, USHORT nb);

			void sessionRestart() { if (m_currentConnectionInfos.sChannelParameters.ulTimeOutSession) m_timerSession.restart(); }
			e_DEVIO_Status setStatus( e_DEVIO_Status s );
			void notifyUnsolicitedConnectionError();
			void notifyReceivedFile( const std::string FileName);
			void notifyUnsolicitedDisconnection();

			void setChannelParameters( const _DEVIO_CHANNEL_PARAMETERS &channelParameters )
				{ m_currentConnectionInfos.sChannelParameters = channelParameters; }
			void setConnectionInfos( const std::string &ieName, const std::string &callAddress );

			const WebdavdrvId id;

			void startTimerActivity ( unsigned long delay);
			void startTimer ( unsigned long delay);

			void setIncomingCall( bool incomingCall) { m_incomingCall = incomingCall ;}
			bool getIncomingCall() const { return m_incomingCall;}

		//	std::string hexToAscii( std::string trame);
		//	std::string asciiToHex( std::string trame);
			Action::Result doRead();
			Action::Result doRead(const std::string &d);
		private:
			void startNextAction();
			void timerActivity(const DevIOTimerEvent & event);
			void timerSession(const DevIOTimerEvent & event);
			void timer(const DevIOTimerEvent & event);
			void timerWarningSessionCallback(const DevIOTimerEvent & event);
			void timerWarningInactivityCallback(const DevIOTimerEvent & event);

			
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
			DontNotifyChannelStatus( Webdavdrv &s );
			~DontNotifyChannelStatus();

		private:
			Webdavdrv &m_webdrv;
	};

} }

#endif // _ICWebd_WebDrv_h_
