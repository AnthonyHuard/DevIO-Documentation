//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning(disable: 4691 4945)

#include "IoTHubServer.h"
#include "DeviceProvisioningClient.h"

namespace DevIO { namespace IoTHubServer {

String^ computeDerivedSymmetricKey(array<byte>^ masterKey, String^ registrationId)
{
	auto hmac = gcnew HMACSHA256(masterKey);
	return Convert::ToBase64String(hmac->ComputeHash(Encoding::UTF8->GetBytes(registrationId)));
}

ProvisioningTransportHandler^ provisioningTransport()
{
	ProvisioningTransportHandler^ transport;
	std::string protocol = IoTHubServer::global().dpsProtocol();
	if (protocol == TRANSPORT_TYPE_AMQP)
		transport = gcnew  ProvisioningTransportHandlerAmqp(TransportFallbackType::TcpWithWebSocketFallback);
	else if (protocol == TRANSPORT_TYPE_AMQP_WS)
		transport = gcnew  ProvisioningTransportHandlerAmqp(TransportFallbackType::WebSocketOnly);
	else if (protocol == TRANSPORT_TYPE_AMQP_TCP)
		transport = gcnew  ProvisioningTransportHandlerAmqp(TransportFallbackType::TcpOnly);
	else if (protocol == TRANSPORT_TYPE_HTTP)
		transport = gcnew  ProvisioningTransportHandlerHttp();
	else if (protocol == TRANSPORT_TYPE_MQTT)
		transport = gcnew  ProvisioningTransportHandlerMqtt(TransportFallbackType::TcpWithWebSocketFallback);
	else if (protocol == TRANSPORT_TYPE_MQTT_WS)
		transport = gcnew  ProvisioningTransportHandlerMqtt(TransportFallbackType::WebSocketOnly);
	else if (protocol == TRANSPORT_TYPE_MQTT_TCP)
		transport = gcnew  ProvisioningTransportHandlerMqtt(TransportFallbackType::TcpOnly);
	else
		transport = gcnew  ProvisioningTransportHandlerHttp();

	return transport;
}

void DeviceProvisioningClient::registerEnrollmentGroupDevice(const std::string id_scop, const std::string serviceUri, const std::string enrollmentsharedAccessKey, const std::string id)
{
	// ProvisioningDeviceClient Class : deux méthodes Create& RegisterAsync.
	String^ idScope = gcnew String(id_scop.c_str());
	String^ registrationId = gcnew String(id.c_str());
	String^ enrollmentGroupsharedAccessKey = gcnew String(enrollmentsharedAccessKey.c_str());

	String^ primaryKey = nullptr;
	String^ secondaryKey = nullptr;
	try
	{	
		primaryKey = computeDerivedSymmetricKey(Convert::FromBase64String(enrollmentGroupsharedAccessKey), registrationId);
		secondaryKey = computeDerivedSymmetricKey(Convert::FromBase64String(enrollmentGroupsharedAccessKey), registrationId);
		auto securityProvider = gcnew SecurityProviderSymmetricKey(registrationId,
			primaryKey,
			secondaryKey);

		auto provisioningClient = ProvisioningDeviceClient::Create(serviceUri.empty()? gcnew String("global.azure-devices-provisioning.net") : gcnew String(serviceUri.c_str()),
			idScope, 
			securityProvider, 
			provisioningTransport());

		IoTHubServer::global().logMessage((boost::format("registerEnrollmentGroupDevice : start registering device %1%") % id.c_str()).str());
		ProvisioningCallback^ provisioningCallback = gcnew ProvisioningCallback(registrationId, provisioningClient, primaryKey);
		provisioningCallback->addDeviceTask() = provisioningClient->RegisterAsync(IoTHubServer::global().cancellationTokenSource()->Token);
		provisioningCallback->addDeviceTask()->ContinueWith(gcnew Action<Task<DeviceRegistrationResult^>^>(provisioningCallback, &ProvisioningCallback::addDeviceCallback),
			IoTHubServer::global().cancellationTokenSource()->Token,
			TaskContinuationOptions::None,
			TaskScheduler::Default);
	}
	catch (Exception^ ex)
	{
		IoTHubServer::global().logMessage((boost::format("registerEnrollmentGroupDevice: exception on registring device %1% -> %2%") 
			% id 
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
		return;
	}
}

void DeviceProvisioningClient::registerX509EnrollmentGroupDevice(const std::string id_scop, const std::string serviceUri, std::string id)
{
	String^ idScope = gcnew String(id_scop.c_str());
	String^ deviceId = gcnew String(id.c_str());
	
	X509Certificate2^ certificate = nullptr;
	try
	{
		certificate = IoTHubServer::global().loadCertificate(id);
		if (certificate == nullptr)
			return;

		auto securityProvider = gcnew SecurityProviderX509Certificate(certificate, nullptr);
		
		auto provisioningClient = ProvisioningDeviceClient::Create(serviceUri.empty() ? gcnew String("global.azure-devices-provisioning.net") : gcnew String(serviceUri.c_str()),
			idScope, 
			securityProvider, 
			provisioningTransport());

		IoTHubServer::global().logMessage((boost::format("registerX509EnrollmentGroupDevice : start registering device %1%") % id.c_str()).str());
		ProvisioningCallback^ provisioningCallback = gcnew ProvisioningCallback(deviceId, provisioningClient, certificate);
		provisioningCallback->addDeviceTask() = provisioningClient->RegisterAsync(IoTHubServer::global().cancellationTokenSource()->Token);
		provisioningCallback->addDeviceTask()->ContinueWith(gcnew Action<Task<DeviceRegistrationResult^>^>(provisioningCallback, &ProvisioningCallback::addDeviceCallback),
			IoTHubServer::global().cancellationTokenSource()->Token,
			TaskContinuationOptions::None,
			TaskScheduler::Default);
	}
	catch (Exception^ ex)
	{
		IoTHubServer::global().logMessage((boost::format("registerX509EnrollmentGroupDevice: exception on registring device %1% -> %2%")
			% id
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
		return;
	}
}

///class ProvisioningCallback
ProvisioningCallback::ProvisioningCallback(System::String^ registrationId, Microsoft::Azure::Devices::Provisioning::Client::ProvisioningDeviceClient^ provisioningDeviceClient,
	System::String^ symmetricKey)
	: m_registrationId(registrationId)
	, m_provisioningDeviceClient(provisioningDeviceClient)
	, m_symmetricKey(symmetricKey)
{
}

ProvisioningCallback::ProvisioningCallback(System::String^ registrationId, Microsoft::Azure::Devices::Provisioning::Client::ProvisioningDeviceClient^ provisioningDeviceClient, 
	X509Certificate2^ certificate)
	: m_registrationId(registrationId)
	, m_provisioningDeviceClient(provisioningDeviceClient)
	, m_certificate(certificate)
{
}

Void ProvisioningCallback::addDeviceCallback(Task<DeviceRegistrationResult^>^ addDeviceTask)
{
	if (addDeviceTask->IsCanceled)
		return;

	if (addDeviceTask->IsFaulted)
	{
		String^ error = gcnew String("");
		for each(auto e in addDeviceTask->Exception->InnerExceptions)
		{
			error += e->Message;
			if (e->InnerException != nullptr) error += e->InnerException->Message;
		}

		IoTHubServer::global().logMessage((boost::format("ProvisioningCallback : register device %1% faulted %2%")
			% msclr::interop::marshal_as<std::string>(m_registrationId->ToString())
			% msclr::interop::marshal_as<std::string>(error)).str());

		Task::Delay(1000)->ContinueWith(gcnew Action<Task^>(this, &ProvisioningCallback::faultedAddDeviceCallback),
			IoTHubServer::global().cancellationTokenSource()->Token,
			TaskContinuationOptions::None,
			TaskScheduler::Default);
		return;
	}	

	// DeviceRegistrationResult : Le résultat d'une opération d'enregistrement.
	DeviceRegistrationResult^ deviceRegistrationResult = addDeviceTask->Result;
	// DRS a renvoyé avec succès un ID d'appareil et une chaîne de connexion à l'appareil
	// Assigned-3, Assigning-2, Disabled-5, Failed-4, Unassigned-1
	if (deviceRegistrationResult->Status != ProvisioningRegistrationStatusType::Assigned)
	{
		IoTHubServer::global().logMessage((boost::format("ProvisioningCallback : device %1% not assigned<%2%>")
			% msclr::interop::marshal_as<std::string>(m_registrationId->ToString())
			% msclr::interop::marshal_as<std::string>(deviceRegistrationResult->Status.ToString())).str());

		Task::Delay(1000)->ContinueWith(gcnew Action<Task^>(this, &ProvisioningCallback::faultedAddDeviceCallback),
			IoTHubServer::global().cancellationTokenSource()->Token,
			TaskContinuationOptions::None,
			TaskScheduler::Default);
		return;
	}

	IoTHubServer::global().logMessage((boost::format("ProvisioningCallback : device %1% registered to <%2%>") 
		% msclr::interop::marshal_as<std::string>(deviceRegistrationResult->DeviceId->ToString())
		% msclr::interop::marshal_as<std::string>(deviceRegistrationResult->AssignedHub->ToString())).str());
	
	if (IoTHubServer::global().x509())
	{
		auto auth = gcnew DeviceAuthenticationWithX509Certificate(deviceRegistrationResult->DeviceId, m_certificate, nullptr);
		IoTHubServer::global().createFromX509Certificate(
			msclr::interop::marshal_as<std::string>(deviceRegistrationResult->AssignedHub->ToString()),
			msclr::interop::marshal_as<std::string>(deviceRegistrationResult->DeviceId->ToString()),
			auth);
	}
	else
	{
		IoTHubServer::global().createFromSymmetricKey(
			msclr::interop::marshal_as<std::string>(deviceRegistrationResult->AssignedHub->ToString()),
			msclr::interop::marshal_as<std::string>(deviceRegistrationResult->DeviceId->ToString()), 
			msclr::interop::marshal_as<std::string>(m_symmetricKey->ToString()));
	}
}

void ProvisioningCallback::faultedAddDeviceCallback(Task^ addtDeviceTask)
{
	IoTHubServer::global().logMessage((boost::format("ProvisioningCallback : retry register device %1%") % msclr::interop::marshal_as<std::string>(m_registrationId->ToString())).str());
	// Creates a continuation that runs asynchronously when the target Task completes.
	m_addDeviceTask = m_provisioningDeviceClient->RegisterAsync(IoTHubServer::global().cancellationTokenSource()->Token);
	m_addDeviceTask->ContinueWith(gcnew Action<Task<DeviceRegistrationResult^>^>(this, &ProvisioningCallback::addDeviceCallback),
		IoTHubServer::global().cancellationTokenSource()->Token,
		TaskContinuationOptions::None,
		TaskScheduler::Default);
}
}}