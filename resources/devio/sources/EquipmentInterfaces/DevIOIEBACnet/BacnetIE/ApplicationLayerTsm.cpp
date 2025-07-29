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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/ApplicationLayerTsm.h"
#include "BACnetIE/ApplicationLayer.h"
#include "BACnetIE/EventTimerApplicationLayer.h"
#include "BACnetIE/EventNetworkIndication.h"
#include "BACnetIE/Logger.h"
#include <math.h>


namespace DevIO { namespace BACnetIE {


//-----------------------------------------------------------------------------
// class ApplicationLayerTsm::Id
ApplicationLayerTsm::Id::Id()
	: type( Client )
	, invokeId( 0 )
{
}

ApplicationLayerTsm::Id::Id( Type aType,
	const Address & aDestination,
	unsigned char aInvokeId )
	: type( aType )
	, destination( aDestination )
	, invokeId( aInvokeId )
{
}

bool ApplicationLayerTsm::Id::operator<(const Id & rhs) const
{
	if ( invokeId < rhs.invokeId ) return true;
	if ( invokeId > rhs.invokeId ) return false;

	if ( destination < rhs.destination ) return true;
	return false;
}

std::ostream & operator<<(std::ostream & os, const ApplicationLayerTsm::Id & rhs)
{
	os	<< "type=" << ( rhs.type == ApplicationLayerTsm::Client ? "Client" : "Server" )
		<< ", destination=" << rhs.destination
		<< ", invokeId=" << std::dec << static_cast<unsigned int>( rhs.invokeId );
	return os;
}


//-----------------------------------------------------------------------------
// class ApplicationLayerTsm
const unsigned char ApplicationLayerTsm::WindowSizeMin = 1;
const unsigned char ApplicationLayerTsm::WindowSizeMax = 127;

ApplicationLayerTsm::ApplicationLayerTsm(ApplicationLayer & applicationLayer, const Id & aId)
	: id( aId )
	, m_applicationLayer( applicationLayer )
	, m_timer( 0 )
{
}

ApplicationLayerTsm::~ApplicationLayerTsm()
{
	if ( m_timer )
	{
		delete m_timer;
		m_timer = 0;
	}
}

void ApplicationLayerTsm::startTimer(unsigned long delay)
{
	LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n Waiting %d ms in ApplicationLayerTsm(%s, %s)")
		% delay
		% m_applicationLayer.layerStack.id
		% id;

	if ( !m_timer )
		m_timer = new DevIOTimer(this, &ApplicationLayerTsm::timerTimeout);

	m_timer->start(delay);
}

void ApplicationLayerTsm::stopTimer()
{
	if ( m_timer )
		m_timer->stop();
}

void ApplicationLayerTsm::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerApplicationLayer( m_applicationLayer.layerStack.id, id, event )
		);
}

bool ApplicationLayerTsm::inWindow(unsigned char seqA, unsigned char seqB)
{
	// Spec 5.4.2
	return static_cast<unsigned char>(seqA - seqB) < m_actualWindowSize;
}

void ApplicationLayerTsm::fillWindow(BACnetSegmentedPdu & segmentedPdu)
{
	// Spec 5.4.3
	segmentedPdu.moreFollows = true;
	segmentedPdu.proposedWindowSize = m_proposedWindowSize;

	unsigned char ix = 0;

	do
	{
		if ( m_initialSequenceNumber + ix == m_endSegment )
		{
			segmentedPdu.serviceIt.first = m_service.begin()
				+ (m_initialSequenceNumber + ix) * m_segmentLength;
			segmentedPdu.serviceIt.last = m_service.end();
			segmentedPdu.moreFollows = false;
			segmentedPdu.sequenceNumber = m_initialSequenceNumber + ix;

			m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
				id.destination, segmentedPdu.apdu(), m_priority, true);

			m_sentAllSegments = true;

			return;
		}
		else
		{
			segmentedPdu.serviceIt.first = m_service.begin()
				+ (m_initialSequenceNumber + ix) * m_segmentLength;
			segmentedPdu.serviceIt.last = segmentedPdu.serviceIt.first + m_segmentLength;
			segmentedPdu.sequenceNumber = m_initialSequenceNumber + ix;

			m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
				id.destination, segmentedPdu.apdu(), m_priority, true);

			++ix;
		}
	}
	while ( ix < m_actualWindowSize );
}


//-----------------------------------------------------------------------------
// class ApplicationLayerTsmClient
ApplicationLayerTsmClient::ApplicationLayerTsmClient(ApplicationLayer & applicationLayer, const Id & aId)
	: ApplicationLayerTsm( applicationLayer, aId )
	, m_state( Idle )
{
}

ApplicationLayerTsmClient::State ApplicationLayerTsmClient::state() const
{
	return m_state;
}

void ApplicationLayerTsmClient::setState(State newState)
{
	if ( m_state != newState )
	{
		LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n New state in ApplicationLayerTsm(%s, %s): %s -> %s")
			% m_applicationLayer.layerStack.id
			% id
			% stateToText(m_state)
			% stateToText(newState);

		m_state = newState;
	}
}

const char * ApplicationLayerTsmClient::stateToText(State state)
{
	#define RETURN_STATE_AS_TEXT( state ) case state: return #state;

	switch (state)
	{
		FOR_EACH_APPLAYER_TSM_CLIENT_STATE( RETURN_STATE_AS_TEXT )
		default: return "Unknown";
	}

	#undef RETURN_STATE_AS_TEXT
}

