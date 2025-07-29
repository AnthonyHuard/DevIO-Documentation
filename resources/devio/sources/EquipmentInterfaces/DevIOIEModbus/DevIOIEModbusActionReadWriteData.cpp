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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIEModbusActionReadWriteData.h"
#include "DevIOIEModbusInterface.h"

#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIEModbusActionReadWriteData
//-----------------------------------------------------------------------------
DevIOIEModbusActionReadWriteData::DevIOIEModbusActionReadWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: m_readWriteRequest(readWriteRequest)
	, m_active(FALSE)
	, m_modbusFrameSize(MODBUS_RTU_LEN_MAX_PDU)
{
}

BOOL DevIOIEModbusActionReadWriteData::active()
{
	return m_active;
}

VOID DevIOIEModbusActionReadWriteData::setAllDataState(USHORT usState)
{
	_DEVIO_TIME sTime;
	DevIOGetTime( &sTime );

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = sTime;
	}
}

bool DevIOIEModbusActionReadWriteData::decodeAddress( const UCHAR *address, bool read, UCHAR &functionCode, USHORT &startingAddress, USHORT &quantity)
{
	bool addressOk = true, failed = false;
	std::istringstream blocAddress( (char *)address );
	blocAddress.exceptions( std::ios::failbit | std::ios::badbit );
	quantity = -1;
	char c1, c2;
	unsigned short fct = 0;
	bool numeric = true;
	try {
		if ( isdigit( *address ) )
			blocAddress >> fct >> c1 >> startingAddress >> c2 >> quantity;
		else
		{
			blocAddress >> c1 >> startingAddress >> c2 >> quantity;
			numeric = false;
		}
	}
	catch ( ... )
	{
		failed = true;
	}
	if ( failed )
	{
		blocAddress.clear();
		blocAddress.seekg( 0 );
		try {
			if ( isdigit( *address ) )
				blocAddress >> fct >> c1 >> startingAddress;
			else
			{
				blocAddress >> c1 >> startingAddress;
				numeric = false;
			}
		}
		catch ( ... )
		{
			addressOk = false;
		}
	}
	if ( !numeric )
	{
		if ( read )
		{
			fct = c1 == 'C' ? // Coils
					1 :
					c1 == 'D' ? // Discrete inputs
						2 :
						c1 == 'I' ? // Input registers
							4 :
							c1 == 'H' ? // Holding registers
								3 :
								c1 == 'G' ? // diaGnostic
									8 :
									0xffff;
		}
		else
		{
			fct = c1 == 'C' ?
					5 :
					c1 == 'H' ?
						6 :
						c1 == 'G' ? // diaGnostic
							8 :
							0xffff;
			if (fct == 8 && quantity == (USHORT)-1 )
				fct = 0xffff;
			else if ( fct != 0xffff && fct != 8 && quantity != (USHORT)-1 )
				fct += 10;
		}
		if ( fct == 0xffff )
			addressOk = false;
	}
	functionCode = (UCHAR)fct;
	return addressOk;
}

bool DevIOIEModbusActionReadWriteData::decodeAddressSW( const UCHAR *blocAddress, const UCHAR *objectAddress, USHORT objectType, UCHAR &functionCode, USHORT &startingAddress, USHORT &quantity)
{
	UCHAR fctCode1, fctCode2;
	USHORT start, qty;
	bool ok = decodeAddress(blocAddress, false, fctCode1, start, qty );
	if (!ok)
		return false;

	fctCode2 = functionCodeForType(objectType, qty);
	if (fctCode1 != fctCode2)
		return false;

	functionCode = fctCode1;

	std::string oaddr = (PSZ)objectAddress;
	if (oaddr.length() <= 2)
		return false;

	if (oaddr[0] != '[' || oaddr[oaddr.length()-1] != ']')
		return false;

	oaddr = oaddr.substr(1, oaddr.length() - 2);
	if (!isdigit(oaddr[0]) && oaddr[0] != 'B' && oaddr[0] != 'W' && oaddr[0] != 'D')
		return false;

	if (fctCode2 == 15 && (oaddr.find('/') == 0 || oaddr.find('/') >= oaddr.length() - 1 ) )
		return false;
	if (fctCode2 != 15 && oaddr.find('/') != std::string::npos)
		return false;
	if (oaddr.find('/') != oaddr.rfind('/'))
		return false;

	size_t mult = 1;
	if (oaddr[0] == 'W')
		mult = 2;
	else if (oaddr[0] == 'D')
		mult = 4;
	if (!isdigit(oaddr[0]))
		oaddr.erase(0,1);
	if (oaddr.length() == 0)
		return false;

	int offset = atoi(oaddr.c_str());
	if (fctCode2 == 15)
	{
		int nbit = atoi(oaddr.substr(oaddr.find('/')+1).c_str());
		startingAddress = start + 8 * offset + nbit;
		quantity = 1;
	}
	else
	{
		if (((offset * mult) & 1) == 1) // numéro impair
			return false;

		startingAddress = static_cast<USHORT>(start + offset * mult / 2);
		quantity = quantityFromType(objectType);
		if (quantity == 0)
			return false;
	}

	return true;
}

UCHAR DevIOIEModbusActionReadWriteData::functionCodeForType(USHORT objectType, USHORT quantity)
{
	UCHAR fctCode = 0;

	switch (objectType)
	{
		case DEVIO_DATA_BOOL:
			fctCode = 15;
			break;
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
			fctCode = 6 + (quantity <= 1 ? 0 : 10);
			break;
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			fctCode = 16;
			break;
	}

	return fctCode;
}

USHORT DevIOIEModbusActionReadWriteData::quantityFromType(USHORT objectType)
{
	USHORT qty = 0;

	switch (objectType)
	{
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
			qty = 1;
			break;
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
			qty = 2;
			break;
		case DEVIO_DATA_DOUBLE:
			qty = 4;
			break;
	}

	return qty;
}
