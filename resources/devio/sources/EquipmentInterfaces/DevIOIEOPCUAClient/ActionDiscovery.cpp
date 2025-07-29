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
#pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "stdafx.h"
#include "ActionDiscovery.h"
#include "Equipment.h"

namespace DevIO { namespace OPCUAClientIE {

	const std::map<unsigned int, std::string> opcDataTypeNames = {
		{ DataTypes::Boolean, "Boolean" },
		{ DataTypes::SByte, "SByte" },
		{ DataTypes::Byte, "Byte" },
		{ DataTypes::Int16, "Int16" },
		{ DataTypes::UInt16, "UInt16" },
		{ DataTypes::Int32, "Int32" },
		{ DataTypes::UInt32, "UInt32" },
		{ DataTypes::Int64, "Int64" },
		{ DataTypes::UInt64, "UInt64" },
		{ DataTypes::StatusCode, "StatusCode" },
		{ DataTypes::Float, "Float" },
		{ DataTypes::Double, "Double" },
		{ DataTypes::String, "String" },
		{ DataTypes::DateTime, "DateTime" },
		{ DataTypes::Guid, "Guid" },
		{ DataTypes::ByteString, "ByteString" },
		{ DataTypes::NodeId, "NodeId" },
		{ DataTypes::ExpandedNodeId, "ExpandedNodeId" },
		{ DataTypes::QualifiedName, "QualifiedName" },
		{ DataTypes::LocalizedText, "LocalizedText" },
		{ DataTypes::UtcTime, "UtcTime" }
	};

const std::set<std::string> ActionDiscovery::eventNames = boost::assign::list_of<std::string>("Message")("EventType")("Severity")("Retain")("EventId")
("EnabledState")("AckedState")("ActiveState")("EffectiveDisplayName")("Id")("DialogState")("Prompt")("ResponseOptionSet")
("DefaultResponse")("LastResponse")("OkResponse")("CancelResponse");
ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action(equipment)
	, m_discoveryRequest(discoveryRequest)
	, m_counter(0)
{
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}

void ActionDiscovery::clean()
{
	Action::clean();
}

Action::Result ActionDiscovery::start()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Discovery Processing ........");
	if (!checkEquipmentConnected())
	{
		m_discoveredEquipment.setState(DEVIO_EQUIPMENT_DISCONNECTION);
		m_discoveredEquipment.apply(m_discoveryRequest.data());
		return Failed;
	}

	if (discovery(m_equipment.equipmentBranch())) return Completed;
	return Failed;
}

// read method attributes.
void ActionDiscovery::readMethodAttributes(String ^nodeName, DataValueCollection ^%results)
{
	try
	{
		ReadValueIdCollection ^nodesToRead = gcnew ReadValueIdCollection();
		ReadValueId ^readUserExecutable = gcnew ReadValueId();
		readUserExecutable->NodeId = Interface::global().GetNodeId(m_equipment.session(), nodeName);
		if (readUserExecutable->NodeId == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): readMethodAttributes(node Id not found for <%s>)\n")
				% m_equipment.id
				% msclr::interop::marshal_as<std::string>(nodeName);
			return;
		}

		readUserExecutable->AttributeId = Attributes::UserExecutable;
		nodesToRead->Add(readUserExecutable);
		DiagnosticInfoCollection ^diagnosticInfos;
		m_equipment.session()->Read(nullptr, 0, TimestampsToReturn::Both, nodesToRead, results, diagnosticInfos);
	}
	catch (ServiceResultException^ e)
	{
	}
	catch (Exception ^)
	{
	}
	catch (...)
	{
	}
}

// read bloc attributes.
void ActionDiscovery::readBlocAttributes(ICollection<s_NODE_INFO^>^ %blocs)
{
	try
	{
		ReadValueIdCollection ^nodesToRead = gcnew ReadValueIdCollection();
		for each (auto item in blocs)
		{
			// nodeClass pour un bloc : Object , Method.
			if ((item->nodeClass & (int)NodeClass::Variable) != 0)
				continue;

			if (((item->nodeClass & (int)NodeClass::Object) != 0) && ((item->typeDefinition == ObjectTypeIds::FileType) ||
				(item->typeDefinition == ObjectTypeIds::AliasNameCategoryType) || (item->typeDefinition == ObjectTypeIds::ServerType)))
				continue;

			if (((item->nodeClass & (int)NodeClass::Method) != 0) && !Interface::global().discoverMethods())
				continue;

			std::string blocAddress = getBlocAddress(item);
			std::string blocNode = nodeName(blocAddress, item->namespaceIndex);
			std::string equipmentNode = equipmentNodeName(m_equipment.equipmentBranch());
			String^ sBlocNode = m_equipment.nodeID() ? gcnew String(blocNode.c_str()) : (gcnew String(equipmentNode.c_str()) + gcnew String(blocNode.c_str()));

			ReadValueId ^readEventNotifier = gcnew ReadValueId();
			readEventNotifier->NodeId = Interface::global().GetNodeId(m_equipment.session(), sBlocNode);
			if (readEventNotifier->NodeId == nullptr)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): readBlocAttributes(node Id not found for %s)\n")
					% m_equipment.id
					% msclr::interop::marshal_as<std::string>(sBlocNode);
				return;
			}

			readEventNotifier->AttributeId = Attributes::EventNotifier;
			nodesToRead->Add(readEventNotifier);
		}

		if (nodesToRead == nullptr || nodesToRead->Count == 0)
			return;

		DiagnosticInfoCollection^ diagnosticInfos;
		DataValueCollection^ blocAttributes;
		m_equipment.session()->Read(nullptr, 0, TimestampsToReturn::Both, nodesToRead, blocAttributes, diagnosticInfos);
		if (blocAttributes == nullptr)
			return;

		int index = 0;
		for each (auto item in blocs)
		{
			item->eventNotifiers = (byte)blocAttributes[index]->GetValue<byte>(0);
			index++;
		}
	}
	catch (ServiceResultException^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): readBlocAttributes failed for <%s>\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(e->ToString());
	}
	catch (Exception^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): readBlocAttributes failed for <%s>\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(e->ToString());
	}
	catch (...)
	{
	}
}

