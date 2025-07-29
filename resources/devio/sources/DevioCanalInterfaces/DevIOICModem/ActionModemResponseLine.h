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

#ifndef ActionModemResponseLine_h
#define ActionModemResponseLine_h

#include "ActionModemResponse.h"

namespace DevIO { namespace ICModem {

	class ActionModemResponseLine : public SubActionModemResponse
	{
		public:
			ActionModemResponseLine(std::string & receivedData);

			virtual std::string traceName() const { return "ModemResponseLine"; }
			virtual ActionResult start();
			virtual ActionResult processEventReadResult(EventReadResult & event);
			virtual ActionResult processEventTimerModemResponse(EventTimerModemResponse & event);

			const std::string & line() const
				{ return m_line; }

		private:
			ActionResult parseData(std::string::const_iterator first, std::string::const_iterator last);

			std::string & m_receivedData;
			std::string m_line;
	};

} }

#endif // ActionModemResponseLine_h
