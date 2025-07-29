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

#ifndef _hs_technik_ActionReadVersion_h_
#define _hs_technik_ActionReadVersion_h_

#include "Action.h"
#include "ActionHSTechnik.h"

#include <DevIoKitAutoRequest.h>

#include <boost/shared_array.hpp>

#include <vector>

namespace DevIO { namespace HSTechnikIE {

	class ActionReadVersion : public Action
	{
		public:
			ActionReadVersion(Equipment& equipment);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			virtual Result processEvent(const EventChannel& evt);
			virtual Result processEvent(const EventTimerEquipment& evt);

			bool readTelegram(ActionHSTechnik::CommandDesc const& cd, std::string const& parameter, const std::string& response, USHORT telegramNumber);

			USHORT m_telegramNumber;
	};
}}
#endif
