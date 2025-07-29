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
#include "ActionReadData.h"
#include "ActionReadOneData.h"
#include "interface.h"

namespace DevIO { namespace OPCUAClientIE {
// class ActionReadOneData
ActionReadOneData::ActionReadOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, const std::string & blocParameters, const std::string& blocAddress)
	: Action(equipment)
	, m_object(sObject)
	, m_blocParameters(blocParameters)
	, m_blocAddress(blocAddress)

{
}

std::string ActionReadOneData::traceName() const
{
	return "reading one data";
}

void ActionReadOneData::setDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();
	m_object.usState = usState;
	m_object.sTime = now;
}

Action::Result ActionReadOneData::start()
{
	std::string dataAddress((PSZ)m_object.aucAddress);
	try
	{
		std::string nodeName = getNodeName(m_object, dataAddress, m_blocAddress, m_blocParameters);
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): ActionReadOneData(%s)") % m_equipment.id % nodeName;

		DataValue^ dataValue = m_equipment.session()->ReadValue(Interface::global().GetNodeId(m_equipment.session(), gcnew String(nodeName.c_str())));
		if (dataValue == nullptr || StatusCode::IsBad(dataValue->StatusCode))
		{
			setDataState(DEVIO_NO_OK);
			return Failed;
		}

		m_object.usState = Equipment::opcVariantToDevio( 
			m_object.usType, 
			m_object.sValue.sBuffer.usObjectType, 
			m_object.sValue.sBuffer.usLengthMax, 
			dataValue->WrappedValue, 
			m_object.sValue);
	}
	catch (ServiceResultException^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s")
			% msclr::interop::marshal_as<std::string>(e->ToString());
		setDataState(DEVIO_NO_OK);
		return Failed;
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error when reading data for %s")
			% m_equipment.id
			% dataAddress;
		setDataState(DEVIO_NO_OK);
		return Failed;
	}
	return Completed;
}
// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData(equipment, readWriteRequest)
	, m_currentObject(0)
{
}

std::string ActionReadData::traceName() const
{
	if (m_equipment.read())
		return "read data";

	return "subscribe data";
}

Action::Result ActionReadData::start()
{
	if (!checkEquipmentConnected())
	{
		setAllDataState(DEVIO_NO_BD_REFRESH);
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	SubscribeEventHandler^ callback = gcnew SubscribeEventHandler(&m_equipment.callback);
	std::string blocParameters((PSZ)m_readWriteRequest->aucBlocParameters);
	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);

	if (m_equipment.read())
	{
		m_currentObject = 0;
		return startSubAction(new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentObject], blocParameters, blocAddress), this, &ActionReadData::subActionReadOneDataCompleted);
	}

	if (Interface::global().parameters[Interface::ParamMethod].in((PCSTR)blocParameters.c_str()).isSet()) // method
	{
		setAllDataState(DEVIO_NO_BD_REFRESH);
		return Completed;
	}

	ULONG queueSize = 0;
	Interface::global().parameters[Interface::ParamIeEqQueueSize].in((PCSTR)blocParameters.c_str()).getValue(queueSize);

	String ^ ssBlocAddress = gcnew String(blocAddress.c_str());
	size_t blocNo = m_equipment.registerBloc(m_readWriteRequest.data());
	if (Interface::global().parameters[Interface::ParamEvent].in((PCSTR)blocParameters.c_str()).isSet()) //  event
	{
		std::string blocIndex = std::string();
		std::string bloc_node_Name = std::string();
		if (m_equipment.nodeID())
			bloc_node_Name = blocAddress;
		else
			bloc_node_Name = blocNodeName(blocAddress, blocParameters, blocIndex);

		// s'abonner à eventNotifier -> l'adresse du bloc doit être un objet notification d'événements.
		if (!eventSubscribe(gcnew String(bloc_node_Name.c_str()), ssBlocAddress, (UINT)blocNo, queueSize, callback))
			return Failed;

		if (!createItems((UINT)blocNo)) 
			return Failed;

		m_equipment.startInactivityTimer();
		return Completed;
	}

	for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
		std::string dataParameters((PSZ)object.aucParameters);
		std::string dataAddress((PSZ)object.aucAddress);
		USHORT type = object.usType;
		USHORT usLengthMax = 0, usObjectType = DEVIO_MAX_OBJECTS;
		if (type == DEVIO_DATA_ARRAY || type == DEVIO_DATA_STRING)
		{
			usLengthMax = object.sValue.sBuffer.usLengthMax;
			usObjectType = object.sValue.sBuffer.usObjectType;
		}

		ULONG dataQueueSize = 0;
		Interface::global().parameters[Interface::ParamIeEqQueueSize].in((PCSTR)dataParameters.c_str()).getValue(dataQueueSize);

		std::string node_Name = getNodeName(object, dataAddress, blocAddress, blocParameters);
		String ^ ssNodeName = gcnew String(node_Name.c_str());
		String ^ ssDataAddress = gcnew String(dataAddress.c_str());
		//Subscribe
		subscribe(ssNodeName, ssDataAddress, ssBlocAddress, (UINT)blocNo,
			((dataQueueSize == 0) ? queueSize : dataQueueSize),
			type,
			usObjectType,
			usCmp,
			usLengthMax,
			callback);
	}

	if (!createItems((UINT)blocNo)) 
		return Failed;

	m_equipment.startInactivityTimer();
	return Completed;
}

Action::Result ActionReadData::subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData& subAction)
{
	if (subActionResult == Failed) return Failed;

	std::string blocParameters((PSZ)m_readWriteRequest->aucBlocParameters);
	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);

	m_currentObject += 1;
	if (m_currentObject < m_readWriteRequest->usNumberOfData)
	{
		return startSubAction(new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentObject], blocParameters, blocAddress), this, &ActionReadData::subActionReadOneDataCompleted);
	}
	return Completed;
}

