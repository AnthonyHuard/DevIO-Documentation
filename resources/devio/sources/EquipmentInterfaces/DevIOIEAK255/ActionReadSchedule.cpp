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
#include "ActionReadSchedule.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {

// class ActionReadSchedules

ActionReadSchedules::ActionReadSchedules(Equipment & equipment)
	: ActionReadPlanningCommun(equipment)
{
}

std::string ActionReadSchedules::traceName() const
{
	return "reading Schedules";
}

Action::Result ActionReadSchedules::start()
{
	if (!checkEquipmentConnected() )
	{
		return Failed;
	}
	std::string xmlRequest = "<cmd action=\"schedule_summary\" lang = \"E\" date_format=\"2\" time_format=\"1\" />";

	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", xmlRequest), this, &ActionReadSchedules::subActionHttpPostCompleted);
}

Action::Result ActionReadSchedules::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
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

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_SH))
		{
			if (xmlNodeGetContent(psNode) == NULL)
			{
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}

			if (!parseXmlNodeSchedules(psNode))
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

bool ActionReadSchedules::parseXmlNodeSchedules(xmlNode* Schedule)
{
	for (xmlNode *psNode = Schedule->children; psNode != 0; psNode = psNode->next)
	{
		std::string sId;

		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_ID))
		{
			if (xmlNodeGetContent(psNode) == NULL)
				return false;

			sId = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));

			if (sId.length())
			{
				UINT id = 0;
				if (StringToValue<UINT>(sId.c_str(), id))
				{
					m_vScheduleIndex.push_back(id);
				}
			}
		}
	}

	return true;
}

// class ActionReadSchedule

ActionReadSchedule::ActionReadSchedule(Equipment & equipment, UINT& index)
	: ActionReadPlanningCommun(equipment)
	, m_id(index)
{
}

std::string ActionReadSchedule::traceName() const
{
	return "reading Schedule";
}

Action::Result ActionReadSchedule::start()
{
	if (!checkEquipmentConnected() || m_id == 0 )
	{
		return Failed;
	}

	std::stringstream ss;
	ss << "<cmd action= \"schedule_detail\" lang = \"E\" date_format=\"2\" time_format=\"1\" id = \""
		<< m_id
		<< "\"/>";

	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", ss.str()), this, &ActionReadSchedule::subActionHttpPostCompleted);
}

Action::Result ActionReadSchedule::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (checkHttpRespnse(subActionResult, subAction) == Failed)
	{
		return Failed;
	}

	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	xmlNodePtr pXmlRootNode = xmlDocGetRootElement(xmlDoc);
	std::string scheduleDesc, enable;

	for (xmlNode *psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_DESC))
		{
			if (xmlNodeGetContent(psNode) == NULL)
			{
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}

			scheduleDesc = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_ENABLE))
		{
			if (xmlNodeGetContent(psNode) == NULL)
			{
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}

			enable = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
		}

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_SH) )
		{
			if (! parseXmlNodeScheduleDetails(psNode, scheduleDesc, enable) )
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

bool ActionReadSchedule::parseXmlNodeScheduleDetails(xmlNode* Schedules, const std::string& scheduleDesc, const std::string& enabled)
{
	for (xmlNode *psNode = Schedules->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		UINT numSchedule = 0;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_SCH_DETAIL))
		{
			numSchedule += 1;

			SceduleInfos sceduleInfos;
			sceduleInfos.m_scheduleId = m_id;
			sceduleInfos.m_numSchedule = numSchedule;
			sceduleInfos.m_name = scheduleDesc;
			sceduleInfos.m_status = enabled;
			std::string onTime, offTime, weekDays, holidays;

			for (xmlNode *psNode2 = psNode->children; psNode2 != 0; psNode2 = psNode2->next)
			{
				if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_ON_TIME))
				{
					if (xmlNodeGetContent(psNode2) == NULL)
						return false;

					onTime = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
				}
				else if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_OFF_TIME))
				{
					if (xmlNodeGetContent(psNode2) == NULL)
						return false;

					offTime = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
				}
				else if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_WEEKDAYS))
				{
					if (xmlNodeGetContent(psNode2) == NULL)
						return false;

					weekDays = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
				}
				else if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_HOLIDAYS))
				{
					if (xmlNodeGetContent(psNode2) == NULL)
						return false;

					holidays = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
				}
			}

			if (onTime.length() && offTime.length())
			{
				if (getStartAndEndTime(onTime, offTime, sceduleInfos.m_startHour, sceduleInfos.m_startMinute, sceduleInfos.m_endHour, sceduleInfos.m_endMinute) && getWeekDays(weekDays, sceduleInfos.m_weekDays) && getHolidays(holidays, sceduleInfos.m_holidays))
				{
					bool found = false;

					for (size_t i = 0; i < m_vScheduleInfos.size(); i++)
					{
						if (m_vScheduleInfos[i].m_numSchedule == sceduleInfos.m_numSchedule)
						{
							found = true;
							m_vScheduleInfos[i] = sceduleInfos;
						}
					}

					if (!found)
						m_vScheduleInfos.push_back(sceduleInfos);
				}
			}
		}
	}

	return true;
}

} }
