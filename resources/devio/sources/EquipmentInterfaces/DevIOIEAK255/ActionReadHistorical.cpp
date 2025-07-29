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
#include "Equipment.h"
#include "ActionReadHistorical.h"
#include "Interface.h"


namespace DevIO { namespace AK255IE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle(0)
	, m_offset(1000)
	, m_indexData(0)
	, m_sampleRate(0)
	, m_countSamples(0)
	, m_timeZone(0)
	, m_dayLight(0)
	, m_startTime(0)
	, m_bFirstRequest(false)
{
}

std::string ActionReadHistorical::traceName() const
{
	return "reading historical";
}

void ActionReadHistorical::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionReadHistorical::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( m_historicalRequest->usNumberOfData == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	if(!tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, m_blocAddress, m_dataAddress) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Data Address") % m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	m_offset = getOffset(m_blocAddress);

	if ( m_offset == UNKNOWN_NODE_OFFSET )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Bloc Address") % m_equipment.id;
		setState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}

	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	
	std::string posixDate; // date (TimeStamp) de l'échantillion le plus récent dans le context
	std::string node, mod, point;
	std::string xmlRequest;

	if (strlen(m_historicalRequest->sHistorical.achIEContext))
		posixDate = m_historicalRequest->sHistorical.achIEContext;

	getInfosDataAddress(m_offset, m_dataAddress, node, mod, point);
	xmlRequest = formatXmlRequest(m_offset, node, mod, point, posixDate);

	if ( xmlRequest.length() )
	{
		return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", xmlRequest), this, &ActionReadHistorical::subActionHttpPostCompleted);
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Parameters in History !! ") % m_equipment.id;
	setState( DEVIO_BAD_PARAMETERS );
	return Failed;
}

Action::Result ActionReadHistorical::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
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
		if (xmlError == "17")
		{
			if (m_vSamples.size())
			{
				recordSamples(m_vSamples);
				setState(DEVIO_OK);
				return Completed;
			}
			else
			{
				setState(DEVIO_OK);
				return Completed;
			}
		}
		else
		{
			setState(DEVIO_NO_OK);
			return Failed;
		}
	}

	xmlNodePtr pXmlRootNode = xmlDocGetRootElement(xmlDoc);

	if (xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ACTION) && DevIO::kit::UTF8Toisolat1(xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_ACTION)) != "read_history")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error in XML Response ! wainting <read_history>");
		setState(DEVIO_NO_OK);
		xmlFreeDoc(xmlDoc);
		xmlCleanupParser();
		return Failed;
	}

	std::string sampleRate = DevIO::kit::UTF8Toisolat1(xmlGetProp(pXmlRootNode, BAD_CAST XML_ATTRIBUT_SAMPLE_RATE));
	StringToValue<UINT>(sampleRate.c_str(), m_sampleRate);


	for (xmlNode *psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_DATA_COUNT))
		{
			if (xmlNodeGetContent(psNode) == NULL)
			{
				setState(DEVIO_NO_OK);
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}
			std::string samplesCount = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
			StringToValue<size_t>(samplesCount.c_str(), m_countSamples);

		}
	}

	for (xmlNode *psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_DATA) )
		{
			if (!parseXmlNodeData(psNode, m_vSamples))
			{
				setState(DEVIO_NO_OK);
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}
		}
		
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_TIME_ZONE))
		{
			if (xmlNodeGetContent(psNode) == NULL)
			{
				setState(DEVIO_NO_OK);
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}
			std::string timeZone = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
			StringToValue<INT>(timeZone.c_str(), m_timeZone);

		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_DAY_LIGHTS))
		{
			if (xmlNodeGetContent(psNode) == NULL)
			{
				setState(DEVIO_NO_OK);
				xmlFreeDoc(xmlDoc);
				xmlCleanupParser();
				return Failed;
			}

			std::string dayLight = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode));
			StringToValue<UINT>(dayLight.c_str(), m_dayLight);
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_START_TIME) && !m_bFirstRequest)
		{
			m_bFirstRequest = true;

			for (xmlNode *psNode2 = psNode->children; psNode2 != 0; psNode2 = psNode2->next)
			{
				if (psNode2->type != XML_ELEMENT_NODE)
					continue;

				if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_EPOCH))
				{
					if (xmlNodeGetContent(psNode) == NULL)
					{
						setState(DEVIO_NO_OK);
						xmlFreeDoc(xmlDoc);
						xmlCleanupParser();
						return Failed;
					}
					std::string epoch = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
					StringToValue<time_t>(epoch.c_str(), m_startTime);
				}
			}
		}
		else if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_STOP_TIME))
		{
			for (xmlNode *psNode2 = psNode->children; psNode2 != 0; psNode2 = psNode2->next)
			{
				if (psNode2->type != XML_ELEMENT_NODE)
					continue;

				if (psNode2->name == DevIO::kit::isolat1ToUTF8(XML_NODE_EPOCH))
				{
					if (xmlNodeGetContent(psNode) == NULL)
					{
						setState(DEVIO_NO_OK);
						xmlFreeDoc(xmlDoc);
						xmlCleanupParser();
						return Failed;
					}
					m_stopTime = DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode2));
				}
			}
		}
	}

	xmlFreeDoc(xmlDoc);
	xmlCleanupParser();

	if (m_stopTime.length())
	{
		time_t ulStopTime = 0;
		if (m_countSamples > 1 && StringToValue<time_t>(m_stopTime.c_str(), ulStopTime))
		{
			std::string node, mod, point;
			std::string xmlRequest;
			ulStopTime += m_sampleRate;
			m_stopTime = ValueToString<time_t>(ulStopTime);
			getInfosDataAddress(m_offset, m_dataAddress, node, mod, point);
			xmlRequest = formatXmlRequest(m_offset, node, mod, point, m_stopTime);

			if (xmlRequest.length())
			{
				return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", xmlRequest), this, &ActionReadHistorical::subActionHttpPostCompleted);
			}
		}
		else
		{
			if (m_vSamples.size())
			{
				recordSamples(m_vSamples);
				setState(DEVIO_OK);
				return Completed;
			}
		}
	}

	setState( DEVIO_NO_OK );
	return Failed;
}

