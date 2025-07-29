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
#include "ActionReadLighting.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {

// class ActionReadLighting

ActionReadLighting::ActionReadLighting(Equipment & equipment)
	: ActionReadPlanningCommun(equipment)
{
}

std::string ActionReadLighting::traceName() const
{
	return "reading Lighting";
}

Action::Result ActionReadLighting::start()
{
	if (!checkEquipmentConnected() )
	{
		return Failed;
	}

	std::string xmlRequest = "<cmd action=\"read_lighting\" lang = \"E\" date_format=\"2\" time_format=\"1\"/>";
	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", xmlRequest), this, &ActionReadLighting::subActionHttpPostCompleted);
}

Action::Result ActionReadLighting::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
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

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_DEVICE))
		{
			if (!parseXmlNodeDevice(psNode))
			{
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}
		}
	}

	xmlFreeDoc(xmlDoc);
	xmlCleanupParser();
	return Completed;
}

bool ActionReadLighting::parseXmlNodeDevice(xmlNode* device)
{
	ZoneInfos zoneInfos;

	if (!xmlGetProp(device, BAD_CAST XML_ATTRIBUT_VALUE))
		return false;

	zoneInfos.status = DevIO::kit::UTF8Toisolat1(xmlGetProp(device, BAD_CAST XML_ATTRIBUT_VALUE));

	for (xmlNode *psNode = device->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_NAME))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			zoneInfos.name = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_INDEX))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			std::string sIndex = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));

			if (sIndex.length())
			{
				StringToValue<UINT>(sIndex.c_str(), zoneInfos.index);
			}
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_TYPE))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			zoneInfos.type = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_STYPE))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			zoneInfos.stype = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
	}

	if(zoneInfos.index && zoneInfos.stype == "6")
		m_vZones.push_back(zoneInfos);

	return true;
}

// class ActionReadLightingZone

ActionReadLightingZone::ActionReadLightingZone(Equipment & equipment, const ZoneInfos& zoneInfos)
	: ActionReadPlanningCommun(equipment)
	, m_zoneInfos(zoneInfos)
{
}

std::string ActionReadLightingZone::traceName() const
{
	return "reading lighting zone";
}

Action::Result ActionReadLightingZone::start()
{
	if (!checkEquipmentConnected() )
	{
		return Failed;
	}

	std::stringstream ss;
	ss << "<cmd action= \"read_lighting_zone\"  lang = \"E\" date_format=\"2\" time_format=\"1\" index = \""
		<< m_zoneInfos.index
		<< "\"/>";

	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", ss.str()), this, &ActionReadLightingZone::subActionHttpPostCompleted);
}

Action::Result ActionReadLightingZone::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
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

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_ZONE))
		{
			if (xmlNodeGetContent(psNode) == NULL)
			{
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}

			if (xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_STATUS) == NULL)
			{
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}

			m_zoneInfos.status = DevIO::kit::UTF8Toisolat1(xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_STATUS));

			for (xmlNode *psNode2 = psNode->children; psNode2 != 0; psNode2 = psNode2->next)
			{
				if (psNode2->type != XML_ELEMENT_NODE)
					continue;

				if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_SCHEDULES))
				{
					std::vector<SceduleLightingInfos> vLightingZone;

					if (!parseXmlNodeSchedules(psNode2, vLightingZone))
					{
						xmlFreeDoc(xmlDoc);
						xmlCleanupParser();
						return Failed;
					}
					m_vScheduleLightInfos[m_zoneInfos] = vLightingZone;
				}
			}
		}
	}

	xmlFreeDoc(xmlDoc);
	xmlCleanupParser();
	return Completed;
}

bool ActionReadLightingZone::parseXmlNodeSchedules(xmlNode* Schedules, std::vector<SceduleLightingInfos>& vLightingZone)
{
	for (xmlNode *psNode = Schedules->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_SCHEDULE))
		{
			SceduleLightingInfos lightingInfos;

			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			if (!parseXmlNodeSchedule(psNode, lightingInfos))
				return false;

			bool found = false;

			for (size_t i = 0; i < vLightingZone.size(); i++)
			{
				if (vLightingZone[i].m_scheduleId == lightingInfos.m_scheduleId)
				{
					found = true;
					vLightingZone[i] = lightingInfos;
				}
			}

			if(!found)
				vLightingZone.push_back(lightingInfos);
		}
	}

	return Completed; 
}


bool ActionReadLightingZone::parseXmlNodeSchedule(xmlNode* Schedule, SceduleLightingInfos& lightingInfos)
{
	if (xmlGetProp(Schedule, BAD_CAST XML_ATTRIBUT_INDEX) == NULL || xmlGetProp(Schedule, BAD_CAST XML_ATTRIBUT_TYPE) == NULL)
		return false;

	std::string onTime, offTime, weekDays, holidays, sIndex;
	
	lightingInfos.m_zone = m_zoneInfos;
	lightingInfos.m_type =DevIO::kit::UTF8Toisolat1(xmlGetProp(Schedule, BAD_CAST XML_ATTRIBUT_TYPE));
	sIndex = DevIO::kit::UTF8Toisolat1(xmlGetProp(Schedule, BAD_CAST XML_ATTRIBUT_INDEX));

	if (!StringToValue<UINT>(sIndex.c_str(), lightingInfos.m_scheduleId))
		return false;

	for (xmlNode *psNode = Schedule->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_ON))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			onTime = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_OFF))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			offTime = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_DAYS))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			weekDays = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_HOLIDAYS))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			holidays = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}
	}

	if (onTime.length() && offTime.length())
	{
		getStartAndEndTime(onTime, offTime, lightingInfos.m_startHour, lightingInfos.m_startMinute, lightingInfos.m_endHour, lightingInfos.m_endMinute);
		getWeekDays(weekDays, lightingInfos.m_weekDays);
		getHolidays(holidays, lightingInfos.m_holidays);
	}
	else
		return false;

	return true;
}

} }
