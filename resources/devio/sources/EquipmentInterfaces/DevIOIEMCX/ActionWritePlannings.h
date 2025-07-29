//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _MCXIE_ActionWritePlannings_h_
#define _MCXIE_ActionWritePlannings_h_

#include "ActionReadWritePlannings.h"
#include "ActionWritePlanning.h"

namespace DevIO { namespace MCXIE
{

	class ActionWritePlannings : public ActionReadWritePlannings
	{
		public:
			ActionWritePlannings(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;
			PDEVIO_TIME_ZONE_PLANNING		m_pCurrentPlanning;
			PDEVIO_TIME_ZONE_EXCEPTION_DAY	m_pCurrentExceptionDay;
			bool EncodePlanningPartToSend();
			std::string m_Query;
			const std::string m_planningFileName;
			Result subActionWritePlanning(Result subActionResult, ActionWritePlanning & subAction);
			
			
	};

} }

#endif 