//read variable attributes.
bool ActionDiscovery::readVariableAttributes(ICollection<s_NODE_INFO^>^ %data, s_BLOC_INFO& blocInfo)
{
	try
	{
		ReadValueIdCollection ^nodesToRead = gcnew ReadValueIdCollection();
		for each (auto item in data)
		{	
			std::string itemNodeName = getItemNodeName(item);
			std::string nodeName = m_equipment.nodeID() ? itemNodeName : (blocInfo.blocNodeName + itemNodeName);
			NodeId^ nodeId = Interface::global().GetNodeId(m_equipment.session(), gcnew String(nodeName.c_str()));
			if (nodeId == nullptr)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): readVariableAttributes(node Id not found for <%s>)\n")
					% m_equipment.id
					% nodeName;
				return false;
			}

			ReadValueId^ readAccessLevel = gcnew ReadValueId();
			readAccessLevel->NodeId = nodeId;
			readAccessLevel->AttributeId = Attributes::UserAccessLevel;
			nodesToRead->Add(readAccessLevel);

			ReadValueId^ readDataType = gcnew ReadValueId();
			readDataType->NodeId = nodeId;
			readDataType->AttributeId = Attributes::DataType;
			nodesToRead->Add(readDataType);

			ReadValueId^ readHistorizing = gcnew ReadValueId();
			readHistorizing->NodeId = nodeId;
			readHistorizing->AttributeId = Attributes::Historizing;
			nodesToRead->Add(readHistorizing);

			ReadValueId^ readValueRank = gcnew ReadValueId();
			readValueRank->NodeId = nodeId;
			readValueRank->AttributeId = Attributes::ValueRank;
			nodesToRead->Add(readValueRank);

			ReadValueId^ readArrayDimensions = gcnew ReadValueId();
			readArrayDimensions->NodeId = nodeId;
			readArrayDimensions->AttributeId = Attributes::ArrayDimensions;
			nodesToRead->Add(readArrayDimensions);

			ReadValueId^ readValue = gcnew ReadValueId();
			readValue->NodeId = nodeId;
			readValue->AttributeId = Attributes::Value;
			nodesToRead->Add(readValue);
		}

		if (nodesToRead == nullptr || nodesToRead->Count == 0)
			return false;

		// définir un âge valide des valeurs à renvoyer pour réduire le besoin de lectures de périphériqueé
		//  maxAge = 0 : force le serveur à obtenir la valeur actuelle
		DiagnosticInfoCollection ^diagnosticInfos;
		DataValueCollection^ results;
		m_equipment.session()->Read(nullptr, 0, TimestampsToReturn::Both, nodesToRead, results, diagnosticInfos);
		if (results == nullptr)
			return false;
	
		unsigned long index = 0;
		for each (auto item in data)
		{
			if(!blocInfo.isMethod)
				variableAttributes(item, results, blocInfo, index);
			else
				argumentAttributes(item, results, blocInfo, index);

			index += 6;
		}
	}
	catch (ServiceResultException^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): readVariableAttributes failed for <%s><%s>\n")
			% m_equipment.id
			% blocInfo.blocAddress
			% msclr::interop::marshal_as<std::string>(e->ToString());
		return false;
	}
	catch (Exception^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): readVariableAttributes failed for <%s><%s>\n")
			% m_equipment.id
			% blocInfo.blocAddress
			% msclr::interop::marshal_as<std::string>(e->ToString());
		return false;
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): readVariableAttributes failed for <%s>\n")
			% m_equipment.id
			% blocInfo.blocAddress;
		return false;
	}

	return true;
}

// variable attributes.
void ActionDiscovery::variableAttributes(s_NODE_INFO^ %item, DataValueCollection^results, s_BLOC_INFO& blocInfo, unsigned long index)
{
	try
	{
		item->attribute.variableAttribute->address = item->displayName;
		item->attribute.variableAttribute->name = item->displayName;
		item->attribute.variableAttribute->userAccessLevel = (byte)results[index]->GetValue<byte>(0);
		NodeId ^dataType = results[index + 1]->GetValue<NodeId^>(NodeId::Null);
		item->attribute.variableAttribute->identifier = (unsigned int)dataType->Identifier;
		item->attribute.variableAttribute->historizing = (bool)results[index + 2]->GetValue<bool>(false);
		// valueRank : Indique si le type de données est un tableau et son nombre de dimensions.
		int valueRank = (int)results[index + 3]->GetValue<int>(0);
		// arrayDimensions : la longueur de chaque dimension pour un tableau.
		IList<UINT> ^arrayDimensions = results[index + 4]->GetValue<IList<UINT>^>(nullptr);
		//one dimensional array
		if ((valueRank == ValueRanks::OneDimension) && arrayDimensions != nullptr)
		{
			item->attribute.variableAttribute->isArray = true;
			Variant^ variant = results[index + 5]->WrappedValue;
			if (variant != nullptr) item->attribute.variableAttribute->variant = variant;
		}
			
		decltype(opcDataTypeNames)::const_iterator ii;
		std::string typeName;
		unsigned int identifier = item->attribute.variableAttribute->identifier;
		if ((ii = opcDataTypeNames.find(identifier)) != opcDataTypeNames.end())
			typeName = ii->second;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n    <%s><%s><%s:%s><%s>")
			% msclr::interop::marshal_as<std::string>(item->displayName->ToString())
			% (int)item->attribute.variableAttribute->userAccessLevel
			% (int)item->attribute.variableAttribute->identifier
			% typeName
			% valueRank;
	}
	catch (ServiceResultException^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): variableAttributes failed for <%s><%s>\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(item->nodeId->ToString())
			% msclr::interop::marshal_as<std::string>(e->ToString());
	}
	catch(Exception ^e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): variableAttributes failed for <%s><%s>\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(item->nodeId->ToString())
			% msclr::interop::marshal_as<std::string>(e->ToString());
	}
	catch (...)
	{
	}
}

// arguments attributes.
void ActionDiscovery::argumentAttributes(s_NODE_INFO^ %item, DataValueCollection^ results, s_BLOC_INFO& blocInfo, unsigned long index)
{
	try
	{
		std::string addressPrefix;
		byte userAccessLevel = 0; //accessLevel : R/W -> information inaccessible.
		std::string displayName = msclr::interop::marshal_as<std::string>(item->displayName->ToString());
		if (displayName == "InputArguments")
		{
			userAccessLevel = AccessLevels::CurrentWrite;
			addressPrefix = "In_";
		}
		else if (displayName == "OutputArguments")
		{
			userAccessLevel = AccessLevels::CurrentReadOrWrite;
			addressPrefix = "Out_";
		}

		array<ExtensionObject^> ^extObjects = results[index + 5]->GetValue<array<ExtensionObject^>^>(nullptr);
		for (int i = 0; i < extObjects->Length; ++i)
		{
			s_VARIABLE_ATTRIBUTE ^variableAttribute = gcnew s_VARIABLE_ATTRIBUTE();
			Argument ^argument = dynamic_cast<Argument ^> (extObjects[i]->Body);

			std::ostringstream methodArgumentAddress;
			methodArgumentAddress << addressPrefix << i;
			variableAttribute->address = gcnew String(methodArgumentAddress.str().c_str());
			variableAttribute->name = argument->Name;
			variableAttribute->userAccessLevel = userAccessLevel;
			variableAttribute->identifier = (unsigned int)argument->DataType->Identifier;
			// valueRank : Indique si le type de données est un tableau et son nombre de dimensions.
			int valueRank = argument->ValueRank;
			// arrayDimensions : la longueur de chaque dimension pour un tableau.
			IList<UINT> ^arrayDimensions = argument->ArrayDimensions;
			//one dimensional array
			if ((valueRank == ValueRanks::OneDimension) && arrayDimensions != nullptr)
				variableAttribute->isArray = true;

			item->attribute.methodAttribute->Add(variableAttribute);
		}
	}
	catch (ServiceResultException^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): argumentAttributes failed for <%s><%s>\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(item->nodeId->ToString())
			% msclr::interop::marshal_as<std::string>(e->ToString());
	}
	catch (Exception ^e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): argumentAttributes failed for <%s><%s>\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(item->nodeId->ToString())
			% msclr::interop::marshal_as<std::string>(e->ToString());
	}
	catch (...)
	{
	}
}

