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

#ifndef _sincom_ActionConnect_h_
#define _sincom_ActionConnect_h_

#include "ActionRpc.h"
#include <DevIoKitAutoRequest.h>


namespace DevIO { namespace Sincom
{
	class ActionConnect : public ActionRpc
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & event);
			virtual Result processEvent(const EventReadWriteData & event);
			virtual Result processEvent(const EventRpc & event);
			virtual Result processEvent(const EventRpcComplete & event);

			virtual RpcResult doRequest(RPC_BINDING_HANDLE binding, const unsigned char *hostName, const unsigned char *machine, long orderNum);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			bool m_waitingEndConnect;
			bool m_alarmsRequested;
	};

} }

#endif // _sincom_ActionConnect_h_
