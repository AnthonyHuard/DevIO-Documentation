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

#ifndef _bacnetie_WebsocketClients_h_
#define _bacnetie_WebsocketClients_h_

#include "BACnetIE/WebsocketClient.h"

#include <Assert.h>
#include <vector>
#include <mutex>
#include <iostream>
#include <memory>
#include <list>
#include <map>
#include <algorithm>

namespace DevIO { namespace BACnetIE {

    class WebsocketClients;

    class WebsocketClientInListPtr : public WebsocketClient::Ptr
    {
        typedef WebsocketClient::Ptr BaseClass;

        public:
            WebsocketClientInListPtr(WebsocketClients& aList, WebsocketClient::Ptr websocketClient);

            WebsocketClients& list;
    };

    class WebsocketClients
    {
        public:
            typedef std::map<HTTP_CONNECTION_ID, WebsocketClient::Ptr> websocketClientsMap;
            typedef websocketClientsMap::iterator iterator;

            WebsocketClientInListPtr createWebsocketClient(HANDLE& requestQueueHandle, WebsocketClientRequest& request);
            WebsocketClientInListPtr findWebsocketClient(HTTP_CONNECTION_ID& connectionId);
            void erase(HTTP_CONNECTION_ID& connectionId);
            void clear();
            iterator begin();
            iterator end();

        private:
            websocketClientsMap m_websocketClients;
    };

    class WebsocketClientAutoErasePtr : private DevIONonCopiable
    {
        public:
            WebsocketClientAutoErasePtr(WebsocketClientInListPtr websocketClient);
            ~WebsocketClientAutoErasePtr();

            operator bool() const;
            WebsocketClient& operator*() const;
            WebsocketClient* operator->() const;

        private:
            WebsocketClientInListPtr m_websocketClient;
    };
}}

#endif // _bacnetie_WebsocketClients_h_
