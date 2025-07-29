//-----------------------------------------------------------------------------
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

#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "Equipment.h"
#include "ActionWriteData.h"
#include "ActionCallMethod.h"

namespace DevIO { namespace OPCUAClientIE {
// class ActionWriteData
ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData(equipment, readWriteRequest)
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if (!checkEquipmentConnected())
	{
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Un input/output périodique ne fait que du read
		setAllDataState(DEVIO_NO_BD_REFRESH);
		return Completed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	std::string blocParameters((PSZ)m_readWriteRequest->aucBlocParameters);
	bool isMethod = Interface::global().parameters[Interface::ParamMethod].in((PCSTR)blocParameters.c_str()).isSet();

	if (!m_readWriteRequest->usNumberOfData && !isMethod)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	if (isMethod) //call method
	{
		return callMethod(blocAddress, blocParameters);
	}
	else //write data
	{
		return writeData(blocAddress, blocParameters);
	}
	
	return Completed;
}

Action::Result ActionWriteData::writeData(const std::string& blocAddress, const std::string& blocParameters)
{
	for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
		std::string dataAddress((PSZ)object.aucAddress);
		std::string nodeName = getNodeName(object, dataAddress, blocAddress, blocParameters);

		Variant ^variant = devioToOpcVariant(object);
		if (variant != nullptr)
		{
			WriteData(gcnew String(nodeName.c_str()), variant);
			setDataState(usCmp, DEVIO_OK);
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Failed to write data(%s)")
				% m_equipment.id
				% dataAddress;
			setDataState(usCmp, DEVIO_NO_BD_REFRESH);
		}
	}
	return Completed;
}

Action::Result ActionWriteData::callMethod(const std::string& blocAddress, const std::string& blocParameters)
{
	try
	{
		boost::regex InputaddressFilter("In_([0-9]+)");
		VariantCollection ^inputArguments = gcnew VariantCollection();
		SortedDictionary<int, Variant>^ inputArgumentsDictionary = gcnew SortedDictionary<int, Variant>();
		for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
		{
			DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
			std::string dataAddress((PSZ)object.aucAddress);

			boost::smatch result;
			if (!boost::regex_match(dataAddress, result, InputaddressFilter))
				continue;

			Variant ^variant = devioToOpcVariant(object);
			if (variant->Value != nullptr)
			{
				int inputIndex = atoi(result.str(1).c_str());
				if (!inputArgumentsDictionary->ContainsKey(inputIndex))
					inputArgumentsDictionary->Add(inputIndex, (Variant)variant);
				else
					inputArgumentsDictionary[inputIndex] = (Variant)variant;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Failed to get input argument(%s)")
					% m_equipment.id
					% dataAddress;
				setDataState(usCmp, DEVIO_NO_BD_REFRESH);
				return Failed;
			}
		}

		if (inputArgumentsDictionary->Count !=0)
		{
			// array of input arguments for the method
			for (auto it = inputArgumentsDictionary->GetEnumerator(); it.MoveNext();)
				inputArguments->Add(it.Current.Value);
		}
		
		return startSubAction(new ActionCallMethod(m_equipment, blocAddress, blocParameters, inputArguments), this, &ActionWriteData::subActionCallMethodCompleted);
	}
	catch (Exception ^e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): call Method(%s)\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(e->ToString());
		return Failed;
	}
	return Completed;
}

Action::Result ActionWriteData::subActionCallMethodCompleted(Result subActionResult, ActionCallMethod & subAction)
{
	if (subActionResult == Failed)
	{
		setAllDataState(subAction.failureReason());
		return subActionResult;
	}

	VariantCollection ^outputArguments = subAction.outputVariantArguments();
	if (outputArguments == nullptr)
	{
		setAllDataState(subAction.failureReason());
		return subActionResult;
	}

	for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
		std::string dataAddress((PSZ)object.aucAddress);

		if (dataAddress == "StatusCode")
		{
			Variant^ variant = gcnew Variant(subAction.statusCode(), TypeInfo::Scalars::StatusCode);
			USHORT usState = m_equipment.opcVariantToDevio(object.usType, 0, DEVIO_MAX_OBJECTS, variant, object.sValue);
			setDataState(usCmp, usState);
			continue;
		}

		boost::smatch result;
		if (!boost::regex_match(dataAddress, result, boost::regex("Out_([0-9])+")))
			continue;

		int outputIndex = atoi(result.str(1).c_str());
		if (outputIndex >= outputArguments->Count)
			continue;

		USHORT usLengthMax = 0, usObjectType = DEVIO_MAX_OBJECTS;
		if (object.usType == DEVIO_DATA_ARRAY || object.usType == DEVIO_DATA_STRING)
		{
			usLengthMax = object.sValue.sBuffer.usLengthMax;
			usObjectType = object.sValue.sBuffer.usObjectType;
		}

		USHORT usState = m_equipment.opcVariantToDevio(object.usType, usObjectType, usLengthMax, outputArguments[outputIndex], object.sValue);
		setDataState(usCmp, usState);
	}

	return subActionResult;
}