// browse methods.
ICollection<s_NODE_INFO^> ^ActionDiscovery::browse(String ^parent, bool includeComponents, bool includeSubfolders, bool includeProperties, bool includeEventSource)
{
	List<s_NODE_INFO^>^ result = gcnew List<s_NODE_INFO^>();
	try
	{
		BrowseDescriptionCollection^ nodesToBrowse = gcnew BrowseDescriptionCollection();
		NodeId^ parentNodeId = Interface::global().GetNodeId(m_equipment.session(), parent);
		if (parentNodeId == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): browse(node Id not found for <%s>)\n")
				% m_equipment.id
				% msclr::interop::marshal_as<std::string>(parent);
			return nullptr;
		}

		UINT32 browseResultMask = (UINT32)(BrowseResultMask::DisplayName |
			BrowseResultMask::BrowseName |
			BrowseResultMask::NodeClass |
			BrowseResultMask::TypeDefinition |
			BrowseResultMask::ReferenceTypeId);
		if (includeComponents)
		{
			BrowseDescription^ componentBrowser = gcnew BrowseDescription();
			componentBrowser->NodeId = parentNodeId;
			componentBrowser->BrowseDirection = BrowseDirection::Forward;
			componentBrowser->NodeClassMask = (UINT32)(NodeClass::Object | NodeClass::Variable);
			if (Interface::global().discoverMethods()) componentBrowser->NodeClassMask |= (UINT32)(NodeClass::Method);
			componentBrowser->ResultMask = browseResultMask;
			componentBrowser->ReferenceTypeId = ReferenceTypeIds::HasComponent;
			nodesToBrowse->Add(componentBrowser);
		}

		if (includeSubfolders)
		{
			BrowseDescription^ organizeBrowser = gcnew BrowseDescription();
			organizeBrowser->NodeId = parentNodeId;
			organizeBrowser->BrowseDirection = BrowseDirection::Forward;
			organizeBrowser->NodeClassMask = (UINT32)(NodeClass::Object | NodeClass::Variable);
			if (Interface::global().discoverMethods()) organizeBrowser->NodeClassMask |= (UINT32)(NodeClass::Method);
			organizeBrowser->ResultMask = browseResultMask;
			organizeBrowser->ReferenceTypeId = ReferenceTypeIds::Organizes;
			nodesToBrowse->Add(organizeBrowser);
		}

		if (includeProperties || includeEventSource)
		{
			BrowseDescription^ attributeBrowser = gcnew BrowseDescription();
			attributeBrowser->NodeId = parentNodeId;
			attributeBrowser->BrowseDirection = BrowseDirection::Forward;
			attributeBrowser->NodeClassMask = (UINT32)(NodeClass::Object | NodeClass::Variable);
			if (Interface::global().discoverMethods()) attributeBrowser->NodeClassMask |= (UINT32)(NodeClass::Method);
			attributeBrowser->ResultMask = browseResultMask;
			attributeBrowser->ReferenceTypeId = ReferenceTypeIds::HasProperty;
			nodesToBrowse->Add(attributeBrowser);
		}

		if (includeEventSource)
		{
			BrowseDescription^ eventSourceBrowser = gcnew BrowseDescription();
			eventSourceBrowser->NodeId = parentNodeId;
			eventSourceBrowser->BrowseDirection = BrowseDirection::Forward;
			eventSourceBrowser->NodeClassMask = (UINT32)(NodeClass::Object | NodeClass::Variable);
			if (Interface::global().discoverMethods()) eventSourceBrowser->NodeClassMask |= (UINT32)(NodeClass::Method);
			eventSourceBrowser->ResultMask = (UINT32)(BrowseResultMask::All);
			eventSourceBrowser->ReferenceTypeId = ReferenceTypeIds::HasEventSource;
			nodesToBrowse->Add(eventSourceBrowser);
		}

		if (includeEventSource)
		{
			BrowseDescription^ eventSourceBrowser = gcnew BrowseDescription();
			eventSourceBrowser->NodeId = parentNodeId;
			eventSourceBrowser->BrowseDirection = BrowseDirection::Forward;
			eventSourceBrowser->NodeClassMask = (UINT32)(NodeClass::Object | NodeClass::Variable);
			if (Interface::global().discoverMethods()) eventSourceBrowser->NodeClassMask |= (UINT32)(NodeClass::Method);
			eventSourceBrowser->ResultMask = (UINT32)(BrowseResultMask::All);
			eventSourceBrowser->ReferenceTypeId = ReferenceTypeIds::HasNotifier;
			nodesToBrowse->Add(eventSourceBrowser);
		}

		BrowseResultCollection^ results;
		DiagnosticInfoCollection^ diagnosticInfos;
		m_equipment.session()->Browse(nullptr, nullptr, 0, nodesToBrowse, results, diagnosticInfos);

		ByteStringCollection^ continuationPoints = gcnew ByteStringCollection();
		ByteStringCollection^ revisedContinuationPoints = gcnew ByteStringCollection();
		ReferenceDescriptionCollection^ references = gcnew ReferenceDescriptionCollection();
		int ri = -1;
		for each (auto r in results)
		{
			ri += 1;
			if (StatusCode::IsBad(r->StatusCode))
				continue;

			if (r->References->Count == 0)
				continue;

			if (results->Count == nodesToBrowse->Count)
			{
				// Suppression des doublons éventuels en vérifiant que le type de référence est bien celui demandé
				for each (auto ref in r->References)
				{
					if (ri < nodesToBrowse->Count && ref->ReferenceTypeId != nodesToBrowse[ri]->ReferenceTypeId)
						continue;

					references->Add(ref);
				}
			}
			else
				references->AddRange(r->References);

			if (r->ContinuationPoint != nullptr)
				continuationPoints->Add(r->ContinuationPoint);
		}

		if (references->Count == 0)
			return nullptr;

		while (continuationPoints->Count > 0)
		{
			m_equipment.session()->BrowseNext(nullptr, false, continuationPoints, results, diagnosticInfos);

			for (int i = 0; i < continuationPoints->Count; i++)
			{
				if (StatusCode::IsBad(results[i]->StatusCode))
					continue;

				if (results[i]->References->Count == 0)
					continue;

				references->AddRange(results[i]->References);
				if (results[i]->ContinuationPoint != nullptr)
				{
					revisedContinuationPoints->Add(results[i]->ContinuationPoint);
				}
			}
			revisedContinuationPoints = continuationPoints;
		}

		for each (auto item in references)
		{
			s_NODE_INFO^ nodeInfo = gcnew s_NODE_INFO();
			nodeInfo->displayName = gcnew String(item->BrowseName->Name);
			nodeInfo->namespaceIndex = (USHORT)item->BrowseName->NamespaceIndex;
			nodeInfo->nodeClass = (int)item->NodeClass;
			nodeInfo->typeDefinition = ExpandedNodeId::ToNodeId(item->TypeDefinition, m_equipment.session()->NamespaceUris);
			nodeInfo->nodeId = ExpandedNodeId::ToNodeId(item->NodeId, m_equipment.session()->NamespaceUris);
			result->Add(nodeInfo);

			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): <%s><%s><%s>")
				% m_equipment.id
				% msclr::interop::marshal_as<std::string>(parent)
				% msclr::interop::marshal_as<std::string>(item->BrowseName->Name)
				% msclr::interop::marshal_as<std::string>(item->NodeClass.ToString());
		}
	}
	catch (ServiceResultException^ e)
	{
	}
	catch (Exception^ e)
	{
	}
	catch (...)
	{
	}

	return result;
}

void ActionDiscovery::browseWithNodeClass(String ^parent, s_NODE_INFO^ item, List<s_NODE_INFO^> ^%result, List<s_NODE_INFO^> ^%blocResult, byte eventNotifiers, unsigned long& browseCounter)
{
	if ((item->nodeClass & (int)NodeClass::Variable) != 0)
	{
		s_NODE_INFO ^nodeInfo = gcnew s_NODE_INFO();
		nodeInfo->displayName = gcnew String(item->displayName);
		if ((eventNotifiers & EventNotifiers::SubscribeToEvents) == EventNotifiers::SubscribeToEvents &&
			ActionDiscovery::eventNames.count(msclr::interop::marshal_as<std::string>(nodeInfo->displayName->ToString())) == 0)
			return;

		nodeInfo->nodeId = item->nodeId;
		nodeInfo->parent = parent;
		nodeInfo->namespaceIndex = item->namespaceIndex;
		nodeInfo->nodeClass = item->nodeClass;
		result->Add(nodeInfo);

		if (item->typeDefinition != VariableTypeIds::PropertyType)
			return browseChildren(parent, item, result, blocResult, eventNotifiers, browseCounter);
	}
	else if ((item->nodeClass & (int)NodeClass::Object) != 0)
		browseChildren(parent, item, result, blocResult, eventNotifiers, browseCounter);
	else if ((item->nodeClass & (int)NodeClass::Method) != 0)
	{
		s_NODE_INFO ^nodeInfo = gcnew s_NODE_INFO();
		nodeInfo->displayName = gcnew String(item->displayName);
		nodeInfo->nodeId = item->nodeId;
		nodeInfo->parent = parent;
		nodeInfo->namespaceIndex = item->namespaceIndex;
		nodeInfo->nodeClass = item->nodeClass;
		blocResult->Add(nodeInfo);
	}
}

