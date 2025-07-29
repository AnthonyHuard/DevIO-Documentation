//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "IoTHubCallback.h"

namespace DevIO { namespace IoTHubServer {

///class IoTHubCallback
IoTHubCallback::IoTHubCallback(String^ deviceId, IAuthenticationMethod^ authenticationMethod, 
	String^ hostName, double interval, bool autoReset, bool subscribeToReceive)
	: m_deviceId(deviceId)
	, m_connected(false)
	, m_authenticationMethod(authenticationMethod)
	, m_hostName(hostName)
	, m_interval(interval)
	, m_autoReset(autoReset)
	, m_subscribeToReceive(subscribeToReceive)
	, m_reconnectCounter(0)
	, m_maxRetry(0)
{
	if (m_interval != 0)
	{
		m_timerReconnect = gcnew Timer(m_interval * 1000);
		m_timerReconnect->BeginInit();
		m_timerReconnect->Elapsed += gcnew ElapsedEventHandler(this, &IoTHubCallback::reconnectionCallback);
		m_timerReconnect->AutoReset = m_autoReset;
		m_timerReconnect->EndInit();
	}
}

IoTHubCallback::~IoTHubCallback()
{
}

void IoTHubCallback::deleted()
{
	// Dispose() is called by using the delete.
	// Dispose the client.
	if (m_deviceClient != nullptr)
	{
		delete m_deviceClient;
		m_deviceClient = nullptr;
	}

	// Dispose the reconnect timer.
	if (m_timerReconnect != nullptr)
	{
		delete m_timerReconnect;
		m_timerReconnect = nullptr;
	}
}

void IoTHubCallback::createDevice(std::string connectionString, bool registerDevices)
{
	String^ connection_string = gcnew String(connectionString.c_str());
	m_transportType = TransportType::Http1;
	IoTHubServer::global().transportType(IoTHubServer::global().protocol(), m_transportType);

	// The options that allow configuration of the module client instance during initialization.
	ClientOptions^ clientOption;

	if (registerDevices)
		m_deviceClient = DeviceClient::CreateFromConnectionString(connection_string, m_deviceId, m_transportType, clientOption);
	else
		m_deviceClient = DeviceClient::CreateFromConnectionString(connection_string, m_transportType, clientOption);
}

void IoTHubCallback::createDevice()
{
	TransportType transport_Type = TransportType::Http1;
	IoTHubServer::global().transportType(IoTHubServer::global().protocol(), transport_Type);

	// The options that allow configuration of the module client instance during initialization.
	ClientOptions^ clientOption;
	m_deviceClient = DeviceClient::Create(m_hostName, m_authenticationMethod, transport_Type, clientOption);
}

void IoTHubCallback::connectionStatusCallback(ConnectionStatus status, ConnectionStatusChangeReason reason)
{
	try
	{
		// status : Connected, Disabled, Disconnected, Disconnected_Retrying.
		// reason : Bad_Credential	Client_Close, Communication_Error, Connection_Ok, Device_Disabled, Expired_SAS_Token, No_Network, Retry_Expired.
		// Communication_Error : can be returned with either a connection status of Disconnected_Retrying or Disconnected.
		IoTHubServer::global().logMessage((boost::format("connectionStatusCallback : connection status of %1% changed to %2% {%3%}")
			% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())
			% msclr::interop::marshal_as<std::string>(status.ToString())
			% msclr::interop::marshal_as<std::string>(reason.ToString())).str());

		if (status == ConnectionStatus::Connected)
		{
			if (!m_connected)
			{
				IoTHubServer::global().connectedCounter(true);
				m_connected = true;
			}

			if (m_timerReconnect != nullptr && m_timerReconnect->Enabled)
			{
				m_timerReconnect->Stop();
				m_reconnectCounter = 0;
				m_maxRetry = 0;
			}	
		}	
		else
		{
			if (m_connected)
			{
				IoTHubServer::global().connectedCounter(false);
				m_connected = false;
			}

			if (IoTHubServer::global().maxRetry() != 0)
			{
				if (m_maxRetry >= IoTHubServer::global().maxRetry())
				{
					m_maxRetry = 0;
					IoTHubServer::global().removeDevice(msclr::interop::marshal_as<std::string>(m_deviceId->ToString()), true);
					return;
				}
				else
					m_maxRetry++;
			}

			if (m_timerReconnect != nullptr && !m_timerReconnect->Enabled && !IoTHubServer::global().serverStopped())
				m_timerReconnect->Start();
		}
	}
	catch (Exception^ ) {}
}

void IoTHubCallback::reconnectionCallback(Object^ o, ElapsedEventArgs^ e)
{
	if (m_connected)
		return;

	if (m_deviceClient == nullptr || m_timerReconnect == nullptr || IoTHubServer::global().serverStopped())
		return;

	// Dispose then Re-initialize the client.
	if (m_deviceClient != nullptr)
	{
		delete m_deviceClient;
		m_deviceClient = nullptr;
	}

	createDevice();
	// Register callback to be called when a connection status is changed
	m_deviceClient->SetConnectionStatusChangesHandler(gcnew ConnectionStatusChangesHandler(this, &IoTHubCallback::connectionStatusCallback));

	if (m_reconnectCounter >= ULONG_MAX)
		m_reconnectCounter = 0;

	m_reconnectCounter++;
	std::ostringstream oss;
	oss << m_reconnectCounter;
	IoTHubServer::global().logMessage((boost::format("reconnectionCallback : open connection for device %1% {%2%}")
		% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())
		% oss.str()).str());

