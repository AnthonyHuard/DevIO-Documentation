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

#ifndef ActionQuit_h
#define ActionQuit_h

#include "Action.h"

namespace DevIO { namespace ICModem {

	class ActionModemDisconnect;

	class ActionQuit : public Action
	{
		public:
			virtual std::string traceName() const { return "Quit"; }
			virtual void clean();
			virtual ActionResult start();

		protected:
			ActionResult subActionModemDisconnectCompleted(ActionResult subActionResult, ActionModemDisconnect & subAction);
			ActionResult closeComPortAndQuit();
	};

} }

#endif // ActionQuit_h