void ApplicationLayerTsmClient::traceEvent(const char * eventName)
{
	LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n ApplicationLayerTsm(%s, %s): %s.%s")
		% m_applicationLayer.layerStack.id
		% id
		% stateToText(m_state)
		% eventName;
}

void ApplicationLayerTsmClient::sendConfirmedUnsegmented(
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceRequest,
	NetworkLayer::Priority priority )
{
	traceEvent("sendConfirmedUnsegmented");

	m_serviceChoice = serviceChoice;
	m_service = serviceRequest;
	m_priority = priority;
	m_endSegment = 0;

	m_sentAllSegments = true;
	m_retryCount = 0;

	BACnetConfirmedRequestPdu requestPdu( id.invokeId, m_serviceChoice, m_service );

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, requestPdu.apdu(), m_priority, true);

	setState( AwaitConfirmation );

	startTimer( Interface::global().serverDeviceObject.apduTimeout() );
}

void ApplicationLayerTsmClient::sendConfirmedSegmented(
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceRequest,
	NetworkLayer::Priority priority,
	unsigned char proposedWindowSize,
	unsigned short segmentLength )
{
	traceEvent("sendConfirmedSegmented");

	m_serviceChoice = serviceChoice;
	m_service = serviceRequest;
	m_priority = priority;
	m_segmentLength = segmentLength;
	double serviceSize = m_service.size();
	m_endSegment = static_cast<unsigned char>(ceil( serviceSize / m_segmentLength ) - 1);

	m_sentAllSegments = false;
	m_retryCount = 0;
	m_segmentRetryCount = 0;
	m_initialSequenceNumber = 0;
	m_proposedWindowSize = clampTo( proposedWindowSize, WindowSizeMin, WindowSizeMax );
	m_actualWindowSize = 1;

	BACnetConfirmedRequestPdu requestPdu( id.invokeId, m_serviceChoice );
	requestPdu.serviceIt.first = m_service.begin();
	requestPdu.serviceIt.last = requestPdu.serviceIt.first + m_segmentLength;
	requestPdu.moreFollows = true;
	requestPdu.sequenceNumber = 0;
	requestPdu.proposedWindowSize = m_proposedWindowSize;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, requestPdu.apdu(), m_priority, true);

	setState( SegmentedRequest );

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() );
}

bool ApplicationLayerTsmClient::sendAbort(
	ASN::BACnetAbortReason::ValueType abortReason )
{
	traceEvent("sendAbort");

	if ( m_state == Idle ) return false;

	stopTimer();

	BACnetAbortPdu abortPdu( id.invokeId );
	abortPdu.server = false;
	abortPdu.abortReason = abortReason;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, abortPdu.apdu(), m_priority, false);

	setState( Idle );

	return true;
}

void ApplicationLayerTsmClient::processEvent(const EventTimerApplicationLayer & event)
{
	if ( !m_timer || !event.isGeneratedBy( *m_timer ) ) return;

	switch ( m_state )
	{
		case SegmentedRequest:
		{
			if ( m_segmentRetryCount < Interface::global().serverDeviceObject.numberOfApduRetries() )
			{
				timeout();
			}
			else
			{
				finalTimeout();
			}

			break;
		}

		case AwaitConfirmation:
		{
			if ( m_retryCount < Interface::global().serverDeviceObject.numberOfApduRetries() )
			{
				if ( m_endSegment == 0 )
				{
					timeoutUnsegmented();
				}
				else
				{
					timeoutSegmented();
				}
			}
			else
			{
				finalTimeout();
			}

			break;
		}

		case SegmentedConf:
		{
			finalTimeout();
			break;
		}
	}
}

