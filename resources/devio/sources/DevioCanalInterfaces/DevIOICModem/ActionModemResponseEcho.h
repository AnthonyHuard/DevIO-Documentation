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

#ifndef ActionModemResponseEcho_h
#define ActionModemResponseEcho_h

#include "ActionModemResponse.h"
#include "Lexer.h"

namespace DevIO { namespace ICModem {

	class ActionModemResponseEcho : public SubActionModemResponse
	{
		public:
			ActionModemResponseEcho(std::string & receivedData, std::string & echoFilter, unsigned long & delai);

			virtual std::string traceName() const { return "ModemResponseEcho"; }
			virtual ActionResult start();
			virtual ActionResult processEventReadResult(EventReadResult & event);
			virtual ActionResult processEventRestartModemResponseEcho(EventRestartModemResponseEcho & event);
			virtual ActionResult processEventTimerModemResponse(EventTimerModemResponse & event);

			void startWaitingCommandResponse();
			void stopWaitingCommandResponse();

			bool delaiExpired() const
				{ return m_delaiExpired; }

		private:
			ActionResult parseData(std::string::const_iterator first, std::string::const_iterator last);

			std::string & m_receivedData;
			std::string & m_echoFilter;
			unsigned long & m_delai;
			SimpleLexer m_echoLexer;
			bool m_needRestart;
			bool m_delaiExpired;
	};

} }

#endif // ActionModemResponseEcho_h
