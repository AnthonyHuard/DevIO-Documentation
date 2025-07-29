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

#include "stdafx.h"
#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventCallbacks.h"

using namespace Opc::Ua::Client;

namespace DevIO { namespace OPCUAClientIE {

// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action(equipment)
	, m_connectRequest(connectRequest)
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::start()
{
	try
	{
		m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);
		m_equipment.setEquipmentHandle(m_connectRequest->sEquipment[0].hHandle);

		if (m_equipment.connected())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			return Completed;
		}

		//get OPCUA Server Url
		serverUrl();
		if (m_equipment.reverseConnect())
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Waiting for reverse connection to %s") % m_equipment.serverName();
		else
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Connecting to %s, branch %s\n") % m_equipment.serverName() % m_equipment.equipmentBranch();
		std::wstring wide_string_serverUrl = std::wstring(m_equipment.serverName().begin(), m_equipment.serverName().end());
		m_serverUrl = gcnew String(wide_string_serverUrl.c_str());

		IUserIdentity^ identity = m_equipment.identity();
		String^ displayName = gcnew String("Anonymous");
		if (!Object::Equals(identity, nullptr))
			displayName = identity->DisplayName;

		Interface::SessionIdentityMap^ sessionIdentityDictionary = nullptr;
		Interface::SessionData^ sessionData = nullptr;
		if (!Interface::global().sessionDictionary->TryGetValue(m_serverUrl, sessionIdentityDictionary)
			|| !sessionIdentityDictionary->TryGetValue(displayName, sessionData)
			|| sessionData->session == nullptr
			|| !sessionData->session->Connected)
		{
			if (sessionData != nullptr && sessionData->session != nullptr && !sessionData->session->Connected)
				sessionIdentityDictionary->Remove(displayName);

			auto result = Interface::global().initializeClientServer(m_serverUrl, m_equipment.identity(),
				m_equipment.reverseConnect(),
				m_equipment.getReverseConnectEndpoint(),
				m_equipment.id.equipmentAddress, 
				m_equipment.id.equipmentCallAddress, 
				m_connectRequest->sEquipment[0].ulTimeOut);
			if (result == Failed)
			{
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				m_equipment.setConnected(false);
				return Failed;
			}
			else if (result == StillActive)
				return StillActive;
		}
		else if (Interface::global().closeSession() &&
			sessionData->equipments != nullptr &&
			!sessionData->equipments->Contains(gcnew String(m_equipment.id.equipmentAddress.c_str())))
		{
			sessionData->equipments->Add(gcnew String(m_equipment.id.equipmentAddress.c_str()));
		}
		
		return finalize(displayName, m_serverUrl);
	}
	catch (Exception ^e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): (%s)")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(e->ToString());
	}
	
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	m_equipment.setConnected(false);
	return Failed;
}

