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

#define INCL_BASE
#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIENapbusActionReadWriteFile.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionReadWriteFile
//-----------------------------------------------------------------------------
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotDaySunday					= 1;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotDayMonday					= 2;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotDayTuesday					= 4;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotDayWednesday				= 8;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotDayThursday					= 16;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotDayFriday					= 32;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotDaySaturday					= 64;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotDayEveryday					= 127;

const long DevIOIENapbusActionReadWriteFile::m_xflowWeekNameTableIndex					= 14;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekNameNameColumnIndex				= 0;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekNameNameColumnSize				= 21;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekNameUnitColumnIndex				= 3;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekNameValueColumnIndex			= 9;

const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotTableIndex					= 15;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotNameColumnIndex				= 0;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotProgColumnIndex				= 2;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotValueColumnIndex			= 3;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotDayColumnIndex				= 5;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotStartHourColumnIndex		= 6;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotStartMinColumnIndex			= 7;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotStopHourColumnIndex			= 8;
const long DevIOIENapbusActionReadWriteFile::m_xflowWeekSlotStopMinColumnIndex			= 9;

const long DevIOIENapbusActionReadWriteFile::m_xflowYearNameTableIndex					= 16;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearNameNameColumnIndex				= 0;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearNameWeekColumnIndex				= 3;

const long DevIOIENapbusActionReadWriteFile::m_xflowYearSlotTableIndex					= 17;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearSlotNameColumnIndex				= 0;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearSlotProgColumnIndex				= 2;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearSlotStartMonthColumnIndex		= 4;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearSlotStartDayColumnIndex			= 3;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearSlotStopMonthColumnIndex		= 6;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearSlotStopDayColumnIndex			= 5;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearSlotYearColumnIndex				= 7;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearSlotValueColumnIndex			= 8;
const long DevIOIENapbusActionReadWriteFile::m_xflowYearSlotYearAll						= 0;

const long DevIOIENapbusActionReadWriteFile::m_tbcScheduleTableIndex					= 10;
const long DevIOIENapbusActionReadWriteFile::m_tbcScheduleNameColumnSize				= 17;
const long DevIOIENapbusActionReadWriteFile::m_tbcScheduleDaySlotsColumnIndex			= 12;
const long DevIOIENapbusActionReadWriteFile::m_tbcScheduleExceptionNameColumnIndex		= 2;
const long DevIOIENapbusActionReadWriteFile::m_tbcScheduleExceptionNameColumnSize		= 13;
const long DevIOIENapbusActionReadWriteFile::m_tbcScheduleExceptionSlotsColumnIndex		= 19;
const long DevIOIENapbusActionReadWriteFile::m_tbcScheduleExceptionStartColumnIndex		= 27;
const long DevIOIENapbusActionReadWriteFile::m_tbcScheduleExceptionStopColumnIndex		= 35;
const long DevIOIENapbusActionReadWriteFile::m_tbcScheduleSlotsSize						= 20;
const long DevIOIENapbusActionReadWriteFile::m_tbcScheduleDateSize						= 3;

const long DevIOIENapbusActionReadWriteFile::m_longStringColumnMaxSize					= 100;

DevIOIENapbusActionReadWriteFile::DevIOIENapbusActionReadWriteFile(
	DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest
	)
	: m_fileRequest(fileRequest)
	, m_active(FALSE)
	, m_fileOrder(0)
{
}

DevIOIENapbusActionReadWriteFile::~DevIOIENapbusActionReadWriteFile()
{
	if ( m_fileOrder ) DevIOTimeZoneFreeFileOrder(m_fileOrder);
}

BOOL DevIOIENapbusActionReadWriteFile::active()
{
	return m_active;
}

VOID DevIOIENapbusActionReadWriteFile::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

VOID DevIOIENapbusActionReadWriteFile::setState(USHORT usState)
{
	m_fileRequest->usState = usState;
	DevIOGetTime( &m_fileRequest->sTime );
}