// Sauvegarder le json récupéré

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if (m_historicalHandle)
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);
	}

}

bool ActionReadHistorical::tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
	// Exemple: [1DB811_ACW-v2-DI2][1DB81_VALUE] ===>  blocAddress = 1DB811_ACW-v2-DI2; fullAddress = 1DB81_VALUE;

	size_t blocAddressBegin = address.find('[');
	if ( blocAddressBegin == std::string::npos ) return false;

	size_t blocAddressEnd = address.find(']', blocAddressBegin);
	if ( blocAddressEnd == std::string::npos ) return false;

	blocAddressBegin++;
	blocAddress = address.substr(blocAddressBegin, blocAddressEnd - blocAddressBegin);

	size_t itemAddressBegin = address.find('[', blocAddressEnd);
	if ( itemAddressBegin == std::string::npos ) return false;

	size_t itemAddressEnd = address.find(']', itemAddressBegin);
	if ( itemAddressEnd == std::string::npos ) return false;

	itemAddressBegin++;
	fullAddress = address.substr(itemAddressBegin, itemAddressEnd - itemAddressBegin);

	return true;
}

UINT ActionReadHistorical::getOffset(const std::string& blocAdr)
{
	if ( Interface::global().ihdc() )
	{
		if (blocAdr.find(BLOC_INPUT_H) != std::string::npos)
		{
			return INPUT_NODE_OFFSET;
		}
		else if (blocAdr.find(BLOC_RELAYS_H) != std::string::npos)
		{
			return RELAYS_NODE_OFFSET;
		}
		else if (blocAdr.find(BLOC_SENSOR_H) != std::string::npos)
		{
			return SENSOR_NODE_OFFSET;
		}
		else if (blocAdr.find(BLOC_OUTPUT_H) != std::string::npos)
		{
			return OUTPUT_NODE_OFFSET;
		}
		else if (blocAdr.find(BLOC_GD_PARAMETERS_H) != std::string::npos)
		{
			return GD_PARAM_NODE_OFFSET;
		}
	}
	else
	{
		if (blocAdr.find(BLOC_INPUT) != std::string::npos)
		{
			return INPUT_NODE_OFFSET;
		}
		else if (blocAdr.find(BLOC_RELAYS) != std::string::npos)
		{
			return RELAYS_NODE_OFFSET;
		}
		else if (blocAdr.find(BLOC_SENSOR) != std::string::npos)
		{
			return SENSOR_NODE_OFFSET;
		}
		else if (blocAdr.find(BLOC_OUTPUT) != std::string::npos)
		{
			return OUTPUT_NODE_OFFSET;
		}
		else if (blocAdr.find(BLOC_GD_PARAMETERS) != std::string::npos)
		{
			return GD_PARAM_NODE_OFFSET;
		}
	}

	return UNKNOWN_NODE_OFFSET; // Error
}