Action::Result ActionConnect::processEvent(const EventOnReverseConnectCallback & event)
{
	try
	{
		if (event.selectEndpoint)
		{
			if (!event.error.empty())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error on Reverse Connect callback <%s>") % m_equipment.id% event.error;
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				m_equipment.setConnected(false);
				return Failed;
			}

			EndpointConfiguration^ endpointConfiguration = EndpointConfiguration::Create();
			endpointConfiguration->OperationTimeout = Interface::global().discoverTimeout();
			
			EndpointDescription^ endpoint = gcnew EndpointDescription();
			endpoint->EndpointUrl = m_serverUrl; // The discovery url
			endpoint->SecurityMode = m_equipment.securityMode();
			endpoint->SecurityPolicyUri = SecurityPolicies::GetUri(gcnew String(m_equipment.securityPolicy().c_str()));
			endpoint->ServerCertificate = m_equipment.serverCertificate();
			endpoint->Server->ApplicationType = Opc::Ua::ApplicationType::DiscoveryServer;

			ITransportChannel^ channel = UaChannelBase::CreateUaBinaryChannel(
				nullptr,
				endpoint,
				endpointConfiguration,
				Interface::global().configuration()->SecurityConfiguration->ApplicationCertificate->Certificate,
				Interface::global().configuration()->CreateMessageContext(false));

			DiscoveryClient^ client = gcnew DiscoveryClient(channel);
			Uri^ url = gcnew Uri(client->Endpoint->EndpointUrl);
			EndpointDescriptionCollection^ endpoints = client->GetEndpoints(nullptr);
			m_selectedEndpoint = CoreClientUtils::SelectEndpoint(
				url,
				endpoints,
				Interface::global().useSecurity());
			
			System::Threading::Tasks::Task<ITransportWaitingConnection^>^ waitForConnectionTask = nullptr;
			waitForConnectionTask = Interface::global().reverseConnectManager->WaitForConnection(
				gcnew Uri(m_serverUrl),
				nullptr,
				(gcnew System::Threading::CancellationTokenSource(m_connectRequest->sEquipment[0].ulTimeOut))->Token);

			Interface::EquipmentCallback^ cb = gcnew Interface::EquipmentCallback(false, m_equipment.id.equipmentAddress, m_equipment.id.equipmentCallAddress);
			waitForConnectionTask->ContinueWith(gcnew System::Action<Threading::Tasks::Task<ITransportWaitingConnection^>^>(cb, &Interface::EquipmentCallback::endWaitingForConnection));

			return StillActive;
		}
		else
		{
			if (!event.error.empty())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error on Reverse Connect callback <%s>") % m_equipment.id% event.error;
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				m_equipment.setConnected(false);
				return Failed;
			}

			IUserIdentity^ identity = m_equipment.identity();
			String^ displayName = gcnew String("Anonymous");
			if (!Object::Equals(identity, nullptr))
				displayName = identity->DisplayName;

			if (!m_equipment.getReverseConnectEndpoint())
			{
				// Creates the endpoint description
				EndpointDescription^ endpoint = gcnew EndpointDescription();
				endpoint->EndpointUrl = m_serverUrl;
				endpoint->SecurityMode = m_equipment.securityMode();
				endpoint->SecurityPolicyUri = SecurityPolicies::GetUri(gcnew String(m_equipment.securityPolicy().c_str()));
				endpoint->ServerCertificate = m_equipment.serverCertificate();
				endpoint->Server->ApplicationType = Opc::Ua::ApplicationType::Server;

				UserTokenPolicy^ userTokenPolicy = gcnew UserTokenPolicy();
				userTokenPolicy->TokenType = !Object::Equals(identity, nullptr) ? identity->TokenType : UserTokenType::Anonymous;
				userTokenPolicy->PolicyId = userTokenPolicy->TokenType.ToString();
				endpoint->UserIdentityTokens->Add(userTokenPolicy);
				m_selectedEndpoint = endpoint;
			}

			String^ equipmentAddress = gcnew String(m_equipment.id.equipmentAddress.c_str());
			Interface::global().sessionInit(m_serverUrl, identity, equipmentAddress, m_selectedEndpoint, event.connection);

			Interface::SessionIdentityMap^ sessionIdentityDictionary = nullptr;
			if (!Interface::global().sessionDictionary->TryGetValue(m_serverUrl, sessionIdentityDictionary))
			{
				sessionIdentityDictionary = gcnew Interface::SessionIdentityMap();
				Interface::global().sessionDictionary->Add(m_serverUrl, sessionIdentityDictionary);
			}

			return finalize(displayName, m_serverUrl);
		}
	}
	catch (ServiceResultException^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error on Reverse Connect callback <%s>\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(e->ToString());
	}
	catch (Exception^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error on Reverse Connect callback <%s>\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(e->ToString());
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): Error on Reverse Connect callback\n")
			% m_equipment.id;
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	m_equipment.setConnected(false);
	return Failed;
}

Action::Result ActionConnect::finalize(String^ displayName, String ^serverUrl)
{
	Interface::SessionData ^sessionData = nullptr;
	Interface::SessionIdentityMap^ sessionIdentityDictionary = nullptr;
	if (!Interface::global().sessionDictionary->TryGetValue(serverUrl, sessionIdentityDictionary)
		|| !sessionIdentityDictionary->TryGetValue(displayName, sessionData))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Server not connected or doesnt exist") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		return Failed;
	}

	m_equipment.session() = sessionData->session;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Finding equipment(%s) in  %s")
		% m_equipment.id
		% m_equipment.serverName();

	std::string equipmentNode = std::string();
	if (m_equipment.nodeID())
		equipmentNode = m_equipment.equipmentBranch();
	else
		equipmentNode = equipmentNodeName();

	String ^ssEquipmentNode = gcnew String(equipmentNode.c_str());
	if (browseEquipment(ssEquipmentNode))
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		m_equipment.setConnected(true);
		return Completed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Branch (address equipment) not found or doesnt exist") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		return Failed;
	}
}

