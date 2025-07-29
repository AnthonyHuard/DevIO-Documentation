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

#ifndef _bacnetie_ActionReadHistorical_h_
#define _bacnetie_ActionReadHistorical_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/ActionReadRange.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace BACnetIE
{

	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			typedef ActionReadRange<ASN::BACnetLogRecord> ActionReadRangeLogRecord;

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			Result startReadLogBuffer_1_1();
			Result startReadLogBuffer_1_3();
			Result continueReadLogBuffer_1_1(const ASN::BACnetDateTime & beginningTime);
			Result continueReadLogBuffer_1_3(unsigned long beginningSequenceNumber);
			Result subActionReadRangeLogBufferCompleted(Result subActionResult, ActionReadRangeLogRecord & subAction);
			bool getParameters();
			bool getItemParameters(const DEVIO_SRV_OBJECT & historicalItem);
			USHORT timestampToDevioTime(const ASN::BACnetDateTime & timestamp, _DEVIO_TIME & devioTime) const;
			void setState(USHORT usState);
			static bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;

			unsigned long m_trendLogNumber;
			const DEVIO_SRV_OBJECT * m_valueItem;
			std::string m_valueBlocAddress;
			std::string m_valueFullAddress;
			std::string m_propertyType;
			e_DEVIO_HistoricalRecordType m_recordType;
			bool m_readReliability;
			const DEVIO_SRV_OBJECT * m_alarmItem;
			std::string m_alarmBlocAddress;
			std::string m_alarmFullAddress;

			_DEVIO_TIME m_lastRecordTime;
			bool m_lastRecordTimeOk;
	};

} }

#endif // _bacnetie_ActionReadHistorical_h_
