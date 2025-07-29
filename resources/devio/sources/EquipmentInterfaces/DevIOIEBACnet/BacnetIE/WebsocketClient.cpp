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

#include "BACnetIE/Interface.h"
#include "BACnetIE/ScPdu.h"
#include "BACnetIE/Logger.h"
#include "BACnetIE/Address.h"
#include "BACnetIE/EventChannelSC.h"

#include <string>
#include <iostream>
#include <sstream>
#include <boost/lexical_cast.hpp>
#include <intsafe.h>

namespace DevIO {namespace BACnetIE {

//-----------------------------------------------------------------------------
// class WebsocketClient
//-----------------------------------------------------------------------------
WebsocketClient::WebsocketClient(HANDLE requestQueueHandle, WebsocketClientRequest& request)
    : id(request)
    , m_requestQueueHandle(requestQueueHandle)
    , m_webSocketHandle(NULL)
    , m_connecting(false)
    , m_open(false)
    , m_closed(false)
    , m_timer(0)
{
    WebSocketCreateServerHandle(NULL, 0, &m_webSocketHandle);
}

WebsocketClient::~WebsocketClient()
{
    stopTimer();

    if (m_requestQueueHandle != NULL)
    {
        HttpCancelHttpRequest(m_requestQueueHandle, id.m_request->RequestId, NULL);
        m_requestQueueHandle = NULL;
    }

    // WebSocketAbortHandle aborts a WEB_SOCKET_HANDLE session handle and all calls to WebSocketSend or WebSocketReceive return an error when called with an aborted handle
    if (m_webSocketHandle != NULL)
    {
        WebSocketAbortHandle(m_webSocketHandle);
        m_webSocketHandle = NULL;
    }

    LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n Incoming connection(ConnectionId-%llu/%s): ~WebsocketClient")
        % id.m_request->ConnectionId
        % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac));
}

HRESULT WebsocketClient::webSocketHandshake(PWEB_SOCKET_HTTP_HEADER clientHeaders, ULONG clientHeaderCount, PWEB_SOCKET_HTTP_HEADER& serverAdditionalHeaders, ULONG& serverAdditionalHeaderCount)
{
    // Start a server side of the handshake. Production applications must parse the incoming
    // HTTP request and pass all headers to the function. The function will return
    // headers that must be added to the outgoing HTTP response.
    HRESULT hr = WebSocketBeginServerHandshake(
        m_webSocketHandle,
        NULL,
        NULL,
        0,
        clientHeaders,
        clientHeaderCount,
        &serverAdditionalHeaders,
        &serverAdditionalHeaderCount);
    if (FAILED(hr))
    {
        LoggerDataLinkLayer(DEVIO_SCR_RED, "\n Incoming connection(ConnectionId-%llu): WebSocketBeginServerHandshake failed")
            % id.m_request->ConnectionId;
    }

    return hr;
}

void WebsocketClient::setConnecting(bool connecting)
{
    startTimer(25000);
    m_connecting = true;

    boost::shared_ptr<DevIO::kit::Thread> thread(new DevIO::kit::Thread);
    thread->start(this, &WebsocketClient::httpReceiveEntityBodyProcessing);
    m_threadPool.push_back(thread);

    thread.reset(new DevIO::kit::Thread);
    thread->start(this, &WebsocketClient::websocketReceiveProcessing);
    m_threadPool.push_back(thread);
}

void WebsocketClient::setOpen(bool open)
{
    stopTimer();
    m_open = true;
}