void ActionDiscovery::browseChildren(String ^parent, s_NODE_INFO^ item, List<s_NODE_INFO^> ^%result, List<s_NODE_INFO^> ^%blocResult, byte eventNotifiers, unsigned long& browseCounter)
{
	String^ itemDisplayName = item->displayName->Replace("/", "&/");
	itemDisplayName = item->displayName->Replace(":", "&:");

	String^ node_Name = gcnew String("");
	if (m_equipment.nodeID())
	{
		if (item->nodeId->ToString()->StartsWith("i="))
			node_Name = gcnew String("ns=0;");

		node_Name += item->nodeId->ToString();
	}	
	else
		node_Name = parent + "/" + item->namespaceIndex + ":" + itemDisplayName;

	ICollection<s_NODE_INFO^> ^children = browseRecursively(node_Name, browseCounter, blocResult, eventNotifiers);
	if (children == nullptr || children->Count == 0)
	{
		if (browseCounter >= (1 << sizeof(browseCounter) * 8) - 1)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): browseChildren <%s>, browse with no children <%s>") 
				% m_equipment.id 
				% msclr::interop::marshal_as<std::string>(node_Name)
				% browseCounter;
			browseCounter = 0;
		}

		browseCounter++;
		return;
	}
		
	for each(auto childrenItem in children)
	{
		s_NODE_INFO ^nodeInfo = gcnew s_NODE_INFO();
		String ^separator = gcnew String(Interface::global().getSeparator().c_str());

		nodeInfo->displayName = gcnew String(itemDisplayName + separator + childrenItem->displayName);
		if (item->namespaceIndex != childrenItem->namespaceIndex)
			nodeInfo->nodeName = gcnew String("/" + item->namespaceIndex + ":" + itemDisplayName + "/" + item->namespaceIndex + ":" + childrenItem->displayName);

		if ((eventNotifiers & EventNotifiers::SubscribeToEvents) == EventNotifiers::SubscribeToEvents)
		{
			std::string childrenName = msclr::interop::marshal_as<std::string>(childrenItem->displayName->ToString());
			auto match = std::find_if(ActionDiscovery::eventNames.begin(), ActionDiscovery::eventNames.end(), [&](std::string const& evtName) {
				if (childrenName.find(evtName) == std::string::npos)
					return false;
				return true;
			});

			if (match == ActionDiscovery::eventNames.end())
				continue;
		}

		nodeInfo->parent = parent;
		nodeInfo->namespaceIndex = childrenItem->namespaceIndex;
		nodeInfo->nodeClass = childrenItem->nodeClass;
		nodeInfo->nodeId = childrenItem->nodeId;
		result->Add(nodeInfo);
	}
}

ICollection<s_NODE_INFO^> ^ActionDiscovery::browseRecursively(String ^parent, unsigned long& browseCounter, List<s_NODE_INFO^> ^%blocResult, byte eventNotifiers)
{
	List<s_NODE_INFO^> ^result = gcnew List<s_NODE_INFO^>();
	try
	{
		ICollection<s_NODE_INFO^>^ components = browse(parent, true, false, Interface::global().discoverProperties(), Interface::global().discoverEvents());
		if (components != nullptr && components->Count != 0)
		{
			for each (auto item in components)
			{
				browseWithNodeClass(parent, item, result, blocResult, eventNotifiers, browseCounter);
			}
		}

		ICollection<s_NODE_INFO^>^ subfolders = browse(parent, false);
		if (subfolders == nullptr || subfolders->Count == 0)
			return result;

		for each (auto item in subfolders)
		{
			browseWithNodeClass(parent, item, result, blocResult, eventNotifiers, browseCounter);
		}
	}
	catch (ServiceResultException^ e)
	{
	}
	catch (Exception^)
	{
	}
	catch (...)
	{
	}

	return result;
}

// equipment node name.
std::string ActionDiscovery::equipmentNodeName(const std::string& equipmentAddress)
{
	std::string nodeName;
	std::string equipmentIndex = m_equipment.getEquipmentIndex();
	if (m_equipment.nodeID())
	{
		nodeName = equipmentAddress;
	}
	else if (equipmentIndex.length() == 0)
	{
		nodeName = "/" + Interface::global().getNamespaceIndex() + ":";
		nodeName += equipmentAddress;
	}
	else
	{
		nodeName = "/" + equipmentIndex + ":";
		std::string nodeAddress = equipmentAddress;
		replaceAll(nodeAddress, Interface::global().getSeparator(), "/" + equipmentIndex + ":");
		nodeName += nodeAddress;
	}

	return nodeName;
}

// data & bloc node name.
std::string ActionDiscovery::nodeName(const std::string& address, unsigned short namespaceIndex)
{
	std::string sNodeName;
	if (m_equipment.nodeID())
	{
		if (address.find("i=") == 0)
			sNodeName = "ns=0;";

		sNodeName += address;
	}		
	else
	{
		std::ostringstream separator;
		separator << "/" << namespaceIndex << ":";

		sNodeName = separator.str();
		std::string node_address = address;
		replaceAll(node_address, Interface::global().getSeparator(), separator.str());

		String ^ nodeAddress = gcnew String(node_address.c_str());
		if (!nodeAddress->StartsWith(gcnew String("/")))
			sNodeName += node_address;
		else
			sNodeName = node_address;
	}
	return sNodeName;
}

// item node Name
std::string ActionDiscovery::getItemNodeName(s_NODE_INFO^ nodeInfo)
{
	std::string sNodeName;
	if (m_equipment.nodeID())
		sNodeName = nodeName(msclr::interop::marshal_as<std::string>(nodeInfo->nodeId->ToString()), nodeInfo->namespaceIndex);
	else if (nodeInfo->nodeName != nullptr)
		sNodeName = nodeName(msclr::interop::marshal_as<std::string>(nodeInfo->nodeName->ToString()), nodeInfo->namespaceIndex);
	else
		sNodeName = nodeName(msclr::interop::marshal_as<std::string>(nodeInfo->displayName->ToString()), nodeInfo->namespaceIndex);
	return sNodeName;
}
// bloc address.
std::string ActionDiscovery::getBlocAddress(s_NODE_INFO^ nodeInfo)
{
	std::string blocAddress;
	if (m_equipment.nodeID())
		blocAddress = msclr::interop::marshal_as<std::string>(nodeInfo->nodeId->ToString());
	else
		blocAddress = msclr::interop::marshal_as<std::string>(nodeInfo->displayName->ToString());

	return blocAddress;
}

