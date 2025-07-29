//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _hs_technik_ActionReadWriteData_h_
#define _hs_technik_ActionReadWriteData_h_

#include "ActionHSTechnik.h"

#include <DevIoKitAutoRequest.h>

#include <vector>

namespace DevIO { namespace HSTechnikIE
{

	class ActionReadWriteData : public ActionHSTechnik
	{
		protected:
			ActionReadWriteData(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void clean();

			void setAllDataState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
			int m_nbRetry;
	};

} }

#endif
