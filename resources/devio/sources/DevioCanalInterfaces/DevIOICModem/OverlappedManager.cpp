//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 )
#endif

#include "OverlappedManager.h"
#include "DevIOKitFormat.h"

namespace DevIO { namespace ICModem {


// class OverlappedManager

OverlappedManager::OverlappedManager()
	: m_wakeUpEvent( DevIOEvent::ManualReset, DevIOEvent::NonSignaled )
	, m_stopping( false )
{
}

volatile DevIOMutex & OverlappedManager::mutex() volatile
{
	return m_overlappedResultsMutex;
}

void OverlappedManager::start() volatile
{
	m_waitForCompletionThread.start(this, &OverlappedManager::waitForCompletion);
}

void OverlappedManager::stop() volatile
{
	// Envoyer l'évenement d'arret
	m_stopping = true;
	m_wakeUpEvent.set();

	// Attendre la fin du thread
	m_waitForCompletionThread.wait();
}

void OverlappedManager::monitor(ServNT::OverlappedResult * pOverlappedResult) volatile
{
	OverlappedManager::Locked selfLocked(this);

	ServNT::OverlappedResult::Ptr overlappedResult( pOverlappedResult );

	selfLocked->m_overlappedResults.push_back( overlappedResult );
	m_wakeUpEvent.set();
}

void OverlappedManager::fillHandleArray(Handles & handles) volatile
{
	handles.clear();
	handles.push_back( m_wakeUpEvent.handle() );

	OverlappedManager::Locked selfLocked(this);

	handles.reserve( selfLocked->m_overlappedResults.size() + 1 );

	for ( OverlappedResults::const_iterator it = selfLocked->m_overlappedResults.begin(); it != selfLocked->m_overlappedResults.end(); ++it )
	{
		handles.push_back( (*it)->eventHandle() );
	}
}

ServNT::OverlappedResult::Ptr OverlappedManager::removeFromHandleArray(size_t index) volatile
{
	OverlappedManager::Locked selfLocked(this);

	ServNT::OverlappedResult::Ptr completedOverlappedResult = selfLocked->m_overlappedResults[ index ];
	selfLocked->m_overlappedResults.erase( selfLocked->m_overlappedResults.begin() + index );

	return completedOverlappedResult;
}

DWORD OverlappedManager::waitForCompletion(LPVOID unused) volatile
{
	try
	{
		Handles handles;

		do
		{
			fillHandleArray( handles );

			DWORD waitResult = WaitForMultipleObjects( (DWORD)handles.size(), &handles.front(), false, INFINITE );
			if ( waitResult == WAIT_FAILED )
				throw ErrorSystem::create( GetLastError(), "WaitForMultipleObjects()" );

			if ( waitResult >= WAIT_OBJECT_0 + handles.size() )
				throw ErrorMessage::create("Error: WaitForMultipleObjects() returned 0x%X.") % waitResult;

			if ( waitResult == WAIT_OBJECT_0 )
			{
				// On a été réveillé par m_wakeUpEvent
				m_wakeUpEvent.reset();
				if ( m_stopping ) break;
			}
			else
			{
				// On a été réveillé par la fin d'un OverlappedResult.
				ServNT::OverlappedResult::Ptr completedOverlappedResult = removeFromHandleArray( waitResult - WAIT_OBJECT_0 - 1 );
				
				try
				{
					completedOverlappedResult->waitForCompletion();
					completedOverlappedResult->process();
				}
				catch ( ServNT::Error & e )
				{
					DevIOAnalyserError( DevIO::kit::FormatedString("OverlappedManager: %s") % e.why() );
				}
			}
		}
		while ( true );
	}
	catch ( ServNT::Error & e )
	{
		DevIOAnalyserError( DevIO::kit::FormatedString("OverlappedManager: %s") % e.why() );
	}

	return 0;
}


// class OverlappedManagerStarter

OverlappedManagerStarter::OverlappedManagerStarter(volatile OverlappedManager & overlappedManager)
	: m_overlappedManager( overlappedManager )
{
	m_overlappedManager.start();
}

OverlappedManagerStarter::~OverlappedManagerStarter()
{
	m_overlappedManager.stop();
}


} }
