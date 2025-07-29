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

#pragma warning(disable: 4267 4244)

#include "Property.h"
#include "ThingworxServer.h"
#include "EventWriteVar.h"

#include "twConstants.h"
#include "twList.h"

#include <codecvt>
#include <locale>

namespace DevIO { namespace Thingworx {
	
extern std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> strconverter;

Property::Property(const OPCINFOVAR& sInfoVar, ULONG index, const std::string& dataShape, const std::string& infoTable, bool ignore, std::string const& blocJson, std::string const& aliasJson)
	: m_ignored(ignore)
	, m_used(false)
	, m_index(index)
	, m_dataShape(dataShape)
	, m_infoTable(infoTable)
	, m_blocJson(blocJson)
	, m_alias(aliasJson)
{
	*static_cast<POPCINFOVAR>(this) = sInfoVar;
}

BaseType Property::twType(int iFormat, _OPCDEVIO_VALUE& v)
{
	BaseType propertyType = TW_NOTHING;
	switch (iFormat)
	{
	case OPCDEVIO_DATA_BOOL:
		propertyType = TW_BOOLEAN;
		break;
	case OPCDEVIO_DATA_BYTE:
	case OPCDEVIO_DATA_CHAR:
	case OPCDEVIO_DATA_USHORT:
	case OPCDEVIO_DATA_SHORT:
	case OPCDEVIO_DATA_INT:
	case OPCDEVIO_DATA_UINT:
	case OPCDEVIO_DATA_ULONG:
	case OPCDEVIO_DATA_LONG:
		propertyType = TW_INTEGER;
		break;
	case OPCDEVIO_DATA_FLOAT:
	case OPCDEVIO_DATA_DOUBLE:
		propertyType = TW_NUMBER;
		break;
	case OPCDEVIO_DATA_ARRAY:
		if (v.sBuffer.usObjectType != OPCDEVIO_DATA_CHAR)
			propertyType = TW_INFOTABLE;
		else
			propertyType = TW_STRING;
		break;
	case OPCDEVIO_DATA_STRING:
		propertyType = TW_STRING;
		break;
	case OPCDEVIO_MAX_OBJECTS + 10:
		propertyType = TW_JSON;
		break;
	case OPCDEVIO_DATA_DAY_TIME:
		propertyType = TW_DATETIME;
		break;
	default:
		break;
	}
	return propertyType;
}

BaseType Property::twType()
{
	return twType(iFormat, Valeur);
}

void Property::registerProperty()
{
	std::string dataShape, fieldName, infoTable, blocjson, propjson;
	bool ignore;
	ThingworxServer::global().cleanPath(*this, m_thingName, m_propertyName, dataShape, fieldName, infoTable, ignore, blocjson, propjson);

	if (!m_blocJson.empty())
		return;
	if (m_dataShape != "" && m_infoTable != "")
		return;

	int ret = twApi_RegisterProperty(TW_THING, (char*)m_thingName.c_str(), (char*)m_propertyName.c_str(), twType(), 0, "ALWAYS", 0, &Property::propertyHandler, this);
}

msgCodeEnum Property::propertyHandler(const char *entityName, const char *propertyName, twInfoTable **value, char isWrite, void *userdata)
{
	if (value == 0 || userdata == 0)
		return TWX_BAD_REQUEST;

	if (isWrite && *value)
		return static_cast<Property*>(userdata)->propertyWriteHandler(entityName, propertyName, value);
	else if (*value)
		return static_cast<Property*>(userdata)->propertyReadHandler(entityName, propertyName, value);
	else
		return TWX_BAD_REQUEST;
}

msgCodeEnum Property::propertyReadHandler(const char *entityName, const char *propertyName, twInfoTable **value)
{
	twPrimitive* prim = createPrimitive();
	if (prim == 0)
		return TWX_FORBIDDEN;
	*value = twInfoTable_CreateFromPrimitive(propertyName, prim);

	return TWX_SUCCESS;
}

template<class T>
void getPropertyValue(twInfoTable* it, const char* name, int row, T& value)
{
	twPrimitive* primitive = nullptr;
	if (TW_OK == twInfoTable_GetPrimitive(it, name, row, &primitive))
	{
		if (primitive->typeFamily == TW_BOOLEAN)
			value = primitive->val.boolean;
		else if (primitive->typeFamily == TW_INTEGER)
			value = primitive->val.integer;
		else if (primitive->typeFamily == TW_LONG)
			value = primitive->val.long64;
		else if (primitive->typeFamily == TW_NUMBER)
			value = primitive->val.number;
		else if (primitive->typeFamily == TW_STRING)
		{
			std::istringstream iss(std::string(primitive->val.bytes.data, primitive->val.bytes.len));
			iss >> value;
		}
	}
}

msgCodeEnum Property::propertyWriteHandler(const char *entityName, const char *propertyName, twInfoTable **value)
{
	if (iType == OPCDEVIO_INPUT)
		return TWX_FORBIDDEN;

	switch (iFormat)
	{
	case OPCDEVIO_DATA_BOOL:
		getPropertyValue(*value, propertyName, 0, Valeur.b);
		break;
	case OPCDEVIO_DATA_BYTE:
	case OPCDEVIO_DATA_CHAR:
	case OPCDEVIO_DATA_USHORT:
	case OPCDEVIO_DATA_SHORT:
	case OPCDEVIO_DATA_INT:
	case OPCDEVIO_DATA_UINT:
	case OPCDEVIO_DATA_ULONG:
	case OPCDEVIO_DATA_LONG:
		getPropertyValue(*value, propertyName, 0, Valeur.i);
		break;
	case OPCDEVIO_DATA_FLOAT:
		getPropertyValue(*value, propertyName, 0, Valeur.f);
		break;
	case OPCDEVIO_DATA_DOUBLE:
		getPropertyValue(*value, propertyName, 0, Valeur.d);
		break;
	case OPCDEVIO_DATA_ARRAY:
		if (this->Valeur.sBuffer.usObjectType == OPCDEVIO_DATA_CHAR)
		{
			char* buffer;
			twInfoTable_GetString(*value, propertyName, 0, &buffer);
			size_t l = strlen(buffer);
			if (l < Valeur.sBuffer.usLengthMax)
			{
				strcpy((char*)Valeur.sBuffer.pvData, buffer);
				Valeur.sBuffer.usLength = l;
			}
			else
			{
				strncpy((char*)Valeur.sBuffer.pvData, buffer, Valeur.sBuffer.usLengthMax);
				Valeur.sBuffer.usLength = Valeur.sBuffer.usLengthMax;
			}
			TW_FREE(buffer);
		}
		else
		{
			twPrimitive* p = 0;
			twInfoTable_GetPrimitive(*value, propertyName, 0, &p);
			if (p->typeFamily == TW_INFOTABLE)
				dataWriteArray(p->val.infotable, Valeur);
		}
		break;
	case OPCDEVIO_DATA_STRING:
	{
		char* buffer;
		twInfoTable_GetString(*value, propertyName, 0, &buffer);

		if (Valeur.sBuffer.pvData == 0)
		{
			m_arrayMemory.reset(new BYTE[Valeur.sBuffer.usLengthMax]);
			Valeur.sBuffer.pvData = m_arrayMemory.get();
		}

		std::wstring ws = strconverter.from_bytes(buffer);
		if (ws.length() > Valeur.sBuffer.usLengthMax / 2)
			ws.erase(Valeur.sBuffer.usLengthMax / 2);
		memcpy(Valeur.sBuffer.pvData, ws.c_str(), ws.length() * 2);
		Valeur.sBuffer.usLength = ws.length() * 2;

		TW_FREE(buffer);
		break;
	}
	case OPCDEVIO_DATA_DAY_TIME:
	{
		DATETIME buffer;
		twInfoTable_GetDatetime(*value, propertyName, 0, &buffer);
		*(uint64_t*)&Valeur.fTime = 10000ULL * (buffer + 11644473600000ULL);
	}
	case OPCDEVIO_MAX_OBJECTS + 10:
	{
		char* buffer;
		twInfoTable_GetString(*value, propertyName, 0, &buffer);

		try {
			jsoncons::json json = jsoncons::json::parse(buffer);
			if (json.type() == jsoncons::json_type::object_value)
			{
				for (auto o : json.object_value())
				{
					auto key = o.key();
					auto value = o.value();
					ThingworxServer::global().pushData(m_thingName, m_propertyName, key, value);
				}
				ThingworxServer::global().pushData(m_thingName, m_propertyName);
			}
		}
		catch (jsoncons::ser_error&)
		{
		}

		TW_FREE(buffer);
		return TWX_SUCCESS;
	}
	default:
		return TWX_FORBIDDEN;
	}

	ThingworxServer::global().pushData(this);
	return TWX_SUCCESS;
}

void Property::writeVar(Property::Ptr self, OPCINFOVAR& sInfoVar)
{
	if (m_ignored)
	{
		twLog(TW_INFO, "Property %s %s %s", m_thingName.c_str(), m_propertyName.c_str(), m_ignored ? "ignored" : "not subscribed");
		return;
	}

	std::shared_ptr<BYTE[]> arrayMemory;
	if (sInfoVar.iFormat == OPCDEVIO_DATA_STRING || sInfoVar.iFormat == OPCDEVIO_DATA_ARRAY)
	{
#if _HAS_CXX20
		arrayMemory = std::make_shared<BYTE[]>((size_t)sInfoVar.Valeur.sBuffer.usLengthMax);
#else
		arrayMemory = std::make_unique<BYTE[]>((size_t)sInfoVar.Valeur.sBuffer.usLengthMax);
#endif
		memcpy(arrayMemory.get(), sInfoVar.Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.usLength);
		sInfoVar.Valeur.sBuffer.pvData = arrayMemory.get();
	}

	Event::Ptr evnt(new EventWriteVar(self, sInfoVar, arrayMemory));

	if (m_thingName != "" && !ThingworxServer::global().hasPublishingManager())
		ThingworxServer::global().eventManager.pushEvent(evnt);
	else
		ThingworxServer::global().queueDelayedWrite(evnt);
}

char *Property::getQuality(USHORT s)
{
	switch (s)
	{
	case OPCDEVIO_QUALITY_LOCAL_OVERRIDE:
	case OPCDEVIO_QUALITY_GOOD:
		return TW_QUALITY_GOOD;
		break;
	case OPCDEVIO_QUALITY_BAD:
	case OPCDEVIO_QUALITY_CONFIG_ERROR:
	case OPCDEVIO_QUALITY_NOT_CONNECTED:
	case OPCDEVIO_QUALITY_DEVICE_FAILURE:
	case OPCDEVIO_QUALITY_SENSOR_FAILURE:
	case OPCDEVIO_QUALITY_LAST_KNOWN:
	case OPCDEVIO_QUALITY_COMM_FAILURE:
	case OPCDEVIO_QUALITY_OUT_OF_SERVICE:
	case OPCDEVIO_QUALITY_LAST_USABLE:
	case OPCDEVIO_QUALITY_SENSOR_CAL:
	case OPCDEVIO_QUALITY_EGU_EXCEEDED:
	case OPCDEVIO_QUALITY_SUB_NORMAL:
		return TW_QUALITY_BAD;
		break;

	case OPCDEVIO_QUALITY_UNCERTAIN:
	default:
		return TW_QUALITY_UNKNOWN;
		break;
	}
}

DATETIME Property::getTimestamp() const
{
	return ThingworxServer::filetimeToTimetMs(fTime);
}

void Property::update()
{
	Thing::Ptr th = m_thing.lock();
	if (th.get() != 0)
	{
		th->setInfoTableField(m_infoTable, m_propertyName);
		return;
	}
	DATETIME ts = getTimestamp(); // t en 100-ns depuis 1/1/1601, ts en ms depuis 1/1/1970
	twPrimitive* prim = createPrimitive();
	if (prim == 0)
		twLog(TW_ERROR, (boost::format("%s %s %s %s null primitive") % m_thingName % m_propertyName % iFormat % Valeur.sBuffer.usObjectType).str().c_str());
	char* quality = getQuality(usEtat);
	twApi_SetSubscribedPropertyVTQ((char*)m_thingName.c_str(), (char*)m_propertyName.c_str(), prim, ts, quality, FALSE, FALSE);
	DATETIME after = twGetSystemTime(TRUE);
	std::ostringstream oss;
	oss << "Write TW (no error) <" << m_thingName << "." << m_propertyName << ">(" << quality << ") : " << ts << " - " << after << " | " << (after - ts);
	twLog(TW_ERROR, oss.str().c_str());
}

void Property::set(_OPCDEVIO_VALUE& v, FILETIME& t, USHORT& s, const std::shared_ptr<BYTE[]>& m)
{
	Valeur = v;
	fTime = t;
	usEtat = s;
	m_arrayMemory = m;

	if (!m_blocJson.empty() || !m_used)
		return;

	update();
}

void Property::set(std::string const& v, BaseType t)
{
	if (!m_used)
		return;

	m_jsonValue = v;

	Thing::Ptr th = m_thing.lock();
	if (th.get() != 0)
	{
		th->setInfoTableField(m_infoTable, m_propertyName);
		return;
	}
	DATETIME ts = twGetSystemTime(TRUE);
	twPrimitive* prim = twPrimitive_CreateFromVariable((char*)v.c_str(), t, TRUE, 0);
	twApi_SetSubscribedPropertyVTQ((char*)m_thingName.c_str(), (char*)m_propertyName.c_str(), prim, ts, TW_QUALITY_GOOD, FALSE, FALSE);
	DATETIME after = twGetSystemTime(TRUE);
	std::ostringstream oss;
	oss << "Write TW (no error) <" << m_thingName << "." << m_propertyName << "> : " << ts << " - " << after << " | " << (after - ts);
	twLog(TW_ERROR, oss.str().c_str());
}

void Property::setThing(std::shared_ptr<Thing> t)
{
	m_thing = t;
}

twPrimitive* Property::createPrimitive(int iFormat, _OPCDEVIO_VALUE const& Valeur)
{
	twPrimitive* primitive = 0;

	switch (iFormat)
	{
	case OPCDEVIO_DATA_BOOL:
		primitive = twPrimitive_CreateFromBoolean(Valeur.b);
		break;
	case OPCDEVIO_DATA_BYTE:		primitive = twPrimitive_CreateFromInteger(Valeur.by);	break;
	case OPCDEVIO_DATA_CHAR:		primitive = twPrimitive_CreateFromInteger(Valeur.c);		break;
	case OPCDEVIO_DATA_USHORT:	primitive = twPrimitive_CreateFromInteger(Valeur.us);	break;
	case OPCDEVIO_DATA_SHORT:	primitive = twPrimitive_CreateFromInteger(Valeur.s);		break;
	case OPCDEVIO_DATA_INT:		primitive = twPrimitive_CreateFromInteger(Valeur.i);		break;
	case OPCDEVIO_DATA_UINT:		primitive = twPrimitive_CreateFromInteger(Valeur.ui);	break;
	case OPCDEVIO_DATA_ULONG:	primitive = twPrimitive_CreateFromInteger(Valeur.ul);	break;
	case OPCDEVIO_DATA_LONG:		primitive = twPrimitive_CreateFromInteger(Valeur.l);		break;
	case OPCDEVIO_DATA_FLOAT:	primitive = twPrimitive_CreateFromNumber(Valeur.f);		break;
	case OPCDEVIO_DATA_DOUBLE:	primitive = twPrimitive_CreateFromNumber(Valeur.d);		break;
	case OPCDEVIO_DATA_STRING:
	{
		char* buffer = (char*)TW_MALLOC(Valeur.sBuffer.usLengthMax + 2);
		std::unique_ptr<wchar_t[]> src = std::make_unique<wchar_t[]>((Valeur.sBuffer.usLengthMax / 2) + 1);
		memcpy(src.get(), Valeur.sBuffer.pvData, Valeur.sBuffer.usLength);
		src.get()[Valeur.sBuffer.usLength / 2] = L'\0';
		size_t s = wcstombs(buffer, src.get(), Valeur.sBuffer.usLengthMax);
		if (s != (size_t)-1)
		{
			buffer[s] = '\0';
			primitive = twPrimitive_CreateFromString(buffer, FALSE);
		}
		break;
	}
	case OPCDEVIO_DATA_ARRAY:
		if (Valeur.sBuffer.usObjectType == OPCDEVIO_DATA_CHAR)
		{
			primitive = twPrimitive_CreateFromString(duplicateStringN((char*)Valeur.sBuffer.pvData, Valeur.sBuffer.usLength), FALSE);
			if (primitive == 0)
				primitive = twPrimitive_CreateFromString("", TRUE);
		}
		else
		{
			twInfoTable* it = 0;
			dataReadArray(it, Valeur);
		}
		break;
	case OPCDEVIO_DATA_DAY_TIME:
		primitive = twPrimitive_CreateFromDatetime(ThingworxServer::filetimeToTimetMs(Valeur.fTime));
		break;
	}

	return primitive;
}

twPrimitive* Property::createPrimitive()
{
	twPrimitive* primitive = 0;

	if (iFormat == OPCDEVIO_MAX_OBJECTS + 10)
		primitive = twPrimitive_CreateFromVariable((char*)m_jsonValue.c_str(), TW_JSON, TRUE, 0);
	else
		primitive = createPrimitive(iFormat, Valeur);

	return primitive;
}

twPrimitive* Property::createDefaultPrimitive(int iFormat)
{
	twPrimitive* primitive = 0;

	switch (iFormat)
	{
	case OPCDEVIO_DATA_BOOL:
		primitive = twPrimitive_CreateFromBoolean(false);
		break;
	case OPCDEVIO_DATA_BYTE:
	case OPCDEVIO_DATA_CHAR:
	case OPCDEVIO_DATA_USHORT:
	case OPCDEVIO_DATA_SHORT:
	case OPCDEVIO_DATA_INT:
	case OPCDEVIO_DATA_UINT:
	case OPCDEVIO_DATA_ULONG:
	case OPCDEVIO_DATA_LONG:
		primitive = twPrimitive_CreateFromInteger(0);
		break;
	case OPCDEVIO_DATA_FLOAT:
		primitive = twPrimitive_CreateFromNumber(0.f);
		break;
	case OPCDEVIO_DATA_DOUBLE:
		primitive = twPrimitive_CreateFromNumber(0.0);
		break;
	case OPCDEVIO_DATA_STRING:
		primitive = twPrimitive_CreateFromString("", TRUE);
		break;
	case OPCDEVIO_DATA_DAY_TIME:
		primitive = twPrimitive_CreateFromDatetime(0);
		break;
	}

	return primitive;
}

bool Property::dataRead(jsoncons::json& sValue)
{
	return dataRead(sValue, iFormat, Valeur);
}

bool Property::dataRead(jsoncons::json& sValue, int iFormat, _OPCDEVIO_VALUE& v)
{
	switch (iFormat)
	{
	case OPCDEVIO_DATA_BOOL:
		sValue = (v.b != 0);
		break;
	case OPCDEVIO_DATA_BYTE:
	case OPCDEVIO_DATA_CHAR:
		sValue = (int)v.by;
		break;
	case OPCDEVIO_DATA_SHORT:
		sValue = v.s;
		break;
	case OPCDEVIO_DATA_USHORT:
	case OPCDEVIO_DATA_INT:
	case OPCDEVIO_DATA_LONG:
		sValue = v.i;
		break;
	case OPCDEVIO_DATA_UINT:
	case OPCDEVIO_DATA_ULONG:
		sValue = (__int64)v.ul;
		break;
	case OPCDEVIO_DATA_FLOAT:
		if (!isfinite(v.f))
			return false;
		sValue = v.f;
		break;
	case OPCDEVIO_DATA_DOUBLE:
		if (!isfinite(v.d))
			return false;
		sValue = v.d;
		break;
	case OPCDEVIO_DATA_ARRAY:
		dataReadArray(sValue, v);
		break;
	case OPCDEVIO_DATA_STRING:
	{
		std::wstring ws((wchar_t*)v.sBuffer.pvData, v.sBuffer.usLength / 2);
		sValue = strconverter.to_bytes(ws);
	}
	break;
	default:
		return false;
	}
	return true;
}

#define FOR_EACH_INTEGER_DEVIO_TYPE( doMacro ) \
	doMacro( OPCDEVIO_DATA_BYTE,	by,	BYTE ) \
	doMacro( OPCDEVIO_DATA_CHAR,	c,	CHAR ) \
	doMacro( OPCDEVIO_DATA_USHORT,	us,	USHORT ) \
	doMacro( OPCDEVIO_DATA_SHORT,	s,	SHORT ) \
	doMacro( OPCDEVIO_DATA_UINT,	ui,	UINT ) \
	doMacro( OPCDEVIO_DATA_INT,		i,	INT ) \
	doMacro( OPCDEVIO_DATA_ULONG,	ul,	ULONG ) \
	doMacro( OPCDEVIO_DATA_LONG,	l,	LONG )

#define FOR_EACH_REAL_DEVIO_TYPE( doMacro ) \
	doMacro( OPCDEVIO_DATA_FLOAT,	f,	FLOAT ) \
	doMacro( OPCDEVIO_DATA_DOUBLE,	d,	DOUBLE )

#define FOR_EACH_NUMERIC_DEVIO_TYPE( doMacro ) \
	FOR_EACH_INTEGER_DEVIO_TYPE( doMacro ) \
	FOR_EACH_REAL_DEVIO_TYPE( doMacro )

#define FOR_EACH_SCALAR_DEVIO_TYPE( doMacro ) \
	doMacro( OPCDEVIO_DATA_BOOL,	b,	BOOL ) \
	FOR_EACH_NUMERIC_DEVIO_TYPE( doMacro )

USHORT DevIoGetOPCSizeType(USHORT usObjectType);

bool Property::dataWrite(_OPCDEVIO_VALUE& v, std::shared_ptr<BYTE[]>& m, jsoncons::json const& sValue)
{
	if (!dataWrite(Valeur, m_arrayMemory, iFormat, sValue))
		return false;
	m = m_arrayMemory;
	v = Valeur;
	return true;
}

bool Property::dataWrite(_OPCDEVIO_VALUE& Valeur, std::shared_ptr<BYTE[]>& memory, int iFormat, jsoncons::json const& sValue)
{
	switch (iFormat)
	{
	case OPCDEVIO_DATA_BOOL:
		Valeur.b = sValue.as<bool>() ? TRUE : FALSE;
		break;
	case OPCDEVIO_DATA_BYTE:	Valeur.by = sValue.as<unsigned char>(); break;
	case OPCDEVIO_DATA_CHAR:	Valeur.c = sValue.as<char>(); break;
	case OPCDEVIO_DATA_USHORT:	Valeur.us = sValue.as<unsigned short>(); break;
	case OPCDEVIO_DATA_SHORT:	Valeur.s = sValue.as<short>(); break;
	case OPCDEVIO_DATA_INT:		Valeur.i = sValue.as<int>(); break;
	case OPCDEVIO_DATA_UINT:	Valeur.ui = sValue.as<unsigned int>(); break;
	case OPCDEVIO_DATA_ULONG:	Valeur.ul = sValue.as<unsigned long>(); break;
	case OPCDEVIO_DATA_LONG:	Valeur.l = sValue.as<long>(); break;
	case OPCDEVIO_DATA_FLOAT:	Valeur.f = sValue.as<float>(); break;
	case OPCDEVIO_DATA_DOUBLE:	Valeur.d = sValue.as<double>(); break;
	case OPCDEVIO_DATA_STRING:
	{
		std::string str = sValue.as<std::string>();
		std::wstring ws = strconverter.from_bytes(str);
		if (ws.length() > Valeur.sBuffer.usLengthMax / 2)
			ws.erase(Valeur.sBuffer.usLengthMax / 2);
		Valeur.sBuffer.usLength = ws.length() * 2;
		memory.reset((PBYTE)(new wchar_t[ws.size()]));
		memcpy(memory.get(), ws.data(), Valeur.sBuffer.usLength);
		Valeur.sBuffer.pvData = memory.get();
		break;
	}
	case OPCDEVIO_DATA_ARRAY:
		if (Valeur.sBuffer.usObjectType == OPCDEVIO_DATA_CHAR && sValue.type() == jsoncons::json_type::string_value)
		{
			std::string str = sValue.as<std::string>();
			if (str.length() > Valeur.sBuffer.usLengthMax)
				str.erase(Valeur.sBuffer.usLengthMax);
			Valeur.sBuffer.usLength = str.length();
			memory.reset((PBYTE)(new char[str.size()]));
			memcpy(memory.get(), str.data(), Valeur.sBuffer.usLength);
			Valeur.sBuffer.pvData = memory.get();
		}
		else
		{
			switch (Valeur.sBuffer.usObjectType)
			{
#define ASSIGN_FROM_JSON_VALUE( typeChoice, unionField, Type ) \
				case typeChoice: \
				{ \
					auto v = sValue.as<std::vector<Type>>(); \
					if (v.size() * DevIoGetOPCSizeType(typeChoice) > Valeur.sBuffer.usLengthMax) \
						v.erase(v.begin() + (Valeur.sBuffer.usLengthMax / DevIoGetOPCSizeType(typeChoice)), v.end()); \
					Valeur.sBuffer.usLength = v.size() * DevIoGetOPCSizeType(typeChoice); \
					memory.reset((PBYTE)(new Type[v.size()])); \
					memcpy(memory.get(), v.data(), Valeur.sBuffer.usLength); \
					Valeur.sBuffer.pvData = memory.get(); \
					break; \
				}

				FOR_EACH_SCALAR_DEVIO_TYPE(ASSIGN_FROM_JSON_VALUE)

#undef ASSIGN_FROM_DEVIO_VALUE
			}
		}
		break;
	case OPCDEVIO_DATA_DAY_TIME:
		break;
	}
	return true;
}

typedef std::pair<USHORT, _OPCDEVIO_VALUE> AutoValue;

template <class Numeric>
USHORT assignNumericFromValue(const AutoValue& lhs, Numeric& rhs)
{
#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = static_cast<Numeric>(lhs.second.unionField); return DEVIO_OK;

	switch (lhs.first)
	{
	case OPCDEVIO_DATA_BOOL: rhs = static_cast<Numeric>(lhs.second.b ? 1 : 0); return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_FROM_DEVIO_VALUE)
	}

#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

template <>
USHORT assignNumericFromValue(const AutoValue& lhs, bool& rhs)
{
#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = (lhs.second.unionField == 0 ? false : true); return DEVIO_OK;

	switch (lhs.first)
	{
	case OPCDEVIO_DATA_BOOL: rhs = lhs.second.b ? true : false; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_FROM_DEVIO_VALUE)
	}

#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

template <class Numeric>
USHORT assignNumericToValue(AutoValue& lhs, Numeric rhs)
{
#define ASSIGN_TO_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: lhs.second.unionField = static_cast<Type>(rhs); return DEVIO_OK;

	switch (lhs.first)
	{
	case OPCDEVIO_DATA_BOOL: lhs.second.b = rhs ? 1 : 0; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_TO_DEVIO_VALUE)

	case OPCDEVIO_DATA_STRING:
	case OPCDEVIO_DATA_ARRAY:
	{
		std::ostringstream tmp;
		tmp << rhs;
		return assignStringToValue(lhs, tmp.str().c_str(), tmp.str().length());
	}
	}
#undef ASSIGN_TO_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

template <class CharType>
USHORT assignStringToValue(AutoValue& lhs, const CharType* data, size_t size)
{
	if (lhs.first >= OPCDEVIO_DATA_BOOL && lhs.first <= OPCDEVIO_DATA_DOUBLE)
	{
		std::istringstream iss(std::string(reinterpret_cast<const char*>(data), size));
		long l;
		double d;
		bool integer;

#define ASSIGN_TO_INTEGER_DEVIO_VALUE( typeChoice, unionField, Type ) \
			case typeChoice: iss >> l; integer = true; break;
#define ASSIGN_TO_REAL_DEVIO_VALUE( typeChoice, unionField, Type ) \
			case typeChoice: iss >> d; integer = false; break;

		switch (lhs.first)
		{
		case OPCDEVIO_DATA_BOOL: iss >> l; integer = true; break;
			FOR_EACH_INTEGER_DEVIO_TYPE(ASSIGN_TO_INTEGER_DEVIO_VALUE)
				FOR_EACH_REAL_DEVIO_TYPE(ASSIGN_TO_REAL_DEVIO_VALUE)
		default:
			return DEVIO_BAD_CONFIG;
		}

#undef ASSIGN_TO_INTEGER_DEVIO_VALUE
#undef ASSIGN_TO_REAL_DEVIO_VALUE

		if (iss.fail() || !iss.eof())
			return DEVIO_NO_OK;

		return integer ? assignNumericToValue(lhs, l) : assignNumericToValue(lhs, d);
	}
	else if (lhs.first == OPCDEVIO_DATA_STRING || lhs.first == OPCDEVIO_DATA_ARRAY)
	{
		switch (lhs.second.sBuffer.usObjectType)
		{
		case OPCDEVIO_DATA_BYTE:
		case OPCDEVIO_DATA_CHAR:
			if (size > lhs.second.sBuffer.usLengthMax)
			{
				size = lhs.second.sBuffer.usLengthMax;
			}
			memcpy(lhs.second.sBuffer.pvData, data, size);
			lhs.second.sBuffer.usLength = size;
			return DEVIO_OK;

		case OPCDEVIO_DATA_USHORT:
			if (lhs.first == OPCDEVIO_DATA_STRING)
			{
				std::auto_ptr<wchar_t> buffer(new wchar_t[lhs.second.sBuffer.usLengthMax / 2]);
				size_t lg = mbstowcs(buffer.get(), reinterpret_cast<const char*>(data), lhs.second.sBuffer.usLengthMax / 2);
				memcpy(lhs.second.sBuffer.pvData, buffer.get(), lg * 2);
				lhs.second.sBuffer.usLength = lg * 2;
				return DEVIO_OK;
			}
		default:
		{
			std::string str(reinterpret_cast<const char*>(data), size);

			std::vector<std::string> tokenList;
			std::string token;
			while (!str.empty())
			{
				size_t p = str.find(',');
				if (p != std::string::npos)
				{
					token = str.substr(0, p);
					str.erase(0, p + 1);
				}
				else
				{
					token = str;
					str = "";
				}
				tokenList.push_back(token);
			}

			USHORT itemLength = DevIoGetOPCSizeType(lhs.second.sBuffer.usObjectType);
			for (size_t i = 0; i < tokenList.size(); ++i)
			{
				AutoValue item(static_cast<e_DEVIO_Objects>(lhs.second.sBuffer.usObjectType), _OPCDEVIO_VALUE());
				USHORT usState = item << tokenList[i];
				if (usState != DEVIO_OK)
					return usState;

				memcpy(&((PCHAR)lhs.second.sBuffer.pvData)[itemLength * i], &item.second, itemLength);
			}
			lhs.second.sBuffer.usLength = tokenList.size() * itemLength;
			return DEVIO_OK;
		}
		}
	}

	return DEVIO_BAD_CONFIG;
}

USHORT DevIoGetOPCSizeType(USHORT usObjectType)
{
	USHORT usSize = 0;

	switch (usObjectType)
	{
	case OPCDEVIO_DATA_BOOL:
		usSize = sizeof(BOOL);
		break;
	case OPCDEVIO_DATA_BYTE:
		usSize = sizeof(BYTE);
		break;
	case OPCDEVIO_DATA_CHAR:
		usSize = sizeof(CHAR);
		break;
	case OPCDEVIO_DATA_USHORT:
		usSize = sizeof(USHORT);
		break;
	case OPCDEVIO_DATA_SHORT:
		usSize = sizeof(SHORT);
		break;
	case OPCDEVIO_DATA_UINT:
		usSize = sizeof(UINT);
		break;
	case OPCDEVIO_DATA_INT:
		usSize = sizeof(INT);
		break;
	case OPCDEVIO_DATA_ULONG:
		usSize = sizeof(ULONG);
		break;
	case OPCDEVIO_DATA_LONG:
		usSize = sizeof(LONG);
		break;
	case OPCDEVIO_DATA_FLOAT:
		usSize = sizeof(FLOAT);
		break;
	case OPCDEVIO_DATA_DOUBLE:
		usSize = sizeof(DOUBLE);
		break;
	default:
		usSize = 0;
		break;
	}

	return(usSize);
}

USHORT operator >> (const AutoValue& lhs, std::vector<AutoValue>& rhs)
{
	rhs.clear();

	size_t s = DevIoGetOPCSizeType(lhs.second.sBuffer.usObjectType);
	for (size_t i = 0; i < lhs.second.sBuffer.usLength / s; ++i)
	{
		AutoValue::second_type dv;
		memset(&dv, 0, sizeof dv);
		memcpy(&dv, reinterpret_cast<char*>(lhs.second.sBuffer.pvData) + (i * s), s);

		AutoValue v(lhs.second.sBuffer.usObjectType, dv);
		rhs.push_back(v);
	}

	return DEVIO_OK;
}

USHORT operator >> (const AutoValue& lhs, bool& rhs)
{
#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = lhs.second.unionField ? true : false; return DEVIO_OK;

	switch (lhs.first)
	{
	case OPCDEVIO_DATA_BOOL: rhs = lhs.second.b ? true : false; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_FROM_DEVIO_VALUE)
	}

#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

USHORT operator >> (const AutoValue& lhs, char& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, signed char& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, unsigned char& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, short& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, unsigned short& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, int& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, unsigned int& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, long& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, long long& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, unsigned long& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, float& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue& lhs, double& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

template <class Numeric>
USHORT assignNumericVectorFromValue(const AutoValue& lhs, std::vector<Numeric>& rhs)
{
	if (lhs.first != OPCDEVIO_DATA_ARRAY && rhs.size() != 1)
		return DEVIO_BAD_CONFIG;

	if (lhs.first != OPCDEVIO_DATA_ARRAY)
	{
		Numeric element;
		USHORT ret = assignNumericFromValue(lhs, element);
		rhs.push_back(element);
		return ret;
	}

	if (lhs.second.sBuffer.pvData == 0 && lhs.second.sBuffer.usLength != 0)
		return DEVIO_BAD_CONFIG;

	std::vector<AutoValue> data;
	USHORT status = lhs >> data;
	if (status != DEVIO_OK)
		return status;

	for (size_t i = 0; i < data.size(); ++i)
	{
		Numeric element;
		status = data[i] >> element;
		if (status != DEVIO_OK)
			return status;

		rhs.push_back(element);
	}

	return DEVIO_OK;
}

USHORT operator<<(AutoValue& lhs, bool rhs)
{
#define ASSIGN_TO_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: lhs.second.unionField = static_cast<Type>(rhs ? 1 : 0); return DEVIO_OK;

	switch (lhs.first)
	{
	case OPCDEVIO_DATA_BOOL: lhs.second.b = rhs ? 1 : 0; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_TO_DEVIO_VALUE)
	}

#undef ASSIGN_TO_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

USHORT operator<<(AutoValue& lhs, char rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, signed char rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, unsigned char rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, short rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, unsigned short rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, int rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, unsigned int rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, long rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, unsigned long rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, int64_t rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, float rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, double rhs)
{
	return assignNumericToValue(lhs, rhs);
}

template <class Numeric>
USHORT assignNumericVectorToValue(AutoValue& lhs, std::vector<Numeric> rhs)
{
	if (lhs.first >= DEVIO_DATA_BOOL && lhs.first <= DEVIO_DATA_DOUBLE)
	{
		if (rhs.size() != 1)
			return DEVIO_BAD_CONFIG;

		return assignNumericToValue(lhs, rhs[0]);
	}
	else if (lhs.first == DEVIO_DATA_ARRAY)
	{
		USHORT itemLength = DevIoGetOPCSizeType(lhs.second.sBuffer.usObjectType);
		if (rhs.size() * itemLength > lhs.second.sBuffer.usLengthMax)
			return DEVIO_BAD_CONFIG;

		e_DEVIO_Objects type = static_cast<e_DEVIO_Objects>(lhs.second.sBuffer.usObjectType);
		for (size_t i = 0; i < rhs.size(); ++i)
		{
			AutoValue v(type, _OPCDEVIO_VALUE());
			USHORT s = v << rhs[i];
			if (s != DEVIO_OK)
				return s;

			memcpy(&static_cast<char*>(lhs.second.sBuffer.pvData)[i * DevIoGetOPCSizeType(type)], &v.second, DevIoGetOPCSizeType(type));
		}
		lhs.second.sBuffer.usLength = rhs.size() * DevIoGetOPCSizeType(type);
		return DEVIO_OK;
	}
	else if (lhs.first == DEVIO_DATA_STRING && sizeof(std::vector<Numeric>::value_type) == 1)
	{
		std::string str(rhs.begin(), rhs.end());
		return assignStringToValue(lhs, str.c_str(), str.length());
	}
	return DEVIO_BAD_CONFIG;
}

USHORT operator<<(AutoValue& lhs, std::vector<bool> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, std::vector<char> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, std::vector<short> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, std::vector<long> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, std::vector<int> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, std::vector<float> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, std::vector<double> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, std::vector<unsigned short> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, std::vector<unsigned long> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, std::vector<unsigned int> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, std::vector<byte> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(AutoValue& lhs, const char* rhs)
{
	return assignStringToValue(lhs, rhs, strlen(rhs));
}

USHORT operator<<(AutoValue& lhs, const signed char* rhs)
{
	return assignStringToValue(lhs, rhs, strlen(reinterpret_cast<const char*>(rhs)));
}

USHORT operator<<(AutoValue& lhs, const unsigned char* rhs)
{
	return assignStringToValue(lhs, rhs, strlen(reinterpret_cast<const char*>(rhs)));
}

USHORT operator<<(AutoValue& lhs, const std::string& rhs)
{
	return assignStringToValue(lhs, rhs.c_str(), rhs.size());
}

void Property::dataReadArray(jsoncons::json& json, _OPCDEVIO_VALUE& v)
{
	switch (v.sBuffer.usObjectType)
	{
	case OPCDEVIO_DATA_BOOL:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<bool> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (bool v : data)
			values.push_back(v);
		json = values;
		return;
	}
	case OPCDEVIO_DATA_BYTE:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<BYTE> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (BYTE v : data)
			values.push_back(v);
		json = values;
		return;
	}
	case OPCDEVIO_DATA_SHORT:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<int16_t> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (int16_t v : data)
		{
			values.push_back(v);
		}
		json = values;
		return;
	}
	case OPCDEVIO_DATA_USHORT:
	case OPCDEVIO_DATA_INT:
	case OPCDEVIO_DATA_LONG:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<int32_t> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (int32_t v : data)
		{
			values.push_back(v);
		}
		json = values;
		return;
	}
	case OPCDEVIO_DATA_UINT:
	case OPCDEVIO_DATA_ULONG:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<int64_t> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (int64_t v : data)
		{
			values.push_back(v);
		}
		json = values;
		return;
	}
	case OPCDEVIO_DATA_FLOAT:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<float> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (float v : data)
			values.push_back(v);
		json = values;
		return;
	}
	case OPCDEVIO_DATA_DOUBLE:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<double> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (double v : data)
			values.push_back(v);
		json = values;
		return;
	}
	case OPCDEVIO_DATA_CHAR:
	{
		std::string value((char*)v.sBuffer.pvData, v.sBuffer.usLength);
		try {
			jsoncons::json objValue = jsoncons::json::parse(value);
			if (objValue.type() == jsoncons::json_type::object_value)
			{
				json = objValue;
				return;
			}
		}
		catch (jsoncons::ser_error&)
		{
			bool ok = true;
			jsoncons::json arr(jsoncons::json_array_arg);
			for (char c : value)
			{
				ok = ok && isprint(c);
				arr.push_back(c);
			}
			if (!ok)
			{
				json = arr;
				return;
			}
		}
		json = value;
		return;
	}
	}
}

