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

#ifndef _texie_ActionReadHistorical_h_
#define _texie_ActionReadHistorical_h_



#include "DevIoKitAutoRequest.h"

#include "Equipment.h"
#include "ActionGetRegister.h"
#include "ActionWriteSingleRegister.h"
#include "ActionWriteMultipleRegisters.h"

#include <map>
#include <string>
#include <list>

namespace DevIO { namespace TexIE
{
	struct RecordPressure {
		USHORT typeRecord; 
		SHORT   recordNumber;
		ULONG  Timefirst;
		USHORT timeOffset;
		union {
			struct {
				unsigned char upstreamPressure: 1;
				unsigned char downstreamPressure: 1;			
				unsigned char reserved: 6;
			};
			UCHAR field;
		};
		USHORT numberField;
		std::vector<USHORT> upstreamPressureValues;
		std::vector<USHORT> downstreamPressureValues;
		friend std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, RecordPressure &rP );
	};
	struct RecordStaticPressure {
		USHORT typeRecord; 
		SHORT   recordNumber;
		ULONG  Timefirst;
		USHORT timeOffset;
		union {
			struct {
				unsigned char upstreamPressure: 1;
				unsigned char downstreamPressure: 1;			
				unsigned char reserved: 6;
			};
			UCHAR field;
		};
		USHORT numberField;
		std::vector<USHORT> upstreamPressureValuesMin;
		std::vector<USHORT> upstreamPressureValuesMax;
		std::vector<USHORT> upstreamPressureValuesMean;
		std::vector<USHORT> downstreamPressureValuesMin;
		std::vector<USHORT> downstreamPressureValuesMax;
		std::vector<USHORT> downstreamPressureValuesMean;
		friend std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, RecordStaticPressure &rSp );
	};
	struct RecordInput{
		ULONG time;
		union {
			struct {
				unsigned char stateTOR1: 1;
				unsigned char stateTOR2: 1;
				unsigned char stateTOR3: 1;
				unsigned char stateTOR4: 1;
				unsigned char stateTOR5: 1;
				unsigned char stateTOR6: 1;
				unsigned char stateTOR7: 1;
				unsigned char stateTOR8: 1;
			};
			UCHAR state;
		};
		union {
			struct {
				unsigned char changeTOR1: 1;
				unsigned char changeTOR2: 1;
				unsigned char changeTOR3: 1;
				unsigned char changeTOR4: 1;
				unsigned char changeTOR5: 1;
				unsigned char changeTOR6: 1;
				unsigned char changeTOR7: 1;
				unsigned char changeTOR8: 1;
			};
			UCHAR change;
		};
	};

	struct RecordInputs {
		USHORT typeRecord; 
		SHORT   recordNumber;
		ULONG  Timefirst;
		USHORT timeOffset;
		UCHAR field;
		USHORT numberField;
		std::vector<RecordInput> Records;
		friend std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, RecordInputs &rIs );
	};
	struct RecordVolume {
		USHORT typeRecord; 
		SHORT   recordNumber;
		ULONG  Timefirst;
		USHORT timeOffset;
		UCHAR field;
		USHORT numberField;
		std::vector<ULONG> volumeValues;

		friend std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, RecordVolume &rV );
	};

	
	struct TLV {
		UCHAR  tag;
		UCHAR  length;
		std::vector<BYTE> value;
	};

	struct RecordTLVs {
		USHORT typeRecord; 
		SHORT   recordNumber;
		ULONG  Timefirst;
		USHORT timeOffset;
		UCHAR field;
		USHORT numberField;
		std::vector<TLV> tlvValues;

		friend std::vector<BYTE> &operator>>( std::vector<BYTE> &bytes, RecordTLVs &rTlv );
	};

	struct DecodeTLV{
		UCHAR tag;
		ULONG time;
		bool bValue;
		USHORT usValue;
		std::string value;
		friend DecodeTLV &operator<<( DecodeTLV &decode, TLV &tlv );
	};




	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			bool getParameters();
			bool getHistoricalType();
			bool getItemParameters(const DEVIO_SRV_OBJECT & historicalItem);
			void setState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;
			USHORT m_Type;
			USHORT m_newHisto;
			SHORT  RecordNumber;
			SHORT   PageNumber;
			USHORT NumberOfByteToRead;
			USHORT m_numLastRecord;
			bool   m_readEveryThing;
			USHORT m_usNbRetry;

			std::vector<BYTE> receiveRecord;

			void getDataCmdLecture();
			void getDataProfondeur();

			bool findObject(USHORT ad,PUSHORT index,_PDEVIO_HISTO_RECORD pRecord,USHORT usBit=16);
			bool decodeHisto(std::vector<BYTE> Data);
			void SendRecordsPressure(std::list<RecordPressure> RecordsPressures);
			void SendRecordsStaticPressure(std::list<RecordStaticPressure> RecordsStaticPressures);
			void SendRecordsInputs(std::list<RecordInputs> RecordsInputs);
			void SendRecordsVolume(std::list<RecordVolume> RecordsVolumes);
			void SendRecordsTLV(std::list<RecordTLVs> RecordsTLVs);

			ActionGetRegister::Ptr m_actionGetNewHistos;
			ActionWriteSingleRegister::Ptr m_actionSendType;
			ActionGetRegister::Ptr m_actionGetInfoZoneLecture;
			ActionWriteSingleRegister::Ptr m_actionSendAck;
			ActionWriteMultipleRegisters::Ptr m_actionSendTypeAndDate;
			ActionGetRegister::Ptr m_actionGet2003;

			bool m_bCmdRead;
			ULONG m_datedebut;
			ULONG m_dateFin;
			ULONG  m_indexCmdRead;			
	};

} }

#endif // _texie_ActionReadHistorical_h_
