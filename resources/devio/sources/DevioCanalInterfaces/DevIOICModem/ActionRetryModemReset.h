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

#ifndef ActionRetryModemReset_h
#define ActionRetryModemReset_h

#include "Action.h"

namespace DevIO { namespace ICModem {

	class ActionModemReset;

	class ActionRetryModemReset : public Action
	{
		public:
			virtual std::string traceName() const { return "RetryModemReset"; }
			virtual ActionResult start();

		private:
			ActionResult subActionModemResetCompleted(ActionResult subActionResult, ActionModemReset & subAction);
	};

} }

#endif // ActionRetryModemReset_h
