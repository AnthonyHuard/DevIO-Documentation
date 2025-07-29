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

#ifndef ActionExtendSession_h
#define ActionExtendSession_h

#include "Action.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICModem {

	

	class ActionExtendSession : public Action
	{
		public:
			ActionExtendSession(DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> extendedSessionRequest);

			virtual std::string traceName() const { return "ExtendSession"; }
			virtual ActionResult start();

		protected:
			DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> m_extendedSessionRequest;
	};

} }

#endif // ActionExtendSession_h