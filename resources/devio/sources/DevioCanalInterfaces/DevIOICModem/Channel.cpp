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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "Channel.h"
#include "interface.h"
#include "EventComError.h"
#include "EventWaitCommEventResult.h"
#include "EventReadResult.h"
#include "EventWriteResult.h"
#include "EventTimerRefreshUserInterface.h"
#include "EventTimerComError.h"
#include "EventTimerSession.h"
#include "EventTimerInactivity.h"
#include "EventTimerFirstCheckSms.h"
#include "EventTimerCheckModem.h"
#include "EventModemCheckSms.h"
#include "EventModemAnswer.h"
#include "EventRetryModemReset.h"
#include "DevIOKitFormat.h"
#include <boost/regex.hpp>

namespace DevIO { namespace ICModem {


// class DevioChannelParameters

DevioChannelParameters::DevioChannelParameters()
{
	_DEVIO_CHANNEL_PARAMETERS * pod = this;
	memset( pod, 0, sizeof(pod) );
}

DevioChannelParameters::DevioChannelParameters(const _DEVIO_CHANNEL_PARAMETERS & rhs)
	: _DEVIO_CHANNEL_PARAMETERS( rhs )
{
}

bool DevioChannelParameters::operator==(const _DEVIO_CHANNEL_PARAMETERS & rhs) const
{
	return strcmp( (PCSTR) sHeader.aucName, (PCSTR) rhs.sHeader.aucName ) == 0;
}

bool DevioChannelParameters::operator!=(const _DEVIO_CHANNEL_PARAMETERS & rhs) const
{
	return !( *this == rhs );
}


// class Channel

#define TRY_CHANNEL_COM_ERROR \
	try \
	{ \
		try \

#define CATCH_CHANNEL_COM_ERROR( defaultErrorStatus ) \
		catch ( DevIO::kit::ErrorStatusBase & e ) \
		{ \
			setStatus( e.status ); \
			throw; \
		} \
		catch ( ServNT::ErrorSystemBase & ) \
		{ \
			setStatus( DEVIO_SYSTEM_ERROR ); \
			throw; \
		} \
		catch ( ServNT::Error & ) \
		{ \
			setStatus( defaultErrorStatus ); \
			throw; \
		} \
	} \
	catch ( ServNT::Error & e ) \
	{ \
		throw ComError::create( e.why().c_str() ); \
	} \


Channel::Channel()
	: waitingFirstCheckSms( true )
	, m_state( Uninitialized )
	, m_status( DEVIO_WAIT_INIT )
	, m_dontNotifyStatusCount( 0 )
	, m_mustWaitForIncomingCall( false )
{
	memset( &m_currentConnectionInfos, 0, sizeof(m_currentConnectionInfos) );
	timerRefreshUserInterface.setCallBack(this, &Channel::timerRefreshUserInterfaceCallback);
	timerComError.setCallBack(this, &Channel::timerComErrorCallback);
	timerSession.setCallBack(this, &Channel::timerSessionCallback);
	timerInactivity.setCallBack(this, &Channel::timerInactivityCallback);
	timerFirstCheckSms.setCallBack(this, &Channel::timerFirstCheckSmsCallback);
	timerRetryCheckSms.setCallBack(this, &Channel::timerRetryCheckSmsCallback);
	timerCheckModem.setCallBack(this, &Channel::timerCheckModemCallback);

	DevIOAnalyserSetGetValueTimerCallback( analyserValueTimerCallback );
}

Channel::~Channel()
{
	DevIOAnalyserSetGetValueTimerCallback( 0 );

	timerRefreshUserInterface.stop();
	timerComError.stop();
	timerSession.stop();
	timerInactivity.stop();
	timerFirstCheckSms.stop();
	timerRetryCheckSms.stop();
	timerCheckModem.stop();
}

void Channel::init()
{
	m_actionModemResponseParser.start();

	m_actionIdle.start();
}

void Channel::processModemResponse(EventDispatchable & event)
{
	try
	{
		// Poursuivre l'action d'analyse des réponses du modem
		m_actionModemResponseParser.processRecursively( event );
	}
	catch ( ComError & e )
	{
		DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );

		handleComError();

		// L'action d'analyse des réponses du modem ne s'est pas executée correctement. On la nettoie et on la redémarre.
		m_actionModemResponseParser.cleanRecursively();
		m_actionModemResponseParser.start();

		// Le port com est fermé, on nettoie aussi l'action en cours et on la dépile.
		if ( !m_actions.empty() )
		{
			m_actions.front()->cleanRecursively();
			m_actions.pop();

			// Commencer l'action suivante
			startNextAction();
		}
	}
	catch ( ServNT::Error & e )
	{
		DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );

