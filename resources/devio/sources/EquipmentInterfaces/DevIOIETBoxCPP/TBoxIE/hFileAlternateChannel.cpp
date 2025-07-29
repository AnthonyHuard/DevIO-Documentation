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
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif



#include "TBoxIE/hFileAlternateChannel.h"
#include "TBoxIE/interface.h"
#include "DevIOKitTrace.h"



namespace DevIO { namespace TBoxIE {

INT G_iNbHandle=1;

FileAlternateChannel::FileAlternateChannel(FileAlternateChannelId id)
:	m_id(id)
,   m_iRefeq(0)
,   m_dwTimeout(TBOX_DEFAULT_TIMEOUT)
,   bDisconnect(false)
{
	if(Interface::global().parameters[ Interface::ParamIcTCP ]
		.in( id.equipmentCallAddress.c_str() )
		.isSet())
	{
		m_hFile = TCommAttachSocket(G_iNbHandle++);
	}
	else
	{
		m_hFile = (HANDLE) G_iNbHandle++; 
	}
	m_strBuffer.reserve(TBOX_BLOCK_BUFFER_SIZE);
	pstockReadFile = 0;
	m_timer.setCallBack(this, &FileAlternateChannel::timerTimeout);

}



FileAlternateChannel::~FileAlternateChannel()
{
	this->m_timer.stop();
	clearStockReadFile(false,0);
	if(Interface::global().parameters[ Interface::ParamIcTCP ]
		.in( m_id.equipmentCallAddress.c_str() )
		.isSet())
	{
		TCommCloseCom(m_hFile);
	}

}
void FileAlternateChannel::SetConnect()
{
	bDisconnect=false;
}
void FileAlternateChannel::SetDisconnect()
{
	bDisconnect=true;
}
bool FileAlternateChannel::IsConnect()
{
	if(bDisconnect)
		return false;
	return true;
}

bool FileAlternateChannel::isUnneeded()
{
	if(m_iRefeq)
		return false;
	else
		return true;
}

void FileAlternateChannel::setTimeOut(DWORD aTimeOut)
{
	m_dwTimeout = aTimeOut;
}



BOOL FileAlternateChannel::PullBuffer(DWORD a_dwNumberToRead, PCHAR a_pszData)
{
	
	if(m_strBuffer.size() >= a_dwNumberToRead)
	{
			m_strBuffer.copy( a_pszData,a_dwNumberToRead);
			m_strBuffer.erase(0,a_dwNumberToRead);
			return TRUE;
	}
	return FALSE;	
}
void FileAlternateChannel::PushBuffer(DWORD adwNumber,PCHAR a_pszData)
{
	this->m_timer.restart();
	m_strBuffer.append(a_pszData,adwNumber);
	
	if(pstockReadFile)
	{
		if(PullBuffer(pstockReadFile->nNumberOfBytesTo_R_W,(PCHAR) pstockReadFile->lpBuffer))
		{
			this->m_timer.stop();
			clearStockReadFile(true,pstockReadFile->nNumberOfBytesTo_R_W);		
		}
	}
}
void FileAlternateChannel::PurgeBuffer()
{
	m_strBuffer.erase();
}

void FileAlternateChannel::SetStockReadFile(	bool* apbRet,
								DevIOSemaphore* apSemaphore,
								LPVOID alpBuffer,
								DWORD anNumberOfBytesTo_R_W,
								LPDWORD alpNumberOfBytes_R_W)
{
	pstockReadFile =  new STOCKREADFILE;
	if(pstockReadFile)
	{
		pstockReadFile->pbRet = apbRet;
		pstockReadFile->pSemaphore = apSemaphore;
		pstockReadFile->lpBuffer = alpBuffer;
		pstockReadFile->nNumberOfBytesTo_R_W = anNumberOfBytesTo_R_W;
		pstockReadFile->lpNumberOfBytes_R_W = alpNumberOfBytes_R_W;
	}

}
void FileAlternateChannel::clearStockReadFile(bool result,DWORD dwLen)
{
	if(pstockReadFile)
	{
		*(pstockReadFile->pbRet)= result;
		*(pstockReadFile->lpNumberOfBytes_R_W)	= dwLen;
		pstockReadFile->pSemaphore->signal();
		delete(pstockReadFile);
		pstockReadFile = 0;
	}
}

void FileAlternateChannel::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimeOut( m_id, event )
		); 
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventTimeOut");
}


}}