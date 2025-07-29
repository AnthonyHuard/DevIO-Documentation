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

#ifndef _mopcs_DeviceProvisioningClient_h_
#define _mopcs_DeviceProvisioningClient_h_

#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <set>
#include <list>
#include <vector>
#include <memory>

#include <gcroot.h>
#include <msclr\marshal_cppstd.h>

//BOOST
#include <boost/property_tree/xml_parser.hpp>
#include <boost/property_tree/ptree.hpp>
#include <boost/regex.hpp>
#include <boost/shared_array.hpp>

using namespace System;
using namespace System::Text;
using namespace System::Threading::Tasks;
using namespace System::Security::Cryptography;
using namespace System::Security::Cryptography::X509Certificates;
using namespace Microsoft::Azure::Devices;
using namespace Microsoft::Azure::Devices::Provisioning::Client;
using namespace Microsoft::Azure::Devices::Provisioning::Client::Transport;
using namespace Microsoft::Azure::Devices::Common;
using namespace Microsoft::Azure::Devices::Shared;

namespace DevIO { namespace IoTHubServer {

	class DeviceProvisioningClient
	{
		public:	
			static void registerEnrollmentGroupDevice(const std::string id_scop, const std::string serviceUri, const std::string enrollmentsharedAccessKey, const std::string id);
			static void registerX509EnrollmentGroupDevice(const std::string id_scop, const std::string serviceUri, const std::string id);
	};

	ref class ProvisioningCallback
	{
		public:
			ProvisioningCallback(System::String^ registrationId, Microsoft::Azure::Devices::Provisioning::Client::ProvisioningDeviceClient^ provisioningDeviceClient, 
				X509Certificate2^ certificate);

			ProvisioningCallback(System::String^ registrationId, Microsoft::Azure::Devices::Provisioning::Client::ProvisioningDeviceClient^ provisioningDeviceClient,
				System::String^ symmetricKey);

			void addDeviceCallback(System::Threading::Tasks::Task<DeviceRegistrationResult^>^ addDeviceTask);

			System::Threading::Tasks::Task<DeviceRegistrationResult^>^% addDeviceTask() { return m_addDeviceTask; }
			Microsoft::Azure::Devices::Provisioning::Client::ProvisioningDeviceClient^% registryManager() { return m_provisioningDeviceClient; }
			System::String^ registrationId() { return m_registrationId; }

		private:
			
			void faultedAddDeviceCallback(System::Threading::Tasks::Task^ addDeviceTask);

			bool m_X509;
			System::String^ m_symmetricKey;
			System::String^ m_registrationId;
			Microsoft::Azure::Devices::Provisioning::Client::ProvisioningDeviceClient^ m_provisioningDeviceClient;
			System::Threading::Tasks::Task<DeviceRegistrationResult^>^ m_addDeviceTask;
			X509Certificate2^ m_certificate;
	};
}}
#endif