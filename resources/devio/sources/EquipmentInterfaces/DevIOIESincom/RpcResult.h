#ifndef SINCOMRPCRESULT_HPP
#define SINCOMRPCRESULT_HPP

#ifdef WIN32
    #if !defined(_DEVIO_SINCOM_DLL_)
		#define 	DEVIO_SINCOM_DLL  _declspec(dllimport) 
    #else
		#define 	DEVIO_SINCOM_DLL  _declspec(dllexport) 
    #endif
#else
	#define 		DEVIO_SINCOM_DLL
#endif

namespace DevIO { namespace Sincom
{
struct RpcResult
{
	bool rpcException;
	unsigned long rpcExceptionCode;
	long resultCode;
};

#define SAFSINCOM_TRY_RPC_CALL( rpcCall ) \
	DevIO::Sincom::RpcResult rpcResult; \
	RpcTryExcept \
		{ \
		rpcResult.resultCode = rpcCall; \
		rpcResult.rpcException = false; \
		} \
	RpcExcept(1) \
		{ \
		rpcResult.rpcExceptionCode = RpcExceptionCode(); \
		rpcResult.rpcException = true; \
		} \
	RpcEndExcept; \
	return rpcResult;

} }

#endif
