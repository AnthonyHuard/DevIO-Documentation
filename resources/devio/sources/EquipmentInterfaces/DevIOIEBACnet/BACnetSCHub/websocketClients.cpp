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


#include "BACnetSCHub/websocketClients.h"

namespace DevIO { namespace BACnetSCHub {

//-----------------------------------------------------------------------------
// class EquipmentInListPtr
//-----------------------------------------------------------------------------

WebsocketClientInListPtr::WebsocketClientInListPtr(WebsocketClients& aList, WebsocketClient::Ptr websocketClient)
    : BaseClass(websocketClient)
    , list(aList)
{
}

//-----------------------------------------------------------------------------
// class WebsocketClients
//-----------------------------------------------------------------------------

WebsocketClientInListPtr WebsocketClients::createWebsocketClient(HANDLE& requestQueueHandle, WebsocketClientRequest& request)
{
    typedef std::pair<websocketClientsMap::iterator, bool> InsertResult;
    InsertResult result = m_websocketClients.insert(websocketClientsMap::value_type(request.m_request->ConnectionId, WebsocketClient::Ptr()));
    if (result.second)
    {
        // Si le websocketClient n'existe pas, on l'ajoute
        result.first->second.reset(new WebsocketClient(requestQueueHandle, request));
    }

    return WebsocketClientInListPtr(*this, result.first->second);
}

WebsocketClientInListPtr WebsocketClients::findWebsocketClient(HTTP_CONNECTION_ID& connectionId)
{
    websocketClientsMap::const_iterator it = m_websocketClients.find(connectionId);
    if (it != m_websocketClients.end())
    {
        return WebsocketClientInListPtr(*this, it->second);
    }
    return WebsocketClientInListPtr(*this, WebsocketClient::Ptr());
}

void WebsocketClients::erase(HTTP_CONNECTION_ID& connectionId)
{
    m_websocketClients.erase(connectionId);
}

void WebsocketClients::clear()
{
    m_websocketClients.clear();
}

WebsocketClients::iterator WebsocketClients::begin()
{
    return m_websocketClients.begin();
}

WebsocketClients::iterator WebsocketClients::end()
{
    return m_websocketClients.end();
}

//-----------------------------------------------------------------------------
// class WebsocketClientAutoErasePtr
//-----------------------------------------------------------------------------

WebsocketClientAutoErasePtr::WebsocketClientAutoErasePtr(WebsocketClientInListPtr websocketClient)
    : m_websocketClient(websocketClient)
{
}

WebsocketClientAutoErasePtr::~WebsocketClientAutoErasePtr()
{
    if (!m_websocketClient.get()) return;

    if (m_websocketClient->isClosed())
    {
        m_websocketClient.list.erase(m_websocketClient->id.m_request->ConnectionId);
    }
}

WebsocketClientAutoErasePtr::operator bool() const
{
    return m_websocketClient.get() != 0;
}

WebsocketClient& WebsocketClientAutoErasePtr::operator*() const
{
    return *m_websocketClient;
}

WebsocketClient* WebsocketClientAutoErasePtr::operator->() const
{
    return m_websocketClient.get();
    }
}}