// stdafx.h : include file for standard system include files,
// or project specific include files that are used frequently, but
// are changed infrequently
//
#pragma once

#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers
#include <stdio.h>
#include <tchar.h>
// TODO: reference additional headers your program requires here
extern "C"
{
//FOR se comprendre with DEVIOKIT 
#include <windows.h>
#include <winsock.h>
#include <WTYPES.h>
#include <stdlib.H>
#include <stdio.h>
#include <tchar.h>
#include <string.H>
#include <io.h>
#include <time.h>
#include <sys\types.h>
#include <sys\stat.h>
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIdParameters.h"
#define DEVIO_NO_XML_DEFINES
#include "DevIOKitXmlTimeZone.h"
}
using namespace System;	//FOR ETRE GOOD
using namespace System::Collections; //FOR LES QUEUE
using namespace System::Collections::Generic;//FOR LES LIST
using namespace cli;
using namespace System::Runtime::InteropServices;

