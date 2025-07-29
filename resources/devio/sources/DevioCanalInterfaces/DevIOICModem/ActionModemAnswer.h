//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef ActionModemAnswer_h
#define ActionModemAnswer_h

#include "Action.h"

namespace DevIO { namespace ICModem {

	class ActionModemExecCmdList;

	class ActionModemAnswer : public Action
	{
		public:
			virtual std::string traceName() const { return "ModemAnswer"; }
			virtual ActionResult start();

		protected:
			ActionResult subActionAnswerCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction);
			ActionResult fail();
	};

} }

#endif // ActionModemAnswer_h
