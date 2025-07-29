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

#ifndef ActionModemExecCmd_h
#define ActionModemExecCmd_h

#include "Action.h"
#include "Modem.h"
#include "EventModemResponse.h"

namespace DevIO { namespace ICModem {

	class ActionModemExecCmd : public Action
	{
		public:
			enum ConnectErrorResponseMode { IgnoreConnectErrorResponse, HandleConnectErrorResponse };

			ActionModemExecCmd(const std::string & commandName, const std::string & command, ConnectErrorResponseMode connectErrorResponseMode = IgnoreConnectErrorResponse);
			ActionModemExecCmd(const std::string & commandName, const std::string & command, unsigned long delai, ConnectErrorResponseMode connectErrorResponseMode = IgnoreConnectErrorResponse);

			virtual std::string traceName() const;
			virtual void clean();
			virtual ActionResult start();
			virtual ActionResult processEventModemResponse(EventModemResponse & event);

			Modem::ResponseState responseState() const
				{ return m_responseState; }

			const EventModemResponse::Lines & responseLines() const
				{ return m_responseLines; }

		protected:
			ActionResult complete(EventModemResponse & event);
			ActionResult fail();

			const std::string m_commandName;
			const std::string m_command;
			unsigned long m_delai;
			ConnectErrorResponseMode m_connectErrorResponseMode;
			Modem::ResponseState m_responseState;
			EventModemResponse::Lines m_responseLines;
	};

} }

#endif // ActionModemExecCmd_h
