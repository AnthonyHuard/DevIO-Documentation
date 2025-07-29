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

#pragma warning(disable: 4503 4793)

#include "Data.h"
#include "EventWriteVar.h"
#include "EventHubServer.h"

namespace DevIO { namespace EventHubServer {

Data::Data(const OPCINFOVAR& sInfoVar, ULONG index, bool ignore)
	: m_index(index)
	, m_ignored(ignore)
	, m_ignoredRead(false)
	, m_ignoredWrite(false)
	, m_address((PSZ)sInfoVar.aucAddress)
{
	*static_cast<POPCINFOVAR>(this) = sInfoVar;
}

void Data::writeVar(Data::Ptr self, OPCINFOVAR& sInfoVar)
{
	if (m_equipmentName != "" && (m_ignored || m_ignoredRead))
	{
		std::string err = m_ignored ? "ignored" : "ignored from read";
		return;
	}

	if (m_equipmentName.empty())
		return;

	Equipment::Ptr eq = m_equipment.lock();
	if (!eq || !eq->dataModel() || eq->dataModel()->equipments.count(m_equipmentName) != 0)
		return;

	boost::shared_array<BYTE> arrayMemory;
	if (sInfoVar.iFormat == OPCDEVIO_DATA_STRING || sInfoVar.iFormat == OPCDEVIO_DATA_ARRAY)
	{
		arrayMemory.reset(new BYTE[sInfoVar.Valeur.sBuffer.usLengthMax]);
		memcpy(arrayMemory.get(), sInfoVar.Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.usLength);
		sInfoVar.Valeur.sBuffer.pvData = arrayMemory.get();
	}

	Event::Ptr evnt(new EventWriteVar(eq->dataModel(), self, sInfoVar, arrayMemory));
	EventHubServer::global().queueDelayedPublish(evnt);
}

void Data::set(_OPCDEVIO_VALUE& v, FILETIME& t, USHORT& s, const boost::shared_array<BYTE> &m, USHORT tr, BOOL h, BOOL isH)
{
	if (reinterpret_cast<uint64_t&>(t) <= reinterpret_cast<uint64_t&>(fTime))
		return;

	Valeur = v;
	fTime = t;
	usEtat = s;
	m_arrayMemory = m;
	usTypeRecord = tr;
	bHistoValue = h;
	bHisto = isH;
}

void Data::registerData()
{
	bool ignore;
	EventHubServer::global().cleanPath(*this, m_equipmentName, m_dataName, m_blocName, ignore);
}

void Data::setEquipment(std::shared_ptr<Equipment> e)
{
	m_equipment = e;
	m_equipmentName = e->name();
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
		sValue = v.b;
		break;
	case OPCDEVIO_DATA_BYTE:
	case OPCDEVIO_DATA_CHAR:
	case OPCDEVIO_DATA_USHORT:
	case OPCDEVIO_DATA_SHORT:
	case OPCDEVIO_DATA_INT:
	case OPCDEVIO_DATA_UINT:
	case OPCDEVIO_DATA_ULONG:
	case OPCDEVIO_DATA_LONG:
		sValue = v.i;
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
		std::auto_ptr<char> buffer(new char[v.sBuffer.usLength + 2]);
		std::auto_ptr<wchar_t> src(new wchar_t[(v.sBuffer.usLength / 2) + 1]);
		memcpy(src.get(), v.sBuffer.pvData, v.sBuffer.usLength);
		src.get()[v.sBuffer.usLength / 2] = L'\0';
		size_t s = wcstombs(buffer.get(), src.get(), v.sBuffer.usLength);
		if (s != (size_t)-1)
		{
			buffer.get()[s] = '\0';
			sValue = std::string(buffer.get());
		}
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

USHORT operator >> (const AutoValue & lhs, std::vector<AutoValue> & rhs)
{
	rhs.clear();

	size_t s = DevIoGetSizeType(lhs.second.sBuffer.usObjectType);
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
		for (bool v : data)
			values.push_back(v);
		return values;
	}
	case OPCDEVIO_DATA_BYTE:
	{
		json_spirit::mArray values;
		std::vector<BYTE> data;
		assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, v), data);
		for (BYTE v : data)
			values.push_back(v);
		return values;
	}
	case OPCDEVIO_DATA_USHORT:
	case OPCDEVIO_DATA_SHORT:
	case OPCDEVIO_DATA_UINT:
	case OPCDEVIO_DATA_INT:
	case OPCDEVIO_DATA_ULONG:
	case OPCDEVIO_DATA_LONG:
	{
		json_spirit::mArray values;
		std::vector<int32_t> data;
		assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, v), data);
		for (int32_t v : data)
		{
			values.push_back(v);
		}
		return values;
	}
	case OPCDEVIO_DATA_FLOAT:
	{
		json_spirit::mArray values;
		std::vector<float> data;
		assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, v), data);
		for (float v : data)
			values.push_back(v);
		return values;
	}
	case OPCDEVIO_DATA_DOUBLE:
	{
		json_spirit::mArray values;
		std::vector<double> data;
		assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, v), data);
		for (double v : data)
			values.push_back(v);
		return values;
	}
	case OPCDEVIO_DATA_CHAR:
	{
		std::auto_ptr<char> buffer(new char[v.sBuffer.usLength + 2]);
		strncpy(buffer.get(), (char*)v.sBuffer.pvData, v.sBuffer.usLength);
		buffer.get()[v.sBuffer.usLength] = '\0';
		json_spirit::mValue objValue;
		if (json_spirit::read_string(std::string(buffer.get()), objValue) && objValue.type() == json_spirit::obj_type)
			return objValue;
		return json_spirit::mValue(buffer.get());
	}
	}

	return json_spirit::mValue();
}

void Data::dataWrite(const std::string& sValue, bool noUpdate)
{
	if (m_equipmentName != "" && m_ignoredWrite)
	{	
		return;
	}

	if (iType == OPCDEVIO_INPUT)
	{
		return;
	}

	switch (iFormat)
		{
		case OPCDEVIO_DATA_BOOL:
		{
			if (!stringToValue(sValue.c_str(), Valeur.b))
				return;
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

			std::auto_ptr<wchar_t> buffer(new wchar_t[Valeur.sBuffer.usLengthMax / 2]);
			size_t s = mbstowcs(buffer.get(), sValue.c_str(), Valeur.sBuffer.usLengthMax / 2);
			if (s != (size_t)-1)
			{
				Valeur.sBuffer.usLength = (USHORT)s * 2;
				memcpy(Valeur.sBuffer.pvData, buffer.get(), (USHORT)s * 2);
			}
		}
		else
			return;
		break;
	default:
		return;
	}

	EventHubServer::global().pushData(this, noUpdate);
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

			std::auto_ptr<wchar_t> buffer(new wchar_t[Valeur.sBuffer.usLengthMax]);
			size_t s = mbstowcs(buffer.get(), sValue.c_str(), Valeur.sBuffer.usLengthMax);
			if (s != (size_t)-1)
			{
				Valeur.sBuffer.usLength = (USHORT)s;
				std::wstring ws(buffer.get());
				std::string src(ws.begin(), ws.end());
				src[s] = '\0';
				strncpy((char*)Valeur.sBuffer.pvData, src.c_str(), Valeur.sBuffer.usLength);
			}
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