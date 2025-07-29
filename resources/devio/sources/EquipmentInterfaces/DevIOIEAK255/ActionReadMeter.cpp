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
#include "ActionReadMeter.h"
#include "ActionHttp.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {

	ActionReadMeter::ActionReadMeter(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const UINT offset, UINT id)
	: ActionReadData(equipment, readWriteRequest, offset)
	, m_id(id)
{
}

std::string ActionReadMeter::traceName() const
{
	return "reading Meter";
}

Action::Result ActionReadMeter::start()
{
	
	std::string xmlRequest = formatXmlRequest();

	if (xmlRequest.length())
	{
		return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", xmlRequest), this, &ActionReadMeter::subActionHttpPostCompleted);
	}
	else
	{
		setAllDataState(DEVIO_NO_OK);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't format XML request !") % m_equipment.id;
		return Failed;
	}


	setAllDataState(DEVIO_NO_OK);
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Data Addresses") % m_equipment.id;
	return Failed;
}

Action::Result ActionReadMeter::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (checkHttpRespnse(subActionResult, subAction) == Failed)
	{
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	xmlNodePtr pXmlRootNode = xmlDocGetRootElement(xmlDoc);

	if (!parseXmlNodeNode(pXmlRootNode))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): parseXmlNodeMeter Error !") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		xmlFreeDoc(xmlDoc);
		xmlCleanupParser();
		return Failed;
	}

	xmlFreeDoc(xmlDoc);
	xmlCleanupParser();
	sendMeterData(m_meterInfos);
	return Completed;
}

std::string ActionReadMeter::formatXmlRequest()
{
	std::stringstream iss;

	iss << "<cmd action= \"read_meter\" lang = \"E\" date_format=\"2\" time_format=\"1\" >"
		<< "<meter id=\"" << m_id << "\"/>"
		<< "</cmd>";

	return iss.str();
}

bool ActionReadMeter::parseXmlNodeNode(xmlNode* pXmlRootNode)
{
	if (DevIO::kit::UTF8Toisolat1(xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ACTION)) == "read_meter")
	{
		for (xmlNode *psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next)
		{
			if (psNode->type != XML_ELEMENT_NODE)
				continue;

			if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_METER))
			{
				std::string sId;

				if (!xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_ID))
					return false;

				sId = DevIO::kit::UTF8Toisolat1(xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_ID));
				UINT id = 0;

				if ( StringToValue<UINT>(sId.c_str(), id) && m_id != id)
					return false;

				m_meterInfos.m_id = m_id;

				for (xmlNode *psNode2 = psNode->children; psNode2 != 0; psNode2 = psNode2->next)
				{
					if (psNode2->type != XML_ELEMENT_NODE)
						continue;

					if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_KW))
					{
						if (xmlNodeGetContent(psNode) == NULL)
							return false;

						std::string sKw = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));

						if (!StringToValue<UINT>(sKw.c_str(), m_meterInfos.m_kw))
							return false;
					}
					else if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_KWH))
					{
						if (xmlNodeGetContent(psNode) == NULL)
							return false;

						std::string sKwh = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));

						if (!StringToValue<UINT>(sKwh.c_str(), m_meterInfos.m_khw))
							return false;
					}
					else if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_PK))
					{
						if (xmlNodeGetContent(psNode) == NULL)
							return false;

						std::string sPk = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));

						if (!StringToValue<UINT>(sPk.c_str(), m_meterInfos.m_pk))
							return false;
					}
					else if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_ACC_KWH_H))
					{
						if (xmlNodeGetContent(psNode) == NULL)
							return false;

						std::string sAccKwhH = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));

						if (!StringToValue<UINT>(sAccKwhH.c_str(), m_meterInfos.m_accKwhHour))
							return false;
					}
					else if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_ACC_KWH_LH))
					{
						if (xmlNodeGetContent(psNode) == NULL)
							return false;

						std::string sAccKwhLH = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));

						if (!StringToValue<UINT>(sAccKwhLH.c_str(), m_meterInfos.m_accKwhLastHour))
							return false;
					}
					else if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_ACC_KWH_D))
					{
						if (xmlNodeGetContent(psNode) == NULL)
							return false;

						std::string sAccKwhD = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));

						if (!StringToValue<UINT>(sAccKwhD.c_str(), m_meterInfos.m_accKwhDay))
							return false;
					}
					else if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_PK_EPOCH))
					{
						if (xmlNodeGetContent(psNode) == NULL)
							return false;

						std::string spkTime = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));

						if (!StringToValue<time_t>(spkTime.c_str(), m_meterInfos.m_pkTime))
							return false;
					}
					else if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_KWH_RESER_EPOCH))
					{
						if (xmlNodeGetContent(psNode) == NULL)
							return false;

						std::string sKwhResetTime = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));

						if (!StringToValue<time_t>(sKwhResetTime.c_str(), m_meterInfos.m_kwhResetTime))
							return false;
					}
				}
				return true;
			}
		}
	}

	return false;
}

}}