bool ActionReadData::eventSubscribe(String ^nodeName, String ^blocAddress, UINT blocNo, ULONG queueSize, SubscribeEventHandler ^callback)
{
	try
	{
		MonitoredItem ^ mi;
		// Vérifier si l'abonnement est déjà effectué
		if (m_equipment.m_monitoredItemsClientHandle->TryGetValue(nodeName, mi))
		{
			setAllDataState(DEVIO_NO_BD_REFRESH);
			return true;
		}

		if (m_equipment.m_subscription.operator->() == nullptr)
		{
			m_equipment.m_subscription = gcnew Subscription(m_equipment.session()->DefaultSubscription);

			m_equipment.m_subscription->DisplayName = gcnew String(m_equipment.id.equipmentAddress.c_str());
			m_equipment.m_subscription->PublishingEnabled = true;
			// PublishingInterval définit la fréquence à laquelle le serveur vérifie s'il existe des packages de notification pour un abonnement à renvoyer au client
			m_equipment.m_subscription->PublishingInterval = Interface::global().publishingInterval();
			m_equipment.m_subscription->KeepAliveCount = 10;
			// LifeTimeCount définit le nombre d'intervalles de publication (PublishingIntervals) à attendre avant de constater que le client n'est plus actif. L'abonnement est alors supprimé du serveur.
			m_equipment.m_subscription->LifetimeCount = 10000;
			m_equipment.m_subscription->MaxNotificationsPerPublish = 1000;
			m_equipment.m_subscription->Priority = 100;
			m_equipment.m_subscription->TimestampsToReturn = TimestampsToReturn::Both;

			m_equipment.session()->AddSubscription(m_equipment.m_subscription);
			m_equipment.m_subscription->Create();

			// vérifier la propriété CurrentLifetime& CurrentPublishingInterval après avoir créé l'abonnement pour connaître la valeur réellement utilisée par le serveur,
			// CurrentLifetime est le nombre de demandes de publication manquantes consécutives, ce qui signifie que les données sont là mais qu'aucune demande de réponse avec des notifications n'est reçue, de sorte que le serveur sait quand mettre fin à l'abonnement et libérer des ressources.
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, (boost::format("\n Equipment(%1%): subscription created CurrentPublishingInterval(%2%) CurrentLifetimeCount(%3%)\n")
				% m_equipment.id
				% m_equipment.m_subscription->CurrentPublishingInterval
				% m_equipment.m_subscription->CurrentLifetimeCount).str().c_str());
				
			m_equipment.m_MonitoredItem_Notification = gcnew MonitoredItemNotificationEventHandler(&ActionReadData::monitoredItemNotificationEvent);
		}

		return eventMonitoredItem(m_equipment.session(), nodeName, blocAddress, blocNo, queueSize, callback);
	}
	catch (ServiceResultException ^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): eventSubscribe failed for %s (%s)\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(blocAddress->ToString())
			% msclr::interop::marshal_as<std::string>(e->ToString());
		setAllDataState(DEVIO_NO_OK);
		return false;
	}

	return true;
}

void ActionReadData::subscribe(String ^nodeName, String ^dataAddress, String ^blocAddress, UINT blocNo, ULONG queueSize, USHORT type, USHORT usObjectType, USHORT index, USHORT usLengthMax, SubscribeEventHandler ^callback)
{
	try
	{
		MonitoredItem ^ mi;
		// Vérifier si l'abonnement est déjà effectué
		if (m_equipment.m_monitoredItemsClientHandle->TryGetValue(nodeName, mi))
		{
			setDataState(index, DEVIO_NO_BD_REFRESH);
			return;
		}

		if (m_equipment.m_subscription.operator->() == nullptr)
		{
			m_equipment.m_subscription = gcnew Subscription(m_equipment.session()->DefaultSubscription);

			m_equipment.m_subscription->DisplayName = gcnew String(m_equipment.id.equipmentAddress.c_str());
			m_equipment.m_subscription->PublishingEnabled = true;
			// PublishingInterval définit la fréquence à laquelle le serveur vérifie s'il existe des packages de notification pour un abonnement à renvoyer au client
			m_equipment.m_subscription->PublishingInterval = Interface::global().publishingInterval();
			m_equipment.m_subscription->KeepAliveCount = 10;
			// LifeTimeCount définit le nombre d'intervalles de publication (PublishingIntervals) à attendre avant de constater que le client n'est plus actif. L'abonnement est alors supprimé du serveur.
			m_equipment.m_subscription->LifetimeCount = 10000;
			m_equipment.m_subscription->MaxNotificationsPerPublish = 1000;
			m_equipment.m_subscription->Priority = 100;
			
			m_equipment.session()->AddSubscription(m_equipment.m_subscription);
			m_equipment.m_subscription->Create();

			// vérifier la propriété CurrentLifetime& CurrentPublishingInterval après avoir créé l'abonnement pour connaître la valeur réellement utilisée par le serveur,
			// CurrentLifetime est le nombre de demandes de publication manquantes consécutives, ce qui signifie que les données sont là mais qu'aucune demande de réponse avec des notifications n'est reçue, de sorte que le serveur sait quand mettre fin à l'abonnement et libérer des ressources.
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, (boost::format("\n Equipment(%1%): subscription created CurrentPublishingInterval(%2%) CurrentLifetimeCount(%3%)\n")
				% m_equipment.id
				% m_equipment.m_subscription->CurrentPublishingInterval
				% m_equipment.m_subscription->CurrentLifetimeCount).str().c_str());

			m_equipment.m_MonitoredItem_Notification = gcnew MonitoredItemNotificationEventHandler(&ActionReadData::monitoredItemNotification);		
		}

		monitoredItem(m_equipment.session(), nodeName, dataAddress, blocAddress, blocNo, queueSize, type, usObjectType, index, usLengthMax, callback);
	}
	catch (ServiceResultException ^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): subscribe failed for %s (%s)\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(dataAddress->ToString())
			% msclr::interop::marshal_as<std::string>(e->ToString());
		setDataState(index, DEVIO_NO_OK);
		return;
	}
}

