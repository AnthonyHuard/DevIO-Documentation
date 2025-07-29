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

#ifndef _lacbusie_ActionWriteBadges_h_
#define _lacbusie_ActionWriteBadges_h_

#include "ActionSendUI.h"
#include "UISerializer.h"
#include <fstream>

namespace DevIO { namespace LacbusIE
{

	class ActionWriteBadges;

	class ActionWriteUI_C_b : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionWriteUI_C_b> Ptr;

			ActionWriteUI_C_b(Equipment & equipment, ActionWriteBadges &actionWriteBadges );
			USHORT status() const { return m_status; }

		protected:			
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			USHORT m_status;
			ActionWriteBadges &m_actionWriteBadges;
			UISerializer m_uiSerializer;

			ActionSendUI::Ptr m_actionSendUI;
	};

	class ActionWriteBadges : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionWriteBadges> Ptr;

			ActionWriteBadges(Equipment & equipment, const char * badgesFileName);

			const UISerializer::BlockbL::BadgeList &getBadges() { return m_badges; }

			USHORT status() const;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			bool parseAll( std::istream &is );

			const std::string m_badgesFileName;
			USHORT m_status;
			UISerializer::BlockbL::BadgeList m_badges;

			ActionWriteUI_C_b::Ptr m_actionWriteUI_C_b;
	};

} }

#endif // _lacbusie_ActionWriteBadges_h_
