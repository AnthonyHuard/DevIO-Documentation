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

#ifndef _sincom_ActionDeleteFile_h_
#define _sincom_ActionDeleteFile_h_

#include "ActionReadWriteFile.h"

namespace DevIO { namespace Sincom
{

	class ActionDeleteFile : public ActionReadWriteFile
	{
		public:
			ActionDeleteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventRpcComplete & event);

			virtual RpcResult doRequest(RPC_BINDING_HANDLE binding, const unsigned char *hostName, const unsigned char *machine, long orderNum);

	};

} }

#endif // _sincom_ActionDeleteFile_h_
