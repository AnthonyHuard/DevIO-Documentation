//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "Interface.h"
#include "DevIOCreateThread.h"

VOID interfaceMain(INT Argc,CHAR *Argv[])
{
	DevIO::IESQL::Interface SQLInterface;
	SQLInterface.main(Argc,Argv);
}

VOID main(INT Argc,CHAR *Argv[])
{	
	__try
	{
		interfaceMain(Argc, Argv);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}	
}
