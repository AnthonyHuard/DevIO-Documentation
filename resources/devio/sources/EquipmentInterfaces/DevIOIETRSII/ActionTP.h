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

#ifndef _triiie_actiontp_h_
#define _triiie_actiontp_h_

#include "Action.h"
#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionTp : public ActionTRSII
	{
		public:

			typedef DevIOSharedPtr<ActionTp> Ptr;

			ActionTp(Equipment & equipment, unsigned short numTrace, unsigned short nbrTrace);
			DataTpMap const& getDataTp() const { return m_dataTp; }

		protected:

			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			virtual Result decodeTrame(std::string &trame);

		private:
			unsigned short m_numTrace;
			unsigned short m_nbrTrace;
			DataTpMap m_dataTp;
			
			
	};

} }

#endif
