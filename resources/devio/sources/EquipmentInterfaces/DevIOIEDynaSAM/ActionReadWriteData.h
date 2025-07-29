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

#ifndef _dynasam_ActionReadWriteData_h_
#define _dynasam_ActionReadWriteData_h_

#include "ActionData.h"

#include <DevIoKitAutoRequest.h>

#include <vector>

namespace DevIO { namespace DynaSAMIE
{

	class ActionReadWriteData : public ActionData
	{
	protected:
		ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		virtual void clean();

		void setAllDataState(USHORT usState);

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		int m_nbRetry;
	};

} }

#endif
