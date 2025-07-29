//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                           www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251 4503 )
#endif

#include "Interface.h"
#include "DevIOCreateThread.h"

#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>

VOID interfaceMain(INT Argc,CHAR *Argv[])
{
	DevIO::LacbusIE::Interface lacbusInterface;
	lacbusInterface.main(Argc,Argv);
}

VOID main(INT Argc,CHAR *Argv[])
{
	_CrtSetDbgFlag ( _CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF ); // Ne marche pas en VC6
	__try
	{
		interfaceMain(Argc, Argv);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
	_CrtDumpMemoryLeaks(); // Ne marche pas en VC6
}
