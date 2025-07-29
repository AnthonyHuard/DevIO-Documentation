//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+

#ifndef _SevbusIE_ActionReadData_h_
#define _SevbusIE_ActionReadData_h_

#include "ActionWriteData.h"
#include "ActionReadUI.h"
#include "ActionReadModbus.h"
#include "ActionGetControlTable.h"
#include "ActionReadWriteParams.h"

namespace DevIO { namespace SevbusIE
{
	struct DataKey {
		DataKey() {}
		DataKey( Equipment::VariableKind k, USHORT n ) : kind( k ), number( n ) {}
		Equipment::VariableKind kind;
		USHORT number;
		bool operator<( const DataKey &r ) const {
			if ( kind < r.kind ) return true;
			if ( kind > r.kind ) return false;
			return number < r.number;
		}
	};
	typedef std::map<DataKey, USHORT> DataMap;

	class ActionReadUI_I : public ActionReadUI
	{
		public:
			typedef DevIOSharedPtr<ActionReadUI_I> Ptr;

			ActionReadUI_I(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const DataMap &dataMap);

		protected:
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;

			void decodeUI( UIParser::Header &header, UIParser::BlockList &blocks );

			const DataMap &m_dataMap;
	};

	struct SummaryKey {
		SummaryKey() {}
		SummaryKey( Equipment::SummaryVariableKind k, USHORT n ) : kind( k ), number( n ) {}
		Equipment::SummaryVariableKind kind;
		USHORT number;
		bool operator<( const SummaryKey &r ) const {
			if ( kind < r.kind ) return true;
			if ( kind > r.kind ) return false;
			return number < r.number;
		}
	};
	typedef std::map<SummaryKey, USHORT> SummaryMap;

	class ActionReadUI_B : public ActionReadUI
	{
		public:
			typedef DevIOSharedPtr<ActionReadUI_B> Ptr;

			ActionReadUI_B(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const SummaryMap &summaryMap);

		protected:
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;

			void decodeUI( UIParser::Header &header, UIParser::BlockList &blocks );
			void decodeBlocks_ab( UIParser::BlockPtr block );
			void decodeBlocks_AB( UIParser::BlockPtr block );
			void decodeBlocks_CF( UIParser::BlockPtr block );
			void decodeBlocks_DG( UIParser::BlockPtr block );
			void decodeBlocks_EH( UIParser::BlockPtr block );

			const SummaryMap &m_summaryMap;
	};

	class ActionReadModbusData : public ActionReadModbus
	{
		public:
			typedef DevIOSharedPtr<ActionReadModbusData> Ptr;

			ActionReadModbusData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, ModbusSender::Function function);

		protected:
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;

			virtual std::string traceName() const;

			bool decodeRaw() const { return true; }
			void decodeUI( std::vector<BYTE> &data );

			USHORT m_initialAddress;
	};

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			struct SofbusTCDescription {
				const char *address;
				USHORT pos;
				USHORT mask;
			};

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			Result startDataAction();
			class SofbusTCIndex : public std::map<std::string,std::pair<USHORT,USHORT> > {
			public:
				SofbusTCIndex( const SofbusTCDescription *d );
			};
			static SofbusTCIndex _sofbusTCIndex;
			void setTCValues();

			DataMap m_dataMap;
			SummaryMap m_summaryMap;

			ActionGetControlTable::Ptr m_actionGetControlTable;
			ActionReadUI_I::Ptr m_actionReadUI_I;
			ActionReadUI_B::Ptr m_actionReadUI_B;
			ActionReadModbusData::Ptr m_actionReadModbusData;
			ActionWriteData::Ptr m_actionWriteData;
			ActionReadWriteParams::Ptr m_actionReadWriteParams;
	};

} }

#endif // _SevbusIE_ActionReadData_h_
