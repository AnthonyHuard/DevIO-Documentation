//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _hs_technik_ActionOnInactivity_h_
#define _hs_technik_ActionOnInactivity_h_

#include "ActionHSTechnik.h"

namespace DevIO { namespace HSTechnikIE
{
	class ActionReadOneData;

	class ActionOnInactivity : public ActionHSTechnik
	{
		public:
			ActionOnInactivity(Equipment & equipment);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
	};

} }

#endif
