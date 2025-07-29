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

#ifndef ActionDisconnection_h
#define ActionDisconnection_h

#include "Action.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICModem {

	class ActionModemDisconnect;

	class ActionDisconnection : public Action
	{
		public:
			ActionDisconnection(DevIOAutoRequest<DEVIO_SRV_DCNX> disconnectionRequest);

			virtual std::string traceName() const { return "Disconnection"; }
			virtual void clean();
			virtual ActionResult start();

		protected:
			ActionResult subActionModemDisconnectCompleted(ActionResult subActionResult, ActionModemDisconnect & subAction);
			void setStatus(e_DEVIO_Status status);

			DevIOAutoRequest<DEVIO_SRV_DCNX> m_disconnectionRequest;
	};

	class ActionDisconnectOnTimeout : public Action
	{
		public:
			virtual std::string traceName() const { return "DisconnectOnTimeout"; }
			virtual ActionResult start();

		protected:
			ActionResult subActionModemDisconnectCompleted(ActionResult subActionResult, ActionModemDisconnect & subAction);
	};

} }

#endif // ActionDisconnection_h
