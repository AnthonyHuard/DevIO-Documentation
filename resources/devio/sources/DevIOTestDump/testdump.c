#include <devio.h>
#include <deviokit.h>
#include "DevIOCreateThread.h"

int main( int argc, char *argv[])
{
	__try
	{
		*(char*)0 = 0;

		DevIOStart(0,0,0);
		DevIOScreenMsgLog(0,0,0);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
