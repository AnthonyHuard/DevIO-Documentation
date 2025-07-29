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

#ifndef _SevbusIE_ActionSendUI_h_
#define _SevbusIE_ActionSendUI_h_

#include "Action.h"
#include "UIParser.h"

namespace DevIO { namespace SevbusIE
{

	class UISerializer;

	class ActionSendUI : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionSendUI> Ptr;

			ActionSendUI(Equipment & equipment, UISerializer &uis);
			USHORT status() const { return m_status; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			Action::Result sendNextFrame();

			USHORT m_status;

			USHORT m_lengthRemaining;
			USHORT m_address;

			UISerializer &m_uiSerializer;
	};

} }

#endif // _SevbusIE_ActionSendUI_h_