		// L'action d'analyse des réponses du modem ne s'est pas executée correctement. On la nettoie et on la redémarre.
		m_actionModemResponseParser.cleanRecursively();
		m_actionModemResponseParser.start();
	}
}

void Channel::startAction(Action * action)
{
	// Empiler l'action
	m_actions.push( Action::Ptr(action) );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// annuler l'action par défaut et
		// commencer l'action que l'on vient d'ajouter
		m_actionIdle.cleanRecursively();
		startNextAction();
	}
}

void Channel::process(EventDispatchable & event)
{
	if ( m_actions.empty() )
	{
		processWhenIdle( event );
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		ActionResult result = m_actions.front()->processRecursively( event );
		if ( result == ActionResult::Propagate || result == ActionResult::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnded( result );
	}
	catch ( ComError & e )
	{
		DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );

		handleComError();

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();

		// Le port com est fermé, nettoyer aussi l'action d'analyse des réponses du modem
		m_actionModemResponseParser.cleanRecursively();
		m_actionModemResponseParser.start();
	}
	catch ( ServNT::Error & e )
	{
		DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	startNextAction();
}

void Channel::processWhenIdle(EventDispatchable & event)
{
	try
	{
		// Poursuivre l'action par défaut
		m_actionIdle.processRecursively( event );
	}
	catch ( ComError & e )
	{
		DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );

		handleComError();

		// L'action par défaut ne s'est pas executée correctement. On la nettoie et on la redémarre.
		m_actionIdle.cleanRecursively();
		m_actionIdle.start();

		// Le port com est fermé, nettoyer aussi l'action d'analyse des réponses du modem
		m_actionModemResponseParser.cleanRecursively();
		m_actionModemResponseParser.start();
	}
	catch ( ServNT::Error & e )
	{
		DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );

		// L'action par défaut ne s'est pas executée correctement. On la nettoie et on la redémarre.
		m_actionIdle.cleanRecursively();
		m_actionIdle.start();
	}
}

void Channel::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			m_actions.front()->traceStarted();
			ActionResult result = m_actions.front()->start();
			if ( result == ActionResult::Propagate || result == ActionResult::StillActive )
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnded( result );
		}
		catch ( ComError & e )
		{
			DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );

			handleComError();

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();

			// Le port com est fermé, nettoyer aussi l'action d'analyse des réponses du modem
			m_actionModemResponseParser.cleanRecursively();
			m_actionModemResponseParser.start();
		}
		catch ( ServNT::Error & e )
		{
			DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}

	// Toutes les actions sont terminées, commencer l'action par défaut
	m_actionIdle.start();
}

