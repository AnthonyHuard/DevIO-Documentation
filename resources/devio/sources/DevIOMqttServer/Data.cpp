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

#pragma warning(disable: 4503)

#include "Data.h"
#include "EventWriteVar.h"
#include "MqttServer.h"

#include <codecvt>
#include <locale>

namespace DevIO { namespace MqttServer {

extern std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> strconverter;

Data::Data(const OPCINFOVAR& sInfoVar, ULONG index, bool ignore)
	: m_index(index)
	, m_ignored(ignore)
	, m_ignoredMsg(false)
	, m_ignoredRead(false)
	, m_ignoredWrite(false)
	, m_ignoredWriteMsg(false)
	, m_address((PSZ)sInfoVar.aucAddress)
	, m_family(sInfoVar.usFamily)
	, m_archive((sInfoVar.ulClients& DEVIO_EXCEL) ? true : false)
	, m_lastValue((sInfoVar.ulClients& DEVIO_ARCHIVES_REALTIME) ? true : false)
	, m_parameters((PSZ)sInfoVar.aucParameters)

{
	*static_cast<POPCINFOVAR>(this) = sInfoVar;
}

void Data::writeVar(Data::Ptr self, OPCINFOVAR& sInfoVar)
{
	if (m_equipmentName != "" && (m_ignored || m_ignoredRead))
	{
		if (!m_ignoredMsg)
		{
			std::string err = m_ignored ? "ignored" : "ignored from read";
			MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(10), (boost::format("<%1%><%2%> --><%3%>")
				% m_equipmentName.c_str()
				% m_dataName.c_str()
				% err.c_str()).str());
			m_ignoredMsg = true;
		}
		return;
	}

	if (m_equipmentName.empty())
		return;

	Equipment::Ptr eq = m_equipment.lock();
	if (!eq || !eq->dataModel() || eq->dataModel()->equipments.count(m_equipmentName) != 0)
		return;

	if (eq->dataModel()->ignoreOnError && sInfoVar.usEtat != OPCDEVIO_QUALITY_GOOD)
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(10), (boost::format("<%1%><%2%> --><ignored on error: %3%>")
			% m_equipmentName.c_str()
			% m_dataName.c_str()
			% sInfoVar.usEtat).str());
		return;
	}

	boost::shared_array<BYTE> arrayMemory;
	if (sInfoVar.iFormat == OPCDEVIO_DATA_STRING || sInfoVar.iFormat == OPCDEVIO_DATA_ARRAY)
	{
		arrayMemory.reset(new BYTE[sInfoVar.Valeur.sBuffer.usLengthMax]);
		memcpy(arrayMemory.get(), sInfoVar.Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.usLength);
		sInfoVar.Valeur.sBuffer.pvData = arrayMemory.get();
	}

	Event::Ptr evnt(new EventWriteVar(eq->dataModel(), self, sInfoVar, arrayMemory));
	MqttServer::global().queueDelayedPublish(evnt);
}

void Data::set(_OPCDEVIO_VALUE& v, FILETIME& t, USHORT& s, const boost::shared_array<BYTE> &m, USHORT tr, BOOL hv, BOOL h)
{
	bHisto = h;
	if (reinterpret_cast<uint64_t&>(t) <= reinterpret_cast<uint64_t&>(fTime))
		return;

	Valeur = v;
	fTime = t;
	usEtat = s;
	m_arrayMemory = m;
	usTypeRecord = tr;
	bHistoValue = hv;
}

void Data::registerData()
{
	bool ignore;
	MqttServer::global().cleanPath(*this, m_equipmentName, m_dataName, m_blocName, ignore);
}

void Data::setEquipment(std::shared_ptr<Equipment> e)
{
	m_equipment = e;
	m_equipmentName = e->name();
	registerData();
}

