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
   //#pragma warning( disable : 4786 4503 4250 )
#endif

#include "DevIOIENapbusDevioValue.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusDevioValue
//-----------------------------------------------------------------------------
DevIOIENapbusDevioValue::DevIOIENapbusDevioValue()
	: m_type(DEVIO_MAX_OBJECTS)
{
}

DevIOIENapbusDevioValue::DevIOIENapbusDevioValue(e_DEVIO_Objects type)
	: m_type(type)
{
	memset( &m_value, 0, sizeof(m_value) );
}

DevIOIENapbusDevioValue::DevIOIENapbusDevioValue(e_DEVIO_Objects type, const _DEVIO_VALUE & value)
	: m_type(type)
	, m_value(value)
{
	copyBuffer();
}

DevIOIENapbusDevioValue::DevIOIENapbusDevioValue(const DevIOIENapbusDevioValue & rhs)
	: m_type(rhs.m_type)
	, m_value(rhs.m_value)
{
	copyBuffer();
}

DevIOIENapbusDevioValue::~DevIOIENapbusDevioValue()
{
	clean();
}

DevIOIENapbusDevioValue & DevIOIENapbusDevioValue::operator=(const DevIOIENapbusDevioValue & rhs)
{
	clean();

	m_type = rhs.m_type;
	m_value = rhs.m_value;

	copyBuffer();

	return *this;
}

DevIOIENapbusDevioValue & DevIOIENapbusDevioValue::set(e_DEVIO_Objects type, const _DEVIO_VALUE & value)
{
	clean();

	m_type = type;
	m_value = value;

	copyBuffer();

	return *this;
}

const _DEVIO_VALUE * DevIOIENapbusDevioValue::operator->() const
{
	return & m_value;
}

const _DEVIO_VALUE & DevIOIENapbusDevioValue::operator*() const
{
	return m_value;
}

DevIOIENapbusDevioValue & DevIOIENapbusDevioValue::operator=(const std::string & rhs)
{
	clean();

	m_type = DEVIO_DATA_ARRAY;
	m_value.sBuffer.usObjectType = DEVIO_DATA_BYTE;
	m_value.sBuffer.usLengthMax = m_value.sBuffer.usLength = static_cast<USHORT>(rhs.size());

	if ( m_value.sBuffer.usLengthMax > 0 )
	{
		m_value.sBuffer.pvData = new char[m_value.sBuffer.usLengthMax];

		rhs.copy( (PSZ) m_value.sBuffer.pvData, m_value.sBuffer.usLengthMax );
	}
	else
	{
		m_value.sBuffer.pvData = 0;
	}

	return *this;
}

void DevIOIENapbusDevioValue::clean()
{
	if ( m_type == DEVIO_DATA_ARRAY && m_value.sBuffer.usLengthMax > 0 )
	{
		delete m_value.sBuffer.pvData;
	}
}

void DevIOIENapbusDevioValue::copyBuffer()
{
	if ( m_type == DEVIO_DATA_ARRAY && m_value.sBuffer.usLengthMax > 0 )
	{
		PVOID pvData = m_value.sBuffer.pvData;
		m_value.sBuffer.pvData = new char[m_value.sBuffer.usLengthMax];
		memcpy(m_value.sBuffer.pvData, pvData, m_value.sBuffer.usLengthMax);
	}
	else
	{
		m_value.sBuffer.pvData = 0;
	}
}

e_DEVIO_Objects DevIOIENapbusDevioValue::type() const
{
	return m_type;
}
