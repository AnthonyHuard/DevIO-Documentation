#include <libxml\tree.h>


typedef struct s_IQ3TimeZoneInstant IQ3_TIME_ZONE_INSTANT, *PIQ3_TIME_ZONE_INSTANT;
struct s_IQ3TimeZoneInstant {
	PIQ3_TIME_ZONE_INSTANT		pNextInstant;
	CHAR						achIDInstant[DEVIO_LEN_ADDRESS + 1];
	USHORT						usHour;
	USHORT						usMinute;
	CHAR						achValue[DEVIO_LEN_ADDRESS + 1];
	CHAR						achAction[DEVIO_LEN_ADDRESS + 1];
};

typedef struct s_IQ3TimeZoneDay IQ3_TIME_ZONE_DAY, *PIQ3_TIME_ZONE_DAY;
struct s_IQ3TimeZoneDay{
	PIQ3_TIME_ZONE_DAY			pNextDay;
	E_DEVIO_TIME_ZONE_ID_DAY	eIDDay;
	USHORT						usNbInstants;
	PIQ3_TIME_ZONE_INSTANT		pFirstInstant;
	PIQ3_TIME_ZONE_INSTANT		pLastInstant;
};

typedef struct s_IQ3TimeZoneExceptionPeriod IQ3_TIME_ZONE_EXCEPTION_PERIOD, *PIQ3_TIME_ZONE_EXCEPTION_PERIOD;
struct s_IQ3TimeZoneExceptionPeriod {
	PIQ3_TIME_ZONE_EXCEPTION_PERIOD	pNextExceptionPeriod;
	CHAR								achIDExceptionPeriod[DEVIO_LEN_ADDRESS + 1];
	CHAR							    achName[DEVIO_LEN_ADDRESS + 1];
	USHORT								usStartMonth;
	USHORT								usStartDay;
	USHORT								usStopMonth;
	USHORT								usStopDay;
	CHAR                                achUse[DEVIO_LEN_ADDRESS + 1];
	USHORT								usPriority;
	CHAR								achAction[DEVIO_LEN_ADDRESS + 1];
	USHORT								usNbDays;
	PIQ3_TIME_ZONE_DAY					pFirstDay;
	PIQ3_TIME_ZONE_DAY					pLastDay;
};

typedef struct s_IQ3TimeZonePlanning IQ3_TIME_ZONE_PLANNING, *PIQ3_TIME_ZONE_PLANNING;
struct s_IQ3TimeZonePlanning{
	PIQ3_TIME_ZONE_PLANNING			pNextPlanning;
	CHAR							achIDPlanning[DEVIO_LEN_ADDRESS + 1];
	CHAR							achName[DEVIO_LEN_ADDRESS + 1];
	CHAR							achCurrentValue[DEVIO_LEN_ADDRESS + 1];
	USHORT							usNbDays;
	PIQ3_TIME_ZONE_DAY			pFirstDay;
	PIQ3_TIME_ZONE_DAY			pLastDay;
	USHORT							usNbExceptionPeriods;
	PIQ3_TIME_ZONE_EXCEPTION_PERIOD	pFirstExceptionPeriod;
	PIQ3_TIME_ZONE_EXCEPTION_PERIOD	pLastExceptionPeriod;
};

typedef struct s_IQ3TimeZonePlannings{
	USHORT						usNbPlannings;
	PIQ3_TIME_ZONE_PLANNING		pFirstPlanning;
	PIQ3_TIME_ZONE_PLANNING		pLastPlanning;
}IQ3_TIME_ZONE_PLANNINGS, *PIQ3_TIME_ZONE_PLANNINGS;

extern USHORT TrendReadPhV2(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder);
extern void TrendWritePhV2(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder);
extern USHORT TrendFreePhV2(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder);

extern PIQ3_TIME_ZONE_PLANNINGS IQ3AllocPlannings();
extern PIQ3_TIME_ZONE_PLANNING IQ3AllocPlanning();
extern PIQ3_TIME_ZONE_DAY IQ3AllocDay();
extern PIQ3_TIME_ZONE_INSTANT IQ3AllocInstant();
extern PIQ3_TIME_ZONE_EXCEPTION_PERIOD IQ3AllocExceptionPeriod();

extern VOID IQ3AddPlanning(PIQ3_TIME_ZONE_PLANNINGS pPlannings, PIQ3_TIME_ZONE_PLANNING pPlanning);
extern VOID IQ3AddPlanningDay(PIQ3_TIME_ZONE_PLANNING pPlanning, PIQ3_TIME_ZONE_DAY pDay);
extern VOID IQ3AddDayInstant(PIQ3_TIME_ZONE_DAY pDay, PIQ3_TIME_ZONE_INSTANT pInstant);
extern VOID IQ3AddExceptionPeriod(PIQ3_TIME_ZONE_PLANNING pPlanning, PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod);
extern VOID IQ3AddExceptionPeriodDay(PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod, PIQ3_TIME_ZONE_DAY pDay);