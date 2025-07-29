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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251)
#endif

#include "stdafx.h"
#include "HttpRequest.h"
#include "Interface.h"
#include "ErrorCurl.h"
#include "EventHttpResponse.h"

namespace DevIO { namespace nexcapIE {

HttpRequest::HttpRequest(const EquipmentId &id, const std::string &url, INT timeOut, HttpRequest::Ptr next)
	: m_id(id)
	, m_url(url)
	, m_timeOut(timeOut)
	, m_ceh(0)
	, m_nextRequest(next)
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
	if (!m_ceh)
		throw ErrorCurlMessage::create("ErrorCurlEasy in curl_easy_init()");

	std::string userPwd = "";
	if (m_url != (Interface::global().ssoBrokerUrl() + "/as/token.oauth2"))
	{
		userPwd = Interface::global().user();
		userPwd += ":";

		try
		{
			char pwd[256];
			std::string password = "";
			if (DevIOKitUnscrambleText64(Interface::global().pwd().c_str(), pwd, 256) == DEVIO_OK)
				password = pwd;

			userPwd += password;
		}
		catch (ServNT::Error& ex)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n PWD : password unscramble Error -> %s")
				% ex;
		}
	}

	CURLcode res;
	res = curl_easy_setopt(m_ceh, CURLOPT_URL, m_url.c_str());
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_URL % m_url;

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

	if (Interface::global().OAuth2())
	{
		res = curl_easy_setopt(m_ceh, CURLOPT_HTTPAUTH, CURLAUTH_ANYSAFE);
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_HTTPAUTH %CURLAUTH_ANYSAFE;
	}
	else
	{
		res = curl_easy_setopt(m_ceh, CURLOPT_HTTPAUTH, CURLAUTH_BASIC);
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_HTTPAUTH %CURLAUTH_BASIC;
	}

	if (!userPwd.empty())
	{
		res = curl_easy_setopt(m_ceh, CURLOPT_USERPWD, userPwd.c_str());
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_USERPWD % userPwd;
	}	

	res = curl_easy_setopt(m_ceh, CURLOPT_SSL_VERIFYPEER, 0L); // arrêter CURL de vérifier le certificat ou utilisation de (CURLOPT_CAINFO/CURLOPT_CAPATH)
	if (res != CURLE_OK)
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_SSL_VERIFYPEER;

	res = curl_easy_setopt(m_ceh, CURLOPT_SSL_VERIFYHOST, 0L);
	if (res != CURLE_OK)
		throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_SSL_VERIFYHOST;

	if (Interface::global().OAuth2() && !Interface::global().oauth2Certificate().empty() && m_url == (Interface::global().ssoBrokerUrl() + "/as/token.oauth2"))
	{
		std::string sslCert = Interface::global().oauth2Certificate();
		res = curl_easy_setopt(m_ceh, CURLOPT_SSLCERT, sslCert.c_str());
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_SSLCERT;

		std::string sslCertKey = Interface::global().oauth2CertKey();
		if (!sslCertKey.empty())
		{
			res = curl_easy_setopt(m_ceh, CURLOPT_SSLKEY, sslCertKey.c_str());
			if (res != CURLE_OK)
				throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_SSLKEY;
		}

		std::string sslCertPassword = Interface::global().oauth2CertPassword();
		if (!sslCertPassword.empty())
		{
			std::string password = "";
			try
			{
				char pwd[256];				
				if (DevIOKitUnscrambleText64(sslCertPassword.c_str(), pwd, 256) == DEVIO_OK)
					password = pwd;
			}
			catch (ServNT::Error& ex)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n KEYPASSWD : password unscramble Error -> %s")
					% ex;
			}

			res = curl_easy_setopt(m_ceh, CURLOPT_KEYPASSWD, password.c_str());
			if (res != CURLE_OK)
				throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_KEYPASSWD;
		}
	}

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
		if ( ct != nullptr)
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

void HttpRequest::setHeader(const std::string& key, const std::string& value)
{
	setHeader(key + ": " + value);
}

void HttpRequest::setHeader(const std::string& keyValue)
{
	m_headers = curl_slist_append(m_headers, keyValue.c_str());
	if (!m_headers)
		throw ErrorCurlMessage::create("ErrorCurlEasy in curl_slist_append()");
}

void HttpRequest::headerRemove(const std::string& key)
{
	curl_slist* newlist = 0;
	curl_slist* p = m_headers;
	while (p != 0)
	{
		if (strstr(p->data, key.c_str()) != p->data)
			newlist = curl_slist_append(newlist, p->data);

		p = p->next;
	}

	curl_slist_free_all(m_headers);
	m_headers = newlist;
}

size_t HttpRequest::WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
	HttpRequest* pHttpRequest = static_cast<HttpRequest*>(userp);
	pHttpRequest->m_bufferResponse.append((char*)contents, size * nmemb);
	return size * nmemb;
}

