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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 251)
#endif

#include "stdafx.h"
#include "ActionHttp.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace GeneriqueIE {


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
	m_responseValue = event.responseValue();

	if (event.hasError() || m_httpStatus == 0)
	{
		if (++m_retry <= m_equipment.getRetryMax())
			return start();
		else if(_stricmp (Interface::global().mode().c_str(),"ATLANTIC") == 0)
			m_equipment.unsollicitedDisconnect();
	}

	return Completed;
}


ActionHttpGet::ActionHttpGet(Equipment & equipment, const std::string &url,const std::string &contentType, const std::string& token, 
	const std::string& uniqId, const std::string& entity)
	: ActionHttp( equipment, url)
	, m_contentType(contentType)
	, m_token(token)
	, m_uniqId(uniqId)
	, m_entity(entity)
{
}

Action::Result ActionHttpGet::start()
{
	if ( !checkEquipmentConnected() )
	{
		return Failed;
	}

	Interface::global().httpClient().AsyncGET(m_equipment.id, m_url, m_equipment.getTimeOut(),m_contentType, m_token, m_uniqId, m_entity);
	return StillActive;
}


ActionHttpPost::ActionHttpPost(Equipment & equipment, const std::string &url, const std::string &value,const std::string &contentType, bool getToken, const std::string& token, 
	const std::string& uniqId, const std::string& entity)
	: ActionHttp( equipment, url)
	, m_postValue(value)
	, m_contentType(contentType)
	, m_token(token)
	, m_uniqId(uniqId)
	, m_getToken(getToken)
	, m_entity(entity)
{
}


Action::Result ActionHttpPost::start()
{
	if ( !checkEquipmentConnected() )
	{
		return Failed;
	}

	Interface::global().httpClient().AsyncPOST(m_equipment.id, m_url, m_equipment.getTimeOut(), m_postValue, m_contentType, m_getToken, m_token, m_uniqId, m_entity);
	return StillActive;
}
} }