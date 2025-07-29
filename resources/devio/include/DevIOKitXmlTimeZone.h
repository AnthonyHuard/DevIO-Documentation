
#ifndef _H_DEVIOKITXMLTIMEZONE_H_
#define _H_DEVIOKITXMLTIMEZONE_H_
/******************************************************************************/
/**																		     **/
/** NOM DU FICHIER: DevIOKitXmlTimeZone.H			V1.0					 **/
/**																		     **/
/**   COMMENTAIRES:														     **/
/**																		     **/
/**   Fichier du Kit de développement pour VISUAL C++ Microsoft WINDOWS		 **/
/**																		     **/
/**   Le fichier doit être inclu dans les logiciels sources des interfaces	 **/
/**   equipements  gérant des programmes horaires							 **/
/**																		     **/
/**   Définition des données et fonctions relatives à l'intègration du       **/
/**   produit DevIO.														 **/
/**																		     **/
/**   LIBRAIRIE:															 **/
/**																			 **/
/**		WINDOWS NT:		DEVIOKIT.lib	DEVIOKIT.DLL						 **/
/**		WINDOWS NT:		DEVIOAPI.lib	DEVIOAPI.DLL						 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2000-2003			 **/
/**--------------------------------------------------------------------------**/	
/**	Historique des évolutions de l'API :									 **/
/**--------------------------------------------------------------------------**/	
/** Propriété de TECHNILOG. Produit déposé APP								 **/
/******************************************************************************/

#include "DevIOKit.h"
//#include <libxml\tree.h>


#ifdef __cplusplus
#ifndef DEVIO_NO_XML_DEFINES
#include <string>
#endif

