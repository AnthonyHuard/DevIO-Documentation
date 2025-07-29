//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _patlite_Value_h_
#define _patlite_Value_h_

#include "DevIOKit.h"
#include <boost/shared_array.hpp>
#include <boost/shared_ptr.hpp>

#include <vector>
#include <map>

namespace DevIO { namespace PatliteIE {

struct Value {
	typedef boost::shared_ptr<Value> Ptr;

	Value() : devioType(DEVIO_MAX_OBJECTS) { memset(&devioValue, 0, sizeof devioValue); }
	Value(const Value &r);
	Value(USHORT usType, const _DEVIO_VALUE& v);
	Value(USHORT usType, USHORT bufferNbElementMax = 0, e_DEVIO_Objects bufferType = DEVIO_DATA_USHORT);

	USHORT devioType;
	_DEVIO_VALUE devioValue;
	boost::shared_array<BYTE> arrayMemory;

	static Ptr create() { return Ptr(new Value()); };
	private: void allocateBuffer(const _DEVIO_VALUE& v) {
		if (devioType == DEVIO_DATA_ARRAY || devioType == DEVIO_DATA_STRING)
		{
			arrayMemory.reset(new BYTE[v.sBuffer.usLengthMax]);
			devioValue.sBuffer.pvData = arrayMemory.get();
			memset(devioValue.sBuffer.pvData, 0, v.sBuffer.usLengthMax);
			if (v.sBuffer.pvData != 0 && v.sBuffer.usLength != 0)
				memcpy(devioValue.sBuffer.pvData, v.sBuffer.pvData, v.sBuffer.usLength);
		}
	}
	private: void allocateBuffer() {
		if (devioType == DEVIO_DATA_ARRAY || devioType == DEVIO_DATA_STRING)
		{
			arrayMemory.reset(new BYTE[devioValue.sBuffer.usLengthMax]);
			devioValue.sBuffer.pvData = arrayMemory.get();
			memset(devioValue.sBuffer.pvData, 0, devioValue.sBuffer.usLengthMax);
		}
	}
};


struct TimedValue : public Value {
	TimedValue() {}
	TimedValue(const TimedValue &r);
	TimedValue(USHORT usType, const _DEVIO_VALUE& v, const _DEVIO_TIME& t);

	_DEVIO_TIME devioTime;

	static Ptr create() { return Ptr(new TimedValue()); };
};


typedef std::vector<Value::Ptr> ValueList;
typedef std::map<int, Value::Ptr> ValueMap;

inline
Value::Value(const Value &r)
{
	devioValue = r.devioValue;
	devioType = r.devioType;
	allocateBuffer(r.devioValue);
}

inline
Value::Value(USHORT usType, const _DEVIO_VALUE& v)
{
	devioValue = v;
	devioType = usType;
	allocateBuffer(v);
}

inline
Value::Value(USHORT usType, USHORT usLengthMax, e_DEVIO_Objects bufferType)
{
	devioType = usType;
	memset(&devioValue, 0, sizeof devioValue);
	devioValue.sBuffer.usLengthMax = usLengthMax;
	devioValue.sBuffer.usObjectType = bufferType;
	allocateBuffer();
}

inline
TimedValue::TimedValue(const TimedValue &r)
	: Value(r)
{
	devioTime = r.devioTime;
}

inline
TimedValue::TimedValue(USHORT usType, const _DEVIO_VALUE& v, const _DEVIO_TIME& t)
	: Value(usType, v)
{
	devioTime = t;
}

} }

#endif
