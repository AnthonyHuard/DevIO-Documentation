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

#include <Windows.h>

#include "BACnetSCHub/WebsocketQueue.h"
#include <StdLib.h>
#include <Assert.h>


namespace DevIO { namespace BACnetSCHub {

//-----------------------------------------------------------------------------
// class QueueEntry
//-----------------------------------------------------------------------------
QueueEntry::QueueEntry(std::unique_ptr<BYTE> pBuffer, ULONG dataLength)
    : m_data(std::move(pBuffer))
    , m_dataLength(dataLength)
    , m_index(0)
{
}

QueueEntry::~QueueEntry()
{
    m_index = 0;
    m_dataLength = 0;
}

void QueueEntry::copyTo(BYTE* data, ULONG dataLength, ULONG& bytesCopied)
{
    ULONG size = __min(dataLength, m_dataLength);
    CopyMemory(data, m_data.get() + m_index, size);
    m_index += size;
    bytesCopied = size;
}

ULONG QueueEntry::dataLeft() const
{
    return m_dataLength - m_index;
}

//-----------------------------------------------------------------------------
// class WebsocketQueue
//-----------------------------------------------------------------------------
WebsocketQueue::WebsocketQueue()
{
}

WebsocketQueue::~WebsocketQueue()
{
    queueEntry.clear();
}

WebsocketQueue::iterator WebsocketQueue::peek()
{
    return queueEntry.begin();
}

void WebsocketQueue::removeHead()
{
    queueEntry.erase(queueEntry.begin());
}

void WebsocketQueue::appendTail(QueueEntry::Ptr pEntry)
{
    queueEntry.push_back(pEntry);
}

void WebsocketQueue::clear()
{
    return queueEntry.clear();
}

bool WebsocketQueue::isEmpty()
{
    return queueEntry.empty();
}
}}