	// Open device client
	m_currentOpenTask = m_deviceClient->OpenAsync(IoTHubServer::global().cancellationTokenSource()->Token);
	m_currentOpenTask->ContinueWith(gcnew Action<Task^>(this, &IoTHubCallback::openCallback),
		IoTHubServer::global().cancellationTokenSource()->Token,
		TaskContinuationOptions::None,
		TaskScheduler::Default);
}

Void IoTHubCallback::openCallback(Task^ openTask)
{
	IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("openCallback : start processing openCallback for %1%")
		% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
	// Forces immediate garbage collection on all generations
	// GC::Collect();

	// !m_connected : the reconnection timer started
	if (m_deviceClient == nullptr || !m_connected) 
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("openCallback : end processing openCallback for %1% -> Not Connected")
			% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
		return;
	}

	if (openTask->IsFaulted)
	{
		Task::Delay(1000)->ContinueWith(gcnew Action<Task^>(this, &IoTHubCallback::faultedOpenCallback), 
			IoTHubServer::global().cancellationTokenSource()->Token, 
			TaskContinuationOptions::None, 
			TaskScheduler::Default);
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("openCallback : end processing openCallback for %1% -> Faulted")
			% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
		return;
	}

	if (openTask->IsCanceled)
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("openCallback : end processing openCallback for %1% -> Canceled")
			% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
		return;
	}
	
	IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("openCallback : end processing openCallback for %1% -> Success")
		% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
	// ReceiveAsync (only if CloudToDevice script is defined in configuration file!!).
	if (IoTHubServer::global().scriptMessage().luaScript.empty())
		return;

	if (m_transportType != TransportType::Http1 && m_subscribeToReceive)
		return;

	m_currentReceiveTask = m_deviceClient->ReceiveAsync(IoTHubServer::global().cancellationTokenSource()->Token);
	m_currentReceiveTask->ContinueWith(gcnew Action<Task<Message^>^>(this, &IoTHubCallback::receiveCallback),
		IoTHubServer::global().cancellationTokenSource()->Token, 
		TaskContinuationOptions::None, 
		TaskScheduler::Default);
}

Void IoTHubCallback::faultedOpenCallback(Task^ openTask)
{
	if (m_deviceClient == nullptr)
		return;

	m_currentOpenTask = m_deviceClient->OpenAsync(IoTHubServer::global().cancellationTokenSource()->Token);
	m_currentOpenTask->ContinueWith(gcnew Action<Task^>(this, &IoTHubCallback::openCallback), 
		IoTHubServer::global().cancellationTokenSource()->Token, 
		TaskContinuationOptions::None, 
		TaskScheduler::Default);
}

