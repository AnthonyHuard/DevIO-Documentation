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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "HttpClient.h"
#include "Interface.h"
#include "ErrorCurl.h"

namespace DevIO { namespace LoRaWANIE {

//-----------------------------------------------------------------------------
// class GlobalCurlInitializer
//-----------------------------------------------------------------------------
GlobalCurlInitializer::GlobalCurlInitializer()
{
	CURLcode res = curl_global_init(CURL_GLOBAL_ALL);
	if( res != CURLE_OK )
		throw ErrorCurlEasy::create(res, "curl_global_init(CURL_GLOBAL_ALL)");
}

GlobalCurlInitializer::~GlobalCurlInitializer()
{
	curl_global_cleanup();
}

//-----------------------------------------------------------------------------
// class MultiCurlInitializer
//-----------------------------------------------------------------------------
MultiCurlInitializer::MultiCurlInitializer(CURLM*& cmh)
	: m_cmh(cmh)
{
	m_cmh = curl_multi_init();
	if( !m_cmh )
		throw ErrorCurlMessage::create("ErrorCurlMulti in curl_multi_init()");
}

MultiCurlInitializer::~MultiCurlInitializer()
{
	curl_multi_cleanup(m_cmh);
}

//-----------------------------------------------------------------------------
// class HttpClient
//-----------------------------------------------------------------------------
HttpClient::HttpClient(const std::string &baseUrl, const std::string &user, const std::string &pwd)
	: m_baseUrl(baseUrl)
	, m_user(user)
	, m_pwd(pwd)
	, m_cmh(0)
	, m_stopping(false)
	, m_globalCurlInitializer()
	, m_multiCurlInitializer(m_cmh)
{
	m_httpProcessingThread.start(this, &HttpClient::httpProcessing);
}

HttpClient::~HttpClient()
{
	m_stopping = true;
	m_httpProcessingThread.wait();
}

void HttpClient::AsyncGET(const EquipmentId &id, const std::string &url, INT timeOut) volatile
{
	std::string fullUrl = Interface::global().baseUrl();
	fullUrl += url;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n AsyncGET(%s, %s)") % id % fullUrl;
	HttpRequest::Ptr httpRequest = HttpRequest::Ptr ( new HttpRequestGet(id, url, timeOut) );
	pushRequestToDo(httpRequest);
}

void HttpClient::AsyncPOST(const EquipmentId &id, const std::string &url, INT timeOut, const json_spirit::mValue& value) volatile
{
	std::string fullUrl = Interface::global().baseUrl();
	fullUrl += url;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n AsyncPOST(%s, %s) JSONValue:\n%s") % id % fullUrl % jsonText(value);
	HttpRequest::Ptr httpRequest = HttpRequest::Ptr ( new HttpRequestPost(id, url, timeOut, value) );
	pushRequestToDo(httpRequest);
}

void HttpClient::AsyncPUT(const EquipmentId &id, const std::string &url, INT timeOut, const json_spirit::mValue& value) volatile
{
	std::string fullUrl = Interface::global().baseUrl();
	fullUrl += url;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n AsyncPUT(%s, %s) JSONValue:\n%s") % id % fullUrl % jsonText(value);
	HttpRequest::Ptr httpRequest = HttpRequest::Ptr ( new HttpRequestPut(id, url, timeOut, value) );
	pushRequestToDo(httpRequest);
}

volatile DevIOMutex & HttpClient::mutex() volatile
{
	return m_httpQueueMutex;
}

std::string HttpClient::jsonText(const json_spirit::mValue& value)
{
	return jsonText(value, Interface::global().logPretty());
}

std::string HttpClient::jsonText(const json_spirit::mValue& value, bool pretty)
{
	try 
	{
		return json_spirit::write_string( value, pretty ? json_spirit::pretty_print : json_spirit::none );
    } 
	catch(const std::exception&) 
	{
		return "";
    }	
}

void HttpClient::pushRequestToDo(HttpRequest::Ptr pRequest) volatile
{
	HttpClient::Locked selfLocked(this);
	selfLocked->m_requestToDo.push( pRequest );
}

HttpRequest::Ptr HttpClient::pullRequestToDo() volatile
{
	HttpClient::Locked selfLocked(this);

	HttpRequest::Ptr pRequest;

	if ( !selfLocked->m_requestToDo.empty() )
	{
		pRequest = selfLocked->m_requestToDo.front();
		selfLocked->m_requestToDo.pop();
	}

	return pRequest;
}

void HttpClient::pushEventHttpResponse(CURL* ceh, CURLcode result)
{
	RequestMap::iterator ii = m_requestPending.find(ceh);

	if (ii == m_requestPending.end())
		return;

	ii->second->pushEventHttpResponse(m_cmh, result);
	m_requestPending.erase(ii);
}

DWORD HttpClient::httpProcessing(LPVOID unused)
{
	try
	{
		do
		{
			while ( HttpRequest::Ptr httpRequest = pullRequestToDo() )
			{
				CURL* ceh = httpRequest->start(m_baseUrl, m_user, m_pwd, m_cmh);
				if( ceh )
					m_requestPending.insert( std::make_pair(ceh, httpRequest) );
			}

			/* set a suitable timeout to play around with */ 
			struct timeval timeout;
			timeout.tv_sec = 1;
			timeout.tv_usec = 0;

			long curl_timeo = -1;

			CURLMcode res = curl_multi_timeout(m_cmh, &curl_timeo);
			if (res != CURLM_OK)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ErrorCurlMulti in curl_multi_timeout() : (%s)") % curl_multi_strerror(res);
			}
			else
			{
				timeout.tv_sec = curl_timeo / 1000;

				if(timeout.tv_sec > 1)
					timeout.tv_sec = 1;
				else
					timeout.tv_usec = (curl_timeo % 1000) * 1000;
			}
		
			fd_set fdread;
			fd_set fdwrite;
			fd_set fdexcep;
			int maxfd = -1;
			int rc = 0;

			FD_ZERO(&fdread);
			FD_ZERO(&fdwrite);
			FD_ZERO(&fdexcep);

			res = curl_multi_fdset(m_cmh, &fdread, &fdwrite, &fdexcep, &maxfd );
			if (res != CURLM_OK)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ErrorCurlMulti in curl_multi_fdset() : (%s)") % curl_multi_strerror(res);
				Sleep(100);
			}
			else
			{
				if( maxfd == -1 )
					Sleep(100);
				else
					rc = select(0, &fdread, &fdwrite, &fdexcep, &timeout);
			}

			switch(rc)
			{
			case SOCKET_ERROR:
				{
					ErrorCurlSystem e = ErrorCurlSystem::create( WSAGetLastError(), "select(%s)" ) % (maxfd+1);
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Select Error : %s") % e;
					break;
				}
			case 0:
			default:
				/* timeout or readable/writable sockets */
				int currentTransfer = 0;
				res = curl_multi_perform(m_cmh, &currentTransfer);

				if (res != CURLM_OK)
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ErrorCurlMulti in curl_multi_perform() : %s") % curl_multi_strerror(res);
				}
				else
				{
					int nbmsg;

					while (CURLMsg* msg = curl_multi_info_read(m_cmh, &nbmsg))
					{
						if (msg->msg == CURLMSG_DONE)
						{
							pushEventHttpResponse(msg->easy_handle, msg->data.result);
						}
					}
				}
				break;
			}
		}
		while ( !m_stopping  );

