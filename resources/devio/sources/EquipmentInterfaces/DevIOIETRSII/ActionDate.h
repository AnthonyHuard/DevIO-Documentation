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

#ifndef _triiie_actionDate_h_
#define _triiie_actionDate_h_

#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE
{

	class ActionReadDate : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionReadDate> Ptr;

			ActionReadDate(Equipment & equipment, std::string &date);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:
			std::string &m_date;
	};

	class ActionWriteDate : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionWriteDate> Ptr;

			ActionWriteDate(Equipment & equipment, std::string date);
			

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:
			std::string m_date;
	};
} }

#endif
