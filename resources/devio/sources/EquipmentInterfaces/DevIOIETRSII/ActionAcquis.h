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

#ifndef _triiie_actionacquis_h_
#define _triiie_actionacquis_h_

#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionAcquis : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionAcquis> Ptr;

			ActionAcquis(Equipment & equipment);
			bool checkFinAcquis() const { return m_finAcquis;}
			std::map<std::string,Data> getDataAcq() const { return m_data;}

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			virtual Result decodeTrame(std::string &trame);

		private:
			DataMap m_data;
			bool m_finAcquis;
	};

	class ActionAcquisAcq : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionAcquisAcq> Ptr;

			ActionAcquisAcq(Equipment & equipment);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

	};
} }

#endif
