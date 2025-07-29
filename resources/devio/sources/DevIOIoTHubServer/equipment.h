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

#ifndef _mopcs_equipment_h_
#define _mopcs_equipment_h_

#include "Data.h"
#include "ModelConfig.h"
#include "Lock.h"

// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

#include <map>
#include <queue>
#include <list>

#include <gcroot.h>
#include <msclr\marshal_cppstd.h>

namespace DevIO { namespace IoTHubServer {

	class Equipment : public std::enable_shared_from_this<Equipment>
	{
		public:
			typedef std::shared_ptr<Equipment> Ptr;
			typedef std::map<std::string, Data::Ptr> DataList;
			typedef std::list<Event::Ptr> EventQueue;

			Equipment() {}
			Equipment(const std::string& n, OPCINFOVAR& infoVar);

			void addData(const std::string& dataName, OPCINFOVAR& sInfoVar, ULONG ulIndice, bool ignore);
			void removeData(const std::string& dataName, OPCINFOVAR& sInfoVar);
			void registerData();
			void dataIgnoredRW(const std::string& model);
			void writeData(json_spirit::mArray& dataArray, const std::string& blocName, bool writeState, bool noUpdate);
			void discoverData(json_spirit::mObject& discoverObject);

			void registerEquipment();
			void sendRegisterMessage();
			void unregisterEquipment();

			void registerEquipment(const std::string& hostName, const std::string& id);
			void registerDPSEquipment(const std::string& id_scop, const std::string serviceUri, const std::string& sharedAccessKey, const std::string& id);
			void registerX509DPSEquipment(const std::string& id_scop, const std::string serviceUri, const std::string& id);

			void executeDelayedPublish(EventQueue& delayedPublish, bool sync);
			void writeBloc(EventQueue delayedPublish);
			void delayedPublish(Event::Ptr evnt);

			void registerModel(ModelConfig::Ptr m) { m_registerModel = m; }
			void unregisterModel(ModelConfig::Ptr m) { m_unregisterModel = m; }
			void dataModel(ModelConfig::Ptr m) { m_dataModel = m; }
			ModelConfig::Ptr dataModel()const { return m_dataModel; }

			std::string name() const { return m_name; }
			std::string address() const { return m_address; }
			std::string parameters() const { return m_parameters; }

			bool noData() { return m_dataList.empty(); }
			bool noRegistration() const { return m_noRegistration; }
			bool noPublish() const { return m_delayedPublish.empty(); }
		private:
			std::string m_name;
			std::string m_parameters;
			std::string m_address;
			bool m_noRegistration;
			DataList m_dataList;

			EventQueue m_delayedPublish;
			Mutex m_delayedWriteMutex;

			ModelConfig::Ptr m_registerModel;
			ModelConfig::Ptr m_unregisterModel;
			ModelConfig::Ptr m_dataModel;
	};

	ref class EquipmentCallback
	{
		public:
			EquipmentCallback(System::String^ deviceName, System::String^ hostName, Microsoft::Azure::Devices::RegistryManager^ registryManager);
			
			void getDeviceCallback(System::Threading::Tasks::Task<Microsoft::Azure::Devices::Device^>^ getDeviceTask);
			System::Threading::Tasks::Task<Microsoft::Azure::Devices::Device^>^% getDeviceTask() { return m_getDeviceTask; }
			Microsoft::Azure::Devices::RegistryManager^% registryManager() {return m_registryManager; }
			System::String^ deviceName() { return m_deviceName; }
			System::String^ connectionString() { return m_hostName; }

		private:
			void addDeviceCallback(System::Threading::Tasks::Task<Microsoft::Azure::Devices::Device^>^ addDeviceTask);
			void faultedGetDeviceCallback(System::Threading::Tasks::Task^ getDeviceTask);
			void faultedAddDeviceCallback(System::Threading::Tasks::Task^ addDeviceTask);

			System::String^ m_deviceName;
			System::String^ m_hostName;
			Microsoft::Azure::Devices::RegistryManager^ m_registryManager;
			System::Threading::Tasks::Task<Microsoft::Azure::Devices::Device^>^ m_getDeviceTask;
			System::Threading::Tasks::Task<Microsoft::Azure::Devices::Device^>^ m_addDeviceTask;
	};
}}
#endif
