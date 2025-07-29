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

#ifndef ActionConnection_h
#define ActionConnection_h

#include "Action.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICModem {

	class ActionModemReset;
	class ActionModemExecCmd;

	class ActionConnection : public Action
	{
		public:
			ActionConnection(DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest);

			virtual std::string traceName() const { return "Connection"; }
			virtual void clean();
			virtual ActionResult start();

		protected:
			ActionResult subActionModemResetCompleted(ActionResult subActionResult, ActionModemReset & subAction);
			ActionResult connect();
			ActionResult subActionModemDialCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction);
			ActionResult fail();
			void setStatus(e_DEVIO_Status status);

			DevIOAutoRequest<DEVIO_SRV_CNX> m_connectionRequest;
	};

} }

#endif // ActionConnection_h