void ActionConnect::serverUrl()
{
	std::stringstream machine;
	std::string port = std::string();
	boost::smatch mr;
	size_t found = 0;
	if (boost::regex_match(m_equipment.id.equipmentCallAddress, mr, boost::regex("-TCP S ([^ ]+) ([0-9]+)")) ||
		boost::regex_match(m_equipment.id.equipmentCallAddress, mr, boost::regex("([^ ]+):([0-9]+)")))
	{
		port = mr[2].str();
		machine << mr[1].str() << ":" << port;
	}

	std::string urlDirectory = std::string();
	std::string equipParameters = (PCSTR)m_connectRequest->sEquipment[0].aucParameters;
	Interface::global().parameters[Interface::ParamEqURLDirectory].in((PCSTR)equipParameters.c_str()).getValue(urlDirectory);

	if (!boost::regex_match(m_equipment.id.equipmentAddress, mr, boost::regex("([^:]+)?\\:?\\/\\/(.*)")))
	{
		std::string serverUrl = Interface::global().serverOPC();
		if (serverUrl.find("{$m}") != std::string::npos)
			replaceAll(serverUrl, "{$m}", machine.str());

		if (serverUrl.find("{$p}") != std::string::npos)
			replaceAll(serverUrl, "{$p}", urlDirectory);

		m_equipment.setEquipmentBranch(m_equipment.id.equipmentAddress);
		m_equipment.setServerName(serverUrl);
		return;
	}

	std::string url = mr.str(2);
	std::string protocol = mr.str(1);
	if (protocol.empty())
		Interface::global().parameters[Interface::ParamEqProtocol].in((PCSTR)equipParameters.c_str()).getValue(protocol);

	// obtenir le protocole du modèle
	if (protocol.empty() && boost::regex_match(Interface::global().serverOPC(), mr, boost::regex("([^:]+)?\\:?\\/\\/(.*)")))
		protocol = mr.str(1);

	std::stringstream serverUrl;
	std::string branch = std::string();
	if (boost::regex_match(url, mr, boost::regex("([^|/:]+)\\:?([0-9]+)?\\/?([^|]+)?\\|?(.*)")))
	{
		serverUrl << protocol << "://" << mr.str(1) << ':';
		if (!mr.str(2).empty()) serverUrl << mr.str(2);
		else serverUrl << port; // le port du callAddress 

		serverUrl << '/';
		if (!mr.str(3).empty()) serverUrl << mr.str(3);
		else serverUrl << urlDirectory;

		if (!mr.str(4).empty()) branch = mr.str(4);
		else
			Interface::global().parameters[Interface::ParamEqBranch].in((PCSTR)equipParameters.c_str()).getValue(branch);
	}

	m_equipment.setEquipmentBranch(branch);
	m_equipment.setServerName(serverUrl.str());
}

//Trouver l'équipement dans le serveur OPC
bool ActionConnect::browseEquipment(String ^parent)
{
	BrowseDescriptionCollection ^nodesToBrowse = gcnew BrowseDescriptionCollection();
	NodeId ^ parentNodeId = Interface::global().GetNodeId(m_equipment.session(), parent);
	if (parentNodeId == nullptr)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): browseEquipment(node Id not found for %s)\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(parent);
		return false;
	}

	BrowseDescription ^nodeToBrowse = gcnew BrowseDescription();
	nodeToBrowse->NodeId = parentNodeId;
	nodeToBrowse->BrowseDirection = BrowseDirection::Forward;
	nodeToBrowse->NodeClassMask = 0;
	nodeToBrowse->ReferenceTypeId = ReferenceTypeIds::HierarchicalReferences;
	nodesToBrowse->Add(nodeToBrowse);

	BrowseResultCollection ^results;
	DiagnosticInfoCollection ^diagnosticInfos;
	m_equipment.session()->Browse(nullptr, nullptr, 0, nodesToBrowse, results, diagnosticInfos);

	ReferenceDescriptionCollection ^references = gcnew ReferenceDescriptionCollection();
	for each(auto r in results)
	{
		if (StatusCode::IsBad(r->StatusCode))
			continue;

		if (r->References->Count == 0)
			continue;

		references->AddRange(r->References);
	}

	if (references->Count == 0)
		return false;

	return true;
}
}}