void ApplicationLayerTsmClient::processEvent(const EventNetworkIndication & event)
{
	PduIterator pduIterator( event.apdu );
	unsigned char pduType = *pduIterator >> 4;

	switch ( m_state )
	{
		case Idle:
		{
			if ( pduType == BACnetComplexAckPdu::PduType )
			{
				BACnetComplexAckPdu complexAckPdu( pduIterator );
				if ( complexAckPdu.segmentedMessage() )
				{
					unexpectedSegmentInfoReceived( event.priority );
				}
				else
				{
					idle_unexpectedPduReceived();
				}
			}
			else if ( pduType == BACnetSegmentAckPdu::PduType )
			{
				unexpectedSegmentInfoReceived( event.priority );
			}
			else
			{
				idle_unexpectedPduReceived();
			}

			break;
		}

		case SegmentedRequest:
		{
			if ( pduType == BACnetSegmentAckPdu::PduType )
			{
				BACnetSegmentAckPdu segmentAckPdu( pduIterator );
				if ( inWindow( segmentAckPdu.sequenceNumber, m_initialSequenceNumber ) )
				{
					if ( segmentAckPdu.sequenceNumber >= m_endSegment )
					{
						finalAckReceived();
					}
					else
					{
						newAckReceived( segmentAckPdu );
					}
				}
				else
				{
					duplicateAckReceived();
				}
			}
			else if ( pduType == BACnetAbortPdu::PduType )
			{
				BACnetAbortPdu abortPdu( pduIterator );
				if ( abortPdu.server )
				{
					abortPduReceived( abortPdu );
				}
			}
			else if ( m_sentAllSegments )
			{
				if ( pduType == BACnetSimpleAckPdu::PduType )
				{
					simpleAckReceived();
				}
				else if ( pduType == BACnetComplexAckPdu::PduType )
				{
					BACnetComplexAckPdu complexAckPdu( pduIterator );
					if ( !complexAckPdu.segmentedMessage() )
					{
						unsegmentedComplexAckReceived( complexAckPdu );
					}
					else if ( complexAckPdu.segmentedMessage() && complexAckPdu.sequenceNumber == 0 )
					{
						segmentedComplexAckReceived( complexAckPdu, event.priority );
					}
					else
					{
						unexpectedPduReceived( event.priority );
					}
				}
				else if ( pduType == BACnetErrorPdu::PduType )
				{
					errorPduReceived( BACnetErrorPdu( pduIterator ) );
				}
				else if ( pduType == BACnetRejectPdu::PduType )
				{
					rejectPduReceived( BACnetRejectPdu( pduIterator ) );
				}
			}
			else
			{
				unexpectedPduReceived( event.priority );
			}

			break;
		}

		case AwaitConfirmation:
		{
			if ( pduType == BACnetSimpleAckPdu::PduType )
			{
				simpleAckReceived();
			}
			else if ( pduType == BACnetComplexAckPdu::PduType )
			{
				BACnetComplexAckPdu complexAckPdu( pduIterator );
				if ( !complexAckPdu.segmentedMessage() )
				{
					unsegmentedComplexAckReceived( complexAckPdu );
				}
				else if ( complexAckPdu.segmentedMessage() && complexAckPdu.sequenceNumber == 0 )
				{
					segmentedComplexAckReceived( complexAckPdu, event.priority );
				}
				else
				{
					unexpectedPduReceived( event.priority );
				}
			}
			else if ( pduType == BACnetErrorPdu::PduType )
			{
				errorPduReceived( BACnetErrorPdu( pduIterator ) );
			}
			else if ( pduType == BACnetRejectPdu::PduType )
			{
				rejectPduReceived( BACnetRejectPdu( pduIterator ) );
			}
			else if ( pduType == BACnetAbortPdu::PduType )
			{
				BACnetAbortPdu abortPdu( pduIterator );
				if ( abortPdu.server )
				{
					abortPduReceived( abortPdu );
				}
			}
			else if ( pduType == BACnetSegmentAckPdu::PduType )
			{
				traceEvent("segmentAckReceived");
			}

			break;
		}

		case SegmentedConf:
		{
			if ( pduType == BACnetComplexAckPdu::PduType )
			{
				BACnetComplexAckPdu complexAckPdu( pduIterator );
				if ( complexAckPdu.segmentedMessage() )
				{
					if ( complexAckPdu.sequenceNumber == m_lastSequenceNumber + 1 )
					{
						if ( complexAckPdu.moreFollows )
						{
							if ( complexAckPdu.sequenceNumber != m_initialSequenceNumber + m_actualWindowSize )
							{
								newSegmentReceived( complexAckPdu );
							}
							else
							{
								lastSegmentOfGroupReceived( complexAckPdu, event.priority );
							}
						}
						else
						{
							lastSegmentOfComplexAckReceived( complexAckPdu, event.priority );
						}
					}
					else
					{
						segmentReceivedOutOfOrder( event.priority );
					}
				}
				else
				{
					unexpectedPduReceived( event.priority );
				}
			}
			else if ( pduType == BACnetAbortPdu::PduType )
			{
				BACnetAbortPdu abortPdu( pduIterator );
				if ( abortPdu.server )
				{
					abortPduReceived( abortPdu );
				}
			}
			else if (  pduType == BACnetSimpleAckPdu::PduType
					|| pduType == BACnetErrorPdu::PduType
					|| pduType == BACnetRejectPdu::PduType
					|| pduType == BACnetSegmentAckPdu::PduType )
			{
				unexpectedPduReceived( event.priority );
			}

			break;
		}
	}
}

void ApplicationLayerTsmClient::unexpectedSegmentInfoReceived(NetworkLayer::Priority priority )
{
	traceEvent("unexpectedSegmentInfoReceived");

	BACnetAbortPdu abortPdu( id.invokeId );
	abortPdu.server = false;
	abortPdu.abortReason = ASN::BACnetAbortReason::InvalidApduInThisState;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, abortPdu.apdu(), priority, false);
}

void ApplicationLayerTsmClient::idle_unexpectedPduReceived()
{
	traceEvent("unexpectedPduReceived");
}

void ApplicationLayerTsmClient::duplicateAckReceived()
{
	traceEvent("duplicateAckReceived");
	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() );
}

void ApplicationLayerTsmClient::newAckReceived(const BACnetSegmentAckPdu & segmentAckPdu)
{
	traceEvent("newAckReceived");

	m_initialSequenceNumber = segmentAckPdu.sequenceNumber + 1;
	m_actualWindowSize = clampTo( segmentAckPdu.actualWindowSize, WindowSizeMin, WindowSizeMax );
	m_segmentRetryCount = 0;

	BACnetConfirmedRequestPdu requestPdu( id.invokeId, m_serviceChoice );
	fillWindow( requestPdu );

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() );
}

void ApplicationLayerTsmClient::finalAckReceived()
{
	traceEvent("finalAckReceived");
	startTimer( Interface::global().serverDeviceObject.apduTimeout() );
	setState( AwaitConfirmation );
}

