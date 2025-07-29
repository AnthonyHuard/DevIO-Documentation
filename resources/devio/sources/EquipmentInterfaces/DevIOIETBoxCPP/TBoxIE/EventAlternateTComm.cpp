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
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "TBoxIE/EventAlternateTComm.h"
#include "DevIOKitTrace.h"
#include "TBoxIE/Interface.h"


namespace DevIO { namespace TBoxIE {

EventPurge::EventPurge(bool* abRet,DevIOSemaphore*	aSemaphore,HANDLE ahFile)
	: m_bRet( abRet )
	, m_Semaphore(aSemaphore)
	, m_hFile(ahFile)
{
}
void EventPurge::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n EventPurge");

	
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(m_hFile);
	if(!AltChannel)
	{		
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n EventPurgeComm hFile=(%d) not found => return FALSE" ) % (INT) m_hFile;
		*m_bRet = false;
	}
	else
	{
		AltChannel->PurgeBuffer();
		DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n AlternatePurgeComm PurgeBuffer hFile=(%d)(%s)" ) % (INT) m_hFile % AltChannel->m_id;
		*m_bRet = true;
	}
	m_Semaphore->signal();

}
EventWriteFile::EventWriteFile(bool* abRet,DevIOSemaphore*	aSemaphore,HANDLE ahFile,LPCVOID alpcBuffer,DWORD anNumberOfBytesTo_R_W,LPDWORD alpNumberOfBytes_R_W)
	: EventPurge(abRet,aSemaphore,ahFile)
	, m_lpcBuffer(alpcBuffer)
	, m_nNumberOfBytesTo_R_W(anNumberOfBytesTo_R_W)
	, m_lpNumberOfBytes_R_W(alpNumberOfBytes_R_W)
{
}
void EventWriteFile::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n EventWriteFile");
	
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(m_hFile);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n EventWriteFile hFile=(%d) not found => return FALSE" ) % (INT) m_hFile;
		*m_bRet = false;
	}
	else
	{
		*m_bRet = true;
		if(Interface::global().parameters[ Interface::ParamIcTCP ]
			.in( AltChannel->m_id.equipmentCallAddress.c_str() )
			.isSet())
		{
			AltChannel->PurgeBuffer();
		}
		
		USHORT usErreur = DevIOLnkSend(	(PCHAR)	AltChannel->m_id.channelInterface.c_str(),		// IC
											(PCHAR)	AltChannel->m_id.channelAddress.c_str(),// canal
											(PCHAR)	AltChannel->m_id.equipmentCallAddress.c_str(),//pCtxChannel->aucCallAddress,
											DEVIO_RID_SEND_WITH_NO_ACK,
											(ULONG)	m_nNumberOfBytesTo_R_W,
											(PBYTE)		m_lpcBuffer,
											0L);
		if(!usErreur)
		{
				*m_lpNumberOfBytes_R_W = m_nNumberOfBytesTo_R_W;
				DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n WriteFile send to [%d][%s] (%d)Byte(s):\n%s") 
					% (INT) m_hFile % AltChannel->m_id % m_nNumberOfBytesTo_R_W % DevIO::kit::dump((PCHAR) m_lpcBuffer, m_nNumberOfBytesTo_R_W, "	");
		}
		else
		{
				*m_lpNumberOfBytes_R_W=0;
				DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n WriteFile error=%s\n not send to [%d][%s] (%d)Byte(s):\n%s")  
					% DevIOStatus2Text((enum	e_DEVIO_Status) usErreur) % (INT) m_hFile % AltChannel->m_id % m_nNumberOfBytesTo_R_W % DevIO::kit::dump((PCHAR) m_lpcBuffer, m_nNumberOfBytesTo_R_W, "	");

		}
	}
	m_Semaphore->signal();

}
EventReadFile::EventReadFile(bool* abRet,DevIOSemaphore*	aSemaphore,HANDLE ahFile,LPVOID alpBuffer,DWORD anNumberOfBytesTo_R_W,LPDWORD alpNumberOfBytes_R_W)
	: EventPurge(abRet,aSemaphore,ahFile)
	, m_lpBuffer(alpBuffer)
	, m_nNumberOfBytesTo_R_W(anNumberOfBytesTo_R_W)
	, m_lpNumberOfBytes_R_W(alpNumberOfBytes_R_W)
{
}
void EventReadFile::process()
{

	DevIO::kit::ScreenMsg( DEVIO_SCR_BLACK, "\n EventReadFile");
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(m_hFile);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n EventReadFile hFile=(%d) not found => return FALSE" ) % (INT) m_hFile;
		*m_bRet = false;
		m_Semaphore->signal();
	}
	else
	{
		AltChannel->m_timer.start(AltChannel->m_dwTimeout);
		if(!AltChannel->PullBuffer(m_nNumberOfBytesTo_R_W,(PCHAR) m_lpBuffer))
		{	
			AltChannel->SetStockReadFile(this->m_bRet,this->m_Semaphore,this->m_lpBuffer,this->m_nNumberOfBytesTo_R_W,this->m_lpNumberOfBytes_R_W);
		}
		else
		{
			AltChannel->m_timer.stop();
			*m_lpNumberOfBytes_R_W = m_nNumberOfBytesTo_R_W; 
			DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\n AlternateReadFile PullBuffer for hFile=(%d)(%s) read (%d) Byte(s):\n%s")% (INT) m_hFile % AltChannel->m_id % m_nNumberOfBytesTo_R_W % DevIO::kit::dump((PCHAR) m_lpBuffer, m_nNumberOfBytesTo_R_W, "	");
			*m_bRet = true;
			m_Semaphore->signal();
		}
	}
}

EventTimeOut::EventTimeOut(
	const FileAlternateChannelId & aId,
	const DevIOTimerEvent & timerEvent )
	: DevIOTimerEvent( timerEvent )
	, id( aId )
{
}

void EventTimeOut::process()
{


	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(id);
	if ( !AltChannel ) return;
	
	if ( !isGeneratedBy( AltChannel->m_timer ) ) return;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTimeOut for Channel(%s)") % id;

	AltChannel->clearStockReadFile(true,0);	
}

} }
