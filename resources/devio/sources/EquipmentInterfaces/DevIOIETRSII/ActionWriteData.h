//-----------------------------------------------------------------------------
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
//-----------------------------------------------------------------------------

#ifndef _trsiiie_ActionWriteData_h_
#define _trsiiie_ActionWriteData_h_

#include "ActionReadWriteData.h"
#include "ActionEtat.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionWriteData : public ActionReadWriteData
	{
		public:
			enum TypeBloc{
				PID,
				COURBE_CHAUFFE,
				OPTI,
				INCONNU
			};
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			ActionTRSII::Ptr m_actionEtatEcriture;
			virtual std::string constructTrameCourbeChauff();
			virtual std::string constructTramePID();
			virtual TypeBloc findTypeBloc(std::string blocAdress);
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
	};

} }

#endif //
