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
#include "ActionReadNodeParam.h"
#include "ActionHttp.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {

	ActionReadNodeParam::ActionReadNodeParam(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const UINT offset)
	: ActionReadData(equipment, readWriteRequest, offset)
{
}

std::string ActionReadNodeParam::traceName() const
{
	return "reading Node Parameters";
}

Action::Result ActionReadNodeParam::start()
{
	getInfos();

	if (m_vNode.size() && (m_vNode.size() == m_vCid.size()) && (m_vNode.size() == m_vVid.size()))
	{
		std::string xmlRequest = formatXmlRequest();

		if (xmlRequest.length())
		{
			return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", xmlRequest), this, &ActionReadNodeParam::subActionHttpPostCompleted);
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

Action::Result ActionReadNodeParam::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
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

void ActionReadNodeParam::getInfos()
{
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; i++)
	{
		std::string DataAdr((PSZ)m_readWriteRequest->sObject[i].aucAddress);
		std::string node, cid, vid;
		UINT iPoint(0);
		getInfosDataAddress(DataAdr, node, cid, vid);

		if (node.length() && cid.length() && vid.length())
		{
			m_vNode.push_back(node);
			m_vCid.push_back(cid);
			m_vVid.push_back(vid);
		}
	}
}

std::string ActionReadNodeParam::formatXmlRequest()
{
	std::stringstream iss;
	size_t size = m_vNode.size();

	if (size)
	{
		iss << "<cmd action= \"read_val\" num_only=\"1\" valid_only=\"1\" lang = \"E\" date_format=\"2\" time_format=\"1\" >";

		for (size_t i = 0; i < size; ++i)
		{
			iss << "<val nodetype = \"" << GD_TYPE << "\" "
				<< "node = \"" << m_vNode[i] << "\" "
				<< "cid = \"" << m_vCid[i] << "\" "
				<< "vid = \"" << m_vVid[i] << "\" "
				<< "field = \"all\"" << "/>";
		}
	}
	else
		return "";

	iss << "< / cmd>";
	return iss.str();
}

bool ActionReadNodeParam::parseXmlNodeNode(xmlNode* pXmlRootNode)
{
	if (DevIO::kit::UTF8Toisolat1(xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ACTION)) == "read_val")
	{
		for (xmlNode *psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next)
		{
			if (psNode->type != XML_ELEMENT_NODE)
				continue;

			if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_ATTRIBUT_VAL))
			{
				std::string node, Val, cid, vid;
				std::stringstream ss;

				for (xmlNode *psNode2 = psNode->children; psNode2 != 0; psNode2 = psNode2->next)
				{
					if (psNode->type != XML_ELEMENT_NODE)
						continue;

					if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_ATTRIBUT_VALUE))
					{
						if (xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_NODE) != NULL && xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_CID) != NULL && xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_VID) != NULL)
						{
							node = DevIO::kit::UTF8Toisolat1(xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_NODE));
							cid = DevIO::kit::UTF8Toisolat1(xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_CID));
							vid = DevIO::kit::UTF8Toisolat1(xmlGetProp(psNode, BAD_CAST XML_ATTRIBUT_VID));
							ss << node << "-" << cid << "." << vid;

							if (xmlNodeGetContent(psNode2) != NULL)
								Val = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
							else
								Val = "";

							double dVal(0);
							if (StringToValue<double>(Val.c_str(), dVal))// Supprimer les unités de la valeur Ex : Val = 1.125 kg ----> Val = 1.125
								Val = ValueToString<double>(dVal);
							else
								Val = "Error";
						}
					}
				}

				if (node.length() && cid.length() && vid.length() && Val.length())
				{
					m_mapDataVal.insert(std::pair<std::string, std::string>(ss.str(), Val));
				}
			}
		}
	}

	if (m_mapDataVal.size())
		return true;

	return false;
}

}}