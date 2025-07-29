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

#ifndef _LoRaWANIE_httprequest_h
#define _LoRaWANIE_httprequest_h

#include "EquipmentId.h"

namespace DevIO { namespace LoRaWANIE {

	class HttpRequest
	{
	public:
		typedef boost::shared_ptr<HttpRequest> Ptr;

		virtual ~HttpRequest();

		virtual CURL* start(const std::string &baseUrl, const std::string &user, const std::string &pwd, CURLM* cmh);
		virtual void pushEventHttpResponse(CURLM* cmh, CURLcode result);

		void setHeader(const std::string& key, const std::string& value);
		void setHeader(const std::string& keyValue);
		void headerRemove(const std::string& key);

		const EquipmentId& id() const { return m_id; }
		INT timeOut() const { return m_timeOut; }
		const std::string& url() const { return m_url; }
		const std::string& bufferResponse() const { return m_bufferResponse; }
		HttpRequest::Ptr nextRequest() const { return m_nextRequest; }

	protected:
		HttpRequest(const EquipmentId &id, const std::string &url, INT m_timeOut, HttpRequest::Ptr next);

		void verbose();

		EquipmentId m_id;
		std::string m_url;
		INT m_timeOut;
		std::string m_bufferResponse;
		CURL* m_ceh;
		char m_errbuf[CURL_ERROR_SIZE];
		HttpRequest::Ptr m_nextRequest;
		curl_slist* m_headers;

		static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp);
		static int DebugCallback(CURL *ceh, curl_infotype itype, char *msg, size_t len, void *userp);
	};

	class HttpRequestGet : public HttpRequest
	{
	public:
		HttpRequestGet(const EquipmentId &id, const std::string &url, INT m_timeOut, HttpRequest::Ptr next = HttpRequest::Ptr());

		virtual CURL* start(const std::string &baseUrl, const std::string &user, const std::string &pwd, CURLM* cmh);
	};

	class HttpRequestPost : public HttpRequest
	{
	public:
		HttpRequestPost(const EquipmentId &id, const std::string &url, INT m_timeOut, const json_spirit::mValue& value, HttpRequest::Ptr next = HttpRequest::Ptr());

		virtual CURL* start(const std::string &baseUrl, const std::string &user, const std::string &pwd, CURLM* cmh);

	private:
		std::string m_postBuffer;
	};

	class HttpRequestPut : public HttpRequest
	{
	public:
		HttpRequestPut(const EquipmentId &id, const std::string &url, INT m_timeOut, const json_spirit::mValue& value, HttpRequest::Ptr next = HttpRequest::Ptr());

		virtual CURL* start(const std::string &baseUrl, const std::string &user, const std::string &pwd, CURLM* cmh);

	private:
		std::string m_putBuffer;
	};


}}
#endif