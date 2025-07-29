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

#ifndef ActionIdle_h
#define ActionIdle_h

#include "Action.h"

namespace DevIO { namespace ICModem {

	class ActionIdle : public Action
	{
		public:
			virtual void trace(const std::string & text) const;

			virtual std::string traceName() const { return "Idle"; }
			virtual ActionResult start();
			virtual ActionResult processEventModemResponse(EventModemResponse & event);
			virtual ActionResult processEventModemData(EventModemData & event);
	};

} }

#endif // ActionIdle_h
