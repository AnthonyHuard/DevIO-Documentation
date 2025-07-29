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

#include "Interface.h"
#include "MqttClient.h"
#include "EventIncomingCallDestination.h"
#include "ActionIncomingCallDestination.h"

namespace DevIO { namespace ICMqtt {

//-----------------------------------------------------------------------------
// class EventIncomingCallDestination
//-----------------------------------------------------------------------------
EventIncomingCallDestination::EventIncomingCallDestination(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingCallDestinationRequest)
	: m_incomingCallDestinationRequest(incomingCallDestinationRequest)
{
}

void EventIncomingCallDestination::process()
{
	std::map<std::string,xmlDocPtr> xmlDocPtrMap;
	for (USHORT index = 0; index != m_incomingCallDestinationRequest->usNumberOfEquipmentInterface; ++index)
	{
		
		std::string ieParameter = (PSZ)(m_incomingCallDestinationRequest->aucEquipmentInterfaceParameters[index]);
		const char * ieName = (PSZ)(m_incomingCallDestinationRequest->aucEquipmentInterface[index]);

		std::string fileName;
		if (Interface::global().parameters[Interface::ParamIcTopicsPath].in(ieParameter.c_str()).getValue(fileName))
		{
			DevIOAnalyserMsg(DevIO::kit::FormatedString("INCOMING_CALL %s") % std::string(ieName));
			
			std::string topicPath = Interface::global().dataBasePath() + "\\" + fileName + ".xml";
			xmlSetGenericErrorFunc(NULL, (xmlGenericErrorFunc)libxmlError);

			try
			{
				xmlDocPtr xmlDoc = xmlReadFile(topicPath.c_str(), NULL, 0);
				if (!xmlError(xmlDoc, topicPath))
					return;
				else
					xmlDocPtrMap.insert(std::pair<std::string, xmlDocPtr>(std::string(ieName), xmlDoc));
			}
			catch (...)
			{
				return;
			}
		}
		else
		{
			DevIOAnalyserError(DevIO::kit::FormatedString("Bad parameter INCOMING_CALL %s") % std::string(ieName));
			return;
		}

	}
	
	topicInfoList topicsInfoList;
	if(xmlExtract(xmlDocPtrMap, topicsInfoList))
		Interface::global().mqttclients.startAction(new ActionIncomingCallDestination(Interface::global().mqttclients, topicsInfoList));
	else
		return;
}
bool EventIncomingCallDestination::xmlExtract(std::map<std::string, xmlDocPtr> xmlDocPtrMap, topicInfoList& topicsInfoList)
{
	try 
	{
		for (std::map<std::string, xmlDocPtr>::iterator it = xmlDocPtrMap.begin(); it != xmlDocPtrMap.end(); it++)
		{
			std::map<std::string, topicInfoList> topicsInfoMap;
			devicemap deviceMap;
			propertymap propertyMap;

			xmlNodePtr pXmlRoot = xmlDocGetRootElement(it->second);
			xmlNode *modelNode = pXmlRoot->children;
			for (modelNode; modelNode != 0; modelNode = modelNode->next)
			{
				if (modelNode->type == XML_ELEMENT_NODE &&
					_stricmp((PSZ)(modelNode->name), XML_DEVICES) == 0)
				{
					xmlExtractDeviceMap(modelNode, deviceMap, propertyMap);
				}
				else if (modelNode->type == XML_ELEMENT_NODE &&
					_stricmp((PSZ)(modelNode->name), XML_MODEL) == 0)
				{
					xmlExtractModelMap(modelNode, it->first, topicsInfoMap);
				}
			}

			if(topicsInfoMap.empty() || !xmlReplace(topicsInfoMap, deviceMap, topicsInfoList))
			{
				DevIOAnalyserError(DevIO::kit::FormatedString("The list of topics is empty check the XML file(%s)")% it->first);
				return false;
			}
				
			propertyMap.clear();
			deviceMap.clear();
			topicsInfoMap.clear();
		}
	}
	catch (...)
	{
		return false;
	}
	return true;
}
void EventIncomingCallDestination::xmlExtractDeviceMap(xmlNode *modelNode, devicemap& deviceMap, propertymap& propertyMap)
{
	try
	{
		boost::regex re("p([0-9]*)");
		boost::cmatch mr;

		std::string modelName = (PSZ)(xmlGetProp(modelNode, reinterpret_cast<xmlChar*>(XML_ATTRIBUT_MODEL)));
		for (xmlAttrPtr attr = modelNode->properties; attr != 0; attr = attr->next)
		{
			if (_stricmp((PSZ)(attr->name), XML_ATTRIBUT_MODEL) != 0)
			{
				std::string attrValue = (PSZ)(xmlGetProp(modelNode, attr->name));
				if (boost::regex_search((PSZ)attr->name, mr, re))
				{
					std::string mtStr = mr[1];
					ipropertymap it = propertyMap.find(mtStr);
					if (it != propertyMap.end())
						it->second.push_back(attrValue);
					else
					{
						std::vector<std::string> deviceVect;
						deviceVect.push_back(attrValue);
						propertyMap.insert(propertymap_pair(mtStr, deviceVect));
						deviceVect.clear();
					}
				}
			}
		}

		idevicemap it = deviceMap.find(modelName);
		if (it != deviceMap.end())
			it->second = propertyMap;
		else
		{
			if(!propertyMap.empty())
				deviceMap.insert(devicemap_pair(modelName, propertyMap));
		}	
	}
	catch (...)
	{
		return;
	}

}

void EventIncomingCallDestination::xmlExtractModelMap(xmlNode *modelNode, const std::string & equipmentInterfaceNamestination, topicInfomap& topicInfoMap)
{
	try 
	{
		topicInfoList topicsInfoList;
		std::string modelName = (PSZ)(xmlGetProp(modelNode, reinterpret_cast<xmlChar*>(XML_ATTRIBUT_MODEL_NAME)));
		xmlNode *topicNode = modelNode->children;
		for (topicNode; topicNode != 0; topicNode = topicNode->next)
		{
			if (topicNode->type == XML_ELEMENT_NODE && _stricmp((PSZ)(topicNode->name), XML_TOPIC) == 0)
			{
				xmlAttrPtr	psAttribute;
				s_topicInfo topicInfo;
				psAttribute = xmlHasProp(topicNode, reinterpret_cast<xmlChar*>(XML_ATTRIBUT_CALL_ADDRESS));
				if (!psAttribute)
					return;
					
				topicInfo.callAddress = (PSZ)(xmlGetProp(topicNode, reinterpret_cast<xmlChar*>(XML_ATTRIBUT_CALL_ADDRESS)));
				topicInfo.name = (PSZ)(xmlNodeGetContent(topicNode));
				topicInfo.ieName = equipmentInterfaceNamestination;
				psAttribute = xmlHasProp(topicNode, reinterpret_cast<xmlChar*>(XML_ATTRIBUT_QOS));
				if (!psAttribute)
					topicInfo.qos = "";
				else
					topicInfo.qos = (PSZ)(xmlGetProp(topicNode, reinterpret_cast<xmlChar*>(XML_ATTRIBUT_QOS)));

				topicsInfoList.push_back(topicInfo);

				itopicInfomap it = topicInfoMap.find(modelName);
				if (it != topicInfoMap.end())
					it->second = topicsInfoList;
				else
					topicInfoMap.insert(topicInfomap_pair(modelName, topicsInfoList));
			}
		}
	}
	catch(...)
	{
		return;
	}
	
}
bool EventIncomingCallDestination::xmlReplace(topicInfomap topicsInfoMap, devicemap deviceMap, topicInfoList & topicsInfoList)
{
	try
	{
		for (itopicInfomap itopic = topicsInfoMap.begin(); itopic != topicsInfoMap.end(); itopic++)
		{
			bool isOk = false;
			for (idevicemap idevice = deviceMap.begin(); idevice != deviceMap.end(); idevice++)
			{
				if (_stricmp(itopic->first.c_str(), idevice->first.c_str()) == 0)
				{
					isOk = true;
					for (std::vector<s_topicInfo>::iterator it = itopic->second.begin(); it != itopic->second.end(); it++)
					{
						std::vector<std::string> vectaddr;
						std::vector<std::string> vectname;

						for (ipropertymap itp = idevice->second.begin(); itp != idevice->second.end(); itp++)
						{
							replace(it->callAddress, itp->first, itp->second, vectaddr);
							replace(it->name, itp->first, itp->second, vectname);
						}

						s_topicInfo topicInfo;
						topicInfo.ieName = it->ieName;
						topicInfo.qos = it->qos;
						if (!vectname.empty() && !vectaddr.empty() && (vectname.size() == vectaddr.size()))
						{
							for (size_t i = 0; i < vectaddr.size(); i++)
							{
								topicInfo.callAddress = vectaddr[i];
								topicInfo.name = vectname[i];
								topicsInfoList.push_back(topicInfo);
							}
						}
						else if (!vectname.empty() && vectaddr.empty())
						{
							for (size_t i = 0; i < vectname.size(); i++)
							{
								topicInfo.callAddress = it->callAddress;
								topicInfo.name = vectname[i];
								topicsInfoList.push_back(topicInfo);
							}
						}
						else if (vectname.empty() && !vectaddr.empty())
						{
							for (size_t i = 0; i < vectaddr.size(); i++)
							{
								topicInfo.callAddress = vectaddr[i];
								topicInfo.name = it->name;
								topicsInfoList.push_back(topicInfo);
							}
						}
					}
				}
			}

			if (!isOk)
			{
				for (std::vector<s_topicInfo>::iterator it = itopic->second.begin(); it != itopic->second.end(); it++)
				{
					std::size_t found = it->callAddress.find("$");
					if (found != std::string::npos)
						return false;

					std::size_t foundname = it->name.find("$");
					if (foundname != std::string::npos)
						return false;

					topicsInfoList.push_back(*it);
				}
			}
		}
	}
	catch (...)
	{
		return false;
	}
	
	return true;
}
void EventIncomingCallDestination::replace(std::string& str, const std::string& first,const std::vector<std::string>& second,std::vector<std::string>& vectaddr)
{
	std::size_t found = str.find("$" + first);
	if (found != std::string::npos)
	{
		for (size_t j = 0; j < second.size(); j++)
		{
			if (first == "1")
			{
				std::string dataToReplace = str;
				replaceAll(dataToReplace, "$" + first, second[j]);
				vectaddr.push_back(dataToReplace);
			}
			else
				replaceAll(vectaddr[j], "$" + first, second[j]);
		}
	}
}
void EventIncomingCallDestination::replaceAll(std::string& str, const std::string& from, const std::string& to)
{
	if (from.empty())
		return;
	size_t start_pos = 0;
	while ((start_pos = str.find(from, start_pos)) != std::string::npos)
	{
		str.replace(start_pos, from.length(), to);
		start_pos += to.length();
	}
}
void EventIncomingCallDestination::libxmlError(void * ctx, const char * msg, ...)
{
	char string[TMP_BUF_SIZE];
	va_list arg_ptr;
	va_start(arg_ptr, msg);
	vsnprintf(string, TMP_BUF_SIZE, msg, arg_ptr);
	va_end(arg_ptr);
	DevIOAnalyserError(DevIO::kit::FormatedString("%s") % string);
	return;
}
bool EventIncomingCallDestination::xmlError(xmlDocPtr pXmlDoc, const std::string & topicsPath)
{
	if (!pXmlDoc)
		return false;

	xmlNodePtr pXmlRoot = xmlDocGetRootElement(pXmlDoc);
	if (pXmlRoot == NULL)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("XML Root not found"));
		xmlFreeDoc(pXmlDoc);
		return false;
	}

	if (pXmlRoot->type != XML_ELEMENT_NODE)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("pXmlRoot->type Error"));
		xmlFreeDoc(pXmlDoc);
		xmlCleanupParser();
		return false;
	}

	if (_stricmp(reinterpret_cast<const char*>(pXmlRoot->name), XML_TOPICS) != 0)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("pXmlRoot->name (%s)") % reinterpret_cast<const char*>(pXmlRoot->name));
		xmlFreeDoc(pXmlDoc);
		xmlCleanupParser();
		return false;
	}

	xmlCleanupParser();
	return true;
}
}}