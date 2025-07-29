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

#ifndef _lacbusie_ActionWriteUI_C_blockA_h_
#define _lacbusie_ActionWriteUI_C_blockA_h_

#include "ActionReadWriteData.h"
#include "ActionSendUI.h"
#include "UISerializer.h"

namespace DevIO { namespace LacbusIE
{

	class ActionWriteUI_C_blockA : public Action {
		public:
			typedef DevIOSharedPtr<ActionWriteUI_C_blockA> Ptr;

			ActionWriteUI_C_blockA(Equipment & equipment,bool bConfig);
			USHORT status() const { return m_status; }
			bool isConfig() const { return m_config; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			bool m_config;
			USHORT m_status;
			UISerializer m_uiSerializer;

			ActionSendUI::Ptr m_actionSendUI;
	};
} }

#endif // _lacbusie_ActionWriteData_h_
