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

#ifndef _tw_Thing_h_
#define _tw_Thing_h_

#include "Property.h"

#include <map>
#include <list>
#include <set>
#include <string>

namespace DevIO { namespace Thingworx {

	class Thing {
	public:
		typedef std::shared_ptr<Thing> Ptr;
		typedef std::map<std::string, Property::Ptr> PropertyList;
		struct Element {
			std::string fieldName;
			int index;
			int format;
		};
		typedef std::map<int, Property::Ptr> ValueList;
		struct Record {
			ValueList values;
		};
		typedef std::map<uint64_t, Record> RecordList;
		typedef std::map<std::string, Element> ElementList;
		typedef std::map<int, std::string> DataShapeOrder;
		struct InfoTable {
			InfoTable() : dataShape(0) {}
			~InfoTable();
			std::string dataShapeName;
			twDataShape *dataShape;
			ElementList elements;
			RecordList records;
			DataShapeOrder order;
		};
		typedef std::map<std::string, InfoTable> InfoTableMap;
		typedef std::set<std::string> PropertySet;

		Thing(const std::string& n);

		void addProperty(const std::string& propertyName, OPCINFOVAR& sInfoVar, ULONG ulIndice, const std::string& dataShape, const std::string& infoTable, bool ignore, std::string const& blocJson, std::string const& propjson);
		Property::Ptr addProperty(const std::string& propertyName, std::string const& propertyAlias, std::string const& address, int iType, ULONG ulHandle);
		void addInfoTable(const std::string& propertyName, const std::string& infoTable, const std::string& dataShape, const std::string& fieldName);
		void registerProperties(Thing::Ptr self);

		static msgCodeEnum propertyHandler(const char *entityName, const char *propertyName, twInfoTable **value, char isWrite, void *userdata);
		msgCodeEnum propertyReadHandler(const char *entityName, const char *propertyName, twInfoTable **value);

		void setInfoTableField(const std::string& infoTable, const std::string& propertyName);
		void pushRecord(const std::string& tableName, InfoTable& table, Record& record, const uint64_t& ts);
		void synchronizeRecords(const Element& e, Record& r0, Record& r);

		void synchronizeState(PropertySet& propertySet);

		void browse(twInfoTable* infoTable, std::string const& filter);
		size_t getPropertyCount() const { return m_propertyList.size(); }

		msgCodeEnum getPropertyDiagnostics(twInfoTable* params, twInfoTable** content);
		msgCodeEnum getPropertyDiagnostics(std::string const& propertyName, twInfoTable** content);

		void addMetadata(std::string const& n, std::string const& v) { m_metadata[n] = v; }
		std::string getMetadata(std::string const& n) const { auto ii = m_metadata.find(n); return ii == m_metadata.end() ? std::string() : ii->second; }

		ULONG getPropertyHandle(std::string const& propertyName);
		void getPropertyValue(std::string const& propertyName, _OPCDEVIO_VALUE& v, std::shared_ptr<BYTE[]>& memory, jsoncons::json const& j);

	private:
		std::string m_name;
		PropertyList m_propertyList;
		InfoTableMap m_infoTables;
		std::map<std::string, std::string> m_metadata;
	};
} }

#endif // _tw_Thing_h_