// discovery methods.
bool ActionDiscovery::discovery(std::string equipmentBranch)
{
	std::string equipmentNode = equipmentNodeName(equipmentBranch);
	String ^sEquipmentNode = gcnew String(equipmentNode.c_str());
	ICollection<s_NODE_INFO^> ^blocs = browse(sEquipmentNode, true, true, Interface::global().discoverProperties(), Interface::global().discoverEvents());
	if (blocs == nullptr)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): discovery no data found") % m_equipment.id;
		m_discoveredEquipment.setState(DEVIO_NO_OK);
		return false;
	}
		
	List<s_NODE_INFO^> ^defaultBloc = gcnew List<s_NODE_INFO^>();
	// Auto-découverte des méthodes au même niveau que les données (methodBloc).
	List<s_NODE_INFO^> ^methodBloc = gcnew List<s_NODE_INFO^>(); 
	int counter = 0;
	discoveryBloc(equipmentBranch, blocs, defaultBloc, methodBloc, counter);

	// Données directement sous la branche équipement les regrouper dans un bloc par défaut (Niveau 0)
	if (defaultBloc != nullptr && defaultBloc->Count != 0)
		discoveryDefaultBloc(sEquipmentNode, defaultBloc);

	if(methodBloc != nullptr && methodBloc->Count != 0)
		discoveryMethodBloc(sEquipmentNode, methodBloc, counter, equipmentBranch);

	m_discoveredEquipment[DEVIO_ID_PARAMETER_DESCRIPTION] = (PCHAR)m_discoveryRequest->aucEquipmentDescription;
	m_discoveredEquipment.setState(DEVIO_OK);
	m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_OK;
	m_discoveredEquipment.apply(m_discoveryRequest.data());
	return true;
}

void ActionDiscovery::discoveryBloc(std::string& equipmentBranch, ICollection<s_NODE_INFO^> ^blocs, List<s_NODE_INFO^> ^%defaultBloc, List<s_NODE_INFO^> ^%methodBloc, int& counter)
{
	std::string equipmentNode = equipmentNodeName(equipmentBranch);
	if(Interface::global().discoverEvents()) readBlocAttributes(blocs);
	
	for each(auto item in blocs)
	{
		// nodeClass pour un bloc : Object , Method.
		if ((item->nodeClass & (int)NodeClass::Variable) != 0)
		{
			//blocAddress = DEFAULT_BLOC_NAME_ADDRESS;
			s_NODE_INFO ^dataInfo = gcnew s_NODE_INFO();
			dataInfo->displayName = item->displayName;
			dataInfo->typeDefinition = item->typeDefinition;
			dataInfo->nodeId = item->nodeId;
			dataInfo->namespaceIndex = item->namespaceIndex;
			dataInfo->nodeClass = item->nodeClass;
			defaultBloc->Add(dataInfo);
			continue;
		}

		if (((item->nodeClass & (int)NodeClass::Object) != 0) && ((item->typeDefinition == ObjectTypeIds::FileType) || 
			(item->typeDefinition == ObjectTypeIds::AliasNameCategoryType) || (item->typeDefinition == ObjectTypeIds::ServerType)))
			continue;

		if (((item->nodeClass & (int)NodeClass::Method) != 0) && !Interface::global().discoverMethods())
			continue;

		std::string blocAddress = getBlocAddress(item);
		std::string blocNode = nodeName(blocAddress, item->namespaceIndex);
		String ^sBlocNode = m_equipment.nodeID() ? gcnew String(blocNode.c_str()) : (gcnew String(equipmentNode.c_str()) + gcnew String(blocNode.c_str()));

		// userExecutable : vérification des droits d'accès.
		s_BLOC_INFO blocInfo;
		if ((item->nodeClass & (int)NodeClass::Method) != 0)
		{
			blocInfo.isMethod = true;
			DataValueCollection ^userExecutable = nullptr;
			readMethodAttributes(sBlocNode, userExecutable);
			if ((userExecutable != nullptr) && (!(bool)userExecutable[0]->GetValue<bool>(false)))
				continue;
		}
	
		if(Interface::global().addressID())
			blocInfo.addressId = equipmentBranch + Interface::global().getSeparator() + blocAddress;

		blocInfo.counter = counter;
		blocInfo.blocNodeName = msclr::interop::marshal_as<std::string>(sBlocNode);
		blocInfo.blocAddress = blocAddress;
		blocInfo.bloc.setAddress(blocInfo.blocAddress);
		blocInfo.bloc.sHeaderIO.usIOType = DEVIO_INPUT;

		ICollection<s_NODE_INFO^> ^data = browseRecursively(sBlocNode, blocInfo.browseCounter, methodBloc, item->eventNotifiers);
		if(blocInfo.browseCounter != 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): discoveryBloc <%s>, browse with no children <%s>")
				% m_equipment.id
				% blocInfo.blocAddress
				% blocInfo.browseCounter;
		}

		if (methodBloc != nullptr && methodBloc->Count != 0)
			continue;

		if (data->Count == 0 && !blocInfo.isMethod)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): discoveryBloc no data found for bloc <%s>")
				% m_equipment.id
				% blocAddress;
			continue;
		}

		if ((item->eventNotifiers & EventNotifiers::SubscribeToEvents) == EventNotifiers::SubscribeToEvents)
		{
			blocInfo.blocParameters += "-EVT";
			blocInfo.isEvt = true;
		}
			
		// ajout NemespaceIndex du bloc 
		std::ostringstream index;
		index << item->namespaceIndex;
		blocInfo.blocIndex = index.str();
		blocInfo.index = item->namespaceIndex;

		std::string equipmentIndex = m_equipment.getEquipmentIndex();
		if (((equipmentIndex.length() == 0) && (Interface::global().getNamespaceIndex() != index.str())) ||
			((equipmentIndex.length() != 0) && (equipmentIndex != index.str())))
			blocInfo.blocParameters += "-NINDEX " + index.str();

		std::ostringstream blocName;
		if (blocInfo.blocAddress != DEFAULT_BLOC_NAME_ADDRESS)
		{
			String ^ sBlocDisplayName = gcnew String(item->displayName);
			blocName << "B" << counter << "_" << (m_equipment.nodeID() ? msclr::interop::marshal_as<std::string>(sBlocDisplayName) : blocInfo.blocAddress);
			blocInfo.blocName = blocName.str();
			blocInfo.bloc[DEVIO_ID_PARAMETER_DESCRIPTION] = blocName.str();
		}
		
		if (!readVariableAttributes(data, blocInfo))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): discoveryBloc readVariableAttributes failed for <%s>")
				% m_equipment.id
				% blocAddress.c_str();
			continue;
		}

		// insertion des données dans le bloc ou dans le bloc d'historique(historizing)
		if (blocInfo.isMethod)
		{
			insertBlocData(data, &blocInfo);
			blocInfo.blocParameters += (blocInfo.blocParameters.length() ? " " : "");
			blocInfo.blocParameters += "-M";
			blocInfo.bloc.setParameters(blocInfo.blocParameters);
		}
		else
		{
			insertBlocData(data, &blocInfo);
			blocInfo.bloc.sHeaderIO.ulPeriodicity = (blocInfo.bloc.sHeaderIO.usIOType == DEVIO_OUTPUT ? 0 : 1000);
			blocInfo.blocParameters += (blocInfo.blocParameters.length() ? " " : "");
			blocInfo.blocParameters += (blocInfo.bloc.sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT ? "-SINGLEWRITE" : "");
			blocInfo.bloc.setParameters(blocInfo.blocParameters);
		}

		if (!blocInfo.bloc.empty() || ((item->eventNotifiers & EventNotifiers::SubscribeToEvents) == EventNotifiers::SubscribeToEvents))
			m_discoveredEquipment.add(blocInfo.bloc);

		if (!blocInfo.blocHistorique.empty())
		{
			blocInfo.blocHistorique.setAddress(blocInfo.blocAddress);
			blocInfo.blocHistorique[DEVIO_ID_PARAMETER_DESCRIPTION] = blocInfo.bloc[DEVIO_ID_PARAMETER_DESCRIPTION] + "_H";
			blocInfo.blocHistorique.sHeaderIO.ulPeriodicity = 0;
			blocInfo.blocHistorique.sHeaderIO.usIOType = DEVIO_INPUT;

			if (((equipmentIndex.length() == 0) && (Interface::global().getNamespaceIndex() != index.str())) ||
				((equipmentIndex.length() != 0) && (equipmentIndex != index.str())))
				blocInfo.blocHistorique.setParameters("-NINDEX " + index.str());

			m_discoveredEquipment.add(blocInfo.blocHistorique);
		}

		counter++;
	}
}

