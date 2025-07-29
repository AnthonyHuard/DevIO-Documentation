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
#include "ActionHttp.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace LoRaWANIE {

// class ActionHttp

ActionHttp::ActionHttp(Equipment & equipment, const std::string &url, s_DEVICE_INFO deviceInfo)
	: Action( equipment)
	, m_url(url)
	, m_retry(0)
	, m_deviceInfo(deviceInfo)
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
	m_responseValue = event.jsonValue();

	if (event.hasError() || m_httpStatus == 0)
	{
		if (++m_retry <= m_equipment.getRetryMax())
			return start();
		else
			m_equipment.unsollicitedDisconnect();
	}

	return Completed;
}


ActionHttpGet::ActionHttpGet(Equipment & equipment, const std::string &url, s_DEVICE_INFO deviceInfo)
	: ActionHttp( equipment, url, deviceInfo)
{
}

Action::Result ActionHttpGet::start()
{
	if ( !checkEquipmentConnected() )
	{
		return Failed;
	}

	Interface::global().httpClient().AsyncGET(m_equipment.id, m_url, m_equipment.getTimeOut());
	return StillActive;
}

ActionHttpPost::ActionHttpPost(Equipment & equipment, const std::string &url, const json_spirit::mValue& value, s_DEVICE_INFO deviceInfo)
	: ActionHttp( equipment, url, deviceInfo)
	, m_postValue(value)
{
}

Action::Result ActionHttpPost::start()
{
	if ( !checkEquipmentConnected() )
	{
		return Failed;
	}

	Interface::global().httpClient().AsyncPOST(m_equipment.id, m_url, m_equipment.getTimeOut(), m_postValue);
	return StillActive;
}

ActionHttpPut::ActionHttpPut(Equipment & equipment, const std::string &url, const json_spirit::mValue& value, s_DEVICE_INFO deviceInfo)
	: ActionHttp( equipment, url, deviceInfo)
	, m_putValue(value)
{
}

Action::Result ActionHttpPut::start()
{
	if ( !checkEquipmentConnected() )
	{
		return Failed;
	}

	Interface::global().httpClient().AsyncPUT(m_equipment.id, m_url, m_equipment.getTimeOut(), m_putValue);
	return StillActive;
}

} }