bool ActionReadData::createItems(UINT blocNo)
{
	try
	{
		auto l = m_equipment.m_subscription->CreateItems();
		// check subscription status
		for (auto it = l->GetEnumerator(); it->MoveNext();)
		{
			DevIOMonitoredItem^ monitoredItem = (DevIOMonitoredItem^)it->Current;
			bool created = monitoredItem->Status->Created && ServiceResult::IsGood(monitoredItem->Status->Error);
			std::string statusCode = created ? "Good" : "";
			if(monitoredItem->Status->Error != nullptr)
				statusCode = msclr::interop::marshal_as<std::string>(monitoredItem->Status->Error->StatusCode.ToString());

			DevIO::kit::ScreenMsg(created ? DEVIO_SCR_GREEN : DEVIO_SCR_RED, "\n Equipment(%s): %s <%s><%s><%s>")
				% m_equipment.id
				% (created ? "successful subscription to" : "failed subscription to")
				% msclr::interop::marshal_as<std::string>(monitoredItem->Status->NodeId->ToString())
				% msclr::interop::marshal_as<std::string>(monitoredItem->getBlocAddress())
				% statusCode;

			if (monitoredItem->getBlocNo() != blocNo)
				continue;

			if (it->Current->AttributeId == Attributes::Value)
				setDataState(monitoredItem->getIndex(), created ? DEVIO_NO_BD_REFRESH : DEVIO_NO_OK);
			else if (it->Current->AttributeId == Attributes::EventNotifier)
				setAllDataState(created ? DEVIO_NO_BD_REFRESH : DEVIO_NO_OK);

			if (!created)
			{
				m_equipment.m_monitoredItemsClientHandle->Remove(monitoredItem->Status->NodeId->ToString());
				m_equipment.m_subscription->RemoveItem(monitoredItem);
			}
		}
	}
	catch (Exception ^e)
	{
		m_equipment.m_monitoredItemsClientHandle->Clear();
		m_equipment.m_subscription->DeleteItems();

		std::string error = msclr::interop::marshal_as<std::string>(e->ToString());
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): createItems failed(%s)\n") % error;
		setAllDataState(DEVIO_NO_OK);
		return false;
	}

	return true;
}

void ActionReadData::monitoredItem(ISession^ session, String ^nodeName, String ^dataAddress, String ^blocAddress, UINT blocNo, ULONG queueSize, USHORT type,
	USHORT usObjectType, USHORT index, USHORT usLengthMax, SubscribeEventHandler ^callback)
{
	DevIOMonitoredItem ^ monitoredItem = gcnew DevIOMonitoredItem(m_equipment, m_equipment.m_subscription->DefaultItem);
	NodeId ^ nodeId = Interface::global().GetNodeId(m_equipment.session(), nodeName);
	if (nodeId == nullptr)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): monitoredItem failed(node Id not found <%s>)\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(nodeName);
		setDataState(index, DEVIO_BAD_CONFIG);
		return;
	}

	monitoredItem->StartNodeId = nodeId;
	monitoredItem->AttributeId = Attributes::Value;
	monitoredItem->DisplayName = dataAddress;
	monitoredItem->MonitoringMode = MonitoringMode::Reporting;
	monitoredItem->SamplingInterval = 0;
	monitoredItem->QueueSize = (queueSize == 0) ? m_equipment.queueSize() : queueSize;
	monitoredItem->DiscardOldest = true;
	monitoredItem->Handle = callback;
	monitoredItem->BlocAddress(blocAddress);
	monitoredItem->BlocNo(blocNo);
	monitoredItem->Type(type);
	monitoredItem->ObjectType(usObjectType);
	monitoredItem->LengthMax(usLengthMax);
	monitoredItem->Index(index);
	monitoredItem->DataHandle(m_readWriteRequest->sObject[index].hHandle);
	monitoredItem->EquipmentHandle(m_readWriteRequest->hEquipmentHandle);
	monitoredItem->BlocHandle(m_readWriteRequest->hBlocHandle);
	
	monitoredItem->Notification += m_equipment.m_MonitoredItem_Notification;

	m_equipment.m_subscription->AddItem(monitoredItem);
	m_equipment.m_monitoredItemsClientHandle->Add(nodeName, monitoredItem);
}