void Property::dataReadArray(twInfoTable*& it, _OPCDEVIO_VALUE const& v)
{
#define VALUE_TO_INFOTABLE(it, name, v) 			do { if (it == 0) it = twInfoTable_CreateFrom ## name("value", (v)); else twInfoTable_AddRow(it, twInfoTableRow_Create(twPrimitive_CreateFrom ## name(v))); } while(false)

	it = 0;
	switch (v.sBuffer.usObjectType)
	{
	case OPCDEVIO_DATA_BOOL:
	{
		std::vector<bool> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (bool v : data)
			VALUE_TO_INFOTABLE(it, Boolean, v ? TRUE : FALSE);
		return;
	}
	case OPCDEVIO_DATA_BYTE:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<BYTE> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (BYTE v : data)
			VALUE_TO_INFOTABLE(it, Integer, v);
		return;
	}
	case OPCDEVIO_DATA_SHORT:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<int16_t> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (int16_t v : data)
			VALUE_TO_INFOTABLE(it, Integer, v);
		return;
	}
	case OPCDEVIO_DATA_USHORT:
	case OPCDEVIO_DATA_INT:
	case OPCDEVIO_DATA_LONG:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<int32_t> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (int32_t v : data)
			VALUE_TO_INFOTABLE(it, Integer, v);
		return;
	}
	case OPCDEVIO_DATA_UINT:
	case OPCDEVIO_DATA_ULONG:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<int64_t> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (int64_t v : data)
			VALUE_TO_INFOTABLE(it, Integer, v);
		return;
	}
	case OPCDEVIO_DATA_FLOAT:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<float> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (float v : data)
			VALUE_TO_INFOTABLE(it, Number, v);
		return;
	}
	case OPCDEVIO_DATA_DOUBLE:
	{
		jsoncons::json values(jsoncons::json_array_arg);
		std::vector<double> data;
		assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		for (double v : data)
			VALUE_TO_INFOTABLE(it, Number, v);
		return;
	}
	case OPCDEVIO_DATA_CHAR:
	{
		std::string value((char*)v.sBuffer.pvData, v.sBuffer.usLength);
		try {
			jsoncons::json objValue = jsoncons::json::parse(value);
			if (objValue.type() == jsoncons::json_type::object_value)
			{
				auto p = twPrimitive_CreateFromVariable(value.c_str(), TW_JSON, TRUE, value.length());
				if (it == 0)
					it = twInfoTable_CreateFromPrimitive("value", p);
				else
					twInfoTable_AddRow(it, twInfoTableRow_Create(p));
				return;
			}
		}
		catch (jsoncons::ser_error&)
		{
		}
		return;
	}
	}
}

