
#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "stdafx.h"
#include "Interface.h"

VOID interfaceMain(INT Argc,CHAR *Argv[])
{
	DevIO::PhabitatIE::Interface phabitatInterface;
	phabitatInterface.main(Argc,Argv);
}

void main(int argc, char* argv[])
{
	__try
	{
		interfaceMain(argc, argv);
		return;
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
