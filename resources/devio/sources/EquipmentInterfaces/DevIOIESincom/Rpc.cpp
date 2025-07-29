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

#include "RpcHost.h"
#include "schost.h"

#include <DevIOKitTrace.h>

long R_MACHINE_H( 
    /* [in] */ handle_t IDL_handle,
    /* [string][in] */ unsigned char *pszHost,
    /* [string][in] */ unsigned char *pszMachine,
    /* [in] */ long OrderNum,
    /* [in] */ long MachineMode,
    /* [in] */ long MachineStatus,
    /* [string][in] */ unsigned char *pszNCProgram,
    /* [in] */ long ClampCubeSide,
    /* [in] */ long DockPos[ 3 ],
    /* [in] */ long DockPosStatus[ 3 ],
    /* [in] */ unsigned char pszWPC[ 3 ][ 6 ],
    /* [in] */ long WPCStatus[ 3 ],
    /* [in] */ long ResInt1,
    /* [in] */ long ResInt2,
    /* [string][in] */ unsigned char *pszResByte)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\nReceiving R_MACHINE_H(host=%s, machine=%s, orderNum=%s)") % pszHost
		 % pszMachine
		 % OrderNum;

	DevIO::Sincom::RpcHost::host.machineStatusReceived(	reinterpret_cast<char *>(pszHost),
						reinterpret_cast<char *>(pszMachine),
						OrderNum,
						MachineStatus );
	return 0;
}

long R_TPS_H( 
	/* [in] */ handle_t IDL_handle,
	/* [string][in] */ unsigned char *pszHost,
	/* [string][in] */ unsigned char *pszMachine,
	/* [in] */ long OrderNum,
	/* [in] */ long MachineMode,
	/* [in] */ long MachineStatus,
	/* [in] */ long TpOStatus,
	/* [in] */ long DockPos[ 2 ],
	/* [in] */ long DockPosStatus[ 2 ],
	/* [in] */ unsigned char pszWPC[ 2 ][ 6 ],
	/* [in] */ long ResInt1,
	/* [in] */ long ResInt2,
	/* [string][in] */ unsigned char *pszResByte)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nReceiving R_TPS_H - ignored" );

   return 0;
}

long R_REPORT_H( 
    /* [in] */ handle_t IDL_handle,
    /* [string][in] */ unsigned char *pszHost,
    /* [string][in] */ unsigned char *pszMachine,
    /* [in] */ long OrderNum,
    /* [in] */ long Type,
    /* [in] */ long Number[ 10 ],
    /* [in] */ long Time[ 10 ],
    /* [in] */ unsigned char Flag[ 10 ],
    /* [in] */ long ResInt1,
    /* [in] */ long ResInt2,
    /* [string][in] */ unsigned char *pszResByte)
{
	if ( Type != 1 )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\nReceiving R_REPORT_H(host=%s, machine=%s, orderNum=%s, type=%s, number[0]=%s)") % pszHost
			 % pszMachine
			 % OrderNum
			 % Type
			 % Number[0];
	}
	else
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\nReceiving R_REPORT_H(host=%s, machine=%s, orderNum=%s, type=%s)") % pszHost
			 % pszMachine
			 % OrderNum
			 % Type;
		for ( size_t i = 0; i < 10; ++i )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\n                     %s - number=%s, time=%s, flag=%s") % i % Number[i] % Time[i] % Flag[i];
		}
	}
	DevIO::Sincom::RpcHost::host.reportReceived(   reinterpret_cast<char *>(pszHost),
					  reinterpret_cast<char *>(pszMachine),
					  OrderNum,
					  Type,
					  Number,
					  Time,
					  reinterpret_cast<char *>(Flag) );
	return 0;
}

long R_MESSAGE_H( 
	/* [in] */ handle_t IDL_handle,
	/* [string][in] */ unsigned char *pszHost,
	/* [string][in] */ unsigned char *pszMachine,
	/* [in] */ long OrderNum,
	/* [string][in] */ unsigned char *pszMessage,
	/* [in] */ long ResInt1,
	/* [in] */ long ResInt2,
	/* [string][in] */ unsigned char *pszResByte)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nReceiving R_MESSAGE_H - ignored" );

	return 0;
}

