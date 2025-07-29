
#ifdef _MSC_VER
#pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "stdafx.h"
#include "Interface.h"


VOID interfaceMain(INT Argc, CHAR *Argv[])
{
	DevIO::OPCUAClientIE::Interface opcuaclientInterface;
	opcuaclientInterface.main(Argc, Argv);
}

void main(int argc, char* argv[])
{
	//DevIOSetDataBasePath("D:\\");
	//DevIOScreenMsgLog(true, (PSZ)"", DEVIO_DEFAULT_LOG_SIZE);

	__try
	{
		interfaceMain(argc, argv);
		return;
	}
	__except (DevIOCreateMiniDumpAndContinue(GetExceptionInformation()))
	{
	}

}