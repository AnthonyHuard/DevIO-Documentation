//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2008					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "BACnetPortForward/PortForward.h"
#include <DevIOCreateThread.h>
#include <ServError.h>
#include <iostream>

static DevIO::BACnetPortForward::PortForward * pPortForward = 0;

void mainServiceThread(int &argc, char **argv)
{
	pPortForward->mainServiceThread(argc, argv);
}

void signalMainServiceThread(NtService::SignalReason signalReason)
{
	pPortForward->signalMainServiceThread(signalReason);
}

void serviceMain(int argc, char *argv[])
{
	try
	{
		DevIO::BACnetPortForward::PortForward portForward;
		pPortForward = &portForward;

		NtServiceRef ntService = makeNtService(
			argc,
			argv,
			NtService::NoPause,
			mainServiceThread,
			signalMainServiceThread,
			"DevIOBACnetPortForward" );

		ntService->start();
	}
	catch (ServNT::Error & e)
	{
		std::cerr << e;
	}
}

void main(int argc, char *argv[])
{
	__try
	{
		serviceMain(argc, argv);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
