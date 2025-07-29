//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _carelie_ActionReadWritePlannings_h_
#define _carelie_ActionReadWritePlannings_h_

#include "Action.h"

namespace DevIO { namespace CarelIE
{
	class ActionReadWritePlannings : public Action
	{
		protected:
			ActionReadWritePlannings(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

			virtual void clean();

			void setState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_FILE> m_fileRequest;
	};
	

} }

#endif