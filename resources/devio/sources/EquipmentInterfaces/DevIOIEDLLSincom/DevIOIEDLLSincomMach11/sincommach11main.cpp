#include "scmach.h"
#include "RpcResult.h"

extern "C"
{
DevIO::Sincom::RpcResult DEVIO_SINCOM_DLL sincom_t_data_m(
    /* [in] */ handle_t IDL_handle,
    /* [string][in] */ unsigned char *pszHost,
    /* [string][in] */ unsigned char *pszMachine,
    /* [in] */ long OrderNum,
    /* [in] */ long SFkt,
    /* [string][in] */ unsigned char *pszName1,
    /* [string][in] */ unsigned char *pszName2)
   {
   SAFSINCOM_TRY_RPC_CALL( T_DATA_M(IDL_handle, pszHost, pszMachine, OrderNum, SFkt, pszName1, pszName2) );
   }

DevIO::Sincom::RpcResult DEVIO_SINCOM_DLL sincom_t_var_m(
    /* [in] */ handle_t IDL_handle,
    /* [string][in] */ unsigned char *pszHost,
    /* [string][in] */ unsigned char *pszMachine,
    /* [in] */ long OrderNum,
    /* [in] */ long VarMode,
    /* [string][in] */ unsigned char *pszVarSet,
    /* [string][in] */ unsigned char *pszVarDescr)
   {
   SAFSINCOM_TRY_RPC_CALL( T_VAR_M(IDL_handle, pszHost, pszMachine, OrderNum, VarMode, pszVarSet, pszVarDescr) );
   }

DevIO::Sincom::RpcResult DEVIO_SINCOM_DLL sincom_r_data_m(
    /* [in] */ handle_t IDL_handle,
    /* [string][in] */ unsigned char *pszHost,
    /* [string][in] */ unsigned char *pszMachine,
    /* [in] */ long OrderNum,
    /* [in] */ long SFkt,
    /* [string][in] */ unsigned char *pszName1,
    /* [string][in] */ unsigned char *pszName2,
    /* [in] */ long Date,
    /* [in] */ long LastFile)
   {
   SAFSINCOM_TRY_RPC_CALL( R_DATA_M(IDL_handle, pszHost, pszMachine, OrderNum, SFkt, pszName1, pszName2, Date, LastFile) );
   }

DevIO::Sincom::RpcResult DEVIO_SINCOM_DLL sincom_r_var_m(
	/* [in] */ handle_t IDL_handle,
	/* [string][in] */ unsigned char *pszHost,
	/* [string][in] */ unsigned char *pszMachine,
	/* [in] */ long OrderNum,
	/* [in] */ long VarMode,
	/* [string][in] */ unsigned char *pszVarSet,
	/* [string][in] */ unsigned char *pszVarDescr,
	/* [string][in] */ unsigned char *pszVarData)
{
   SAFSINCOM_TRY_RPC_CALL( R_VAR_M(IDL_handle, pszHost, pszMachine, OrderNum, VarMode, pszVarSet, pszVarDescr, pszVarData) );
}

DevIO::Sincom::RpcResult DEVIO_SINCOM_DLL sincom_c_delete_m(
	/* [in] */ RPC_BINDING_HANDLE IDL_handle,
	/* [string][in] */ unsigned char *pszHost,
	/* [string][in] */ unsigned char *pszMachine,
	/* [in] */ long OrderNum,
	/* [in] */ long SFkt,
	/* [string][in] */ unsigned char *pszName1,
	/* [string][in] */ unsigned char *pszName2)
{
   SAFSINCOM_TRY_RPC_CALL( C_DELETE_M(IDL_handle, pszHost, pszMachine, OrderNum, SFkt, pszName1, pszName2) );
}

DevIO::Sincom::RpcResult DEVIO_SINCOM_DLL sincom_c_order_m(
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
	/* [in] */ long Parameter4)
{
	SAFSINCOM_TRY_RPC_CALL( C_ORDER_M(IDL_handle, pszHost, pszMachine, OrderNum, SFkt, pszName1, pszName2, pszName3, pszName4, Parameter1, Parameter2, Parameter3, Parameter4) );
}

DevIO::Sincom::RpcResult DEVIO_SINCOM_DLL sincom_t_report_m( 
    /* [in] */ handle_t IDL_handle,
    /* [string][in] */ unsigned char *pszHost,
    /* [string][in] */ unsigned char *pszMachine,
    /* [in] */ long OrderNum)
{
	SAFSINCOM_TRY_RPC_CALL( T_REPORT_M(IDL_handle, pszHost, pszMachine, OrderNum) );
}

}
