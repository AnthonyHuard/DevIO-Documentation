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

#ifndef _SevbusIE_ActionReadHistorical_h_
#define _SevbusIE_ActionReadHistorical_h_

#include "ActionReadUI.h"
#include "ActionGetControlTable.h"
#include "DevIoKitAutoRequest.h"
#include "UIParser.h"
#include "Equipment.h"

#include <map>
#include <string>

namespace DevIO { namespace SevbusIE
{

	struct LinkKey {
		LinkKey() {}
		LinkKey( Equipment::VariableKind k, USHORT n ) : kind( k ), number( n ) {}
		LinkKey( Equipment::SummaryVariableKind k, USHORT n ) : kind( k ), number( n ) {}
		int kind;
		USHORT number;
		bool operator<( const LinkKey &r ) const {
			if ( kind < r.kind ) return true;
			if ( kind > r.kind ) return false;
			return number < r.number;
		}
	};
	struct LinkData {
		USHORT index;
		std::string block;
	};
	typedef std::map<LinkKey, LinkData> LinkMap;

	class ActionReadUI_H : public ActionReadUI {
		public:
			typedef DevIOSharedPtr<ActionReadUI_H> Ptr;

			ActionReadUI_H(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, const LinkMap &linkMap);

		protected:
			ActionReadUI_H(Equipment & equipment, const char *allowedBlocks, BYTE uiType, USHORT address, USHORT len, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, const LinkMap &linkMap);
			void decodeUI( UIParser::Header &header, UIParser::BlockList &blocks );

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;
			const LinkMap &m_linkMap;
	};

	class ActionReadUI_BH : public ActionReadUI_H {
		public:
			typedef DevIOSharedPtr<ActionReadUI_BH> Ptr;

			ActionReadUI_BH(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, const LinkMap &linkMap);

		protected:
			void decodeUI( UIParser::Header &header, UIParser::BlockList &blocks );
			void decodeBlocks_ab( UIParser::BlockPtr block );
			void decodeBlocks_AB( UIParser::BlockPtr block );
			void decodeBlocks_CF( UIParser::BlockPtr block );
			void decodeBlocks_DG( UIParser::BlockPtr block );
			void decodeBlocks_EH( UIParser::BlockPtr block );
			void decodeBlocks_mno( UIParser::BlockPtr block );
			template<class T>
			void setRecord(Equipment::SummaryVariableKind vk, USHORT n, T f, const DevIOTime& time)
			{
				_DEVIO_HISTO_RECORD record;
				memset( &record, 0, sizeof record );

				record.usState = record.usFreeState = DEVIO_OK;

				LinkKey lk(vk, n);
				LinkMap::const_iterator ii = m_linkMap.find(lk);
				if (ii != m_linkMap.end())
				{
					DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ ii->second.index ];

					std::string address = Equipment::formatSummaryAddress(vk, n);
					address.copy( (PSZ)record.aucDataAddress, DEVIO_LEN_ADDRESS );

					object.sTime = time;
					memcpy(&record.sValue, &f, sizeof(T));
					record.sTime = time;
					record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					ii->second.block.copy( (PSZ)record.aucBlocAddress, DEVIO_LEN_ADDRESS );
					record.usObjectType = m_historicalRequest->sObject[ ii->second.index ].usType;

					DevIOSetHistoricalRecord( m_historicalHandle, record );
				}
			}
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
			bool getItemParameters(const DEVIO_SRV_OBJECT & historicalItem);
			void setState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;
			LinkMap m_linkMap;

			ActionGetControlTable::Ptr m_actionGetControlTable;
			ActionReadUI_H::Ptr m_actionReadUI_H;
			ActionReadUI_BH::Ptr m_actionReadUI_BH;
	};

} }

#endif // _SevbusIE_ActionReadHistorical_h_
