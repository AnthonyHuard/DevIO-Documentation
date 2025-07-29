//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 )
#endif

#include "windows.h"		// include standard WINDOWS

#include "devio.h"			// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "AutoRequest.h"

AutoRequestImpl::~AutoRequestImpl()
{

}
