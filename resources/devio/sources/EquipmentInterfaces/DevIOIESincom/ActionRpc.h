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

#ifndef _sincom_ActionRpc_h_
#define _sincom_ActionRpc_h_

#include "Action.h"
#include "RpcResult.h"
#include <DevIoKitAutoRequest.h>
#include <DevIoKitError.h>
#include <DevIoKitTime.h>

namespace DevIO { namespace Sincom
{

	class ActionRpc : public Action
	{
		public:
			enum SincomResult { CallError, Timeout, Async, Canceled, SincomError, ResultOk };
			SincomResult callRequest(bool inc = false);

			class ErrorBadVersion : public ServNT::ErrorMessage<ErrorBadVersion> {};

			long orderNum() const { return m_orderNum; }

			void startTimer(unsigned long delay);
			void stopTimer();

		protected:
			ActionRpc(Equipment & equipment, bool synchronous = false);
			~ActionRpc();

			virtual void clean();
			virtual RpcResult doRequest(RPC_BINDING_HANDLE binding, const unsigned char *hostName, const unsigned char *machine, long orderNum) = 0;
			void timerTimeout(const DevIOTimerEvent & event);
			const char * resultCodeToText(long resultCode);
			DWORD requestProcessing(LPVOID unused);

			long m_orderNum;
			std::string m_requestText;
			bool m_synchronous;

			DevIOSharedPtr<DevIOTimer> m_timer;

			DevIO::kit::Thread m_requestThread;
	};

} }

#endif // _sincom_ActionRpc_h_