void ApplicationLayerTsmClient::timeout()
{
	traceEvent("timeout");

	++m_segmentRetryCount;

	BACnetConfirmedRequestPdu requestPdu( id.invokeId, m_serviceChoice );
	fillWindow( requestPdu );

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() );
}

void ApplicationLayerTsmClient::finalTimeout()
{
	traceEvent("finalTimeout");
	stopTimer();
	m_applicationLayer.CONF_SERV_confirm( id, DEVIO_MAX_ECHANGES );
	setState( Idle );
}

void ApplicationLayerTsmClient::abortPduReceived(const BACnetAbortPdu & abortPdu)
{
	traceEvent("abortPduReceived");
	stopTimer();
	m_applicationLayer.ABORT_indication( id, abortPdu.abortReason );
	setState( Idle );
}

void ApplicationLayerTsmClient::simpleAckReceived()
{
	traceEvent("simpleAckReceived");
	stopTimer();
	m_applicationLayer.CONF_SERV_confirm( id );
	setState( Idle );
}

void ApplicationLayerTsmClient::unsegmentedComplexAckReceived(const BACnetComplexAckPdu & complexAckPdu)
{
	traceEvent("unsegmentedComplexAckReceived");
	stopTimer();
	m_applicationLayer.CONF_SERV_confirm( id, complexAckPdu.serviceChoice(), complexAckPdu.service() );
	setState( Idle );
}

void ApplicationLayerTsmClient::segmentedComplexAckReceived(
	const BACnetComplexAckPdu & complexAckPdu,
	NetworkLayer::Priority priority )
{
	traceEvent("segmentedComplexAckReceived");

	m_serviceChoice = complexAckPdu.serviceChoice();
	m_service.assign( complexAckPdu.serviceIt.first, complexAckPdu.serviceIt.last );

	m_actualWindowSize = clampTo( complexAckPdu.proposedWindowSize, WindowSizeMin, WindowSizeMax );
	m_lastSequenceNumber = 0;
	m_initialSequenceNumber = 0;

	BACnetSegmentAckPdu segmentAckPdu( id.invokeId );
	segmentAckPdu.negativeAck = false;
	segmentAckPdu.server = false;
	segmentAckPdu.actualWindowSize = m_actualWindowSize;
	segmentAckPdu.sequenceNumber = 0;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, segmentAckPdu.apdu(), priority, false);

	setState( SegmentedConf );

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() * 4 );
}

void ApplicationLayerTsmClient::unexpectedPduReceived(NetworkLayer::Priority priority)
{
	traceEvent("unexpectedPduReceived");

	stopTimer();

	m_applicationLayer.CONF_SERV_confirm( id, DEVIO_NO_OK );

	BACnetAbortPdu abortPdu( id.invokeId );
	abortPdu.server = false;
	abortPdu.abortReason = ASN::BACnetAbortReason::InvalidApduInThisState;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, abortPdu.apdu(), priority, false);

	setState( Idle );
}

void ApplicationLayerTsmClient::errorPduReceived(const BACnetErrorPdu & errorPdu)
{
	traceEvent("errorPduReceived");
	stopTimer();
	m_applicationLayer.CONF_SERV_confirm( id, errorPdu );
	setState( Idle );
}

void ApplicationLayerTsmClient::rejectPduReceived(const BACnetRejectPdu & rejectPdu)
{
	traceEvent("rejectPduReceived");
	stopTimer();
	m_applicationLayer.REJECT_indication( id, rejectPdu.rejectReason );
	setState( Idle );
}

void ApplicationLayerTsmClient::timeoutUnsegmented()
{
	traceEvent("timeoutUnsegmented");

	++m_retryCount;

	BACnetConfirmedRequestPdu requestPdu( id.invokeId, m_serviceChoice, m_service );

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, requestPdu.apdu(), m_priority, true);

	startTimer( Interface::global().serverDeviceObject.apduTimeout() );
}

void ApplicationLayerTsmClient::timeoutSegmented()
{
	traceEvent("timeoutSegmented");

	++m_retryCount;

	m_segmentRetryCount = 0;
	m_sentAllSegments = false;
	m_initialSequenceNumber = 0;
	m_actualWindowSize = 1;

	BACnetConfirmedRequestPdu requestPdu( id.invokeId, m_serviceChoice );
	requestPdu.serviceIt.first = m_service.begin();
	requestPdu.serviceIt.last = requestPdu.serviceIt.first + m_segmentLength;
	requestPdu.moreFollows = true;
	requestPdu.sequenceNumber = 0;
	requestPdu.proposedWindowSize = m_proposedWindowSize;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, requestPdu.apdu(), m_priority, true);

	setState( SegmentedRequest );

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() );
}

void ApplicationLayerTsmClient::newSegmentReceived(const BACnetComplexAckPdu & complexAckPdu)
{
	traceEvent("newSegmentReceived");
	m_service.append( complexAckPdu.serviceIt.first, complexAckPdu.serviceIt.last );
	++m_lastSequenceNumber;
	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() * 4 );
}

