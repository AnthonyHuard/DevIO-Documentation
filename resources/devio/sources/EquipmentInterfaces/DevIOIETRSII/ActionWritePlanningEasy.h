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

#ifndef _triiie_writeplanningeasy_h_
#define _triiie_writeplanningeasy_h_

#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"
#include "DevIOKitXmlTimeZone.h"
#include "ActionEress.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionWritePlanningEasy : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionWritePlanningEasy> Ptr;

			ActionWritePlanningEasy(Equipment & equipment, DevIO::kit::TimeZone::FileOrderAutoPtr & fileOrder);

		protected:
			ActionWriteEress::Ptr m_actionWriteEress;

			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			std::string constructInfo (USHORT startH, USHORT startM, USHORT stopH, USHORT stopM, std::string & index );
			std::string setJour(int i);

		private:
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;
			std::string m_trameLabel;
			std::string m_trame;
			std::vector<std::string> m_listTrame;
			USHORT m_test;
	};

} }

#endif