extern "C" {
#endif // __cplusplus

#define DEVIO_XML_TIME_ZONE_NODE_FILE_ORDER					"DevIOFileOrder"

#define DEVIO_XML_TIME_ZONE_NODE_FILE						"File"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME					"Name"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_ADDRESS				"Address"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_PATH					"Path"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_EQUIPMENT				"Equipment"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_IOCTRL					"IOControl"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_STATUS					"Status"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_VERSION				"Version"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_TYPE					"Type"

#define DEVIO_EXCEPTION_ACTIVE								"True"
#define DEVIO_EXCEPTION_INACTIVE							"False"


// Structures correspondants aux elements des fichier XML de programmes horaires
typedef enum e_DevIOTimeZoneIdDay{
	DEVIO_TIME_ZONE_ID_DAY_SUNDAY,		// 0
	DEVIO_TIME_ZONE_ID_DAY_MONDAY,		// 1
	DEVIO_TIME_ZONE_ID_DAY_TUESDAY,		// 2
	DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY,	// 3
	DEVIO_TIME_ZONE_ID_DAY_THURSDAY,	// 4
	DEVIO_TIME_ZONE_ID_DAY_FRIDAY,		// 5
	DEVIO_TIME_ZONE_ID_DAY_SATURDAY,	// 6
	DEVIO_TIME_ZONE_ID_DAY_EVERYDAY,	// 7
} E_DEVIO_TIME_ZONE_ID_DAY;

typedef struct s_DevIOTimeZoneTimePeriod DEVIO_TIME_ZONE_TIME_PERIOD, *PDEVIO_TIME_ZONE_TIME_PERIOD;
struct s_DevIOTimeZoneTimePeriod {
	PDEVIO_TIME_ZONE_TIME_PERIOD	pNextTimePeriod;
	CHAR							achIDTimePeriod[DEVIO_LEN_ADDRESS + 1];
	CHAR							achName[DEVIO_LEN_ADDRESS + 1];
	USHORT							usStartHour;
	USHORT							usStartMinute;
	USHORT							usStopHour;
	USHORT							usStopMinute;
	CHAR							achInPeriodValue[DEVIO_LEN_ADDRESS + 1];
};

typedef struct s_DevIOTimeZoneDay DEVIO_TIME_ZONE_DAY, *PDEVIO_TIME_ZONE_DAY;
struct s_DevIOTimeZoneDay{
	PDEVIO_TIME_ZONE_DAY			pNextDay;
	E_DEVIO_TIME_ZONE_ID_DAY		eIDDay;
	USHORT							usNbTimePeriods;
	PDEVIO_TIME_ZONE_TIME_PERIOD	pFirstTimePeriod;
	PDEVIO_TIME_ZONE_TIME_PERIOD	pLastTimePeriod;
};

typedef struct s_DevIOTimeZoneExceptionPeriod DEVIO_TIME_ZONE_EXCEPTION_PERIOD, *PDEVIO_TIME_ZONE_EXCEPTION_PERIOD;
struct s_DevIOTimeZoneExceptionPeriod {
	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD	pNextExceptionPeriod;
	CHAR								achIDExceptionPeriod[DEVIO_LEN_ADDRESS + 1];
	CHAR								achName[DEVIO_LEN_ADDRESS + 1];
	BOOL								bActive;	
	USHORT								usStartMonth;
	USHORT								usStartDay;
	USHORT								usStartHour;
	USHORT								usStartMinute;
	USHORT								usStopMonth;
	USHORT								usStopDay;
	USHORT								usStopHour;
	USHORT								usStopMinute;
	USHORT								usNbDays;
	PDEVIO_TIME_ZONE_DAY				pFirstDay;
	PDEVIO_TIME_ZONE_DAY				pLastDay;
};

typedef struct s_DevIOTimeZonePlanning DEVIO_TIME_ZONE_PLANNING, *PDEVIO_TIME_ZONE_PLANNING;
struct s_DevIOTimeZonePlanning{
	PDEVIO_TIME_ZONE_PLANNING			pNextPlanning;
	CHAR								achIDPlanning[DEVIO_LEN_ADDRESS + 1];
	CHAR								achName[DEVIO_LEN_ADDRESS + 1];
	CHAR								achAddress[DEVIO_LEN_ADDRESS + 1];
	CHAR								achOffPeriodValue[DEVIO_LEN_ADDRESS + 1];
	CHAR								achInPeriodValue[DEVIO_LEN_ADDRESS + 1];
	CHAR								achUnit[DEVIO_LEN_ADDRESS + 1];
	USHORT								usNbDays;
	PDEVIO_TIME_ZONE_DAY				pFirstDay;
	PDEVIO_TIME_ZONE_DAY				pLastDay;
	USHORT								usNbExceptionPeriods;
	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD	pFirstExceptionPeriod;
	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD	pLastExceptionPeriod;
};

typedef struct s_DevIOTimeZoneExceptionDay DEVIO_TIME_ZONE_EXCEPTION_DAY, *PDEVIO_TIME_ZONE_EXCEPTION_DAY;
struct s_DevIOTimeZoneExceptionDay {
	PDEVIO_TIME_ZONE_EXCEPTION_DAY	pNextExceptionDay;
	CHAR							achIDExceptionDay[DEVIO_LEN_ADDRESS + 1];
	CHAR							achName[DEVIO_LEN_ADDRESS + 1];
	USHORT							usMonth;
	USHORT							usDay;
	USHORT							usNbTimePeriods;
	PDEVIO_TIME_ZONE_TIME_PERIOD	pFirstTimePeriod;
	PDEVIO_TIME_ZONE_TIME_PERIOD	pLastTimePeriod;
};

typedef struct s_DevIOTimeZoneFileOrder{
	CHAR							achName[MAX_PATH + 1];
	CHAR							achPath[MAX_PATH + 1];
	CHAR							achEquipment[DEVIO_LEN_OBJECT_NAME + 1];
	CHAR							achType[MAX_PATH + 1];
	USHORT							usVersion;
	USHORT							usIOControl;
	USHORT							usStatus;
	USHORT							usNbPlannings;
	PDEVIO_TIME_ZONE_PLANNING		pFirstPlanning;
	PDEVIO_TIME_ZONE_PLANNING		pLastPlanning;
	USHORT							usNbExceptionDays;
	PDEVIO_TIME_ZONE_EXCEPTION_DAY	pFirstExceptionDay;
	PDEVIO_TIME_ZONE_EXCEPTION_DAY	pLastExceptionDay;
	PVOID							pPlanningsV2;
} DEVIO_TIME_ZONE_FILE_ORDER, *PDEVIO_TIME_ZONE_FILE_ORDER;



//Un petit typedef pour simplifier la notation
struct _xmlNode;
typedef struct _xmlNode xmlNode;
typedef USHORT (*PFCT_DEVIO_TIME_ZONE_READ_PLANNINGS_V2)(xmlNode*,PDEVIO_TIME_ZONE_FILE_ORDER);
typedef USHORT (*PFCT_DEVIO_TIME_ZONE_FREE_PLANNINGS_V2)(PDEVIO_TIME_ZONE_FILE_ORDER);
typedef VOID   (*PFCT_DEVIO_TIME_ZONE_WRITE_PLANNINGS_V2)(xmlNode*,PDEVIO_TIME_ZONE_FILE_ORDER);
// Fonctions de gestion des fichiers XML de programmes horaires
DEVIO_KIT USHORT DevIOTimeZoneReadFileV2(	PCSTR filename,
										PDEVIO_TIME_ZONE_FILE_ORDER * ppFileOrder,
										BOOL onlyFileNode,PFCT_DEVIO_TIME_ZONE_READ_PLANNINGS_V2 pFctReadPlanningsV2);
DEVIO_KIT USHORT DevIOTimeZoneWriteFileV2(PCSTR filename, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder,PFCT_DEVIO_TIME_ZONE_WRITE_PLANNINGS_V2 pFctWritePlanningsV2);
DEVIO_KIT USHORT DevIOTimeZoneFreeFileOrderV2(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder,PFCT_DEVIO_TIME_ZONE_FREE_PLANNINGS_V2 pFctFreePlanningsV2);

// Fonctions de gestion des fichiers XML de programmes horaires
DEVIO_KIT USHORT DevIOTimeZoneReadFile(	PCSTR filename,
										PDEVIO_TIME_ZONE_FILE_ORDER * ppFileOrder,
										BOOL onlyFileNode);

DEVIO_KIT USHORT DevIOTimeZoneWriteFile(PCSTR filename, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder);

DEVIO_KIT PDEVIO_TIME_ZONE_FILE_ORDER DevIOTimeZoneAllocFileOrder();
DEVIO_KIT PDEVIO_TIME_ZONE_PLANNING DevIOTimeZoneAllocPlanning();
DEVIO_KIT PDEVIO_TIME_ZONE_EXCEPTION_DAY DevIOTimeZoneAllocExceptionDay();
DEVIO_KIT PDEVIO_TIME_ZONE_DAY DevIOTimeZoneAllocDay();
DEVIO_KIT PDEVIO_TIME_ZONE_EXCEPTION_PERIOD DevIOTimeZoneAllocExceptionPeriod();
DEVIO_KIT PDEVIO_TIME_ZONE_TIME_PERIOD DevIOTimeZoneAllocTimePeriod();


DEVIO_KIT USHORT DevIOTimeZoneFreeFileOrder(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder);

DEVIO_KIT USHORT DevIOTimeZoneFreePlanning(PDEVIO_TIME_ZONE_PLANNING pPlanning);
DEVIO_KIT USHORT DevIOTimeZoneFreeExceptionDay(PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay);
DEVIO_KIT USHORT DevIOTimeZoneFreeDay(PDEVIO_TIME_ZONE_DAY pDay);
DEVIO_KIT USHORT DevIOTimeZoneFreeExceptionPeriod(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod);
DEVIO_KIT USHORT DevIOTimeZoneFreeTimePeriod(PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod);

DEVIO_KIT VOID DevIOTimeZoneAddPlanning(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder, PDEVIO_TIME_ZONE_PLANNING pPlanning);
DEVIO_KIT VOID DevIOTimeZoneAddExceptionDay(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder, PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay);
DEVIO_KIT VOID DevIOTimeZoneAddPlanningDay(PDEVIO_TIME_ZONE_PLANNING pPlanning, PDEVIO_TIME_ZONE_DAY pDay);
DEVIO_KIT VOID DevIOTimeZoneAddExceptionPeriod(PDEVIO_TIME_ZONE_PLANNING pPlanning, PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod);
DEVIO_KIT VOID DevIOTimeZoneAddExceptionPeriodDay(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod, PDEVIO_TIME_ZONE_DAY pDay);
DEVIO_KIT VOID DevIOTimeZoneAddDayTimePeriod(PDEVIO_TIME_ZONE_DAY pDay, PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod);
DEVIO_KIT VOID DevIOTimeZoneAddExceptionDayTimePeriod(PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay, PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod);


#ifdef __cplusplus
}

