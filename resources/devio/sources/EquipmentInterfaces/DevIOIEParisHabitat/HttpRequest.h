//----------------------------------------------------------------------------|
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
//----------------------------------------------------------------------------|

#ifndef _phabitat_httprequest_h
#define _phabitat_httprequest_h

#include "EquipmentId.h"

namespace DevIO { namespace PhabitatIE
{
	class HttpRequest
	{
		public:
			typedef boost::shared_ptr<HttpRequest> Ptr;

			virtual ~HttpRequest();

			virtual CURL* start(const std::string &baseUrl,CURLM* cmh);
			virtual void pushEventHttpResponse(CURLM* cmh, CURLcode result);

		protected:
			HttpRequest(const EquipmentId &id, const std::string &url, INT m_timeOut);

			void verbose();

			EquipmentId m_id;
			std::string m_url;
			INT m_timeOut;
			std::string m_bufferResponse;
			std::string m_headerResponse;
			CURL* m_ceh;
			curl_slist* m_headers;
			char m_errbuf[CURL_ERROR_SIZE];

			static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp);
			static size_t HeaderCallback(void *contents, size_t size, size_t nmemb, void *userp);
			static int DebugCallback(CURL *ceh, curl_infotype itype, char *msg, size_t len, void *userp);
	};

	class HttpRequestGet : public HttpRequest
	{
		public:
			HttpRequestGet(const EquipmentId &id, const std::string &url, INT m_timeOut);

			virtual CURL* start(const std::string &baseUrl, CURLM* cmh);
	};

	class HttpRequestPost : public HttpRequest
	{
		public:
			HttpRequestPost(const EquipmentId &id, const std::string &url, INT m_timeOut, const std::string& body, bool encoded, const std::string& cookieC3auth, bool bearer);

			virtual CURL* start(const std::string &baseUrl, CURLM* cmh);
			virtual void pushEventHttpResponse(CURLM* cmh, CURLcode result);

		private:
			std::string m_postBuffer;
			std::string m_cookieC3auth;
			bool m_encoded;
			bool m_bearer;
	};
}}
#endif