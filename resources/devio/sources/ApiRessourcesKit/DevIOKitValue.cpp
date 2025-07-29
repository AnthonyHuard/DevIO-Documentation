//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4251 4800 )
#endif

#define _DEVIO_KIT_
#define BUFFER_LENGTH_MAX		256

#include "DevIOKitValue.h"

#include <sstream>
#include <memory>
#include <time.h>
#include <bitset>
#include <comdef.h>

namespace DevIO { namespace kit
{

#define FOR_EACH_1BYTE_DEVIO_TYPE( doMacro ) \
	doMacro( DEVIO_DATA_BYTE,	by,	BYTE ) \
	doMacro( DEVIO_DATA_UCHAR,	uc,	UCHAR ) \
	doMacro( DEVIO_DATA_CHAR,	c,	CHAR )

#define FOR_EACH_nBYTES_DEVIO_TYPE( doMacro ) \
	doMacro( DEVIO_DATA_USHORT,	us,	USHORT ) \
	doMacro( DEVIO_DATA_SHORT,	s,	SHORT ) \
	doMacro( DEVIO_DATA_UINT,	ui,	UINT ) \
	doMacro( DEVIO_DATA_INT,	i,	INT ) \
	doMacro( DEVIO_DATA_ULONG,	ul,	ULONG64 ) \
	doMacro( DEVIO_DATA_LONG,	l,	LONG64 )

#define FOR_EACH_INTEGER_DEVIO_TYPE( doMacro ) \
	FOR_EACH_1BYTE_DEVIO_TYPE( doMacro ) \
	FOR_EACH_nBYTES_DEVIO_TYPE( doMacro )

#define FOR_EACH_REAL_DEVIO_TYPE( doMacro ) \
	doMacro( DEVIO_DATA_FLOAT,	f,	FLOAT ) \
	doMacro( DEVIO_DATA_DOUBLE,	d,	DOUBLE )

#define FOR_EACH_NUMERIC_DEVIO_TYPE( doMacro ) \
	FOR_EACH_INTEGER_DEVIO_TYPE( doMacro ) \
	FOR_EACH_REAL_DEVIO_TYPE( doMacro )

#define FOR_EACH_SCALAR_DEVIO_TYPE( doMacro ) \
	doMacro( DEVIO_DATA_BOOL,	b,	BOOL ) \
	FOR_EACH_NUMERIC_DEVIO_TYPE( doMacro )


// class ConstValue

std::string ConstValue::arrayStart;
std::string ConstValue::arraySeparator = ",";
std::string ConstValue::arrayEnd;

void ConstValue::arrayDelimiters(const std::string st, const std::string se, const std::string en)
{
	arrayStart = st;
	arraySeparator = se;
	arrayEnd = en;
}

ConstValue::ConstValue(e_DEVIO_Objects aType, const _DEVIO_VALUE & aValue)
	: type( aType )
	, m_value( aValue )
{
}

const _DEVIO_VALUE & ConstValue::value() const
{
	return m_value;
}

void ConstValue::copyTo(_DEVIO_VALUE & destination) const
{
	switch ( type )
	{
		case DEVIO_DATA_ARRAY:
		case DEVIO_DATA_STRING:
			destination.sBuffer.usLength = m_value.sBuffer.usLength;
			if ( destination.sBuffer.usLength > destination.sBuffer.usLengthMax )
			{
				destination.sBuffer.usLength = destination.sBuffer.usLengthMax;
			}
			memcpy( destination.sBuffer.pvData, m_value.sBuffer.pvData, destination.sBuffer.usLength );
			break;

		default:
			destination = m_value;
	}
}


// class Value

Value::Value(e_DEVIO_Objects aType, _DEVIO_VALUE & aValue)
	: ConstValue( aType, aValue )
{
}

_DEVIO_VALUE & Value::value()
{
	return const_cast<_DEVIO_VALUE &>(m_value);
}

void Value::reset()
{
	_DEVIO_VALUE & lValue = value();

	switch ( type )
	{
		case DEVIO_DATA_BOOL:	lValue.b = false; break;
		case DEVIO_DATA_BYTE:	lValue.by = 0; break;
		case DEVIO_DATA_UCHAR:	lValue.uc = 0; break;
		case DEVIO_DATA_CHAR:	lValue.c = 0; break;
		case DEVIO_DATA_USHORT:	lValue.us = 0; break;
		case DEVIO_DATA_SHORT:	lValue.s = 0; break;
		case DEVIO_DATA_UINT:	lValue.ui = 0; break;
		case DEVIO_DATA_INT:	lValue.i = 0; break;
		case DEVIO_DATA_ULONG:	lValue.ul = 0; break;
		case DEVIO_DATA_LONG:	lValue.l = 0; break;
		case DEVIO_DATA_FLOAT:	lValue.f = 0; break;
		case DEVIO_DATA_DOUBLE:	lValue.d = 0; break;
		case DEVIO_DATA_ARRAY:
		case DEVIO_DATA_STRING:
			lValue.sBuffer.usLength = 0;
			memset(lValue.sBuffer.pvData, 0, lValue.sBuffer.usLengthMax);
			break;
	}
}


// class AutoValue

AutoValue::AutoValue(e_DEVIO_Objects aType, USHORT bufferNbElementMax, e_DEVIO_Objects bufferType)
	: Value( aType, m_value )
{
	switch ( type )
	{
		case DEVIO_DATA_ARRAY:
		case DEVIO_DATA_STRING:
			initBuffer( bufferNbElementMax * typeSize(bufferType), bufferType );
	}
}

AutoValue::AutoValue(e_DEVIO_Objects aType, const _DEVIO_VALUE & aValue)
	: Value( aType, m_value )
	, m_value(aValue)
{
	switch ( type )
	{
		case DEVIO_DATA_ARRAY:
		case DEVIO_DATA_STRING:
			initBuffer( aValue.sBuffer.usLengthMax, static_cast<e_DEVIO_Objects>( aValue.sBuffer.usObjectType ) );
			m_value.sBuffer.usLength = aValue.sBuffer.usLength;
			if ( m_value.sBuffer.usLength > m_value.sBuffer.usLengthMax )
				m_value.sBuffer.usLength = m_value.sBuffer.usLengthMax;
			memcpy( m_value.sBuffer.pvData, aValue.sBuffer.pvData, m_value.sBuffer.usLength );
	}
}

AutoValue::AutoValue(const AutoValue & rhs)
	: Value( rhs.type, m_value )
	, m_value(rhs.m_value)
{
	switch ( type )
	{
		case DEVIO_DATA_ARRAY:
		case DEVIO_DATA_STRING:
			initBuffer( rhs.m_value.sBuffer.usLengthMax, static_cast<e_DEVIO_Objects>( rhs.m_value.sBuffer.usObjectType ) );
			m_value.sBuffer.usLength = rhs.m_value.sBuffer.usLength;
			if ( m_value.sBuffer.usLength > m_value.sBuffer.usLengthMax )
			{
				m_value.sBuffer.usLength = m_value.sBuffer.usLengthMax;
			}
			memcpy( m_value.sBuffer.pvData, rhs.m_value.sBuffer.pvData, m_value.sBuffer.usLength );
			break;

		default:
			m_value = rhs.m_value;
	}
}

AutoValue::~AutoValue()
{
	switch ( type )
	{
		case DEVIO_DATA_ARRAY:
		case DEVIO_DATA_STRING:
			delete static_cast<char *>( m_value.sBuffer.pvData );
	}
}

AutoValue & AutoValue::operator=(const AutoValue & rhs)
{
	if ( this != &rhs )
	{
		switch ( type )
		{
			case DEVIO_DATA_ARRAY:
			case DEVIO_DATA_STRING:
				delete static_cast<char *>( m_value.sBuffer.pvData );
				initBuffer( rhs.m_value.sBuffer.usLengthMax, static_cast<e_DEVIO_Objects>( rhs.m_value.sBuffer.usObjectType ) );
				m_value.sBuffer.usLength = rhs.m_value.sBuffer.usLength;
				if ( m_value.sBuffer.usLength > m_value.sBuffer.usLengthMax )
				{
					m_value.sBuffer.usLength = m_value.sBuffer.usLengthMax;
				}
				if (rhs.m_value.sBuffer.pvData != 0)
					memcpy( m_value.sBuffer.pvData, rhs.m_value.sBuffer.pvData, m_value.sBuffer.usLength );
				break;

			default:
				m_value = rhs.m_value;
		}
	}

	return *this;
}

void AutoValue::initBuffer(USHORT bufferLengthMax, e_DEVIO_Objects bufferType)
{
	m_value.sBuffer.usObjectType = bufferType;
	m_value.sBuffer.usLengthMax = bufferLengthMax;
	m_value.sBuffer.pvData = new char[ bufferLengthMax ];
}

USHORT AutoValue::typeSize(e_DEVIO_Objects aType)
{
	#define RETURN_TYPE_SIZE( typeChoice, unionField, Type ) \
		case typeChoice: return sizeof(Type);

	switch ( aType )
	{
		FOR_EACH_SCALAR_DEVIO_TYPE( RETURN_TYPE_SIZE )
	}

	#undef RETURN_TYPE_SIZE

	return 0;
}

USHORT AutoValue::typeSize(USHORT aType)
{
	return typeSize(static_cast<e_DEVIO_Objects>(aType));
}

// class RefValue

RefValue::RefValue(e_DEVIO_Objects aType, _DEVIO_VALUE & aValue)
	: Value( aType, aValue )
{
}

RefValue & RefValue::operator=(const Value & rhs)
{
	rhs.copyTo(value());
	return *this;
}

// class ConstRefValue

ConstRefValue::ConstRefValue(e_DEVIO_Objects aType, const _DEVIO_VALUE & aValue)
	: ConstValue( aType, aValue )
{
}


// Operators >>

template <class Numeric>
USHORT assignNumericFromValue(const ConstValue & lhs, Numeric & rhs)
{
	#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = static_cast<Numeric>(lhs.value().unionField); return DEVIO_OK;

	switch ( lhs.type )
	{
		case DEVIO_DATA_BOOL: rhs = static_cast<Numeric>(lhs.value().b ? 1 : 0); return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE( ASSIGN_FROM_DEVIO_VALUE )
	}

	#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

USHORT operator>>(const ConstValue & lhs, bool & rhs)
{
	#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = lhs.value().unionField ? true : false; return DEVIO_OK;

	switch ( lhs.type )
	{
		case DEVIO_DATA_BOOL: rhs = lhs.value().b ? true : false; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE( ASSIGN_FROM_DEVIO_VALUE )
	}

	#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

USHORT operator>>(const ConstValue & lhs, char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, signed char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, unsigned char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, short & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, unsigned short & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, int & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, unsigned int & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, long & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, unsigned long & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue& lhs, long long& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue& lhs, unsigned long long& rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, float & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, double & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, std::string & rhs)
{
	if ( lhs.type >= DEVIO_DATA_BOOL && lhs.type <= DEVIO_DATA_DOUBLE )
	{
		std::ostringstream oss;
		#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
			case typeChoice: oss << lhs.value().unionField; break;

		switch ( lhs.type )
		{
			ASSIGN_FROM_DEVIO_VALUE( DEVIO_DATA_BOOL,	b,	BOOL )
			case DEVIO_DATA_BYTE: oss << (int)lhs.value().by; break;
			case DEVIO_DATA_UCHAR: oss << (int)lhs.value().uc; break;
			case DEVIO_DATA_CHAR: oss << lhs.value().c; break;
			FOR_EACH_nBYTES_DEVIO_TYPE( ASSIGN_FROM_DEVIO_VALUE )
			FOR_EACH_REAL_DEVIO_TYPE( ASSIGN_FROM_DEVIO_VALUE )
			default:
				return DEVIO_BAD_CONFIG;
		}

		#undef ASSIGN_FROM_DEVIO_VALUE

		rhs = oss.str();

		return DEVIO_OK;
	}
	else if ( lhs.type == DEVIO_DATA_STRING || lhs.type == DEVIO_DATA_ARRAY )
	{
		switch ( lhs.value().sBuffer.usObjectType )
		{
			case DEVIO_DATA_BYTE:
			case DEVIO_DATA_UCHAR:
			case DEVIO_DATA_CHAR:
				if ( lhs.value().sBuffer.pvData == 0 || lhs.value().sBuffer.usLength == 0 )
				{
					rhs.erase();
				}
				else
				{
					rhs.assign( reinterpret_cast<const char * const>(lhs.value().sBuffer.pvData), lhs.value().sBuffer.usLength );
				}
				return DEVIO_OK;
			case DEVIO_DATA_USHORT:
				if ( lhs.value().sBuffer.pvData == 0 || lhs.value().sBuffer.usLength == 0 )
				{
					rhs.erase();
				}
				else
				{
#if (_MSC_VER >= 1600)
					typedef wchar_t DEVIO_CHAR_TYPE;
#else
					typedef unsigned short DEVIO_CHAR_TYPE;
#endif		

					std::auto_ptr<char> outbuf(new char[lhs.value().sBuffer.usLengthMax]);
					std::auto_ptr<DEVIO_CHAR_TYPE> inbuf(new DEVIO_CHAR_TYPE[lhs.value().sBuffer.usLength + 1]);
					memcpy(inbuf.get(), reinterpret_cast<wchar_t *>(lhs.value().sBuffer.pvData), lhs.value().sBuffer.usLength);
					inbuf.get()[lhs.value().sBuffer.usLength / 2] = L'\0';
					size_t lg = wcstombs(outbuf.get(), inbuf.get(), lhs.value().sBuffer.usLengthMax);

					if (lg == (size_t)-1)
						return DEVIO_NO_OK;

					rhs.assign( outbuf.get(), lg );
				}
				return DEVIO_OK;
			default:
				if ( lhs.value().sBuffer.pvData == 0 || lhs.value().sBuffer.usLength == 0 )
				{
					rhs.erase();
				}
				else
				{
					std::string buffer = ConstValue::arrayStart;
					std::vector<AutoValue> values;
					lhs >> values;
					for (size_t i = 0; i < values.size(); ++i)
					{
						std::string buf;
						values[i] >> buf;
						if (i != 0)
							buffer += ConstValue::arraySeparator;
						buffer += buf;
					}
					buffer += ConstValue::arrayStart;
					rhs.assign( buffer );
				}
				return DEVIO_OK;
		}
	}

	return DEVIO_BAD_CONFIG;
}

template <class Numeric>
USHORT assignVectorFromValue(const ConstValue & lhs, std::vector<Numeric> & rhs)
{
	if (lhs.type == DEVIO_DATA_ARRAY && lhs.value().sBuffer.pvData != 0)
	{
		rhs.clear();

		size_t s = AutoValue::typeSize(lhs.value().sBuffer.usObjectType);
		for (int i = 0; i < lhs.value().sBuffer.usLength / s; ++i)
		{
			_DEVIO_VALUE dv;
			memset(&dv, 0, sizeof dv);
			memcpy(&dv, reinterpret_cast<char *>(lhs.value().sBuffer.pvData) + (i * s), s);

			AutoValue v(static_cast<e_DEVIO_Objects>(lhs.value().sBuffer.usObjectType), dv);
			Numeric n;
			v >> n;
			rhs.push_back(n);
		}

		return DEVIO_OK;
	}

	return DEVIO_BAD_CONFIG;
}

USHORT operator>>(const ConstValue & lhs, std::vector<AutoValue> & rhs)
{
	if (lhs.type == DEVIO_DATA_ARRAY && lhs.value().sBuffer.pvData != 0)
	{
		rhs.clear();

		size_t s = AutoValue::typeSize(lhs.value().sBuffer.usObjectType);
		for (size_t i = 0; i < lhs.value().sBuffer.usLength / s; ++i)
		{
			_DEVIO_VALUE dv;
			memset(&dv, 0, sizeof dv);
			memcpy(&dv, reinterpret_cast<char *>(lhs.value().sBuffer.pvData) + (i * s), s);

			AutoValue v(static_cast<e_DEVIO_Objects>(lhs.value().sBuffer.usObjectType), dv);
			rhs.push_back(v);
		}

		return DEVIO_OK;
	}

	return DEVIO_BAD_CONFIG;
}

template <class Numeric>
USHORT assignNumericVectorFromValue(const ConstValue & lhs, std::vector<Numeric>& rhs)
{
	if (lhs.type != DEVIO_DATA_ARRAY && rhs.size() != 1)
		return DEVIO_BAD_CONFIG;

	if (lhs.type != DEVIO_DATA_ARRAY)
	{
		Numeric element;
		rhs.push_back(element);
		return assignNumericFromValue(lhs, (Numeric&)rhs[0]);
	}

	if (lhs.value().sBuffer.pvData == 0 && lhs.value().sBuffer.usLength != 0)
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

USHORT operator>>(const ConstValue & lhs, std::vector<bool> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, std::vector<char> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, std::vector<short> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, std::vector<long> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue& lhs, std::vector<long long>& rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}

USHORT operator>>(const ConstValue & lhs, std::vector<int> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}
USHORT operator>>(const ConstValue & lhs, std::vector<float> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}
USHORT operator>>(const ConstValue & lhs, std::vector<double> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}
USHORT operator>>(const ConstValue & lhs, std::vector<unsigned int> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}
USHORT operator>>(const ConstValue & lhs, std::vector<unsigned short> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}
USHORT operator>>(const ConstValue & lhs, std::vector<unsigned long> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}
USHORT operator>>(const ConstValue& lhs, std::vector<unsigned long long>& rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}
USHORT operator>>(const ConstValue & lhs, std::vector<byte> & rhs)
{
	return assignNumericVectorFromValue(lhs, rhs);
}
// Operators <<

template <class Numeric>
USHORT assignNumericToValue(Value & lhs, Numeric rhs)
{
	#define ASSIGN_TO_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: lhs.value().unionField = static_cast<Type>(rhs); return DEVIO_OK;

	switch ( lhs.type )
	{
		case DEVIO_DATA_BOOL: lhs.value().b = rhs ? 1 : 0; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE( ASSIGN_TO_DEVIO_VALUE )

		case DEVIO_DATA_STRING:
		case DEVIO_DATA_ARRAY:
		{
			std::ostringstream tmp;
			tmp << rhs;
			return assignStringToValue(lhs, tmp.str().c_str(), tmp.str().length());
		}
	}
	#undef ASSIGN_TO_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

USHORT operator<<(Value & lhs, bool rhs)
{
	#define ASSIGN_TO_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: lhs.value().unionField = static_cast<Type>(rhs ? 1 : 0); return DEVIO_OK;

	switch ( lhs.type )
	{
		case DEVIO_DATA_BOOL: lhs.value().b = rhs ? 1 : 0; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE( ASSIGN_TO_DEVIO_VALUE )
	}

	#undef ASSIGN_TO_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

USHORT operator<<(Value & lhs, char rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, signed char rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, unsigned char rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, short rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, unsigned short rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, int rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, unsigned int rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, long rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, unsigned long rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value& lhs, long long rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value& lhs, unsigned long long rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, float rhs)
{
	return assignNumericToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, double rhs)
{
	return assignNumericToValue(lhs, rhs);
}

template <class Numeric>
USHORT assignNumericVectorToValue(Value & lhs, std::vector<Numeric> rhs)
{
	if (lhs.type >= DEVIO_DATA_BOOL && lhs.type <= DEVIO_DATA_DOUBLE )
	{
		if (rhs.size() != 1)
			return DEVIO_BAD_CONFIG;

		return assignNumericToValue(lhs, rhs[0]);
	}
	else if (lhs.type == DEVIO_DATA_ARRAY)
	{
		USHORT itemLength = AutoValue::typeSize(lhs.value().sBuffer.usObjectType);
		if (rhs.size() * itemLength > lhs.value().sBuffer.usLengthMax )
			return DEVIO_BAD_CONFIG;

		e_DEVIO_Objects type = static_cast<e_DEVIO_Objects>(lhs.value().sBuffer.usObjectType);
		for (size_t i = 0; i < rhs.size(); ++i)
		{
			AutoValue v(type);
			USHORT s = v << rhs[i];
			if (s != DEVIO_OK)
				return s;

			memcpy(&static_cast<char*>(lhs.value().sBuffer.pvData)[i * AutoValue::typeSize(type)], &v.value(), AutoValue::typeSize(type));
		}
		lhs.value().sBuffer.usLength = (USHORT)(rhs.size() * AutoValue::typeSize(type));
		return DEVIO_OK;
	}
	else if (lhs.type == DEVIO_DATA_STRING && sizeof(std::vector<Numeric>::value_type) == 1)
	{
#if (_MSC_VER >= 1600)
		std::string str(rhs.begin(), rhs.end());
		return assignStringToValue(lhs, str.c_str(), str.length());
#else
		return assignStringToValue(lhs, rhs.begin(), rhs.size());
#endif

	}
	return DEVIO_BAD_CONFIG;
}

USHORT operator<<(Value & lhs, std::vector<bool> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, std::vector<char> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, std::vector<short> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, std::vector<long> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value& lhs, std::vector<long long> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, std::vector<int> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, std::vector<float> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, std::vector<double> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, std::vector<unsigned short> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, std::vector<unsigned long> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value& lhs, std::vector<unsigned long long> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, std::vector<unsigned int> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

USHORT operator<<(Value & lhs, std::vector<byte> rhs)
{
	return assignNumericVectorToValue(lhs, rhs);
}

template <class CharType>
USHORT assignStringToValue(Value & lhs, const CharType * data, size_t size)
{
	if ( lhs.type >= DEVIO_DATA_BOOL && lhs.type <= DEVIO_DATA_DOUBLE )
	{
		std::istringstream iss( std::string( reinterpret_cast<const char *>(data), size ) );
		long l;
		double d;
		bool integer;

		#define ASSIGN_TO_INTEGER_DEVIO_VALUE( typeChoice, unionField, Type ) \
			case typeChoice: iss >> l; integer = true; break;
		#define ASSIGN_TO_REAL_DEVIO_VALUE( typeChoice, unionField, Type ) \
			case typeChoice: iss >> d; integer = false; break;

		switch ( lhs.type )
		{
			case DEVIO_DATA_BOOL: iss >> l; integer = true; break;
			FOR_EACH_INTEGER_DEVIO_TYPE( ASSIGN_TO_INTEGER_DEVIO_VALUE )
			FOR_EACH_REAL_DEVIO_TYPE( ASSIGN_TO_REAL_DEVIO_VALUE )
			default:
				return DEVIO_BAD_CONFIG;
		}

		#undef ASSIGN_TO_INTEGER_DEVIO_VALUE
		#undef ASSIGN_TO_REAL_DEVIO_VALUE

		if (iss.fail() || !iss.eof())
			return DEVIO_NO_OK;

		return integer ? assignNumericToValue(lhs, l) : assignNumericToValue(lhs, d);
	}
	else if ( lhs.type == DEVIO_DATA_STRING || lhs.type == DEVIO_DATA_ARRAY )
	{
		switch ( lhs.value().sBuffer.usObjectType )
		{
			case DEVIO_DATA_BYTE:
			case DEVIO_DATA_UCHAR:
			case DEVIO_DATA_CHAR:
				if ( size > lhs.value().sBuffer.usLengthMax )
				{
					size = lhs.value().sBuffer.usLengthMax;
				}
				memcpy(lhs.value().sBuffer.pvData, data, size);
				lhs.value().sBuffer.usLength = (USHORT)(size);
				return DEVIO_OK;

			case DEVIO_DATA_USHORT:
				if (lhs.type == DEVIO_DATA_STRING)
				{
					std::auto_ptr<wchar_t> buffer(new wchar_t[lhs.value().sBuffer.usLengthMax / 2]);
					size_t lg = mbstowcs(buffer.get(), reinterpret_cast<const char *>(data), lhs.value().sBuffer.usLengthMax / 2);
					memcpy(lhs.value().sBuffer.pvData, buffer.get(), lg * 2);
					lhs.value().sBuffer.usLength = (USHORT)(lg * 2);
					return DEVIO_OK;
				}
			default:
				{
					std::string str( reinterpret_cast<const char *>(data), size );
					if (!ConstValue::arrayStart.empty())
					{
						if (str.find(ConstValue::arrayStart) != 0)
							return DEVIO_NO_OK;
						str.erase(0, ConstValue::arrayStart.size());
					}
					if (!ConstValue::arrayEnd.empty())
					{
						if (str.find(ConstValue::arrayEnd) != str.size() - ConstValue::arrayEnd.size())
							return DEVIO_NO_OK;
						str.erase(str.size() - ConstValue::arrayEnd.size());
					}

					std::vector<std::string> tokenList;
					std::string token;
					while (!str.empty())
					{
						size_t p = str.find(ConstValue::arraySeparator);
						if (p != std::string::npos)
						{
							token = str.substr(0, p);
							str.erase(0, p + ConstValue::arraySeparator.size());
						}
						else
						{
							token = str;
							str = "";
						}
						tokenList.push_back(token);
					}

					USHORT itemLength = AutoValue::typeSize(lhs.value().sBuffer.usObjectType);
					for (size_t i = 0; i < tokenList.size(); ++i)
					{
						AutoValue item( static_cast<e_DEVIO_Objects>(lhs.value().sBuffer.usObjectType) );
						USHORT usState = item << tokenList[i];
						if (usState != DEVIO_OK)
							return usState;

						memcpy( &((PCHAR)lhs.value().sBuffer.pvData)[itemLength*i], &item.value(), itemLength);
					}
					lhs.value().sBuffer.usLength = (USHORT)(tokenList.size() * itemLength);
					return DEVIO_OK;
				} 
		}
	}

	return DEVIO_BAD_CONFIG;
}

template <class CharType>
void assignVarBstrToString(const CharType * var,std::string &buffer)
{	
	int size_needed = WideCharToMultiByte(CP_UTF8, 0, &var[0], (int)wcslen(var), NULL, 0, NULL, NULL);
	std::string sBuf( size_needed, 0 );
	WideCharToMultiByte(CP_UTF8, 0, &var[0], (int)wcslen(var), &sBuf[0], size_needed, NULL, NULL);

	USHORT usLengthMax = BUFFER_LENGTH_MAX;
	if( sBuf.length() != 0 && sBuf.length()<usLengthMax )
	{
		buffer = sBuf;
				
	}
}
USHORT operator<<(Value & lhs, const char * rhs)
{
	return assignStringToValue( lhs, rhs, strlen(rhs) );
}

USHORT operator<<(Value & lhs, const signed char * rhs)
{
	return assignStringToValue( lhs, rhs, strlen(reinterpret_cast<const char *>(rhs)) );
}

USHORT operator<<(Value & lhs, const unsigned char * rhs)
{
	return assignStringToValue( lhs, rhs, strlen(reinterpret_cast<const char *>(rhs)) );
}

USHORT operator<<(Value & lhs, const std::string & rhs)
{
	return assignStringToValue( lhs, rhs.c_str(), rhs.size() );
}

template <class Numeric>
USHORT assignVarULDateToValue(Value & lhs, Numeric date)
{		
	SYSTEMTIME t;
	if(::VariantTimeToSystemTime(date, &t))
	{			
		struct tm sTime;
		memset( &sTime, 0, sizeof( sTime ));
		sTime.tm_mday = t.wDay;
		sTime.tm_mon = t.wMonth - 1;
		sTime.tm_year = t.wYear - 1900;
		sTime.tm_hour = t.wHour;
		sTime.tm_min = t.wMinute;
		sTime.tm_sec = t.wSecond;
		sTime.tm_isdst = -1;
		lhs.value().ul = (ULONG)mktime( &sTime );
	}
	else
	{
		return DEVIO_BAD_CONFIG;
	}

return DEVIO_OK;
}

USHORT assignSafeArrayToValue(Value & lhs, VARTYPE elemType, SAFEARRAY *parray)
{
	long lBound(0), uBound(0), lDim(0);
	SafeArrayGetLBound(parray, 1, &lBound);
	SafeArrayGetUBound(parray, 1, &uBound);
	lDim = (uBound - lBound + 1);

	if (lhs.type >= DEVIO_DATA_BOOL && lhs.type <= DEVIO_DATA_DOUBLE )
	{
		if (lDim != 1)
			return DEVIO_BAD_CONFIG;

		#define ASSIGN_TO_DEVIO_VALUE( typeChoice, unionField, Type ) \
			case typeChoice: { Type tmp; SafeArrayGetElement(parray, &lBound, &tmp); lhs.value().unionField = tmp; return DEVIO_OK; }

		switch ( lhs.type )
		{
			case DEVIO_DATA_BOOL: { VARIANT_BOOL tmp; SafeArrayGetElement(parray, &lBound, &tmp); lhs.value().b = tmp ? 1 : 0; return DEVIO_OK; }

			FOR_EACH_NUMERIC_DEVIO_TYPE( ASSIGN_TO_DEVIO_VALUE )
		}

		#undef ASSIGN_TO_DEVIO_VALUE

		return DEVIO_BAD_CONFIG;
	}
	else if (lhs.type == DEVIO_DATA_ARRAY)
	{
		USHORT itemLength = AutoValue::typeSize(lhs.value().sBuffer.usObjectType);
		if (lDim * itemLength > lhs.value().sBuffer.usLengthMax )
			return DEVIO_BAD_CONFIG;

		e_DEVIO_Objects type = static_cast<e_DEVIO_Objects>(lhs.value().sBuffer.usObjectType);
		for (long i = lBound; i <= uBound; ++i)
		{
			#define ASSIGN_TO_DEVIO_VALUE( typeChoice, unionField, Type ) \
				case typeChoice: { \
					Type tmp; \
					SafeArrayGetElement(parray, &i, &tmp); \
					memcpy(&static_cast<char*>(lhs.value().sBuffer.pvData)[(i-lBound) * AutoValue::typeSize(typeChoice)], &tmp, AutoValue::typeSize(typeChoice)); \
					break; \
				}

			switch ( lhs.value().sBuffer.usObjectType )
			{
				case DEVIO_DATA_BOOL: { 
					VARIANT_BOOL tmp; 
					SafeArrayGetElement(parray, &lBound, &tmp); 
					BOOL b = tmp ? 1 : 0; 
					memcpy(&static_cast<char*>(lhs.value().sBuffer.pvData)[(i-lBound) * AutoValue::typeSize(lhs.type)], &tmp, AutoValue::typeSize(lhs.type));
					break;
				}

				FOR_EACH_NUMERIC_DEVIO_TYPE( ASSIGN_TO_DEVIO_VALUE )
			}

			#undef ASSIGN_TO_DEVIO_VALUE
		}
		lhs.value().sBuffer.usLength = lDim * AutoValue::typeSize(type);
		return DEVIO_OK;
	}
	return DEVIO_BAD_CONFIG;
}

USHORT operator<<(Value & lhs, const VARIANT & rhs)
{
	if( rhs.vt != VT_NULL && rhs.vt != VT_EMPTY )
	{
	switch (rhs.vt)
		{
		case VT_I1:
			return assignNumericToValue(lhs, rhs.cVal);
		case VT_UI1:
			return assignNumericToValue(lhs, rhs.bVal);
		case VT_I2:
			return assignNumericToValue(lhs, rhs.iVal);
		case VT_UI2:
			return assignNumericToValue(lhs, rhs.uiVal);
		case VT_I4:
			return assignNumericToValue(lhs, rhs.lVal);
		case VT_UI4:
			return assignNumericToValue(lhs, rhs.ulVal);
		case VT_INT:
			return assignNumericToValue(lhs, rhs.intVal);
		case VT_UINT:
			return assignNumericToValue(lhs, rhs.uintVal);
		case VT_DECIMAL:
		{
			_variant_t var(rhs);
			double dblValue = var;
			return assignNumericToValue(lhs, dblValue);
		}
		case VT_BOOL:
		{			
			#define ASSIGN_TO_DEVIO_VALUE( typeChoice, unionField, Type ) \
			case typeChoice: lhs.value().unionField = static_cast<Type>(rhs.boolVal ? 1 : 0); return DEVIO_OK;
			switch ( lhs.type )
			{
				case DEVIO_DATA_BOOL: lhs.value().b = rhs.boolVal ? 1 : 0; return DEVIO_OK;

				FOR_EACH_NUMERIC_DEVIO_TYPE( ASSIGN_TO_DEVIO_VALUE )
			}
			#undef ASSIGN_TO_DEVIO_VALUE

			return DEVIO_BAD_CONFIG;
		}
		case VT_BSTR:
		{
			std::string Buffer;
			assignVarBstrToString( rhs.bstrVal,Buffer);
			return assignStringToValue( lhs, Buffer.c_str(), Buffer.size() );
		}
		case VT_DATE:
		{
			if ( lhs.type == DEVIO_DATA_STRING || lhs.type == DEVIO_DATA_ARRAY )
			{
				VARIANT bstr;
				::VariantInit(&bstr);

				if( SUCCEEDED(::VariantChangeTypeEx(&bstr, (LPVARIANT)&rhs, LOCALE_SYSTEM_DEFAULT, 0, VT_BSTR)) )
				{
					std::string Buffer;
					assignVarBstrToString( bstr.bstrVal,Buffer);
					return assignStringToValue( lhs, Buffer.c_str(), Buffer.size() );					
				}
				::VariantClear(&bstr);
			}
			else if(lhs.type == DEVIO_DATA_ULONG)
			{			
					return assignVarULDateToValue(lhs,rhs.date);			
			}
			else
			{
				return DEVIO_NOT_SUPPORTED;
			}
		}
		case VT_R4:
			return assignNumericToValue(lhs, rhs.fltVal);
		case VT_R8:
			return assignNumericToValue(lhs, rhs.dblVal);
		default:
			if (rhs.vt & VT_ARRAY)
				return assignSafeArrayToValue(lhs, rhs.vt & ~VT_ARRAY, rhs.parray);
			else
				return DEVIO_BAD_CONFIG;
		}
	}
	return DEVIO_OK;
}

USHORT operator<<(Value & lhs, const Value & rhs)
{
	#define ASSIGN_TO_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: return assignNumericToValue(lhs, const_cast<Value&>(rhs).value().unionField);

	#define ASSIGN_VECTOR_TO_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: \
		{ \
			std::vector<Type> tmp; \
			USHORT err = const_cast<Value&>(rhs) >> tmp; \
			if (err != DEVIO_OK) return err; \
			return assignNumericVectorToValue(lhs, tmp); \
		}

	switch (rhs.type)
	{
		case DEVIO_DATA_BOOL: return assignNumericToValue(lhs, const_cast<Value&>(rhs).value().b == 0 ? false : true);
		FOR_EACH_NUMERIC_DEVIO_TYPE( ASSIGN_TO_DEVIO_VALUE )
		case DEVIO_DATA_STRING:
		{
			std::string tmp;
			USHORT err = rhs >> tmp;
			if (err != DEVIO_OK)
				return err;
			return assignStringToValue(lhs, tmp.c_str(), tmp.length());
		}
		case DEVIO_DATA_ARRAY:
		{
			switch (const_cast<Value&>(rhs).value().sBuffer.usObjectType)
			{
				FOR_EACH_NUMERIC_DEVIO_TYPE( ASSIGN_VECTOR_TO_DEVIO_VALUE )
			}
			return DEVIO_BAD_CONFIG;
		}
		default:
			return DEVIO_BAD_CONFIG;
	}

	#undef ASSIGN_VECTOR_TO_DEVIO_VALUE
	#undef ASSIGN_TO_DEVIO_VALUE

	return DEVIO_OK;
}

} /* namespace kit */ } /* namespace DevIO */
