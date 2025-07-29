//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning( disable: 4275 4786 4251 )

#include "EventWindowsMessage.h"
#include "Interface.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace Focas {

EventWindowsMessage::EventWindowsMessage(HWND h, UINT m, WPARAM w, LPARAM l)
	: hwnd(h)
	, message(m)
	, wParam(w)
	, lParam(l)
{
}

void EventWindowsMessage::process()
{
	for (Equipments::iterator ii = Interface::global().equipments.begin(); ii != Interface::global().equipments.end(); ++ii)
	{
		if (ii->second->processUnsolicited(*this))
			break;
	}
}

} }
