#ifndef SINCOMRPCMACH_HPP
#define SINCOMRPCMACH_HPP

#include <windows.h>
#include "RpcResult.h"
#include "SoftwareVersion.h"
#include <DevIOKitMemory.h>

namespace DevIO { namespace Sincom
{
	class RpcMachine
	{
		public:
			typedef DevIOSharedPtr<RpcMachine> Ptr;

			RpcMachine();
			~RpcMachine();
			void load(const SoftwareVersion & aVersion);
			void unload();

			SoftwareVersion version;

			typedef RpcResult (* Fct_t_data_m)(
				/* [in] */ handle_t IDL_handle,
				/* [string][in] */ unsigned char *pszHost,
				/* [string][in] */ unsigned char *pszMachine,
				/* [in] */ long OrderNum,
				/* [in] */ long SFkt,
				/* [string][in] */ unsigned char *pszName1,
				/* [string][in] */ unsigned char *pszName2);
			Fct_t_data_m t_data_m;

			typedef RpcResult (* Fct_t_var_m)(
				/* [in] */ handle_t IDL_handle,
				/* [string][in] */ unsigned char *pszHost,
				/* [string][in] */ unsigned char *pszMachine,
				/* [in] */ long OrderNum,
				/* [in] */ long VarMode,
				/* [string][in] */ unsigned char *pszVarSet,
				/* [string][in] */ unsigned char *pszVarDescr);
			Fct_t_var_m t_var_m;

			typedef RpcResult (* Fct_r_data_m)(
				/* [in] */ handle_t IDL_handle,
				/* [string][in] */ unsigned char *pszHost,
				/* [string][in] */ unsigned char *pszMachine,
				/* [in] */ long OrderNum,
				/* [in] */ long SFkt,
				/* [string][in] */ unsigned char *pszName1,
				/* [string][in] */ unsigned char *pszName2,
				/* [in] */ long Date,
				/* [in] */ long LastFile);
			Fct_r_data_m r_data_m;

			typedef RpcResult (* Fct_r_var_m)(
				/* [in] */ handle_t IDL_handle,
				/* [string][in] */ unsigned char *pszHost,
				/* [string][in] */ unsigned char *pszMachine,
				/* [in] */ long OrderNum,
				/* [in] */ long VarMode,
				/* [string][in] */ unsigned char *pszVarSet,
				/* [string][in] */ unsigned char *pszVarDescr,
				/* [string][in] */ unsigned char *pszVarData);
			Fct_r_var_m r_var_m;

			typedef RpcResult (* Fct_c_delete_m)(
				/* [in] */ RPC_BINDING_HANDLE IDL_handle,
				/* [string][in] */ unsigned char *pszHost,
				/* [string][in] */ unsigned char *pszMachine,
				/* [in] */ long OrderNum,
				/* [in] */ long SFkt,
				/* [string][in] */ unsigned char *pszName1,
				/* [string][in] */ unsigned char *pszName2);
			Fct_c_delete_m c_delete_m;

			typedef RpcResult (* Fct_c_order_m)(
				/* [in] */ handle_t IDL_handle,
				/* [string][in] */ unsigned char *pszHost,
				/* [string][in] */ unsigned char *pszMachine,
				/* [in] */ long OrderNum,
				/* [in] */ long SFkt,
				/* [string][in] */ unsigned char *pszName1,
				/* [string][in] */ unsigned char *pszName2,
				/* [string][in] */ unsigned char *pszName3,
				/* [string][in] */ unsigned char *pszName4,
				/* [in] */ long Parameter1,
				/* [in] */ long Parameter2,
				/* [in] */ long Parameter3,
				/* [in] */ long Parameter4);
			Fct_c_order_m c_order_m;

			typedef RpcResult (* Fct_t_report_m)( 
				/* [in] */ handle_t IDL_handle,
				/* [string][in] */ unsigned char *pszHost,
				/* [string][in] */ unsigned char *pszMachine,
				/* [in] */ long OrderNum);
			Fct_t_report_m t_report_m;

		private:
			HMODULE _rpcMachineLib;
	};

} }

#endif // SINCOMRPCMACH_HPP
