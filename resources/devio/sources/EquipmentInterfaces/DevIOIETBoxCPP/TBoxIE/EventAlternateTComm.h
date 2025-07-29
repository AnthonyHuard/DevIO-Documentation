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

#ifndef _TBoxie_EventAlternatTComm_h
#define _TBoxie_EventAlternatTComm_h

#include "TBoxIE/Event.h"
#include "DevIoKitAutoRequest.h"
#include "DevIoKitTime.h"
#include "TBoxIE/hFileAlternateChannelId.h"

namespace DevIO { namespace TBoxIE
{
	typedef struct StockReadFile{
		bool* pbRet;
		DevIOSemaphore* pSemaphore;
		LPVOID lpBuffer;
		DWORD nNumberOfBytesTo_R_W;
		LPDWORD lpNumberOfBytes_R_W;
	}STOCKREADFILE,*PSTOCKREADFILE;
	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un canal

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventTimeOut : public Event, public DevIOTimerEvent
	{
		public:
			EventTimeOut(	const FileAlternateChannelId & id,
							const DevIOTimerEvent & timerEvent );

			const FileAlternateChannelId id;

		protected:
			virtual void process();
	};
	class EventPurge : public Event
	{
		public:
			EventPurge(bool* abRet,DevIOSemaphore*	aSemaphore,HANDLE ahFile);
			bool*m_bRet;
			DevIOSemaphore*	m_Semaphore;
		protected:
			
			HANDLE m_hFile;
			virtual void process();
	};
	class EventWriteFile : public EventPurge
	{
		public:
			EventWriteFile(bool* abRet,DevIOSemaphore*	aSemaphore,HANDLE ahFile,LPCVOID alpcBuffer,DWORD anNumberOfBytesTo_R_W,LPDWORD alpNumberOfBytes_R_W);
			LPCVOID m_lpcBuffer;
			DWORD m_nNumberOfBytesTo_R_W;
			LPDWORD m_lpNumberOfBytes_R_W;
		protected:
		
			virtual void process();
	};
	class EventReadFile : public EventPurge
	{
		public:
			EventReadFile(bool* abRet,DevIOSemaphore*	aSemaphore,HANDLE ahFile,LPVOID alpBuffer,DWORD anNumberOfBytesTo_R_W,LPDWORD alpNumberOfBytes_R_W);
			LPVOID m_lpBuffer;
			DWORD m_nNumberOfBytesTo_R_W;
			LPDWORD m_lpNumberOfBytes_R_W;
		protected:
			virtual void process();
	};

} }

#endif // _TBoxie_EventChannel_h