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
#pragma warning( disable : 4227 4251 4275 4786 4503 )
#endif

#include "BACnetSCHub/WebSocketServer.h"
#include <DevIOKitThreads.h>
#include <ServError.h>
#include <boost/regex.hpp>
#include "rpcdce.h"

namespace DevIO { namespace BACnetSCHub {
//
// Macros.
//
#define INITIALIZE_HTTP_RESPONSE( resp, status, reason )    \
    do                                                      \
    {                                                       \
        RtlZeroMemory( (resp), sizeof(*(resp)) );           \
        (resp)->StatusCode = (status);                      \
        (resp)->pReason = (reason);                         \
        (resp)->ReasonLength = (USHORT) strlen(reason);     \
    } while (FALSE)

#define ADD_UNKNOWN_HEADER(Headers, UnknownHeaders)                  \
    do                                                               \
    {                                                                \
        (Headers).pUnknownHeaders =                                  \
                                             (UnknownHeaders.data());\
        (Headers).UnknownHeaderCount =                               \
            (USHORT)(UnknownHeaders.size());                         \
    } while(FALSE)                                                   \

#define ADD_KNOWN_HEADER(Headers, HeaderId, RawValue, ulValueLength) \
    do                                                               \
    {                                                                \
        (Headers).KnownHeaders[(HeaderId)].pRawValue =               \
                                                          (RawValue);\
        (Headers).KnownHeaders[(HeaderId)].RawValueLength =          \
            (USHORT) ulValueLength;                                  \
    } while(FALSE)                                                   \

#define ALLOC_MEM(cb) HeapAlloc(GetProcessHeap(), 0, (cb))
#define FREE_MEM(ptr) HeapFree(GetProcessHeap(), 0, (ptr))

//-----------------------------------------------------------------------------
// class WebSocketServer
//-----------------------------------------------------------------------------
PCSTR WebSocketServer::szVersion = "V1.0";

DevIOParameterDescription WebSocketServer::m_parametersDescription[] =
{
    // Paramètres de la ligne de commande
    { ParamURI,		    "-URI",	        "" },
    { ParamUUID,		"-UUID",	    "b7a15e4b-aa18-4a40-938e-cb6a22a079bd" },

    // Dernier paramètre
    { ParamLast }  
};

WebSocketServer* WebSocketServer::pHttpListener = 0;

WebSocketServer::WebSocketServer()
    : parameters(sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription)
    , m_hReqQueue(NULL)
    , m_stopWebsocketProcessing(false)
    , m_maxBvlcLength(2000)
    , m_maxNpduLength(2000)
{
}

WebSocketServer::~WebSocketServer()
{

}

void replaceAll(std::string& str, const std::string& from, const std::string& to)
{
    if (from.empty())
        return;
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != std::string::npos)
    {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
}

void WebSocketServer::getDeviceAddress()
{
    UUID uuid;
    // creation of UUIDs using the MAC address of a machine's Ethernet card.
    // shall be persistently stored across device restarts, and shall not change over the entire lifetime of a device.
    RPC_STATUS status = UuidCreateSequential(&uuid);
    // status == RPC_S_UUID_LOCAL_ONLY
    // the originating computer does not have an ethernet/token ring (IEEE 802.x) address.
    for (int i = 2; i < 8; i++)
        m_vmac += uuid.Data4[i] & 0xFF;
}

void WebSocketServer::mainServiceThread(int& argc, char** argv)
{
    //Sleep(30000);
    if (!parameters[ParamURI].in(argc, argv).getValue(m_uri))
        return;

    std::string sUUID;
    parameters[ParamUUID].in(argc, argv).getValue(sUUID);
    for (unsigned int i = 0; i < sUUID.length(); i += 2)
    {
        std::string byUUID = sUUID.substr(i, 2);

        unsigned short uuid;
        std::istringstream iss(byUUID);
        iss >> std::hex >> uuid;
        m_uuid += static_cast<unsigned char>(uuid & 0xFF);
    }

    pHttpListener = this;
    try
    {   
        if (WebSocketInitHttpListener() != NO_ERROR)
            throw InitError();
       
        NtService::service().state(NtService::Running);
        getDeviceAddress();
       
        websocketProcessing();
      
    }
    catch (InitError&)
    {
        Beep(1000, 1000);
        Sleep(5000);
    }
    catch (ServNT::Error&)
    {
    }
}

void WebSocketServer::signalMainServiceThread(NtService::SignalReason signalReason)
{
    switch (signalReason)
    {
        case NtService::Interrupt:
        case NtService::Stop:
        {
            // Indique au serveur de stopper:
            NtService::service().state(NtService::StopPending);
            {
                DevIOScopedLock lock(m_mutex);
                m_stopWebsocketProcessing = true;
                if (m_hReqQueue)
                {
                    HttpCancelHttpRequest(m_hReqQueue, m_currentRequestId, NULL);
                }       
            }

            break;
        }
    }
}

DWORD WebSocketServer::sendHttpResponse(HANDLE requestQueueHandle, PHTTP_REQUEST pRequest,
    USHORT StatusCode, PSTR pReason, HTTP_RESPONSE_HEADERS Headers
)
{
    HTTP_RESPONSE response;
    //
    // Initialize the HTTP response structure.
    //
    INITIALIZE_HTTP_RESPONSE(&response, StatusCode, pReason);

    //
    // Add headers.
    //
    response.Headers = Headers;

    DWORD bytesSent = 0;
    DWORD result = HttpSendHttpResponse(
        requestQueueHandle,  // ReqQueueHandle
        pRequest->RequestId, // Request ID
        HTTP_SEND_RESPONSE_FLAG_OPAQUE | HTTP_SEND_RESPONSE_FLAG_MORE_DATA, // Flags
        &response,           // HTTP response
        NULL,                // pReserved1
        &bytesSent,          // bytes sent  (OPTIONAL)
        NULL,                // pReserved2  (must be NULL)
        0,                   // Reserved3   (must be 0)
        NULL,                // LPOVERLAPPED(OPTIONAL)
        NULL                 // pReserved4  (must be NULL)
    );

    return result;
}

DWORD WebSocketServer::websocketProcessing()
{
    HTTP_REQUEST_ID requestId;
    HTTP_SET_NULL_ID(&requestId);

    do
    {
        try
        {
            //
            // Allocate a 2 KB buffer. This size should work for most 
            // requests. The buffer size can be increased if required. Space
            // is also required for an HTTP_REQUEST structure.
            // 

            ULONG RequestBufferLength = sizeof(HTTP_REQUEST) + 2048;
            PCHAR pRequestBuffer = new char[RequestBufferLength];
            if (pRequestBuffer == NULL)
                return 0;

            PHTTP_REQUEST pRequest = (PHTTP_REQUEST)pRequestBuffer;
            RtlZeroMemory(pRequest, RequestBufferLength);

            DWORD bytesRead = 0;
            ULONG result = HttpReceiveHttpRequest(
                m_hReqQueue,          // Req Queue
                requestId,          // Req ID
                HTTP_RECEIVE_REQUEST_FLAG_COPY_BODY,                  // Flags
                pRequest,           // HTTP request buffer
                RequestBufferLength,// req buffer length
                &bytesRead,         // bytes received
                NULL                // LPOVERLAPPED
            );

            if (result == ERROR_INVALID_PARAMETER && requestId != 0) {
                // we might get this if somebody stole our RequestId,
                // we need to start all over again but we can reuse the buffer we just allocated
                requestId = 0;
                continue;
            }

            if (result == ERROR_MORE_DATA)
            {
                // the buffer was not big enough to fit the headers, we need
                // to read the RequestId returned, allocate a new buffer of the required size
                RequestBufferLength = bytesRead;
                requestId = pRequest->RequestId;
                RtlZeroMemory(pRequest, RequestBufferLength);
                continue;
            }

            if (NO_ERROR == result)
            {
                HTTP_RESPONSE_HEADERS Headers = {};
                switch (pRequest->Verb)
                {
                case HttpVerbGET:
                {
                    // Client side headers
                    // Request Headers
                        //Sec - WebSocket - Version: 13
                        //Sec - WebSocket - Key : frMsOryTYUMuN9oCGIPnrA==
                        //Connection : Upgrade
                        //Upgrade : websocket
                        //Sec - WebSocket - Extensions : permessage - deflate; client_max_window_bits
                        //Host : 172.16.1.45 : 8084

                    char localAddress[INET_ADDRSTRLEN];
                    inet_ntop(AF_INET, &(pRequest->Address.pLocalAddress->sa_data), localAddress, INET_ADDRSTRLEN);

                    std::vector<WEB_SOCKET_HTTP_HEADER> hws;
                    if (pRequest->Headers.KnownHeaders[HttpHeaderHost].RawValueLength != 0)
                    {
                        auto p = pRequest->Headers.KnownHeaders[HttpHeaderHost];
                        WEB_SOCKET_HTTP_HEADER h = { (PCHAR)"Host",  ARRAYSIZE("Host") - 1, (PCHAR)p.pRawValue, p.RawValueLength };
                        hws.push_back(h);
                    }

                    if (pRequest->Headers.KnownHeaders[HttpHeaderUpgrade].RawValueLength != 0)
                    {
                        auto p = pRequest->Headers.KnownHeaders[HttpHeaderUpgrade];
                        WEB_SOCKET_HTTP_HEADER upg = { (PCHAR)"Upgrade",  ARRAYSIZE("Upgrade") - 1, (PCHAR)p.pRawValue, p.RawValueLength };
                        hws.push_back(upg);
                    }

                    if (pRequest->Headers.KnownHeaders[HttpHeaderConnection].RawValueLength != 0)
                    {
                        auto p = pRequest->Headers.KnownHeaders[HttpHeaderConnection];
                        WEB_SOCKET_HTTP_HEADER cnx = { (PCHAR)"Connection",  ARRAYSIZE("Connection") - 1, (PCHAR)p.pRawValue, p.RawValueLength };
                        hws.push_back(cnx);
                    }

                    std::vector<HTTP_UNKNOWN_HEADER> responseUnknownHeaders;
                    std::vector<HTTP_UNKNOWN_HEADER> unknownHeaders(pRequest->Headers.pUnknownHeaders, pRequest->Headers.pUnknownHeaders + pRequest->Headers.UnknownHeaderCount);
                    for (auto& p : unknownHeaders)
                    {
                        if (std::string(p.pName) == "Sec-WebSocket-Protocol")
                        {
                            HTTP_UNKNOWN_HEADER wsh;
                            wsh.pName = (PCSTR)p.pName;
                            wsh.NameLength = (USHORT)p.NameLength;
                            wsh.pRawValue = (PCSTR)p.pRawValue;
                            wsh.RawValueLength = (USHORT)p.RawValueLength;
                            responseUnknownHeaders.push_back(wsh);
                        }

                        WEB_SOCKET_HTTP_HEADER wsh = { (PCHAR)p.pName , (ULONG)p.NameLength , (PCHAR)p.pRawValue , (ULONG)p.RawValueLength };
                        hws.push_back(wsh);
                    }

                    ULONG serverAdditionalHeaderCount = 0;
                    WEB_SOCKET_HTTP_HEADER* serverAdditionalHeaders = NULL;

                    WebsocketClientRequest websocketRequest(pRequest);
                    WebsocketClientAutoErasePtr websocketClient = websocketClients.createWebsocketClient(m_hReqQueue, websocketRequest);
                    if (FAILED(websocketClient->webSocketHandshake(hws.data(), (ULONG)hws.size(), serverAdditionalHeaders, serverAdditionalHeaderCount)))
                    {
                        result = sendHttpResponse(
                            websocketClient->requestQueueHandle(),
                            websocketClient->id.m_request,
                            525,
                            (PSTR)"SSL Handshake Failed",
                            Headers
                        );
                        continue;
                    }

                    // Response Headers
                        //Upgrade : websocket
                        //Server : Microsoft - HTTPAPI / 2.0
                        //Sec - WebSocket - Accept : 5Rm652s / s4TC / IfWGYFLLd9UY + A =
                        //Date : Tue, 07 Mar 2023 08 : 42 : 24 GMT

                    for (ULONG c = 0; c < serverAdditionalHeaderCount; c++)
                    {
                        auto& h = serverAdditionalHeaders[c];

                        if (std::string(h.pcName) == "Upgrade")
                            ADD_KNOWN_HEADER(Headers, HttpHeaderUpgrade, h.pcValue, h.ulValueLength);
                        else if (std::string(h.pcName) == "Connection")
                        {
                            HTTP_UNKNOWN_HEADER wsh;
                            wsh.pName = (PCSTR)h.pcName;
                            wsh.NameLength = (USHORT)h.ulNameLength;
                            wsh.pRawValue = (PCSTR)h.pcValue;
                            wsh.RawValueLength = (USHORT)h.ulValueLength;
                            responseUnknownHeaders.push_back(wsh);
                        }
                        else if (std::string(h.pcName) == "Sec-WebSocket-Accept")
                        {
                            HTTP_UNKNOWN_HEADER wsh;
                            wsh.pName = (PCSTR)h.pcName;
                            wsh.NameLength = (USHORT)h.ulNameLength;
                            wsh.pRawValue = (PCSTR)h.pcValue;
                            wsh.RawValueLength = (USHORT)h.ulValueLength;
                            responseUnknownHeaders.push_back(wsh);
                        }
                    }
                    ADD_UNKNOWN_HEADER(Headers, responseUnknownHeaders);

                    result = sendHttpResponse(
                        websocketClient->requestQueueHandle(),
                        websocketClient->id.m_request,
                        101,
                        (PSTR)"Switching Protocols",
                        Headers
                    );

                    HRESULT hr = WebSocketEndServerHandshake(websocketClient->webSocketHandle());
                    if (FAILED(hr))
                    {
                        return 0;
                    }

                    // Sending and receiving frames on the WebSocket connection.
                    websocketClient->setConnecting(true);
                }
                break;
                case HttpVerbPOST:
                default:

                    result = sendHttpResponse(
                        m_hReqQueue,
                        pRequest,
                        503,
                        (PSTR)"Not Implemented",
                        Headers
                    );
                    break;
                }

                if (result != NO_ERROR)
                {
                    if (pRequestBuffer)
                    {
                        delete[] pRequestBuffer;
                    }
                    break;
                }

                //
                // Reset the Request ID to handle the next request.
                //
                HTTP_SET_NULL_ID(&requestId);
            }
            else if (result == ERROR_MORE_DATA)
            {
                //
                // The input buffer was too small to hold the request
                // headers. Increase the buffer size and call the 
                // API again. 
                //
                // When calling the API again, handle the request
                // that failed by passing a RequestID.
                //
                // This RequestID is read from the old buffer.
                //
                requestId = pRequest->RequestId;

                //
                // Free the old buffer and allocate a new buffer.
                //
                RequestBufferLength = bytesRead;
                delete[](pRequestBuffer);
                pRequestBuffer = new char[RequestBufferLength];

                if (pRequestBuffer == NULL)
                {
                    result = ERROR_NOT_ENOUGH_MEMORY;
                    if (pRequestBuffer)
                    {
                        delete[] pRequestBuffer;
                    }
                    break;
                }

                pRequest = (PHTTP_REQUEST)pRequestBuffer;

            }
            else if (ERROR_CONNECTION_INVALID == result &&
                !HTTP_IS_NULL_ID(&requestId))
            {
                // The TCP connection was corrupted by the peer when
                // attempting to handle a request with more buffer. 
                // Continue to the next request.

                HTTP_SET_NULL_ID(&requestId);
            }
            else
            {
                if (pRequestBuffer) delete[] pRequestBuffer;
                break;
            }
        }
        catch (ServNT::Error&)
        {
            Sleep(100);
        }
    } while (!m_stopWebsocketProcessing);

    return S_OK;
}

int WebSocketServer::WebSocketInitHttpListener()
{
    HTTPAPI_VERSION HttpApiVersion = HTTPAPI_VERSION_2;

    // Initialize HTTP Server APIs
    ULONG retCode = HttpInitialize(HttpApiVersion,
        HTTP_INITIALIZE_SERVER,
        NULL);
    if (retCode != NO_ERROR)
        return retCode;

    // Create a server session
    HTTP_SERVER_SESSION_ID ssID = HTTP_NULL_ID;
    retCode = HttpCreateServerSession(HttpApiVersion,
        &ssID,
        0);
    if (retCode != NO_ERROR)
        return retCode;

    // Create a URL Group under the server session
    HTTP_URL_GROUP_ID urlGroupId = HTTP_NULL_ID;
    retCode = HttpCreateUrlGroup(ssID,
        &urlGroupId,
        0);
    if (retCode != NO_ERROR)
        return retCode;

    // Create/Open a request queue
    retCode = HttpCreateRequestQueue(HttpApiVersion,
        L"BacnetSCHub",
        NULL,
        0,
        &m_hReqQueue);
    if (retCode != NO_ERROR)
        return retCode;

    HTTP_BINDING_INFO bindingProperty;
    bindingProperty.Flags.Present = 1; // HTTP_BINDING_INFO
    bindingProperty.RequestQueueHandle = m_hReqQueue;

    // Set/Modifie property on the URL Group.
    retCode = HttpSetUrlGroupProperty(urlGroupId,
        HttpServerBindingProperty,
        &bindingProperty,
        sizeof(bindingProperty));
    if (retCode != NO_ERROR)
        return retCode;

    HTTP_TIMEOUT_LIMIT_INFO CGTimeout;
    ZeroMemory(&CGTimeout, sizeof(HTTP_TIMEOUT_LIMIT_INFO));
    CGTimeout.Flags.Present = 1;

    retCode = HttpSetUrlGroupProperty(urlGroupId,
        HttpServerTimeoutsProperty,
        &CGTimeout,
        sizeof(HTTP_TIMEOUT_LIMIT_INFO));
    if (retCode != NO_ERROR)
        return retCode;

    retCode = HttpAddUrlToUrlGroup(urlGroupId,
        std::wstring(m_uri.begin(), m_uri.end()).c_str(),
        0,
        0);
    if (retCode != NO_ERROR)
        return retCode;

    return retCode;
}
}}