void ApplicationLayerTsmClient::lastSegmentOfGroupReceived(
	const BACnetComplexAckPdu & complexAckPdu,
	NetworkLayer::Priority priority )
{
	traceEvent("lastSegmentOfGroupReceived");

	m_service.append( complexAckPdu.serviceIt.first, complexAckPdu.serviceIt.last );
	++m_lastSequenceNumber;
	m_initialSequenceNumber = m_lastSequenceNumber;

	BACnetSegmentAckPdu segmentAckPdu( id.invokeId );
	segmentAckPdu.negativeAck = false;
	segmentAckPdu.server = false;
	segmentAckPdu.actualWindowSize = m_actualWindowSize;
	segmentAckPdu.sequenceNumber = complexAckPdu.sequenceNumber;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, segmentAckPdu.apdu(), priority, false);

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() * 4 );
}

void ApplicationLayerTsmClient::lastSegmentOfComplexAckReceived(
	const BACnetComplexAckPdu & complexAckPdu,
	NetworkLayer::Priority priority )
{
	traceEvent("lastSegmentOfComplexAckReceived");

	stopTimer();
	m_service.append( complexAckPdu.serviceIt.first, complexAckPdu.serviceIt.last );

	m_applicationLayer.CONF_SERV_confirm( id, m_serviceChoice, m_service );

	BACnetSegmentAckPdu segmentAckPdu( id.invokeId );
	segmentAckPdu.negativeAck = false;
	segmentAckPdu.server = false;
	segmentAckPdu.actualWindowSize = m_actualWindowSize;
	segmentAckPdu.sequenceNumber = complexAckPdu.sequenceNumber;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, segmentAckPdu.apdu(), priority, false);

	setState( Idle );
}

void ApplicationLayerTsmClient::segmentReceivedOutOfOrder(NetworkLayer::Priority priority)
{
	traceEvent("segmentReceivedOutOfOrder");

	BACnetSegmentAckPdu segmentAckPdu( id.invokeId );
	segmentAckPdu.negativeAck = true;
	segmentAckPdu.server = false;
	segmentAckPdu.actualWindowSize = m_actualWindowSize;
	segmentAckPdu.sequenceNumber = m_lastSequenceNumber;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, segmentAckPdu.apdu(), priority, false);

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() * 4 );
}


//-----------------------------------------------------------------------------
// class ApplicationLayerTsmServer
ApplicationLayerTsmServer::ApplicationLayerTsmServer(ApplicationLayer & applicationLayer, const Id & aId)
	: ApplicationLayerTsm( applicationLayer, aId )
	, m_state( Idle )
{
}

ApplicationLayerTsmServer::State ApplicationLayerTsmServer::state() const
{
	return m_state;
}

void ApplicationLayerTsmServer::setState(State newState)
{
	if ( m_state != newState )
	{
		LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n New state in ApplicationLayerTsm(%s, %s): %s -> %s")
			% m_applicationLayer.layerStack.id
			% id
			% stateToText(m_state)
			% stateToText(newState);

		m_state = newState;
	}
}

const char * ApplicationLayerTsmServer::stateToText(State state)
{
	#define RETURN_STATE_AS_TEXT( state ) case state: return #state;

	switch (state)
	{
		FOR_EACH_APPLAYER_TSM_SERVER_STATE( RETURN_STATE_AS_TEXT )
		default: return "Unknown";
	}

	#undef RETURN_STATE_AS_TEXT
}

void ApplicationLayerTsmServer::traceEvent(const char * eventName)
{
	LoggerApplicationLayer(DEVIO_SCR_BLACK, "\n ApplicationLayerTsm(%s, %s): %s.%s")
		% m_applicationLayer.layerStack.id
		% id
		% stateToText(m_state)
		% eventName;
}

bool ApplicationLayerTsmServer::sendSimpleAck(
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice )
{
	traceEvent("sendSimpleAck");

	if ( m_state != AwaitResponse ) return false;

	BACnetSimpleAckPdu simpleAckPdu( id.invokeId, serviceChoice );

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, simpleAckPdu.apdu(), m_priority, false);

	setState( Idle );

	return true;
}

bool ApplicationLayerTsmServer::sendUnsegmentedComplexAck(
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceAck )
{
	traceEvent("sendUnsegmentedComplexAck");

	if ( m_state != AwaitResponse ) return false;

	BACnetComplexAckPdu complexAckPdu( id.invokeId, serviceChoice, serviceAck );

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, complexAckPdu.apdu(), m_priority, false);

	setState( Idle );

	return true;
}

bool ApplicationLayerTsmServer::cannotSendSegmentedComplexAck(
	ASN::BACnetAbortReason::ValueType abortReason )
{
	traceEvent("cannotSendSegmentedComplexAck");

	if ( m_state != AwaitResponse ) return false;

	BACnetAbortPdu abortPdu( id.invokeId );
	abortPdu.server = true;
	abortPdu.abortReason = abortReason;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, abortPdu.apdu(), m_priority, false);

	setState( Idle );

	return true;
}

