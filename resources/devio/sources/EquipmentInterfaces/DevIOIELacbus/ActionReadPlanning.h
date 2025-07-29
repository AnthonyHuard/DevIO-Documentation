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

#ifndef _lacbusie_ActionReadPlanning_h_
#define _lacbusie_ActionReadPlanning_h_

#include "ActionReadModbus.h"
#include "PlanningData.h"
#include "ActionReadExploitParam.h"
#include "ActionGetControlTable.h"
#include "ActionReadUI_PL.h"
#include "ActionWriteUI_C_blockA.h"
#include "DevIOKitXmlTimeZone.h"
#include <map>

namespace DevIO { namespace LacbusIE
{

	class ActionReadPlanning;

	class ActionReadPlanningSlots : public ActionReadModbus
	{
		public:
			typedef DevIOSharedPtr<ActionReadPlanningSlots> Ptr;

			ActionReadPlanningSlots(Equipment & equipment, ActionReadPlanning &action);

		protected:
			virtual std::string traceName() const;
			virtual void decodeUI( std::vector<USHORT> &data );
			virtual Result onError( ModbusSender &mRecv );
			ActionReadPlanning &m_action;
	};

	class ActionReadPlanningExceptionsS50 : public ActionReadModbus
	{
		public:
			typedef DevIOSharedPtr<ActionReadPlanningExceptionsS50> Ptr;

			ActionReadPlanningExceptionsS50(Equipment & equipment, ActionReadPlanning &action);

		protected:
			virtual std::string traceName() const;
			virtual void decodeUI( std::vector<USHORT> &data );
			virtual Result onError( ModbusSender &mRecv );
			ActionReadPlanning &m_action;
	};

	class ActionReadPlanningExceptionsS500 : public ActionReadModbus
	{
		public:
			typedef DevIOSharedPtr<ActionReadPlanningExceptionsS500> Ptr;

			ActionReadPlanningExceptionsS500(Equipment & equipment, ActionReadPlanning &action);

		protected:
			virtual std::string traceName() const;
			virtual void decodeUI( std::vector<USHORT> &data );
			virtual Result onError( ModbusSender &mRecv );
			ActionReadPlanning &m_action;
	};

	class ActionReadUniversalSlots : public ActionReadModbus
	{
		public:
			typedef DevIOSharedPtr<ActionReadUniversalSlots> Ptr;

			ActionReadUniversalSlots(Equipment & equipment, ActionReadPlanning &action);

		protected:
			virtual std::string traceName() const;
			virtual void decodeUI( std::vector<USHORT> &data );
			virtual Result onError( ModbusSender &mRecv );
			ActionReadPlanning &m_action;
	};

	class ActionReadPlanning : public ActionReadExploitParam, public PlanningData
	{
		public:
			typedef DevIOSharedPtr<ActionReadPlanning> Ptr;

			ActionReadPlanning(Equipment & equipment, const char * planningFileName);

			USHORT status() const;

			DiscoveryData m_discoveryData;


			void setPlanningSlot( const std::vector<USHORT> &data );
			void addPlanningSlot( const std::vector<USHORT> &data );
			void addPlanningSlot();
			void addS50Exception( const std::vector<USHORT> &data );
			void addS50Exception();
			void setS500Exception( const std::vector<USHORT> &data );
			void addS500Exception( const std::vector<USHORT> &data );
			void addS500Exception();
			void setUniversalSlot( const std::vector<USHORT> &data );
			void addUniversalSlot( const std::vector<USHORT> &data );
			void addUniversalSlot();

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			Result decodePlanningS50();
			Result decodePlanningS500();
			Result decodePlanningS500V2();
			PDEVIO_TIME_ZONE_DAY decodePlanningDay( PlanningDay& day );

			const std::string m_planningFileName;
			USHORT m_status;
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;
			bool m_readConfig;
			bool m_configOk;

			//action Sofbus
			ActionReadPlanningSlots::Ptr m_actionReadPlanningSlots;
			ActionReadPlanningExceptionsS50::Ptr m_actionReadPlanningExceptionsS50;
			ActionReadPlanningExceptionsS500::Ptr m_actionReadPlanningExceptionsS500;
			ActionReadUniversalSlots::Ptr m_actionReadUniversalSlots;
			//action Lacbus
			ActionWriteUI_C_blockA::Ptr m_actionWriteUI_C_blockA;
			ActionGetControlTable::Ptr m_actionGetControlTable;
			ActionReadUI_K::Ptr m_ActionReadUI_K;
			ActionReadUI_PL::Ptr m_ActionReadUI_PL;
			ActionReadUI_PL::Ptr m_ActionReadUI_PL_standby;

			std::vector<PlanningSlot> m_planningSlots;
			std::vector<ExceptionS50> m_S50Exceptions;
			std::vector<ExceptionS500> m_S500Exceptions;
			std::vector<UniversalSlot> m_universalSlots;

	
	};

} }

#endif // _lacbusie_ActionReadPlanning_h_
