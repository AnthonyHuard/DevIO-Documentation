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

#ifndef ActionModemResponseParser_h
#define ActionModemResponseParser_h

#include "ActionModemResponse.h"
#include "Modem.h"
#include "EventModemResponse.h"

namespace DevIO { namespace ICModem {

	class ActionModemResponseEcho;
	class ActionModemResponseToken;
	class ActionModemResponseLine;
	class ActionModemResponseData;

	class ActionModemResponseParser : public ActionModemResponse
	{
		public:
			ActionModemResponseParser();

			virtual std::string traceName() const { return "ModemResponseParser"; }
			virtual void clean();
			virtual ActionResult start();

			void startWaitingCommandResponse(const std::string & command, unsigned long delai);
			void stopWaitingCommandResponse();

		private:
			ActionResult waitForNewResponse();
			ActionResult subActionEchoCompleted(ActionResult subActionResult, ActionModemResponseEcho & subAction);
			ActionResult subActionFirstTokenCompleted(ActionResult subActionResult, ActionModemResponseToken & subAction);
			ActionResult subActionFirstLineCompleted(ActionResult subActionResult, ActionModemResponseLine & subAction);
			ActionResult subActionSmsListItemCompleted(ActionResult subActionResult, ActionModemResponseLine & subAction);
			ActionResult subActionSmsListTokenCompleted(ActionResult subActionResult, ActionModemResponseToken & subAction);
			ActionResult subActionDataCompleted(ActionResult subActionResult, ActionModemResponseData & subAction);

			ActionModemResponseEcho * m_subActionEcho;
			ActionModemResponseData * m_subActionData;

			std::string m_receivedData;
			std::string m_echoFilter;
			unsigned long m_delai;
			Modem::ResponseState m_responseState;
			EventModemResponse::Lines m_lines;
	};

} }

#endif // ActionModemResponseParser_h
