//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _amdp_ActionIncomingCall_h_
#define _amdp_ActionIncomingCall_h_

#include "Action.h"

namespace DevIO { namespace AMDPIE
{
	class ActionReadOneData;

	class ActionIncomingCall : public Action
	{
		public:
			ActionIncomingCall(Equipment & equipment);

		protected:

			enum { SerialNumber, NumberOfObjects };

			virtual std::string traceName() const;
			virtual Result start();
			

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

	};

} }

#endif
