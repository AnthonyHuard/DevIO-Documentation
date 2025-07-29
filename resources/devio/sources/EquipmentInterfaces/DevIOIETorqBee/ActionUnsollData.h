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

#ifndef _hs_technik_ActionUnsollData_h_
#define _hs_technik_ActionUnsollData_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>

#include <boost/shared_array.hpp>

#include <vector>

namespace DevIO { namespace HSTechnikIE {

	class ActionReadTelegram;
	class ActionReadVersion;

	class ActionUnsollData : public Action
	{
		public:
			ActionUnsollData(Equipment& equipment, const std::string& frame, bool rmsg = false);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel& evt);
			virtual Result processEvent(const EventTimerEquipment& evt);

		private:
			Result decodeTelegram(const std::string& response);
			Result subActionReadTelegramCompleted(Result subActionResult, ActionReadTelegram& subAction);

			std::string m_frame;
			std::vector<std::string> m_telegrams;
	};
}}
#endif
