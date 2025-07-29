//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+
#include <string>
#include "DevIOKitXmlTimeZone.h"
#include <libxml\tree.h>

namespace DevIO { namespace LacbusIE
{
typedef struct s_S500TimeZoneTimeRange S500_TIME_ZONE_TIME_RANGE, *PS500_TIME_ZONE_TIME_RANGE;
struct s_S500TimeZoneTimeRange {
	PS500_TIME_ZONE_TIME_RANGE	pNextTimeRange;
	USHORT						usNumber;
	USHORT						usStartHour;
	USHORT						usStartMinute;
	USHORT						usStopHour;
	USHORT						usStopMinute;
};

typedef struct s_S500TimeZoneDay S500_TIME_ZONE_DAY, *PS500_TIME_ZONE_DAY;
struct s_S500TimeZoneDay{
	PS500_TIME_ZONE_DAY			pNextDay;
	E_DEVIO_TIME_ZONE_ID_DAY	eIDDay;
	USHORT						usNbTimeRanges;
	PS500_TIME_ZONE_TIME_RANGE	pFirstTimeRange;
	PS500_TIME_ZONE_TIME_RANGE	pLastTimeRange;
};

typedef struct s_S500TimeZoneWeeklyPeriod S500_TIME_ZONE_WEEKLY_PERIOD, *PS500_TIME_ZONE_WEEKLY_PERIOD;
struct s_S500TimeZoneWeeklyPeriod{
	PS500_TIME_ZONE_WEEKLY_PERIOD	pNextWeeklyPeriod;
	USHORT							usNumber;
	USHORT							usNbDays;
	PS500_TIME_ZONE_DAY				pFirstDay;
	PS500_TIME_ZONE_DAY				pLastDay;
};

typedef struct s_S500TimeZoneUniversalPeriod S500_TIME_ZONE_UNIVERSAL_PERIOD, *PS500_TIME_ZONE_UNIVERSAL_PERIOD;
struct s_S500TimeZoneUniversalPeriod{
	PS500_TIME_ZONE_UNIVERSAL_PERIOD	pNextUniversalPeriod;
	USHORT								usNumber;
	USHORT								usStartDay;
	USHORT								usStartMonth;
	USHORT								usStartHour;
	USHORT								usStartMinute;
	USHORT								usStopDay;
	USHORT								usStopMonth;
	USHORT								usStopHour;
	USHORT								usStopMinute;
};

typedef struct s_S500TimeZoneDerogation S500_TIME_ZONE_DEROGATION, *PS500_TIME_ZONE_DEROGATION;
struct s_S500TimeZoneDerogation{
	PS500_TIME_ZONE_DEROGATION	pNextDerogation;
	USHORT						usNumber;
	USHORT						usNormal;
	USHORT						usReplacement;											
	USHORT						usUniversal;
};

typedef struct s_S500TimeZonePlannings{
	USHORT								usNbWeeklyPeriods;
	PS500_TIME_ZONE_WEEKLY_PERIOD		pFirstWeeklyPeriod;
	PS500_TIME_ZONE_WEEKLY_PERIOD		pLastWeeklyPeriod;
	USHORT								usNbUniversalPeriods;
	PS500_TIME_ZONE_UNIVERSAL_PERIOD	pFirstUniversalPeriod;
	PS500_TIME_ZONE_UNIVERSAL_PERIOD	pLastUniversalPeriod;
	USHORT								usNbDerogations;
	PS500_TIME_ZONE_DEROGATION			pFirstDerogation;
	PS500_TIME_ZONE_DEROGATION			pLastDerogation;

}S500_TIME_ZONE_PLANNINGS, *PS500_TIME_ZONE_PLANNINGS;

extern USHORT ReadPhV2(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder);
extern void WritePhV2(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder);
extern USHORT freePhV2(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder);

extern PS500_TIME_ZONE_PLANNINGS		S500AllocPlannings();
extern PS500_TIME_ZONE_WEEKLY_PERIOD	S500AllocWeeklyPeriod();
extern PS500_TIME_ZONE_UNIVERSAL_PERIOD	S500AllocUniversalPeriod();
extern PS500_TIME_ZONE_DEROGATION		S500AllocDerogation();
extern PS500_TIME_ZONE_DAY				S500AllocDay();
extern PS500_TIME_ZONE_TIME_RANGE		S500AllocTimeRange();

extern VOID S500AddWeeklyPeriod(PS500_TIME_ZONE_PLANNINGS pPlannings, PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod);
extern VOID S500AddUniversalPeriod(PS500_TIME_ZONE_PLANNINGS pPlannings, PS500_TIME_ZONE_UNIVERSAL_PERIOD pUniversalPeriod);
extern VOID S500AddDerogation(PS500_TIME_ZONE_PLANNINGS pPlannings, PS500_TIME_ZONE_DEROGATION pDerogation);
extern VOID S500AddWeeklyPeriodDay(PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod, PS500_TIME_ZONE_DAY pDay);
extern VOID S500AddDayTimeRange(PS500_TIME_ZONE_DAY pDay, PS500_TIME_ZONE_TIME_RANGE pTimeRange);

}}