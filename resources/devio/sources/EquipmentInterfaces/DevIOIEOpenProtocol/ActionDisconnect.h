//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IEOpPr_ActionDisconnect_h_
#define _IEOpPr_ActionDisconnect_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>

namespace DevIO { namespace IEOpenProtocol
{
	class ActionReadOneData;

	class ActionDisconnect : public Action
	{
		public:
			ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			Result subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData& subAction);
			void endConnection();

		private:
			DEVIO_SRV_OBJECT m_object;
	};

} }

#endif
