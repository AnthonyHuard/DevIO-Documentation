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

#ifndef _bacnetie_WebSocketDirectConnect_h_
#define _bacnetie_WebSocketDirectConnect_h_

#include "BACnetIE/WebsocketClients.h"
#include "DevIoKitAutoRequest.h"
#include "DevIoKitTime.h"
#include "DevIOKitThreads.h"
#include <thread>
#include <string>
#include <list>
#include <mutex>
#include <boost/format.hpp>

namespace DevIO { namespace BACnetIE {

	class WebSocketDirectConnect
	{
		public:
			typedef DevIOSharedPtr<WebSocketDirectConnect> Ptr;
			typedef std::vector<boost::shared_ptr<DevIO::kit::Thread> > ThreadPool;

			WebSocketDirectConnect(const std::string& directConnectBindURI, const std::string& vmac, const std::string& uuid,
				unsigned short maxBvlcLength, unsigned short maxNpduLength);
			~WebSocketDirectConnect();

			const std::string& vmac() const
			{
				return m_vmac;
			}

			const std::string& uuid() const
			{
				return m_uuid;
			}

			unsigned short maxBvlcLength() const
			{
				return m_maxBvlcLength;
			}

			unsigned short maxNpduLength() const
			{
				return m_maxNpduLength;
			}

			static WebSocketDirectConnect& global()
			{
				return *pHttpListener;
			}

			int initHttpListener();
			void stop();

			WebsocketClients websocketClients;

		private:
			ThreadPool m_threadPool;
			bool m_stopWebsocketProcessing;
			
			DWORD websocketProcessing(LPVOID unused);
			DWORD sendHttpResponse(HANDLE requestQueueHandle, PHTTP_REQUEST pRequest,
				USHORT StatusCode, PSTR pReason, HTTP_RESPONSE_HEADERS Headers);

			HANDLE m_hReqQueue;
			HTTP_SERVER_SESSION_ID m_ssid;
			std::string m_directConnectBindURI;
			std::string m_uuid;
			std::string m_vmac;
			unsigned short m_messageId;	///<The message identifier
			unsigned short m_maxBvlcLength;
			unsigned short m_maxNpduLength;
			
			static WebSocketDirectConnect* pHttpListener;
	};
	
}}
#endif //  _bacnetie_WebSocketDirectConnect_h_
