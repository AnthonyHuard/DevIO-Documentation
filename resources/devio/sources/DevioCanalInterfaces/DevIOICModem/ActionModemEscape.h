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

#ifndef ActionModemEscape_h
#define ActionModemEscape_h

#include "Action.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICModem {

	class ActionModemEscape : public Action
	{
		public:
			ActionModemEscape();
			~ActionModemEscape();

			virtual std::string traceName() const { return "ModemEscape"; }
			virtual ActionResult start();
			virtual ActionResult processEventModemResponse(EventModemResponse & event);
			virtual ActionResult processEventTimerGeneralPurpose(EventTimerGeneralPurpose & event);

		protected:
			DevIOTimer m_timerModemEscape;

			enum SubAction { WaitingGuardTime, WaitingResponse };
			SubAction m_subAction;

		private:
			void timerModemEscapeCallback(const DevIOTimerEvent & event);
	};

} }

#endif // ActionModemEscape_h
