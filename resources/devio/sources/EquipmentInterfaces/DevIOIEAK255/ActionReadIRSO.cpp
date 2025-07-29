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
#include "ActionReadIRSO.h"
#include "ActionHttp.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {

ActionReadIRSO::ActionReadIRSO(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const UINT offset)
	: ActionReadData(equipment, readWriteRequest, offset)
{
}

std::string ActionReadIRSO::traceName() const
{
	return "reading IRSO";
}

Action::Result ActionReadIRSO::start()
{
	getInfos();

	if (m_vNode.size() && (m_vNode.size() == m_vMod.size()) && (m_vNode.size() == m_vPoint.size()))
	{
		std::string xmlRequest = formatXmlRequest();

		if (xmlRequest.length())
		{
			return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", xmlRequest), this, &ActionReadIRSO::subActionHttpPostCompleted);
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

Action::Result ActionReadIRSO::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (checkHttpRespnse(subActionResult, subAction) == Failed)
	{
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}	

	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	xmlNodePtr pXmlRootNode = xmlDocGetRootElement(xmlDoc);

	if (!parseXmlNodeIRSO(pXmlRootNode))
	{
		xmlFreeDoc(xmlDoc);
		xmlCleanupParser();
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	xmlFreeDoc(xmlDoc);
	xmlCleanupParser();
	sendData(m_mapDataVal);
	return Completed;
}

void ActionReadIRSO::getInfos()
{
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; i++)
	{
		std::string DataAdr((PSZ)m_readWriteRequest->sObject[i].aucAddress);
		std::string node, mod, point;
		UINT iPoint(0);
		getInfosDataAddress(DataAdr, node, mod, point);

		if (StringToValue<UINT>(point.c_str(), iPoint))
		{
			iPoint += m_offset;
			point = ValueToString<UINT>(iPoint);

			if (node.length() && mod.length() && point.length())
			{
				m_vNode.push_back(node);
				m_vMod.push_back(mod);
				m_vPoint.push_back(point);
			}
		}
	}
}
std::string ActionReadIRSO::formatXmlRequest()
{
	std::stringstream iss;
	size_t size = m_vNode.size();

	if (m_offset == INPUT_NODE_OFFSET)
	{
		iss << "<cmd action= \"read_input\" lang = \"E\" date_format=\"2\" time_format=\"1\" num_only=\"1\" valid_only=\"1\">";

		for (size_t i = 0; i < size; ++i)
		{
			iss << "<input node = \""	<< m_vNode[i]	<< "\" "
				<< "mod = \""			<< m_vMod[i]	<< "\" "
				<< "point = \""			<< m_vPoint[i]	<< "\"/>";
		}
	}
	else if (m_offset == RELAYS_NODE_OFFSET)
	{
		iss << "<cmd action= \"read_relay\" num_only=\"1\" lang = \"E\" date_format=\"2\" time_format=\"1\">";

		for (size_t i = 0; i < size; ++i)
		{
			iss << "<relay node = \""	<< m_vNode[i]	<< "\" "
				<< "mod = \""			<< m_vMod[i]	<< "\" "
				<< "point = \""			<< m_vPoint[i]	<< "\"/>";
		}

	}
	else if (m_offset == SENSOR_NODE_OFFSET)
	{
		iss << "<cmd action= \"read_sensor\" units=\"S\" lang = \"E\" date_format=\"2\" time_format=\"1\">";

		for (size_t i = 0; i < size; ++i)
		{
			iss << "<sensor node = \""	<< m_vNode[i]	<< "\" "
				<< "mod = \""			<< m_vMod[i]	<< "\" "
				<< "point = \""			<< m_vPoint[i]	<< "\"/>";
		}

	}
	else if (m_offset == OUTPUT_NODE_OFFSET)
	{
		iss << "<cmd action= \"read_var_out\" lang = \"E\" date_format=\"2\" time_format=\"1\">";

		for (size_t i = 0; i < size; ++i)
		{
			iss << "<var_output node = \""	<< m_vNode[i]	<< "\" "
				<< "mod = \""				<< m_vMod[i]	<< "\" "
				<< "point = \""				<< m_vPoint[i]	<< "\"/>";
		}
	}
	else
		return "";

	iss << "< / cmd>";
	return iss.str();
}

bool ActionReadIRSO::parseXmlNodeIRSO(xmlNode* pXmlRootNode)
{
	if (   (m_offset == INPUT_NODE_OFFSET  && DevIO::kit::UTF8Toisolat1(xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ACTION)) == "read_input")
		|| (m_offset == RELAYS_NODE_OFFSET && DevIO::kit::UTF8Toisolat1(xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ACTION)) == "read_relay")
		|| (m_offset == SENSOR_NODE_OFFSET && DevIO::kit::UTF8Toisolat1(xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ACTION)) == "read_sensor")
		|| (m_offset == OUTPUT_NODE_OFFSET && DevIO::kit::UTF8Toisolat1(xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ACTION)) == "read_var_out"))
	{

		for (xmlNode *psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next)
		{
			if (psNode->type != XML_ELEMENT_NODE)
				continue;

			if (xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_NODE) == NULL || xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_MOD) == NULL || xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_POINT) == NULL)
				return false;

			std::string node = DevIO::kit::UTF8Toisolat1(xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_NODE));
			std::string mod = DevIO::kit::UTF8Toisolat1(xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_MOD));
			std::string point = DevIO::kit::UTF8Toisolat1(xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_POINT));
			std::stringstream iss;
			std::string Val;
			UINT Ipoint(0);
			StringToValue<UINT>(point.c_str(), Ipoint);
			Ipoint -= m_offset;

			iss << node << "-" <<mod << "." << Ipoint;

			if (!xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_ERROR))
			{
				if (xmlNodeGetContent(psNode) == NULL)
					return false;

				Val = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
				double dVal(0);
				StringToValue<double>(Val.c_str(), dVal); // Supprimer les unités de la valeur Ex : Val = 1.125 kg ----> Val = 1.125
				Val = ValueToString<double>(dVal);
			}
			else
			{
				std::string error = DevIO::kit::UTF8Toisolat1(xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_ERROR));
				if (error != "0")
					Val = "Error";
			}

			m_mapDataVal.insert(std::pair<std::string, std::string>(iss.str(), Val));
		}

		if (m_mapDataVal.size())
			return true;
	}
	return false;
}

}}