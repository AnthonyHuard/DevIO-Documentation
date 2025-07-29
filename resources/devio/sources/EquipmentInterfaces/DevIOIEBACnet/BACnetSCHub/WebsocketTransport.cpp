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

#include "BACnetSCHub/WebsocketTransport.h"
#include <Assert.h>
#include <stdlib.h>
#include <new>

namespace DevIO { namespace BACnetSCHub {

//-----------------------------------------------------------------------------
// class WebsocketTransport
//-----------------------------------------------------------------------------

WebsocketTransport::WebsocketTransport()
{

}

WebsocketTransport::~WebsocketTransport()
{

}

HRESULT WebsocketTransport::writeData(BYTE* data, ULONG dataLength)
{
    if (data == NULL)
        return S_OK;

    std::unique_ptr<BYTE> pBuffer(new BYTE[dataLength]);
    if (pBuffer.get() == nullptr)
        return E_OUTOFMEMORY;
    // Copy application buffer to the transport buffer.
    CopyMemory(pBuffer.get(), data, dataLength);

    QueueEntry::Ptr pEntry(new QueueEntry(std::move(pBuffer), dataLength));
    // Add the entry to the list.
    queue.appendTail(pEntry);
    return S_OK;
}

HRESULT WebsocketTransport::readData(BYTE* data, ULONG dataLength, ULONG& outputDataLength)
{
    if (data == NULL)
        return E_FAIL;

    ULONG index = 0;
    // Read as much data as possible from the transport.
    while (index < dataLength && !queue.isEmpty())
    {
        // Copy data from the transport buffer to the application buffer.
        ULONG copiedBytes = 0;
        WebsocketQueue::iterator first = queue.peek();
        first->get()->copyTo(data + index, dataLength - index, copiedBytes);
        index += copiedBytes;

        // Remove the entry if there are not more data to process.
        if (first->get()->dataLeft() == 0)
            queue.removeHead();
    }

    outputDataLength = index;
    return S_OK;
}
}}