void ActionDiscovery::discoveryMethodBloc(String^ equipmentNode, List<s_NODE_INFO^> ^methodBloc, int& counter, const std::string& equipmentAddress)
{
	for each(auto item in methodBloc)
	{
		std::string blocNode = nodeName(getBlocAddress(item), item->namespaceIndex);
		String ^ sBlocNode = m_equipment.nodeID() ? gcnew String(blocNode.c_str()):(item->parent + gcnew String(blocNode.c_str()));

		// userExecutable : vérification des droits d'accès.
		if ((item->nodeClass & (int)NodeClass::Method) != 0)
		{
			DataValueCollection ^userExecutable = nullptr;
			readMethodAttributes(sBlocNode, userExecutable);
			if ((userExecutable != nullptr) && (!(bool)userExecutable[0]->GetValue<bool>(false)))
				continue;
		}

		s_BLOC_INFO blocInfo;	
		std::string equipmentIndex = m_equipment.getEquipmentIndex();
		// ajout NemespaceIndex du bloc 
		std::ostringstream index;
		index << item->namespaceIndex;
		blocInfo.blocIndex = index.str();
		blocInfo.index = item->namespaceIndex;

		std::string blocAddress, blocName;
		if (!m_equipment.nodeID())
		{
			std::string parent = msclr::interop::marshal_as<std::string>(item->parent->ToString());
			blocAddress = parent.substr(msclr::interop::marshal_as<std::string>(equipmentNode->ToString()).length() + 3);
			replaceAll(blocAddress, "/" + equipmentIndex + ":", Interface::global().getSeparator());

			// gérer le cas de plusieurs namespaces index dans la même adresse
			blocName = blocAddress + Interface::global().getSeparator();
			blocName += msclr::interop::marshal_as<std::string>(item->displayName->ToString());

			if (equipmentIndex != blocInfo.blocIndex)
				blocAddress += "/" + blocInfo.blocIndex + ":";
			else
				blocAddress += Interface::global().getSeparator();

			blocAddress += msclr::interop::marshal_as<std::string>(item->displayName->ToString());
			blocInfo.blocNodeName = parent + "/" + blocInfo.blocIndex + ":" + msclr::interop::marshal_as<std::string>(item->displayName->ToString());
		}
		else
		{
			blocName = msclr::interop::marshal_as<std::string>(item->displayName->ToString());
			blocAddress = blocNode;
		}
					
		blocInfo.counter = counter;	
		blocInfo.blocAddress = blocAddress;
		blocInfo.bloc.setAddress(blocInfo.blocAddress);
		blocInfo.bloc.sHeaderIO.usIOType = DEVIO_INPUT;
	
		if (blocInfo.blocAddress != DEFAULT_BLOC_NAME_ADDRESS)
		{
			std::ostringstream osBlocName;
			osBlocName << "B" << counter << "_" << blocName;
			blocInfo.blocName = osBlocName.str();
			blocInfo.bloc[DEVIO_ID_PARAMETER_DESCRIPTION] = osBlocName.str();
		}

		// insertion des données dans le bloc ou dans le bloc d'historique(historizing)
		ICollection<s_NODE_INFO^> ^data = browseRecursively(sBlocNode, blocInfo.browseCounter, gcnew List<s_NODE_INFO^>(), 0);
		if (blocInfo.browseCounter != 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): discoveryMethodBloc <%s>, browse with no children <%s>")
				% m_equipment.id
				% blocInfo.blocAddress
				% blocInfo.browseCounter;
		}

		blocInfo.isMethod = true;
		if (!readVariableAttributes(data, blocInfo))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): discoveryMethodBloc readVariableAttributes failed for <%s>")
				% m_equipment.id
				% blocAddress.c_str();
			continue;
		}

		if ((item->nodeClass & (int)NodeClass::Method) != 0)
		{
			insertBlocData(data, &blocInfo);
			blocInfo.blocParameters += (blocInfo.blocParameters.length() ? " " : "");
			blocInfo.blocParameters += "-M";
			blocInfo.bloc.setParameters(blocInfo.blocParameters);
		}

		if (!blocInfo.bloc.empty())
			m_discoveredEquipment.add(blocInfo.bloc);

		if (!blocInfo.blocHistorique.empty())
		{
			blocInfo.blocHistorique.setAddress(blocInfo.blocAddress);
			blocInfo.blocHistorique[DEVIO_ID_PARAMETER_DESCRIPTION] = blocInfo.bloc[DEVIO_ID_PARAMETER_DESCRIPTION] + "_H";
			blocInfo.blocHistorique.sHeaderIO.ulPeriodicity = 0;
			blocInfo.blocHistorique.sHeaderIO.usIOType = DEVIO_INPUT;
			m_discoveredEquipment.add(blocInfo.blocHistorique);
		}
		counter++;
	}
}

void ActionDiscovery::discoveryDefaultBloc(String^ equipmentNode, List<s_NODE_INFO^> ^defaultBloc)
{
	s_BLOC_INFO blocInfo;
	blocInfo.blocNodeName = msclr::interop::marshal_as<std::string>(equipmentNode);

	blocInfo.blocAddress = DEFAULT_BLOC_NAME_ADDRESS;
	blocInfo.bloc.setAddress(blocInfo.blocAddress);
	blocInfo.bloc.sHeaderIO.usIOType = DEVIO_INPUT;
	blocInfo.blocName = blocInfo.blocAddress;
	blocInfo.bloc[DEVIO_ID_PARAMETER_DESCRIPTION] = blocInfo.blocAddress;

	if (!readVariableAttributes(defaultBloc, blocInfo))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): discoveryDefaultBloc readVariableAttributes failed for <%s>")
			% m_equipment.id
			% blocInfo.blocAddress.c_str();
		return;
	}

	insertBlocData(defaultBloc, &blocInfo);
	blocInfo.bloc.sHeaderIO.ulPeriodicity = (blocInfo.bloc.sHeaderIO.usIOType == DEVIO_OUTPUT ? 0 : 1000);
	blocInfo.blocParameters += (blocInfo.blocParameters.length() ? " " : "");
	blocInfo.blocParameters += (blocInfo.bloc.sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT ? "-SINGLEWRITE" : "");
	blocInfo.bloc.setParameters(blocInfo.blocParameters);

	if (!blocInfo.bloc.empty())
		m_discoveredEquipment.add(blocInfo.bloc);

	if (!blocInfo.blocHistorique.empty())
	{
		blocInfo.blocHistorique.setAddress(blocInfo.blocAddress);
		blocInfo.blocHistorique[DEVIO_ID_PARAMETER_DESCRIPTION] = blocInfo.bloc[DEVIO_ID_PARAMETER_DESCRIPTION] + "_H";
		blocInfo.blocHistorique.sHeaderIO.ulPeriodicity = 0;
		blocInfo.blocHistorique.sHeaderIO.usIOType = DEVIO_INPUT;

		m_discoveredEquipment.add(blocInfo.blocHistorique);
	}
}

