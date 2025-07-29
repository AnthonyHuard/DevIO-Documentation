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
#include "ActionReadFileSINUMERIK.h"
#include "ActionCallFileMethod.h"

namespace DevIO { namespace OPCUAClientIE {

ActionReadFileSINUMERIK::ActionReadFileSINUMERIK(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest, const std::string& objectNodeName, const std::string& destination, const std::string& source,
	const std::string& blocParameters, const std::string& file, const std::string& wksDir)
	: ActionReadWriteFile(equipment, fileRequest)
	, m_fileType(0)
	, m_maxLengthByRequest(2000)
	, m_objectNodeName(objectNodeName)
	, m_destination(destination)
	, m_source(source)
	, m_blocParameters(blocParameters)
	, m_file(file)
	, m_wksDir(wksDir)
	, m_data("")
{
}

std::string ActionReadFileSINUMERIK::traceName() const
{
	std::ostringstream msg;
	msg << "reading file<" << m_file << ">";
	return msg.str().c_str();
}

Action::Result ActionReadFileSINUMERIK::start()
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

	// the node of the object that provides the method open.
	std::string objectNodeName = m_objectNodeName;
	objectNodeName += "/" + Interface::global().getNamespaceIndex() + ":";
	objectNodeName += m_file;

	fileMethods fileMethod = open;
	VariantCollection ^inputArguments = gcnew VariantCollection();
	// mode : Read-> 1   
	// the file is opened for reading. If this bit is not set the Read Method cannot be executed.
	inputArguments->Add(Variant(Convert::ToByte(OpenFileMode::Read), TypeInfo::Scalars::Byte));
	return startSubAction(new ActionCallFileMethod(m_equipment, fileMethod, inputArguments, m_blocParameters, m_source, m_destination, m_file, objectNodeName), this, &ActionReadFileSINUMERIK::subActionCallFileOpenMethodCompleted);
}

Action::Result ActionReadFileSINUMERIK::subActionCallFileOpenMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction)
{
	if (subActionResult == Failed)
	{
		setState(subAction.failureReason());
		return subActionResult;
	}

	// FileHandle can be used for reading the file by calling the Read method and closing he file by calling the Close method.
	VariantCollection ^outputArguments = gcnew VariantCollection();
	outputArguments = subAction.outputVariantArguments();
	if (outputArguments == nullptr)
	{
		setState(subAction.failureReason());
		return subActionResult;
	}

	if (outputArguments->Count == 0)
	{
		setState(DEVIO_NO_OK);
		return Failed;
	}

	return subActionReadFile((UINT)outputArguments[0].Value);
}

Action::Result ActionReadFileSINUMERIK::subActionReadFile(UINT fileHandle)
{
	// the node of the object that provides the method read.
	std::string objectNodeName = m_objectNodeName;
	objectNodeName += "/" + Interface::global().getNamespaceIndex() + ":";
	objectNodeName += m_file;

	fileMethods fileMethod = read;
	VariantCollection ^inputArguments = gcnew VariantCollection();
	// fileHandle is valid while the session is open.
	inputArguments->Add(Variant(Convert::ToUInt32(fileHandle), TypeInfo::Scalars::UInt32));
	inputArguments->Add(Variant(m_maxLengthByRequest, TypeInfo::Scalars::Int32));

	return startSubAction(new ActionCallFileMethod(m_equipment, fileMethod, inputArguments, m_blocParameters, m_source, m_destination, m_file, objectNodeName, fileHandle), this, &ActionReadFileSINUMERIK::subActionCallFileReadMethodCompleted);
}

Action::Result ActionReadFileSINUMERIK::subActionCallFileReadMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction)
{
	if (subActionResult == Failed)
	{
		setState(subAction.failureReason());
		return subActionResult;
	}

	// outputArguments contains the returned data of the file.
	VariantCollection ^outputArguments = gcnew VariantCollection();
	outputArguments = subAction.outputVariantArguments();
	if (outputArguments == nullptr)
	{
		setState(subAction.failureReason());
		return subActionResult;
	}

	if (outputArguments->Count == 0)
	{
		setState(DEVIO_NO_OK);
		return Failed;
	}

	// If the ByteString is empty it indicates that the end of the file is reached.
	std::string data = msclr::interop::marshal_as<std::string>(System::Text::Encoding::UTF8->GetString((array<BYTE>^)outputArguments[0].Value));	
	if (data.empty())
	{
		// save data in destination.
		return saveOutputData(m_data, subAction.fileHandle());
	}

	m_data += data;
	return subActionReadFile(subAction.fileHandle());
}

Action::Result ActionReadFileSINUMERIK::saveOutputData(const std::string& data, UINT fileHandle)
{
	std::ofstream destination(m_destination.c_str(), std::ios::out | std::ios::trunc);
	if (!destination.good())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): write destination file Error in(%s)")
			% m_equipment.id
			% m_destination.c_str();
		setState(DEVIO_NO_OK);
		return Failed;
	}

	destination << data << std::endl;
	destination.close();


	// the node of the object that provides the method close.
	std::string objectNodeName = m_objectNodeName;
	objectNodeName += "/" + Interface::global().getNamespaceIndex() + ":";
	objectNodeName += m_file;

	fileMethods fileMethod = close;
	VariantCollection ^inputArguments = gcnew VariantCollection();
	// call the Close Method to release the handle when they do not need access to the file anymore.
	inputArguments->Add(Variant(fileHandle, TypeInfo::Scalars::UInt32));

	return startSubAction(new ActionCallFileMethod(m_equipment, fileMethod, inputArguments, m_blocParameters, m_source, m_destination, m_file, objectNodeName, fileHandle), this, &ActionReadFileSINUMERIK::subActionCallFileCloseMethodCompleted);
}

Action::Result ActionReadFileSINUMERIK::subActionCallFileCloseMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction)
{
	if (subActionResult == Failed)
	{
		setState(subAction.failureReason());
		return subActionResult;
	}

	return Completed;
}
}}