		CURLMcode res = curl_multi_cleanup(m_cmh);
		if (res != CURLM_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ErrorCurlMulti in curl_multi_cleanup() : %s") % curl_multi_strerror(res);
		}
	}
	catch (const ServNT::Error &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n HttpClient:: %s") % e;
		throw;
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n HttpClient:: %s") % e.what();
		throw;
	}

	return 0;
}

HttpClientWMC::HttpClientWMC(const std::string &baseUrl, const std::string &user, const std::string &pwd)
	: HttpClient(baseUrl, user, pwd)
{
}

void HttpClientWMC::pushEventHttpResponse(CURL* ceh, CURLcode result)
{
	RequestMap::iterator ii = m_requestPending.find(ceh);
	if (ii == m_requestPending.end())
		return;

	HttpRequest::Ptr pRequest = ii->second;
	m_requestPending.erase(ii);
	if (result != CURLE_OK)
	{
		pRequest->pushEventHttpResponse(m_cmh, result);
		return;
	}


	long status = 0;
	CURLcode res = curl_easy_getinfo(ceh, CURLINFO_RESPONSE_CODE, &status);
	if( res != CURLE_OK)
		throw ErrorCurlEasy::create(res, "curl_easy_getinfo(%s)") % CURLINFO_RESPONSE_CODE;

	if (status == 401 && pRequest->url() != "/gms/application/login")
	{
		HttpRequest::Ptr pLoginRequest = getLoginRequest(pRequest);
		pushRequestToDo(pLoginRequest);
		return;
	}
	else if (pRequest->url() == "/gms/application/login" && pRequest->nextRequest().get() != 0)
	{
		if (status == 201)
		{
			json_spirit::mValue loginResponse;
			json_spirit::read_string_or_throw(pRequest->bufferResponse(), loginResponse);

			json_spirit::mObject::iterator it = loginResponse.get_obj().find("expiredDate");
			if (it != loginResponse.get_obj().end())
				m_tokenExpiryDate = it->second.get_int64() / 1000;

			it = loginResponse.get_obj().find("token");
			m_token = it->second.get_str();

			it = loginResponse.get_obj().find("tokenType");
			m_tokenType = it->second.get_str();

			pRequest->nextRequest()->headerRemove("Authorization");
			pRequest->nextRequest()->setHeader("Authorization", m_tokenType + " " + m_token);
		}
		pushRequestToDo(pRequest->nextRequest());
		return;
	}

	pRequest->pushEventHttpResponse(m_cmh, result);
}

