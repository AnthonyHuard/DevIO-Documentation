#include <windows.h>
#include <DevIO.h>


#include <cstdio>

int main()
{
	_DEVIO_VERSION DevIOVersion;
	DevIOGetVersion(&DevIOVersion);

	printf( "DevIO v%d.%d-%s", DevIOVersion.usVersion, DevIOVersion.usRevision, DevIOVersion.achPackNumber);
}
