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

#ifndef ActionModemResponseData_h
#define ActionModemResponseData_h

#include "ActionModemResponse.h"

namespace DevIO { namespace ICModem {

	class ActionModemResponseData : public SubActionModemResponse
	{
		public:
			ActionModemResponseData(std::string & receivedData, unsigned long & delai);

			virtual std::string traceName() const { return "ModemResponseData"; }
			virtual ActionResult start();
			virtual ActionResult processEventReadResult(EventReadResult & event);
			virtual ActionResult processEventTimerModemResponse(EventTimerModemResponse & event);

			void startWaitingCommandResponse();
			void stopWaitingCommandResponse();

		private:
			std::string & m_receivedData;
			unsigned long & m_delai;
	};

} }

#endif // ActionModemResponseData_h
