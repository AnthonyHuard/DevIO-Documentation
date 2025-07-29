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
#include "ActionWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace AK255IE {


ActionWriteVal::ActionWriteVal(Equipment & equipment, const std::string& node, const std::string& cid, const std::string& vid, const std::string& val)
	: Action(equipment),
	m_node(node),
	m_cid(cid),
	m_vid(vid),
	m_val(val)
{
}

std::string ActionWriteVal::traceName() const
{
	return "write value";
}

Action::Result ActionWriteVal::start()
{
	std::stringstream iss;

	iss << "<cmd action= \"write_val\" lang = \"E\" date_format=\"2\" time_format=\"1\"";

	if (m_equipment.getEqVersion() == Equipment::AKCS)
	{
		iss << " user = \"" << m_equipment.getUser() << "\""
			<< " password = \"" << m_equipment.getPwd() << "\">";
	}
	else if (m_equipment.getEqVersion() == Equipment::AK2555)
	{
		iss << " auth = \"" << m_equipment.getPwd()  << "\""
			<< " acct = \"" << m_equipment.getUser() << "\">";
	}

	iss << "<val"
		<< " nodetype =\"" << 16 << "\""
		<< " node =\"" << m_node << "\""
		<< " cid =\"" << m_cid << "\""
		<< " vid =\"" << m_vid << "\""
		<< " set =\"" << m_val << "\""
		<< "/>"

		<< "</cmd>";


	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", iss.str()), this, &ActionWriteVal::subActionHttpPostCompleted);
}


Action::Result ActionWriteVal::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 200)
	{
		return Failed;
	}

	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	std::string xmlError;

	if (checkXmlError(xmlDoc, xmlError) == Failed)
	{
		return Failed;
	}

	xmlFreeDoc(xmlDoc);
	return Completed;
}

ActionSetOverrideZone::ActionSetOverrideZone(Equipment & equipment, UINT indexZone, State state)
	:	Action(equipment),
		m_index(indexZone),
		m_state(state)
{
}

std::string ActionSetOverrideZone::traceName() const
{
	return "set override zone";
}

Action::Result ActionSetOverrideZone::start()
{
	std::stringstream iss;

	iss << "<cmd action= \"set_zone_override\" lang = \"E\" date_format=\"2\" time_format=\"1\"";

	if (m_equipment.getEqVersion() == Equipment::AKCS)
	{
		iss << " user = \"" << m_equipment.getUser() << "\""
			<< " password = \"" << m_equipment.getPwd() << "\"";
	}
	else if (m_equipment.getEqVersion() == Equipment::AK2555)
	{
		iss << " auth = \"" << m_equipment.getPwd() << "\""
			<< " acct = \"" << m_equipment.getUser() << "\"";
	}

	iss << " index =\""		<< m_index					<< "\""
		<< " state =\""		<< m_state					<< "\""
		<< "/>";

	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", iss.str()), this, &ActionSetOverrideZone::subActionHttpPostCompleted);
}


Action::Result ActionSetOverrideZone::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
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
		return Failed;
	}

	xmlFreeDoc(xmlDoc);
	return Completed;
}
// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (!m_readWriteRequest->usNumberOfData)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	
	if (m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if (!strstr(reinterpret_cast<char*>(m_readWriteRequest->aucBlocParameters), "-SINGLEWRITE"))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): -SINGLEWRITE parameter not found")
			% m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);

	if (blocAdr.find(BLOC_ZONE_STATE) != std::string::npos)
	{
		for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			std::string DataAdr((PSZ)m_readWriteRequest->sObject[i].aucAddress);
			UINT index = 0;
			StringToValue<UINT>(DataAdr.c_str(), index);

			if (m_readWriteRequest->sObject[i].usType == DEVIO_DATA_STRING && m_readWriteRequest->sObject[i].sValue.sBuffer.usLength >= 2)
			{
				char* pszValue = new char[m_readWriteRequest->sObject[i].sValue.sBuffer.usLength / 2];
				PSHORT pshortValue = (PSHORT)m_readWriteRequest->sObject[i].sValue.sBuffer.pvData;

				for (unsigned short usCmp = 0; usCmp < (m_readWriteRequest->sObject[0].sValue.sBuffer.usLength / 2); usCmp++)
				{
					pszValue[usCmp] = (char)pshortValue[usCmp];
				}

				std::string sValue(pszValue, m_readWriteRequest->sObject[i].sValue.sBuffer.usLength / 2);

				if (boost::algorithm::iequals(sValue.c_str(), "AUTO"))
				{
					return startSubAction(new ActionSetOverrideZone(m_equipment, index, ActionSetOverrideZone::AUTO), this, &ActionWriteData::subActionSetOverrideZoneCompleted);
				}
				else if (boost::algorithm::iequals(sValue.c_str(), "Manual on"))
				{
					return startSubAction(new ActionSetOverrideZone(m_equipment, index, ActionSetOverrideZone::MANUAL_ON), this, &ActionWriteData::subActionSetOverrideZoneCompleted);
				}
				else if (boost::algorithm::iequals(sValue.c_str(), "Manual off"))
				{
					return startSubAction(new ActionSetOverrideZone(m_equipment, index, ActionSetOverrideZone::MANUAL_OFF), this, &ActionWriteData::subActionSetOverrideZoneCompleted);
				}
				else
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): write (%s) forbidden ! only Auto, Manual On or Manual off are accpted ") % m_equipment.id %sValue;

			}
		}
	}
	else if (blocAdr.find(BLOC_GD_PARAMETERS) != std::string::npos)
	{
		for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			std::string DataAdr((PSZ)m_readWriteRequest->sObject[i].aucAddress);
			std::string node, cid, vid;
			getInfosDataAddress(DataAdr, node, cid, vid);

			std::string val = DevIODecimalValue2Text(e_DEVIO_Objects(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue);

			if (val.length() && node.length() && cid.length() && vid.length())
			{
				return startSubAction(new ActionWriteVal(m_equipment, node, cid, vid, val), this, &ActionWriteData::subActionWriteValCompleted);
			}
			else
			{
				setAllDataState(DEVIO_BAD_PARAMETERS);
				return Failed;
			}
		}
	}
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): write (%s) forbidden in bloc (%s) ") % m_equipment.id %blocAdr;

	setAllDataState(DEVIO_ILLEGAL);
	return Failed;
}


Action::Result ActionWriteData::subActionSetOverrideZoneCompleted(Result subActionResult, ActionSetOverrideZone & subAction)
{
	if(subActionResult == Failed)
		setAllDataState(DEVIO_NO_OK);
	else
		setAllDataState(DEVIO_OK);

	return subActionResult;
}

Action::Result ActionWriteData::subActionWriteValCompleted(Result subActionResult, ActionWriteVal & subAction)
{
	if (subActionResult == Failed)
		setAllDataState(DEVIO_NO_OK);
	else
		setAllDataState(DEVIO_OK);

	return subActionResult;
}

} }
