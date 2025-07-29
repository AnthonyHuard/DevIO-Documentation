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

#pragma warning(disable: 4275 4945 4947)

#include "Equipment.h"
#include "IoTHubServer.h"
#include "EventWriteVar.h"
#include "DeviceProvisioningClient.h"

namespace DevIO { namespace IoTHubServer {
Equipment::Equipment(const std::string& n, OPCINFOVAR& infoVar)
	: m_name(n)
	, m_parameters((PSZ)infoVar.aucEquipmentParameters)
	, m_address((PSZ)infoVar.aucEquipmentAddress)
	, m_noRegistration(true)
{
}

void Equipment::addData(const std::string& dataName, OPCINFOVAR& sInfoVar, ULONG ulIndice, bool ignore)
{
	Data::Ptr& d = m_dataList[dataName];
	if (d.get() == 0)
	{
		d.reset(new Data(sInfoVar, ulIndice, ignore));
		IoTHubServer::global().registerData(d);
		d->setEquipment(shared_from_this());
		if (m_noRegistration && !dataName.empty() && dataName[0] != '_') m_noRegistration = false;
	}
	else
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("addData : data %1% already exists")
			% dataName).str());
	}
}

void Equipment::removeData(const std::string& dataName, OPCINFOVAR& sInfoVar)
{
	IoTHubServer::global().logMessage((boost::format("removeData : remove data %1% from equipment %2%")
		% dataName
		% m_name).str());

	DataList::iterator ii = m_dataList.find(dataName);
	if (ii == m_dataList.end())
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("removeData : data %1% not found")
			% dataName).str());
		return;
	}

	Data::Ptr& d = m_dataList[dataName];
	IoTHubServer::global().unRegisterData(d);
	m_dataList.erase(dataName);
}

void Equipment::registerData()
{
	for (DataList::iterator ii = m_dataList.begin(); ii != m_dataList.end(); ++ii)
	{
		ii->second->registerData();
	}
}

void Equipment::dataIgnoredRW(const std::string& model)
{
}

void Equipment::writeBloc(EventQueue delayedPublish)
{
	ScopedLock sl(m_delayedWriteMutex, __FILE__, __FUNCTION__, __LINE__);
	// Nombre maximal d'éléments que le conteneur de liste peut contenir
	if (m_delayedPublish.size() >= m_delayedPublish.max_size())
		m_delayedPublish.clear();

	m_delayedPublish.splice(m_delayedPublish.end(), delayedPublish);
}

void Equipment::writeData(json_spirit::mArray& dataArray, const std::string& blocName, bool writeState, bool noUpdate)
{
	for (auto entry : dataArray)
	{
		if (entry.type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObject = entry.get_obj();
			// get dataName & dataValue
			json_spirit::mObject::iterator it = dataObject.begin();
			std::string dataName, dataValue;
			for (auto it : dataObject)
			{
				if ((it.second.type() == json_spirit::Value_type::str_type) && it.first == "dataName")
					dataName = it.second.get_str();
				else if (it.first == "dataValue")
				{
					if (it.second.type() == json_spirit::str_type)
						dataValue = it.second.get_str();
					else
						dataValue = json_spirit::write_string(it.second);
				}
			}

			DataList::iterator ii = m_dataList.find(dataName);
			if (ii != m_dataList.end())
				ii->second->dataWrite(dataValue, noUpdate);
		}
	}

	if (writeState)
	{
		std::string dataName = blocName + ":" /* "REMOTE" */ "_State";
	
		DataList::iterator ii = m_dataList.find(dataName);
		if (ii != m_dataList.end())
			ii->second->dataWrite("1", noUpdate);
	}
}

void Equipment::discoverData(json_spirit::mObject& discoverObject)
{
	std::map<std::string, json_spirit::mArray> discoverdata;
	for (DataList::iterator ii = m_dataList.begin(); ii != m_dataList.end(); ++ii)
	{
		ii->second->writeDiscoverArray(discoverdata);
	}

	for (std::map<std::string, json_spirit::mArray>::iterator it = discoverdata.begin(); it != discoverdata.end(); it++)
	{
		discoverObject[it->first] = it->second;
	}
}