void WebsocketClient::closedWebsocketSession()
{
    m_closed = true;
    LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n Incoming connection(ConnectionId-%llu): Close websocket session")
        % id.m_request->ConnectionId;

    if (m_requestQueueHandle != NULL)
    {
        HttpCancelHttpRequest(m_requestQueueHandle, id.m_request->RequestId, NULL);
        m_requestQueueHandle = NULL;
    }

    if (m_webSocketHandle != NULL)
    {
         // WebSocketAbortHandle aborts a WEB_SOCKET_HANDLE session handle and all calls to WebSocketSend or WebSocketReceive return an error when called with an aborted handle
        WebSocketAbortHandle(m_webSocketHandle);
    }

    for (ThreadPool::iterator ii = m_threadPool.begin(); ii != m_threadPool.end(); ++ii)
        (*ii)->wait();

    // Before deletes a session handle, it must ensure that all operations have been processed. 
    // Use WebSocketAbortHandle to abort any queued operations before calling WebSocketDeleteHandle.
    if (m_webSocketHandle != NULL)
    {
        WebSocketDeleteHandle(m_webSocketHandle);
        m_webSocketHandle = NULL;
    }

    LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n Incoming connection(ConnectionId-%llu): Websocket session closed with success")
        % id.m_request->ConnectionId;
}

bool WebsocketClient::isClosed() const
{
    return m_closed || (!m_connecting && !m_open);
}

DWORD WebsocketClient::httpReceiveEntityBodyProcessing(LPVOID unused)
{
    ULONG statusCode = ERROR_SUCCESS;
    ULONG bytesReturned = 0;
    ULONG bufferLength = Interface::global().maxBvlcLength();
    std::unique_ptr<BYTE> pbuffer(new BYTE[bufferLength]);

    // An asynchronous call immediately returns ERROR_IO_PENDING, 
    // and the calling application then uses GetOverlappedResult or I/O completion ports to determine when the operation is completed
    do
    {
        // Receives additional entity body data for a specified HTTP request.
        statusCode = HttpReceiveRequestEntityBody(
            requestQueueHandle(),
            id.m_request->RequestId,
            0,
            pbuffer.get(),
            bufferLength,
            &bytesReturned,
            NULL);

        if (statusCode == ERROR_MORE_DATA)
        {
            // The buffer was not big enough to fit the headers, we need
            // to read the RequestId returned, allocate a new buffer of the required size
            bufferLength = bytesReturned;
            pbuffer.reset(new BYTE[bufferLength]);
            continue;
        }

        // ERROR_HANDLE_EOF
        // The specified entity body has already been completely retrieved; in this case, the value pointed to by pBytesReceived is not meaningful, and pBuffer should not be examined.
        if ((statusCode == ERROR_SUCCESS || statusCode == ERROR_HANDLE_EOF) && bytesReturned != 0)
        {
            ScopedLock sl(m_lock);
            transport.writeData(pbuffer.get(), bytesReturned);
        }

        if (bufferLength == Interface::global().maxBvlcLength())
            continue;

        bufferLength = Interface::global().maxBvlcLength();
        pbuffer.reset(new BYTE[bufferLength]);
    } while (!m_closed);

    return S_OK;
}

