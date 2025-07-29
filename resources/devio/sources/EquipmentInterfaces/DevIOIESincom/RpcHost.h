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

#ifndef _sincom_RpcHost_h_
#define _sincom_RpcHost_h_

#include "RpcMachine.h"
#include <DevIOKitThreads.h>
#include <DevIOKitError.h>

namespace DevIO { namespace Sincom {

	class RpcHost {
		public:
			void initialize ();
			void uninitialize ();
			RpcMachine::Ptr getMachine(const SoftwareVersion &sincomVersion);
			static std::string rpcErrorText(RPC_STATUS status);

			void reportReceived (const char *hostName, const char *machine, long orderNum, long type, long  number[10], long  time[10], char  flag[10]);
			void endOfUploadReceived (const char *hostName, const char *machine, long orderNum, const char *remoteFullFileName, const char *localFullFileName, long fileDate);
			void endOfReadReceived (const char *hostName, const char *machine, long orderNum, long varMode, const char *varSet, const char *varDescription, const char *varData);
			void machineStatusReceived (const char *hostName, const char *machine, long orderNum, long machineStatus);

			class RpcError : public ServNT::ErrorMessage<RpcError> {};

			static RpcHost host;
		private:
			RpcHost();
			DWORD listenThread(LPVOID unused);

			RpcMachine::Ptr m_rpcMachine10;
			RpcMachine::Ptr m_rpcMachine11;

			unsigned int m_initCount;
			volatile bool m_listenThreadStarted;
			volatile DevIO::kit::Thread m_listenThread;
			bool m_rpcServerRegistered;


			// Singleton - no copy
			RpcHost(const RpcHost& host);
			RpcHost & operator=(const RpcHost& host);
	};

} }

#endif _sincom_RpcHost_h_