void Data::writeDiscoverArray(std::map<std::string, json_spirit::mArray>& discoverdata)
{ 
	if (m_ignored)
		return;

	json_spirit::mObject discoverObj;
	discoverObj["dataName"] = m_dataName;
	discoverObj["address"] = m_address;
	discoverObj["parameters"] = m_parameters;
	discoverObj["format"] = OPCType2DevIOType((USHORT)iFormat); // conversion to devio type
	discoverObj["family"] = m_family;
	discoverObj["type"] = (USHORT)iType;
	discoverObj["histo"] = bHisto;
	discoverObj["archive"] = m_archive;
	discoverObj["lastValue"] = m_lastValue;
	if ((discoverObj["format"] == DEVIO_DATA_STRING) || (discoverObj["format"] == DEVIO_DATA_ARRAY))
	{
		discoverObj["element"] = OPCType2DevIOType(Valeur.sBuffer.usObjectType); // conversion to devio type
		discoverObj["size"] = Valeur.sBuffer.usLengthMax;
	}

	dataRead(discoverObj["dataValue"], iFormat, Valeur);
	discoverObj["dataState"] = usEtat;
	discoverObj["timestamp"] = MqttServer::filetimeToTimetMs(fTime);

	std::map<std::string, json_spirit::mArray>::iterator it = discoverdata.find(m_blocName);
	if (it != discoverdata.end())
		it->second.push_back(discoverObj);
	else
	{
		json_spirit::mArray dataArray;
		dataArray.push_back(discoverObj);
		discoverdata.insert(std::pair<std::string, json_spirit::mArray>(m_blocName, dataArray));
	}
}

bool Data::dataRead(json_spirit::mValue& sValue)
{
	return dataRead(sValue, iFormat, Valeur);
}

bool Data::dataRead(json_spirit::mValue& sValue, int iFormat, _OPCDEVIO_VALUE& v)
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
		sValue = v.us;
		break;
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
		sValue = dataReadArray(v);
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

typedef std::pair<USHORT, _OPCDEVIO_VALUE> AutoValue;

template <class Numeric>
USHORT assignNumericFromValue(const AutoValue & lhs, Numeric & rhs)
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
USHORT assignNumericFromValue(const AutoValue & lhs, bool & rhs)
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
		usSize = sizeof(ULONG64);
		break;
	case OPCDEVIO_DATA_LONG:
		usSize = sizeof(LONG64);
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

USHORT operator >> (const AutoValue & lhs, std::vector<AutoValue> & rhs)
{
	rhs.clear();

	size_t s = DevIoGetOPCSizeType(lhs.second.sBuffer.usObjectType);
	for (size_t i = 0; i < lhs.second.sBuffer.usLength / s; ++i)
	{
		AutoValue::second_type dv;
		memset(&dv, 0, sizeof dv);
		memcpy(&dv, reinterpret_cast<char *>(lhs.second.sBuffer.pvData) + (i * s), s);

		AutoValue v(lhs.second.sBuffer.usObjectType, dv);
		rhs.push_back(v);
	}

	return DEVIO_OK;
}

USHORT operator >> (const AutoValue & lhs, bool & rhs)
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

