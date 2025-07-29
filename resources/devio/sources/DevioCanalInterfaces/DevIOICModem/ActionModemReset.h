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

#ifndef ActionModemReset_h
#define ActionModemReset_h

#include "Action.h"

namespace DevIO { namespace ICModem {

	class ActionModemExecCmd;
	class ActionModemDisconnect;
	class ActionModemExecCmdList;

	class ActionModemReset : public Action
	{
		public:
			virtual std::string traceName() const { return "ModemReset"; }
			virtual ActionResult start();

		private:
			ActionResult subActionResetCommandCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction);
			ActionResult subActionModemDisconnectCompleted(ActionResult subActionResult, ActionModemDisconnect & subAction);
			ActionResult subActionInitCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction);
			ActionResult subActionCallerIDCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction);
			ActionResult sendInitIsdn();
			ActionResult subActionInitIsdnCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction);
			ActionResult sendInitGsm();
			ActionResult subActionInitGsmCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction);
			ActionResult sendInitSms();
			ActionResult subActionInitSmsCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction);
			ActionResult sendChannelParameter();
			ActionResult subActionChannelParameterCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction);
	};

} }

#endif // ActionModemReset_h
