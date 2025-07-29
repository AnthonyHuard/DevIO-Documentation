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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionHttp.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace PhabitatIE
{
	
// class ActionHttp

ActionHttp::ActionHttp(Equipment & equipment, const std::string &url)
	: Action( equipment)
	, m_url(url)
	, m_retry(0)
{
}

std::string ActionHttp::traceName() const
{
	return "Http request";
}

Action::Result ActionHttp::processEvent(const EventHttpResponse & event)
{
	m_error = event.error();
	m_httpStatus = event.httpStatus();
	m_responseValue = event.response();

	if (event.hasError() || m_httpStatus == 0)
	{
		if (++m_retry <= m_equipment.getRetryMax())
			return start();
		else
			m_equipment.unsollicitedDisconnect();
	}

	return Completed;
}


ActionHttpGet::ActionHttpGet(Equipment & equipment, const std::string &url)
	: ActionHttp( equipment, url)
{
}

Action::Result ActionHttpGet::start()
{
	Interface::global().httpClient().AsyncGET(m_equipment.id, m_url, m_equipment.getTimeOut());
	return StillActive;
}


ActionHttpPost::ActionHttpPost(Equipment & equipment, const std::string &url, const std::string& body, bool isEncoded, const std::string& cookieC3auth, bool bearer)
	: ActionHttp( equipment, url)
	, m_postValue(body)
	, m_encoded(isEncoded)
	, m_bearer(bearer)
	, m_cookieC3auth(cookieC3auth)
{
}


Action::Result ActionHttpPost::start()
{
	Interface::global().httpClient().AsyncPOST(m_equipment.id, m_url, m_equipment.getTimeOut(), m_postValue, m_encoded, m_cookieC3auth, m_bearer);
	return StillActive;
}
}}