void ActionReadHistorical::getInfosDataAddress(IN UINT offset, IN std::string dataAdr, OUT std::string& node, OUT std::string& mod, OUT std::string& point)
{
	size_t found = dataAdr.find("-");
	if (found == std::string::npos)
		return;

	node = dataAdr.substr(0, found);
	dataAdr = dataAdr.substr(found + 1);

	found = dataAdr.find(".");
	if (found == std::string::npos)
		return;

	mod = dataAdr.substr(0, found);
	point = dataAdr.substr(found + 1);
	UINT iPoint(0);

	if (StringToValue<UINT>(point.c_str(), iPoint))
	{
		if(offset == INPUT_NODE_OFFSET || offset == RELAYS_NODE_OFFSET || offset == SENSOR_NODE_OFFSET || offset == OUTPUT_NODE_OFFSET)
			iPoint += offset;

		point = ValueToString<UINT>(iPoint);
	}
}

std::string ActionReadHistorical::formatXmlRequest(const UINT& offset, const std::string& node, const std::string& mod, const std::string& point, const std::string& cntxDate)
{
	std::stringstream ss;

	if (offset != GD_PARAM_NODE_OFFSET)
	{
		ss << "<cmd action= \"read_history\" "
			<< "lang =\"E\" date_format=\"2\" time_format=\"1\" "
			<< "nodetype = \"" << getNodeType(offset) << "\" "
			<< "node = \"" << node << "\" "
			<< "mod = \"" << mod << "\" "
			<< "point = \"" << point << "\">";

	}
	else
	{
		ss << "<cmd action= \"read_history\" "
			<< "lang =\"E\" date_format=\"2\" time_format=\"1\" "
			<< "nodetype = \"" << getNodeType(offset) << "\" "
			<< "node = \"" << node << "\" "
			<< "cid = \"" << mod << "\" "
			<< "vid = \"" << point << "\">";

	}

	if (cntxDate.length() == 0)
	{
		if (Interface::global().defaultMaxDay() != 0)
		{
			time_t ulTime = time(NULL);
			struct tm * pTimeInfos = 0;
			std::ostringstream oss;

			ulTime -= Interface::global().defaultMaxDay() * 24 * 3600;

			if (m_equipment.getDayLight())
			{
				ulTime = ulTime + (INT)(m_equipment.getTimeZone() / 100) * 3600 + (m_equipment.getTimeZone() % 100) * 60 + 3600;
			}
			else
			{
				ulTime = ulTime + (INT)(m_equipment.getTimeZone() / 100) * 3600 + (m_equipment.getTimeZone() % 100) * 60;
			}

			oss << ulTime;
			std::string sPosixDate = oss.str();
			std::string year, month, day, hour, minute, second;

			if (getDateElements(sPosixDate, year, month, day, hour, minute, second))
			{
				ss << "<starttime>"
					<< "<year>" << year << "</year>"
					<< "<month>" << month << "</month>"
					<< "<day>" << day << "</day>"
					<< "<hour>" << hour << "</hour>"
					<< "<minute>" << minute << "</minute>"
					<< "<second>" << second << "</second>"
					<< "</starttime>"
					<< "</cmd>";
			}
			else
			{
				ss << "</cmd>";
			}
		}
		else
		{
			ss << "</cmd>";
		}
	}
	else
	{
		std::string year, month, day, hour, minute, second;

		if (getDateElements(cntxDate, year, month, day, hour, minute, second))
		{
			ss << "<starttime>"
				<< "<year>" << year << "</year>"
				<< "<month>" << month << "</month>"
				<< "<day>" << day << "</day>"
				<< "<hour>" << hour << "</hour>"
				<< "<minute>" << minute << "</minute>"
				<< "<second>" << second << "</second>"
				<< "</starttime>"
				<< "</cmd>";
		}
		else
		{
			ss << "</cmd>";
		}
	}

	return ss.str();
}