bool ActionReadData::eventMonitoredItem(ISession^ sessionString, String ^nodeName, String^ blocAddress, UINT blocNo, ULONG queueSize, SubscribeEventHandler ^callback)
{
	DevIOMonitoredItem ^ monitoredItem = gcnew DevIOMonitoredItem(m_equipment, m_equipment.m_subscription->DefaultItem);
	NodeId ^ nodeId = Interface::global().GetNodeId(m_equipment.session(), nodeName);
	if (nodeId == nullptr)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): eventMonitoredItem failed(node Id not found <%s>)\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(nodeName);
		setAllDataState(DEVIO_BAD_CONFIG);
		return false;
	}

	monitoredItem->StartNodeId = nodeId;
	monitoredItem->AttributeId = Attributes::EventNotifier;
	monitoredItem->DisplayName = nullptr;
	monitoredItem->MonitoringMode = MonitoringMode::Reporting;
	monitoredItem->SamplingInterval = 0;
	monitoredItem->QueueSize = (queueSize == 0)? m_equipment.queueSize() : queueSize;
	monitoredItem->DiscardOldest = true;
	monitoredItem->Handle = callback;
	monitoredItem->RelativePath = nullptr;
	monitoredItem->NodeClass = NodeClass::Object;
	monitoredItem->IndexRange = nullptr;
	monitoredItem->Encoding = nullptr;
	monitoredItem->BlocAddress(blocAddress);
	monitoredItem->BlocNo(blocNo);
	monitoredItem->EquipmentHandle(m_readWriteRequest->hEquipmentHandle);
	monitoredItem->BlocHandle(m_readWriteRequest->hBlocHandle);

	for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
		std::string dataAddress((PSZ)object.aucAddress);
		USHORT type = object.usType;
		USHORT usLengthMax = 0, usObjectType = DEVIO_MAX_OBJECTS;
		if (type == DEVIO_DATA_ARRAY || type == DEVIO_DATA_STRING)
		{
			usLengthMax = object.sValue.sBuffer.usLengthMax;
			usObjectType = object.sValue.sBuffer.usObjectType;
		}

		Data ^ data = gcnew Data();
		data->address = gcnew String(dataAddress.c_str());
		data->type = type;
		data->objectType = usObjectType;
		data->usLengthMax = usLengthMax;
		data->index = usCmp;
		data->dataHandle = m_readWriteRequest->sObject[usCmp].hHandle;
		monitoredItem->BlocData()->Add(data);
	}

	EventFilter^ filter = gcnew EventFilter();
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::SourceName);
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::ConditionName);
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::Time);
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::EventType);
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::Message);
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::Severity);
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::Retain);
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::EventId);
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::EnabledState);
	filter->AddSelectClause(ObjectTypes::ConditionType, "/EnabledState/EffectiveDisplayName", Attributes::Value);
	filter->AddSelectClause(ObjectTypes::ConditionType, "/EnabledState/Id", Attributes::Value);
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::AckedState);
	filter->AddSelectClause(ObjectTypes::AcknowledgeableConditionType, "/AckedState/Id", Attributes::Value);
	filter->AddSelectClause(ObjectTypes::ConditionType, BrowseNames::ActiveState);
	filter->AddSelectClause(ObjectTypes::AlarmConditionType, "/ActiveState/EffectiveDisplayName", Attributes::Value);
	filter->AddSelectClause(ObjectTypes::AlarmConditionType, "/ActiveState/Id", Attributes::Value);

	filter->AddSelectClause(ObjectTypes::DialogConditionType, BrowseNames::DialogState);
	filter->AddSelectClause(ObjectTypes::DialogConditionType, BrowseNames::Prompt);
	filter->AddSelectClause(ObjectTypes::DialogConditionType, BrowseNames::ResponseOptionSet);
	filter->AddSelectClause(ObjectTypes::DialogConditionType, BrowseNames::DefaultResponse);
	filter->AddSelectClause(ObjectTypes::DialogConditionType, BrowseNames::LastResponse);
	filter->AddSelectClause(ObjectTypes::DialogConditionType, BrowseNames::OkResponse);
	filter->AddSelectClause(ObjectTypes::DialogConditionType, BrowseNames::CancelResponse);

	monitoredItem->Filter = filter;
	monitoredItem->Notification += m_equipment.m_MonitoredItem_Notification;

	m_equipment.m_subscription->AddItem(monitoredItem);
	m_equipment.m_monitoredItemsClientHandle->Add(nodeName, monitoredItem);
	return true;
}

NodeId^ ActionReadData::findEventType(MonitoredItem^ monitoredItem, EventFieldList^ notification)
{
	EventFilter^ filter = dynamic_cast<EventFilter ^>(monitoredItem->Status->Filter);
	if (filter != nullptr)
	{
		for (int ii = 0; ii < filter->SelectClauses->Count; ii++)
		{
			SimpleAttributeOperand^ clause = filter->SelectClauses[ii];
			if (clause->BrowsePath->Count == 1 && clause->BrowsePath[0] == BrowseNames::EventType)
			{
				return dynamic_cast<NodeId ^>(notification->EventFields[ii].Value);
			}
		}
	}

	return nullptr;
}

ReferenceDescriptionCollection^ ActionReadData::browse(ISession^ session, BrowseDescription^ nodeToBrowse)
{
	try
	{
		ReferenceDescriptionCollection^ references = gcnew ReferenceDescriptionCollection();
		BrowseDescriptionCollection^ nodesToBrowse = gcnew BrowseDescriptionCollection();
		nodesToBrowse->Add(nodeToBrowse);

		BrowseResultCollection^ results = nullptr;
		DiagnosticInfoCollection^ diagnosticInfos = nullptr;
		session->Browse(
			nullptr,
			nullptr,
			0,
			nodesToBrowse,
			results,
			diagnosticInfos);

		ClientBase::ValidateResponse(results, nodesToBrowse);
		ClientBase::ValidateDiagnosticInfos(diagnosticInfos, nodesToBrowse);

		do
		{
			if (StatusCode::IsBad(results[0]->StatusCode))
				return nullptr;

			for (int ii = 0; ii < results[0]->References->Count; ii++)
				references->Add(results[0]->References[ii]);

			if (results[0]->References->Count == 0 || results[0]->ContinuationPoint == nullptr)
				break;

			ByteStringCollection^ continuationPoints = gcnew ByteStringCollection();
			continuationPoints->Add(results[0]->ContinuationPoint);

			session->BrowseNext(
				nullptr,
				false,
				continuationPoints,
				results,
				diagnosticInfos);

			ClientBase::ValidateResponse(results, continuationPoints);
			ClientBase::ValidateDiagnosticInfos(diagnosticInfos, continuationPoints);
		} while (true);

		return references;
	}
	catch (Exception^ )
	{
	}
	return nullptr;
}