bool ApplicationLayerTsmServer::sendSegmentedComplexAck(
	ASN::BACnetConfirmedServiceChoice::ValueType serviceChoice,
	const std::string & serviceAck,
	unsigned char proposedWindowSize,
	unsigned short segmentLength )
{
	traceEvent("sendSegmentedComplexAck");

	if ( m_state != AwaitResponse ) return false;

	m_serviceChoice = serviceChoice;
	m_service = serviceAck;
	m_segmentLength = segmentLength;
	double serviceSize = m_service.size();
	m_endSegment = static_cast<unsigned char>(ceil( serviceSize / m_segmentLength ) - 1);

	m_segmentRetryCount = 0;
	m_initialSequenceNumber = 0;
	m_proposedWindowSize = clampTo( proposedWindowSize, WindowSizeMin, WindowSizeMax );
	m_actualWindowSize = 1;

	BACnetComplexAckPdu complexAckPdu( id.invokeId, serviceChoice );
	complexAckPdu.serviceIt.first = m_service.begin();
	complexAckPdu.serviceIt.last = complexAckPdu.serviceIt.first + m_segmentLength;
	complexAckPdu.moreFollows = true;
	complexAckPdu.sequenceNumber = 0;
	complexAckPdu.proposedWindowSize = m_proposedWindowSize;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, complexAckPdu.apdu(), m_priority, true);

	setState( SegmentedResponse );

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() );

	return true;
}

bool ApplicationLayerTsmServer::sendErrorPdu(
	ASN::BACnetConfirmedServiceChoice::ValueType errorChoice,
	const std::string & error )
{
	traceEvent("sendErrorPdu");

	if ( m_state != AwaitResponse ) return false;

	BACnetErrorPdu errorPdu( id.invokeId, errorChoice, error );

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, errorPdu.apdu(), m_priority, false);

	setState( Idle );

	return true;
}

bool ApplicationLayerTsmServer::sendAbort(
	ASN::BACnetAbortReason::ValueType abortReason )
{
	traceEvent("sendAbort");

	if ( m_state == Idle ) return false;

	stopTimer();

	BACnetAbortPdu abortPdu( id.invokeId );
	abortPdu.server = true;
	abortPdu.abortReason = abortReason;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, abortPdu.apdu(), m_priority, false);

	setState( Idle );

	return true;
}

bool ApplicationLayerTsmServer::sendReject(
	ASN::BACnetRejectReason::ValueType rejectReason )
{
	traceEvent("sendReject");

	if ( m_state != AwaitResponse ) return false;

	stopTimer();

	BACnetRejectPdu rejectPdu( id.invokeId );
	rejectPdu.rejectReason = rejectReason;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, rejectPdu.apdu(), m_priority, false);

	setState( Idle );

	return true;
}

void ApplicationLayerTsmServer::processEvent(const EventTimerApplicationLayer & event)
{
	if ( !m_timer || !event.isGeneratedBy( *m_timer ) ) return;

	switch ( m_state )
	{
		case SegmentedRequest:
		{
			segmentedRequest_timeout();
			break;
		}

		case AwaitResponse:
		{
			awaitResponse_timeout();
			break;
		}

		case SegmentedResponse:
		{
			if ( m_segmentRetryCount < Interface::global().serverDeviceObject.numberOfApduRetries() )
			{
				timeout();
			}
			else
			{
				finalTimeout();
			}

			break;
		}
	}
}

void ApplicationLayerTsmServer::processEvent(const EventNetworkIndication & event)
{
	PduIterator pduIterator( event.apdu );
	unsigned char pduType = *pduIterator >> 4;

	switch ( m_state )
	{
		case Idle:
		{
			if ( pduType == BACnetConfirmedRequestPdu::PduType )
			{
				BACnetConfirmedRequestPdu confirmedRequestPdu( pduIterator );
				if ( confirmedRequestPdu.segmentedMessage() )
				{
					if ( confirmedRequestPdu.sequenceNumber == 0 )
					{
						confirmedSegmentedReceived( confirmedRequestPdu, event.priority );
					}
					else
					{
						unexpectedPduReceived( event.priority );
					}
				}
				else
				{
					confirmedUnsegmentedReceived( confirmedRequestPdu, event.priority );
				}
			}
			else if ( pduType == BACnetAbortPdu::PduType )
			{
				BACnetAbortPdu abortPdu( pduIterator );
				if ( !abortPdu.server )
				{
					abortPduReceived();
				}
			}
			else if ( pduType == BACnetSegmentAckPdu::PduType )
			{
				unexpectedPduReceived( event.priority );
			}

			break;
		}

		case SegmentedRequest:
		{
			if ( pduType == BACnetConfirmedRequestPdu::PduType )
			{
				BACnetConfirmedRequestPdu confirmedRequestPdu( pduIterator );
				if ( confirmedRequestPdu.segmentedMessage() )
				{
					if ( confirmedRequestPdu.sequenceNumber == m_lastSequenceNumber + 1 )
					{
						if ( confirmedRequestPdu.moreFollows )
						{
							if ( confirmedRequestPdu.sequenceNumber != m_initialSequenceNumber + m_actualWindowSize )
							{
								newSegmentReceived( confirmedRequestPdu );
							}
							else
							{
								lastSegmentOfGroupReceived( confirmedRequestPdu, event.priority );
							}
						}
						else
						{
							lastSegmentOfMessageReceived( confirmedRequestPdu, event.priority );
						}
					}
					else
					{
						segmentReceivedOutOfOrder( event.priority );
					}
				}
				else
				{
					unexpectedPduReceived( event.priority );
				}
			}
			else if ( pduType == BACnetAbortPdu::PduType )
			{
				BACnetAbortPdu abortPdu( pduIterator );
				if ( !abortPdu.server )
				{
					abortPduReceived();
				}
			}
			else if ( pduType == BACnetSegmentAckPdu::PduType )
			{
				unexpectedPduReceived( event.priority );
			}

			break;
		}

		case AwaitResponse:
		{
			if ( pduType == BACnetAbortPdu::PduType )
			{
				BACnetAbortPdu abortPdu( pduIterator );
				if ( !abortPdu.server )
				{
					response_abortPduReceived( abortPdu );
				}
			}
			else if ( pduType == BACnetConfirmedRequestPdu::PduType )
			{
				BACnetConfirmedRequestPdu confirmedRequestPdu( pduIterator );
				if ( confirmedRequestPdu.segmentedMessage() )
				{
					duplicateSegmentReceived( event.priority );
				}
				else
				{
					duplicateRequestReceived();
				}
			}
			else if ( pduType == BACnetSegmentAckPdu::PduType )
			{
				awaitResponse_unexpectedPduReceived( event.priority );
			}

			break;
		}

		case SegmentedResponse:
		{
			if ( pduType == BACnetSegmentAckPdu::PduType )
			{
				BACnetSegmentAckPdu segmentAckPdu( pduIterator );
				if ( inWindow( segmentAckPdu.sequenceNumber, m_initialSequenceNumber ) )
				{
					if ( segmentAckPdu.sequenceNumber >= m_endSegment )
					{
						finalAckReceived();
					}
					else
					{
						newAckReceived( segmentAckPdu );
					}
				}
				else
				{
					duplicateAckReceived();
				}
			}
			else if ( pduType == BACnetAbortPdu::PduType )
			{
				BACnetAbortPdu abortPdu( pduIterator );
				if ( !abortPdu.server )
				{
					response_abortPduReceived( abortPdu );
				}
			}
			else if ( pduType == BACnetConfirmedRequestPdu::PduType )
			{
				unexpectedPduReceived( event.priority );
			}

			break;
		}
	}
}

