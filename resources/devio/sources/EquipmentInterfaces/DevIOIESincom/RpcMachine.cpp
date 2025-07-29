
#pragma warning( disable : 4251 4786 4275 )

#include "RpcMachine.h"
#include "RpcHost.h"
#include "Interface.h"
#include <boost/format.hpp>
#include <sstream>

namespace DevIO { namespace Sincom
{

template <typename FunctionType> FunctionType RpcMachine_initFunction(const char * functionName, const SoftwareVersion & functionVersion, HMODULE rpcMachineLib, const SoftwareVersion & rpcMachineLibVersion)
{
	if ( rpcMachineLibVersion >= functionVersion )
	{
		FARPROC function;

		if ( (function = GetProcAddress(rpcMachineLib, functionName) ) == 0 )
		{
//			throw EXCEPTION_CONTEXT(ERROR_MESSAGE( (boost::format(
//			Ch_("Erreur de chargement de la librairie %1$s.\n"
//			"%2$s\n"
//			"fonction \"%3$s\" introuvable"))
//			% rpcMachineLib->nom() % rpcMachineLib->errorString() % functionName ).str().c_str() ));
		}

		return reinterpret_cast<FunctionType>(function);
	}
	else
	{
		return 0;
	}
}

RpcMachine::RpcMachine()
   : t_data_m(0)
   , t_var_m(0)
   , r_data_m(0)
   , r_var_m(0)
   , c_delete_m(0)
   , c_order_m(0)
   , _rpcMachineLib(0)
{
}

RpcMachine::~RpcMachine()
{
   unload();
}

void RpcMachine::load(const SoftwareVersion & aVersion)
{
	unload();
	version = aVersion;

	std::ostringstream rpcMachineLibName;
	rpcMachineLibName << Interface::global().binPath() << "DevIOIEDLLSincomMach" << version.tokens()[0] << version.tokens()[1] << ".dll";

	typedef BOOL (*CheckFileSecurity) ( PSZ pszSourceFile );
	CheckFileSecurity checkFileSecurity = (CheckFileSecurity)GetProcAddress( GetModuleHandle( "devioapi.dll" ), "DevIOCheckFileSecurity" );

	if (!checkFileSecurity((PSZ)rpcMachineLibName.str().c_str()))
	{
		throw RpcHost::RpcError::create( (boost::format(": SINCOM library <%s> not signed or invalid certificate !! ") % rpcMachineLibName.str().c_str() ).str().c_str() );
	}

	_rpcMachineLib = LoadLibrary(rpcMachineLibName.str().c_str());
	if ( _rpcMachineLib == 0 )
	{
		throw RpcHost::RpcError::create( (boost::format(": SINCOM library <%s> not loaded !! ") % rpcMachineLibName.str().c_str() ).str().c_str() );
	}

	SoftwareVersion v10("1.0");
	SoftwareVersion v11("1.1");
	t_data_m    = RpcMachine_initFunction<Fct_t_data_m>  ("sincom_t_data_m",  v10, _rpcMachineLib, version);
	t_var_m     = RpcMachine_initFunction<Fct_t_var_m>	 ("sincom_t_var_m",   v10, _rpcMachineLib, version);
	r_data_m    = RpcMachine_initFunction<Fct_r_data_m>  ("sincom_r_data_m",  v10, _rpcMachineLib, version);
	r_var_m     = RpcMachine_initFunction<Fct_r_var_m>	 ("sincom_r_var_m",   v10, _rpcMachineLib, version);
	c_delete_m  = RpcMachine_initFunction<Fct_c_delete_m>("sincom_c_delete_m",v10, _rpcMachineLib, version);
	c_order_m   = RpcMachine_initFunction<Fct_c_order_m> ("sincom_c_order_m", v11, _rpcMachineLib, version);
	t_report_m  = RpcMachine_initFunction<Fct_t_report_m>("sincom_t_report_m",v11, _rpcMachineLib, version);
}

void RpcMachine::unload()
{
	version = SoftwareVersion();
	t_data_m = 0;
	t_var_m = 0;
	r_data_m = 0;
	r_var_m = 0;
	c_delete_m = 0;
	c_order_m = 0;
	if ( _rpcMachineLib )
		FreeLibrary(_rpcMachineLib);
	_rpcMachineLib = 0;
}

} }
