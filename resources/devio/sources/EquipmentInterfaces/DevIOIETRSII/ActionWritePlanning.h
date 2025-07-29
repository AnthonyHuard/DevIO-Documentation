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

#ifndef _trsiiie_ActionWritePlanning_h_
#define _trsiiie_ActionWritePlanning_h_

#include <map>
#include <list>
#include "ActionEtat.h"
#include "DevIOKitXmlTimeZone.h"
#include "Data.h"
#include "PlanningData.h"
#include "ActionEress.h"
#include "ActionPE.h"
#include "ActionPB.h"
#include "ActionWritePlanningEasy.h"
#include "ActionWritePlanningClip.h"

namespace DevIO { namespace TrsIIIE
{	
	class ActionWritePlanning : public Action, public PlanningData
	{
		public:
			typedef DevIOSharedPtr<ActionWritePlanning> Ptr;

			ActionWritePlanning(Equipment & equipment, const char * planningFileName);

			ActionEtatEcriturePGMH::Ptr m_actionEtatEcriturePGMH;
			ActionEtatEcriturePGMA::Ptr m_actionEtatEcriturePGMA;
			ActionEtatEcritureOPTIMI::Ptr m_actionEtatEcritureOPTIMI;
			ActionWritePlanningEasy::Ptr m_actionWritePlanningEasy;
			ActionWritePlanningClip::Ptr m_actionWritePlanningClip;

			USHORT status() const;
			typedef std::map<std::string, Data> DataMap;

		protected:

			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			bool parseAll(PDEVIO_TIME_ZONE_PLANNING planning);
			bool parse(PDEVIO_TIME_ZONE_PLANNING planning);
			bool parseAll(PDEVIO_TIME_ZONE_DAY day, std::string adr);
			bool parse(PDEVIO_TIME_ZONE_DAY day, std::string adr);
			bool parseAll(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, E_DEVIO_TIME_ZONE_ID_DAY eday, std::string adr);
			bool parse(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, E_DEVIO_TIME_ZONE_ID_DAY eday, std::string adr);
			bool parseAll(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, std::string adr);
			bool parse(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, DataPGMA & dataPGMA);
			std::string parsePeriodeOptimi ( USHORT heure, USHORT minute);

			Result startSubA();

			void initPGMH(DataPGMA & dataPGMA);

			const std::string m_planningFileName;
			USHORT m_status;
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;
			PDEVIO_TIME_ZONE_PLANNING planning;
			DataMap m_data;
			std::string m_trameOptimi;
			std::string m_firstCouple;
			std::string m_secondCouple;
			std::string m_thirdCouple;
			std::string m_fourthCouple;
			std::string m_fifthCouple;
			std::string m_sixthCouple;
	};

} }

#endif
