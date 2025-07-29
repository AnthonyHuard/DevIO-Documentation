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

#ifndef _TBoxie_EventDownLoadDB2_h
#define _TBoxie_EventDownLoadDB2_h

#include "TBoxIE/Event.h"
#include "TBoxIE/EquipmentId.h"
#include "DevIoKitTime.h"
#include "TComm.h"

namespace DevIO { namespace TBoxIE
{

	class EventTCommDownloadAlerts : public Event
	{
		public:
			EventTCommDownloadAlerts(
				const EquipmentId & aId,
				BOOL aRet,
				ULONG aErrorCode,
				int acRecords,
				PTCOMMEVENTRECORD aTBoxEventBuffer,
				DWORD adwTo
				);
			~EventTCommDownloadAlerts();

			const EquipmentId id;
			BOOL bRet;
			ULONG ErrorCode;
			int cRecords;
			PTCOMMEVENTRECORD pTBoxEventBuffer;
			DWORD dwTo;
			

		protected:
			virtual void process();
	};
	class EventTCommReadMultipleAlerts : public Event
	{
		public:
			EventTCommReadMultipleAlerts(
				const EquipmentId & aId,
				BOOL aRet,
				ULONG aErrorCode,
				int acRecords,
				PTBOXALERT aTBoxAlert,
				DWORD adwTo
				);
			~EventTCommReadMultipleAlerts();

			const EquipmentId id;
			BOOL bRet;
			ULONG ErrorCode;
			int cRecords;
			PTBOXALERT pTBoxAlert;
			DWORD dwTo;
			

		protected:
			virtual void process();
	};

} }

#endif // _bacnetie_EventTimerEquipment_h