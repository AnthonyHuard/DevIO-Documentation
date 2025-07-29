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

#ifndef _SevbusIE_ActionWriteUI_C_blockU_h_
#define _SevbusIE_ActionWriteUI_C_blockU_h_

#include "ActionReadWriteData.h"
#include "ActionSendUI.h"
#include "UISerializer.h"

namespace DevIO { namespace SevbusIE
{

	class ActionWriteUI_C_blockU : public Action {
		public:
			typedef DevIOSharedPtr<ActionWriteUI_C_blockU> Ptr;

			ActionWriteUI_C_blockU(Equipment & equipment, USHORT params);
			USHORT status() const { return m_status; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			USHORT m_status;
			USHORT m_parameters;
			UISerializer m_uiSerializer;

			ActionSendUI::Ptr m_actionSendUI;
	};
} }

#endif // _SevbusIE_ActionWriteUI_C_blockU_h_
