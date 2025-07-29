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
#include "ActionCallFileMethod.h"

namespace DevIO { namespace OPCUAClientIE {

ActionCallFileMethod::ActionCallFileMethod(Equipment & equipment, fileMethods& fileMethod, VariantCollection ^inputArguments, const std::string& blocParameters,
	const std::string& source, const std::string& destination, const std::string& file, const std::string& objectNodeName, UINT fileHandle)
	: Action(equipment)
	, m_fileMethod(fileMethod)
	, m_inputArguments(inputArguments)
	, m_blocParameters(blocParameters)
	, m_source(source)
	, m_destination(destination)
	, m_file(file)
	, m_objectNodeName(objectNodeName)
	, m_fileHandle(fileHandle)
{
}

std::string ActionCallFileMethod::traceName() const
{
	return "call file method";
}

NodeId ^ActionCallFileMethod::GetMethodParent(NodeId ^methodNodeId)
{
	array<byte> ^continuationPoints;
	ReferenceDescriptionCollection ^references = gcnew ReferenceDescriptionCollection();
	m_equipment.session()->Browse(
		nullptr,
		nullptr,
		methodNodeId,
		0u,
		BrowseDirection::Inverse, //browse in inverse direction
		ReferenceTypeIds::HierarchicalReferences,
		true,
		(UINT32)(NodeClass::Object),
		continuationPoints,
		references); //get all parent references

	NodeId ^ parentNode = ExpandedNodeId::ToNodeId(references[0]->NodeId, m_equipment.session()->NamespaceUris); //return the NodeId converted from an ExpandedNodeId
	return parentNode;
}

Action::Result ActionCallFileMethod::start()
{
	std::string method = std::string();
	try
	{
		// noeud de méthode à appeler (ns=file browse namespaceIndex;s=fileName with extention/file method browse namespaceIndex:file method)
		// File Type : Open/ Close/ Read/ Write/ GetPosition/ SetPosition
		// File System : Delete/ CreatFile/ CreatDirectoty 
		switch (m_fileMethod)
		{
			case open:
				method += "Open";
				break;
			case write: // Write data to file.
				method += "Write";
				break;
			case read: // Read data file.
				method += "Read";
				break;
			case close: // Close the file.
				method += "Close";
				break;
			case createFile: // create a new File.
				method += "CreateFile";
				break;
			case createDirectory: // create a new File Directory.
				method += "createDirectory";
				break;
			case deleteFile: // delete a file or directory.
				method += "Delete";
				break;
			default:
			{
				m_failureReason = DEVIO_NO_OK;
				return Failed;
			}
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): call method %s\n")
			% m_equipment.id
			% method;

		String ^ ssObject = gcnew String(m_objectNodeName.c_str());
		NodeId ^objectId = Interface::global().GetNodeId(m_equipment.session(), ssObject);
		if (objectId == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): call method %s (objectId not found for %s)\n")
				% m_equipment.id
				% method
				% m_file;
			m_failureReason = DEVIO_NO_OK;
			return Failed;
		}

		// noeud de méthode à appeler
		std::string m = m_objectNodeName;
		if (!Interface::global().parameters[Interface::ParamFileMethodIndex].in((PCSTR)m_blocParameters.c_str()).isSet())
			m+= "/" + Interface::global().getNamespaceIndex() + ":";
		else
		{
			std::string methodIndex = std::string();
			Interface::global().parameters[Interface::ParamFileMethodIndex].in((PCSTR)m_blocParameters.c_str()).getValue(methodIndex);
			m += "/" + methodIndex + ":";
		}
			
		m+= method;
		String ^ ssMethod = gcnew String(m.c_str());
		NodeId ^methodId = Interface::global().GetNodeId(m_equipment.session(), ssMethod);
		if (methodId == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): call method %s (NodeId not found for %s)\n")
				% m_equipment.id
				% method
				% m_file;
			m_failureReason = DEVIO_NO_BD_REFRESH;
			return Failed;
		}

		CallMethodRequestCollection ^methodsToCall = gcnew CallMethodRequestCollection();
		CallMethodRequest ^methodToCall = gcnew CallMethodRequest();
		methodToCall->ObjectId = objectId;
		methodToCall->MethodId = methodId;
		methodToCall->InputArguments = m_inputArguments;
		methodsToCall->Add(methodToCall);

		CallMethodResultCollection ^results = nullptr;
		DiagnosticInfoCollection ^diagnosticInfos = nullptr;
		ResponseHeader ^responseHeader = m_equipment.session()->Call(
			nullptr,
			methodsToCall,
			results,
			diagnosticInfos);

		ClientBase::ValidateResponse(results, methodsToCall);
		ClientBase::ValidateDiagnosticInfos(diagnosticInfos, methodsToCall);

		if (results == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): call method %s (no result collection to display)\n")
				% m_equipment.id
				% method;
			m_failureReason = DEVIO_MAX_ECHANGES;
			return Failed;
		}

		m_statusCode = gcnew StatusCode();
		m_outputVariantArguments = gcnew VariantCollection();
		for (int i = 0; i < results->Count; i++)
		{
			if (results[i]->InputArgumentResults != nullptr)
			{
				for (int j = 0; j < results[i]->InputArgumentResults->Count; j++)
				{
					if (StatusCode::IsBad(results[i]->InputArgumentResults[j]))
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error call file method %s (%s)\n")
							% m_equipment.id
							% method
							% msclr::interop::marshal_as<std::string>(results[i]->InputArgumentResults[j].ToString());
						m_statusCode = results[i]->InputArgumentResults[j];
						m_failureReason = DEVIO_MAX_ECHANGES;
						return Failed;
					}
				}
			}

			if (StatusCode::IsBad(results[i]->StatusCode))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error call file method %s (%s)\n")
					% m_equipment.id
					% method
					% msclr::interop::marshal_as<std::string>(results[i]->StatusCode.ToString());
				m_statusCode = results[i]->InputArgumentResults[i];
				m_failureReason = DEVIO_MAX_ECHANGES;
				return Failed;
			}

			if (results[i]->OutputArguments == nullptr)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error call file method(no output arguments to display)\n")
					% m_equipment.id;
				m_failureReason = DEVIO_MAX_ECHANGES;
				return Failed;
			}

			// update the output arguments.	
			m_outputVariantArguments = results[i]->OutputArguments;
		}
	}
	catch (Exception ^e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error call file method %s (%s)\n")
			% m_equipment.id
			% method
			% msclr::interop::marshal_as<std::string>(e->ToString());
		m_failureReason = DEVIO_NO_OK;
		return Failed;
	}

	m_failureReason = DEVIO_OK;
	return Completed;
}
}}