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

#ifndef _triiie_actioneven_h_
#define _triiie_actioneven_h_

#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionEven : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionEven> Ptr;

			ActionEven(Equipment & equipment, unsigned short numTel);
			std::map<std::string,Data> getDataEven() const {return m_data;}
			bool CheckEvenFin() const {return m_finEven;}

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			virtual Result decodeTrame( std::string &trame);

		private:
			std::map<std::string,Data> m_data;
			unsigned short m_numTel;
			bool m_finEven;
	};

	class ActionEvenAcq : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionEvenAcq> Ptr;

			ActionEvenAcq(Equipment & equipment, unsigned short numTel);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:
			unsigned short m_numTel;
	};
} }

#endif
