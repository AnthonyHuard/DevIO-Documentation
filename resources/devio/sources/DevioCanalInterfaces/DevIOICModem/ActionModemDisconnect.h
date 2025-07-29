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

#ifndef ActionModemDisconnect_h
#define ActionModemDisconnect_h

#include "Action.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICModem {

	class ActionHardwareHangUp;
	class ActionSoftwareHangUp;

	class ActionModemDisconnect : public Action
	{
		public:
			ActionModemDisconnect();

			virtual std::string traceName() const { return "ModemDisconnect"; }
			virtual ActionResult start();

		protected:
			ActionResult subActionHardwareHangUpCompleted(ActionResult subActionResult, ActionHardwareHangUp & subAction);
			ActionResult softwareHangUp();
			ActionResult subActionSoftwareHangUpCompleted(ActionResult subActionResult, ActionSoftwareHangUp & subAction);

			unsigned short m_nbTry;
	};

	class ActionHardwareHangUp : public Action
	{
		public:
			ActionHardwareHangUp();
			~ActionHardwareHangUp();

			virtual std::string traceName() const { return "HardwareHangUp"; }
			virtual ActionResult start();
			virtual ActionResult processEventModemResponse(EventModemResponse & event);
			virtual ActionResult processEventTimerGeneralPurpose(EventTimerGeneralPurpose & event);

		protected:
			DevIOTimer m_timerHardwareHangUp;

		private:
			void timerHardwareHangUpCallback(const DevIOTimerEvent & event);
	};

	class ActionModemEscape;
	class ActionModemExecCmdList;

	class ActionSoftwareHangUp : public Action
	{
		public:
			virtual std::string traceName() const { return "SoftwareHangUp"; }
			virtual ActionResult start();

		protected:
			ActionResult subActionModemEscapeCompleted(ActionResult subActionResult, ActionModemEscape & subAction);
			ActionResult subActionHangUpCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction);
	};

} }

#endif // ActionModemDisconnect_h
