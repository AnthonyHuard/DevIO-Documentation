//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mopcs_equipment_h_
#define _mopcs_equipment_h_

#include "Data.h"
#include "ModelConfig.h"

// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

#include <map>
#include <queue>
#include <list>

namespace DevIO { namespace MqttServer {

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
			void dataIgnoredRW(const std::string& model);
			void writeData(json_spirit::mArray& dataArray, const std::string& blocName, bool writeState, bool noUpdate);
			void discoverEquipment(json_spirit::mObject& discoverObject);
			void discoverData(json_spirit::mObject& discoverObject, bool read, const std::string& blocName, const std::string& dataName);

			const std::string& equipmentParameters() { return m_parameters;}

			void registerEquipment();
			void unregisterEquipment();

			void registerModel(ModelConfig::Ptr m) { m_registerModel = m; }
			void unregisterModel(ModelConfig::Ptr m) { m_unregisterModel = m; }
			void dataModel(ModelConfig::Ptr m) { m_dataModel = m; }
			ModelConfig::Ptr dataModel()const { return m_dataModel; }

			std::string name() const { return m_name; }
			std::string address() const { return m_address; }
			std::string parameters() const { return m_parameters; }

			bool empty() { return m_dataList.empty(); }

		private:
			std::string m_name;
			std::string m_parameters;
			std::string m_address;
			DataList m_dataList;

			ModelConfig::Ptr m_registerModel;
			ModelConfig::Ptr m_unregisterModel;
			ModelConfig::Ptr m_dataModel;
	};
}}
#endif
