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

#ifndef _TBoxie_ActionReadData_h_
#define _TBoxie_ActionReadData_h_

#include "TBoxIE/Action.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitThreads.h"

namespace DevIO { namespace TBoxIE
{
	class ActionReadData : public Action
	{
		public:
		
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			~ActionReadData();			

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndFunction & event);

			DWORD processingTCommReadAbsolute(LPVOID unused);
			volatile DevIO::kit::Thread m_TCommReadAbsoluteThread;
			DWORD processingTCommReadText(LPVOID unused);
			volatile DevIO::kit::Thread m_TCommReadTextThread;
			HANDLE hFileInUse;
			void setAllDataState(USHORT usState);
			void setAllDataWithReadValues(void);
			void setDataWithReadText(void);
			bool prepareReadText();
			
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_ReadDataRequest;
			int nType;	// type de station lue TCOMM_IO_DIGITAL, TCOMM_IO_ANALOG16, TCOMM_IO ANALOG3
			int nAddress; //Jbus Adress of the register (0-65535);
			int nLength; 
			int *pnData;
			bool bTextFunction;
			DWORD cCharsToRead;
			char *pszValue; 

		
	};

} }

#endif // _TBoxie_ActionReadData_h_