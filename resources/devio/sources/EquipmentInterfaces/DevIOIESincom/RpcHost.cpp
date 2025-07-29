//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251 4503 )
#endif

#include "schost.h"
#include "RpcHost.h"
#include "Interface.h"
#include "EventRpc.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace Sincom {

RpcHost RpcHost::host;


// class RpcHost
RpcHost::RpcHost()
:	m_initCount(0)
{
}

std::string RpcHost::rpcErrorText (RPC_STATUS status)
{
	std::string result;
	unsigned char buffer[1024];
	if ( DceErrorInqText(status, buffer ) == RPC_S_OK )
	{
		result = reinterpret_cast<char *>(buffer);
	}
	return result;
}

void RpcHost::initialize()
{
	++m_initCount;
	if (m_initCount > 1)
		return;

	try {
		m_rpcMachine10.reset( new RpcMachine );
		m_rpcMachine10->load( SoftwareVersion("1.0") );
		m_rpcMachine11.reset( new RpcMachine );
		m_rpcMachine11->load( SoftwareVersion("1.1") );
	}
	catch (ServNT::Error&)
	{
		throw;
	}
	catch (/* ExceptionContext & e */...)
	{
//		TLogger::logError() << FormatForLog(e);
		throw RpcError::create("");
	}

	RPC_STATUS status = RpcServerUseProtseqEp(  reinterpret_cast<unsigned char *>( "ncacn_ip_tcp" ),
												RPC_C_PROTSEQ_MAX_REQS_DEFAULT,
												reinterpret_cast<unsigned char *>( const_cast<char *>(Interface::global().hostPort().c_str()) ),
												0 );

	if ( status != RPC_S_OK )
	{
		throw RpcError::create( DevIO::kit::FormatedString("Erreur: RpcServerUseProtseqEp(%s)=%s, %s") % Interface::global().hostPort() % status % rpcErrorText(status) );
	}

	status = RpcServerRegisterIf( SINCOMHOST_v1_0_s_ifspec, NULL, NULL );

	if ( status != RPC_S_OK )
	{
		throw RpcError::create( DevIO::kit::FormatedString("Erreur: RpcServerRegisterIf(SINCOMHOST_v1_0_s_ifspec)=%s, %s") % status % rpcErrorText(status) );
	}
	m_rpcServerRegistered = true;

	m_listenThreadStarted = true;
	m_listenThread.start( this, &RpcHost::listenThread );
}

void RpcHost::uninitialize()
{
	if (m_initCount == 0)
		return;

	--m_initCount;
	if (m_initCount > 0)
		return;


	m_rpcMachine10->unload();
	m_rpcMachine10.reset();
	m_rpcMachine11->unload();
	m_rpcMachine11.reset();
}

DWORD RpcHost::listenThread(LPVOID unused)
{
//	TNoSleep noSleep; // required ???

	RPC_STATUS status = RpcServerListen( 1, RPC_C_LISTEN_MAX_CALLS_DEFAULT, 0 );
	if ( status != RPC_S_OK )
	{
	}

	return 0;
}

RpcMachine::Ptr RpcHost::getMachine(const SoftwareVersion &sincomVersion)
{
	return sincomVersion < SoftwareVersion("3") ? m_rpcMachine10 : m_rpcMachine11;
}

void RpcHost::reportReceived(const char *hostName, const char *machine, long orderNum, long type, long  number[10], long  time[10], char  flag[10])
{
	Interface::global().eventManager.pushEvent( new EventRpc(hostName, machine, orderNum, type, number, time, flag) );
}

void RpcHost::endOfUploadReceived(const char *hostName, const char *machine, long orderNum, const char *remoteFullFileName, const char *localFullFileName, long fileDate)
{
	Interface::global().eventManager.pushEvent( new EventRpc(hostName, machine, orderNum, remoteFullFileName, localFullFileName, fileDate) );
}

void RpcHost::endOfReadReceived(const char *hostName, const char *machine, long orderNum, long varMode, const char *varSet, const char *varDescription, const char *varData)
{
	Interface::global().eventManager.pushEvent( new EventRpc(hostName, machine, orderNum, varMode, varSet, varDescription, varData) );
}

void RpcHost::machineStatusReceived(const char *hostName, const char *machine, long orderNum, long machineStatus)
{
	Interface::global().eventManager.pushEvent( new EventRpc(hostName, machine, orderNum, machineStatus) );
}

} }
