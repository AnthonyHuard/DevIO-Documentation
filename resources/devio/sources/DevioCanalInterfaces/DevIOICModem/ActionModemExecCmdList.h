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

#ifndef ActionModemExecCmdList_h
#define ActionModemExecCmdList_h

#include "ActionModemExecCmd.h"
#include "Modem.h"

namespace DevIO { namespace ICModem {

	class ActionModemExecCmdList : public Action
	{
		public:
			ActionModemExecCmdList(
				const std::string & commandsName,
				const Modem::Commands & commands,
				ActionModemExecCmd::ConnectErrorResponseMode connectErrorResponseMode = ActionModemExecCmd::IgnoreConnectErrorResponse
				);

			ActionModemExecCmdList(
				const std::string & commandsName,
				const Modem::Commands & commands,
				unsigned long delai,
				ActionModemExecCmd::ConnectErrorResponseMode connectErrorResponseMode = ActionModemExecCmd::IgnoreConnectErrorResponse
				);

			virtual std::string traceName() const;
			virtual ActionResult start();

			Modem::ResponseState lastResponseState() const
				{ return m_lastResponseState; }

		private:
			ActionResult sendCurrentCommand();
			ActionResult subActionModemExecCmdCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction);

			const std::string m_commandsName;
			Modem::Commands::const_iterator m_currentCommandIt;
			Modem::Commands::const_iterator m_lastCommandIt;
			unsigned long m_delai;
			ActionModemExecCmd::ConnectErrorResponseMode m_connectErrorResponseMode;
			Modem::ResponseState m_lastResponseState;
	};

} }

#endif // ActionModemExecCmdList_h
