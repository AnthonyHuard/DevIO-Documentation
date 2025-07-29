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
#include "ActionReadNode.h"
#include "ActionHttp.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {

	ActionReadNode::ActionReadNode(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const UINT offset)
	: ActionReadData(equipment, readWriteRequest, offset)
{
}

std::string ActionReadNode::traceName() const
{
	return "reading Node";
}

Action::Result ActionReadNode::start()
{
	getInfos();

	if (m_vNode.size() && (m_vNode.size() == m_vMod.size()) && (m_vNode.size() == m_vPoint.size()))
	{
		std::string xmlRequest = formatXmlRequest();

		if (xmlRequest.length())
		{
			return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", xmlRequest), this, &ActionReadNode::subActionHttpPostCompleted);
		}
		else
		{
			setAllDataState(DEVIO_NO_OK);
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't format XML request !") % m_equipment.id;
			return Failed;
		}
	}

	setAllDataState(DEVIO_NO_OK);
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Data Addresses") % m_equipment.id;
	return Failed;
}

Action::Result ActionReadNode::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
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
		setAllDataState(DEVIO_NO_OK);
		xmlFreeDoc(xmlDoc);
		xmlCleanupParser();
		return Failed;
	}

	xmlFreeDoc(xmlDoc);
	xmlCleanupParser();
	sendData(m_mapDataVal);
	return Completed;
}

void ActionReadNode::getInfos()
{
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; i++)
	{
		std::string DataAdr((PSZ)m_readWriteRequest->sObject[i].aucAddress);
		std::string node, mod, point;
		UINT iPoint(0);
		getInfosDataAddress(DataAdr, node, mod, point);

		if (node.length() && mod.length() && point.length())
		{
			m_vNode.push_back(node);
			m_vMod.push_back(mod);
			m_vPoint.push_back(point);
		}
	}
}

std::string ActionReadNode::formatXmlRequest()
{
	std::stringstream iss;
	size_t size = m_vNode.size();

	if (size)
	{
		iss << "<cmd action= \"read_device\" lang = \"E\" date_format=\"2\" time_format=\"1\" ";

		for (size_t i = 0; i < size; ++i)
		{
			iss << "nodetype = \""	<< GD_TYPE		<< "\" "
				<< "node = \""		<< m_vNode[i]	<< "\" "
				<< "mod = \""		<< m_vMod[i]	<< "\" "
				<< "point = \""		<< m_vPoint[i]	<< "\">";
		}
	}
	else
		return "";

	iss << "< / cmd>";
	return iss.str();
}

bool ActionReadNode::parseXmlNodeNode(xmlNode* pXmlRootNode)
{
	if (DevIO::kit::UTF8Toisolat1(xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ACTION)) == "read_device")
	{
		std::string node, mod, point, Val;
		std::stringstream ss;

		for (xmlNode *psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next)
		{
			if (psNode->type != XML_ELEMENT_NODE)
				continue;

			if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_ATTRIBUT_VAL))
			{
				if (xmlNodeGetContent(psNode) != NULL)
					Val = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
				else
					Val = "";

				double dVal(0);
				if (StringToValue<double>(Val.c_str(), dVal))// Supprimer les unités de la valeur Ex : Val = 1.125 kg ----> Val = 1.125
					Val = ValueToString<double>(dVal);
				else
					Val = "Error";
			}
			else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_ATTRIBUT_NODE))
			{
				if (xmlNodeGetContent(psNode) != NULL)
					node = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
			}
			else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_ATTRIBUT_POINT))
			{
				if (xmlNodeGetContent(psNode) != NULL)
					point = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
			}
			else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_ATTRIBUT_MOD))
			{
				if (xmlNodeGetContent(psNode) != NULL)
					mod = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
			}
		}

		if (node.length() && point.length() && mod.length())
		{
			ss << node << "-" << mod << "." << point;
			m_mapDataVal.insert(std::pair<std::string, std::string>(ss.str(), Val));
		}
	}
	if (m_mapDataVal.size())
		return true;

	return false;
}

}}