void Channel::cancelAllActions()
{
	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

Channel::State Channel::state() const
{
	return m_state;
}

void Channel::setState(State newState)
{
	if ( m_state != newState )
	{
		if ( newState == Disconnected )
		{
			// Entrée dans l'état Disconnected
			if ( m_checkModemTimeout )
				timerCheckModem.start( m_checkModemTimeout );
		}
		else if ( m_state == Disconnected )
		{
			// Sortie de l'état Disconnected
			timerCheckModem.stop();
		}

		if ( newState == Connected )
		{
			// Entrée dans l'état Connected
			ULONG ulWarningTimeOut = DevIOFindTimeOutRatio((PSZ) m_currentChannelParameters.aucParameters,
															  (PSZ) DEVIO_ARGUMENT_WARNING_SESSION,
															  m_currentChannelParameters.ulTimeOutSession);
			if(ulWarningTimeOut)	
				timerSession.setWarningCallBack(this,&Channel::timerWarningSessionCallback,ulWarningTimeOut);

			if ( m_currentChannelParameters.ulTimeOutSession )
				timerSession.start( m_currentChannelParameters.ulTimeOutSession * 1000U );

			ulWarningTimeOut = DevIOFindTimeOutRatio((PSZ) m_currentChannelParameters.aucParameters,
															  (PSZ) DEVIO_ARGUMENT_WARNING_INACTIVITY,
															  m_currentChannelParameters.ulInactivityDetectionDelay);
			if(ulWarningTimeOut)	
				timerInactivity.setWarningCallBack(this,&Channel::timerWarningInactivityCallback,ulWarningTimeOut);

			if ( m_currentChannelParameters.ulInactivityDetectionDelay )
				timerInactivity.start( m_currentChannelParameters.ulInactivityDetectionDelay * 1000U );

			Interface::global().setAnalyserInDataMode();
		}
		else if ( m_state == Connected )
		{
			// Sortie de l'état Connected
			timerSession.stop();
			timerInactivity.stop();
			Interface::global().setAnalyserInCommandMode();
		}

		m_state = newState;
		traceState();
	}
}

void Channel::traceState() const
{
	if ( m_state == Connected )
	{
		DevIOAnalyserInformations( StateInformation, DevIO::kit::FormatedString("Channel state: %s to %s for %s")
			% stateAsText()
			% ( m_currentConnectionCallId.empty() ? "unknown number" : m_currentConnectionCallId.c_str() )
			% m_currentConnectionInfos.aucEquipmentInterfaceName
			);
	}
	else
	{
		DevIOAnalyserInformations( StateInformation, DevIO::kit::FormatedString("Channel state: %s") % stateAsText() );
	}

	DevIOAnalyserTiming( "", 0 );
}

e_DEVIO_Status Channel::status() const
{
	return m_status;
}

e_DEVIO_Status Channel::setStatus(e_DEVIO_Status status)
{
	if ( m_status != status )
	{
		m_status = status;
		traceStatus();

		if ( m_dontNotifyStatusCount == 0 )
		{
			DEVIO_SRV_STATUS srvStatus;
			memset( &srvStatus, 0, sizeof(srvStatus) );
			srvStatus.sObjectId.usObjectType = DEVIO_CHANNEL;
			srvStatus.sObjectId.hObjectHandle = Interface::global().handle();
			srvStatus.sStatus.usChannel = m_status;
			strcpy((PSTR) srvStatus.aucEquipmentCallAddress,(PSTR) currentConnectionInfos().aucEquipmentCallAddress);

			USHORT reqSendResult = DevIOReqSend(
				(PSTR) Interface::global().serverName().c_str(),
				DEVIO_RID_STATUS,
				&srvStatus,
				sizeof(srvStatus),
				DEVIO_PRIORITY_MIDLE_LOW
				);
			if ( reqSendResult != DEVIO_OK )
			{
				ErrorStatus errorStatus = ErrorStatus::create( reqSendResult, "DevIOReqSend()" );
				DevIOAnalyserError( const_cast<char *>( errorStatus.why().c_str() ) );
			}
		}
	}

	return m_status;
}

void Channel::traceStatus() const
{
	DevIOAnalyserInformations( StatusInformation, DevIO::kit::FormatedString("Channel status: %s") % DevIOStatus2Text( m_status ) );
}

void Channel::initialize(DEVIO_SRV_INIT_INTERFACE_CHANNEL & initInterfaceRequest)
{
	try
	{
		m_comPortName = (PCSTR) initInterfaceRequest.sChannel.aucAddress;
		m_channelInterface = initInterfaceRequest.sChannelInterface;
		m_defaultChannelParameters = initInterfaceRequest.sChannelParameters;
		m_channel = initInterfaceRequest.sChannel;
		m_privateParameters = (PCSTR) initInterfaceRequest.sChannel.aucParameters;

		setCurrentChannelParameters( m_defaultChannelParameters );
		m_mustWaitForIncomingCall = m_escapedHayesParameters.find("SHARED") == std::string::npos;

		const DevIOParameters & parameters = Interface::global().parameters;

		m_detectModem = !parameters[ Interface::ParamChNoModemDetection ].in( m_privateParameters.c_str() ).isSet();
		m_useDtrToHangUp = !parameters[ Interface::ParamChDontUseDtrToHangUp ].in( m_privateParameters.c_str() ).isSet();

		unsigned long interRingTimeout;

		if (!parameters[ Interface::ParamChHangUpTryNumber ].in( m_privateParameters.c_str() ).getValue( m_hangUpTryNumber ) ||
			!parameters[ Interface::ParamChComErrorTimeout ].in( m_privateParameters.c_str() ).getValue( m_comErrorTimeout ) ||
			!parameters[ Interface::ParamChModemResponseTimeout ].in( m_privateParameters.c_str() ).getValue( m_modemResponseTimeout ) ||
			!parameters[ Interface::ParamChFirstCheckSmsTimeout ].in( m_privateParameters.c_str() ).getValue( m_firstCheckSmsTimeout ) ||
			!parameters[ Interface::ParamChCheckModemTimeout ].in( m_privateParameters.c_str() ).getValue( m_checkModemTimeout ) ||
			!parameters[ Interface::ParamChModemEscapeCommand ].in( m_privateParameters.c_str() ).getValue( m_escapeCommand ) ||
			!parameters[ Interface::ParamChModemEscapeGuardTimeout ].in( m_privateParameters.c_str() ).getValue( m_escapeGuardTimeout ) ||
			!parameters[ Interface::ParamChModemInterRingTimeout ].in( m_privateParameters.c_str() ).getValue( interRingTimeout ) )
		{
			throw ErrorBadParameters::create("Bad private parameters");
		}

		m_interRingTimeout = DevIODuration( interRingTimeout / 1000, interRingTimeout % 1000 );

		modem = Modem::findModemAttachedTo( m_comPortName.c_str() );

		DevIOAnalyserInformations( ModemInformation, DevIO::kit::FormatedString("Modem <%s> attached to port <%s>")
			% modem.friendlyName()
			% m_comPortName );

		setState( Closed );

		if ( m_channel.bScreen && Interface::global().refreshUserInterfaceTimeout() )
			timerRefreshUserInterface.start( Interface::global().refreshUserInterfaceTimeout(), true );
	}
	catch ( ErrorBadParameters & )
	{
		setStatus( DEVIO_BAD_PARAMETERS );
		setState( InitializationError );
		throw;
	}
	catch ( Modem::NotFoundError & )
	{
		setStatus( DEVIO_NOT_FOUND );
		setState( InitializationError );
		throw;
	}
	catch ( DevIO::kit::ErrorStatusBase & e )
	{
		setStatus( e.status );
		setState( InitializationError );
		throw;
	}
	catch ( ServNT::ErrorSystemBase & )
	{
		setStatus( DEVIO_SYSTEM_ERROR );
		setState( InitializationError );
		throw;
	}
	catch ( ServNT::Error & )
	{
		setStatus( DEVIO_ERROR_OPEN );
		setState( InitializationError );
		throw;
	}
}

void Channel::initialize(DEVIO_SRV_INCOMING_CALL_DESTINATION & incomingCallDestinationRequest)
{
	for ( USHORT index = 0; index != incomingCallDestinationRequest.usNumberOfEquipmentInterface; ++index )
	{
		std::string ieParameter = reinterpret_cast<const char *>( incomingCallDestinationRequest.aucEquipmentInterfaceParameters[ index ] );
		const char * ieName = reinterpret_cast<const char *>( incomingCallDestinationRequest.aucEquipmentInterface[ index ] );

		if ( ieParameter.empty() || ieParameter.find("-PSTN") != std::string::npos )
		{
			m_incomingCallDestinationIE = ieName;
		}

		if ( ieParameter.find("-SMS") != std::string::npos )
		{
			m_smsDestinationIE = ieName;
		}
	}

	if ( hasSmsSupport() )
	{
		DevIOAnalyserInformations( ModemInformation, DevIO::kit::FormatedString("Modem <%s> with SMS support attached to port <%s>")
			% modem.friendlyName()
			% m_comPortName );
	}
}

void Channel::openComPort(const _DEVIO_CHANNEL_PARAMETERS & channelParameters)
{
	TRY_CHANNEL_COM_ERROR
	{
		// Arreter le timer d'attente avant réouverture du port com
		timerComError.stop();

		// Ouvrir le port com
		m_comPort.open( m_comPortName.c_str() );

		// Configurer les paramètres du port com
		setCurrentChannelParameters( channelParameters );

		DCB dcb;
		m_comPort.getCommState( dcb );

		USHORT dcbResult = DevIOComPortChannelParametersToDCB( &m_currentChannelParameters, &dcb );
		if ( dcbResult != DEVIO_OK )
			throw ErrorStatus::create( dcbResult, "DevIOComPortChannelParametersToDCB()" );

		m_comPort.setCommState( dcb );

		// Indiquer que le cannal est ouvert
		setState( Opened );

		// Attendre la survenu d'un évènement en provenance du port com
		m_comPort.setCommMask( EV_CTS | EV_DSR | EV_ERR | EV_RING | EV_RLSD | EV_RXCHAR );
		waitCommEvent();

		DevIOAnalyserSetup( m_currentChannelParameters );
	}
	CATCH_CHANNEL_COM_ERROR( DEVIO_ERROR_OPEN )
}

void Channel::closeComPort()
{
	m_comPort.close();
	setState( Closed );
	timerRetryCheckSms.stop();

	DevIOAnalyserCleanSetup();
}

void Channel::waitCommEvent()
{
	TRY_CHANNEL_COM_ERROR
	{
		std::auto_ptr<WaitCommEventResult> waitCommEventResult( new WaitCommEventResult );
		m_comPort.waitCommEvent( *waitCommEventResult );

		Interface::global().overlappedManager.monitor( waitCommEventResult.release() );
	}
	CATCH_CHANNEL_COM_ERROR( DEVIO_NO_OK )
}

void Channel::read(DWORD numberOfBytesToRead, DWORD eventMask, DWORD comErrors, const COMSTAT & comStatus)
{
	TRY_CHANNEL_COM_ERROR
	{
		std::auto_ptr<ReadResult> readResult( new ReadResult(eventMask, comErrors, comStatus) );
		m_comPort.read( *readResult, numberOfBytesToRead );

		Interface::global().overlappedManager.monitor( readResult.release() );
	}
	CATCH_CHANNEL_COM_ERROR( DEVIO_NO_OK )
}

unsigned long Channel::write(const std::string & data)
{
	TRY_CHANNEL_COM_ERROR
	{
		traceData( DEVIO_ANALYSER_SEND, data );

		std::auto_ptr<WriteResult> writeResult( new WriteResult );
		unsigned long writeId = writeResult->writeId;
		m_comPort.write( *writeResult, data );

		Interface::global().overlappedManager.monitor( writeResult.release() );

		return writeId;
	}
	CATCH_CHANNEL_COM_ERROR( DEVIO_NO_OK )
}

DWORD Channel::clearCommError(COMSTAT * comStatus)
{
	TRY_CHANNEL_COM_ERROR
	{
		return m_comPort.clearCommError(comStatus);
	}
	CATCH_CHANNEL_COM_ERROR( DEVIO_NO_OK )
}

void Channel::updateCommModemStatus()
{
	TRY_CHANNEL_COM_ERROR
	{
		m_comPort.updateCommModemStatus();
	}
	CATCH_CHANNEL_COM_ERROR( DEVIO_NO_OK )
}

void Channel::setDtr(bool newValue)
{
	TRY_CHANNEL_COM_ERROR
	{
		if ( newValue == m_comPort.dtr() )
			return;

		m_comPort.setDtr(newValue);
		traceData( DEVIO_ANALYSER_SEND, std::string() );
	}
	CATCH_CHANNEL_COM_ERROR( DEVIO_NO_OK )
}

void Channel::startWaitingCommandResponse(const std::string & command, unsigned long delai)
{
	m_actionModemResponseParser.startWaitingCommandResponse( command, delai );
}

void Channel::stopWaitingCommandResponse()
{
	m_actionModemResponseParser.stopWaitingCommandResponse();
}

bool Channel::hasSmsSupport() const
{
	return modem.hasSmsSupport() && !m_smsDestinationIE.empty();
}

void Channel::setCurrentConnectionInfos(const DEVIO_SRV_CNX & connectionInfos, const std::string & callId)
{
	m_currentConnectionInfos = connectionInfos;
	m_currentConnectionCallId = callId;
}

void Channel::traceData(e_DEVIO_ANALYSER_MODE analyserMode, const std::string & data, const DWORD * comErrors)
{
	DevIOAnalyserLines(
		analyserMode,
		(PSTR) data.c_str(),
		static_cast<USHORT>(data.size()),
		m_comPort.dtr(),
		m_comPort.dsr(),
		m_comPort.ring(),
		m_comPort.rlsd(),
		m_comPort.rts(),
		m_comPort.cts()
		);

	DevIOAnalyserTiming( "", 0 );

	if ( !comErrors || !*comErrors )
		return;

	DevIOAnalyserLinesError( DevIO::kit::FormatedString("<%s>") % ServNT::ComPort::commErrorToText(*comErrors) );

	if ( *comErrors & CE_FRAME ) setStatus( DEVIO_FRAMING_ERROR );
	else if ( *comErrors & CE_OVERRUN ) setStatus( DEVIO_OVERRUN_ERROR );
	else if ( *comErrors & CE_RXPARITY ) setStatus( DEVIO_PARITY_ERROR );
	else setStatus( DEVIO_NO_OK );
}

void Channel::handleComError()
{
	if ( m_state == Connected )
	{
		notifyUnsolicitedDisconnection();
	}

	m_comPort.close();
	setState( Closed );
	timerRetryCheckSms.stop();

	if ( m_mustWaitForIncomingCall )
	{
		DevIOAnalyserLogWrite( DevIO::kit::FormatedString("MSG: TimerComError: Waiting %d ms") % m_comErrorTimeout );
		timerComError.start( m_comErrorTimeout );
	}
}

void Channel::handleModemUnplugged()
{
	if ( m_state == Connected )
	{
		notifyUnsolicitedDisconnection();
	}
	else
	{
		setStatus( DEVIO_NO_OK );
	}

	setState( Opened );
	timerRetryCheckSms.stop();
}

void Channel::doPostModemDisconnectionTask()
{
	if ( mustWaitForIncomingCall() )
	{
		if ( m_state == Disconnected )
		{
			// Le canal doit être ré-ouvert et le modem initialisé
			closeComPort();
			Interface::global().eventManager.pushEvent( new EventRetryModemReset() );
		}
		else
		{
			closeComPort();

			DevIOAnalyserLogWrite( DevIO::kit::FormatedString("MSG: TimerComError: Waiting %d ms") % m_comErrorTimeout );
			timerComError.start( m_comErrorTimeout );
		}
	}
	else
	{
		closeComPort();
	}
}

void Channel::notifyUnsolicitedConnectionError()
{
	_DEVIO_ID sObjectId;
	memset( &sObjectId, 0, sizeof sObjectId );
	sObjectId.hObjectHandle	= Interface::global().handle();
	sObjectId.usObjectType = DEVIO_CHANNEL ;

	std::string callAddress = "-PSTN ";
	callAddress += m_incomingCallId;

	DevIOAnalyserMsg("DevIOIncomingConnectionError( sDevIoContext.aucServerName, &sObjectId, %s, <%s> )",DevIOStatus2Text(m_status),callAddress.c_str());
	DevIOIncomingConnectionError( (PSZ)Interface::global().serverName().c_str(), &sObjectId, m_status, (PSZ)callAddress.c_str() );
}

void Channel::notifyUnsolicitedConnection()
{
	setStatus( DEVIO_INCOMING_CALL );

	// Construire m_currentConnectionInfos
	memset( &m_currentConnectionInfos, 0, sizeof(m_currentConnectionInfos) );
	m_currentConnectionInfos.sChannelInterface = m_channelInterface;
	m_currentConnectionInfos.sChannel = m_channel;
	m_currentConnectionInfos.sChannelParameters = m_currentChannelParameters;
	m_currentConnectionInfos.hEquipmentHandle = DEVIO_NO_HANDLE ;
	m_incomingCallDestinationIE.copy( (PSTR) m_currentConnectionInfos.aucEquipmentInterfaceName, DEVIO_LEN_OBJECT_NAME );

	if ( !m_incomingCallId.empty() )
	{
		std::string callAddress = "-PSTN ";
		callAddress += m_incomingCallId;
		callAddress.copy( (PSTR) m_currentConnectionInfos.aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS );
	}

	m_currentConnectionCallId = m_incomingCallId;

	if (Interface::global().incomingMode() == Interface::IncomingModeIE ||
		Interface::global().incomingMode() == Interface::IncomingModeDevioAndIE ||
		Interface::global().incomingMode() == Interface::IncomingModeDevioIfCallIdOrIE && m_currentConnectionCallId.empty() )
	{
		_DEVIO_STATUS devioStatus;
		memset( &devioStatus, 0, sizeof(devioStatus) );
		devioStatus.usChannel = m_status;

		USHORT lnkEventResult = DevIOLnkEvent(
			(PSTR) m_currentConnectionInfos.aucEquipmentInterfaceName,
			const_cast<char *>( m_comPortName.c_str() ),
			(PSTR) m_currentConnectionInfos.aucEquipmentCallAddress,
			0,
			0,
			0,
			devioStatus
			);
		if ( lnkEventResult != DEVIO_OK )
		{
			ErrorStatus errorStatus = ErrorStatus::create( lnkEventResult, "DevIOLnkEvent()" );
			DevIOAnalyserError( const_cast<char *>( errorStatus.why().c_str() ) );
		}
	}

	if (Interface::global().incomingMode() == Interface::IncomingModeDevioAndIE ||
		Interface::global().incomingMode() == Interface::IncomingModeDevio ||
		Interface::global().incomingMode() == Interface::IncomingModeDevioIfCallIdOrIE && !m_currentConnectionCallId.empty() )
	{
		m_currentConnectionInfos.sHeader.sStatus.usChannel = DEVIO_CONNECTION;

		USHORT reqSendResult = DevIOReqSend(
			const_cast<char *>( Interface::global().serverName().c_str() ),
			DEVIO_RID_UNSOLLICITED_CONNECTION,
			&m_currentConnectionInfos,
			sizeof( m_currentConnectionInfos ),
			DEVIO_PRIORITY_MIDLE_LOW
			);
		if ( reqSendResult != DEVIO_OK )
		{
			ErrorStatus errorStatus = ErrorStatus::create( reqSendResult, "DevIOReqSend()" );
			DevIOAnalyserError( const_cast<char *>( errorStatus.why().c_str() ) );
		}
	}
}

void Channel::notifyUnsolicitedDisconnection()
{
	DontNotifyChannelStatus dontNotifyChannelStatus;
	setStatus( DEVIO_DISCONNECTION );

	if (Interface::global().incomingMode() == Interface::IncomingModeIE ||
		Interface::global().incomingMode() == Interface::IncomingModeDevioAndIE ||
		Interface::global().incomingMode() == Interface::IncomingModeDevioIfCallIdOrIE && m_currentConnectionCallId.empty() )
	{
		_DEVIO_STATUS devioStatus;
		memset( &devioStatus, 0, sizeof(devioStatus) );
		devioStatus.usChannel = m_status;

		USHORT lnkEventResult = DevIOLnkEvent(
			(PSTR) m_currentConnectionInfos.aucEquipmentInterfaceName,
			const_cast<char *>( m_comPortName.c_str() ),
			(PSTR) m_currentConnectionInfos.aucEquipmentCallAddress,
			0,
			0,
			0,
			devioStatus
			);
		if ( lnkEventResult != DEVIO_OK )
		{
			ErrorStatus errorStatus = ErrorStatus::create( lnkEventResult, "DevIOLnkEvent()" );
			DevIOAnalyserError( const_cast<char *>( errorStatus.why().c_str() ) );
		}
	}

	m_currentConnectionInfos.sHeader.sStatus.usChannel = m_status;

	USHORT reqSendResult = DevIOReqSend(
		const_cast<char *>( Interface::global().serverName().c_str() ),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		&m_currentConnectionInfos,
		sizeof( m_currentConnectionInfos ),
		DEVIO_PRIORITY_MIDLE_LOW
		);
	if ( reqSendResult != DEVIO_OK )
	{
		ErrorStatus errorStatus = ErrorStatus::create( reqSendResult, "DevIOReqSend()" );
		DevIOAnalyserError( const_cast<char *>( errorStatus.why().c_str() ) );
	}
}

void Channel::sendDataToIE(const std::string & data, unsigned long comErrors)
{
	if ( m_currentChannelParameters.ulInactivityDetectionDelay )
	{
		timerInactivity.restart();
		DevIOAnalyserTiming( "", 0 );
	}

	if ( !comErrors )
	{
		DevIOAnalyserClearError();
		setStatus( DEVIO_OK );
	}

	_DEVIO_STATUS devioStatus;
	memset( &devioStatus, 0, sizeof(devioStatus) );
	devioStatus.usChannel = status();

	USHORT lnkEventResult = DevIOLnkEvent(
		(PSTR) m_currentConnectionInfos.aucEquipmentInterfaceName,
		const_cast<char *>( m_comPortName.c_str() ),
		(PSTR) m_currentConnectionInfos.aucEquipmentCallAddress,
		(ULONG)data.size(),
		reinterpret_cast<unsigned char *>( const_cast<char *>( data.data() ) ),
		0,
		devioStatus
		);
	if ( lnkEventResult != DEVIO_OK )
	{
		ErrorStatus errorStatus = ErrorStatus::create( lnkEventResult, "DevIOLnkEvent()" );
		DevIOAnalyserError( const_cast<char *>( errorStatus.why().c_str() ) );
	}
}

void Channel::handleRing()
{
	DevIOTime oldRingTime = m_lastRingTime;
	m_lastRingTime = DevIOTime::now();

	if ( m_lastRingTime - oldRingTime > m_interRingTimeout )
	{
		// Si le dernier Ring est trop vieux, on considère qu'il s'agit d'un nouvel appel.
		// On attend le second Ring pour permettre la réception du call number.
		DevIOAnalyserLogWrite( "MSG: IncomingCall: FirstRing" );
		m_incomingCallId.erase();
		return;
	}

	DevIOAnalyserLogWrite( "MSG: IncomingCall: SecondRing" );
	Interface::global().eventManager.pushEvent( new EventModemAnswer() );
}

void Channel::handleCallNumber(const std::string & number)
{
	// Si le call number est transmis, il est transmis entre le 1er et le 2ème Ring.
	m_lastRingTime = DevIOTime::now();
	m_incomingCallId = number;

	DevIOAnalyserLogWrite( DevIO::kit::FormatedString("MSG: IncomingCall: Number: <%s>") % m_incomingCallId );
}

void Channel::handleGsmCallNumber(const std::string & callingLineIdentificationPresentation)
{
	m_lastRingTime = DevIOTime::now();

	const boost::regex numberFilter( modem.gsmNumberFilter() );

	boost::smatch what;
	if ( !boost::regex_match(callingLineIdentificationPresentation, what, numberFilter) )
	{
		BadCallNumberError badCallNumberError
			= BadCallNumberError::create("Error: bad calling line identification presentation: <%s>")
			% callingLineIdentificationPresentation;
		DevIOAnalyserError( const_cast<char *>( badCallNumberError.why().c_str() ) );
	}
	else
	{
		const std::string & number = what[1];

		if ( !number.empty() )
			handleCallNumber( number );
	}
}

void Channel::handleIsdnCallNumber(const std::string & callingLineIdentificationPresentation)
{
	m_lastRingTime = DevIOTime::now();

	const boost::regex numberFilter( modem.isdnNumberFilter() );

	boost::smatch what;
	if ( !boost::regex_match(callingLineIdentificationPresentation, what, numberFilter) )
	{
		BadCallNumberError badCallNumberError
			= BadCallNumberError::create("Error: bad calling line identification presentation: <%s>")
			% callingLineIdentificationPresentation;
		DevIOAnalyserError( const_cast<char *>( badCallNumberError.why().c_str() ) );

		m_incomingCallId.erase();
	}
	else
	{
		m_incomingCallId = what[1];
	}

	DevIOAnalyserLogWrite( DevIO::kit::FormatedString("MSG: IncomingCall: Ring with number: <%s>")
		% (m_incomingCallId.empty() ? "unknown number" : m_incomingCallId) );

	Interface::global().eventManager.pushEvent( new EventModemAnswer() );
}

bool Channel::ringExpired() const
{
	return DevIOTime::now() - m_lastRingTime > m_interRingTimeout;
}

void Channel::clearRing()
{
	m_lastRingTime = 0;
	m_incomingCallId.erase();
}

void Channel::setCurrentChannelParameters(const _DEVIO_CHANNEL_PARAMETERS & channelParameters)
{
	m_currentChannelParameters = channelParameters;

	separateParametersFromHayesCommand();
}

void Channel::separateParametersFromHayesCommand()
{
	m_initHayesCommand.erase();
	m_escapedHayesParameters.erase();

	enum ParserState { HayesCommand, EscapedParameterBegin, EscapedParameter };
	ParserState parserState = HayesCommand;

	const std::string mixedHayesCommand = (PCSTR) m_currentChannelParameters.aucParameters;

	for ( std::string::const_iterator it = mixedHayesCommand.begin(); it != mixedHayesCommand.end(); ++it )
	{
		char c = *it;

		switch ( parserState )
		{
			case HayesCommand:
			{
				if ( c == DEVIO_START_ESC_HAYES )
				{
					parserState = EscapedParameterBegin;
				}
				else
				{
					m_initHayesCommand += c;
				}

				break;
			}

			case EscapedParameterBegin:
			{
				if ( c == DEVIO_STOP_ESC_HAYES )
				{
					parserState = HayesCommand;
				}
				else
				{
					if ( !m_escapedHayesParameters.empty() )
						m_escapedHayesParameters += ' ';

					m_escapedHayesParameters += c;
					parserState = EscapedParameter;
				}

				break;
			}

			case EscapedParameter:
			{
				if ( c == DEVIO_STOP_ESC_HAYES )
				{
					parserState = HayesCommand;
				}
				else
				{
					m_escapedHayesParameters += c;
				}

				break;
			}
		}
	}
}

void Channel::timerRefreshUserInterfaceCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerRefreshUserInterface(event) );
}

