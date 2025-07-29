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
#include "BACnetIE/NetworkLayer.h"
#include "BACnetIE/EventNetworkIndication.h"
#include "BACnetIE/EventTimerRemoteNetwork.h"
#include "BACnetIE/EventDataLinkIndication.h"
#include "BACnetIE/EventRequestRemoteNetwork.h"
#include "BACnetIE/Npdu.h"
#include "BACnetIE/DataLinkLayer.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE
{


//-----------------------------------------------------------------------------
// class NetworkLayer

NetworkLayer::NetworkLayer(LayerStack & aLayerStack)
	: layerStack( aLayerStack )
{
	m_routingTable.setNetworkLayer( this );
}

NetworkLayer::~NetworkLayer()
{
}

void NetworkLayer::UNITDATA_request(
	const Address & destination,
	const std::string & apdu,
	Priority priority,
	bool expectingReply )
{
	// Spec 6.5.1
	if ( destination.isLocal() )
	{
		LoggerNetworkLayer(DEVIO_SCR_BLACK, "\n NetworkLayer(%s): UNITDATA_request for %s")
			% layerStack.id
			% destination;

		Npdu npdu( apdu );
		npdu.destinationPresent = false;
		npdu.sourcePresent = false;
		npdu.expectingReply = expectingReply;
		npdu.priority = priority;

		layerStack.dataLinkLayer().UNITDATA_request( destination.adr, npdu.npdu() );
	}
	else
	{
		if ( destination.net() == Address::broadcast )
		{
			LoggerNetworkLayer(DEVIO_SCR_BLACK, "\n NetworkLayer(%s): UNITDATA_request for %s")
				% layerStack.id
				% destination;

			Npdu npdu( apdu );
			npdu.destinationPresent = true;
			npdu.sourcePresent = false;
			npdu.expectingReply = expectingReply;
			npdu.priority = priority;
			npdu.destination = destination;

			layerStack.dataLinkLayer().UNITDATA_request(
				DataLinkLayer::broadcastAddress,
				npdu.npdu() );
		}
		else
		{
			PendingRequest pendingRequest(destination, apdu, priority, expectingReply);
			m_routingTable[ destination.net() ].tryToSendPendingRequest( pendingRequest );
		}
	}
}

void NetworkLayer::UNITDATA_indication(
	const Address & source,
	bool multicastOrBroadcast,
	const std::string & apdu,
	Priority priority,
	bool expectingReply )
{
	LoggerNetworkLayer(DEVIO_SCR_BLACK, "\n NetworkLayer(%s): UNITDATA_indication from %s")
		% layerStack.id
		% source;

	Interface::global().eventManager.pushEvent(
		new EventNetworkIndication(
			layerStack.id,
			source,
			multicastOrBroadcast,
			apdu,
			priority,
			expectingReply )
		);
}

void NetworkLayer::processEvent(const EventTimerRemoteNetwork & event)
{
	m_routingTable[ event.net ].processEvent( event );
}

void NetworkLayer::processEvent(const EventDataLinkIndication & event)
{
	// Spec 6.5.2
	Npdu npdu( PduIterator( event.npdu ) );

	if ( npdu.networkLayerMessage )
	{
		// Spec 6.5.2.2
		if ( npdu.destinationPresent && npdu.destination.net() != Address::broadcast )
		{
			// TODO: verifier si interpretNetworkLayerMessage
			routeNpdu( event, npdu );
		}
		else
		{
			interpretNetworkLayerMessage( event, npdu );
		}
	}
	else
	{
		// Spec 6.5.2.1
		if ( npdu.destinationPresent && npdu.destination.net() != Address::broadcast )
		{
			routeNpdu( event, npdu );
		}
		else
		{
			Address source;
			if ( npdu.sourcePresent )
			{
				source = npdu.source;
			}
			else
			{
				source.setNet( Address::local );
				source.adr = event.source;
			}

			bool multicastOrBroadcast = npdu.destinationPresent || event.multicastOrBroadcast;

			UNITDATA_indication( source, multicastOrBroadcast, npdu.apdu(), npdu.priority, npdu.expectingReply );
		}
	}
}

void NetworkLayer::processEvent(const EventRequestRemoteNetwork & event)
{
	m_routingTable[ event.net ].processEvent( event );
}

void NetworkLayer::routeNpdu(const EventDataLinkIndication & indicationEvent, const Npdu & npdu)
{
	LoggerNetworkLayer(DEVIO_SCR_RED, "\n Discarding bad routed NPDU");
}

void NetworkLayer::interpretNetworkLayerMessage(
	const EventDataLinkIndication & indicationEvent,
	const Npdu & npdu )
{
	switch ( npdu.messageType )
	{
		case Npdu::IAmRouterToNetwork:
		{
			NpduIAmRouterToNetwork iAmRouterToNetwork( npdu );

			for (	NpduIAmRouterToNetwork::Nets::const_iterator netIt = iAmRouterToNetwork.nets.begin();
					netIt != iAmRouterToNetwork.nets.end();
					++netIt )
			{
				m_routingTable[ *netIt ].processIAmRouterToNetwork( indicationEvent.source );
			}

			break;
		}

		case Npdu::ICouldBeRouterToNetwork:
		{
			NpduICouldBeRouterToNetwork iCouldBeRouterToNetwork( npdu );

			m_routingTable[ iCouldBeRouterToNetwork.net ].processICouldBeRouterToNetwork(
				indicationEvent.source,
				iCouldBeRouterToNetwork );

			break;
		}

		case Npdu::RejectMessageToNetwork:
		{
			NpduRejectMessageToNetwork rejectMessageToNetwork( npdu );

			switch ( rejectMessageToNetwork.rejectionReason )
			{
				case NpduRejectMessageToNetwork::NetworkNotFound:
				case NpduRejectMessageToNetwork::RouterBusy:
				{
					m_routingTable[ rejectMessageToNetwork.net ].processRejectMessageToNetwork(
						rejectMessageToNetwork );
					break;
				}
			}

			break;
		}

		case Npdu::RouterBusyToNetwork:
		{
			NpduRouterBusyToNetwork routerBusyToNetwork( npdu );

			if ( routerBusyToNetwork.nets.empty() )
			{
				for (	RoutingTable::iterator remoteNetworkIt = m_routingTable.begin();
						remoteNetworkIt != m_routingTable.end();
						++remoteNetworkIt )
				{
					if ( remoteNetworkIt->second.routerAddress() == indicationEvent.source )
					{
						remoteNetworkIt->second.processRouterBusyToNetwork();
					}
				}
			}
			else
			{
				for (	NpduRouterBusyToNetwork::Nets::const_iterator netIt = routerBusyToNetwork.nets.begin();
						netIt != routerBusyToNetwork.nets.end();
						++netIt )
				{
					m_routingTable[ *netIt ].processRouterBusyToNetwork();
				}
			}

			break;
		}

		case Npdu::RouterAvailableToNetwork:
		{
			NpduRouterAvailableToNetwork routerAvailableToNetwork( npdu );

			if ( routerAvailableToNetwork.nets.empty() )
			{
				for (	RoutingTable::iterator remoteNetworkIt = m_routingTable.begin();
						remoteNetworkIt != m_routingTable.end();
						++remoteNetworkIt )
				{
					if ( remoteNetworkIt->second.routerAddress() == indicationEvent.source )
					{
						remoteNetworkIt->second.processRouterAvailableToNetwork();
					}
				}
			}
			else
			{
				for (	NpduRouterAvailableToNetwork::Nets::const_iterator netIt = routerAvailableToNetwork.nets.begin();
						netIt != routerAvailableToNetwork.nets.end();
						++netIt )
				{
					m_routingTable[ *netIt ].processRouterAvailableToNetwork();
				}
			}

			break;
		}

		case Npdu::WhoIsRouterToNetwork:
		case Npdu::InitializeRoutingTable:
		case Npdu::InitializeRoutingTableAck:
		case Npdu::EstablishConnectionToNetwork:
		case Npdu::DisconnectConnectionToNetwork:
		{
			break;
		}

		default:
		{
			if ( !indicationEvent.multicastOrBroadcast )
			{
				LoggerNetworkLayer(DEVIO_SCR_RED, "\n NetworkLayer(%s): unknown network layer message type")
					% layerStack.id;

				NpduRejectMessageToNetwork rejectMessageToNetwork;
				rejectMessageToNetwork.rejectionReason = NpduRejectMessageToNetwork::UnknownNetworkLayerMessageType;
				rejectMessageToNetwork.net = 0;
				rejectMessageToNetwork.priority = npdu.priority;

				if ( npdu.sourcePresent )
				{
					rejectMessageToNetwork.destinationPresent = true;
					rejectMessageToNetwork.destination = npdu.source;
				}

				layerStack.dataLinkLayer().UNITDATA_request(
					indicationEvent.source,
					rejectMessageToNetwork.npdu() );
			}
		}
	}
}


//-----------------------------------------------------------------------------
// class PendingRequest
NetworkLayer::PendingRequest::PendingRequest(
	const Address & aDestination,
	const std::string & aApdu,
	Priority aPriority,
	bool aExpectingReply )
	: destination( aDestination )
	, apdu( aApdu )
	, priority( aPriority )
	, expectingReply( aExpectingReply )
{
}


//-----------------------------------------------------------------------------
// class PendingRequests
bool NetworkLayer::PendingRequests::empty() const
{
	return m_prioritizedPendingRequests.empty();
}

void NetworkLayer::PendingRequests::push(const PendingRequest & pendingRequest)
{
	m_prioritizedPendingRequests[ pendingRequest.priority ].push( pendingRequest );
}

NetworkLayer::PendingRequest NetworkLayer::PendingRequests::pull()
{
	PrioritizedPendingRequests::iterator pendingRequestsIt = m_prioritizedPendingRequests.begin();

	PendingRequest result = pendingRequestsIt->second.front();
	pendingRequestsIt->second.pop();

	if ( pendingRequestsIt->second.empty() )
	{
		m_prioritizedPendingRequests.erase( pendingRequestsIt );
	}

	return result;
}

void NetworkLayer::PendingRequests::clear()
{
	m_prioritizedPendingRequests.clear();
}


//-----------------------------------------------------------------------------
// class RemoteNetwork

NetworkLayer::RemoteNetwork::RemoteNetwork()
	: m_networkLayer( 0 )
	, m_state( Unknown )
	, m_timer( 0 )
{
}

NetworkLayer::RemoteNetwork::~RemoteNetwork()
{
	if ( m_timer )
	{
		delete m_timer;
		m_timer = 0;
	}
}

void NetworkLayer::RemoteNetwork::init(NetworkLayer * networkLayer, Address::Net net)
{
	m_networkLayer = networkLayer;
	m_net = net;
}

const std::string & NetworkLayer::RemoteNetwork::routerAddress() const
{
	return m_routerAddress;
}

void NetworkLayer::RemoteNetwork::tryToSendPendingRequest(const PendingRequest & pendingRequest)
{
	traceEvent("UNITDATA_request");

	switch ( m_state )
	{
		case Unknown:
		{
			if ( m_pendingRequests.empty() )
			{
				NpduWhoIsRouterToNetwork whoIsRouterToNetwork;
				whoIsRouterToNetwork.priority = pendingRequest.priority;
				whoIsRouterToNetwork.net = pendingRequest.destination.net();

				m_networkLayer->layerStack.dataLinkLayer().UNITDATA_request(
					DataLinkLayer::broadcastAddress,
					whoIsRouterToNetwork.npdu() );

				startTimer( Interface::global().serverDeviceObject.apduSegmentTimeout() );
			}

			m_pendingRequests.push( pendingRequest );

			break;
		}

		case Reachable:
		{
			if ( m_pendingRequests.empty() )
			{
				Npdu npdu( pendingRequest.apdu );
				npdu.destinationPresent = true;
				npdu.sourcePresent = false;
				npdu.expectingReply = pendingRequest.expectingReply;
				npdu.priority = pendingRequest.priority;
				npdu.destination = pendingRequest.destination;

				m_networkLayer->layerStack.dataLinkLayer().UNITDATA_request(
					m_routerAddress,
					npdu.npdu() );
			}
			else
			{
				m_pendingRequests.push( pendingRequest );
			}

			break;
		}

		case RemoteNetwork::Busy:
		{
			m_pendingRequests.push( pendingRequest );
			break;
		}
	}
}

void NetworkLayer::RemoteNetwork::processEvent(const EventTimerRemoteNetwork & event)
{
	if ( !m_timer || !event.isGeneratedBy( *m_timer ) ) return;

	delete m_timer;
	m_timer = 0;

	traceEvent("timeout");

	switch ( m_state )
	{
		case Unknown:
		{
			m_pendingRequests.clear();
			break;
		}

		case Busy:
		{
			setState( Reachable );
			sendPendingRequest();
			break;
		}
	}
}

void NetworkLayer::RemoteNetwork::processEvent(const EventRequestRemoteNetwork & event)
{
	if ( m_state == Reachable )
	{
		traceEvent("processPendingRequest");
		sendPendingRequest();
	}
}

void NetworkLayer::RemoteNetwork::processIAmRouterToNetwork(std::string routerAddress)
{
	traceEvent("processIAmRouterToNetwork");

	if ( m_routerAddress == routerAddress )
	{
		switch ( m_state )
		{
			case Reachable:
			case Busy:
				return;
		}
	}

	stopTimer();
	m_routerAddress = routerAddress;
	setState( Reachable );

	LoggerNetworkLayer(DEVIO_SCR_BLACK, "\n RemoteNetwork(%s, net=%d): routerAddress=%s")
		% m_networkLayer->layerStack.id
		% m_net
		% Address::adrToText( m_routerAddress );

	sendPendingRequest();
}

void NetworkLayer::RemoteNetwork::processICouldBeRouterToNetwork(
	std::string routerAddress,
	const NpduICouldBeRouterToNetwork & iCouldBeRouterToNetwork )
{
	traceEvent("processICouldBeRouterToNetwork");

	if ( m_state == Unknown )
	{
		m_routerAddress = routerAddress;
		setState( Unreachable );

		LoggerNetworkLayer(DEVIO_SCR_BLACK, "\n RemoteNetwork(%s, net=%d): routerAddress=%s")
			% m_networkLayer->layerStack.id
			% m_net
			% Address::adrToText( m_routerAddress );
	}
}

void NetworkLayer::RemoteNetwork::processRejectMessageToNetwork(
	const NpduRejectMessageToNetwork & rejectMessageToNetwork )
{
	traceEvent("processRejectMessageToNetwork");

	if ( m_state == Unknown ) return;

	switch ( rejectMessageToNetwork.rejectionReason )
	{
		case NpduRejectMessageToNetwork::NetworkNotFound:
		{
			stopTimer();
			m_pendingRequests.clear();
			setState( Unreachable );

			LoggerNetworkLayer(DEVIO_SCR_RED, "\n RemoteNetwork(%s, net=%d): not found")
				% m_networkLayer->layerStack.id
				% m_net;
			break;
		}

		case NpduRejectMessageToNetwork::RouterBusy:
		{
			setState( Busy );
			startTimer( Interface::global().routerBusyToNetworkTimeout() );
			break;
		}
	}
}

void NetworkLayer::RemoteNetwork::processRouterBusyToNetwork()
{
	traceEvent("processRouterBusyToNetwork");

	switch ( m_state )
	{
		case Reachable:
		case Busy:
		{
			setState( Busy );
			startTimer( Interface::global().routerBusyToNetworkTimeout() );
			break;
		}
	}
}

void NetworkLayer::RemoteNetwork::processRouterAvailableToNetwork()
{
	traceEvent("processRouterAvailableToNetwork");

	switch ( m_state )
	{
		case Busy:
		{
			stopTimer();
			setState( Reachable );
			sendPendingRequest();
			break;
		}
	}
}

void NetworkLayer::RemoteNetwork::sendPendingRequest()
{
	if ( m_pendingRequests.empty() ) return;

	PendingRequest pendingRequest = m_pendingRequests.pull();

	Npdu npdu( pendingRequest.apdu );
	npdu.destinationPresent = true;
	npdu.sourcePresent = false;
	npdu.expectingReply = pendingRequest.expectingReply;
	npdu.priority = pendingRequest.priority;
	npdu.destination = pendingRequest.destination;

	m_networkLayer->layerStack.dataLinkLayer().UNITDATA_request(
		m_routerAddress,
		npdu.npdu() );

	if ( !m_pendingRequests.empty() )
	{
		Interface::global().eventManager.pushEvent(
			new EventRequestRemoteNetwork( m_networkLayer->layerStack.id, m_net )
			);
	}
}

void NetworkLayer::RemoteNetwork::startTimer(unsigned long delay)
{
	LoggerNetworkLayer(DEVIO_SCR_BLACK, "\n Waiting %d ms in RemoteNetwork(%s, net=%d)")
		% delay
		% m_networkLayer->layerStack.id
		% m_net;

	if ( !m_timer )
	{
		m_timer = new DevIOTimer(this, &NetworkLayer::RemoteNetwork::timerTimeout);
	}

	m_timer->start(delay);
}

void NetworkLayer::RemoteNetwork::stopTimer()
{
	if ( m_timer )
	{
		delete m_timer;
		m_timer = 0;
	}
}

void NetworkLayer::RemoteNetwork::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerRemoteNetwork( m_networkLayer->layerStack.id, m_net, event )
		);
}

