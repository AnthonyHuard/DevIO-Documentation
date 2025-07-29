#include <Windows.h>

#include <iostream>

extern "C" {
#include <DevioOPCserver.h>
}

int main(int argc, char* argv[])
{
	/*
	HANDLE hdl = LoadLibrary("DevIOThingworxServer.dll");
	if (hdl == 0)
	{
		printf("Erreur LL %ld\n", GetLastError());
	}
	else
		printf("Pas d'erreur\n");

	CloseHandle(hdl);
	*/
	OPCINIT sInit = { 0 };
	OPCInitServer(sInit);
}