long T_DATA_H( 
	/* [in] */ handle_t IDL_handle,
	/* [string][in] */ unsigned char *pszHost,
	/* [string][in] */ unsigned char *pszMachine,
	/* [in] */ long OrderNum,
	/* [in] */ long SFc,
	/* [string][in] */ unsigned char *pszName1,
	/* [string][in] */ unsigned char *pszName2)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nReceiving T_DATA_H - ignored" );

	return 0;
}

long R_DATA_H( 
	/* [in] */ handle_t IDL_handle,
	/* [string][in] */ unsigned char *pszHost,
	/* [string][in] */ unsigned char *pszMachine,
	/* [in] */ long OrderNum,
	/* [in] */ long SFc,
	/* [string][in] */ unsigned char *pszName1,
	/* [string][in] */ unsigned char *pszName2,
	/* [in] */ long Date,
	/* [in] */ long LastFile)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\nReceiving R_DATA_H(host=%s, machine=%s, orderNum=%s, sfc=%s, name1=%s, name2=%s, date=%s, lastFile=%s)" ) % pszHost
						 % pszMachine
						 % OrderNum
						 % SFc
						 % pszName1
						 % pszName2
						 % Date
						 % LastFile;

	DevIO::Sincom::RpcHost::host.endOfUploadReceived( reinterpret_cast<char *>(pszHost),
					     reinterpret_cast<char *>(pszMachine),
					     OrderNum,
					     reinterpret_cast<char *>(pszName1),
					     reinterpret_cast<char *>(pszName2),
					     Date );
	return 0;
}

long T_VAR_H( 
	/* [in] */ handle_t IDL_handle,
	/* [string][in] */ unsigned char *pszHost,
	/* [string][in] */ unsigned char *pszMachine,
	/* [in] */ long OrderNum,
	/* [in] */ long VarMode,
	/* [string][in] */ unsigned char *pszVarSet,
	/* [string][in] */ unsigned char *pszVarDescr)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nReceiving T_VAR_H - ignored" );

	return 0;
}

long R_VAR_H( 
	/* [in] */ handle_t IDL_handle,
	/* [string][in] */ unsigned char *pszHost,
	/* [string][in] */ unsigned char *pszMachine,
	/* [in] */ long OrderNum,
	/* [in] */ long VarMode,
	/* [string][in] */ unsigned char *pszVarSet,
	/* [string][in] */ unsigned char *pszVarDescr,
	/* [string][in] */ unsigned char *pszVarData)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\nReceiving R_VAR_H(host=%s, machine=%s, orderNum=%s, varMode=%s, varSet=%s, varDescr=%s, varData=%s)") % pszHost
		     % pszMachine
		     % OrderNum
		     % VarMode
		     % pszVarSet
		     % pszVarDescr
		     % pszVarData;

	DevIO::Sincom::RpcHost::host.endOfReadReceived(   reinterpret_cast<char *>(pszHost),
					     reinterpret_cast<char *>(pszMachine),
					     OrderNum,
					     VarMode,
					     reinterpret_cast<char *>(pszVarSet),
					     reinterpret_cast<char *>(pszVarDescr),
					     reinterpret_cast<char *>(pszVarData) );
	return 0;
}

long R_DDEDATA_H( 
	/* [in] */ handle_t IDL_handle,
	/* [string][in] */ unsigned char *pszHost,
	/* [string][in] */ unsigned char *pszMachine,
	/* [in] */ long OrderNum,
	/* [string][in] */ unsigned char *pszData)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nReceiving R_DDEDATA_H - ignored" );

	return 0;
}

void Shutdown_H( 
	/* [in] */ handle_t IDL_handle)
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nReceiving Shutdown_H - ignored" );
}
