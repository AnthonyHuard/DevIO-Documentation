//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _trsiiie_ActionReadPlanning_h_
#define _trsiiie_ActionReadPlanning_h_

#include "Action.h"
#include "ActionEtat.h"
#include "DevIOKitXmlTimeZone.h"
#include <map>
#include <list>
#include "Data.h"
#include "PlanningData.h"
#include "ActionPB.h"
#include "ActionPE.h"
#include "ActionRessL.h"
#include "ActionEress.h"
#include "ActionRess.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionReadPlanning : public Action, public PlanningData
	{
		public:
			typedef DevIOSharedPtr<ActionReadPlanning> Ptr;
			
			ActionReadPlanning(Equipment & equipment, const char * planningFileName, std::string adrInfos);
			
			USHORT status() const;

		protected:
			ActionEtatLecture::Ptr m_actionEtatLecture;
			ActionReadPb::Ptr m_actionReadPb;
			ActionReadPe::Ptr m_actionReadPe;
			ActionReadRessL::Ptr m_actionReadRessL;
			ActionReadEress::Ptr m_actionReadEress;
			ActionRess::Ptr m_actionRess;

			void saveDataPb(DataP data);
			void saveDataPe(DataP data);
			void saveDataPePb();
			void saveDataDominno(DataMap data);
			void saveMnemoDominno(DataMap data);

			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			
			bool createListeAdr();
			Result createFile();
			Result createFileClip();

			PDEVIO_TIME_ZONE_DAY decodePlanningDayOPTIMI( DataOptimi & dataO, DataPGMH::Jour jour );
			PDEVIO_TIME_ZONE_DAY decodePlanningDay( DataPGMH & dataH, DataPGMH::Jour jour );
			PDEVIO_TIME_ZONE_DAY decodePlanningDayPb(std::string heureDebutFin, int jour);
			PDEVIO_TIME_ZONE_DAY decodePlanningDayExceptionPe( bool direct,std::string hDebutFin );

			void ExceptionPeriod(DevIO::kit::TimeZone::PlanningAutoPtr &planningPtr, int periode, int startM, int startD, int stopM, int stopD, bool direct);
			void ExceptionPeriodPe(DevIO::kit::TimeZone::PlanningAutoPtr &planningPtr, std::string DateDebutFin, int NumExcept, std::string hDebutFinExcept1, std::string hDebutFinExcept2, bool direct);
			
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;
			USHORT m_numBoucle;
			USHORT m_status;
			const std::string m_planningFileName;
			std::string m_adrInfos;
			std::string m_numRess;
			std::string m_classNum;

			std::list<std::string> m_adrH;
			std::list<std::string> m_adrA;
			std::list<std::string> m_adrO;

			DataMap m_dataH;
			DataMap m_dataA;
			DataMap m_dataO;

			std::map<std::string, DataP> m_dataPe;
			std::map<std::string, DataP> m_dataPb;
			std::map<std::string, std::string > m_ressClass;
			std::map<std::string, std::string >::iterator m_ressClassIt;
	};
} }
#endif
