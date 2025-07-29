//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _null_ActionReadHistorical_h_
#define _null_ActionReadHistorical_h_

#include "DevIoKitAutoRequest.h"
#include "Action.h"
#include "EventChannel.h"
#include "DevIoKit.h"
#include "Equipment.h"



namespace DevIO { namespace IENull
{
	class ActionReadHistorical : public Action
	{
		public:

			typedef DevIOSharedPtr<ActionReadHistorical> Ptr;
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, time_t startRecordTime);

		protected:
			
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & event);

			bool getParameters();
			bool getItemParameters(const DEVIO_SRV_OBJECT & historicalItem);
			void setState(USHORT usState);
			
			LONG loadRecentDate2();
			void saveRecentDate(ULONG date);
			bool decodeHistoAddress( std::string address, std::string &indice, std::string &block );
		
			DEVIO_SRV_HISTORICAL pReqHisto;
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;
			_DEVIO_HISTO_RECORD sRecord;
			volatile EventManager eventManager;
//			DevIOTimerEvent & event;

		private:

			time_t m_startRecordTime;
			time_t m_stopRecordTime;
			int m_data;
			time_t m_saveStopTimer;
			time_t m_ulWaitingTime;
			time_t m_ulTimeToWait;
			int m_ulCmpRecord;
			int m_numberRecord;
			bool m_valBool;

	};

} }

#endif
