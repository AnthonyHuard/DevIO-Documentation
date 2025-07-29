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

#ifndef ActionInitInterface_h
#define ActionInitInterface_h

#include "Action.h"

namespace DevIO { namespace ICModem {

	class ActionModemReset;

	class ActionInitInterface : public Action
	{
		public:
			virtual std::string traceName() const { return "InitInterface"; }
			virtual ActionResult start();
			virtual ActionResult processEventInitInterface(EventInitInterface & event);
			virtual ActionResult processEventIncomingCallDestination(EventIncomingCallDestination & event);

		protected:
			ActionResult subActionModemResetCompleted(ActionResult subActionResult, ActionModemReset & subAction);
	};

} }

#endif // ActionInitInterface_h
