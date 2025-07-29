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

#ifndef _lacbusie_ActionReadHistorical_h_
#define _lacbusie_ActionReadHistorical_h_

#include "ActionReadUI.h"
#include "ActionGetControlTable.h"
#include "DevIoKitAutoRequest.h"
#include "UIParser.h"
#include "Equipment.h"

#include <map>
#include <string>

namespace DevIO { namespace LacbusIE
{

	struct LinkKey {
		LinkKey() {}
		LinkKey( Equipment::VariableKind k, USHORT n ) : kind( k ), number( n ) {}
		Equipment::VariableKind kind;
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
			bool hasBlockF() const { return m_hasBlockF; }

		protected:
			void decodeUI( UIParser::Header &header, UIParser::BlockList &blocks );

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;
			const LinkMap &m_linkMap;
			bool m_hasBlockF;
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
			bool m_hasBlockF;
	};

} }

#endif // _lacbusie_ActionReadHistorical_h_
