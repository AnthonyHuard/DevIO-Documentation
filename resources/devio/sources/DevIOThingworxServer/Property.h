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

#ifndef _tw_Property_h_
#define _tw_Property_h_

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>

#include "Event.h"

#include "twOSPort.h"
#include "twApi.h"

#include <queue>
#include <string>
#include <jsoncons/json.hpp>
#include <jsoncons/json_array.hpp>

namespace DevIO { namespace Thingworx {

	class Thing;
	class Property : public OPCINFOVAR {

	public:
		typedef std::shared_ptr<Property> Ptr;

		Property(const OPCINFOVAR& sInfoVar, ULONG index, const std::string& dataShape, const std::string& infoTable, bool ignore, std::string const& blocJson, std::string const& aliasJson);

		static BaseType twType(int iFormat, _OPCDEVIO_VALUE& v);
		BaseType twType();
		void registerProperty();

		static msgCodeEnum propertyHandler(const char *entityName, const char *propertyName, twInfoTable **value, char isWrite, void *userdata);
		msgCodeEnum propertyReadHandler(const char *entityName, const char *propertyName, twInfoTable **value);
		msgCodeEnum propertyWriteHandler(const char *entityName, const char *propertyName, twInfoTable **value);

		std::string thingName() const { return m_thingName;  }
		std::string propertyName() const { return m_propertyName; }
		std::string alias() const { return m_alias; }
		std::string dataShape() const { return m_dataShape; }
		std::string infoTable() const { return m_infoTable; }
		ULONG index() const { return m_index; }
		twPrimitive* createPrimitive();
		static twPrimitive* createPrimitive(int iFormat, _OPCDEVIO_VALUE const& Valeur);
		static twPrimitive* createDefaultPrimitive(int iFormat);
		bool dataRead(jsoncons::json& sValue);
		static bool dataRead(jsoncons::json& sValue, int iFormat, _OPCDEVIO_VALUE& v);
		bool dataWrite(_OPCDEVIO_VALUE& v, std::shared_ptr<BYTE[]>& memory, jsoncons::json const& sValue);
		static bool dataWrite(_OPCDEVIO_VALUE& v, std::shared_ptr<BYTE[]>& memory, int iFormat, jsoncons::json const& sValue);

		void writeVar(Property::Ptr self, OPCINFOVAR& sInfoVar);
		void set(_OPCDEVIO_VALUE& v, FILETIME& t, USHORT& s, const std::shared_ptr<BYTE[]> &m);
		void set(std::string const& v, BaseType t);
		void setThing(std::shared_ptr<Thing> t);
		char* getQuality() { return getQuality(usEtat); }
		char *getQuality(USHORT s);
		DATETIME getTimestamp() const;
		bool browsable() const { return m_blocJson.empty(); }

		void isUsed(bool u);

	private:
		void dataReadArray(jsoncons::json& json) { dataReadArray(json, Valeur); }
		static void dataReadArray(jsoncons::json& json, _OPCDEVIO_VALUE& v);
		void dataReadArray(twInfoTable*& it) { dataReadArray(it, Valeur); }
		static void dataReadArray(twInfoTable*& it, _OPCDEVIO_VALUE const& v);
		static void dataWriteArray(twInfoTable* it, _OPCDEVIO_VALUE& v);
		void update();

		bool m_ignored;
		bool m_used;
		std::string m_thingName;
		std::string m_propertyName;
		ULONG m_index;
		std::string m_dataShape;
		std::string m_infoTable;
		std::weak_ptr<Thing> m_thing;
		std::shared_ptr<BYTE[]> m_arrayMemory;
		std::string m_blocJson;
		std::string m_alias;

		std::string m_jsonValue;
	};

} }

#endif // _tw_Property_h_
