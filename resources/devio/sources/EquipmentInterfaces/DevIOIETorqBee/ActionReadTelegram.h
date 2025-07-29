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

#ifndef _hs_technik_ActionReadTelegram_h_
#define _hs_technik_ActionReadTelegram_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>

#include <boost/shared_array.hpp>

#include <vector>

namespace DevIO { namespace HSTechnikIE {

	class ActionReadTelegram : public Action
	{
		public:
			ActionReadTelegram(Equipment& equipment, const std::string& frame, bool rmsg = false);

		protected:

			virtual std::string traceName() const;
			virtual Result start();

			std::string m_frame;
	};
}}
#endif