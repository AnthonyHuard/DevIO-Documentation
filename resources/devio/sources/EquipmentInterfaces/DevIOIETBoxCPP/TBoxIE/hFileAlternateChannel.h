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

#ifndef _TBoxie_hFileAlternateChannel_h_
#define _TBoxie_hFileAlternateChannel_h_

#include "DevIoKitNonCopiable.h"
#include "DevIoKitMemory.h"
#include "DevIoKitMutex.h"

#include "TBoxIE/EventAlternateTComm.h"

#include "TBoxIE/hFileAlternateChannel.h"


#include "TBoxIE/hFileAlternateChannelId.h"
#include "DevIoKitTime.h"


#define TBOX_BLOCK_BUFFER_SIZE 256
#define TBOX_DEFAULT_TIMEOUT 5000

namespace DevIO { namespace TBoxIE
{
	class EventReadFile;
	class FileAlternateChannel : private DevIONonCopiable
	{
		public:
			int m_iRefeq; // compteur d'equipement qui utilise cet objet 
			typedef DevIOSharedPtr<FileAlternateChannel> Ptr;

			HANDLE m_hFile;       //handle unique

			FileAlternateChannelId  m_id;// adresse de l'équipement et Call adress if RTC, ISDN...

			void setTimeOut(DWORD aTimeOut);
			void PushBuffer(DWORD a_dwNumber,PCHAR a_pszData);
			BOOL PullBuffer(DWORD a_dwNumberToRead, PCHAR a_pszData);
			void PurgeBuffer();
			bool isUnneeded();
			FileAlternateChannel(FileAlternateChannelId id);
			~FileAlternateChannel();
			void SetConnect();
			void SetDisconnect();
			bool IsConnect();
			PSTOCKREADFILE pstockReadFile;

			void SetStockReadFile(	bool* apbRet,
								DevIOSemaphore* apSemaphore,
								LPVOID alpBuffer,
								DWORD anNumberOfBytesTo_R_W,
								LPDWORD alpNumberOfBytes_R_W);
			void clearStockReadFile(bool result,DWORD dwLen);
			DevIOTimer m_timer;
			DWORD m_dwTimeout; 
			void timerTimeout(const DevIOTimerEvent & event);
		private:

			
			 
		
			bool bDisconnect;	
			std::string m_strBuffer; 
		
	};

}}
#endif