USHORT operator >> (const AutoValue & lhs, char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, signed char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, unsigned char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, short & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, unsigned short & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, int & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, unsigned int & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, long & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, long long & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, unsigned long & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, float & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, double & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

template <class Numeric>
USHORT assignNumericVectorFromValue(const AutoValue & lhs, std::vector<Numeric>& rhs)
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

json_spirit::mValue Data::dataReadArray()
{
	return dataReadArray(Valeur);
}

json_spirit::mValue Data::dataReadArray(_OPCDEVIO_VALUE& v)
{
	switch (v.sBuffer.usObjectType)
	{
		case OPCDEVIO_DATA_BOOL:
		{
			json_spirit::mArray values;
			std::vector<bool> data;
			assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
			for(bool v: data)
				values.push_back(v);
			return values;
		}
		case OPCDEVIO_DATA_BYTE:
		{
			json_spirit::mArray values;
			std::vector<BYTE> data;
			assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
			for(BYTE v: data)
				values.push_back(v);
			return values;
		}
		case OPCDEVIO_DATA_SHORT:
		{
			json_spirit::mArray values;
			std::vector<int16_t> data;
			assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
			for(int16_t v: data)
			{
				values.push_back(v);
			}
			return values;
		}
		case OPCDEVIO_DATA_USHORT:
		case OPCDEVIO_DATA_INT:
		case OPCDEVIO_DATA_LONG:
		{
			json_spirit::mArray values;
			std::vector<int32_t> data;
			assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
			for(int32_t v: data)
			{
				values.push_back(v);
			}
			return values;
		}
		case OPCDEVIO_DATA_UINT:
		case OPCDEVIO_DATA_ULONG:
		{
			json_spirit::mArray values;
			std::vector<int64_t> data;
			assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
			for(int64_t v: data)
			{
				values.push_back(v);
			}
			return values;
		}
		case OPCDEVIO_DATA_FLOAT:
		{
			json_spirit::mArray values;
			std::vector<float> data;
			assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
			for(float v: data)
				values.push_back(v);
			return values;
		}
		case OPCDEVIO_DATA_DOUBLE:
		{
			json_spirit::mArray values;
			std::vector<double> data;
			assignNumericVectorFromValue(AutoValue(OPCDEVIO_DATA_ARRAY, v), data);
			for(double v: data)
				values.push_back(v);
			return values;
		}
		case OPCDEVIO_DATA_CHAR:
		{
			try {
				if (v.sBuffer.pvData == 0)
					return json_spirit::mValue();
				std::string value((char*)v.sBuffer.pvData, v.sBuffer.usLength);
				json_spirit::mValue objValue;
				if (!value.empty() && json_spirit::read_string(value, objValue) && objValue.type() == json_spirit::obj_type)
					return objValue;
				return json_spirit::mValue(value);
			}
			catch (std::string const&)
			{
				return json_spirit::mValue();
			}
			catch (std::exception& e)
			{
				return json_spirit::mValue();
			}
		}
	}

	return json_spirit::mValue();
}

void Data::dataWrite(const std::string& sValue, bool noUpdate)
{
	if (m_equipmentName != "" && m_ignoredWrite)
	{
		if (!m_ignoredWriteMsg)
		{
			MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("<%1%><%2%> --> ignored from write")
				% m_equipmentName
				% m_dataName).str());
			m_ignoredWriteMsg = true;
		}
		return;
	}
	
	if (iType == OPCDEVIO_INPUT)
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("<%1%><%2%> --> Bad IO Type for output")
			% m_equipmentName
			% m_dataName).str());
		return;
	}

	switch (iFormat)
	{
		case OPCDEVIO_DATA_BOOL:
			{
			bool v;
				if (!stringToValue(sValue.c_str(), v))
					return;
				Valeur.b = v ? TRUE : FALSE;
			}
			break;
		case OPCDEVIO_DATA_BYTE:
		case OPCDEVIO_DATA_CHAR:
		case OPCDEVIO_DATA_USHORT:
		case OPCDEVIO_DATA_SHORT:
		case OPCDEVIO_DATA_INT:
		case OPCDEVIO_DATA_UINT:
		case OPCDEVIO_DATA_ULONG:
		case OPCDEVIO_DATA_LONG:
			{
				if (!stringToValue(sValue.c_str(), Valeur.i))
					return;
			}
			break;
		case OPCDEVIO_DATA_FLOAT:
			{
				if (!stringToValue(sValue.c_str(), Valeur.f))
					return;
			}
			break;
		case OPCDEVIO_DATA_DOUBLE:
			{
				if (!stringToValue(sValue.c_str(), Valeur.d))
					return;
			}
			break;
		case OPCDEVIO_DATA_ARRAY:
			dataWriteArray(sValue);
			break;
		case OPCDEVIO_DATA_STRING:
			if (this->Valeur.sBuffer.usObjectType == OPCDEVIO_DATA_USHORT)
			{
				if (Valeur.sBuffer.pvData == 0)
				{
					m_arrayMemory.reset(new BYTE[Valeur.sBuffer.usLengthMax]);
					Valeur.sBuffer.pvData = m_arrayMemory.get();
				}

				std::wstring ws = strconverter.from_bytes(sValue.c_str());
				if (ws.length() > Valeur.sBuffer.usLengthMax / 2)
					ws.erase(Valeur.sBuffer.usLengthMax / 2);
				memcpy(Valeur.sBuffer.pvData, ws.c_str(), ws.length() * 2);
				Valeur.sBuffer.usLength = ws.length() * 2;
				}
			else
				return;
			break;
		default:
			return;
	}

	MqttServer::global().pushData(this, noUpdate);
}

