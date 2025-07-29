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

#ifndef _triiie_writeplanningclip_h_
#define _triiie_writeplanningclip_h_

#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"
#include "DevIOKitXmlTimeZone.h"
#include "ActionPb.h"
#include "ActionPe.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionWritePlanningClip : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionWritePlanningClip> Ptr;

			ActionWritePlanningClip(Equipment & equipment, DevIO::kit::TimeZone::FileOrderAutoPtr & fileOrder);

		protected:

			ActionWritePB::Ptr m_actionWritePb;
			ActionWritePE::Ptr m_actionWritePe;

			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			time_t getUlTime(int startMonth, int stopMonth, int startDay, int stopDay);

		private:
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;
			std::string m_trameExcep1;
			std::string m_trameExcep2;
			std::string m_trame;
			std::vector<std::string> m_listPb;
	};

} }

#endif
