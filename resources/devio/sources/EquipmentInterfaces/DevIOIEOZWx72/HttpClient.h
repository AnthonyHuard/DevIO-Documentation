//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ozwx72ie_httpclient_h
#define _ozwx72ie_httpclient_h

#include "EquipmentId.h"
#include "HttpRequest.h"

namespace DevIO { namespace OZWx72IE
{
	class GlobalCurlInitializer
	{
		public:
			GlobalCurlInitializer();
			~GlobalCurlInitializer();
	};

	class MultiCurlInitializer
	{
		public:
			MultiCurlInitializer(CURLM*& cmh);
			~MultiCurlInitializer();

		private:
			CURLM*& m_cmh;
	};

	class HttpClient
	{
		public:
			HttpClient();
			~HttpClient();

			void AsyncGET(const EquipmentId &id, const std::string &url, INT timeOut, const std::string& pwd = "") volatile;
			void AsyncPOST(const EquipmentId &id, const std::string &url, INT timeOut) volatile;

			volatile DevIOMutex & mutex() volatile;
			static std::string jsonText(const json_spirit::mValue& value);

		private:

			typedef DevIOScopedLockPtr<HttpClient> Locked;

			void pushRequestToDo(HttpRequest::Ptr pRequest) volatile;
			HttpRequest::Ptr pullRequestToDo() volatile;
			void pushEventHttpResponse(CURL* ceh, CURLcode result);
			
			DWORD httpProcessing(LPVOID unused);

			CURLM* m_cmh;
			volatile bool m_stopping;

			typedef std::queue<HttpRequest::Ptr> RequestQueue;
			typedef std::map<CURL*, HttpRequest::Ptr> RequestMap;

			volatile DevIO::kit::Thread	m_httpProcessingThread;
			volatile DevIOMutex			m_httpQueueMutex;
			RequestQueue				m_requestToDo;
			RequestMap					m_requestPending;

			GlobalCurlInitializer m_globalCurlInitializer;
			MultiCurlInitializer m_multiCurlInitializer;

	};

}}
#endif