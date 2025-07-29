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

#ifndef _TBoxie_ActionTime_h_
#define _TBoxie_ActionTime_h_

#include "TBoxIE/Action.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitThreads.h"

namespace DevIO { namespace TBoxIE
{
	class ActionTime : public Action
	{
		public:
			enum TimeState {
				e_GetTime,
				e_SetTime
			};
			ActionTime(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest);		

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndFunction & event);

			DWORD processingTCommSetOrGetTime(LPVOID unused);
			volatile DevIO::kit::Thread m_TCommSetOrGetTimeThread;
			HANDLE hFileInUse;
			void setDataState(USHORT usState);
			void setDataWithTime(void);
			DWORD GeTimeInData(void);
			
			DevIOAutoRequest<DEVIO_SRV_TIME> m_timeRequest;
			DWORD dwTimeStamp;

			TimeState m_state; // Current state of connection
	
	};

} }

#endif // _TBoxie_ActionTime_h_