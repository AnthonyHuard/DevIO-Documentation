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

#ifndef _lacbusie_ActionSendUI_F_h_
#define _lacbusie_ActionSendUI_F_h_

#include "ActionSendUI.h"
#include "DevIoKitAutoRequest.h"
#include "UISerializer.h"

namespace DevIO { namespace LacbusIE
{

	class ActionSendUI_F : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionSendUI_F> Ptr;

			ActionSendUI_F(Equipment & equipment);
			USHORT status() const { return m_status; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			USHORT m_status;
			UISerializer m_uiSerializer;

			ActionSendUI::Ptr m_actionSendUI;
	};

} }

#endif // _lacbusie_ActionSendUI_F_h_