void Data::dataWriteArray(const std::string& sValue)
{
	switch (Valeur.sBuffer.usObjectType)
	{
		case OPCDEVIO_DATA_BOOL:
		case OPCDEVIO_DATA_BYTE:
		case OPCDEVIO_DATA_USHORT:
		case OPCDEVIO_DATA_SHORT:
		case OPCDEVIO_DATA_UINT:
		case OPCDEVIO_DATA_INT:
		case OPCDEVIO_DATA_ULONG:
		case OPCDEVIO_DATA_LONG:
		case OPCDEVIO_DATA_FLOAT:
		case OPCDEVIO_DATA_DOUBLE:
			break;
		case OPCDEVIO_DATA_CHAR:
			{
				if (Valeur.sBuffer.pvData == 0)
				{
					m_arrayMemory.reset(new BYTE[Valeur.sBuffer.usLengthMax]);
					Valeur.sBuffer.pvData = m_arrayMemory.get();
				}

				auto l = sValue.length();
				if (l > Valeur.sBuffer.usLengthMax)
					l = Valeur.sBuffer.usLengthMax;
				memcpy(Valeur.sBuffer.pvData, sValue.c_str(), l);
				}
			break;
		default:
			return;
	}
}

USHORT Data::OPCType2DevIOType(USHORT format)
{
	USHORT usDevIOType = DEVIO_OK;
	switch (format)
	{
		case OPCDEVIO_DATA_BOOL:
			usDevIOType = DEVIO_DATA_BOOL;
			break;
		case OPCDEVIO_DATA_BYTE:
			usDevIOType = DEVIO_DATA_BYTE;
			break;
		case OPCDEVIO_DATA_CHAR:
			usDevIOType = DEVIO_DATA_CHAR;
			break;
		case OPCDEVIO_DATA_USHORT:
			usDevIOType = DEVIO_DATA_USHORT;
			break;
		case OPCDEVIO_DATA_SHORT:
			usDevIOType = DEVIO_DATA_SHORT;
			break;
		case OPCDEVIO_DATA_INT:
			usDevIOType = DEVIO_DATA_INT;
			break;
		case OPCDEVIO_DATA_UINT:
			usDevIOType = DEVIO_DATA_UINT;
			break;
		case OPCDEVIO_DATA_ULONG:
			usDevIOType = DEVIO_DATA_ULONG;
			break;
		case OPCDEVIO_DATA_LONG:
			usDevIOType = DEVIO_DATA_LONG;
			break;
		case OPCDEVIO_DATA_FLOAT:
			usDevIOType = DEVIO_DATA_FLOAT;
			break;
		case OPCDEVIO_DATA_DOUBLE:
			usDevIOType = DEVIO_DATA_DOUBLE;
			break;
		case OPCDEVIO_DATA_STRING:
			usDevIOType = DEVIO_DATA_STRING;
			break;
		case OPCDEVIO_DATA_ARRAY:
			usDevIOType = DEVIO_DATA_ARRAY;
			break;
		default:
			usDevIOType = DEVIO_NO_DATA;
			break;
		}

	return usDevIOType;
}
}}