void Equipment::registerX509DPSEquipment(const std::string& id_scop, const std::string serviceUri, const std::string& id)
{
	std::string device = (id.find("$") == std::string::npos) ? id : m_name;
	String^ deviceName = gcnew String(device.c_str());

	if (IoTHubServer::global().ignoredEquipments().count(m_name) != 0)
		return;

	if (IoTHubServer::global().deviceClientMap()->ContainsKey(deviceName))
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("registerX509DPSEquipment : device %1% already registered")
			% device).str());
		return;
	}

	try
	{
		DeviceProvisioningClient::registerX509EnrollmentGroupDevice(id_scop, serviceUri, device);
	}
	catch (Exception^ ex)
	{
		IoTHubServer::global().logMessage((boost::format("registerX509DPSEquipment : exception on registring device %1% -> %2%") 
			% device
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
		return;
	}
}

void Equipment::registerDPSEquipment(const std::string& id_scop, const std::string serviceUri, const std::string& sharedAccessKey, const std::string& id)
{
	std::string device = (id.find("$") == std::string::npos) ? id: m_name;
	String^ deviceName = gcnew String(device.c_str());

	if (IoTHubServer::global().ignoredEquipments().count(m_name) != 0)
		return;

	if (IoTHubServer::global().deviceClientMap()->ContainsKey(deviceName))
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("registerDPSEquipment : device %1% already registered")
			% device).str());
		return;
	}

	try
	{
		DeviceProvisioningClient::registerEnrollmentGroupDevice(id_scop, serviceUri, sharedAccessKey, device);
	}
	catch (Exception^ ex)
	{
		IoTHubServer::global().logMessage((boost::format("registerDPSEquipment : exception on registring device %1% -> %2%") 
			% device
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
		return;
	}
}

void Equipment::registerEquipment()
{
	m_registerModel = IoTHubServer::global().selectModel("registerEqt", m_name, m_parameters);
	m_unregisterModel = IoTHubServer::global().selectModel("unregisterEqt", m_name, m_parameters);
	m_dataModel = IoTHubServer::global().selectModel("data", m_name, m_parameters);
}

void Equipment::sendRegisterMessage()
{
	if (m_registerModel.get() == nullptr)
		return;

	if (IoTHubServer::global().ignoredEquipments().count(m_name) != 0)
		return;

	Event::Ptr evnt(new EventWriteVar(m_registerModel, shared_from_this()));
	if (!IoTHubServer::global().queueDelayedPublish(evnt))
		delayedPublish(evnt);
}

void Equipment::unregisterEquipment()
{
	if (m_unregisterModel.get() == nullptr)
		return;

	if (IoTHubServer::global().ignoredEquipments().count(m_name) != 0)
		return;

	Event::Ptr evnt(new EventWriteVar(m_unregisterModel, shared_from_this()));
	if (!IoTHubServer::global().queueDelayedPublish(evnt))
		delayedPublish(evnt);
}

void Equipment::delayedPublish(Event::Ptr evnt)
{
	ScopedLock sl(m_delayedWriteMutex, __FILE__, __FUNCTION__, __LINE__);
	// Nombre maximal d'éléments que le conteneur de liste peut contenir
	if (m_delayedPublish.size() >= m_delayedPublish.max_size())
		m_delayedPublish.clear();
	
	m_delayedPublish.push_back(evnt);
}

void Equipment::executeDelayedPublish(EventQueue& delayedPublish, bool sync)
{
	ScopedLock sl(m_delayedWriteMutex, __FILE__, __FUNCTION__, __LINE__);

	if (m_delayedPublish.size() < IoTHubServer::global().maxValuesPerMessage())
		delayedPublish.swap(m_delayedPublish);
	else
	{
		EventQueue::iterator ii = m_delayedPublish.begin();
		std::advance(ii, IoTHubServer::global().maxValuesPerMessage());
		delayedPublish.splice(delayedPublish.end(), m_delayedPublish, m_delayedPublish.begin(), ii);
	}
}
void Equipment::registerEquipment(const std::string& hostName, const std::string& id)
{
	std::string device = (id.find("$") == std::string::npos) ? id : m_name;
	if (device.empty())
		return;

	if (IoTHubServer::global().ignoredEquipments().count(m_name) != 0)
		return;

	String^ deviceName = gcnew String(device.c_str());
	if (IoTHubServer::global().deviceClientMap()->ContainsKey(deviceName))
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("registerEquipment : device %1% already registered")
			% device).str());
		return;
	}

	RegistryManager^ registryManager;
	try
	{
		if (registryManager == nullptr)
		{
			std::string connectionString = "HostName=" + hostName + ";SharedAccessKeyName=" + IoTHubServer::global().sharedAccessName() + ";SharedAccessKey=" + IoTHubServer::global().sharedAccessKey();
			registryManager = RegistryManager::CreateFromConnectionString(gcnew String(connectionString.c_str()));
		}		
	}
	catch (AggregateException^ ex)
	{
		String^ error = gcnew String("");
		for each(auto e in ex->InnerExceptions)
		{
			error += e->Message;
			if (e->InnerException != nullptr)
				error += e->InnerException->Message;
		}
		IoTHubServer::global().logMessage((boost::format("registerEquipment : exception on retrieving the registry manager %1%  %2%") 
			% device
			% msclr::interop::marshal_as<std::string>(error)).str());
		return;
	}
	catch (Exception^ ex)
	{
		IoTHubServer::global().logMessage((boost::format("registerEquipment : exception on retrieving the registry manager %1%  %2%") 
			% hostName 
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
		return;
	}

	if (registryManager == nullptr)
		return;

	// Creates a continuation that runs asynchronously when the target Task completes.
	IoTHubServer::global().logMessage((boost::format("registerEquipment : start registering device %1%") % device.c_str()).str());
	EquipmentCallback^ equipmentCallback = gcnew EquipmentCallback(deviceName, gcnew String(hostName.c_str()), registryManager);
	equipmentCallback->getDeviceTask() = registryManager->GetDeviceAsync(deviceName, IoTHubServer::global().cancellationTokenSource()->Token);
	equipmentCallback->getDeviceTask()->ContinueWith(gcnew Action<Task<Device^>^>(equipmentCallback, &EquipmentCallback::getDeviceCallback),
		IoTHubServer::global().cancellationTokenSource()->Token,
		TaskContinuationOptions::None,
		TaskScheduler::Default);
	return;
}

///class EquipmentCallback
EquipmentCallback::EquipmentCallback(String^ deviceName, String^ hostName, RegistryManager^ registryManager)
	: m_deviceName(deviceName)
	, m_hostName(hostName)
	, m_registryManager(registryManager)
{

}

Void EquipmentCallback::getDeviceCallback(Task<Device^>^ getDeviceTask)
{
	if (getDeviceTask->IsFaulted)
	{
		String^ error = gcnew String("");
		for each(auto e in getDeviceTask->Exception->InnerExceptions)
		{
			error += e->Message;
			if (e->InnerException != nullptr) error += e->InnerException->Message;
		}

		IoTHubServer::global().logMessage((boost::format("registerEquipment : register device %1% faulted %2%") 
			% msclr::interop::marshal_as<std::string>(m_deviceName->ToString())
			% msclr::interop::marshal_as<std::string>(error)).str());
		
		Task::Delay(1000)->ContinueWith(gcnew Action<Task^>(this, &EquipmentCallback::faultedGetDeviceCallback),
			IoTHubServer::global().cancellationTokenSource()->Token,
			TaskContinuationOptions::None,
			TaskScheduler::Default);
		return;
	}

	if (getDeviceTask->IsCanceled)
		return;

	Device^ device = getDeviceTask->Result;	
	if (device != nullptr)
	{
		IoTHubServer::global().logMessage((boost::format("registerEquipment : device %1% already registered") % msclr::interop::marshal_as<std::string>(m_deviceName->ToString())).str());
		if (IoTHubServer::global().x509())
		{
			X509Certificate2^ certificate = IoTHubServer::global().loadCertificate(msclr::interop::marshal_as<std::string>(device->Id->ToString()));
			if (certificate == nullptr)
				return;

			auto auth = gcnew DeviceAuthenticationWithX509Certificate(device->Id, certificate, nullptr);
			IoTHubServer::global().createFromX509Certificate(
				msclr::interop::marshal_as<std::string>(m_hostName->ToString()),
				msclr::interop::marshal_as<std::string>(device->Id->ToString()),
				auth);
		}
		else
		{
			IoTHubServer::global().createFromSymmetricKey(
				msclr::interop::marshal_as<std::string>(m_hostName->ToString()),
				msclr::interop::marshal_as<std::string>(device->Id->ToString()),
				msclr::interop::marshal_as<std::string>(device->Authentication->SymmetricKey->PrimaryKey));
		}
		return;
	}

	try
	{
		if (device == nullptr && m_registryManager != nullptr)
		{
			device = gcnew Device(m_deviceName);
			device->Authentication = gcnew AuthenticationMechanism();
			device->Authentication->SymmetricKey->PrimaryKey = CryptoKeyGenerator::GenerateKey(32);
			device->Authentication->SymmetricKey->SecondaryKey = CryptoKeyGenerator::GenerateKey(32);
			
			IoTHubServer::global().logMessage((boost::format("registerEquipment : register device %1%") % msclr::interop::marshal_as<std::string>(m_deviceName->ToString())).str());
			// Creates a continuation that runs asynchronously when the target Task completes.
			m_addDeviceTask = m_registryManager->AddDeviceAsync(device, IoTHubServer::global().cancellationTokenSource()->Token);
			m_addDeviceTask->ContinueWith(gcnew Action<Task<Device^>^>(this, &EquipmentCallback::addDeviceCallback),
				IoTHubServer::global().cancellationTokenSource()->Token,
				TaskContinuationOptions::None,
				TaskScheduler::Default);

		}
		else if (device == nullptr)
		{
			IoTHubServer::global().logMessage((boost::format("registerEquipment : device %1% not registered") % msclr::interop::marshal_as<std::string>(m_deviceName->ToString())).str());
			return;
		}
	}
	catch (AggregateException^ ex)
	{
		String^ error = gcnew String("");
		for each (auto e in ex->InnerExceptions)
		{
			error += e->Message;
			if (e->InnerException != nullptr)
				error += e->InnerException->Message;
		}

		IoTHubServer::global().logMessage((boost::format("registerEquipment : exception on registring device %1%  %2%")
			% msclr::interop::marshal_as<std::string>(m_deviceName->ToString())
			% msclr::interop::marshal_as<std::string>(error)).str());
		return;
	}
	catch (Exception^ ex)
	{
		IoTHubServer::global().logMessage((boost::format("registerEquipment : exception on registring device %1%  %2%")
			% msclr::interop::marshal_as<std::string>(m_deviceName->ToString())
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
		return;
	}	
}

Void EquipmentCallback::addDeviceCallback(Task<Device^>^ addDeviceTask)
{
	if (addDeviceTask->IsFaulted)
	{
		String^ error = gcnew String("");
		for each(auto e in addDeviceTask->Exception->InnerExceptions)
		{
			error += e->Message;
			if (e->InnerException != nullptr) error += e->InnerException->Message;
		}

		IoTHubServer::global().logMessage((boost::format("registerEquipment : register device %1% faulted %2%")
			% msclr::interop::marshal_as<std::string>(m_deviceName->ToString())
			% msclr::interop::marshal_as<std::string>(error)).str());

		Task::Delay(1000)->ContinueWith(gcnew Action<Task^>(this, &EquipmentCallback::faultedAddDeviceCallback),
			IoTHubServer::global().cancellationTokenSource()->Token,
			TaskContinuationOptions::None,
			TaskScheduler::Default);
		return;
	}

	if (addDeviceTask->IsCanceled)
		return;

	Device^ device = addDeviceTask->Result;
	if (IoTHubServer::global().x509())
	{
		X509Certificate2^ certificate = IoTHubServer::global().loadCertificate(msclr::interop::marshal_as<std::string>(device->Id->ToString()));
		if (certificate == nullptr)
			return;

		auto auth = gcnew DeviceAuthenticationWithX509Certificate(device->Id, certificate, nullptr);
		IoTHubServer::global().createFromX509Certificate(
			msclr::interop::marshal_as<std::string>(m_hostName->ToString()),
			msclr::interop::marshal_as<std::string>(device->Id->ToString()),
			auth);
	}
	else
	{
		IoTHubServer::global().createFromSymmetricKey(
			msclr::interop::marshal_as<std::string>(m_hostName->ToString()),
			msclr::interop::marshal_as<std::string>(device->Id->ToString()),
			msclr::interop::marshal_as<std::string>(device->Authentication->SymmetricKey->PrimaryKey));
	}
}

void EquipmentCallback::faultedGetDeviceCallback(Task^ getDeviceTask)
{
	IoTHubServer::global().logMessage((boost::format("registerEquipment : retry get device %1%") % msclr::interop::marshal_as<std::string>(m_deviceName->ToString())).str());
	m_getDeviceTask = m_registryManager->GetDeviceAsync(m_deviceName, IoTHubServer::global().cancellationTokenSource()->Token);
	m_getDeviceTask->ContinueWith(gcnew Action<Task<Device^>^>(this, &EquipmentCallback::getDeviceCallback),
		IoTHubServer::global().cancellationTokenSource()->Token,
		TaskContinuationOptions::None,
		TaskScheduler::Default);
}

void EquipmentCallback::faultedAddDeviceCallback(Task^ addtDeviceTask)
{
	Device^ device = gcnew Device(m_deviceName);
	device->Authentication = gcnew AuthenticationMechanism();
	device->Authentication->SymmetricKey->PrimaryKey = CryptoKeyGenerator::GenerateKey(32);
	device->Authentication->SymmetricKey->SecondaryKey = CryptoKeyGenerator::GenerateKey(32);

	IoTHubServer::global().logMessage((boost::format("registerEquipment : retry register device %1%") % msclr::interop::marshal_as<std::string>(m_deviceName->ToString())).str());
	// Creates a continuation that runs asynchronously when the target Task completes.
	m_addDeviceTask = m_registryManager->AddDeviceAsync(device, IoTHubServer::global().cancellationTokenSource()->Token);
	m_addDeviceTask->ContinueWith(gcnew Action<Task<Device^>^>(this, &EquipmentCallback::addDeviceCallback),
		IoTHubServer::global().cancellationTokenSource()->Token,
		TaskContinuationOptions::None,
		TaskScheduler::Default);
}
}}

