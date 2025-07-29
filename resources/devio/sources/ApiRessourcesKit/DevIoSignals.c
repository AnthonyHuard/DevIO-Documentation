#define _DEVIO_KIT_

#define INCL_BASE

#include <windows.h>	       // déclarations 
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"
#include "DevIOKitinternal.h"


BOOL bResume;

USHORT DevIOEventResume(LONG lEvent, HANDLE *phHandle)
{
USHORT usErreur = DEVIO_OK;

	// le handle associé à levent a-t-il été créé
	if(*phHandle == 0)
	{
					
	}
	
	bResume = FALSE ;

return(usErreur);
}

USHORT DevIOEventSuspend(LONG lEvent,  HANDLE *phHandle)
{
USHORT usErreur = DEVIO_OK;

	// le handle associé à levent a-t-il été créé
	if(*phHandle == 0)
	{
				
	}

	bResume = TRUE;

	while(bResume)
		Sleep(100);

return(usErreur);
}

USHORT DevIOEventFree(LONG lEvent)
{
USHORT usErreur = DEVIO_OK;

return(usErreur);

}
