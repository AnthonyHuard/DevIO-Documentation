//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/EventTimerChannelSC.h"
#include "BACnetIE/ChannelSC.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {
// EventTimerChannelSC
EventTimerChannelSC::EventTimerChannelSC(const DevIOTimerEvent & timerEvent, const std::string& urlEndpoint)
	: DevIOTimerEvent( timerEvent )
	, m_urlEndpoint(urlEndpoint)
	
{
}

void EventTimerChannelSC::process()
{
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n Processing EventTimerChannelSC - urlEndpoint-%s")
		% m_urlEndpoint;
}

// EventTimerWebsocketClient
EventTimerWebsocketClient::EventTimerWebsocketClient(const DevIOTimerEvent& timerEvent, HTTP_CONNECTION_ID& connectionId)
	: DevIOTimerEvent(timerEvent)
	, m_connectionId(connectionId)

{
}

void EventTimerWebsocketClient::process()
{
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n Processing EventTimerWebsocketClient - ConnectionId-%llu")
		% m_connectionId;

	WebsocketClientAutoErasePtr websocketClient = WebSocketDirectConnect::global().websocketClients.findWebsocketClient(m_connectionId);
	if (!websocketClient)
	{
		LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n EventTimerWebsocketClient - ConnectionId-%llu: Websocket session already closed")
			% m_connectionId;
		return;
	}

	websocketClient->closedWebsocketSession();
}

// EventCloseWebsocketClient
EventCloseWebsocketClient::EventCloseWebsocketClient(HTTP_CONNECTION_ID& connectionId)
	: m_connectionId(connectionId)

{
}

void EventCloseWebsocketClient::process()
{
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n Processing EventCloseWebsocketClient - ConnectionId-%llu")
		% m_connectionId;

	WebsocketClientAutoErasePtr websocketClient = WebSocketDirectConnect::global().websocketClients.findWebsocketClient(m_connectionId);
	if (!websocketClient)
	{
		LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n EventCloseWebsocketClient - ConnectionId-%llu: Websocket session already closed")
			% m_connectionId;
		return;
	}

	websocketClient->closedWebsocketSession();
}

} }
