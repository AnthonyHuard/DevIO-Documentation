//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _focas_EventWindowsMessage_h
#define _focas_EventWindowsMessage_h

#include <windows.h>	      

#include "Event.h"
#include <string>

namespace DevIO { namespace Focas
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement non sollicité
	class EventWindowsMessage : public Event
	{
		public:

			EventWindowsMessage(HWND h, UINT m, WPARAM w, LPARAM l);

			HWND hwnd;
			UINT message;
			WPARAM wParam;
			LPARAM lParam;

		protected:
			virtual void process();
	};

} }

#endif // _focas_EventWindowsMessage_h
