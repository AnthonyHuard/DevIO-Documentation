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

#ifndef DevIOIENapbusActionReadWriteFile_h
#define DevIOIENapbusActionReadWriteFile_h

#include "DevIoKitAutoRequest.h"
#include "DevIOKitXmlTimeZone.h"
#include "DevIOIENapbusAction.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture ou d'écriture de fichier
class DevIOIENapbusActionReadWriteFile : public DevIOIENapbusAction
{
	public:
		virtual BOOL active();
		virtual VOID clean();

		static const long m_xflowWeekSlotDaySunday;
		static const long m_xflowWeekSlotDayMonday;
		static const long m_xflowWeekSlotDayTuesday;
		static const long m_xflowWeekSlotDayWednesday;
		static const long m_xflowWeekSlotDayThursday;
		static const long m_xflowWeekSlotDayFriday;
		static const long m_xflowWeekSlotDaySaturday;
		static const long m_xflowWeekSlotDayEveryday;

	protected:
		DevIOIENapbusActionReadWriteFile(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);
		~DevIOIENapbusActionReadWriteFile();

		VOID setState(USHORT usState);

		DevIOAutoRequest<DEVIO_SRV_FILE> m_fileRequest;
		BOOL m_active;

		PDEVIO_TIME_ZONE_FILE_ORDER m_fileOrder;

		static const long m_xflowWeekNameTableIndex;
		static const long m_xflowWeekNameNameColumnIndex;
		static const long m_xflowWeekNameNameColumnSize;
		static const long m_xflowWeekNameUnitColumnIndex;
		static const long m_xflowWeekNameValueColumnIndex;

		static const long m_xflowWeekSlotTableIndex;
		static const long m_xflowWeekSlotNameColumnIndex;
		static const long m_xflowWeekSlotProgColumnIndex;
		static const long m_xflowWeekSlotValueColumnIndex;
		static const long m_xflowWeekSlotDayColumnIndex;
		static const long m_xflowWeekSlotStartHourColumnIndex;
		static const long m_xflowWeekSlotStartMinColumnIndex;
		static const long m_xflowWeekSlotStopHourColumnIndex;
		static const long m_xflowWeekSlotStopMinColumnIndex;

		static const long m_xflowYearNameTableIndex;
		static const long m_xflowYearNameNameColumnIndex;
		static const long m_xflowYearNameWeekColumnIndex;

		static const long m_xflowYearSlotTableIndex;
		static const long m_xflowYearSlotNameColumnIndex;
		static const long m_xflowYearSlotProgColumnIndex;
		static const long m_xflowYearSlotStartMonthColumnIndex;
		static const long m_xflowYearSlotStartDayColumnIndex;
		static const long m_xflowYearSlotStopMonthColumnIndex;
		static const long m_xflowYearSlotStopDayColumnIndex;
		static const long m_xflowYearSlotYearColumnIndex;
		static const long m_xflowYearSlotValueColumnIndex;
		static const long m_xflowYearSlotYearAll;

		static const long m_tbcScheduleTableIndex;
		static const long m_tbcScheduleNameColumnSize;
		static const long m_tbcScheduleDaySlotsColumnIndex;
		static const long m_tbcScheduleExceptionNameColumnIndex;
		static const long m_tbcScheduleExceptionNameColumnSize;
		static const long m_tbcScheduleExceptionSlotsColumnIndex;
		static const long m_tbcScheduleExceptionStartColumnIndex;
		static const long m_tbcScheduleExceptionStopColumnIndex;
		static const long m_tbcScheduleSlotsSize;
		static const long m_tbcScheduleDateSize;

		static const long m_longStringColumnMaxSize;
};

#endif // DevIOIENapbusActionReadWriteFile_h