bool ActionReadHistorical::getDateElements(IN const std::string& posixDate, OUT std::string& year, OUT std::string& month, OUT std::string& day, OUT std::string& hour, OUT std::string& minute, OUT std::string& second)
{
	struct tm timeInfos;
	time_t timeT(0);

	if (!StringToValue<time_t>(posixDate.c_str(), timeT))
		return false;
	
	if (gmtime_s(&timeInfos, &timeT))
		return false;

	int iYear = timeInfos.tm_year - 100;
	int iMonth = timeInfos.tm_mon + 1;

	year = ValueToString<int>(iYear);
	month = ValueToString<int>(iMonth);
	day = ValueToString<int>(timeInfos.tm_mday);
	hour = ValueToString<int>(timeInfos.tm_hour);
	minute = ValueToString<int>(timeInfos.tm_min);
	second = ValueToString<int>(timeInfos.tm_sec);

	return true;
}

UINT ActionReadHistorical::getNodeType(const UINT& offset)
{
	switch (offset)
	{
	case INPUT_NODE_OFFSET:
		return INPUT_TYPE;
	case RELAYS_NODE_OFFSET:
		return RELAY_TYPE;
	case SENSOR_NODE_OFFSET:
		return SENSOR_TYPE;
	case OUTPUT_NODE_OFFSET:
		return OUTPUT_TYPE;
	case GD_NODE_OFFSET:
	case GD_PARAM_NODE_OFFSET:
		return GD_TYPE;
	case METER_NODE_OFFSET:
		return METER_TYPE;
	default:
		return UNKNOWN_TYPE;
	}
}

bool ActionReadHistorical::parseXmlNodeData( xmlNode* pDataNode, OUT std::vector<std::string>& vSamples)
{
	for (xmlNode *psNode = pDataNode->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (psNode->name == DevIO::kit::isolat1ToUTF8(XML_NODE_SAMPLE))
		{
			if(xmlNodeGetContent(psNode) )
				vSamples.push_back(DevIO::kit::UTF8Toisolat1(xmlNodeGetContent(psNode)));
			else
				return false;
		}
	}
	return true;
}

void ActionReadHistorical::recordSamples(const std::vector<std::string> &vSamples)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord, 0, sizeof(sRecord));
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), m_blocAddress.c_str());
	strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), m_dataAddress.c_str());
	sRecord.usObjectType = m_historicalRequest->sObject[0].usType;
	time_t ulTime(m_startTime);

	if (m_dayLight)
	{
		ulTime = ulTime - (INT)(m_timeZone / 100) * 3600 - (m_timeZone % 100) * 60 - 3600;
	}
	else
	{
		ulTime = ulTime - (INT)(m_timeZone / 100) * 3600 - (m_timeZone % 100) * 60;
	}

	if (m_offset == INPUT_NODE_OFFSET || m_offset == RELAYS_NODE_OFFSET)
	{
		for (size_t i = 0; i < vSamples.size(); i++)
		{
			sRecord.sTime.ulTimeT = (ULONG)ulTime;
			sRecord.usState = DEVIO_OK;

			if (vSamples[i] == "0")
			{
				sRecord.sValue.by = ON;
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
			else if (vSamples[i] == "1")
			{
				sRecord.sValue.by = OFF;
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
			else if (vSamples[i] == "*")
			{
				sRecord.sValue.by = NOT_ONLINE;
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
			ulTime += m_sampleRate;
		}
	}
	else if (m_offset == SENSOR_NODE_OFFSET || m_offset == OUTPUT_NODE_OFFSET || m_offset == GD_PARAM_NODE_OFFSET || m_offset == GD_NODE_OFFSET || m_offset == METER_NODE_OFFSET)
	{
		for (size_t i = 0; i < vSamples.size(); i++)
		{
			sRecord.sTime.ulTimeT = (ULONG)ulTime;
			sRecord.usState = DEVIO_OK;

			if ( !StringToValue<DOUBLE>(vSamples[i].c_str(), sRecord.sValue.d) )
			{
				sRecord.usState = DEVIO_NO_DATA;
			}
			ulTime += m_sampleRate;
			DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
		}
	}

	ulTime += m_sampleRate;

	if (m_dayLight)
	{
		ulTime = ulTime + (INT)(m_timeZone / 100) * 3600 + (m_timeZone % 100) * 60 + 3600;
	}
	else
	{
		ulTime = ulTime + (INT)(m_timeZone / 100) * 3600 + (m_timeZone % 100) * 60;
	}

	std::ostringstream oss;
	oss << m_historicalRequest->aucEquipmentCallAddress << ";" << m_historicalRequest->aucEquipmentAddress << ";" << m_historicalRequest->sHistorical.aucDirFileEquipment << "; " << m_historicalRequest->aucBlocAddress;
	m_equipment.addHistorical(oss.str());

	strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<time_t>(ulTime).c_str());
}

} }
