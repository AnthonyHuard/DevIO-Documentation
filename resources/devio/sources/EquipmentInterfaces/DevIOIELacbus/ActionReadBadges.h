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

#ifndef _lacbusie_ActionReadBadges_h_
#define _lacbusie_ActionReadBadges_h_

#include "ActionReadExploitParam.h"
#include "ActionGetControlTable.h"
#include "ActionWriteUI_C_blockA.h"

namespace DevIO { namespace LacbusIE
{

	class ActionReadBadges : public ActionReadExploitParam
	{
		public:
			typedef DevIOSharedPtr<ActionReadBadges> Ptr;

			ActionReadBadges(Equipment & equipment, const char * planningFileName);

			USHORT status() const;

			void setBadge( USHORT info, const std::vector<BYTE> &badge );

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			Result decodeBadges();

			const std::string m_badgesFileName;
			USHORT m_status;

			struct Badge {
				USHORT info;
				std::vector<BYTE> badge;
			};
			typedef std::vector<Badge> BadgeList;
			BadgeList m_badges;

			//action Lacbus
			ActionWriteUI_C_blockA::Ptr m_actionWriteUI_C_blockA;
			ActionGetControlTable::Ptr m_actionGetControlTable;
			ActionReadUI_K::Ptr m_ActionReadUI_K;

	};

} }

#endif // _lacbusie_ActionReadBadges_h_
