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

#include "stdafx.h"
#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitXmlTimeZone.h"

namespace DevIO { namespace PhabitatIE
{
// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::start()
{

	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);

	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}
	else
	{
		//Get session token.
		json_spirit::mObject authentification_data;
		authentification_data["password"]	= Interface::global().pwd();
		authentification_data["username"]	= Interface::global().email();
		
		std::string s_authentification_data = json_spirit::write_string( (const json_spirit::mValue &)authentification_data);
		return startSubAction( new ActionHttpPost(m_equipment,Interface::global().baseUrl() + "api/v1/authn", s_authentification_data), this, &ActionConnect::subActionHttpSessionTokenCompleted);
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionConnect::subActionHttpSessionTokenCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpSessionTokenCompleted HTTP Fail") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if (subAction.httpStatus() != 200 )
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = httpStatusToDevioStatus(subAction.httpStatus());
		return Failed;
	}

	json_spirit::mValue m_responseValue;
	if(subAction.responseValue().length())
	{
		json_spirit::read_string(subAction.responseValue(), m_responseValue);
	}

	if(m_responseValue.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subAction.responseValue() not a JSON") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mObject obj = m_responseValue.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) JSON Object null") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	//Récupération de la sessionToken reçu dans le body de la repense.
	json_spirit::mObject::const_iterator itToken = obj.find("sessionToken");
	if (itToken == obj.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) sessionToken not found") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	std::string sessionToken = itToken->second.get_str();
	if (sessionToken.length())
	{
		//Get SAML Response.
		return startSubAction( new ActionHttpGet(m_equipment,Interface::global().baseUrl() + Interface::global().authMethod() + Interface::global().appId() + "/sso/saml?onetimetoken=" + sessionToken), this, &ActionConnect::subActionHttpGetCompleted);
	}

	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
}
std::string url_encode(const std::string & samlResponse_encode) 
{
	CURL* c = curl_easy_init();
    char* encoded = curl_easy_escape(c, samlResponse_encode.c_str(), 0);
    std::string s_encoded = encoded;
    curl_free(encoded);
    curl_easy_cleanup(c);
    return s_encoded;
}

std::string str_decode(const std::string &samlResponse_decode)
{
	std::string result = samlResponse_decode;
	boost::regex e("&#x([0-9a-f][0-9a-f]);");
	boost::cmatch what;
	result.begin(); // Pour verrouiller la chaine
	while (boost::regex_search(result.c_str(), what, e))
	{
		char *pt = 0;
		const char *a1 = what[0].first;
		const char *a2 = what[0].second;
		std::string hexValue(what[1].first, what[1].second);
		char fieldValue = (char)strtol(hexValue.c_str(),&pt, 16);

		std::string tmp = std::string(result.c_str(), what[0].first);
		tmp += fieldValue;
		tmp += std::string(what[0].second);
		result = tmp;
		result.begin(); // Pour verrouiller la chaine
	}

	return result;
}
Action::Result ActionConnect::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetCompleted HTTP Fail") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if (subAction.httpStatus() != 200 )
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = httpStatusToDevioStatus(subAction.httpStatus());
		return Failed;
	}

	std::string responseValue = subAction.responseValue();
	//Valeur récupérée dans la balise <form id="appForm">, décodée en UTF-8
	const boost::regex envUrlResponseFilter("<form id=\\W?appForm\\W? action=\\W?([A-Za-z0-9 .*+?^#;&$_-]+)\\W? \\D+>");
	boost::smatch whatUrl;
	std::string envUrl;
	if (boost::regex_search(responseValue, whatUrl, envUrlResponseFilter ) )
	{
		envUrl = whatUrl[1].str();
	}

	std::string utf8_envUrl = str_decode(envUrl);
	//Valeur récupérée dans la balise <input name="SAMLResponse">, décodée en UTF-8 et URL encodée
	const boost::regex SAMLResponseFilter("<input name=\\W?SAMLResponse\\W?\\D+ value=\\W?([A-Za-z0-9 .*+?^#;&$]+)\\W?\\/>");
	boost::smatch what;
	std::string samlResponse;
	if (boost::regex_search(responseValue, what, SAMLResponseFilter ) )
	{
		samlResponse = what[1].str();
	}

	std::string utf8_samlResponse = str_decode(samlResponse);
	std::string url_samlResponse = url_encode (utf8_samlResponse);
	if (url_samlResponse.length())
		return startSubAction( new ActionHttpPost(m_equipment,utf8_envUrl.empty()? Interface::global().envUrl():utf8_envUrl,"SAMLResponse="+url_samlResponse, true), this, &ActionConnect::subActionHttpC3authCookieCompleted);

	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
}
Action::Result ActionConnect::subActionHttpC3authCookieCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpC3authCookieCompleted HTTP Fail") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if (subAction.httpStatus() != 200 )
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = httpStatusToDevioStatus(subAction.httpStatus());
		return Failed;
	}

	// Le cookie c3auth obtenu en réponse
	const boost::regex cookieResponseFilter("(c3auth=[a-z0-9]+)\\;");
	boost::smatch what;
	std::string cookieResponse;
	std::string c3auth;
	std::string responseValue = subAction.responseValue();
	bool bearer = false;
	if (boost::regex_search(responseValue, what, cookieResponseFilter ) )
	{
		c3auth = what[1].str();
	}
	else
	{
		json_spirit::mValue loginResponse;
		json_spirit::read_string(responseValue, loginResponse);
		if (loginResponse.type() == json_spirit::obj_type && loginResponse.get_obj().find("access_token") != loginResponse.get_obj().end())
		{
			c3auth = loginResponse.get_obj()["access_token"].get_str();
			bearer = true;
		}
	}
	
	if (c3auth.length())
	{
		m_equipment.setC3auth(c3auth, bearer);
		m_equipment.setConnected(true);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpC3authCookieCompleted cookie c3auth not found in response") % m_equipment.id;
	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
}
}}