ReferenceDescriptionCollection^ ActionReadData::browseSuperTypes(ISession^ session, NodeId^ typeId)
{
	ReferenceDescriptionCollection^ supertypes = gcnew ReferenceDescriptionCollection();
	try
	{
		BrowseDescription^ nodeToBrowse = gcnew BrowseDescription();
		nodeToBrowse->NodeId = typeId;
		nodeToBrowse->BrowseDirection = BrowseDirection::Inverse;
		nodeToBrowse->ReferenceTypeId = ReferenceTypeIds::HasSubtype;
		nodeToBrowse->IncludeSubtypes = false; 
		nodeToBrowse->NodeClassMask = 0;
		nodeToBrowse->ResultMask = (UINT)Opc::Ua::BrowseResultMask::All;

		ReferenceDescriptionCollection^ references = browse(session, nodeToBrowse);

		while (references != nullptr && references->Count > 0)
		{
			supertypes->Add(references[0]);
			if (references[0]->NodeId->IsAbsolute)
				break;

			nodeToBrowse->NodeId = (NodeId^)references[0]->NodeId;
			references = browse(session, nodeToBrowse);
		}
		return supertypes;
	}
	catch (Exception^)
	{
	}
	return nullptr;
}

BaseEventState^ ActionReadData::constructEvent(ISession^ session, DevIOMonitoredItem^ monitoredItem,
	EventFieldList^ notification, Dictionary<NodeId^, NodeId^>^ eventTypeDictionary)
{
	NodeId^ eventTypeId = findEventType(monitoredItem, notification);
	if (NodeId::IsNull(eventTypeId))
		return nullptr;

	NodeId^ knownTypeId = nullptr;
	if (!eventTypeDictionary->TryGetValue(eventTypeId, knownTypeId))
	{
		for (int jj = 0; jj < monitoredItem->equipment().knownEventTypes()->Length; jj++)
		{
			if (monitoredItem->equipment().knownEventTypes()[jj] == eventTypeId)
			{
				knownTypeId = eventTypeId;
				if (!eventTypeDictionary->ContainsKey(eventTypeId))
					eventTypeDictionary->Add(eventTypeId, eventTypeId);
				else
					static_cast<Dictionary<NodeId^, NodeId^>^>(eventTypeDictionary)[eventTypeId] = eventTypeId;
				break;
			}
		}

		if (knownTypeId == nullptr)
		{
			ReferenceDescriptionCollection^ supertypes = browseSuperTypes(session, eventTypeId);
			if (supertypes == nullptr)
				return nullptr;

			for (int ii = 0; ii < supertypes->Count; ii++)
			{
				for (int jj = 0; jj < monitoredItem->equipment().knownEventTypes()->Length; jj++)
				{
					if (monitoredItem->equipment().knownEventTypes()[jj] == supertypes[ii]->NodeId)
					{
						knownTypeId = monitoredItem->equipment().knownEventTypes()[jj];
						if (!eventTypeDictionary->ContainsKey(eventTypeId))
							eventTypeDictionary->Add(eventTypeId, knownTypeId);
						else
							static_cast<Dictionary<NodeId^, NodeId^>^>(eventTypeDictionary)[eventTypeId] = knownTypeId;
						break;
					}
				}

				if (knownTypeId != nullptr)
					break;
			}
		}
	}

	if (knownTypeId == nullptr)
		return nullptr;

	UINT id = (UINT)knownTypeId->Identifier;
	if (id == 0)
		return nullptr;

	BaseEventState^ e = nullptr;
	switch (id)
	{
		case ObjectTypes::ConditionType: { e = gcnew ConditionState(nullptr); break; }
		case ObjectTypes::DialogConditionType: { e = gcnew DialogConditionState(nullptr); break; }
		case ObjectTypes::AlarmConditionType: { e = gcnew AlarmConditionState(nullptr); break; }
		case ObjectTypes::ExclusiveLimitAlarmType: { e = gcnew ExclusiveLimitAlarmState(nullptr); break; }
		case ObjectTypes::NonExclusiveLimitAlarmType: { e = gcnew NonExclusiveLimitAlarmState(nullptr); break; }
		case ObjectTypes::AuditEventType: { e = gcnew AuditEventState(nullptr); break; }
		case ObjectTypes::AuditUpdateMethodEventType: { e = gcnew AuditUpdateMethodEventState(nullptr); break; }
		default:
		{
			e = gcnew BaseEventState(nullptr);
			break;
		}
	}

	EventFilter^ filter = dynamic_cast<EventFilter ^>(monitoredItem->Status->Filter);
	e->Update(session->SystemContext, filter->SelectClauses, notification);
	e->Handle = notification;
	return e;
}

void ActionReadData::monitoredItemNotificationEvent(MonitoredItem ^mi, MonitoredItemNotificationEventArgs ^e)
{
	try
	{
		DevIOMonitoredItem^ monitoredItem = (DevIOMonitoredItem^)mi;
		EventFieldList^ notification = dynamic_cast<EventFieldList ^>(e->NotificationValue);
		if (notification == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadData::monitoredItem_Notification_Event failed(no notification value)\n");
			return;
		}

		if (monitoredItem != nullptr)
		{
			if (monitoredItem->ClientHandle != notification->ClientHandle)
				return;
		}

		ISession^ session = monitoredItem->equipment().session();
		if (session == nullptr)
			return;

		BaseEventState^ evt = constructEvent(
			session,
			monitoredItem,
			notification,
			monitoredItem->equipment().m_eventTypeDictionary);

		ConditionState^ condition = dynamic_cast<ConditionState ^>(evt);
		if (condition != nullptr)
			return monitoredItemConditionState(monitoredItem, condition);
		
		DialogConditionState ^ dialog = dynamic_cast<DialogConditionState ^>(evt);
		if (dialog != nullptr)
			return monitoredItemDialogConditionState(monitoredItem, dialog);
	}
	catch (Exception ^e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadData::monitoredItem_Notification_Event failed(%s)\n")
			% msclr::interop::marshal_as<std::string>(e->ToString());
		return;
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadData::monitoredItem_Notification_Event failed\n");
		return;
	}
}