Void IoTHubCallback::receiveCallback(Task<Message^>^ receiveMessage)
{
	IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("receiveCallback : start processing receiveCallback for %1%")
		% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
	// Forces immediate garbage collection on all generations
	// GC::Collect();

	// !m_connected : the reconnection timer started
	if (m_deviceClient == nullptr || !m_connected)
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("receiveCallback : end processing receiveCallback for %1% -> Not Connected")
			% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
		return;
	}	

	if (receiveMessage->IsFaulted)
	{
		Task::Delay(1000)->ContinueWith(gcnew Action<Task^>(this, &IoTHubCallback::faultedReceiveCallback), 
			IoTHubServer::global().cancellationTokenSource()->Token, 
			TaskContinuationOptions::None, 
			TaskScheduler::Default);
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("receiveCallback : end processing receiveCallback for %1% -> Faulted")
			% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
		return;
	}

	if (receiveMessage->IsCanceled)
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("receiveCallback : end processing receiveCallback for %1% -> Canceled")
			% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
		return;
	}
		
	if (receiveMessage->Result == nullptr)
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("receiveCallback : end processing receiveCallback for %1% -> No Data Received")
			% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
		// ReceiveAsync
		m_currentReceiveTask = m_deviceClient->ReceiveAsync(IoTHubServer::global().cancellationTokenSource()->Token);
		m_currentReceiveTask->ContinueWith(gcnew Action<Task<Message^>^>(this, &IoTHubCallback::receiveCallback), 
			IoTHubServer::global().cancellationTokenSource()->Token, 
			TaskContinuationOptions::None, 
			TaskScheduler::Default);
		return;
	}
	
	String^ messageData = Encoding::ASCII->GetString(receiveMessage->Result->GetBytes());
	if (messageData != nullptr)
	{
		std::string data = msclr::interop::marshal_as<std::string>(messageData);
		IoTHubServer::global().receivedMessage(data, msclr::interop::marshal_as<std::string>(m_deviceId->ToString()));

		// after handling a received message, CompleteAsync(Message) should be called.
		// deletes a received message from the device queue.
		auto task = m_deviceClient->CompleteAsync(receiveMessage->Result, IoTHubServer::global().cancellationTokenSource()->Token)->ConfigureAwait(false);
		task.GetAwaiter().GetResult();
	}

	IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("receiveCallback : end processing receiveCallback for %1% -> Data Received")
		% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
	// ReceiveAsync
	m_currentReceiveTask = m_deviceClient->ReceiveAsync(IoTHubServer::global().cancellationTokenSource()->Token);
	m_currentReceiveTask->ContinueWith(gcnew Action<Task<Message^>^>(this, &IoTHubCallback::receiveCallback), 
		IoTHubServer::global().cancellationTokenSource()->Token, 
		TaskContinuationOptions::None, 
		TaskScheduler::Default);
}

void IoTHubCallback::faultedReceiveCallback(Task^ receiveTask)
{
	if (m_deviceClient == nullptr)
		return;

	m_currentReceiveTask = m_deviceClient->ReceiveAsync(IoTHubServer::global().cancellationTokenSource()->Token);
	m_currentReceiveTask->ContinueWith(gcnew Action<Task<Message^>^>(this, &IoTHubCallback::receiveCallback), 
		IoTHubServer::global().cancellationTokenSource()->Token, 
		TaskContinuationOptions::None, 
		TaskScheduler::Default);
}

void IoTHubCallback::closeDevice()
{
	if (m_timerReconnect != nullptr && m_timerReconnect->Enabled)
	{
		m_timerReconnect->Stop();
		m_reconnectCounter = 0;
		IoTHubServer::global().logMessage((boost::format("closeDevice : stop reconnection timer for device %1%")
			% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());
	}

	if (m_deviceClient != nullptr && m_connected)
	{
		IoTHubServer::global().logMessage((boost::format("closeDevice : close connection for device %1%")
			% msclr::interop::marshal_as<std::string>(m_deviceId->ToString())).str());

		auto closeTask = m_deviceClient->CloseAsync();
		closeTask->ContinueWith(gcnew Action<Task^>(this, &IoTHubCallback::closeCallback));
	}
}

Void IoTHubCallback::closeCallback(Task^ closeTask)
{
}

Task^ IoTHubCallback::receiveMessageCallback(Message^ m, Object^ o)
{
	IoTHubCallback ^ ioTHubCallback = (IoTHubCallback^)o;
	String^ messageData = Encoding::ASCII->GetString(m->GetBytes());
	if (messageData != nullptr)
	{
		std::string data = msclr::interop::marshal_as<std::string>(messageData);
		IoTHubServer::global().receivedMessage(data, msclr::interop::marshal_as<std::string>(ioTHubCallback->deviceId()->ToString()));

		// after handling a received message, CompleteAsync(Message) should be called.
		// deletes a received message from the device queue.
		auto task = ioTHubCallback->deviceClient()->CompleteAsync(m, IoTHubServer::global().cancellationTokenSource()->Token)->ConfigureAwait(false);
		task.GetAwaiter().GetResult();
	}

	return Task::CompletedTask;
}
}}