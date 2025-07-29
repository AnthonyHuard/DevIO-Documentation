//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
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

namespace DevIO { namespace AK255IE {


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

CURL* HttpRequest::start(CURLM* cmh)
{
	m_ceh = curl_easy_init();
	if( !m_ceh )
		throw ErrorCurlMessage::create("ErrorCurlEasy in curl_easy_init()");

	CURLcode res;

	res = curl_easy_setopt(m_ceh, CURLOPT_URL, m_url.c_str());
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_URL % m_url;

	res = curl_easy_setopt(m_ceh, CURLOPT_SSL_VERIFYPEER, 0L);
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_SSL_VERIFYPEER;

	res = curl_easy_setopt(m_ceh, CURLOPT_SSL_VERIFYHOST, 0L);
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_SSL_VERIFYHOST;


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
		
		long upl = 0;
		res = curl_easy_getinfo(m_ceh, CURLINFO_REQUEST_SIZE, &upl);
		if( res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_getinfo(%s)") % CURLINFO_REQUEST_SIZE;

		double dnl = 0.0;
		res = curl_easy_getinfo(m_ceh, CURLINFO_SIZE_DOWNLOAD, &dnl);
		if( res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_getinfo(%s)") % CURLINFO_SIZE_DOWNLOAD;
		
		long hdr = 0;
		res = curl_easy_getinfo(m_ceh, CURLINFO_HEADER_SIZE, &hdr);
		if( res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_getinfo(%s)") % CURLINFO_HEADER_SIZE;

		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): REQUEST_SIZE = %ld, HEADER_SIZE = %ld, SIZE_DOWNLOAD = %ld") % m_id % upl % hdr % long(dnl);

		if ( ct != nullptr && boost::algorithm::icontains(ct, "text/html") )
		{
			Interface::global().eventManager.pushEvent(new EventHttpResponse(m_id, status, m_bufferResponse, upl, long(dnl) + hdr));
		}
		else
		{
			throw ErrorCurlMessage::create("Error Header Content Type %s") %ct;
		}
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
}

CURL* HttpRequestGet::start(CURLM* cmh)
{
	try
	{
		HttpRequest::start(cmh);

		CURLMcode res = curl_multi_add_handle(cmh, m_ceh);
		if( res != CURLM_OK)
			throw ErrorCurlMulti::create(res, "curl_multi_add_handle()");

		return m_ceh;
	}
	catch(const std::exception&)
	{
		Interface::global().eventManager.pushEvent(new EventHttpResponse(m_id, std::current_exception()) );
		return 0;
	}

}

HttpRequestPost::HttpRequestPost(const EquipmentId &id, const std::string &url, INT m_timeOut, const std::string& postXml)
	: HttpRequest(id, url, m_timeOut)
	, m_postXml(postXml)
{
}

CURL* HttpRequestPost::start(CURLM* cmh)
{
	try
	{
		HttpRequest::start(cmh);

		//m_headers = curl_slist_append(m_headers, "Content-Type: text/xml");
		m_headers = curl_slist_append(m_headers, "Content-Encoding: gzip");
		if( !m_headers )
			throw ErrorCurlMessage::create("ErrorCurlEasy in curl_slist_append()");

		CURLcode res;

		res = curl_easy_setopt(m_ceh, CURLOPT_HTTPHEADER, m_headers);
		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_HTTPHEADER;

		/* post binary data */
		curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDS, m_postXml.c_str());
 		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDS % m_postXml;

		/* set the size of the postfields data */
		curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDSIZE, m_postXml.length());
		if( res != CURLE_OK )
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDSIZE % m_postXml.length();

		curl_easy_setopt(m_ceh, CURLOPT_ENCODING, "gzip");
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_ENCODING;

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


HttpRequestPostAuth::HttpRequestPostAuth(const EquipmentId &id, const std::string &url, INT m_timeOut, const std::string& postXml, const std::string &User, const std::string &Pwd)
	: HttpRequestPost(id, url, m_timeOut, postXml)
	, m_user(User)
	, m_pwd(Pwd)
{
}

CURL* HttpRequestPostAuth::start(CURLM* cmh)
{
	try
	{
		HttpRequestPost::start(cmh);
		CURLcode res;

		std::string userPwd = m_user;
		userPwd += ":";
		userPwd += m_pwd;

		res = curl_easy_setopt(m_ceh, CURLOPT_HTTPAUTH, CURLAUTH_ANYSAFE);
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_HTTPAUTH % CURLAUTH_ANYSAFE;

		res = curl_easy_setopt(m_ceh, CURLOPT_USERPWD, userPwd.c_str());
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_USERPWD % userPwd;

		return m_ceh;
	}
	catch (const std::exception&)
	{
		if (!m_headers)
			curl_slist_free_all(m_headers); /* free the header list */

		Interface::global().eventManager.pushEvent(new EventHttpResponse(m_id, std::current_exception()));
		return 0;
	}
}

}}
