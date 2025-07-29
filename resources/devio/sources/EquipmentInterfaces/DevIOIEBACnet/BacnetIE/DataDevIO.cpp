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
   #pragma warning( disable : 4786 4275 )
#endif

#include "BACnetIE/DataDevIO.h"
#include "BACnetIE/Logger.h"
#include <time.h>

namespace DevIO { namespace BACnetIE {


time_t computeLocalTimeOffsetWithoutDst()
{
	static bool computed = false;
	static time_t timeOffsetWithoutDst;

	if ( !computed )
	{
		time_t now = time(0);

		tm nowUtc = *gmtime( &now );
		nowUtc.tm_isdst = 0;

		time_t nowAntiLocal = mktime( &nowUtc );

		timeOffsetWithoutDst = now - nowAntiLocal;
		computed = true;
	}

	return timeOffsetWithoutDst;
}

USHORT localTimeToDevioTime(const ASN::BACnetDateTime & localTime, _DEVIO_TIME & devioTime, bool noDst)
{
	if ( !localTime.hasValue() ) return DEVIO_DATA_ERROR;

	unsigned char year = localTime.date.getYear();
	unsigned char month = localTime.date.getMonth();
	unsigned char monthDay = localTime.date.getMonthDay();
	unsigned char hour = localTime.time.getHour();
	unsigned char minute = localTime.time.getMinute();
	unsigned char second = localTime.time.getSecond();
	unsigned char hundredthsOfSecond = localTime.time.getHundredthsOfSecond();

	tm sTm;

	if ( year == DateTag::Unspecified ) return DEVIO_DATA_ERROR;
	sTm.tm_year	= year;

	if ( month < 1 || month > 12 ) return DEVIO_DATA_ERROR;
	sTm.tm_mon	= month - 1;

	if ( monthDay < 1 || monthDay > 31 ) return DEVIO_DATA_ERROR;
	sTm.tm_mday	= monthDay;

	if ( hour > 23 ) return DEVIO_DATA_ERROR;
	sTm.tm_hour	= hour;

	if ( minute > 59 ) return DEVIO_DATA_ERROR;
	sTm.tm_min	= minute;

	if ( second > 59 ) return DEVIO_DATA_ERROR;
	sTm.tm_sec	= second;

	sTm.tm_isdst = noDst ? 0 : -1;

	devioTime.ulTimeT = static_cast<ULONG>(mktime( &sTm ));
	if ( devioTime.ulTimeT == (time_t) -1 )
	{
		return DEVIO_DATA_ERROR;
	}

	if ( hundredthsOfSecond == DateTag::Unspecified )
	{
		devioTime.usMs = 0;
	}
	else if ( hundredthsOfSecond < 100 )
	{
		devioTime.usMs = hundredthsOfSecond;
		devioTime.usMs *= 10;
	}
	else
	{
		 return DEVIO_DATA_ERROR;
	}

	return DEVIO_OK;
}

USHORT utcTimeToDevioTime(const ASN::BACnetDateTime & utcTime, _DEVIO_TIME & devioTime)
{
	USHORT result = localTimeToDevioTime(utcTime, devioTime, true);
	if ( result != DEVIO_OK ) return result;

	devioTime.ulTimeT += static_cast<ULONG>(computeLocalTimeOffsetWithoutDst());

	return DEVIO_OK;
}

USHORT devioTimeToBACnetTime(const _DEVIO_TIME & devioTime, ASN::BACnetDateTime & bacnetTime, bool toUtc)
{
	time_t devioTimeT = devioTime.ulTimeT;

	tm *pTm;

	if ( toUtc )
	{
		pTm = gmtime( &devioTimeT );
	}
	else
	{
		pTm = localtime( &devioTimeT );
	}

	if ( pTm == 0 )
	{
		return DEVIO_DATA_ERROR;
	}

	bacnetTime.date.setYear(				pTm->tm_year );
	bacnetTime.date.setMonth(				pTm->tm_mon + 1 );
	bacnetTime.date.setMonthDay(			pTm->tm_mday );
	bacnetTime.date.setWeekDay(				pTm->tm_wday ? pTm->tm_wday : 7 );

	bacnetTime.time.setHour(				pTm->tm_hour );
	bacnetTime.time.setMinute(				pTm->tm_min );
	bacnetTime.time.setSecond(				pTm->tm_sec );
	bacnetTime.time.setHundredthsOfSecond(	devioTime.usMs / 10 );

	return DEVIO_OK;
}

USHORT devioTimeToLocalTime(const _DEVIO_TIME & devioTime, ASN::BACnetDateTime & localTime)
{
	return devioTimeToBACnetTime(devioTime, localTime, false);
}

USHORT devioTimeToUtcTime(const _DEVIO_TIME & devioTime, ASN::BACnetDateTime & utcTime)
{
	return devioTimeToBACnetTime(devioTime, utcTime, true);
}


USHORT operator>>(const DevIO::kit::ConstValue & lhs, BooleanTag & rhs)
{
	bool value;
	USHORT result = lhs >> value;

	if ( result == DEVIO_OK )
		rhs = value;

	return result;
}

USHORT operator<<(DevIO::kit::Value & lhs, const BooleanTag & rhs)
{
	if ( !rhs.hasValue() ) return DEVIO_DATA_ERROR;

	return lhs << static_cast<bool>( rhs );
}


USHORT operator>>(const DevIO::kit::ConstValue & lhs, UnsignedIntegerTag & rhs)
{
	unsigned long value;
	USHORT result = lhs >> value;

	if ( result == DEVIO_OK )
		rhs = value;

	return result;
}

USHORT operator<<(DevIO::kit::Value & lhs, const UnsignedIntegerTag & rhs)
{
	if ( !rhs.hasValue() ) return DEVIO_DATA_ERROR;

	return lhs << static_cast<unsigned long>( rhs );
}


USHORT operator>>(const DevIO::kit::ConstValue & lhs, SignedIntegerTag & rhs)
{
	long value;
	USHORT result = lhs >> value;

	if ( result == DEVIO_OK )
		rhs = value;

	return result;
}

USHORT operator<<(DevIO::kit::Value & lhs, const SignedIntegerTag & rhs)
{
	if ( !rhs.hasValue() ) return DEVIO_DATA_ERROR;

	return lhs << static_cast<long>( rhs );
}


USHORT operator>>(const DevIO::kit::ConstValue & lhs, RealTag & rhs)
{
	float value;
	USHORT result = lhs >> value;

	if ( result == DEVIO_OK )
		rhs = value;

	return result;
}

USHORT operator<<(DevIO::kit::Value & lhs, const RealTag & rhs)
{
	if ( !rhs.hasValue() ) return DEVIO_DATA_ERROR;

	return lhs << static_cast<float>( rhs );
}


USHORT operator>>(const DevIO::kit::ConstValue & lhs, DoubleTag & rhs)
{
	double value;
	USHORT result = lhs >> value;

	if ( result == DEVIO_OK )
		rhs = value;

	return result;
}

USHORT operator<<(DevIO::kit::Value & lhs, const DoubleTag & rhs)
{
	if ( !rhs.hasValue() ) return DEVIO_DATA_ERROR;

	return lhs << static_cast<double>( rhs );
}


USHORT operator>>(const DevIO::kit::ConstValue & lhs, CharacterStringTag & rhs)
{
	std::string value;
	USHORT result = lhs >> value;

	if ( result == DEVIO_OK )
		rhs.setIso88591(value);

	return result;
}

USHORT operator<<(DevIO::kit::Value & lhs, const CharacterStringTag & rhs)
{
	if ( !rhs.hasValue() ) return DEVIO_DATA_ERROR;

	try
	{
		return lhs << rhs.asIso88591();
	}
	catch ( ErrorUnsupportedCharacterSet & e )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n %s") % e;
		return DEVIO_ILLEGAL;
	}
}


USHORT operator>>(const DevIO::kit::ConstValue & lhs, EnumeratedTagBase & rhs)
{
	if ( lhs.type == DEVIO_DATA_ARRAY )
	{
		std::string value;
		USHORT result = lhs >> value;

		if ( result != DEVIO_OK )
			return result;

		if ( rhs.setText(value) )
			return DEVIO_OK;
		else
			return DEVIO_ILLEGAL;
	}
	else
	{
		unsigned long value;
		USHORT result = lhs >> value;

		if ( result != DEVIO_OK )
			return result;

		if ( rhs.setNumeric(value) )
			return DEVIO_OK;
		else
			return DEVIO_ILLEGAL;
	}
}

USHORT operator<<(DevIO::kit::Value & lhs, const EnumeratedTagBase & rhs)
{
	if ( !rhs.hasValue() ) return DEVIO_DATA_ERROR;

	if ( lhs.type == DEVIO_DATA_ARRAY )
	{
		return lhs << rhs.asText();
	}
	else
	{
		return lhs << rhs.asNumeric();
	}
}


} }
