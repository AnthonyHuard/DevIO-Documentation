//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "Interface.h"
#include "DevIOCreateThread.h"

#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>

VOID interfaceMain(INT Argc,CHAR *Argv[])
{
	DevIO::ICSocket::Interface socketInterface;
	socketInterface.main(Argc,Argv);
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
	WSACleanup();
	_CrtDumpMemoryLeaks(); // Ne marche pas en VC6
}