void ActionReadData::monitoredItemDialogConditionState(DevIOMonitoredItem^ monitoredItem, DialogConditionState^ dialog)
{
	ISession^ session = monitoredItem->equipment().session();
	if (session == nullptr)
		return;

	std::string sourceName = msclr::interop::marshal_as<std::string>(dialog->SourceName->Value);
	std::string conditionName = msclr::interop::marshal_as<std::string>(dialog->ConditionName->Value);
	for (int i = 0; i < monitoredItem->BlocData()->Count; i++)
	{
		SubscribeEventArgs ^ea = gcnew SubscribeEventArgs();
		DataValue^ value = gcnew DataValue();
		Data^ data = monitoredItem->BlocData()[i];

		std::string dataAddress = msclr::interop::marshal_as<std::string>(data->address->ToString());
		if (dataAddress.find(sourceName + Interface::global().getSeparator() + conditionName) == std::string::npos)
			continue;

		if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::Message->ToString())) != std::string::npos &&
			dialog->Message != nullptr)
			value = gcnew DataValue(dialog->Message->Value);
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EventType->ToString())) != std::string::npos &&
			dialog->TypeDefinitionId != nullptr)
		{
			INode^ type = session->NodeCache->Find(dialog->TypeDefinitionId);
			String^ ssType = gcnew String(Utils::Format("{0}", type)->ToString());
			value = gcnew DataValue(ssType);
		}
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::Severity->ToString())) != std::string::npos &&
			dialog->Severity != nullptr)
			value = gcnew DataValue(Variant(dialog->Severity->Value, TypeInfo::Scalars::UInt16));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::Retain->ToString())) != std::string::npos &&
			dialog->Retain != nullptr)
			value = gcnew DataValue(Variant(dialog->Retain->Value, TypeInfo::Scalars::Boolean));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EventId->ToString())) != std::string::npos &&
			dialog->EventId != nullptr && dialog->EventId->Value->Length == 16)
		{
			array<ULONG> ^ulong_array = gcnew array<ULONG>(dialog->EventId->Value->Length / 4);
			USHORT j = 0;
			for (USHORT i = 0; i < dialog->EventId->Value->Length / 4; i++)
			{
				ulong_array[i] = (((unsigned long)dialog->EventId->Value[j]) << 24) | (((unsigned long)dialog->EventId->Value[j + 1]) << 16) | (((unsigned long)dialog->EventId->Value[j + 2]) << 8) | (unsigned long)dialog->EventId->Value[j + 3];
				j += 4;
			}
			value = gcnew DataValue(Variant(ulong_array, TypeInfo::Arrays::UInt32));
		}
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EnabledState->ToString())) != std::string::npos &&
			dialog->EnabledState != nullptr)
			value = gcnew DataValue(Variant(dialog->EnabledState->Value, TypeInfo::Scalars::LocalizedText));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EnabledState->ToString()) +
			Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EffectiveDisplayName->ToString())) != std::string::npos &&
			dialog->EnabledState != nullptr && dialog->EnabledState->EffectiveDisplayName != nullptr)
			value = gcnew DataValue(Variant(dialog->EnabledState->EffectiveDisplayName->Value, TypeInfo::Scalars::LocalizedText));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EnabledState->ToString()) +
			Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::Id->ToString())) != std::string::npos &&
			dialog->EnabledState != nullptr && dialog->EnabledState->Id != nullptr)
			value = gcnew DataValue(Variant(dialog->EnabledState->Id->Value, TypeInfo::Scalars::Boolean));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::DialogState->ToString())) &&
			dialog->DialogState != nullptr)
			value = gcnew DataValue(Variant(dialog->DialogState->Value, TypeInfo::Scalars::LocalizedText));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::Prompt->ToString())) &&
			dialog->Prompt != nullptr)
			value = gcnew DataValue(Variant(dialog->Prompt->Value, TypeInfo::Scalars::LocalizedText));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::DefaultResponse->ToString())) &&
			dialog->DefaultResponse != nullptr)
			value = gcnew DataValue(Variant(dialog->DefaultResponse->Value, TypeInfo::Scalars::Int32));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::LastResponse->ToString())) &&
			dialog->LastResponse != nullptr)
			value = gcnew DataValue(Variant(dialog->LastResponse->Value, TypeInfo::Scalars::Int32));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::OkResponse->ToString())) &&
			dialog->OkResponse != nullptr)
			value = gcnew DataValue(Variant(dialog->OkResponse->Value, TypeInfo::Scalars::Int32));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::CancelResponse->ToString())) &&
			dialog->CancelResponse != nullptr)
			value = gcnew DataValue(Variant(dialog->CancelResponse->Value, TypeInfo::Scalars::Int32));
		else
			continue;

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ActionReadData::monitoredItem_Dialog_Condition_State(%s/%s/%s/QueueSize<%d>): <%s> <%s> <%s>")
			% msclr::interop::marshal_as<std::string>(monitoredItem->DisplayName)
			% monitoredItem->getDataHandle()
			% msclr::interop::marshal_as<std::string>(monitoredItem->getEquipmentCallAddress())
			% monitoredItem->QueueSize
			% msclr::interop::marshal_as<std::string>(value->WrappedValue.ToString())
			% msclr::interop::marshal_as<std::string>(value->StatusCode.ToString())
			% msclr::interop::marshal_as<std::string>(dialog->Time->Value.ToString("dd/MM/yyyy HH:mm:ss.fff"));

		ea->setEquipmentAddress(monitoredItem->getEquipmentAddress()); //sauvegarder l'adresse équipment
		ea->setEquipmentCallAddress(monitoredItem->getEquipmentCallAddress()); //sauvegarder l'adresse équipment
		ea->setEquipmentHandle(monitoredItem->getEquipmentHandle());
		ea->setBlocAddress(monitoredItem->getBlocAddress()); //sauvegarder l'adresse bloc
		ea->setBlocHandle(monitoredItem->getBlocHandle());
		ea->setBlocNo(monitoredItem->getBlocNo());
		ea->setItemValue(value);
		ea->setStatusCode(value->StatusCode);
		ea->setItemAddress(data->address->Trim(' ')); //sauvegarder l'adresse data
		ea->setHandle(data->dataHandle);
		ea->setItemType(data->type);
		ea->setObjectType(data->objectType);
		ea->setLengthMax(data->usLengthMax);
		ea->setIndex(data->index);

		DevIOTime devioTime = DevIOTime::now();
		opcuaTimeToDevIOTime(dialog->Time->Value, devioTime);
		ea->setItemTime(devioTime.ulTimeT, devioTime.usMs);

		SubscribeEventHandler ^handler = dynamic_cast<SubscribeEventHandler ^> (monitoredItem->Handle);
		if (handler != nullptr)
		{
			Object ^sender;
			handler(sender, ea);
		}
	}
}