#ifndef DEVIO_NO_XML_DEFINES
typedef unsigned char xmlChar;

namespace DevIO { namespace kit {

typedef std::basic_string<xmlChar> XmlString;

DEVIO_KIT XmlString isolat1ToUTF8(const std::string & text);
DEVIO_KIT std::string UTF8Toisolat1(const XmlString & text);

namespace TimeZone
{

	template <class T, USHORT (*deallocator)(T *pT)>
	class AutoPtr
	{
		public:
			explicit AutoPtr(T *pT = 0)
				: m_pT( pT )
				, m_owner( true )
			{
			}

			AutoPtr(const AutoPtr & rhs)
				: m_pT( rhs.m_pT )
				, m_owner( true )
			{
				rhs.m_owner = false;
			}

			~AutoPtr()
			{
				if ( m_owner && m_pT )
					(*deallocator)( m_pT );
			}

			AutoPtr & operator=(const AutoPtr & rhs)
			{
				if ( m_pT == rhs.m_pT )
					return *this;

				if ( m_owner && m_pT )
					(*deallocator)( m_pT );

				m_pT = rhs.m_pT;
				m_owner = true;
				rhs.m_owner = false;

				return *this;
			}

			T & operator*() const
			{
				return *m_pT;
			}

			T * operator->() const
			{
				return m_pT;
			}

