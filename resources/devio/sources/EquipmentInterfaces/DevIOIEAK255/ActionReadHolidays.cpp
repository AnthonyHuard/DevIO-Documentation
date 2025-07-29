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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadHolidays.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {


// class ActionReadHolidays

ActionReadHolidays::ActionReadHolidays(Equipment & equipment)
	: ActionReadPlanningCommun(equipment)
{
}

std::string ActionReadHolidays::traceName() const
{
	return "reading Holidays";
}

Action::Result ActionReadHolidays::start()
{
	if (!checkEquipmentConnected())
	{
		return Failed;
	}

	std::stringstream ss;
	ss << "<cmd action= \"read_holidays\" lang = \"E\" date_format=\"2\" time_format=\"1\"/>";

	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", ss.str()), this, &ActionReadHolidays::subActionHttpPostCompleted);
}

Action::Result ActionReadHolidays::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (checkHttpRespnse(subActionResult, subAction) == Failed)
	{
		return Failed;
	}

	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	xmlNodePtr pXmlRootNode = xmlDocGetRootElement(xmlDoc);

	std::string holidayCount;

	for (xmlNode *psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_HOLIDAYS_COUNT))
		{
			if (xmlNodeGetContent(psNode) == NULL)
			{
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}

			holidayCount = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_HOLIDAY))
		{
			if (holidayCount.length())
			{
				if (!parseXmlNodeHoliday(psNode))
				{
					xmlFreeDoc(xmlDoc);
					xmlCleanupParser();
					return Failed;
				}
			}
		}
	}

	xmlFreeDoc(xmlDoc);
	xmlCleanupParser();
	return Completed;
}

bool ActionReadHolidays::parseXmlNodeHoliday(xmlNode* holiday)
{
	std::string id, openHour, closeHour, startMonthDay, endMonthDay;
	HolidaysInfos holidayInfos;

	for (xmlNode *psNode = holiday->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_ID))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			id = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));

			if (!StringToValue<UINT>(id.c_str(), holidayInfos.m_id) )
				return false;
		}
		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_START))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			startMonthDay = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_END))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			endMonthDay = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_OPEN))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			openHour = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_CLOSE))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			closeHour = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_DESC))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			holidayInfos.m_desc = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
	}

	if (id.length())
	{
		if (getStartAndEndTime(openHour, closeHour, holidayInfos.m_openHour, holidayInfos.m_openMinute, holidayInfos.m_closeHour, holidayInfos.m_closeMinute) &&
			getStartAndEndTDate(startMonthDay, endMonthDay, holidayInfos.m_startMonth, holidayInfos.m_startDay, holidayInfos.m_endMonth, holidayInfos.m_endDay))
		{
			m_vHolidaysInfos.push_back(holidayInfos);
		}
		else
			return false;
	}
	else
		return false;

	return true;
}

} }
