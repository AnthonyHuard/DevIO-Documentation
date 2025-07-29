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

#ifndef _bacnetschub_websocketTransport_h_
#define _bacnetschub_websocketTransport_h_

#include "BACnetSCHub/WebsocketQueue.h"
#include "BACnetSCHub/Lock.h"

namespace DevIO { namespace BACnetSCHub {

    // WebsocketTransport that allows writing and reading data.
    class WebsocketTransport
    {
        public:

            typedef DevIOSharedPtr<WebsocketTransport> Ptr;

            WebsocketTransport();
            ~WebsocketTransport();

            HRESULT writeData(BYTE* data, ULONG dataLength);
            HRESULT readData(BYTE* data, ULONG dataLength, ULONG& outputDataLength);

        private:
            WebsocketQueue queue;
        };
}}
#endif //  _bacnetschub_websocketTransport_h_
