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

#ifndef ActionModemResponseToken_h
#define ActionModemResponseToken_h

#include "ActionModemResponse.h"
#include "Modem.h"

namespace DevIO { namespace ICModem {

	class ActionModemResponseToken : public SubActionModemResponse
	{
		public:
			ActionModemResponseToken(std::string & receivedData);
			ActionModemResponseToken(std::string & receivedData, bool delaiExpired, unsigned long delai);

			virtual std::string traceName() const { return "ModemResponseToken"; }
			virtual ActionResult start();
			virtual ActionResult processEventReadResult(EventReadResult & event);
			virtual ActionResult processEventTimerModemResponse(EventTimerModemResponse & event);

			Modem::ResponseState responseState() const
				{ return m_responseState; }

		private:
			ActionResult parseData(std::string::const_iterator first, std::string::const_iterator last);
			ActionResult bestPartialMatch();

			std::string & m_receivedData;
			bool m_delaiExpired;
			unsigned long m_delai;
			Modem::ResponseState m_responseState;
	};

} }

#endif // ActionModemResponseToken_h
