//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _generiqueie_httprequest_h
#define _generiqueie_httprequest_h

#include "EquipmentId.h"

namespace DevIO { namespace GeneriqueIE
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
		HttpRequestGet(const EquipmentId &id, const std::string &url, INT m_timeOut,const std::string &contentType, const std::string& token, 
			const std::string& uniqId, const std::string& entity);

		virtual CURL* start(CURLM* cmh);
	private:
		std::string m_contentType;
		std::string m_token;
		std::string m_uniqId;
		std::string m_entity;

	};

	class HttpRequestPost : public HttpRequest
	{
	public:
		HttpRequestPost(const EquipmentId &id, const std::string &url, INT m_timeOut, const std::string& value,const std::string & contentType, bool getToken, const std::string& token, 
			const std::string& uniqId, const std::string& entity);

		virtual CURL* start(CURLM* cmh);
		virtual void pushEventHttpResponse(CURLM* cmh, CURLcode result);

	private:
		std::string m_postBuffer;
		std::string m_contentType;
		std::string m_token;
		std::string m_uniqId;
		std::string m_entity;
		bool m_getToken;
	};
}}
#endif