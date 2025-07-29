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

#ifndef ActionSend_h
#define ActionSend_h

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICModem {

	class ActionSend : public Action
	{
		public:
			ActionSend(DevIOAutoRequest<DEVIO_SRV_SEND> sendRequest);
			~ActionSend();

			virtual std::string traceName() const { return "Send"; }
			virtual void clean();
			virtual ActionResult start();
			virtual ActionResult processEventWriteResult(EventWriteResult & event);
			virtual ActionResult processEventModemResponse(EventModemResponse & event);
			virtual ActionResult processEventModemData(EventModemData & event);
			virtual ActionResult processEventTimerGeneralPurpose(EventTimerGeneralPurpose & event);

		protected:
			void setStatus(e_DEVIO_Status status);

			DevIOAutoRequest<DEVIO_SRV_SEND> m_sendRequest;
			unsigned long m_writeId;

			DevIOTimer m_timerSend;

		private:
			void timerSendCallback(const DevIOTimerEvent & event);
	};

} }

#endif // ActionSend_h
