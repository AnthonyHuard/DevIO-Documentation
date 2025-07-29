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

#ifndef ActionModemCheckSms_h
#define ActionModemCheckSms_h

#include "Action.h"
#include "EventModemResponse.h"
#include "DevIoKitError.h"

namespace DevIO { namespace ICModem {

	class ActionModemExecCmd;

	class ActionModemCheckSms : public Action
	{
		public:
			class BadSmsItemInfoError : public ServNT::ErrorMessage<BadSmsItemInfoError> {};
			class NoSmsItemDataError : public ServNT::ErrorMessage<NoSmsItemDataError> {};
			class ErrorStatus : public DevIO::kit::ErrorStatus<ErrorStatus> {};

			ActionModemCheckSms();

			virtual std::string traceName() const { return "ModemCheckSms"; }
			virtual ActionResult start();

		private:
			enum RetryMode { DontRetry, RetryLater, RetryAfterModemReset };

			ActionResult subActionGetSmsListCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction);
			ActionResult handleCurrentSms();
			void decodeCurrentSms();
			ActionResult deleteCurrentSms();
			ActionResult subActionDelSmsCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction);
			ActionResult handleNextSms();
			ActionResult handleCheckSmsCompletion() const;
			ActionResult handleCheckSmsError(RetryMode retryMode) const;
			static std::string smsIndex(const std::string & smsItemInfo);

			EventModemResponse::Lines m_responseLines;
			EventModemResponse::Lines::const_iterator m_currentLineIt;
			bool m_atLeastOneItemFail;
	};

} }

#endif // ActionIdle_h
