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

#ifndef Channel_h
#define Channel_h

#include "Action.h"
#include "ActionModemResponseParser.h"
#include "ActionIdle.h"
#include "Modem.h"
#include "DevIoKitError.h"
#include "DevIOKit.h"
#include "DevIoKitTime.h"
#include "ServComPort.h"
#include <boost/shared_ptr.hpp>
#include <queue>

namespace DevIO { namespace ICModem {

	class DevioChannelParameters : public _DEVIO_CHANNEL_PARAMETERS
	{
		public:
			DevioChannelParameters();
			DevioChannelParameters(const _DEVIO_CHANNEL_PARAMETERS & rhs);

			bool operator==(const _DEVIO_CHANNEL_PARAMETERS & rhs) const;
			bool operator!=(const _DEVIO_CHANNEL_PARAMETERS & rhs) const;
	};

	class Channel
	{
		friend class DontNotifyChannelStatus;
		friend class Event;
		friend class EventDispatchable;

		public:
			typedef boost::shared_ptr<Channel> Ptr;

			class ErrorStatus : public DevIO::kit::ErrorStatus<ErrorStatus> {};
			class ErrorBadParameters : public ServNT::ErrorMessage<ErrorBadParameters> {};
			class BadCallNumberError : public ServNT::ErrorMessage<BadCallNumberError> {};

			#define FOR_EACH_CHANNEL_STATE( doMacro ) \
				doMacro( Uninitialized ) \
				doMacro( InitializationError ) \
				doMacro( Closed ) \
				doMacro( Opened ) \
				doMacro( Disconnected ) \
				doMacro( Connected ) \

			#define DECLARE_CHANNEL_STATE( name ) name,
			enum State
			{
				FOR_EACH_CHANNEL_STATE( DECLARE_CHANNEL_STATE )
			};
			#undef DECLARE_CHANNEL_STATE

			Channel();
			~Channel();

			void init();

			State state() const;
			void setState(State newState);
			void traceState() const;

			e_DEVIO_Status status() const;
			e_DEVIO_Status setStatus(e_DEVIO_Status status);
			void traceStatus() const;

			void initialize(DEVIO_SRV_INIT_INTERFACE_CHANNEL & initInterfaceRequest);
			void initialize(DEVIO_SRV_INCOMING_CALL_DESTINATION & incomingCallDestinationRequest);
			void openComPort(const _DEVIO_CHANNEL_PARAMETERS & channelParameters);
			void closeComPort();
			void waitCommEvent();
			void read(DWORD numberOfBytesToRead, DWORD eventMask, DWORD comErrors, const COMSTAT & comStatus);
			unsigned long write(const std::string & data);
			DWORD clearCommError(COMSTAT * comStatus = 0);
			void updateCommModemStatus();
			void setDtr(bool newValue);
			bool comPortOverlappedResultExpired(unsigned long overlappedResultId)
				{ return m_comPort.overlappedResultExpired(overlappedResultId); }
			bool dtr() const
				{ return m_comPort.dtr(); }
			bool dsr() const
				{ return m_comPort.dsr(); }
			bool rlsd() const
				{ return m_comPort.rlsd(); }

			void startWaitingCommandResponse(const std::string & command, unsigned long delai);
			void stopWaitingCommandResponse();

			void traceData(e_DEVIO_ANALYSER_MODE analyserMode, const std::string & data, const DWORD * comErrors = 0);

			const std::string & comPortName() const
				{ return m_comPortName; }
			const DevioChannelParameters & defaultChannelParameters() const
				{ return m_defaultChannelParameters; }
			const std::string & privateParameters() const
				{ return m_privateParameters; }
			bool mustWaitForIncomingCall() const
				{ return m_mustWaitForIncomingCall; }
			bool detectModem() const
				{ return m_detectModem; }
			bool useDtrToHangUp() const
				{ return m_useDtrToHangUp; }
			unsigned short hangUpTryNumber() const
				{ return m_hangUpTryNumber; }
			unsigned long comErrorTimeout() const
				{ return m_comErrorTimeout; }
			unsigned long modemResponseTimeout() const
				{ return m_modemResponseTimeout; }
			unsigned long firstCheckSmsTimeout() const
				{ return m_firstCheckSmsTimeout; }
			unsigned long checkModemTimeout() const
				{ return m_checkModemTimeout; }
			const std::string & escapeCommand() const
				{ return m_escapeCommand; }
			unsigned long escapeGuardTimeout() const
				{ return m_escapeGuardTimeout; }
			const std::string & smsDestinationIE() const
				{ return m_smsDestinationIE; }
			const std::string & incomingCallDestinationIE() const
				{ return m_incomingCallDestinationIE; }

			const DevioChannelParameters & currentChannelParameters() const
				{ return m_currentChannelParameters; }
			const std::string & initHayesCommand() const
				{ return m_initHayesCommand; }

			bool hasSmsSupport() const;

			void setCurrentConnectionInfos(const DEVIO_SRV_CNX & connectionInfos, const std::string & callId);
			const DEVIO_SRV_CNX & currentConnectionInfos() const
				{ return m_currentConnectionInfos; }
			const std::string & currentConnectionCallId() const
				{ return m_currentConnectionCallId; }

