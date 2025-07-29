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
#include "ActionReadStoreSchedule.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {


// class ActionReadStoreSchedule

ActionReadStoreSchedule::ActionReadStoreSchedule(Equipment & equipment)
	: ActionReadPlanningCommun(equipment)
{
}

std::string ActionReadStoreSchedule::traceName() const
{
	return "reading Store Schedule";
}

Action::Result ActionReadStoreSchedule::start()
{
	if (!checkEquipmentConnected())
	{
		return Failed;
	}

	std::stringstream ss;
	ss << "<cmd action= \"read_store_schedule\" time_format=\"1\" lang = \"E\" date_format=\"2\" time_format=\"1\" />";

	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", ss.str()), this, &ActionReadStoreSchedule::subActionHttpPostCompleted);
}

Action::Result ActionReadStoreSchedule::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (checkHttpRespnse(subActionResult, subAction) == Failed)
	{
		return Failed;
	}

	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	xmlNodePtr pXmlRootNode = xmlDocGetRootElement(xmlDoc);

	for (xmlNode *psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_DAYS))
		{
			if (parseXmlNodeDays(psNode))
			{
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Completed;
			}
		}
	}

	xmlFreeDoc(xmlDoc);
	xmlCleanupParser();
	return Failed;
}

bool ActionReadStoreSchedule::parseXmlNodeDays(xmlNode* nodeDays)
{
	for (xmlNode *psNode = nodeDays->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_DAY) )
		{
			if (!parseXmlNodeDay(psNode))
				return false;
		}
	}

	return true;
}
bool ActionReadStoreSchedule::parseXmlNodeDay(xmlNode* nodeDays)
{
	if (xmlGetProp(nodeDays, BAD_CAST XML_ATTRIBUT_VALUE) == NULL || xmlGetProp(nodeDays, BAD_CAST XML_ATTRIBUT_ID) == NULL)
		return false;

	std::string id = DevIO::kit::UTF8Toisolat1(xmlGetProp(nodeDays, BAD_CAST XML_ATTRIBUT_ID));
	std::string openHour, openMinute, closeHour,closeMinute;
	StoreScheduleInfos storeInfos;

	for (xmlNode *psNode = nodeDays->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_OPEN))
		{
			for (xmlNode *psNode2 = psNode->children; psNode2 != 0; psNode2 = psNode2->next)
			{
				if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_HOUR))
				{
					if (xmlNodeGetContent(psNode2) == NULL)
						return false;

					openHour = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
				}

				if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_MINUTE))
				{
					if (xmlNodeGetContent(psNode2) == NULL)
						return false;

					openMinute = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
				}
			}
		}

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_CLOSE))
		{
			for (xmlNode *psNode2 = psNode->children; psNode2 != 0; psNode2 = psNode2->next)
			{
				if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_HOUR))
				{
					if (xmlNodeGetContent(psNode2) == NULL)
						return false;

					closeHour = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
				}

				if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_MINUTE))
				{
					if (xmlNodeGetContent(psNode2) == NULL)
						return false;

					closeMinute = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
				}
			}
		}
	}

	if (StringToValue<UINT>(id.c_str(), storeInfos.m_DayId) && StringToValue<UINT>(openHour.c_str(), storeInfos.m_openHour) && StringToValue<UINT>(openMinute.c_str(), storeInfos.m_openMinute) &&
		StringToValue<UINT>(closeHour.c_str(), storeInfos.m_closeHour) && StringToValue<UINT>(closeMinute.c_str(), storeInfos.m_closeMinute) )
	{
		m_vStoreScheduleInfos.push_back(storeInfos);
		return true;
	}
	else
			return false;
}

} }
