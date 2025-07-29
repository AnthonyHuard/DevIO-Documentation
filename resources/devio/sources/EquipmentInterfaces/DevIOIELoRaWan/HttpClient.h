//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _LoRaWANIE_httpclient_h
#define _LoRaWANIE_httpclient_h

#include "EquipmentId.h"
#include "HttpRequest.h"

namespace DevIO { namespace LoRaWANIE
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
		HttpClient(const std::string &baseUrl, const std::string &user, const std::string &pwd);
		virtual ~HttpClient();

		virtual void AsyncGET(const EquipmentId &id, const std::string &url, INT timeOut) volatile;
		virtual void AsyncPOST(const EquipmentId &id, const std::string &url, INT timeOut, const json_spirit::mValue& value) volatile;
		virtual void AsyncPUT(const EquipmentId &id, const std::string &url, INT timeOut, const json_spirit::mValue& value) volatile;

		volatile DevIOMutex & mutex() volatile;
		static std::string jsonText(const json_spirit::mValue& value);
		static std::string jsonText(const json_spirit::mValue& value, bool pretty);

	protected:
		virtual void pushEventHttpResponse(CURL* ceh, CURLcode result);
		virtual void pushRequestToDo(HttpRequest::Ptr pRequest) volatile;

		std::string m_baseUrl;
		std::string m_user;
		std::string m_pwd;
		typedef std::map<CURL*, HttpRequest::Ptr> RequestMap;
		RequestMap					m_requestPending;
		CURLM* m_cmh;

	private:
		typedef DevIOScopedLockPtr<HttpClient> Locked;

		HttpRequest::Ptr pullRequestToDo() volatile;
			
		DWORD httpProcessing(LPVOID unused);

		volatile bool m_stopping;

		typedef std::queue<HttpRequest::Ptr> RequestQueue;

		volatile DevIO::kit::Thread	m_httpProcessingThread;
		volatile DevIOMutex			m_httpQueueMutex;
		RequestQueue				m_requestToDo;

		GlobalCurlInitializer m_globalCurlInitializer;
		MultiCurlInitializer m_multiCurlInitializer;

	};

	class HttpClientWMC : public HttpClient {
	public:
		HttpClientWMC(const std::string &baseUrl, const std::string &user, const std::string &pwd);

	private:
		typedef DevIOScopedLockPtr<HttpClientWMC> Locked;
		
		virtual void AsyncGET(const EquipmentId &id, const std::string &url, INT timeOut) volatile;
		virtual void AsyncPOST(const EquipmentId &id, const std::string &url, INT timeOut, const json_spirit::mValue& value) volatile;
		virtual void AsyncPUT(const EquipmentId &id, const std::string &url, INT timeOut, const json_spirit::mValue& value) volatile;

		virtual void pushEventHttpResponse(CURL* ceh, CURLcode result);
		virtual void pushRequestToDo(HttpRequest::Ptr pRequest) volatile;

		HttpRequest::Ptr getLoginRequest(HttpRequest::Ptr next);

		std::string m_tokenType;
		std::string m_token;
		time_t m_tokenExpiryDate;
	};

}}
#endif