void ActionReadData::monitoredItemConditionState(DevIOMonitoredItem^ monitoredItem, ConditionState^ condition)
{
	ISession^ session = monitoredItem->equipment().session();
	if (session == nullptr)
		return;

	// ConditionName identifie l'instance de condition dont provient l'événement.
	if (condition->SourceName == nullptr || condition->ConditionName == nullptr)
		return;

	// The EventId is the unique identifier of the event.
	// The EventId has to be used when calling the Methods for acknowledgement or confirmation.
	std::string sourceName = msclr::interop::marshal_as<std::string>(condition->SourceName->Value);
	std::string conditionName = msclr::interop::marshal_as<std::string>(condition->ConditionName->Value);
	for (int i = 0; i < monitoredItem->BlocData()->Count; i++)
	{
		SubscribeEventArgs ^ea = gcnew SubscribeEventArgs();
		DataValue^ value = gcnew DataValue();
		Data^ data = monitoredItem->BlocData()[i];

		std::string dataAddress = msclr::interop::marshal_as<std::string>(data->address->ToString());
		if (dataAddress.find(sourceName + Interface::global().getSeparator() + conditionName) == std::string::npos)
			continue;

		if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::Message->ToString())) != std::string::npos &&
			condition->Message != nullptr)
			value = gcnew DataValue(condition->Message->Value);
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EventType->ToString())) != std::string::npos &&
			condition->TypeDefinitionId != nullptr)
		{
			INode^ type = session->NodeCache->Find(condition->TypeDefinitionId);
			String^ ssType = gcnew String(Utils::Format("{0}", type)->ToString());
			value = gcnew DataValue(ssType);
		}
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::Severity->ToString())) != std::string::npos &&
			condition->Severity != nullptr)
			value = gcnew DataValue(Variant(condition->Severity->Value, TypeInfo::Scalars::UInt16));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::Retain->ToString())) != std::string::npos &&
			condition->Retain != nullptr)
			value = gcnew DataValue(Variant(condition->Retain->Value, TypeInfo::Scalars::Boolean));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EventId->ToString())) != std::string::npos &&
			condition->EventId != nullptr && condition->EventId->Value->Length == 16)
		{
			array<ULONG> ^ulong_array = gcnew array<ULONG>(condition->EventId->Value->Length / 4);
			USHORT j = 0;
			for (USHORT i = 0; i < condition->EventId->Value->Length / 4; i++)
			{
				ulong_array[i] = (((unsigned long)condition->EventId->Value[j]) << 24) | (((unsigned long)condition->EventId->Value[j + 1]) << 16) | (((unsigned long)condition->EventId->Value[j + 2]) << 8) | (unsigned long)condition->EventId->Value[j + 3];
				j += 4;
			}
			value = gcnew DataValue(Variant(ulong_array, TypeInfo::Arrays::UInt32));
		}
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EnabledState->ToString())) != std::string::npos &&
			condition->EnabledState != nullptr)
			value = gcnew DataValue(Variant(condition->EnabledState->Value, TypeInfo::Scalars::LocalizedText));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EnabledState->ToString()) + 
			Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EffectiveDisplayName->ToString())) != std::string::npos &&
			condition->EnabledState != nullptr && condition->EnabledState->EffectiveDisplayName != nullptr)
			value = gcnew DataValue(Variant(condition->EnabledState->EffectiveDisplayName->Value, TypeInfo::Scalars::LocalizedText));
		else if (dataAddress.find(Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::EnabledState->ToString()) +
			Interface::global().getSeparator() + msclr::interop::marshal_as<std::string>(BrowseNames::Id->ToString())) != std::string::npos &&
			condition->EnabledState != nullptr && condition->EnabledState->Id != nullptr)
			value = gcnew DataValue(Variant(condition->EnabledState->Id->Value, TypeInfo::Scalars::Boolean));
		else
			continue;

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ActionReadData::monitoredItem_Condition_State(%s/%s/%s/QueueSize<%d>): <%s> <%s> <%s>")
			% msclr::interop::marshal_as<std::string>(monitoredItem->DisplayName)
			% monitoredItem->getDataHandle()
			% msclr::interop::marshal_as<std::string>(monitoredItem->getEquipmentCallAddress())
			% monitoredItem->QueueSize
			% msclr::interop::marshal_as<std::string>(value->WrappedValue.ToString())
			% msclr::interop::marshal_as<std::string>(value->StatusCode.ToString())
			% msclr::interop::marshal_as<std::string>(condition->Time->Value.ToString("dd/MM/yyyy HH:mm:ss.fff"));

		ea->setEquipmentAddress(monitoredItem->getEquipmentAddress()); //sauvegarder l'adresse équipment
		ea->setEquipmentCallAddress(monitoredItem->getEquipmentCallAddress()); //sauvegarder l'adresse équipment
		ea->setEquipmentHandle(monitoredItem->getEquipmentHandle());
		ea->setBlocAddress(monitoredItem->getBlocAddress()); //sauvegarder l'adresse bloc
		ea->setBlocHandle(monitoredItem->getBlocHandle());
		ea->setBlocNo(monitoredItem->getBlocNo());
		ea->setItemValue(value);
		ea->setStatusCode(value->StatusCode);
		ea->setItemAddress(data->address->Trim(' ')); //sauvegarder l'adresse data
		ea->setHandle(data->dataHandle);
		ea->setItemType(data->type);
		ea->setObjectType(data->objectType);
		ea->setLengthMax(data->usLengthMax);
		ea->setIndex(data->index);

		DevIOTime devioTime = DevIOTime::now();
		opcuaTimeToDevIOTime(condition->Time->Value, devioTime);
		ea->setItemTime(devioTime.ulTimeT, devioTime.usMs);

		SubscribeEventHandler ^handler = dynamic_cast<SubscribeEventHandler ^> (monitoredItem->Handle);
		if (handler != nullptr)
		{
			Object ^sender;
			handler(sender, ea);
		}
	}
}