			void handleComError();
			void handleModemUnplugged();
			void doPostModemDisconnectionTask();
			void notifyUnsolicitedConnection();
			void notifyUnsolicitedDisconnection();
			void notifyUnsolicitedConnectionError();
			void sendDataToIE(const std::string & data, unsigned long comErrors);
			void handleRing();
			void handleCallNumber(const std::string & number);
			void handleGsmCallNumber(const std::string & callingLineIdentificationPresentation);
			void handleIsdnCallNumber(const std::string & callingLineIdentificationPresentation);
			bool ringExpired() const;
			void clearRing();

			Modem modem;
			DevIOTimer timerRefreshUserInterface;
			DevIOTimer timerComError;
			DevIOTimer timerSession;
			DevIOTimer timerInactivity;
			DevIOTimer timerFirstCheckSms;
			DevIOTimer timerRetryCheckSms;
			DevIOTimer timerCheckModem;
			bool waitingFirstCheckSms;

		private:
			typedef std::queue<Action::Ptr> ActionQueue;

			enum NotifyStatusMode { NotifyStatus, DontNotifyStatus };
			enum AnalyserInformation { ModemInformation = 0, StateInformation = 1, StatusInformation = 2 };

			class WaitCommEventResult : public ServNT::ComPort::WaitCommEventResult
			{
				public:
					typedef boost::shared_ptr<WaitCommEventResult> Ptr;

					virtual void process();
			};

			class ReadResult : public ServNT::ComPort::ReadResult
			{
				public:
					typedef boost::shared_ptr<ReadResult> Ptr;

					ReadResult(DWORD eventMask, DWORD comErrors, const COMSTAT & comStatus);
					virtual void process();

				private:
					const DWORD m_eventMask;
					const DWORD m_comErrors;
					const COMSTAT m_comStatus;
			};

			class WriteResult : public ServNT::ComPort::WriteResult
			{
				public:
					typedef boost::shared_ptr<WriteResult> Ptr;

					WriteResult();
					virtual void process();

					const unsigned long writeId;

				private:
					static unsigned long m_nextFreeWriteId;
			};

			// Seuls les EventDispatchable peuvent manipuler les actions
			void startAction(Action * action);
			void processModemResponse(EventDispatchable & event);
			void process(EventDispatchable & event);
			void cancelAllActions();

			void processWhenIdle(EventDispatchable & event);
			void startNextAction();

			void setCurrentChannelParameters(const _DEVIO_CHANNEL_PARAMETERS & channelParameters);
			void separateParametersFromHayesCommand();

			void startTimerSession();

			void timerRefreshUserInterfaceCallback(const DevIOTimerEvent & event);
			void timerComErrorCallback(const DevIOTimerEvent & event);
			void timerSessionCallback(const DevIOTimerEvent & event);
			void timerInactivityCallback(const DevIOTimerEvent & event);
			void timerWarningSessionCallback(const DevIOTimerEvent & event);
			void timerWarningInactivityCallback(const DevIOTimerEvent & event);
			void timerFirstCheckSmsCallback(const DevIOTimerEvent & event);
			void timerRetryCheckSmsCallback(const DevIOTimerEvent & event);
			void timerCheckModemCallback(const DevIOTimerEvent & event);

			const char * stateAsText() const;

			static BOOL analyserValueTimerCallback(PCHAR paucChannelAddress, USHORT usIdCnx, PULONG pulTimeSession, PULONG pulTimeInactivity);

			ActionModemResponseParser m_actionModemResponseParser;
			ActionIdle m_actionIdle;
			ActionQueue m_actions;
			State m_state;
			e_DEVIO_Status m_status;
			unsigned long m_dontNotifyStatusCount;
			ServNT::ComPort m_comPort;
			std::string m_comPortName;
			_DEVIO_CHANNEL_INTERFACE m_channelInterface;
			DevioChannelParameters m_defaultChannelParameters;
			_DEVIO_CHANNEL m_channel;
			std::string m_privateParameters;
			bool m_mustWaitForIncomingCall;
			bool m_detectModem;
			bool m_useDtrToHangUp;
			unsigned short m_hangUpTryNumber;
			unsigned long m_comErrorTimeout;
			unsigned long m_modemResponseTimeout;
			unsigned long m_firstCheckSmsTimeout;
			unsigned long m_checkModemTimeout;
			std::string m_escapeCommand;
			unsigned long m_escapeGuardTimeout;
			DevIODuration m_interRingTimeout;
			std::string m_smsDestinationIE;
			std::string m_incomingCallDestinationIE;

			DevioChannelParameters m_currentChannelParameters;
			std::string m_initHayesCommand;
			std::string m_escapedHayesParameters;

			DEVIO_SRV_CNX m_currentConnectionInfos;
			std::string m_currentConnectionCallId;
			DevIOTime m_lastRingTime;
			std::string m_incomingCallId;
	};

	class DontNotifyChannelStatus
	{
		public:
			DontNotifyChannelStatus();
			~DontNotifyChannelStatus();
	};

} }

#endif // Channel_h
