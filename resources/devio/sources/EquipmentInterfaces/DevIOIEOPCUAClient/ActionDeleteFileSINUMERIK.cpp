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
#include "ActionDeleteFileSINUMERIK.h"
#include "ActionCallFileMethod.h"

namespace DevIO { namespace OPCUAClientIE {

ActionDeleteFileSINUMERIK::ActionDeleteFileSINUMERIK(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest, const std::string& objectNodeName, const std::string& source,
	const std::string& blocParameters, const std::string& file)
	: ActionReadWriteFile(equipment, fileRequest)
	, m_fileType(0)
	, m_objectNodeName(objectNodeName)
	, m_source(source)
	, m_blocParameters(blocParameters)
	, m_file(file)
{
}

std::string ActionDeleteFileSINUMERIK::traceName() const
{
	std::ostringstream msg;
	msg << "deleting file<" << m_file << ">";
	return msg.str().c_str();
}

Action::Result ActionDeleteFileSINUMERIK::start()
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

	for (DEVIO_OBJECT_NUMBER i = 0; i < m_fileRequest->usNumberOfData; ++i)
	{
		if (strcmp((PSZ)m_fileRequest->sObject[i].aucAddress, "-FT") == 0)
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_fileRequest->sObject[i].usType), m_fileRequest->sObject[i].sValue);
			devioValue >> m_fileType;
			break;
		}
	}

	// The node of the file or directory to delete.
	std::string fileDirNodeName = m_objectNodeName;
	fileDirNodeName += "/" + Interface::global().getNamespaceIndex() + ":";
	fileDirNodeName += m_file;

	String ^ ssObject = gcnew String(fileDirNodeName.c_str());
	NodeId ^nodeId = Interface::global().GetNodeId(m_equipment.session(), ssObject);
	if (nodeId == nullptr)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): node Id not found for %s\n")
			% m_equipment.id
			% m_file;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	fileMethods fileMethod = deleteFile;
	VariantCollection ^inputArguments = gcnew VariantCollection();
	inputArguments->Add(Variant(nodeId, TypeInfo::Scalars::NodeId));
	return startSubAction(new ActionCallFileMethod(m_equipment, fileMethod, inputArguments, m_blocParameters, m_source, "", m_file, fileDirNodeName), this, &ActionDeleteFileSINUMERIK::subActionCallFileDeleteMethodCompleted);
}

Action::Result ActionDeleteFileSINUMERIK::subActionCallFileDeleteMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction)
{
	if (subActionResult == Failed)
	{
		// Bad_NotFound, Bad_InvalidState, Bad_UserAccessDenied	
		setState(subAction.failureReason());
		return subActionResult;
	}

	return Completed;
}
}}