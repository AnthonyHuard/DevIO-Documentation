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

#include "stdafx.h"
#include "ActionConnect.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {


	// class ActionReadDateTime
ActionReadDateTime::ActionReadDateTime(Equipment & equipment)
	: Action(equipment)
{
}

std::string ActionReadDateTime::traceName() const
{
	return "reading date/time equipment";
}

void ActionReadDateTime::clean()
{
	Action::clean();
}

Action::Result ActionReadDateTime::start()
{
	std::string xmlRequest = "<cmd action=\"read_date_time\" lang = \"E\" date_format=\"2\" time_format=\"1\"/>";
	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", xmlRequest), this, &ActionReadDateTime::subActionHttpPostCompleted);
}

Action::Result ActionReadDateTime::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 200)
	{
		return Failed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): subActionHttpPostCompleted with response(%s)") % m_equipment.id % subAction.xmlResponse().c_str();
	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	std::string xmlError;

	if (checkXmlError(xmlDoc, xmlError) == Failed)
	{
		return Failed;
	}

	xmlNodePtr pXmlRootNode = xmlDocGetRootElement(xmlDoc);

	bool result = getTimeInfos(pXmlRootNode);
	xmlFreeDoc(xmlDoc);
	xmlCleanupParser();

	if (result)
		return Completed;
	else
		return Failed;
}

bool ActionReadDateTime::getTimeInfos(xmlNode* pXmlRootNode)
{
	std::string sTimeZone, sDayLight;

	for (xmlNode *psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_TIME_ZONE))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			sTimeZone = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_DAY_LIGHTS))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			sDayLight = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
	}

	if (sTimeZone.length() == 0 || sDayLight.length() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): TimeZone/DayLightSavings not Found !") % m_equipment.id;
		return false;
	}

	INT timeZone = 0;
	INT dayLight = 0;

	if (StringToValue<INT>(sTimeZone.c_str(), timeZone) && StringToValue<INT>(sDayLight.c_str(), dayLight))
	{
		m_equipment.setTimeZone(timeZone);

		if(dayLight)
			m_equipment.setDayLight(true);
		else
			m_equipment.setDayLight(false);

		return true;
	}

	return false;
}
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
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	else if (!m_equipment.setEquipmentParameters(m_connectRequest.data()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Equipment Parameters") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	return startSubAction(new ActionReadDateTime(m_equipment), this, &ActionConnect::subActionReadDateTimeCompleted);
}

Action::Result ActionConnect::subActionReadDateTimeCompleted(Result subActionResult, ActionReadDateTime & subAction)
{
	if (subActionResult == Failed)
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	}
	else
	{
		m_equipment.setConnected(true);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	}

	return subActionResult;
}

} }
