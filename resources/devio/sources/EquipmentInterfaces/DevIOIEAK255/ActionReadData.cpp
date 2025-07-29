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
#include "ActionReadData.h"
#include "ActionReadStatistics.h"
#include "ActionReadIRSO.h"
#include "ActionReadNode.h"
#include "ActionReadNodeParam.h"
#include "ActionReadMeter.h"
#include "ActionReadLighting.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {


// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const UINT offset)
	: ActionReadWriteData(equipment, readWriteRequest)
	, m_offset(offset)
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

Action::Result ActionReadData::start()
{
	if (!checkEquipmentConnected())
	{
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if (!m_readWriteRequest->usNumberOfData)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") % m_equipment.id;
		setAllDataState(DEVIO_BAD_CONFIG);
		return Failed;
	}

	std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);

	m_offset = getOffset(blocAdr);

	if( m_offset == UNKNOWN_NODE_OFFSET)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Bloc Address") % m_equipment.id;
		setAllDataState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}

	if (m_offset == STATISTICS_OFFSET)
	{
		return startSubAction(new ActionReadStatistics(m_equipment, m_readWriteRequest), this, &ActionReadData::subActionReadStatisticsCompleted);
	}

	if (m_offset == INPUT_NODE_OFFSET || m_offset == RELAYS_NODE_OFFSET || m_offset == SENSOR_NODE_OFFSET || m_offset == OUTPUT_NODE_OFFSET)
	{
		return startSubAction(new ActionReadIRSO(m_equipment, m_readWriteRequest, m_offset), this, &ActionReadData::subActionReadIRSOCompleted);
	}

	if(m_offset == GD_NODE_OFFSET)
	{
		return startSubAction(new ActionReadNode(m_equipment, m_readWriteRequest, m_offset), this, &ActionReadData::subActionReadNodeCompleted);
	}

	if (m_offset == GD_PARAM_NODE_OFFSET)
	{
		return startSubAction(new ActionReadNodeParam(m_equipment, m_readWriteRequest, m_offset), this, &ActionReadData::subActionReadNodeParamCompleted);
	}

	if (m_offset == METER_NODE_OFFSET)
	{
		size_t found = blocAdr.find(SEPARATOR);
		if (found != std::string::npos)
		{
			std::string sId = blocAdr.substr(found + 1);
			UINT id = 0;

			if( StringToValue<UINT>(sId.c_str(), id) )
				return startSubAction(new ActionReadMeter(m_equipment, m_readWriteRequest, m_offset, id), this, &ActionReadData::subActionReadMeterCompleted);
		}
	}

	if (m_offset == ZONE_NODE_OFFSET)
	{
		return startSubAction(new ActionReadLighting(m_equipment), this, &ActionReadData::subActionReadLightingCompleted);
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Data/Bloc Addresses") % m_equipment.id;
	setAllDataState(DEVIO_BAD_PARAMETERS);
	return Failed;
}

Action::Result ActionReadData::checkHttpRespnse(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 200)
	{
		setAllDataState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): subActionHttpPostCompleted with response(%s)") % m_equipment.id % subAction.xmlResponse().c_str();
	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	std::string xmlError;

	if (checkXmlError(xmlDoc, xmlError) == Failed)
	{
		setAllDataState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	xmlFreeDoc(xmlDoc);
	xmlCleanupParser();
	return Completed;
}

Action::Result ActionReadData::subActionReadIRSOCompleted(Result subActionResult, ActionReadIRSO & subAction)
{
	return subActionResult;
}

Action::Result ActionReadData::subActionReadNodeCompleted(Result subActionResult, ActionReadNode & subAction)
{
	return subActionResult;
}

Action::Result ActionReadData::subActionReadNodeParamCompleted(Result subActionResult, ActionReadNodeParam & subAction)
{
	return subActionResult;
}

Action::Result ActionReadData::subActionReadMeterCompleted(Result subActionResult, ActionReadMeter & subAction)
{
	return subActionResult;
}

