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
#include "ActionWriteFileSINUMERIK.h"
#include "ActionCallFileMethod.h"

namespace DevIO { namespace OPCUAClientIE {

ActionWriteFileSINUMERIK::ActionWriteFileSINUMERIK(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest, const std::string& objectNodeName, const std::string& destination, const std::string& source,
	const std::string& blocParameters, const std::string& file, const std::string& wksDir)
	: ActionReadWriteFile(equipment, fileRequest)
	, m_fileType(0)
	, m_objectNodeName(objectNodeName)
	, m_destination(destination)
	, m_source(source)
	, m_blocParameters(blocParameters)
	, m_file(file)
	, m_wksDir(wksDir)
{
}

std::string ActionWriteFileSINUMERIK::traceName() const
{
	std::ostringstream msg;
	msg << "writing file<" << m_file << ">";
	return msg.str().c_str();
}

Action::Result ActionWriteFileSINUMERIK::start()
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

	// Create Directory if doesn't exist
	// [in] String directoryName
	if (!m_wksDir.empty())
	{
		fileMethods fileMethod = createDirectory;
		VariantCollection ^inputArguments = gcnew VariantCollection();

		// mode : Write-> 2   
		// the file is opened for writing. If this bit is not set the Write Method cannot be executed.
		// If the flag is set to True, the file is created and opened for writing.
		inputArguments->Add(Variant(gcnew String(m_wksDir.c_str()), TypeInfo::Scalars::String));
		return startSubAction(new ActionCallFileMethod(m_equipment, fileMethod, inputArguments, m_blocParameters, m_source, m_destination, m_file, m_objectNodeName), this, &ActionWriteFileSINUMERIK::subActionCallCreatDirMethodCompleted);
	}

	// Create File if doesn't exist
	// [in] String fileName
	// [in] Boolean requestFileOpen
	fileMethods fileMethod = createFile;
	VariantCollection ^inputArguments = gcnew VariantCollection();

	// mode : Write-> 2   
	// the file is opened for writing. If this bit is not set the Write Method cannot be executed.
	// If the flag is set to True, the file is created and opened for writing.
	inputArguments->Add(Variant(gcnew String(m_file.c_str()), TypeInfo::Scalars::String));
	inputArguments->Add(Variant(Convert::ToBoolean(true), TypeInfo::Scalars::Boolean));
	return startSubAction(new ActionCallFileMethod(m_equipment, fileMethod, inputArguments, m_blocParameters, m_source, m_destination, m_file, m_objectNodeName), this, &ActionWriteFileSINUMERIK::subActionCallFileOpenMethodCompleted);
}

Action::Result ActionWriteFileSINUMERIK::subActionCallCreatDirMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction)
{
	if (subActionResult == Failed)
	{
		setState(subAction.failureReason());
		return subActionResult;
	}

	// The NodeId of the created directory Object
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

	// Create File if doesn't exist
	// [in] String fileName
	// [in] Boolean requestFileOpen
	fileMethods fileMethod = createFile;
	VariantCollection ^inputArguments = gcnew VariantCollection();

	// mode : Write-> 2   
	// the file is opened for writing. If this bit is not set the Write Method cannot be executed.
	// If the flag is set to True, the file is created and opened for writing.
	inputArguments->Add(Variant(gcnew String(m_file.c_str()), TypeInfo::Scalars::String));
	inputArguments->Add(Variant(Convert::ToBoolean(true), TypeInfo::Scalars::Boolean));
	return startSubAction(new ActionCallFileMethod(m_equipment, fileMethod, inputArguments, m_blocParameters, m_source, m_destination, m_file, m_objectNodeName), this, &ActionWriteFileSINUMERIK::subActionCallFileOpenMethodCompleted);
}

Action::Result ActionWriteFileSINUMERIK::subActionCallFileOpenMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction)
{
	if (subActionResult == Failed)
	{
		setState(subAction.failureReason());
		return subActionResult;
	}

	// The NodeId of the created file Object.
	// FileHandle can be used for writing the file by calling the Write method and closing he file by calling the Close method.
	VariantCollection ^outputArguments = gcnew VariantCollection();
	outputArguments = subAction.outputVariantArguments();
	if (outputArguments == nullptr)
	{
		setState(subAction.failureReason());
		return subActionResult;
	}

	if (outputArguments->Count < 2)
	{
		setState(DEVIO_NO_OK);
		return Failed;
	}

	// the node of the object that provides the method write.
	std::string objectNodeName = m_objectNodeName;
	objectNodeName += "/" + Interface::global().getNamespaceIndex() + ":";
	objectNodeName += m_file;

	fileMethods fileMethod = write;
	VariantCollection ^inputArguments = gcnew VariantCollection();
	// fileHandle is valid while the session is open.
	inputArguments->Add(Variant(Convert::ToUInt32(outputArguments[1].Value), TypeInfo::Scalars::UInt32));
	// Contains the data to be written at the position of the file.
	inputArguments->Add(Variant(gcnew String(m_source.c_str()), TypeInfo::Scalars::ByteString));

	return startSubAction(new ActionCallFileMethod(m_equipment, fileMethod, inputArguments, m_blocParameters, m_source, m_destination, m_file, objectNodeName, (UINT)outputArguments[1].Value), this, &ActionWriteFileSINUMERIK::subActionCallFileWriteMethodCompleted);
}

Action::Result ActionWriteFileSINUMERIK::subActionCallFileWriteMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction)
{
	// Bad_InvalidArgument, Bad_NotWritable, Bad_InvalidState.
	if (subActionResult == Failed)
	{
		setState(subAction.failureReason());
		return subActionResult;
	}

	// the node of the object that provides the method close.
	std::string objectNodeName = m_objectNodeName;
	objectNodeName += "/" + Interface::global().getNamespaceIndex() + ":";
	objectNodeName += m_file;

	fileMethods fileMethod = close;
	VariantCollection ^inputArguments = gcnew VariantCollection();
	// call the Close Method to release the handle when they do not need access to the file anymore.
	inputArguments->Add(Variant(subAction.fileHandle(), TypeInfo::Scalars::UInt32));

	return startSubAction(new ActionCallFileMethod(m_equipment, fileMethod, inputArguments, m_blocParameters, m_source, m_destination, m_file, objectNodeName, subAction.fileHandle()), this, &ActionWriteFileSINUMERIK::subActionCallFileCloseMethodCompleted);
}

Action::Result ActionWriteFileSINUMERIK::subActionCallFileCloseMethodCompleted(Result subActionResult, ActionCallFileMethod & subAction)
{
	if (subActionResult == Failed)
	{
		setState(subAction.failureReason());
		return subActionResult;
	}

	return Completed;
}
}}