void Property::dataWriteArray(twInfoTable* it, _OPCDEVIO_VALUE& v)
{
	switch (v.sBuffer.usObjectType)
	{
	case OPCDEVIO_DATA_BOOL:
	{
		std::vector<bool> data;
		twList_Foreach(it->rows, [](void* key, size_t key_size, void* d, void* userData) -> int {
			std::vector<bool>& data = *static_cast<std::vector<bool>*>(userData);
			twInfoTableRow* row = (twInfoTableRow*)d;
			twPrimitive* p = twInfoTableRow_GetEntry(row, 0);
			if (p == 0 || p->typeFamily != TW_BOOLEAN)
				return -1;
			data.push_back(p->val.boolean == 0 ? false : true);
			return 0;
			}, &data);
		assignNumericVectorToValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		return;
	}
	case OPCDEVIO_DATA_BYTE:
	case OPCDEVIO_DATA_USHORT:
	case OPCDEVIO_DATA_SHORT:
	case OPCDEVIO_DATA_UINT:
	case OPCDEVIO_DATA_INT:
	case OPCDEVIO_DATA_ULONG:
	case OPCDEVIO_DATA_LONG:
	{
		std::vector<int64_t> data;
		twList_Foreach(it->rows, [](void* key, size_t key_size, void* d, void* userData) -> int {
			std::vector<int64_t>& data = *static_cast<std::vector<int64_t>*>(userData);
			twInfoTableRow* row = (twInfoTableRow*)d;
			twPrimitive* p = twInfoTableRow_GetEntry(row, 0);
			if (p == 0 || p->typeFamily != TW_INTEGER)
				return -1;
			data.push_back(p->val.integer);
			return 0;
			}, &data);
		assignNumericVectorToValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		return;
	}
	case OPCDEVIO_DATA_FLOAT:
	case OPCDEVIO_DATA_DOUBLE:
	{
		std::vector<double> data;
		twList_Foreach(it->rows, [](void* key, size_t key_size, void* d, void* userData) -> int {
			std::vector<double>& data = *static_cast<std::vector<double>*>(userData);
			twInfoTableRow* row = (twInfoTableRow*)d;
			twPrimitive* p = twInfoTableRow_GetEntry(row, 0);
			if (p == 0 || p->typeFamily != TW_NUMBER)
				return -1;
			data.push_back(p->val.number);
			return 0;
			}, &data);
		assignNumericVectorToValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
		return;
	}
	case OPCDEVIO_DATA_CHAR:
	{
		//if (v.sBuffer.pvData == 0)
		//{
		//	m_arrayMemory.reset(new BYTE[Valeur.sBuffer.usLengthMax]);
		//	Valeur.sBuffer.pvData = m_arrayMemory.get();
		//}

		//auto l = sValue.length();
		//if (l > Valeur.sBuffer.usLengthMax)
		//	l = Valeur.sBuffer.usLengthMax;
		//memcpy(Valeur.sBuffer.pvData, sValue.c_str(), l);
	}
	break;
	default:
		return;
	}
}

void Property::isUsed(bool u)
{
	m_used = u;
	if (m_used)
		update();
}


} }