//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "IESintonyInterface.h"
#include "DevIOCreateThread.h"


VOID interfaceMain(INT Argc,CHAR *Argv[])
{
	IESintonyInterface sintonyInterface;
	sintonyInterface.main(Argc,Argv);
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