void HttpClientWMC::pushRequestToDo(HttpRequest::Ptr pRequest) volatile
{
	{
		HttpClientWMC::Locked selfLocked(this);
		time_t now = time(&now);
		if (selfLocked->m_token.empty() || selfLocked->m_tokenExpiryDate <= now)
		{
			pRequest = selfLocked->getLoginRequest(pRequest);
		}
	}

	HttpClient::pushRequestToDo(pRequest);
}

HttpRequest::Ptr HttpClientWMC::getLoginRequest(HttpRequest::Ptr next)
{
	json_spirit::mObject loginBody;
	loginBody["login"] = m_user;
	loginBody["password"] = m_pwd;
	return HttpRequest::Ptr( new HttpRequestPost(next->id(), "/gms/application/login", next->timeOut(), loginBody, next) );
}

void HttpClientWMC::AsyncGET(const EquipmentId &id, const std::string &url, INT timeOut) volatile
{
	std::string fullUrl = Interface::global().baseUrl();
	fullUrl += url;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n AsyncGET(%s, %s)") % id % fullUrl;
	HttpRequest::Ptr httpRequest = HttpRequest::Ptr ( new HttpRequestGet(id, url, timeOut) );
	{
	HttpClientWMC::Locked selfLocked(this);
	if (selfLocked->m_tokenType != "" && selfLocked->m_token != "")
		httpRequest->setHeader("Authorization", selfLocked->m_tokenType + " " + selfLocked->m_token);
	}
	pushRequestToDo(httpRequest);
}

void HttpClientWMC::AsyncPOST(const EquipmentId &id, const std::string &url, INT timeOut, const json_spirit::mValue& value) volatile
{
	std::string fullUrl = Interface::global().baseUrl();
	fullUrl += url;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n AsyncPOST(%s, %s) JSONValue:\n%s") % id % fullUrl % jsonText(value);
	HttpRequest::Ptr httpRequest = HttpRequest::Ptr ( new HttpRequestPost(id, url, timeOut, value) );
	{
	HttpClientWMC::Locked selfLocked(this);
	if (selfLocked->m_tokenType != "" && selfLocked->m_token != "")
		httpRequest->setHeader("Authorization", selfLocked->m_tokenType + " " + selfLocked->m_token);
	}
	pushRequestToDo(httpRequest);
}

void HttpClientWMC::AsyncPUT(const EquipmentId &id, const std::string &url, INT timeOut, const json_spirit::mValue& value) volatile
{
	std::string fullUrl = Interface::global().baseUrl();
	fullUrl += url;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n AsyncPUT(%s, %s) JSONValue:\n%s") % id % fullUrl % jsonText(value);
	HttpRequest::Ptr httpRequest = HttpRequest::Ptr ( new HttpRequestPut(id, url, timeOut, value) );
	{
	HttpClientWMC::Locked selfLocked(this);
	if (selfLocked->m_tokenType != "" && selfLocked->m_token != "")
		httpRequest->setHeader("Authorization", selfLocked->m_tokenType + " " + selfLocked->m_token);
	}
	pushRequestToDo(httpRequest);
}

}}