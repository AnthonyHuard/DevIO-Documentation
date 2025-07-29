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

#include <time.h>
#include <ostream>
#include <istream>
#include <iomanip>
#include <string>

#include "DevIOIENapbusHorodate.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusHorodate
//-----------------------------------------------------------------------------
DevIOIENapbusHorodate::DevIOIENapbusHorodate()
{
	m_time.ulTimeT	= 0;
	m_time.usMs		= 0;
}

DevIOIENapbusHorodate::DevIOIENapbusHorodate(const _DEVIO_TIME & time)
	: m_time(time)
{
}

DevIOIENapbusHorodate & DevIOIENapbusHorodate::operator=(const _DEVIO_TIME & time)
{
	m_time = time;
	return *this;
}

DevIOIENapbusHorodate::operator _DEVIO_TIME() const
{
	return m_time;
}

bool DevIOIENapbusHorodate::operator<(const DevIOIENapbusHorodate & rhs) const
{
	if ( m_time.ulTimeT < rhs.m_time.ulTimeT ) return true;
	if ( m_time.ulTimeT > rhs.m_time.ulTimeT ) return false;

	if ( m_time.usMs < rhs.m_time.usMs ) return true;
	return false;
}

USHORT DevIOIENapbusHorodate::decode(BYTE * pduFirst, BYTE * pduLast)
{
	if ( pduFirst + HorodateSize > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	// Convertir de local en utc
	tm sTm;
	sTm.tm_year	= pduFirst[ DevIOIENapbusHorodate::Year ] + 100;
	sTm.tm_mon	= pduFirst[ DevIOIENapbusHorodate::Month ] - 1;
	sTm.tm_mday	= pduFirst[ DevIOIENapbusHorodate::Day ];
	sTm.tm_hour	= pduFirst[ DevIOIENapbusHorodate::Hour ];
	sTm.tm_min	= pduFirst[ DevIOIENapbusHorodate::Minute ];
	sTm.tm_sec	= pduFirst[ DevIOIENapbusHorodate::Second ];
	sTm.tm_isdst = -1;

	m_time.ulTimeT = static_cast<ULONG>(mktime( &sTm ));
	if ( m_time.ulTimeT == (time_t) -1 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n PDU value is not a valid time");
		return DEVIO_NO_OK;
	}

	m_time.usMs = 0;

	return DEVIO_OK;
}

USHORT DevIOIENapbusHorodate::encode(BYTE * pduFirst, BYTE * pduLast, USHORT * pPduLen) const
{
	if ( pduFirst + HorodateSize > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Frame Size too small");
		return DEVIO_BAD_CONFIG;
	}

	// Spécifier la taille (fixe) du variant
	if ( pPduLen ) *pPduLen += HorodateSize;

	// Convertir de utc en local
	tm * pTm = localtime( reinterpret_cast<const time_t *>(&m_time.ulTimeT) );
	if ( !pTm ) 
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Invalid time");
		return DEVIO_BAD_CONFIG;
	}

	pduFirst[ DevIOIENapbusHorodate::Year ]		= pTm->tm_year - 100;
	pduFirst[ DevIOIENapbusHorodate::Month ]	= pTm->tm_mon + 1;
	pduFirst[ DevIOIENapbusHorodate::Day ]		= pTm->tm_mday;
	pduFirst[ DevIOIENapbusHorodate::Hour ]		= pTm->tm_hour;
	pduFirst[ DevIOIENapbusHorodate::Minute ]	= pTm->tm_min;
	pduFirst[ DevIOIENapbusHorodate::Second ]	= pTm->tm_sec;

	return DEVIO_OK;
}

std::ostream & operator<<(std::ostream & os, const DevIOIENapbusHorodate & horodate)
{
	tm * pTm = localtime( reinterpret_cast<const time_t *>(&horodate.m_time.ulTimeT) );
	if ( !pTm ) 
	{
		os.setstate( std::ostream::failbit );
		return os;
	}

	os	<< std::setfill('0')
		<< horodate.m_time.ulTimeT
		<< " ("
		<< std::setw(2) << pTm->tm_year - 100
		<< "/"
		<< std::setw(2) << pTm->tm_mon + 1
		<< "/"
		<< std::setw(2) << pTm->tm_mday
		<< "_"
		<< std::setw(2) << pTm->tm_hour
		<< ":"
		<< std::setw(2) << pTm->tm_min
		<< ":"
		<< std::setw(2) << pTm->tm_sec
		<< ")";

	return os;
}

std::istream & operator>>(std::istream & is, DevIOIENapbusHorodate & horodate)
{
	std::string horodateAsText;

	is >> horodate.m_time.ulTimeT >> horodateAsText;

	horodate.m_time.usMs = 0;

	return is;
}