int HttpRequest::DebugCallback(CURL *ceh, curl_infotype itype, char *msg, size_t len, void *userp)
{
	if(itype > 4)
		return 0;

	std::string t(msg, len);

	while (t.size() > 0 && std::string("\n\r").find( t[t.size() - 1] ) != std::string::npos)
		t.erase(t.size()-1);

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n HttpRequest Debug %d: %s") % itype % t.c_str();

	return 0;
}


HttpRequestGet::HttpRequestGet(const EquipmentId &id, const std::string &url, INT m_timeOut, const std::string &signature, HttpRequest::Ptr next)
	: HttpRequest(id, url, m_timeOut, next)
	, m_signature(signature)
{
}

CURL* HttpRequestGet::start(CURLM* cmh)
{
	try
	{
		HttpRequest::start(cmh);
		setHeader("Content-Type: application/json");
		setHeader("Accept: application/json");
		if (!m_signature.empty()) setHeader("signature", m_signature);

		CURLcode res;
		res = curl_easy_setopt(m_ceh, CURLOPT_HTTPHEADER, m_headers);
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_HTTPHEADER;

		CURLMcode resMulti = curl_multi_add_handle(cmh, m_ceh);
		if( resMulti != CURLM_OK)
			throw ErrorCurlMulti::create(resMulti, "curl_multi_add_handle()");

		return m_ceh;
	}
	catch(const std::exception&)
	{
		Interface::global().eventManager.pushEvent(new EventHttpResponse(m_id, std::current_exception()) );
		return 0;
	}

}

HttpRequestPost::HttpRequestPost(const EquipmentId &id, const std::string &url, INT m_timeOut, const std::string& value, const std::string& ssoValue, const std::string &signature, HttpRequest::Ptr next)
	: HttpRequest(id, url, m_timeOut, next)
	, m_postBuffer(value)
	, m_ssoPostBuffer(ssoValue)
	, m_signature(signature)
{
}

CURL* HttpRequestPost::start(CURLM* cmh)
{
	try
	{
		HttpRequest::start(cmh);
		CURLcode res;
		/* post binary data */
		if (!m_postBuffer.empty())
		{
			setHeader("Content-Type: application/json");
			setHeader("Accept: application/json");
			if (!m_signature.empty()) setHeader("signature", m_signature);

			res = curl_easy_setopt(m_ceh, CURLOPT_HTTPHEADER, m_headers);
			if (res != CURLE_OK)
				throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_HTTPHEADER;

			res = curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDS, m_postBuffer.c_str());
			if (res != CURLE_OK)
				throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDS % m_postBuffer;

			/* set the size of the postfields data */
			curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDSIZE, m_postBuffer.length());
			if (res != CURLE_OK)
				throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDSIZE % m_postBuffer.length();
		}
		
		if(m_postBuffer.empty() && Interface::global().OAuth2() && !m_ssoPostBuffer.empty())
		{
			setHeader("Content-Type: application/x-www-form-urlencoded");

			res = curl_easy_setopt(m_ceh, CURLOPT_HTTPHEADER, m_headers);
			if (res != CURLE_OK)
				throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_HTTPHEADER;

			res = curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDS, m_ssoPostBuffer.c_str());
			if (res != CURLE_OK)
				throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDS % m_ssoPostBuffer;

			/* set the size of the postfields data */
			curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDSIZE, m_ssoPostBuffer.length());
			if (res != CURLE_OK)
				throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDSIZE % m_ssoPostBuffer.length();
		}
	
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

HttpRequestPut::HttpRequestPut(const EquipmentId &id, const std::string &url, INT m_timeOut, const std::string& value, const std::string & signature, HttpRequest::Ptr next)
	: HttpRequest(id, url, m_timeOut, next)
	, m_putBuffer(value)
	, m_signature(signature)
{
}

CURL* HttpRequestPut::start(CURLM* cmh)
{
	try
	{
		HttpRequest::start(cmh);

		setHeader("Content-Type: application/json");
		setHeader("Accept: application/json");
		if (!m_signature.empty()) setHeader("signature", m_signature);

		CURLcode res;
		res = curl_easy_setopt(m_ceh, CURLOPT_HTTPHEADER, m_headers);
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s)") % CURLOPT_HTTPHEADER;

		/* post binary data */
		res = curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDS, m_putBuffer.c_str());
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDS % m_putBuffer;

		/* set the size of the postfields data */
		curl_easy_setopt(m_ceh, CURLOPT_POSTFIELDSIZE, m_putBuffer.length());
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_POSTFIELDSIZE % m_putBuffer.length();

		curl_easy_setopt(m_ceh, CURLOPT_CUSTOMREQUEST, "PUT"); /* !!! */
		if (res != CURLE_OK)
			throw ErrorCurlEasy::create(res, "curl_easy_setopt(%s, %s)") % CURLOPT_CUSTOMREQUEST % "PUT";

		CURLMcode resMulti = curl_multi_add_handle(cmh, m_ceh);
		if (resMulti != CURLM_OK)
			throw ErrorCurlMulti::create(resMulti, "curl_multi_add_handle()");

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