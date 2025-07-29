//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "ActionReadWriteFile.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace OPCUAClientIE {

const ActionReadWriteFile::mapOfsinumerikDir ActionReadWriteFile::m_mapOfsinumerikDir = {
	{ "MPF.DIR", mpf },
	{ "SPF.DIR", spf },
	{ "WKS.DIR", wks },
};

ActionReadWriteFile::ActionReadWriteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: Action(equipment)
	, m_fileRequest(fileRequest)
{
}

void ActionReadWriteFile::clean()
{
	Action::clean();
	setState(m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION);
}

void ActionReadWriteFile::setState(USHORT usState)
{
	m_fileRequest->usState = usState;
	m_fileRequest->sTime = DevIOTime::now();
}

bool ActionReadWriteFile::objectNodeName(const std::string& path, std::string& file, std::string& objectNodeName, USHORT failureReason, std::string& wksDir)
{
	try
	{
		boost::smatch mr;
		if (!boost::regex_match(path, mr, boost::regex("\\\\?(.*)?\\\\([\\w\\.]+)")))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad file Dir %s")
				% m_equipment.id
				% path;
			failureReason = DEVIO_NO_OK;
			return false;
		}

		std::string wksDir = mr[1].str();
		file = mr[2].str();

		// the node of the object that provides the method
		std::string nodeName = equipmentNodeName();
		nodeName += wksDir;
		if (!nodeName.empty())
		{
			if (m_equipment.getEquipmentIndex().length() == 0)
				replaceAll(nodeName, "\\", "/" + Interface::global().getNamespaceIndex() + ":");
			else
				replaceAll(nodeName, "\\", "/" + m_equipment.getEquipmentIndex() + ":");

			objectNodeName += nodeName;
		}
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): %s")
			% m_equipment.id
			% e.what();
		failureReason = DEVIO_NO_OK;
		return false;
	}
	return true;
}

bool ActionReadWriteFile::objectNodeNameSinumeric(const std::string& path, std::string& file, std::string& objectNodeName, USHORT failureReason, std::string& wksDir)
{
	try 
	{
		// part programs (MPF.DIR), sub programs (SPF.DIR) and work pieces (WKS.DIR) 
		// \MPF.DIR\technilog.mpf, \SPF.DIR\technilog.mpf,  \WKS.DIR\wksDir\technilog.mpf.
		boost::smatch mr;
		if (!boost::regex_match(path, mr, boost::regex("\\\\?([\\w\\.]+)\\\\?([\\w\\.]+)?\\\\([\\w\\.]+)")))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad sinumerik Dir %s")
				% m_equipment.id
				% path;
			failureReason = DEVIO_BAD_CONFIG;
			return false;
		}

		std::string fileDir = mr[1].str();
		if (mr.size() > 2) wksDir = mr[2].str();
		file = mr[3].str();

		mapOfsinumerikDirIt it = m_mapOfsinumerikDir.find(fileDir);
		if (it == m_mapOfsinumerikDir.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad sinumerik Dir %s")
				% m_equipment.id
				% fileDir;
			failureReason = DEVIO_BAD_CONFIG;
			return false;
		}

		sinumerikDir dir = it->second;
		std::string opcUADIR = "Sinumerik";
		switch (dir)
		{
		case mpf:
			opcUADIR += "\\FileSystem\\Part Programs";
			break;
		case spf:
			opcUADIR += "\\FileSystem\\Sub Programs";
			break;
		case wks:
		{
			opcUADIR += "\\FileSystem\\Work Pieces\\";
			opcUADIR += wksDir;
		}
		break;
		default:
		{
			failureReason = DEVIO_NO_OK;
			return false;
		}
		}

		// the node of the object that provides the method
		std::string nodeName = opcUADIR;
		if (!nodeName.empty())
		{
			if (m_equipment.getEquipmentIndex().length() == 0)
				replaceAll(nodeName, "\\", "/" + Interface::global().getNamespaceIndex() + ":");
			else
				replaceAll(nodeName, "\\", "/" + m_equipment.getEquipmentIndex() + ":");

			objectNodeName += nodeName;
		}
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): %s")
			% m_equipment.id
			% e.what();
		failureReason = DEVIO_NO_OK;
		return false;
	}

	return true;
}
}}