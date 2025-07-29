//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+
#ifndef _triiie_actionpb_h_
#define _triiie_actionpb_h_

#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionReadPb : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionReadPb> Ptr;

			ActionReadPb(Equipment & equipment, int numBoucle);
			DataP getDataPb() const {return m_data;}

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			virtual Result decodeTrame(std::string & trame);

		private:
				int m_numBoucle;
				DataP m_data;
	};

	class ActionWritePB : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionWritePB> Ptr;

			ActionWritePB(Equipment & equipment, std::string &trame);
		
		protected:

			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:
			std::string m_trame;
	};

}}

#endif