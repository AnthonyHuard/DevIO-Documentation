//-----------------------------------------------------------------------------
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
//-----------------------------------------------------------------------------

#ifndef _lacbusie_ActionWritePlanning_h_
#define _lacbusie_ActionWritePlanning_h_

#include "ActionSendUI.h"
#include "PlanningData.h"
#include "DevIOKitXmlTimeZone.h"
#include "UISerializer.h"
#include <map>

namespace DevIO { namespace LacbusIE
{

	class ActionWriteUI_C_pru : public Action , public PlanningData
	{
		public:
			typedef DevIOSharedPtr<ActionWriteUI_C_pru> Ptr;

			ActionWriteUI_C_pru(Equipment & equipment, std::vector<PlanningSlot> &planningSlots, std::vector<UniversalSlot> &universalSlots,std::vector<ExceptionS500> &derogationSlots);
			USHORT status() const { return m_status; }

		protected:			
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			USHORT m_status;
			std::vector<PlanningSlot> &m_planningSlots;
			std::vector<UniversalSlot> &m_universalSlots;
			std::vector<ExceptionS500> &m_derogationSlots;

			UISerializer m_uiSerializer;

			ActionSendUI::Ptr m_actionSendUI;
	};

	class ActionWritePlanningSlots : public Action, public PlanningData {
		public:
			typedef DevIOSharedPtr<ActionWritePlanningSlots> Ptr;

			ActionWritePlanningSlots(Equipment & equipment, std::vector<PlanningSlot> &planningSlots );

			USHORT status() const;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			Result sendNextPlanningSlot();

			USHORT m_status;
			std::vector<PlanningSlot> &m_planningSlots;
			int m_slotIndex;
	};

	class ActionWriteUniversalSlots : public Action, public PlanningData {
		public:
			typedef DevIOSharedPtr<ActionWriteUniversalSlots> Ptr;

			ActionWriteUniversalSlots(Equipment & equipment, std::vector<UniversalSlot> &universalSlots );

			USHORT status() const;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			Result sendNextUniversalSlot();

			USHORT m_status;
			std::vector<UniversalSlot> &m_universalSlots;
			int m_slotIndex;
	};

	class ActionWriteDerogationSlots : public Action, public PlanningData {
		public:
			typedef DevIOSharedPtr<ActionWriteDerogationSlots> Ptr;

			ActionWriteDerogationSlots(Equipment & equipment, std::vector<ExceptionS500> &derogationSlots );

			USHORT status() const;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			Result sendNextDerogationSlot();

			USHORT m_status;
			std::vector<ExceptionS500> &m_derogationSlots;
			int m_slotIndex;
	};

	class ActionWriteExceptionsS50 : public Action, public PlanningData {
		public:
			typedef DevIOSharedPtr<ActionWriteExceptionsS50> Ptr;

			ActionWriteExceptionsS50(Equipment & equipment, std::vector<ExceptionS50> &exceptions );

			USHORT status() const;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			Result sendNextException();

			USHORT m_status;
			std::vector<ExceptionS50> &m_exceptions;
			int m_slotIndex;
	};

	class ActionWritePlanning : public Action, public PlanningData
	{
		public:
			typedef DevIOSharedPtr<ActionWritePlanning> Ptr;

			ActionWritePlanning(Equipment & equipment, const char * planningFileName);

			USHORT status() const;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			bool parseAll(PDEVIO_TIME_ZONE_PLANNING planning);
			bool parse(PDEVIO_TIME_ZONE_PLANNING planning);
			bool parseAll(PDEVIO_TIME_ZONE_DAY day, PlanningSlot &planningSlot, int planningSlotNumber);
			bool parse(PDEVIO_TIME_ZONE_DAY day, PlanningSlot &planningSlot, int planningSlotNumber);
			bool parseAll(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, PlanningDay &planningDay, int planningSlotNumber);
			bool parse(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, PlanningDay &planningDay, int planningSlotNumber);
			bool parseAll(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, int planningSlotNumber);
			bool parse(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, int planningSlotNumber);

			bool parseAll(PS500_TIME_ZONE_PLANNINGS plannings);
			bool parse(PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod);
			bool parseAll(PS500_TIME_ZONE_DAY day, PlanningSlot &planningSlot, USHORT planningSlotNumber);
			bool parse(PS500_TIME_ZONE_DAY day, PlanningSlot &planningSlot, USHORT planningSlotNumber);
			bool parseAll(PS500_TIME_ZONE_TIME_RANGE timeRange, PlanningDay &planningDay, USHORT planningSlotNumber);
			bool parse(PS500_TIME_ZONE_TIME_RANGE timeRange, PlanningDay &planningDay, USHORT planningSlotNumber);
			bool parse(PS500_TIME_ZONE_UNIVERSAL_PERIOD pUniversalPeriod);
			bool parse(PS500_TIME_ZONE_DEROGATION pDerogation);

			const std::string m_planningFileName;
			USHORT m_status;
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;

			std::vector<PlanningSlot> m_planningSlots;
			std::vector<ExceptionS50> m_S50Exceptions;
			std::vector<ExceptionS500> m_S500Exceptions;
			std::vector<UniversalSlot> m_universalSlots;

			ActionWritePlanningSlots::Ptr m_actionWritePlanningSlots;
			ActionWriteUniversalSlots::Ptr m_actionWriteUniversalSlots;
			ActionWriteDerogationSlots::Ptr m_actionWriteDerogationSlots;
			ActionWriteExceptionsS50::Ptr m_actionWriteExceptionsS50;
			ActionWriteUI_C_pru::Ptr m_actionWriteUI_C_pru;
	};

} }

#endif // _lacbusie_ActionWritePlanning_h_