void ActionReadData::monitoredItemNotification(MonitoredItem ^mi, MonitoredItemNotificationEventArgs ^e)
{
	try
	{
		DevIOMonitoredItem ^ monitoredItem = (DevIOMonitoredItem^)mi;
		MonitoredItemNotification ^notification = dynamic_cast<MonitoredItemNotification ^> (e->NotificationValue);
		if (notification == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadData::monitoredItem_Notification failed(no notification value)\n");
			return;
		}
		
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ActionReadData::monitoredItem_Notification(%s/%s/%s/QueueSize<%d>): <%s> <%s> <%s>")
			% msclr::interop::marshal_as<std::string>(monitoredItem->DisplayName)
			% monitoredItem->getDataHandle()
			% msclr::interop::marshal_as<std::string>(monitoredItem->getEquipmentCallAddress())
			% monitoredItem->QueueSize
			% msclr::interop::marshal_as<std::string>(notification->Value->WrappedValue.ToString())
			% msclr::interop::marshal_as<std::string>(notification->Value->StatusCode.ToString())
			% msclr::interop::marshal_as<std::string>(notification->Value->SourceTimestamp.ToString("dd/MM/yyyy HH:mm:ss.fff"));

		SubscribeEventArgs ^ea = gcnew SubscribeEventArgs();
		ea->setItemAddress(monitoredItem->DisplayName->Trim(' ')); //sauvegarder l'adresse data
		ea->setHandle(monitoredItem->getDataHandle());
		//sauvegarder la valeur et son type
		ea->setItemValue(notification->Value); 
		ea->setStatusCode(notification->Value->StatusCode);
		ea->setItemType(monitoredItem->getType());
		ea->setObjectType(monitoredItem->getObjectType());
		ea->setLengthMax(monitoredItem->getLengthMax());
		ea->setEquipmentAddress(monitoredItem->getEquipmentAddress()); //sauvegarder l'adresse équipment
		ea->setEquipmentCallAddress(monitoredItem->getEquipmentCallAddress()); //sauvegarder l'adresse équipment
		ea->setEquipmentHandle(monitoredItem->getEquipmentHandle());
		//sauvegarder l'adresse bloc
		ea->setBlocAddress(monitoredItem->getBlocAddress()); 
		ea->setBlocHandle(monitoredItem->getBlocHandle());
		ea->setBlocNo(monitoredItem->getBlocNo());
		ea->setIndex(monitoredItem->getIndex()); // Sauvegarder l'index

		DevIOTime devioTime = DevIOTime::now();
		opcuaTimeToDevIOTime(notification->Value->SourceTimestamp, devioTime);
		ea->setItemTime(devioTime.ulTimeT, devioTime.usMs);

		SubscribeEventHandler ^handler = dynamic_cast<SubscribeEventHandler ^> (monitoredItem->Handle);
		if (handler != nullptr)
		{
			Object ^sender;
			handler(sender ,ea);
		}
	}
	catch (Exception ^e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadData::monitoredItem_Notification failed(%s)\n")
			% msclr::interop::marshal_as<std::string>(e->ToString());
		return;
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionReadData::monitoredItem_Notification failed\n");
		return;
	}
}

void ActionReadData::opcuaTimeToDevIOTime(DateTime^ date, DevIOTime& devioTime)
{
	TimeSpan diff = date->ToUniversalTime() - DateTime(1970, 1, 1, 0, 0, 0, DateTimeKind::Utc);
	devioTime = DevIOTime((ULONG)diff.TotalSeconds, diff.Milliseconds);
}
}}