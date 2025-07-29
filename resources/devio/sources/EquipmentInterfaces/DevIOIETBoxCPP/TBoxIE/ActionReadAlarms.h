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

#ifndef _TBoxie_ActionReadAlarms_h_
#define _TBoxie_ActionReadAlarms_h_

#include "TBoxIE/Action.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitThreads.h"
#include <set>


namespace DevIO { namespace TBoxIE
{


	class ActionReadAlarms : public Action
	{
		public:
			//Enumeration of station Identitication
			enum AckType {
				e_Nothing,
				e_Global,
				e_Current,
				e_Dest
			};
			ActionReadAlarms(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> AlarmsRequest);
			~ActionReadAlarms();

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTCommReadMultipleAlerts & event);
			virtual Result processEvent(const EventTCommDownloadAlerts & event);
			virtual Result processEvent(const EventEndFunction & event);

			HANDLE hFileInUse;
			void setState(USHORT usState);

			HANDLE m_AlarmsHandle;
			_DEVIO_TIME m_lastRecordTime;
			bool m_lastRecordTimeOk;
			INT m_AlertIndex;
			
			DWORD processingTCommReadMultipleAlerts(LPVOID unused);
			volatile DevIO::kit::Thread m_TCommReadMultipleAlertsThread;
			DWORD processingTCommDownLoadAlerts(LPVOID unused);
			volatile DevIO::kit::Thread m_TCommDownLoadAlertsThread;
			DWORD processingTCommWriteAbsolute(LPVOID unused);
			volatile DevIO::kit::Thread m_TCommWriteAbsoluteThread;
			std::set<_DEVIO_HISTO_RECORD> m_TBoxEventRecords;

			void GetDevioHistoRecord(TCOMMEVENTRECORD TBoxEvent);
			void GetDevioHistoRecord(TBOXALERT TBoxEvent);
			
			BOOL getAddressAlert(std::string aAddress,PWORD pwAddress);
			int	 GetIndexInCtx(void);
			void SetLastIndex(int Index);
			void getTimeStampInCtx(DWORD* pdwTime);
			BOOL SetLastTimeStamp(ULONG ulTime);
			int getSamplingTable(std::string aAddress);
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_AlarmsRequest;

			//pour l'acquittement
			AckType m_Ackstate; // Current state of connection
			int		m_iAckRegister;
			int     m_iAckType;
			int		m_iAckVal;
			std::set<int> m_iAckVals;

			
		
	};

} }

#endif // _TBoxie_ActionReadAlarms_h_