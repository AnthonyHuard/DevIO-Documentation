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
   #pragma warning( disable : 4786 4275 4251)
#endif

#define INCL_BASE
#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIEPeraxActionReadWriteFile.h"

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionReadWriteFile
//-----------------------------------------------------------------------------
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotDaySunday					= 1;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotDayMonday					= 2;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotDayTuesday					= 4;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotDayWednesday				= 8;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotDayThursday					= 16;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotDayFriday					= 32;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotDaySaturday					= 64;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotDayEveryday					= 127;

const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekNameTableIndex					= 14;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekNameNameColumnIndex				= 0;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekNameNameColumnSize				= 21;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekNameUnitColumnIndex				= 3;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekNameValueColumnIndex			= 9;

const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotTableIndex					= 15;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotNameColumnIndex				= 0;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotProgColumnIndex				= 2;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotValueColumnIndex			= 3;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotDayColumnIndex				= 5;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotStartHourColumnIndex		= 6;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotStartMinColumnIndex			= 7;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotStopHourColumnIndex			= 8;
const long DevIOIEPeraxActionReadWriteFile::m_xflowWeekSlotStopMinColumnIndex			= 9;

const long DevIOIEPeraxActionReadWriteFile::m_xflowYearNameTableIndex					= 16;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearNameNameColumnIndex				= 0;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearNameWeekColumnIndex				= 3;

const long DevIOIEPeraxActionReadWriteFile::m_xflowYearSlotTableIndex					= 17;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearSlotNameColumnIndex				= 0;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearSlotProgColumnIndex				= 2;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearSlotStartMonthColumnIndex		= 4;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearSlotStartDayColumnIndex			= 3;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearSlotStopMonthColumnIndex		= 6;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearSlotStopDayColumnIndex			= 5;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearSlotYearColumnIndex				= 7;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearSlotValueColumnIndex			= 8;
const long DevIOIEPeraxActionReadWriteFile::m_xflowYearSlotYearAll						= 0;

const long DevIOIEPeraxActionReadWriteFile::m_tbcScheduleTableIndex					= 10;
const long DevIOIEPeraxActionReadWriteFile::m_tbcScheduleNameColumnSize				= 17;
const long DevIOIEPeraxActionReadWriteFile::m_tbcScheduleDaySlotsColumnIndex			= 12;
const long DevIOIEPeraxActionReadWriteFile::m_tbcScheduleExceptionNameColumnIndex		= 2;
const long DevIOIEPeraxActionReadWriteFile::m_tbcScheduleExceptionNameColumnSize		= 13;
const long DevIOIEPeraxActionReadWriteFile::m_tbcScheduleExceptionSlotsColumnIndex		= 19;
const long DevIOIEPeraxActionReadWriteFile::m_tbcScheduleExceptionStartColumnIndex		= 27;
const long DevIOIEPeraxActionReadWriteFile::m_tbcScheduleExceptionStopColumnIndex		= 35;
const long DevIOIEPeraxActionReadWriteFile::m_tbcScheduleSlotsSize						= 20;
const long DevIOIEPeraxActionReadWriteFile::m_tbcScheduleDateSize						= 3;

const long DevIOIEPeraxActionReadWriteFile::m_longStringColumnMaxSize					= 100;

DevIOIEPeraxActionReadWriteFile::DevIOIEPeraxActionReadWriteFile(
	DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest
	)
	: m_fileRequest(fileRequest)
	, m_active(FALSE)
	, m_fileOrder(0)
{
}

DevIOIEPeraxActionReadWriteFile::~DevIOIEPeraxActionReadWriteFile()
{
	if ( m_fileOrder ) DevIOTimeZoneFreeFileOrder(m_fileOrder);
}

BOOL DevIOIEPeraxActionReadWriteFile::active()
{
	return m_active;
}

VOID DevIOIEPeraxActionReadWriteFile::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

VOID DevIOIEPeraxActionReadWriteFile::setState(USHORT usState)
{
	m_fileRequest->usState = usState;
	DevIOGetTime( &m_fileRequest->sTime );
}