Action::Result ActionReadData::subActionReadLightingCompleted(Result subActionResult, ActionReadLighting & subAction)
{
	if (subActionResult == Failed)
	{
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	std::vector<ZoneInfos>vZones = subAction.getZones();

	if (vZones.size())
	{
		DevIOTime now = DevIOTime::now();

		for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; i++)
		{
			m_readWriteRequest->sObject[i].sTime = now;

			std::string DataAdr((PSZ)m_readWriteRequest->sObject[i].aucAddress);
			int iDataAdr = atoi(DataAdr.c_str());
			bool bFound = false;

			for (size_t j = 0; j < vZones.size(); j++)
			{
				if (m_readWriteRequest->sObject[i].usType == DEVIO_DATA_STRING && iDataAdr == vZones[j].index)
				{
					bFound = true;
					std::string s = vZones[j].status;
					size_t wLength = MultiByteToWideChar(CP_UTF8, 0, vZones[j].status.c_str(), (int)vZones[j].status.length(), 0, 0);
					std::wstring wBuf(wLength, L'\0');
					MultiByteToWideChar(CP_UTF8, 0, vZones[j].status.c_str(), (int)vZones[j].status.length(), &wBuf[0], (int)wBuf.length());

					m_readWriteRequest->sObject[i].sValue.sBuffer.usLength = wcslen(wBuf.c_str())*sizeof(USHORT);
					m_readWriteRequest->sObject[i].sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
					memcpy(m_readWriteRequest->sObject[i].sValue.sBuffer.pvData, wBuf.c_str(), m_readWriteRequest->sObject[i].sValue.sBuffer.usLength);
					m_readWriteRequest->sObject[i].usState = DEVIO_OK;
					break;
				}
			}

			if (!bFound)
			{
				m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
			}
		}

		return Completed;
	}

	setAllDataState(DEVIO_NO_OK);
	return Failed;
}

Action::Result ActionReadData::subActionReadStatisticsCompleted(Result subActionResult, ActionReadStatistics & subAction)
{
	return subActionResult;
}

void ActionReadData::sendData(const std::map<std::string, std::string>& mapDataVal)
{
	DevIOTime now = DevIOTime::now();

	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; i++)
	{
		std::string DataAdr((PSZ)m_readWriteRequest->sObject[i].aucAddress);
		std::map<std::string, std::string>::const_iterator it = mapDataVal.find(DataAdr);

		m_readWriteRequest->sObject[i].sTime = now;

		if (it != mapDataVal.end())
		{
			m_readWriteRequest->sObject[i].usState = DEVIO_OK;

			if (m_offset == INPUT_NODE_OFFSET || m_offset == RELAYS_NODE_OFFSET)
			{
				if ((*it).second == "0")
					m_readWriteRequest->sObject[i].sValue.by = ON;
				else if ((*it).second == "1")
					m_readWriteRequest->sObject[i].sValue.by = OFF;
				else if ((*it).second == "*")
					m_readWriteRequest->sObject[i].sValue.by = NOT_ONLINE;
				else if ((*it).second == "Error")
					m_readWriteRequest->sObject[i].usState = DEVIO_BAD_PARAMETERS;
				else
					m_readWriteRequest->sObject[i].usState = DEVIO_NO_DATA;
			}
			else if (m_offset == SENSOR_NODE_OFFSET || m_offset == OUTPUT_NODE_OFFSET || m_offset == GD_NODE_OFFSET || m_offset == GD_PARAM_NODE_OFFSET)
			{
				if ( (*it).second == "Error" )
					m_readWriteRequest->sObject[i].usState = DEVIO_BAD_PARAMETERS;
				else
				{
					if ( !StringValueToDevioValue((*it).second.c_str(), m_readWriteRequest->sObject[i].usType, m_readWriteRequest->sObject[i].sValue))
						m_readWriteRequest->sObject[i].usState = DEVIO_NOT_SUPPORTED;
				}
			}
		}
		else
		{
			m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
		}
	}
}