void ApplicationLayerTsmServer::confirmedUnsegmentedReceived(
	const BACnetConfirmedRequestPdu & confirmedRequestPdu,
	NetworkLayer::Priority priority )
{
	traceEvent("confirmedUnsegmentedReceived");

	m_priority = priority;

	m_applicationLayer.CONF_SERV_indication(
		id,
		confirmedRequestPdu.serviceChoice(),
		confirmedRequestPdu.service(),
		confirmedRequestPdu.segmentedResponseAccepted,
		confirmedRequestPdu.maxSegmentsAccepted,
		confirmedRequestPdu.maxApduLengthAccepted );

	setState( AwaitResponse );

	startTimer( Interface::global().serverDeviceObject.apduTimeout() );
}

void ApplicationLayerTsmServer::confirmedSegmentedReceived(
	const BACnetConfirmedRequestPdu & confirmedRequestPdu,
	NetworkLayer::Priority priority )
{
	traceEvent("confirmedSegmentedReceived");

	m_serviceChoice = confirmedRequestPdu.serviceChoice();
	m_service.assign( confirmedRequestPdu.serviceIt.first, confirmedRequestPdu.serviceIt.last );
	m_priority = priority;

	m_actualWindowSize = clampTo( confirmedRequestPdu.proposedWindowSize, WindowSizeMin, WindowSizeMax );
	m_lastSequenceNumber = 0;
	m_initialSequenceNumber = 0;

	BACnetSegmentAckPdu segmentAckPdu( id.invokeId );
	segmentAckPdu.negativeAck = false;
	segmentAckPdu.server = true;
	segmentAckPdu.actualWindowSize = m_actualWindowSize;
	segmentAckPdu.sequenceNumber = 0;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, segmentAckPdu.apdu(), priority, false);

	setState( SegmentedRequest );

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() * 4 );
}

void ApplicationLayerTsmServer::unexpectedPduReceived(NetworkLayer::Priority priority)
{
	traceEvent("unexpectedPduReceived");

	stopTimer();

	BACnetAbortPdu abortPdu( id.invokeId );
	abortPdu.server = true;
	abortPdu.abortReason = ASN::BACnetAbortReason::InvalidApduInThisState;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, abortPdu.apdu(), priority, false);

	setState( Idle );
}

void ApplicationLayerTsmServer::abortPduReceived()
{
	traceEvent("abortPduReceived");
	stopTimer();
	setState( Idle );
}

void ApplicationLayerTsmServer::newSegmentReceived(const BACnetConfirmedRequestPdu & confirmedRequestPdu)
{
	traceEvent("newSegmentReceived");

	m_service.append( confirmedRequestPdu.serviceIt.first, confirmedRequestPdu.serviceIt.last );
	++m_lastSequenceNumber;
	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() * 4 );
}

void ApplicationLayerTsmServer::lastSegmentOfGroupReceived(
	const BACnetConfirmedRequestPdu & confirmedRequestPdu,
	NetworkLayer::Priority priority )
{
	traceEvent("lastSegmentOfGroupReceived");

	m_service.append( confirmedRequestPdu.serviceIt.first, confirmedRequestPdu.serviceIt.last );
	++m_lastSequenceNumber;
	m_initialSequenceNumber = m_lastSequenceNumber;

	BACnetSegmentAckPdu segmentAckPdu( id.invokeId );
	segmentAckPdu.negativeAck = false;
	segmentAckPdu.server = true;
	segmentAckPdu.actualWindowSize = m_actualWindowSize;
	segmentAckPdu.sequenceNumber = m_lastSequenceNumber;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, segmentAckPdu.apdu(), priority, false);

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() * 4 );
}

