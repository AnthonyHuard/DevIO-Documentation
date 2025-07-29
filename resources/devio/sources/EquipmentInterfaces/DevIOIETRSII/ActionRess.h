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

#ifndef _triiie_actionress_h_
#define _triiie_actionress_h_

#include "Action.h"
#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionRess : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionRess> Ptr;

			ActionRess(Equipment & equipment, unsigned short numInfo, int nbr);
			DataMap const& getDataRess() const {return m_data;}

			bool checkRessource() const { return m_ressourceCheck;}

			

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			virtual Result decodeTrame(std::string &trame);
		

		private:
			unsigned short m_numInfo;
			int m_nombre;
			bool m_ressourceCheck;
			DataMap m_data;
			
			
	};

} }

#endif
