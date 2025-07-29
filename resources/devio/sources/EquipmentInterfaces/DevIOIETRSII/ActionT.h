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

#ifndef _triiie_actiont_h_
#define _triiie_actiont_h_

#include "Action.h"
#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionT : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionT> Ptr;

			ActionT(Equipment & equipment, unsigned short numTrace, std::string aCtxTime="");
			DataTp getDataT() const {return m_dataT;}

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			virtual Result decodeTrame(std::string &trame);

		private:
			unsigned short m_numTrace;
			DataTp m_dataT;
			std::string m_ctxTime;
	};

} }

#endif
