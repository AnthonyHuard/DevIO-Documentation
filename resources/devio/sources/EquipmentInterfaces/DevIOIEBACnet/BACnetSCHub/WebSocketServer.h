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

#ifndef _bacnetschub_websocketServer_h_
#define _bacnetschub_websocketServer_h_

#include "BACnetSCHub/WebsocketClients.h"
#include "ntservice.h"
#include "DevIOKitParameter.h"
#include "DevIoKitMutex.h"
#include "DevIoKitTime.h"
#include "DevIOKitThreads.h"
#include <map>


namespace DevIO { namespace BACnetSCHub {

    class WebSocketServer
    {
        public:

            typedef std::shared_ptr<WebSocketServer> Ptr;
            typedef std::vector<boost::shared_ptr<DevIO::kit::Thread> > ThreadPool;
            typedef std::map<std::string, WebsocketClient::Ptr> BAcnetSecureConnectionMap;

            WebSocketServer();
            ~WebSocketServer();

            enum Parameters
            {
                ParamURI,
                ParamUUID,
                ParamLast
            };

            void mainServiceThread(int& argc, char** argv);
            void signalMainServiceThread(NtService::SignalReason signalReason);

            DevIOParameters parameters;	///< Liste des paramètres formels

            static PCSTR szVersion;	///< Version

            class InitError {};

            std::string& const vmac() { return m_vmac; }
            std::string& const uuid() { return m_uuid; }
            unsigned short maxBvlcLength() const
            {
                return m_maxBvlcLength;
            }

            unsigned short maxNpduLength() const
            {
                return m_maxNpduLength;
            }

            static WebSocketServer& global()
            {
                return *pHttpListener;
            }

            WebsocketClients websocketClients;

        private:
            ThreadPool m_threadPool;
            bool m_stopWebsocketProcessing;

            int WebSocketInitHttpListener();
            void getDeviceAddress();
            DWORD websocketProcessing();
            DWORD sendHttpResponse(HANDLE requestQueueHandle, PHTTP_REQUEST pRequest,
                USHORT StatusCode, PSTR pReason, HTTP_RESPONSE_HEADERS Headers);

            HANDLE m_hReqQueue;

            std::string m_uri;
            std::string m_vmac;
            std::string m_uuid;
            unsigned short m_maxBvlcLength;
            unsigned short m_maxNpduLength;

            DevIOMutex m_mutex;
            HTTP_REQUEST_ID m_currentRequestId;

            static WebSocketServer* pHttpListener;
            static DevIOParameterDescription m_parametersDescription[];

            BAcnetSecureConnectionMap m_bacnetSecureCommectionMap;
    };
}}
#endif // _bacnetschub_websocketServer_h_
