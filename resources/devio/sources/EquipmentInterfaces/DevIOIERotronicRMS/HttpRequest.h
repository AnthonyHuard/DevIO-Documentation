//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _rotronicRMSie_httprequest_h
#define _rotronicRMSie_httprequest_h

#include "EquipmentId.h"

namespace DevIO { namespace rotronicRMSIE
{
	class HttpRequest
	{
		public:
			typedef boost::shared_ptr<HttpRequest> Ptr;

			virtual ~HttpRequest();

			virtual CURL* start(CURLM* cmh);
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
			HttpRequestGet(const EquipmentId &id, const std::string &url, INT m_timeOut,const std::string &contentType);

			virtual CURL* start(CURLM* cmh);
		private:
			std::string m_contentType;
	};

	class HttpRequestPost : public HttpRequest
	{
		public:
			HttpRequestPost(const EquipmentId &id, const std::string &url, INT m_timeOut, const std::string& value,const std::string & contentType, bool token);

			virtual CURL* start(CURLM* cmh);
			virtual void pushEventHttpResponse(CURLM* cmh, CURLcode result);

		private:
			std::string m_postBuffer;
			std::string m_contentType;
			bool m_token;
	};
}}
#endif