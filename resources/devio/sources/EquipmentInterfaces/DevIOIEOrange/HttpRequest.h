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

#ifndef _orangeie_httprequest_h
#define _orangeie_httprequest_h

#include "EquipmentId.h"

namespace DevIO { namespace OrangeIE {

	class HttpRequest
	{
	public:
		typedef boost::shared_ptr<HttpRequest> Ptr;

		virtual ~HttpRequest();

		virtual CURL* start(const std::string &baseUrl, const std::string &apiKey, CURLM* cmh);
		virtual void pushEventHttpResponse(CURLM* cmh, CURLcode result);

	protected:
		HttpRequest(const EquipmentId &id, const std::string &url, INT m_timeOut);

		void verbose();

		EquipmentId m_id;
		std::string m_url;
		INT m_timeOut;
		std::string m_bufferResponse;
		CURL* m_ceh;
		curl_slist* m_headers;
		char m_errbuf[CURL_ERROR_SIZE];

		static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp);
		static int DebugCallback(CURL *ceh, curl_infotype itype, char *msg, size_t len, void *userp);
	};

	class HttpRequestGet : public HttpRequest
	{
		public:
			HttpRequestGet(const EquipmentId &id, const std::string &url, INT m_timeOut);

			virtual CURL* start(const std::string &baseUrl, const std::string &apiKey, CURLM* cmh);
			std::string m_verb;
	};

	class HttpRequestPost : public HttpRequest
	{
		public:
			HttpRequestPost(const EquipmentId &id, const std::string &url, INT m_timeOut, const json_spirit::mValue& value);

			virtual CURL* start(const std::string &baseUrl, const std::string &apiKey, CURLM* cmh);
			virtual void pushEventHttpResponse(CURLM* cmh, CURLcode result);

		private:
			std::string m_postBuffer;
	};

	class HttpRequestPatch : public HttpRequest
	{
		public:
			HttpRequestPatch(const EquipmentId &id, const std::string &url, INT m_timeOut, const json_spirit::mValue& value);

			virtual CURL* start(const std::string &baseUrl, const std::string &apiKey, CURLM* cmh);
			virtual void pushEventHttpResponse(CURLM* cmh, CURLcode result);

		private:
			std::string m_patchBuffer;
	};

	class HttpRequestDelete : public HttpRequestGet
	{
		public:
			HttpRequestDelete(const EquipmentId &id, const std::string &url, INT m_timeOut);
	};
}}
#endif