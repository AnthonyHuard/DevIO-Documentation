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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 )
#endif

#include "stdafx.h"
#include "HttpRequest.h"
#include "Interface.h"
#include "ErrorCurl.h"
#include "EventHttpResponse.h"

namespace DevIO { namespace OrangeIE {


HttpRequest::HttpRequest(const EquipmentId &id, const std::string &url, INT timeOut)
	: m_id(id)
	, m_url(url)
	, m_timeOut(timeOut)
	, m_ceh(0)
	, m_headers(0)
{
	m_errbuf[0] = 0;
}

HttpRequest::~HttpRequest()
{
	if (m_ceh != 0)
	{
		curl_easy_cleanup(m_ceh);
		m_ceh = 0;
	}

	if (!m_headers)
		curl_slist_free_all(m_headers); /* free the header list */
}

CURL* HttpRequest::start(const std::string &baseUrl, const std::string &apiKey, CURLM* cmh)
{
	m_ceh = curl_easy_init();
	if( !m_ceh )
		throw ErrorCurlMessage::create("ErrorCurlEasy in curl_easy_init()");
	
	std::string fullUrl = baseUrl + m_url;
	CURLcode res;

	res = curl_easy_setopt(m_ceh, CURLOPT_URL, fullUrl.c_str());
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_URL % fullUrl;

	res = curl_easy_setopt(m_ceh, CURLOPT_SSL_VERIFYPEER, 0L);
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_SSL_VERIFYPEER;

	res = curl_easy_setopt(m_ceh, CURLOPT_SSL_VERIFYHOST, 0L);
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_SSL_VERIFYHOST;

	res = curl_easy_setopt(m_ceh, CURLOPT_HTTPAUTH, CURLAUTH_ANYSAFE); 
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_HTTPAUTH % CURLAUTH_ANYSAFE;

	if (m_timeOut != 0)
	{
		res = curl_easy_setopt(m_ceh, CURLOPT_TIMEOUT_MS, m_timeOut);
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_TIMEOUT_MS;
	}

	res = curl_easy_setopt(m_ceh, CURLOPT_WRITEFUNCTION, HttpRequest::WriteCallback);
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_WRITEFUNCTION;

	res = curl_easy_setopt(m_ceh, CURLOPT_WRITEDATA, this);
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_WRITEDATA;

	res = curl_easy_setopt(m_ceh, CURLOPT_ERRORBUFFER, m_errbuf);
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_ERRORBUFFER;

	if( Interface::global().isVerbose() )
		verbose();

	return m_ceh;
}

void HttpRequest::verbose()
{
	CURLcode res;

	res = curl_easy_setopt( m_ceh, CURLOPT_VERBOSE, 1 );
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_VERBOSE;

	res = curl_easy_setopt( m_ceh, CURLOPT_DEBUGFUNCTION, &HttpRequest::DebugCallback );
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_DEBUGFUNCTION;

	res = curl_easy_setopt( m_ceh, CURLOPT_DEBUGDATA, this );
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_DEBUGDATA;
}

void HttpRequest::pushEventHttpResponse(CURLM* cmh, CURLcode result)
{
	try
	{
		CURLMcode resMulti = curl_multi_remove_handle(cmh, m_ceh);
		if( resMulti != CURLM_OK)
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ErrorCurlMulti in curl_multi_remove_handle() : (%s)") % curl_multi_strerror(resMulti);

		if( result != CURLE_OK )
		{
			size_t len = strlen(m_errbuf);
			if( len )
			{
				throw ErrorCurlMessage::create(m_errbuf);
			}
			else
			{
				throw ErrorCurlEasy::create(result, "curl_easy_perform()");
			}
		}

		long status = 0;
		CURLcode res = curl_easy_getinfo(m_ceh, CURLINFO_RESPONSE_CODE, &status);
		if( res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_getinfo(%s)") % CURLINFO_RESPONSE_CODE;

		char* ct = nullptr;
		res = curl_easy_getinfo(m_ceh, CURLINFO_CONTENT_TYPE, &ct);
		if( res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_getinfo(%s)") % CURLINFO_CONTENT_TYPE;

		std::string value;

		if ( ct != nullptr && boost::algorithm::icontains(ct, "application/json") )
		{
			if (m_bufferResponse.length())
				 value = std::string(m_bufferResponse); 
		}

		Interface::global().eventManager.pushEvent(new EventHttpResponse(m_id, status, value) );
	}
	catch(const std::exception&)
	{
		Interface::global().eventManager.pushEvent(new EventHttpResponse(m_id, std::current_exception()) );
	}
}

size_t HttpRequest::WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
	HttpRequest* pHttpRequest = static_cast<HttpRequest*>(userp);
    pHttpRequest->m_bufferResponse.append((char*)contents, size * nmemb);
    return size * nmemb;
}

int HttpRequest::DebugCallback(CURL *ceh, curl_infotype itype, char *msg, size_t len, void *userp)
{
	std::string t(msg, len);

	while (t.size() > 0 && std::string("\n\r").find( t[t.size() - 1] ) != std::string::npos)
		t.erase(t.size()-1);

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n HttpRequest Debug %d: %s") % itype % t.c_str();

	return 0;
}


HttpRequestGet::HttpRequestGet(const EquipmentId &id, const std::string &url, INT m_timeOut)
	: HttpRequest(id, url, m_timeOut)
{
	m_verb = "GET";
}

CURL* HttpRequestGet::start(const std::string &baseUrl, const std::string &apiKey, CURLM* cmh)
{
	try
	{
		HttpRequest::start(baseUrl, apiKey, cmh);

		std::string APIKey =  "X-API-Key:" + apiKey;

		m_headers = curl_slist_append(m_headers, APIKey.c_str());
		if( !m_headers )
			throw ErrorCurlMessage::create("ErrorCurlEasy in curl_slist_append()");

		CURLcode res = curl_easy_setopt(m_ceh, CURLOPT_HTTPHEADER, m_headers);
		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_HTTPHEADER;

		res = curl_easy_setopt(m_ceh, CURLOPT_CUSTOMREQUEST, m_verb.c_str());
		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_CUSTOMREQUEST % m_verb.c_str();

		CURLMcode resMulti = curl_multi_add_handle(cmh, m_ceh);
		if( resMulti != CURLM_OK)
			throw ErrorCurlMulti::create(resMulti, "curl_multi_add_handle()");

		return m_ceh;
	}
	catch(const std::exception&)
	{
		if( !m_headers )
			curl_slist_free_all(m_headers); /* free the header list */

		Interface::global().eventManager.pushEvent(new EventHttpResponse(m_id, std::current_exception()) );
		return 0;
	}
}

HttpRequestPost::HttpRequestPost(const EquipmentId &id, const std::string &url, INT m_timeOut, const json_spirit::mValue& value)
	: HttpRequest(id, url, m_timeOut)
	, m_postBuffer(json_spirit::write_string(value))
{
}

CURL* HttpRequestPost::start(const std::string &baseUrl, const std::string &apiKey, CURLM* cmh)
{
	try
	{
		HttpRequest::start(baseUrl, apiKey, cmh);

		std::string APIKey =  "X-API-Key:" + apiKey;

		m_headers = curl_slist_append(m_headers, APIKey.c_str());
		if( !m_headers )
			throw ErrorCurlMessage::create("ErrorCurlEasy in curl_slist_append()");

		m_headers = curl_slist_append(m_headers, "Content-Type: application/json");
		if( !m_headers )
			throw ErrorCurlMessage::create("ErrorCurlEasy in curl_slist_append()");

		m_headers = curl_slist_append(m_headers, "Accept: application/json");
		if( !m_headers )
			throw ErrorCurlMessage::create("ErrorCurlEasy in curl_slist_append()");

		CURLcode res;

		res = curl_easy_setopt(m_ceh, CURLOPT_HTTPHEADER, m_headers);
		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_HTTPHEADER;

		/* post binary data */
		curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDS, m_postBuffer.c_str());
 		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDS % m_postBuffer;

		/* set the size of the postfields data */
		curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDSIZE, m_postBuffer.length());
		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDSIZE % m_postBuffer.length();

		CURLMcode resMulti = curl_multi_add_handle(cmh, m_ceh);
		if( resMulti != CURLM_OK)
			throw ErrorCurlMulti::create(resMulti, "curl_multi_add_handle()");

		return m_ceh;
	}
	catch(const std::exception&)
	{
		if( !m_headers )
			curl_slist_free_all(m_headers); /* free the header list */

		Interface::global().eventManager.pushEvent(new EventHttpResponse(m_id, std::current_exception()) );
		return 0;
	}

}
void HttpRequestPost::pushEventHttpResponse(CURLM* cmh, CURLcode result)
{
	curl_slist_free_all(m_headers); /* free the header list */
	HttpRequest::pushEventHttpResponse(cmh, result);
}

HttpRequestPatch::HttpRequestPatch(const EquipmentId &id, const std::string &url, INT m_timeOut, const json_spirit::mValue& value)
	: HttpRequest(id, url, m_timeOut)
	, m_patchBuffer(json_spirit::write_string(value))
{
}
CURL* HttpRequestPatch::start(const std::string &baseUrl, const std::string &apiKey, CURLM* cmh)
{
	try
	{
		HttpRequest::start(baseUrl, apiKey, cmh);

		std::string APIKey =  "X-API-Key:" + apiKey;

		m_headers = curl_slist_append(m_headers, APIKey.c_str());
		if( !m_headers )
			throw ErrorCurlMessage::create("ErrorCurlEasy in curl_slist_append()");

		m_headers = curl_slist_append(m_headers, "Content-Type: application/json");
		if( !m_headers )
			throw ErrorCurlMessage::create("ErrorCurlEasy in curl_slist_append()");

		m_headers = curl_slist_append(m_headers, "Accept: application/json");
		if( !m_headers )
			throw ErrorCurlMessage::create("ErrorCurlEasy in curl_slist_append()");

		CURLcode res;
		res = curl_easy_setopt(m_ceh, CURLOPT_HTTPHEADER, m_headers);
		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_HTTPHEADER;

		/* patch method */
		curl_easy_setopt(m_ceh, CURLOPT_CUSTOMREQUEST, "PATCH");
 		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, PATCH)") % CURLOPT_CUSTOMREQUEST;

		/* post binary data */
		curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDS, m_patchBuffer.c_str());
 		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDS % m_patchBuffer;

		/* set the size of the postfields data */
		curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDSIZE, m_patchBuffer.length());
		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDSIZE % m_patchBuffer.length();

		CURLMcode resMulti = curl_multi_add_handle(cmh, m_ceh);
		if( resMulti != CURLM_OK)
			throw ErrorCurlMulti::create(resMulti, "curl_multi_add_handle()");

		return m_ceh;
	}
	catch(const std::exception&)
	{
		if( !m_headers )
			curl_slist_free_all(m_headers); /* free the header list */

		Interface::global().eventManager.pushEvent(new EventHttpResponse(m_id, std::current_exception()) );
		return 0;
	}

}
void HttpRequestPatch::pushEventHttpResponse(CURLM* cmh, CURLcode result)
{
	curl_slist_free_all(m_headers); /* free the header list */
	HttpRequest::pushEventHttpResponse(cmh, result);
}

HttpRequestDelete::HttpRequestDelete(const EquipmentId &id, const std::string &url, INT m_timeOut)
	: HttpRequestGet(id, url, m_timeOut)
{
	m_verb = "DELETE";
}
}}