void NetworkLayer::RemoteNetwork::setState(State newState)
{
	if ( m_state != newState )
	{
		LoggerNetworkLayer(DEVIO_SCR_BLACK, "\n New state in RemoteNetwork(%s, net=%d): %s -> %s")
			% m_networkLayer->layerStack.id
			% m_net
			% stateToText(m_state)
			% stateToText(newState);

		m_state = newState;
	}
}

const char * NetworkLayer::RemoteNetwork::stateToText(State state)
{
	#define RETURN_STATE_AS_TEXT( state ) case state: return #state;

	switch (state)
	{
		FOR_EACH_REMOTE_NETWORK_STATE( RETURN_STATE_AS_TEXT )
		default: return "Unknown";
	}

	#undef RETURN_STATE_AS_TEXT
}

void NetworkLayer::RemoteNetwork::traceEvent(const char * eventName)
{
	LoggerNetworkLayer(DEVIO_SCR_BLACK, "\n RemoteNetwork(%s, net=%d): %s.%s")
		% m_networkLayer->layerStack.id
		% m_net
		% stateToText(m_state)
		% eventName;
}


//-----------------------------------------------------------------------------
// class RoutingTable

void NetworkLayer::RoutingTable::setNetworkLayer(NetworkLayer * networkLayer)
{
	m_networkLayer = networkLayer;
}

NetworkLayer::RemoteNetwork & NetworkLayer::RoutingTable::operator[](const Address::Net & net)
{
	NetworkLayer::RemoteNetwork & result = m_remoteNetworkMap[ net ];
	result.init( m_networkLayer, net );
	return result;
}

NetworkLayer::RoutingTable::iterator NetworkLayer::RoutingTable::begin()
{
	return m_remoteNetworkMap.begin();
}

NetworkLayer::RoutingTable::iterator NetworkLayer::RoutingTable::end()
{
	return m_remoteNetworkMap.end();
}

} }
