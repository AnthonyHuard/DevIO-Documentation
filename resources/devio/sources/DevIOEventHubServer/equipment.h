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

#ifndef _mevths_equipment_h_
#define _mevths_equipment_h_

#include "Data.h"
#include "ModelConfig.h"
#include "StorageConfig.h"

// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

// GCROOT
#include <gcroot.h>
#include <msclr\marshal_cppstd.h>

#include <map>
#include <queue>
#include <list>

using namespace Microsoft::Azure::EventHubs::Processor;
namespace DevIO { namespace EventHubServer {

	class Equipment : public std::enable_shared_from_this<Equipment>
	{
		public:
			typedef std::shared_ptr<Equipment> Ptr;
			typedef std::map<std::string, Data::Ptr> DataList;

			Equipment() {}
			Equipment(const std::string& n, OPCINFOVAR& infoVar);

			void addData(const std::string& dataName, OPCINFOVAR& sInfoVar, ULONG ulIndice, bool ignore);
			void removeData(const std::string& dataName, OPCINFOVAR& sInfoVar);
			void registerData();
			void writeData(json_spirit::mArray& dataArray, const std::string& blocName, bool writeState, bool noUpdate);
			
			void registerEquipment();
			void sendRegisterMessage();
			void unregisterEquipment();
			void unregisterEventProcessorHost();

			void registerModel(ModelConfig::Ptr m) { m_registerModel = m; }
			void unregisterModel(ModelConfig::Ptr m) { m_unregisterModel = m; }
			void dataModel(ModelConfig::Ptr m) { m_dataModel = m; }
			void registerEventProcessorHost(EventProcessorHost^ eventProcessorHost);

			ModelConfig::Ptr dataModel()const { return m_dataModel; }
			StorageConfig::Ptr storage()const { return m_storage; }
		
			std::string name() const { return m_name; }
			std::string address() const { return m_address; }
			std::string parameters() const { return m_parameters; }

			bool noData() { return m_dataList.empty(); }
		private:
			std::string m_name;
			std::string m_parameters;
			std::string m_address;
			DataList m_dataList;

			ModelConfig::Ptr m_registerModel;
			ModelConfig::Ptr m_unregisterModel;
			ModelConfig::Ptr m_dataModel;

			StorageConfig::Ptr m_storage;
			gcroot<EventProcessorHost^> m_eventProcessorHost;
	};
}}
#endif
