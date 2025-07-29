// DevIOIESigFox.cpp : définit le point d'entrée pour l'application console.
//
#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "Interface.h"
#include "DevIOCreateThread.h"

VOID interfaceMain(INT Argc,CHAR *Argv[])
{
	DevIO::IEOpenProtocol::Interface OpenProtInterface;
	OpenProtInterface.main(Argc,Argv);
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

