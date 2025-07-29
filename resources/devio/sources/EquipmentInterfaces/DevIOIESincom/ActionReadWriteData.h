//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sincom_ActionReadWriteData_h_
#define _sincom_ActionReadWriteData_h_

#include "ActionRpc.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace Sincom
{

	class ActionReadWriteData : public ActionRpc
	{
		protected:
			ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			virtual void clean();
			virtual Result processEvent(const EventTimerEquipment & event);

			bool setup();
			void setAllDataState(USHORT usState);

			void reportDisconnect();

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};

} }

#endif // _sincom_ActionReadWriteData_h_