void Channel::timerComErrorCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerComError(event) );
}

void Channel::timerSessionCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerSession(event) );
}
void Channel::timerWarningSessionCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerSession(event,true) );
}

void Channel::timerInactivityCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerInactivity(event) );
}
void Channel::timerWarningInactivityCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerInactivity(event,true) );
}

void Channel::timerFirstCheckSmsCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerFirstCheckSms(event) );
}

void Channel::timerRetryCheckSmsCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventModemCheckSms(event) );
}

void Channel::timerCheckModemCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerCheckModem(event) );
}

const char * Channel::stateAsText() const
{
	#define RETURN_CHANNEL_STATE_AS_TEXT( state ) case state: return #state;

	switch ( m_state )
	{
		FOR_EACH_CHANNEL_STATE( RETURN_CHANNEL_STATE_AS_TEXT )
		default: return "Unknown state";
	}

	#undef RETURN_CHANNEL_STATE_AS_TEXT
}

BOOL Channel::analyserValueTimerCallback(PCHAR paucChannelAddress, USHORT usIdCnx, PULONG pulTimeSession, PULONG pulTimeInactivity)
{
	Channel & channel = Interface::global().channel();

	if ( channel.m_state != Connected )
		return FALSE;

	*pulTimeSession = channel.timerSession.value();
	*pulTimeInactivity = channel.timerInactivity.value();

	return TRUE;
}


