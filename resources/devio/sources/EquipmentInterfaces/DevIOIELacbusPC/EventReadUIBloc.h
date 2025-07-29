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

#ifndef _LacbusPCie_EventReadUIBloc_h
#define _LacbusPCie_EventReadUIBloc_h

#include "Event.h"
#include "FR1000.h"

namespace DevIO { namespace LacbusPCIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de lecture/écriture de données
	class EventReadUIBloc : public Event
	{
		public:
			EventReadUIBloc(USHORT numRTU,LacbusPCMsg::ProtocoleSousJacent protocol,UIParser::BlockPtr &block,char UItype,DevIOTime &now);
		protected:
			virtual void clean();
			virtual void process();
			void DecodeBlockLacbusBlocB();
			void DecodeBlockLacbusBlocE();
			void DecodeBlockLacbusBlocF();
			void DecodeBlockSofbusUII();
			void DecodeBlockSofbusUIB();
			void DecodeBlockSofbusUIH();
			USHORT m_numRTU;
			LacbusPCMsg::ProtocoleSousJacent	m_protocolSousJacent;
			UIParser::BlockPtr 	m_block;
			char								m_typeUI;
			DevIOTime m_now;
			
	};

} }

#endif