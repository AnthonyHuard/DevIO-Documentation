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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251 4503 )
#endif

#include "ActionWriteUI_C_blockA.h"
#include "Equipment.h"
#include "Interface.h"
#include "ModbusSender.h"
#include "UISerializer.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {


ActionWriteUI_C_blockA::ActionWriteUI_C_blockA(Equipment & equipment, bool bConfig)
	: Action( equipment )
	, m_config( bConfig )
	, m_uiSerializer( m_equipment, 'C' )
{
}

std::string ActionWriteUI_C_blockA::traceName() const
{
	if(m_config)
		return "writing UI C bloc A for refresh configuration parameters";
	return "writing UI C bloc A for refresh exploitation parameters";
}

Action::Result ActionWriteUI_C_blockA::start()
{
	m_uiSerializer << UISerializer::BlockA( m_config ? 1 : 2 );

	m_uiSerializer.finalize();

	m_actionSendUI.reset( new ActionSendUI(m_equipment, m_uiSerializer) );
	return startSubAction( castDevIOSharedPtr(m_actionSendUI) );
}

Action::Result ActionWriteUI_C_blockA::processEvent(const EventEndSubAction & event)
{
	if ( m_actionSendUI.get() )
	{
		ActionSendUI::Ptr actionSendUI = m_actionSendUI;
		m_actionSendUI.reset();
		m_status = actionSendUI->status();
	}
	return event.result;
}

} }
