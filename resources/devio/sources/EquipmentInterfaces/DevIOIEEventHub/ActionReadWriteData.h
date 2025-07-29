//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _eventhubie_ActionReadWriteData_h_
#define _eventhubie_ActionReadWriteData_h_

#include "Action.h"

namespace DevIO { namespace EventHubIE
{

	class ActionReadWriteData : public Action
	{
		protected:
			ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void clean();
			void setAllDataState(USHORT usState);
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};

} }

#endif