void ApplicationLayerTsmServer::lastSegmentOfMessageReceived(
	const BACnetConfirmedRequestPdu & confirmedRequestPdu,
	NetworkLayer::Priority priority )
{
	traceEvent("lastSegmentOfMessageReceived");

	m_service.append( confirmedRequestPdu.serviceIt.first, confirmedRequestPdu.serviceIt.last );
	++m_lastSequenceNumber;
	m_initialSequenceNumber = m_lastSequenceNumber;

	BACnetSegmentAckPdu segmentAckPdu( id.invokeId );
	segmentAckPdu.negativeAck = false;
	segmentAckPdu.server = true;
	segmentAckPdu.actualWindowSize = m_actualWindowSize;
	segmentAckPdu.sequenceNumber = m_lastSequenceNumber;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, segmentAckPdu.apdu(), priority, false);

	m_applicationLayer.CONF_SERV_indication(
		id,
		m_serviceChoice,
		m_service,
		confirmedRequestPdu.segmentedResponseAccepted,
		confirmedRequestPdu.maxSegmentsAccepted,
		confirmedRequestPdu.maxApduLengthAccepted );

	setState( AwaitResponse );

	startTimer( Interface::global().serverDeviceObject.apduTimeout() );
}

void ApplicationLayerTsmServer::segmentReceivedOutOfOrder(NetworkLayer::Priority priority)
{
	traceEvent("segmentReceivedOutOfOrder");

	m_initialSequenceNumber = m_lastSequenceNumber;

	BACnetSegmentAckPdu segmentAckPdu( id.invokeId );
	segmentAckPdu.negativeAck = true;
	segmentAckPdu.server = true;
	segmentAckPdu.actualWindowSize = m_actualWindowSize;
	segmentAckPdu.sequenceNumber = m_lastSequenceNumber;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, segmentAckPdu.apdu(), priority, false);

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() * 4 );
}

void ApplicationLayerTsmServer::segmentedRequest_timeout()
{
	traceEvent("timeout");
	stopTimer();
	setState( Idle );
}

void ApplicationLayerTsmServer::response_abortPduReceived(const BACnetAbortPdu & abortPdu)
{
	traceEvent("abortPduReceived");
	stopTimer();
	m_applicationLayer.ABORT_indication( id, abortPdu.abortReason );
	setState( Idle );
}

void ApplicationLayerTsmServer::duplicateSegmentReceived(NetworkLayer::Priority priority)
{
	traceEvent("duplicateSegmentReceived");

	BACnetSegmentAckPdu segmentAckPdu( id.invokeId );
	segmentAckPdu.negativeAck = false;
	segmentAckPdu.server = true;
	segmentAckPdu.sequenceNumber = m_lastSequenceNumber;
	segmentAckPdu.actualWindowSize = m_actualWindowSize;

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, segmentAckPdu.apdu(), priority, false);
}

void ApplicationLayerTsmServer::duplicateRequestReceived()
{
	traceEvent("duplicateRequestReceived");
}

void ApplicationLayerTsmServer::awaitResponse_unexpectedPduReceived(NetworkLayer::Priority priority)
{
	traceEvent("unexpectedPduReceived");

	BACnetAbortPdu abortPdu( id.invokeId );
	abortPdu.server = true;
	abortPdu.abortReason = ASN::BACnetAbortReason::InvalidApduInThisState;

	m_applicationLayer.ABORT_indication( id, abortPdu.abortReason );

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, abortPdu.apdu(), priority, false);

	setState( Idle );
}

void ApplicationLayerTsmServer::awaitResponse_timeout()
{
	traceEvent("timeout");

	BACnetAbortPdu abortPdu( id.invokeId );
	abortPdu.server = true;
	abortPdu.abortReason = ASN::BACnetAbortReason::Other;

	m_applicationLayer.ABORT_indication( id, abortPdu.abortReason );

	m_applicationLayer.layerStack.networkLayer().UNITDATA_request(
		id.destination, abortPdu.apdu(), m_priority, false);

	setState( Idle );
}

void ApplicationLayerTsmServer::duplicateAckReceived()
{
	traceEvent("duplicateAckReceived");
	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() );
}

void ApplicationLayerTsmServer::newAckReceived(const BACnetSegmentAckPdu & segmentAckPdu)
{
	traceEvent("newAckReceived");

	m_initialSequenceNumber = segmentAckPdu.sequenceNumber + 1;
	m_actualWindowSize = clampTo( segmentAckPdu.actualWindowSize, WindowSizeMin, WindowSizeMax );
	m_segmentRetryCount = 0;

	BACnetComplexAckPdu complexAckPdu( id.invokeId, m_serviceChoice );
	fillWindow( complexAckPdu );

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() );
}

void ApplicationLayerTsmServer::finalAckReceived()
{
	traceEvent("finalAckReceived");
	stopTimer();
	setState( Idle );
}

void ApplicationLayerTsmServer::timeout()
{
	traceEvent("timeout");

	++m_segmentRetryCount;

	BACnetComplexAckPdu complexAckPdu( id.invokeId, m_serviceChoice );
	fillWindow( complexAckPdu );

	startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() );
}

void ApplicationLayerTsmServer::finalTimeout()
{
	traceEvent("finalTimeout");
	stopTimer();
	setState( Idle );
}

} }
