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

#ifndef _bacnetie_WebsocketQueue_h_
#define _bacnetie_WebsocketQueue_h_

#include <winsock2.h> // must be included before windows.h

#include <windows.h>
#include <websocket.h>

#include <http.h>

#include "DevIoKitMemory.h"
#include <memory>
#include <vector>

namespace DevIO { namespace BACnetIE {

    // Queue entry that contain a buffer that is transmitted between peers.
    class QueueEntry
    {
        public:
            typedef DevIOSharedPtr<QueueEntry> Ptr;

            QueueEntry(std::unique_ptr<BYTE> pBuffer, ULONG dataLength);
            ~QueueEntry();

            void copyTo(BYTE* data, ULONG dataLength, ULONG& bytesCopied);
            ULONG dataLeft() const;

        private:
            ULONG m_dataLength;
            ULONG m_index;
            std::shared_ptr<BYTE> m_data;
    };

    class WebsocketQueue
    {
        public:

            typedef std::vector<QueueEntry::Ptr> websocketQueueEntry;
            typedef websocketQueueEntry::iterator iterator;

            WebsocketQueue();
            ~WebsocketQueue();

            WebsocketQueue::iterator peek();
            void removeHead();
            void appendTail(QueueEntry::Ptr pEntry);
            void clear();
            bool isEmpty();

		private:
            websocketQueueEntry queueEntry;
    };
}}

#endif //  _bacnetie_websocketQueue_h_