void ActionDiscovery::insertMethodArguments(s_NODE_INFO^ item, s_BLOC_INFO* blocInfo)
{
	for each(auto methodItem in item->attribute.methodAttribute)
	{
		DevIO::kit::DiscoveredData discoveredData;
		std::string dataParameters;
		if (!insertDiscoveredData(methodItem, discoveredData, blocInfo, dataParameters))
			continue;

		if ((discoveredData.sHeaderIO.usIOType != blocInfo->bloc.sHeaderIO.usIOType) && (discoveredData.sHeaderIO.usIOType == DEVIO_OUTPUT ||
			discoveredData.sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT))
			blocInfo->bloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;

		blocInfo->bloc.add(discoveredData);
	}
}

void ActionDiscovery::insertBlocData(ICollection<s_NODE_INFO^> ^data, s_BLOC_INFO* blocInfo)
{
	// Pour les méthodes, ajout de la donnée StatusCode(Un code numérique qui décrit le résultat d'appel).
	if (blocInfo->isMethod)
	{
		DevIO::kit::DiscoveredData discoveredData;
		std::ostringstream dataName;
		dataName << "B" << blocInfo->counter << "_" << "StatusCode";
		discoveredData[DEVIO_ID_PARAMETER_DESCRIPTION] = dataName.str();

		discoveredData.setAddress("StatusCode");
		discoveredData.setType(DEVIO_DATA_ULONG);
		discoveredData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		discoveredData.sHeaderIO.ulPeriodicity = 0;
		discoveredData.setInfoFlags(DEVIO_NO_FLAG);
		blocInfo->bloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		blocInfo->bloc.add(discoveredData);
	}

	int counter = 0;
	for each(auto item in data)
	{	
		if (blocInfo->isMethod)
			insertMethodArguments(item, blocInfo);
		else
		{
			DevIO::kit::DiscoveredData discoveredData;	
			// get variable Attribute
			item->attribute.variableAttribute->isEvt = blocInfo->isEvt;

			// ajout NemespaceIndex de la donnée
			std::string dataParameters;
			std::ostringstream index;
			index << item->namespaceIndex;

			std::string equipmentIndex = m_equipment.getEquipmentIndex();
			if (item->nodeName == nullptr && (((blocInfo->blocIndex.length() == 0) && (equipmentIndex.length() == 0) && (Interface::global().getNamespaceIndex() != index.str())) ||
				((blocInfo->blocIndex.length() == 0) && (equipmentIndex.length() != 0) && (equipmentIndex != index.str())) ||
				((blocInfo->blocIndex.length() != 0) && (blocInfo->blocIndex != index.str()))))
			{
				dataParameters += "-NINDEX ";
				dataParameters += index.str();
			}

			if (Interface::global().addressID() && blocInfo->blocAddress != DEFAULT_BLOC_NAME_ADDRESS)
			{
				item->attribute.variableAttribute->address = gcnew String((blocInfo->addressId + Interface::global().getSeparator()).c_str());
				item->attribute.variableAttribute->address += item->displayName;
			}	
			else if (m_equipment.nodeID())
				item->attribute.variableAttribute->address = item->nodeId->ToString();

			if (!insertDiscoveredData(item->attribute.variableAttribute, discoveredData, blocInfo, dataParameters))
				continue;

			if (item->attribute.variableAttribute->historizing)
			{
				DevIO::kit::DiscoveredData discoveredHistoricalData;
				if (Interface::global().ihdc())
				{
					discoveredHistoricalData = discoveredData;
					std::string name = msclr::interop::marshal_as<std::string>(item->attribute.variableAttribute->name->ToString());
					if (blocInfo->blocAddress != DEFAULT_BLOC_NAME_ADDRESS)
					{
						std::ostringstream dataName;
						dataName << "B" << blocInfo->counter << "_" << name;
						discoveredHistoricalData[DEVIO_ID_PARAMETER_DESCRIPTION] = dataName.str() + "_H";
					}
					else // Données directement sous la branche équipement les regrouper dans un bloc par défaut (Niveau 0)
					{
						// Noms unique pour les items qui n'ont pas de sous branche
						discoveredHistoricalData[DEVIO_ID_PARAMETER_DESCRIPTION] = name + "_H";
					}
					blocInfo->blocHistorique.add(discoveredHistoricalData);
				}

				std::string address = msclr::interop::marshal_as<std::string>(item->attribute.variableAttribute->address->ToString());
				DevIO::kit::DiscoveredHistoricalLink hlink;
				DevIO::kit::DiscoveredHistorical histo;
				hlink.setBlocAddress(blocInfo->blocAddress);
				hlink.setDataLinkAddress(address);
				hlink.setDataAddress(address);
				hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = Interface::global().ihdc() ? discoveredHistoricalData[DEVIO_ID_PARAMETER_DESCRIPTION] : discoveredData[DEVIO_ID_PARAMETER_DESCRIPTION];
				hlink.setInfoFlags(DEVIO_NO_FLAG);

				std::ostringstream histoName;
				if (blocInfo->blocAddress != DEFAULT_BLOC_NAME_ADDRESS)
					histoName << "B" << blocInfo->counter << "_H_" << counter;
				else
					histoName << "H_" << counter;
				
				histo.setAddress(histoName.str());
				histo.setName(histoName.str());

				histo.add(hlink);

				if (!histo.empty())
					m_discoveredEquipment.add(histo);

				counter++;
			}

			if ((discoveredData.sHeaderIO.usIOType != blocInfo->bloc.sHeaderIO.usIOType) && (discoveredData.sHeaderIO.usIOType == DEVIO_OUTPUT ||
				discoveredData.sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT))
			{
				blocInfo->bloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			}
					
			blocInfo->bloc.add(discoveredData);
		}
	}
}
bool ActionDiscovery::insertDiscoveredData(s_VARIABLE_ATTRIBUTE^ variableAttribute, DevIO::kit::DiscoveredData& discoveredData, s_BLOC_INFO* blocInfo, std::string& dataParameters)
{
	std::string name = msclr::interop::marshal_as<std::string>(variableAttribute->name->ToString());
	std::ostringstream dataName;
	if (blocInfo->blocAddress != DEFAULT_BLOC_NAME_ADDRESS)
		dataName << "B" << blocInfo->counter << "_" << name;
	else // Données directement sous la branche équipement les regrouper dans un bloc par défaut (Niveau 0)
	{
		// Noms unique pour les items qui n'ont pas de sous branche
		dataName << name;
	}
	discoveredData[DEVIO_ID_PARAMETER_DESCRIPTION] = dataName.str();

	e_DEVIO_Objects devioType;	
	std::ostringstream sIdentifier;
	USHORT usLengthMax = 0;
	sIdentifier << variableAttribute->identifier;
	if (!opcToDevioType(variableAttribute, devioType, dataParameters, usLengthMax))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): devio data type not found for(%s)/DataType Identifier(%s)")
			% m_equipment.id
			% dataName.str().c_str()
			% sIdentifier.str().c_str();
		return false;
	}

	if (variableAttribute->isArray)
	{
		discoveredData.setType(DEVIO_DATA_ARRAY);
		discoveredData.sElectricalValue.sBuffer.usLength = 0;
		discoveredData.sElectricalValue.sBuffer.usLengthMax = (usLengthMax != 0) ? usLengthMax : 40;
		discoveredData.sElectricalValue.sBuffer.usObjectType = devioType;
	}
	else if (devioType == DEVIO_DATA_STRING)
	{
		discoveredData.setType(devioType);
		discoveredData.sElectricalValue.sBuffer.usLength = 0;
		discoveredData.sElectricalValue.sBuffer.usLengthMax = (usLengthMax != 0) ? usLengthMax : 255;
		discoveredData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
	}
	else
		discoveredData.setType(devioType);

	USHORT usIOType = DEVIO_MAX_IOTYPE;
	std::ostringstream sUserAccessLevel;
	sUserAccessLevel << variableAttribute->userAccessLevel;
	if (!opcToDevioIOType(variableAttribute->userAccessLevel, usIOType))
	{
		if (variableAttribute->historizing)
			usIOType = DEVIO_INPUT;
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): devio IOtype not found for(%s)/UserAccessLevel(%s)")
				% m_equipment.id
				% dataName.str().c_str()
				% sUserAccessLevel.str().c_str();
			return false;
		}
	}

	discoveredData.setAddress(msclr::interop::marshal_as<std::string>(variableAttribute->address->ToString()));
	discoveredData.sHeaderIO.usIOType = usIOType;
	discoveredData.sHeaderIO.ulPeriodicity = 0;
	discoveredData.setInfoFlags(DEVIO_NO_FLAG);
	discoveredData.setParameters(dataParameters);

	return true;
}