// class Channel::WaitCommEventResult

void Channel::WaitCommEventResult::process()
{
	Interface::global().eventManager.pushEvent( new EventWaitCommEventResult(m_error, m_openId, m_eventMask) );
}


// class Channel::ReadResult

Channel::ReadResult::ReadResult(DWORD eventMask, DWORD comErrors, const COMSTAT & comStatus)
	: m_eventMask( eventMask )
	, m_comErrors( comErrors )
	, m_comStatus( comStatus )
{
}

void Channel::ReadResult::process()
{
	Interface::global().eventManager.pushEvent( new EventReadResult(m_error, m_openId, m_eventMask, m_comErrors, m_comStatus, m_numberOfBytesTransferred, m_data.get()) );
}


// class Channel::WriteResult

unsigned long Channel::WriteResult::m_nextFreeWriteId = 0;

Channel::WriteResult::WriteResult()
	: writeId( m_nextFreeWriteId++ )
{
}

void Channel::WriteResult::process()
{
	Interface::global().eventManager.pushEvent( new EventWriteResult(m_error, m_openId, m_numberOfBytesTransferred, writeId) );
}


// class DontNotifyChannelStatus

DontNotifyChannelStatus::DontNotifyChannelStatus()
{
	++Interface::global().channel().m_dontNotifyStatusCount;
}

DontNotifyChannelStatus::~DontNotifyChannelStatus()
{
	--Interface::global().channel().m_dontNotifyStatusCount;
}


} }