			T * get() const
			{
				return m_pT;
			}

			T * & put()
			{
				if ( m_owner && m_pT )
					(*deallocator)( m_pT );

				m_pT = 0;
				m_owner = true;

				return m_pT;
			}

			T * release() const
			{
				m_owner = false;
				return m_pT;
			}

		private:
			T * m_pT;
			mutable bool m_owner;
	};

	typedef AutoPtr<DEVIO_TIME_ZONE_FILE_ORDER,			DevIOTimeZoneFreeFileOrder>			FileOrderAutoPtr;
	typedef AutoPtr<DEVIO_TIME_ZONE_PLANNING,			DevIOTimeZoneFreePlanning>			PlanningAutoPtr;
	typedef AutoPtr<DEVIO_TIME_ZONE_EXCEPTION_DAY,		DevIOTimeZoneFreeExceptionDay>		ExceptionDayAutoPtr;
	typedef AutoPtr<DEVIO_TIME_ZONE_DAY,				DevIOTimeZoneFreeDay>				DayAutoPtr;
	typedef AutoPtr<DEVIO_TIME_ZONE_EXCEPTION_PERIOD,	DevIOTimeZoneFreeExceptionPeriod>	ExceptionPeriodAutoPtr;
	typedef AutoPtr<DEVIO_TIME_ZONE_TIME_PERIOD,		DevIOTimeZoneFreeTimePeriod>		TimePeriodAutoPtr;

	class DayInserter
	{
		public:
			virtual ~DayInserter() {}
			virtual void operator()(PDEVIO_TIME_ZONE_DAY day) = 0;
	};

	class PlanningDayInserter : public DayInserter
	{
		public:
			PlanningDayInserter(PDEVIO_TIME_ZONE_PLANNING planning) : m_planning(planning) {}

			virtual void operator()(PDEVIO_TIME_ZONE_DAY day)
			{
				DevIOTimeZoneAddPlanningDay(m_planning, day);
			}

		private:
			PDEVIO_TIME_ZONE_PLANNING m_planning;
	};

	class ExceptionPeriodDayInserter : public DayInserter
	{
		public:
			ExceptionPeriodDayInserter(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod) : m_exceptionPeriod(exceptionPeriod) {}

			virtual void operator()(PDEVIO_TIME_ZONE_DAY day)
			{
				DevIOTimeZoneAddExceptionPeriodDay(m_exceptionPeriod, day);
			}

		private:
			PDEVIO_TIME_ZONE_EXCEPTION_PERIOD m_exceptionPeriod;
	};

}

} }

#endif // DEVIO_NO_XML_DEFINES

#endif // __cplusplus

#endif /* _H_DEVIOKITXMLTIMEZONE_H_ */