void ActionReadData::sendMeterData(const MeterInfos& meterInfos)
{
	DevIOTime now = DevIOTime::now();

	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; i++)
	{
		std::string DataAdr((PSZ)m_readWriteRequest->sObject[i].aucAddress);
		std::string sNode, sPoint, sMod;

		m_readWriteRequest->sObject[i].sTime = now;
		m_readWriteRequest->sObject[i].usState = DEVIO_OK;

		if ((boost::algorithm::iequals(DataAdr, KW_ADR)))
		{
			m_readWriteRequest->sObject[i].sValue.d = meterInfos.m_kw;
		}
		else if (boost::algorithm::iequals(DataAdr, KWH_ADR))
		{
			m_readWriteRequest->sObject[i].sValue.d = meterInfos.m_khw;
		}
		else if (boost::algorithm::iequals(DataAdr, PK_ADR))
		{
			if( m_equipment.getDayLight() )
				m_readWriteRequest->sObject[i].sTime.ulTimeT = static_cast<ULONG>(meterInfos.m_pkTime - (INT)(m_equipment.getTimeZone() / 100) * 3600 - 3600);
			else
				m_readWriteRequest->sObject[i].sTime.ulTimeT = static_cast<ULONG>(meterInfos.m_pkTime - (INT)(m_equipment.getTimeZone() / 100) * 3600);

			m_readWriteRequest->sObject[i].sValue.d = meterInfos.m_pk;
		}
		else if (boost::algorithm::iequals(DataAdr, ACC_KWH_H_ADR))
		{
			m_readWriteRequest->sObject[i].sValue.d = meterInfos.m_accKwhHour;
		}
		else if (boost::algorithm::iequals(DataAdr, ACC_KWH_LH_ADR))
		{
			m_readWriteRequest->sObject[i].sValue.d = meterInfos.m_accKwhLastHour;
		}
		else if (boost::algorithm::iequals(DataAdr, ACC_KWH_D_ADR))
		{
			m_readWriteRequest->sObject[i].sValue.d = meterInfos.m_accKwhDay;
		}
		else
			m_readWriteRequest->sObject[i].usState = DEVIO_BAD_PARAMETERS;

	}
}


bool ActionReadData::StringValueToDevioValue(IN const std::string&value, IN USHORT& typeDevio, OUT _DEVIO_VALUE& devioValue)
{
	switch (typeDevio)
	{
	case DEVIO_DATA_BOOL:
	{
		bool bVal = false;
		if (StringToValue<bool>(value.c_str(), bVal))
		{
			devioValue.b = bVal;
			return true;
		}
	}
	break;

	case DEVIO_DATA_BYTE:
	{
		BYTE byVal = 0;
		if (StringToValue<BYTE>(value.c_str(), byVal))
		{
			devioValue.by = byVal;
			return true;
		}
	}
	break;
	case DEVIO_DATA_USHORT:
	{
		USHORT usVal = 0;
		if (StringToValue<USHORT>(value.c_str(), usVal))
		{
			devioValue.us = usVal;
			return true;
		}
	}
	break;
	case DEVIO_DATA_SHORT:
	{
		SHORT sVal = 0;
		if (StringToValue<SHORT>(value.c_str(), sVal))
		{
			devioValue.s = sVal;
			return true;
		}
	}
	break;
	case DEVIO_DATA_UINT:
	{
		UINT uiVal = 0;
		if (StringToValue<UINT>(value.c_str(), uiVal))
		{
			devioValue.ui = uiVal;
			return true;
		}
	}
	break;
	case DEVIO_DATA_INT:
	{
		INT iVal = 0;
		if (StringToValue<INT>(value.c_str(), iVal))
		{
			devioValue.i = iVal;
			return true;
		}
	}
	break;
	case DEVIO_DATA_ULONG:
	{
		ULONG ulVal = 0;
		if (StringToValue<ULONG>(value.c_str(), ulVal))
		{
			devioValue.ul = ulVal;
			return true;
		}
	}
	break;
	case DEVIO_DATA_LONG:
	{
		LONG lVal = 0;
		if (StringToValue<LONG>(value.c_str(), lVal))
		{
			devioValue.l = lVal;
			return true;
		}
	}
	break;
	case DEVIO_DATA_FLOAT:
	{
		FLOAT fVal = 0;
		if (StringToValue<FLOAT>(value.c_str(), fVal))
		{
			devioValue.f = fVal;
			return true;
		}
	}
	break;
	case DEVIO_DATA_DOUBLE:
	{
		DOUBLE dblVal = 0;
		if (StringToValue<DOUBLE>(value.c_str(), dblVal))
		{
			devioValue.d = dblVal;
			return true;
		}
	}
	break;
	}

	return false;
}

} }