bool ActionDiscovery::opcToDevioIOType(byte userAccessLevel, USHORT& usIOType)
{
	if ((userAccessLevel & 0x3) == AccessLevels::CurrentReadOrWrite)
		usIOType = DEVIO_INPUT_OUTPUT;
	else if ((userAccessLevel & 0x2) == AccessLevels::CurrentWrite)
		usIOType = DEVIO_OUTPUT;
	else if ((userAccessLevel & 0x1) == AccessLevels::CurrentRead || (userAccessLevel & 0xC) == AccessLevels::HistoryReadOrWrite ||
		(userAccessLevel & 0x4) == AccessLevels::HistoryRead)
		usIOType = DEVIO_INPUT;
	else
		return false;

	return true;
}

template<typename T>
USHORT arrayLength(Variant^ variant)
{
	if(variant == nullptr) return 0;
	array<T>^ v = (array<T>^)variant->Value;
	return (USHORT)v->Length;
}

bool ActionDiscovery::opcToDevioType(s_VARIABLE_ATTRIBUTE^ variableAttribute, e_DEVIO_Objects& devioType, std::string& dataParameters, USHORT& usLengthMax)
{
	switch (variableAttribute->identifier)
	{
	case DataTypes::Boolean:
		devioType = DEVIO_DATA_BOOL;
		if(variableAttribute->isArray) usLengthMax = arrayLength<bool>(variableAttribute->variant) * sizeof(INT);
		break;

	case DataTypes::SByte:
		devioType = DEVIO_DATA_CHAR;
		if (variableAttribute->isArray) usLengthMax = arrayLength<CHAR>(variableAttribute->variant) * sizeof(BYTE);
		break;

	case DataTypes::Byte:
		devioType = DEVIO_DATA_BYTE;
		if (variableAttribute->isArray) usLengthMax = arrayLength<BYTE>(variableAttribute->variant) * sizeof(BYTE);
		break;

	case DataTypes::Int16:
		devioType = DEVIO_DATA_SHORT;
		if (variableAttribute->isArray) usLengthMax = arrayLength<SHORT>(variableAttribute->variant) * sizeof(SHORT);
		break;

	case DataTypes::UInt16:
		devioType = DEVIO_DATA_USHORT;
		if (variableAttribute->isArray) usLengthMax = arrayLength<USHORT>(variableAttribute->variant) * sizeof(USHORT);
		break;

	case DataTypes::Int32:
		devioType = DEVIO_DATA_INT;
		if (variableAttribute->isArray) usLengthMax = arrayLength<INT>(variableAttribute->variant) * sizeof(INT);
		break;

	case DataTypes::UInt32:
		devioType = DEVIO_DATA_UINT;
		if (variableAttribute->isArray) usLengthMax = arrayLength<UINT>(variableAttribute->variant) * sizeof(UINT);
		break;

	case DataTypes::Int64:
		devioType = DEVIO_DATA_LONG;
		break;

	case DataTypes::UInt64:
		devioType = DEVIO_DATA_ULONG;
		break;

	case DataTypes::StatusCode:
		devioType = DEVIO_DATA_ULONG;
		if (variableAttribute->isArray) usLengthMax = arrayLength<StatusCode>(variableAttribute->variant) * sizeof(ULONG);
		if (!variableAttribute->isEvt)
		{
			dataParameters += (dataParameters.length() ? " " : "");
			dataParameters += "-ST";
		}
		break;

	case DataTypes::Float:
		devioType = DEVIO_DATA_FLOAT;
		if (variableAttribute->isArray) usLengthMax = arrayLength<float>(variableAttribute->variant) * sizeof(FLOAT);
		break;

	case DataTypes::Double:
		devioType = DEVIO_DATA_DOUBLE;
		if (variableAttribute->isArray) usLengthMax = arrayLength<double>(variableAttribute->variant) * sizeof(DOUBLE);
		break;

	case DataTypes::String:
		devioType = DEVIO_DATA_STRING;
		break;

	case DataTypes::DateTime:
		if (!variableAttribute->isEvt)
		{
			dataParameters += (dataParameters.length() ? " " : "");
			dataParameters += "-DT";
		}
		usLengthMax = 19 * sizeof(USHORT);
		devioType = DEVIO_DATA_STRING;
		break;

	case DataTypes::Guid:
		if (!variableAttribute->isEvt)
		{
			dataParameters += (dataParameters.length() ? " " : "");
			dataParameters += "-UID";
		}
		usLengthMax = 36 * sizeof(USHORT);
		devioType = DEVIO_DATA_STRING;
		break;

	case DataTypes::ByteString:
		{
			if (variableAttribute->isArray) // Array of ByteString
				return false;

			variableAttribute->isArray = true;
			devioType = DEVIO_DATA_BYTE;
			std::string name = msclr::interop::marshal_as<std::string>(variableAttribute->name->ToString());
			auto match = std::find_if(ActionDiscovery::eventNames.begin(), ActionDiscovery::eventNames.end(), [&](std::string const& evtName) {		
				if (name.find(evtName) == std::string::npos)
					return false;
				return true;
			});

			if (match != ActionDiscovery::eventNames.end())
				devioType = DEVIO_DATA_ULONG;
		}	
		break;

	case DataTypes::NodeId:
		if (!variableAttribute->isEvt)
		{
			dataParameters += (dataParameters.length() ? " " : "");
			dataParameters += "-NID";
		}
		devioType = DEVIO_DATA_STRING;
		break;

	case DataTypes::ExpandedNodeId:
		if (!variableAttribute->isEvt)
		{
			dataParameters += (dataParameters.length() ? " " : "");
			dataParameters += "-ENID";
		}
		devioType = DEVIO_DATA_STRING;
		break;

	case DataTypes::QualifiedName:
		if (!variableAttribute->isEvt)
		{
			dataParameters += (dataParameters.length() ? " " : "");
			dataParameters += "-QN";
		}
		devioType = DEVIO_DATA_STRING;
		break;

	case DataTypes::LocalizedText:
		if (!variableAttribute->isEvt)
		{
			dataParameters += (dataParameters.length() ? " " : "");
			dataParameters += "-LT";
		}
		devioType = DEVIO_DATA_STRING;
		break;

	case DataTypes::UtcTime:
		if (!variableAttribute->isEvt)
		{
			dataParameters += (dataParameters.length() ? " " : "");
			dataParameters += "-UTC";
		}
		devioType = DEVIO_DATA_STRING;
		break;
	
	default:
		return false;
	}

	if (variableAttribute->isArray && (devioType == DEVIO_DATA_STRING)) // Array of String
		return false;

	return true;
}
}}