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

#ifndef _mopcs_IoTHubCallback_h
#define _mopcs_IoTHubCallback_h

#include "IotHubServer.h"
#include <gcroot.h>

using namespace System;
using namespace System::Text;
using namespace System::Timers;
using namespace Microsoft::Azure::Devices::Client;
namespace DevIO { namespace IoTHubServer {

	ref class IoTHubCallback
	{
		public:
			IoTHubCallback(String^ deviceId, IAuthenticationMethod^ authenticationMethod, 
				String^ hostName, double interval, bool autoReset, bool subscribeToReceive);
			~IoTHubCallback();

			void connectionStatusCallback(ConnectionStatus status, ConnectionStatusChangeReason reason);
			void openCallback(Task^ openTask);
			void closeDevice();
			void createDevice();
			void createDevice(std::string connectionString, bool registerDevices);
			void deleted();
			bool connected() { return m_connected; }
			static Task^ receiveMessageCallback(Message^ m, Object^ o);

			DeviceClient^% deviceClient() { return m_deviceClient; }
			Task^% currentOpenTask() { return m_currentOpenTask; }
			IAuthenticationMethod^ authenticationMethod() { return m_authenticationMethod; }
			String^ hostName() { return m_hostName; }
			String^ deviceId() { return m_deviceId; }

		private:
			void reconnectionCallback(Object^ o, System::Timers::ElapsedEventArgs^ e);
			void receiveCallback(Task<Message^>^ receiveTask);
			void faultedReceiveCallback(Task^ receiveTask);
			void faultedOpenCallback(Task^ openTask);
			void closeCallback(Task^ closeTask);

			bool m_connected;
			bool m_autoReset;
			bool m_subscribeToReceive;
			double m_interval;
			ULONG m_reconnectCounter;
			ULONG m_maxRetry;
			String^ m_deviceId;
			String^ m_hostName;
			DeviceClient^ m_deviceClient;
			IAuthenticationMethod^ m_authenticationMethod;
			Timer^ m_timerReconnect;
			Task<Message^>^ m_currentReceiveTask;
			Task^ m_currentOpenTask;
			TransportType m_transportType;
	};
}}

#endif // _mopcs_IoTHubCallback_h