//
// Connect-Request 
//
void WebsocketClient::connectRequest(std::vector<unsigned char> pdu)
{
    int offset = 0;
    // The VMAC address of the requesting node
    std::vector<unsigned char> vmac(pdu.begin(), pdu.begin() + 6); 
    m_vmac = vmac;  offset += 6;
    // The device UUID of the requesting node
    std::vector<unsigned char> uuid(pdu.begin() + offset, pdu.begin() + 22); offset += 16;
    unsigned short maxBvlc = pdu[offset] << 8 | pdu[offset + 1]; offset += 2;
    unsigned short maxNpdu = pdu[offset] << 8 | pdu[offset + 1]; offset += 2;
}
//
// Connect-Accept 
//
void WebsocketClient::connectionAccept(unsigned short messageId)
{
    std::vector<BYTE> pdu;
    pdu.push_back(static_cast<unsigned char>(ScPdu::ConnectAccept & 0xFF));
    // Bit 1: Destination Options
    // The header options in this list are addressed,
    // to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
    pdu.push_back(static_cast<unsigned char>(0x02 & 0xFF));

    pdu.push_back(static_cast<unsigned char>((messageId >> 8) & 0xFF));
    pdu.push_back(static_cast<unsigned char>(messageId & 0xFF));

    // Header Marker 1-octet 'Last Option' = 0 or 1 (Bit 7), 'Must Understand' = 0 (Bit 6), 
    //'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
    pdu.push_back(static_cast<unsigned char>(0x00 & 0xFF));
    // For direct connections : the VMAC of the accepting node.
    // For hub connections : the VMAC of the node in the network port that contains the hub function.
    pdu.insert(pdu.end(), WebSocketDirectConnect::global().vmac().begin(), WebSocketDirectConnect::global().vmac().end());
    // For direct connections : the device UUID of the accepting node.
    // For hub connections : the UUID of the device that contains the network port that contains the hub function.
    pdu.insert(pdu.end(), WebSocketDirectConnect::global().uuid().begin(), WebSocketDirectConnect::global().uuid().end());
    // The maximum BVLC message size
    pdu.push_back(static_cast<unsigned char>((WebSocketDirectConnect::global().maxBvlcLength() >> 8) & 0xFF));
    pdu.push_back(static_cast<unsigned char>((WebSocketDirectConnect::global().maxBvlcLength()) & 0xFF));
    // The maximum NPDU message size
    pdu.push_back(static_cast<unsigned char>((WebSocketDirectConnect::global().maxNpduLength() >> 8) & 0xFF));
    pdu.push_back(static_cast<unsigned char>(WebSocketDirectConnect::global().maxNpduLength() & 0xFF));

    LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n Incoming connection(ConnectionId-%llu/%s): Sending connection accept\n Message ID %d\n%s")
        % id.m_request->ConnectionId
        % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
        % messageId
        % DevIO::kit::dump(pdu, "   ");

    WEB_SOCKET_BUFFER buffer;
    buffer.Data.pbBuffer = &pdu[0];
    buffer.Data.ulBufferLength = (ULONG)pdu.size();
    HRESULT hr = webSocketSenBuffer(buffer);
    if (hr != S_OK)
        return;

    setOpen(true);
}
//
// Heartbeat Request
// Sent to the connection peer node to probe that the connection and connection peer node is still alive
// 
void WebsocketClient::heartbeatAck(unsigned short messageId)
{
    std::vector<BYTE> pdu;
    unsigned short function = ScPdu::HeartbeatACK;
    pdu.push_back(static_cast<unsigned char>(function & 0xFF));
    // Bit 1: Destination Options
    // The header options in this list are addressed,
    // to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
    pdu.push_back(static_cast<unsigned char>(0x02 & 0xFF));

    pdu.push_back((messageId >> 8) & 0xFF);
    pdu.push_back((messageId++) & 0xFF);

    // Originating Virtual Address (is always from connection peer node)
    // Destination Virtual Address (is always for connection peer node)

    // Header Marker 1-octet 'Last Option' = 0 or 1 (Bit 7), 'Must Understand' = 0 (Bit 6), 
    //'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
    pdu.push_back(static_cast<unsigned char>(0x01 & 0xFF));

    LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n Incoming connection(ConnectionId-%llu/%s): Sending HeartbeatACK\n Message ID %d\n%s")
        % id.m_request->ConnectionId
        % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
        % messageId
        % DevIO::kit::dump(pdu, "   ");

    WEB_SOCKET_BUFFER buffer;
    buffer.Data.pbBuffer = &pdu[0];
    buffer.Data.ulBufferLength = (ULONG)pdu.size();
    webSocketSenBuffer(buffer);
}
//
// Disconnect-Accept 
//
void WebsocketClient::disconnectionACK(unsigned short messageId)
{
    std::vector<BYTE> pdu;
    pdu.push_back(static_cast<unsigned char>(ScPdu::DisconnectACK & 0xFF));
    // Bit 1: Destination Options
    // The header options in this list are addressed,
    // to the destination node or nodes addressed by the 'Destination VMAC Address' parameter.
    pdu.push_back(static_cast<unsigned char>(0x02 & 0xFF));

    pdu.push_back(static_cast<unsigned char>((messageId >> 8) & 0xFF));
    pdu.push_back(static_cast<unsigned char>(messageId & 0xFF));

    // Originating Virtual Address (is always from connection peer node)
    // Destination Virtual Address (is always for connection peer node)

    // Header Marker 1-octet 'Last Option' = 0 or 1 (Bit 7), 'Must Understand' = 0 (Bit 6), 
    //'Header Data Flag' = 0 (Bit 5), 'Header Option Type' = 1 (Secure Path - Bits 4..0)
    pdu.push_back(static_cast<unsigned char>(0x01 & 0xFF));

    LoggerDataLinkLayer(DEVIO_SCR_GREEN, "\n Incoming connection(ConnectionId-%llu/%s): disconnectionACK\n Message ID %d\n%s")
        % id.m_request->ConnectionId
        % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
        % messageId
        % DevIO::kit::dump(pdu, "   ");

    WEB_SOCKET_BUFFER buffer;
    buffer.Data.pbBuffer = &pdu[0];
    buffer.Data.ulBufferLength = (ULONG)pdu.size();
    webSocketSenBuffer(buffer);
}
//
// Received messages from bacnetSC/Node
//
HRESULT WebsocketClient::webSocketReceivedBuffer(WEB_SOCKET_BUFFER buffer,
    WEB_SOCKET_BUFFER_TYPE bufferType)
{
    // WebSocketMessageType : Text , Binary , Close.
    if (bufferType == WEB_SOCKET_CLOSE_BUFFER_TYPE)
    {
        HTTP_DATA_CHUNK chunkEnd = {};
        chunkEnd.DataChunkType = HttpDataChunkFromMemory;
        chunkEnd.FromMemory.pBuffer = buffer.CloseStatus.pbReason;
        chunkEnd.FromMemory.BufferLength = buffer.CloseStatus.ulReasonLength;

        ULONG statusCode = HttpSendResponseEntityBody(
            m_requestQueueHandle,
            id.m_request->RequestId,
            HTTP_SEND_RESPONSE_FLAG_DISCONNECT,
            1,
            &chunkEnd,
            NULL,
            NULL,
            0,
            NULL,
            NULL);
        if (statusCode != S_OK)
            return S_FALSE;

        // WebSocket close message received from remote endpoint
        Interface::global().eventManager.pushEvent(
            new EventCloseWebsocketClient(id.m_request->ConnectionId)
        );
    }

    if (bufferType != WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE)
        return S_FALSE;

    std::string data(reinterpret_cast<const char*>(buffer.Data.pbBuffer), buffer.Data.ulBufferLength);
    if (data.length() < 4) // 4-octets in Header of BVLC Message
    {
        // Ignorer les packets non BACnet.
        LoggerDataLinkLayer(DEVIO_SCR_RED, "\n Incoming connection(ConnectionId-%llu/%s): non BACnet packet ignored\n%s")
            % id.m_request->ConnectionId
            % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
            % DevIO::kit::dump(data, "   ");
        return S_FALSE;
    }

    ScPduIterator pduIt(data);
    ScPdu scPdu(pduIt);

    std::string pdu = scPdu.sPdu();
    if (scPdu.bvlcFunction == ScPdu::BvlcResult)
    {
        // The BVLC function failed
        // ERR_CODE_MESSAGE_INCOMPLETE - 147
        // ERR_CODE_HEADER_ENCODING_ERROR - 145
        // ERR_CODE_BVLC_FUNCTION_UNKNOWN - 143
        bool ack = false;
        std::string result = ScPdu::decodeResult(scPdu.pdu(), ack);
        LoggerDataLinkLayer(ack ? DEVIO_SCR_YELLOW : DEVIO_SCR_RED, "\n Incoming connection(ConnectionId-%llu/%s): BvlcResult\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n %s\n%s")
            % id.m_request->ConnectionId
            % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
            % scPdu.messageId // The message identifier of the message for which this message is the result.
            % scPdu.headerOptionType // Header Option Type
            % scPdu.mustUnderstand // mus tUnderstand
            % result
            % DevIO::kit::dump(pdu, "   ");
        return S_OK;
    }

    // Execute : Connect-Request and Initiate : Connect-Accept
    if (scPdu.bvlcFunction == ScPdu::ConnectRequest)
    {
        // Originating Virtual Address : 0 - octets Absent, is always from connection peer node
        // Destination Virtual Address : 0 - octets Absent, is always for connection peer node
        connectRequest(scPdu.pdu());
        LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n Incoming connection(ConnectionId-%llu/%s): Connect-Request\n Message ID %d\nHeader Option Type %d\n Header Must Understand %d\n%s")
            % id.m_request->ConnectionId
            % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
            % scPdu.messageId // The message identifier
            % scPdu.headerOptionType // Header Option Type
            % scPdu.mustUnderstand // mus tUnderstand
            % DevIO::kit::dump(pdu, "   ");
        // Sent to the connection requesting peer node to confirm acceptance of the connection 
        connectionAccept(scPdu.messageId);
        // Create Or Find Websocket Client
        return S_OK;
    }

    // Initiate and Execute : EncapsulatedNPDU
    if (scPdu.bvlcFunction == ScPdu::EncapsulatedNPDU)
    {
        LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n Incoming connection(ConnectionId-%llu/%s): EncapsulatedNPDU\n Destination VMAC %s\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n%s")
            % id.m_request->ConnectionId
            % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
            % Address::adrToText(scPdu.destinationVirtualAddress)
            % scPdu.messageId // The message identifier
            % scPdu.headerOptionType // Header Option Type
            % scPdu.mustUnderstand // mus tUnderstand
            % DevIO::kit::dump(pdu, "   ");

        LayerStackId layerStackId("", Interface::global().directConnectBindURI());
        bool multicastOrBroadcast = false;
        Interface::global().eventManager.pushEvent(
            new EventChannelSC(
                layerStackId,
                scPdu.destinationVirtualAddress.empty() ? WebSocketDirectConnect::global().vmac() : scPdu.destinationVirtualAddress,
                pdu,
                multicastOrBroadcast));
        return S_OK;
    }

    // Initiate and Execute : DisconnectRequest - DisconnectACK
    if (scPdu.bvlcFunction == ScPdu::DisconnectRequest)
    {
        LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n Incoming connection(ConnectionId-%llu/%s): DisconnectRequest\n Message ID %d\nHeader Option Type %d\n Header Must Understand %d\n%s")
            % id.m_request->ConnectionId
            % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
            % scPdu.messageId // The message identifier
            % scPdu.headerOptionType // Header Option Type
            % scPdu.mustUnderstand // mus tUnderstand
            % DevIO::kit::dump(pdu, "   ");
        // Sent to the connection requesting peer node to acknowledge receipt of the request
        disconnectionACK(scPdu.messageId);
        return S_OK;
    }
    // Disconnect-ACK  ( is sent to the connection peer node to confirm the disconnection)
    if (scPdu.bvlcFunction == ScPdu::DisconnectACK)
    {
        // Originating Virtual Address (Absent, is always from connection peer node)
        // Destination Virtual Address (Absent, is always for connection peer node)
        LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n Incoming connection(ConnectionId-%llu/%s): DisconnectACK\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n%s")
            % id.m_request->ConnectionId
            % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
            % scPdu.messageId // The message identifier
            % scPdu.headerOptionType // Header Option Type
            % scPdu.mustUnderstand // mus tUnderstand
            % DevIO::kit::dump(pdu, "   ");
        return S_OK;
    }

    // Execute : HeartbeatRequest
    // Initiate: HeartbeatACK
    if (scPdu.bvlcFunction == ScPdu::HeartbeatRequest)
    {
        LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n Incoming connection(ConnectionId-%llu/%s): HeartbeatRequest\n Message ID %d\n Header Option Type %d\n Header Must Understand %d\n%s")
            % id.m_request->ConnectionId
            % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
            % scPdu.messageId // The message identifier
            % scPdu.headerOptionType // Header Option Type
            % scPdu.mustUnderstand // mus tUnderstand
            % DevIO::kit::dump(pdu, "   ");
        // Sent to the connection requesting peer node to acknowledge receipt of the request
        heartbeatAck(scPdu.messageId);
        return S_OK;
    }

    // Initiate and Execute : Advertisement - AdvertisementSolicitation
    if (scPdu.bvlcFunction == ScPdu::Advertisement)
    {
        LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n Incoming connection(ConnectionId-%llu/%s): Advertisement\n%s")
            % id.m_request->ConnectionId
            % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
            % DevIO::kit::dump(pdu, "   ");
        return S_OK;
    }
    if (scPdu.bvlcFunction == ScPdu::AdvertisementSolicitation)
    {
        LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n Incoming connection(ConnectionId-%llu/%s): AdvertisementSolicitation\n%s")
            % id.m_request->ConnectionId
            % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
            % DevIO::kit::dump(pdu, "   ");
        return S_OK;
    }
    if (scPdu.bvlcFunction == ScPdu::ProprietaryMessage)
    {
        LoggerDataLinkLayer(DEVIO_SCR_YELLOW, "\n Incoming connection(ConnectionId-%llu/%s): ProprietaryMessage\n%s")
            % id.m_request->ConnectionId
            % (m_vmac.empty() ? std::string("") : Address::adrToText(m_vmac))
            % DevIO::kit::dump(pdu, "   ");
        return S_OK;
    }

    return S_OK;
}

