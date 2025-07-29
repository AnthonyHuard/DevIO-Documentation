//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "Interface.h"
#include "Equipment.h"
#include "ActionDeleteFile.h"
#include "ActionDeleteFileSINUMERIK.h"
#include "ActionCallFileMethod.h"

namespace DevIO { namespace OPCUAClientIE {

ActionDeleteFile::ActionDeleteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWriteFile(equipment, fileRequest)
{
}

std::string ActionDeleteFile::traceName() const
{
	return "deleting file";
}

Action::Result ActionDeleteFile::start()
{
	if (!checkEquipmentConnected())
	{
		setState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if (m_fileRequest->usTypeIO != DEVIO_OUTPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setState(DEVIO_ILLEGAL);
		return Failed;
	}

	std::string wksDir = "";
	std::string file = "";
	std::string nodeName = "";
	USHORT failureReason = DEVIO_OK;

	std::string source = (PSZ)m_fileRequest->sFile.aucDirFileEquipment;
	std::string blocAddress((PSZ)m_fileRequest->aucBlocAddress);
	if (_stricmp(blocAddress.c_str(), "SINUMERIK") == 0)
	{
		if (!objectNodeNameSinumeric(source, file, nodeName, failureReason, wksDir)) 
			return Failed;
	}
	else
	{
		if (!objectNodeName(source, file, nodeName, failureReason, wksDir)) 
			return Failed;
	}

	std::string blocParameters = (PSZ)m_fileRequest->aucBlocParameters;
	return startSubAction(new ActionDeleteFileSINUMERIK(m_equipment, m_fileRequest, nodeName, source, blocParameters, file), this, &ActionDeleteFile::subActionDeleteFileSinumerikCompleted);
}

Action::Result ActionDeleteFile::subActionDeleteFileSinumerikCompleted(Result subActionResult, ActionDeleteFileSINUMERIK & subAction)
{
	setState(subAction.failureReason());
	return subActionResult;
}
}}