void ActionWriteData::WriteData(String ^nodeName, Variant ^value)
{
	WriteValue ^valueToWrite = gcnew WriteValue();
	valueToWrite->NodeId = Interface::global().GetNodeId(m_equipment.session(), nodeName);
	valueToWrite->AttributeId = Attributes::Value;
	valueToWrite->Value->Value = value;
	valueToWrite->Value->StatusCode = StatusCodes::Good;
	valueToWrite->Value->ServerTimestamp = DateTime::MinValue;
	valueToWrite->Value->SourceTimestamp = DateTime::MinValue;

	WriteValueCollection ^valuesToWrite = gcnew WriteValueCollection();
	valuesToWrite->Add(valueToWrite);
	WriteData(valuesToWrite);
}

void ActionWriteData::WriteData(WriteValueCollection ^values)
{
	StatusCodeCollection ^results;
	DiagnosticInfoCollection ^diagnosticInfos;
	m_equipment.session()->Write(nullptr, values, results, diagnosticInfos);
}

ActionCallMethod::ActionCallMethod(Equipment & equipment, const std::string& methodName, const std::string& blocParameters, VariantCollection ^inputArguments)
	: Action(equipment)
	, m_methodName(methodName)
	, m_blocParameters(blocParameters)
	, m_inputArguments(inputArguments)
{
}

std::string ActionCallMethod::traceName() const
{
	return "call method";
}

Action::Result ActionCallMethod::start()
{
	try
	{
		// noeud d'objet qui fournit la méthode.
		// EquipmentAddress / AbsolutePath[separator]EquipmentAddress
		std::string object = std::string();
		if (m_equipment.nodeID())
			object = m_equipment.equipmentBranch();
		else
			object = equipmentNodeName();

		String ^ ssObject = gcnew String(object.c_str());
		NodeId ^objectId = Interface::global().GetNodeId(m_equipment.session(), ssObject);
		if (objectId == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): call method(objectId not found for %s)\n")
				% m_equipment.id
				% object;
			m_failureReason = DEVIO_NO_BD_REFRESH;
			return Failed;
		}

		// noeud de méthode à appeler
		// EquipmentAddress[separator]BlocAddress / AbsolutePath[separator]EquipmentAddress[separator]BlocAddress
		std::string blocIndex = std::string();
		std::string method = std::string();
		if (m_equipment.nodeID())
			method = m_methodName;
		else
			method = blocNodeName(m_methodName, m_blocParameters, blocIndex);

		String ^ ssMethod = gcnew String(method.c_str());
		NodeId ^methodId = Interface::global().GetNodeId(m_equipment.session(), ssMethod);
		if (methodId == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): call method(NodeId not found for %s)\n")
				% m_equipment.id
				% method;
			m_failureReason = DEVIO_NO_BD_REFRESH;
			return Failed;
		}
			
		CallMethodRequestCollection ^methodsToCall = gcnew CallMethodRequestCollection();
		CallMethodRequest ^methodToCall = gcnew CallMethodRequest();
		methodToCall->ObjectId = objectId;
		methodToCall->MethodId = methodId;
		methodToCall->InputArguments = m_inputArguments;
		methodsToCall->Add(methodToCall);

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): calling method <%s>")
			% m_equipment.id
			% method;
		for (int i = 0; i < m_inputArguments->Count; ++i)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): arg[%s] : <%s> <%s>")
				% m_equipment.id
				% i
				% msclr::interop::marshal_as<std::string>(methodToCall->InputArguments[i].GetType()->ToString())
				% msclr::interop::marshal_as<std::string>(methodToCall->InputArguments[i].ToString());
		}
		CallMethodResultCollection ^results = nullptr;
		DiagnosticInfoCollection ^diagnosticInfos = nullptr;
		ResponseHeader ^responseHeader = m_equipment.session()->Call(
			nullptr,
			methodsToCall,
			results,
			diagnosticInfos);

		ClientBase::ValidateResponse(results, methodsToCall);
		ClientBase::ValidateDiagnosticInfos(diagnosticInfos, methodsToCall);

		if(results == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): call method(no result collection to display)\n")
				% m_equipment.id;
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
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): call method argument [%s] (%s)\n")
							% m_equipment.id
							% j
							% msclr::interop::marshal_as<std::string>(results[i]->InputArgumentResults[j].ToString());
						m_statusCode = results[i]->InputArgumentResults[j];
						m_failureReason = DEVIO_MAX_ECHANGES;
						return Completed;
					}
				}
			}

			if (StatusCode::IsBad(results[i]->StatusCode))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): call method status code (%s)\n")
					% m_equipment.id
					% msclr::interop::marshal_as<std::string>(results[i]->StatusCode.ToString());
				m_statusCode = results[i]->StatusCode;
				m_failureReason = DEVIO_MAX_ECHANGES;
				return Completed;
			}

			if (results[i]->OutputArguments == nullptr)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): call method (no output arguments to display)\n")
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): call method exception (%s)\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(e->ToString());
		m_failureReason = DEVIO_NO_BD_REFRESH;
		return Failed;
	}

	m_failureReason = DEVIO_OK;
	return Completed;
}
}}