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

#ifndef _TBoxie_ActionReadHistorical_h_
#define _TBoxie_ActionReadHistorical_h_

#include "TBoxIE/Action.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitThreads.h"
#include <set>


namespace DevIO { namespace TBoxIE
{


	class ActionReadHistorical : public Action
	{
		public:
			//Enumeration of station Identitication
		
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);
			~ActionReadHistorical();

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTCommDownloadDB2MSec & event);

			HANDLE hFileInUse;
			void setState(USHORT usState);

			HANDLE m_historicalHandle;
			_DEVIO_TIME m_lastRecordTime;
			bool m_lastRecordTimeOk;
			
			DWORD processingTCommDownLoadDB2MSec(LPVOID unused);
			volatile DevIO::kit::Thread m_TCommDownLoadDB2MSecThread;
			std::set<TBOXDATARECORDMSEC> m_TBoxDataRecords;

			BOOL GetDevioHistoRecord(TBOXDATARECORDMSEC TboxDataRecord,_PDEVIO_HISTO_RECORD pDevioHistoRecord);
			
			BOOL getAddressRecord(std::string aAddress,PUSHORT pusAddress);
			BOOL getTimeStampInCtx(void);
			BOOL SetLastTimeStamp(ULONG ulTime);
			int getSamplingTable(std::string aAddress);
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			int nTable;
			DWORD dwFlag;
			DWORD dwTimeStamp;
			
		
	};

} }

#endif // _TBoxie_ActionReadHistorical_h_