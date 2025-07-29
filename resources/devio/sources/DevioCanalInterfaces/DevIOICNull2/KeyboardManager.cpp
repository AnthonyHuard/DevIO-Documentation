//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251)
#endif

#include "EventConnect.h"
#include "EventDeconnect.h"
#include "EventReceive.h"
#include "KeyboardManager.h"
#include "Error.h"
#include "DevIOKitTrace.h"
#include "DevIOKit.h"
#include "devio.h"
#include "EventIncomingCall.h"
#include "EventReadFileSms.h"
#include "EventReadFile.h"
#include "Interface.h"
#include <conio.h>
#include <io.h>


namespace DevIO { namespace ICNull2 {
KeyboardManager::KeyboardManager()
	: m_stopping(false)
{
}

volatile DevIOMutex & KeyboardManager::mutex() volatile
{
	return m_eventQueueMutex;
}

void KeyboardManager::startKeyboardProcessing() volatile
{
	m_keyboardProcessingThread.start(this, &KeyboardManager::keyboardProcessing);
}

void KeyboardManager::stopKeyboardProcessing() volatile
{
	KeyboardManager::Locked selfLocked(this);
	selfLocked->m_stopping = true;

	// Attendre la fin du traitement
	m_keyboardProcessingThread.wait();
	
}

void KeyboardManager::quit() volatile
{
	KeyboardManager::Locked selfLocked(this);
	selfLocked->m_stopping = true;
}


DWORD KeyboardManager::keyboardProcessing(LPVOID unused) volatile
{
	INT iTouche=0;
	DevIOAnalyserSetMenuInhibition(true);

	do
	{
		if (!_kbhit())
		{
			Sleep(100);
			continue;
		}

		iTouche = _getch();

		switch(iTouche)
		{
			case 'H':
			case 'h':
				DevIOAnalyserHexaAscii(DEVIO_ANALYSER_HEXA);
				break;
			case 'A':
			case 'a':
				DevIOAnalyserHexaAscii(DEVIO_ANALYSER_ASCII);
				break;
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
				Interface::global().eventManager.pushEvent( new EventIncomingCall( Interface::global().getRequest(), iTouche ) );
				break;
			case 'd':
			case 'D':
				Interface::global().eventManager.pushEvent( new EventDisconnectAll() );
				break;
			case 's':
			case 'S':
				Interface::global().eventManager.pushEvent( new EventReadFileSms() );
				break;
			case 'r':
			case 'R':
				Interface::global().eventManager.pushEvent( new EventReceive(Interface::global().getRequest(), iTouche ) );
				break;
			case 'w':
			case 'W':
				Interface::global().startTimer(5000);
				break;
			case 'f':
			case 'F':
				Interface::global().eventManager.pushEvent( new EventReadFile() );
				break;
			case '0':
				m_stopping=true;
				break;

			default:
				break;		
		}
	}
	while (!m_stopping);

	return 0;
}


} }
