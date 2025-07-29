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

#ifndef _bacnetie_WebsocketClient_h_
#define _bacnetie_WebsocketClient_h_

#include "BACnetIE/WebsocketTransport.h"
#include "BACnetIE/EventTimerChannelSC.h"
#include "DevIoKitAutoRequest.h"
#include "DevIoKitTime.h"
#include "DevIOKitThreads.h"
#include <thread>
#include <string>
#include <list>
#include <mutex>
#include <boost/format.hpp>

namespace DevIO { namespace BACnetIE {

	class WebsocketClientRequest
	{
		public:
			WebsocketClientRequest(PHTTP_REQUEST& request);

			PHTTP_REQUEST m_request;
	};

	class WebsocketClient
	{
		public:

			typedef DevIOSharedPtr<WebsocketClient> Ptr;
			typedef std::vector<boost::shared_ptr<DevIO::kit::Thread> > ThreadPool;

			WebsocketClient(HANDLE requestQueueHandle, WebsocketClientRequest& request);
			~WebsocketClient();

			HANDLE& requestQueueHandle() { return m_requestQueueHandle; }
			WEB_SOCKET_HANDLE& webSocketHandle() { return m_webSocketHandle; }
			bool isClosed() const;

			void setConnecting(bool connecting);
			void setOpen(bool open);

			void closedWebsocketSession();

			HRESULT webSocketHandshake(PWEB_SOCKET_HTTP_HEADER clientHeaders, ULONG clientHeaderCount,
				PWEB_SOCKET_HTTP_HEADER& serverAdditionalHeaders, ULONG& serverAdditionalHeaderCount);

			const WebsocketClientRequest id;

			WebsocketTransport transport;

		private:
			void startTimer(unsigned long delay);
			void stopTimer();
			void timerTimeout(const DevIOTimerEvent& event);
		
			void connectRequest(std::vector<unsigned char> pdu);
			void connectionAccept(unsigned short messageId);
			void heartbeatAck(unsigned short messageId);
			void disconnectionACK(unsigned short messageId);

			HRESULT webSocketReceivedBuffer(WEB_SOCKET_BUFFER buffer, WEB_SOCKET_BUFFER_TYPE bufferType);
			HRESULT webSocketSenBuffer(WEB_SOCKET_BUFFER buffer);

			ThreadPool m_threadPool;
			DWORD websocketReceiveProcessing(LPVOID unused);
			DWORD httpReceiveEntityBodyProcessing(LPVOID unused);

			Mutex m_lock;
			HANDLE m_requestQueueHandle;
			WEB_SOCKET_HANDLE m_webSocketHandle;
			DevIOTimer* m_timer;
			std::vector<unsigned char> m_vmac;
			unsigned short m_messageId;	///<The message identifier
			bool m_open;
			bool m_closed;
			bool m_connecting;	
	};
}}
#endif //  _bacnetie_WebsocketClient_h_