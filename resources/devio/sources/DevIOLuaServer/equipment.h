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

#ifndef _mluas_equipment_h_
#define _mluas_equipment_h_

#include "Data.h"

#include <map>
#include <queue>
#include <list>

namespace DevIO { namespace LuaServer {

	class Equipment : public std::enable_shared_from_this<Equipment>
	{
		public:
			typedef std::shared_ptr<Equipment> Ptr;
			typedef std::map<std::string, Data::Ptr> DataList;

			Equipment() {}
			Equipment(const std::string& n, OPCINFOVAR& infoVar);

			void addData(std::vector<std::shared_ptr<ScriptConfig>> scripts, const std::string& dataName, OPCINFOVAR& sInfoVar, ULONG ulIndice, bool ignore);
			void registerData();
			void writeData(json_spirit::mArray& dataArray, const std::string& blocName, bool writeState, bool noUpdate);
			void removeData(const std::string& dataName, OPCINFOVAR& sInfoVar);
					
			std::string name() const { return m_name; }
			std::string address() const { return m_address; }
			std::string parameters() const { return m_parameters; }

			Data::Ptr getData(const std::string& dataName);

			bool noData() { return m_dataList.empty(); }

		private:
			std::string m_name;
			std::string m_parameters;
			std::string m_address;
			DataList m_dataList;
	};
}}
#endif