DWORD WebsocketClient::websocketReceiveProcessing(LPVOID unused)
{
    HRESULT hr = S_OK;
    do
    {
        bool completed = false;
        // adds a receive operation to the operation queue
        hr = WebSocketReceive(m_webSocketHandle, NULL, NULL);
        if (FAILED(hr))
            return hr;

        do
        {
            WEB_SOCKET_BUFFER_TYPE bufferType;
            PVOID actionContext;
            WEB_SOCKET_ACTION action;

            // Initialize variables that change with every loop revolution.
            WEB_SOCKET_BUFFER pDataBuffers[2] = { 0 };
            ULONG dataBufferCount = ARRAYSIZE(pDataBuffers);
            ULONG bytesTransferred = 0;

            // Get an action to process.
            hr = WebSocketGetAction(
                m_webSocketHandle,
                WEB_SOCKET_RECEIVE_ACTION_QUEUE,
                pDataBuffers,
                &dataBufferCount,
                &action,
                &bufferType,
                NULL,
                &actionContext);
            if (FAILED(hr))
            {
                // If we cannot get an action, abort the handle but continue processing until all operations are completed.
                WebSocketAbortHandle(m_webSocketHandle);
            }

            switch (action)
            {
            case WEB_SOCKET_NO_ACTION:
            {
                // In general, WebSocketGetAction will return
                // NO_ACTION if there is no work item available to process at the current moment
                completed = true;

            }
            break;
            case WEB_SOCKET_RECEIVE_FROM_NETWORK_ACTION:
            {
                ULONG i = 0;
                for (i = 0; i < dataBufferCount; i++)
                {
                    ScopedLock sl(m_lock);
                    hr = transport.readData(pDataBuffers[i].Data.pbBuffer,
                        pDataBuffers[i].Data.ulBufferLength,
                        bytesTransferred);
                    if (FAILED(hr))
                        break;

                    // Exit the loop if there were not enough data to fill this buffer.
                    if (pDataBuffers[i].Data.ulBufferLength > bytesTransferred)
                        break;
                }
            }
            break;
            case WEB_SOCKET_INDICATE_RECEIVE_COMPLETE_ACTION:
            {
                if (dataBufferCount != 1)
                {
                    hr = E_FAIL;
                    break;
                }

                webSocketReceivedBuffer(pDataBuffers[0], bufferType);
                if (bufferType == WEB_SOCKET_CLOSE_BUFFER_TYPE)
                {
                    hr = E_ABORT;
                    goto quit;
                }
            }
            break;
            default:
            {
                hr = E_FAIL;
                goto quit;
            }
            }

            if (FAILED(hr))
            {
                // If we failed at some point processing actions, abort the handle but continue processing
                // until all operations are completed.
                WebSocketAbortHandle(m_webSocketHandle);
            }

            // Complete the action. If application performs asynchronous operation, the action has to be
            // completed after the async operation has finished. The 'actionContext' then has to be preserved,
            // so the operation can complete properly.
            WebSocketCompleteAction(m_webSocketHandle, actionContext, bytesTransferred);

            Sleep(45);
        } while (!completed);

    } while (!m_closed);
quit:
    return hr;
}
HRESULT WebsocketClient::webSocketSenBuffer(WEB_SOCKET_BUFFER buffer)
{
    HRESULT hr = S_OK;
    hr = WebSocketSend(m_webSocketHandle, WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE, &buffer, NULL);
    if (FAILED(hr))
        return hr;

    ULONG dataBufferCount;
    ULONG bytesTransferred;
    WEB_SOCKET_BUFFER_TYPE bufferType;
    WEB_SOCKET_ACTION action;
    PVOID actionContext;

    bool completed = false;
    while (!completed)
    {
        // Initialize variables that change with every loop revolution.
        WEB_SOCKET_BUFFER buffers[2] = { 0 };
        dataBufferCount = ARRAYSIZE(buffers);
        bytesTransferred = 0;

        // Get an action to process.
        hr = WebSocketGetAction(
            m_webSocketHandle,
            WEB_SOCKET_SEND_ACTION_QUEUE,
            buffers,
            &dataBufferCount,
            &action,
            &bufferType,
            NULL,
            &actionContext);
        if (FAILED(hr))
        {
            // If we cannot get an action, abort the handle but continue processing until all operations are completed.
            WebSocketAbortHandle(m_webSocketHandle);
        }

        switch (action)
        {
        case WEB_SOCKET_NO_ACTION:
            completed = true;
            break;
        case WEB_SOCKET_SEND_TO_NETWORK_ACTION:
        {
            if (dataBufferCount == 0)
                break;

            if (dataBufferCount == 2)
            {
                for (ULONG i = 0; i < dataBufferCount; i++)
                {
                    bytesTransferred += buffers[i].Data.ulBufferLength;

                    HTTP_DATA_CHUNK chunkEnd = {};
                    chunkEnd.DataChunkType = HttpDataChunkFromMemory;
                    chunkEnd.FromMemory.pBuffer = buffers[i].Data.pbBuffer;
                    chunkEnd.FromMemory.BufferLength = buffers[i].Data.ulBufferLength;

                    UINT flags = HTTP_SEND_RESPONSE_FLAG_BUFFER_DATA | HTTP_SEND_RESPONSE_FLAG_MORE_DATA;
                    ULONG statusCode =
                        HttpSendResponseEntityBody(
                            m_requestQueueHandle,
                            id.m_request->RequestId,
                            flags,
                            1,
                            &chunkEnd,
                            0,
                            NULL,
                            0,
                            NULL,
                            NULL);
                    if (statusCode != ERROR_SUCCESS)
                    {

                    }
                }
            }
        }
        break;
        case WEB_SOCKET_INDICATE_SEND_COMPLETE_ACTION:
            break;
        default:
            hr = E_FAIL;
            goto quit;
        }

        if (FAILED(hr))
        {
            // If we failed at some point processing actions, abort the handle but continue processing
            // until all operations are completed.
            WebSocketAbortHandle(m_webSocketHandle);
        }

        // Complete the action. If application performs asynchronous operation, the action has to be
        // completed after the async operation has finished. The 'actionContext' then has to be preserved
        // so the operation can complete properly.
        WebSocketCompleteAction(m_webSocketHandle, actionContext, bytesTransferred);
    }
quit:
    return hr;
}

void WebsocketClient::startTimer(unsigned long delay)
{
    LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n Incoming connection(ConnectionId-%llu): Waiting %d ms")
        % id.m_request->ConnectionId
        % delay;

    if (!m_timer)
        m_timer = new DevIOTimer(this, &WebsocketClient::timerTimeout);

    m_timer->start(delay);
}

void WebsocketClient::stopTimer()
{
    if (m_timer)
    {
        delete m_timer;
        m_timer = 0;
    }
}

void WebsocketClient::timerTimeout(const DevIOTimerEvent& event)
{
    Interface::global().eventManager.pushEvent(
        new EventTimerWebsocketClient(event, id.m_request->ConnectionId)
    );
}

//-----------------------------------------------------------------------------
// class WebsocketClientRequest
//-----------------------------------------------------------------------------

WebsocketClientRequest::WebsocketClientRequest(PHTTP_REQUEST& request)
    : m_request(request)
{
}

}}
