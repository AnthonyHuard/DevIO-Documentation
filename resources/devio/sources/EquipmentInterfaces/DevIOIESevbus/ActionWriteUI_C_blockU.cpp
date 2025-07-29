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

#include "ActionWriteUI_C_blockU.h"
#include "Equipment.h"
#include "Interface.h"
#include "ModbusSender.h"
#include "UISerializer.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {


ActionWriteUI_C_blockU::ActionWriteUI_C_blockU(Equipment & equipment, USHORT params)
	: Action( equipment )
	, m_parameters( params )
	, m_uiSerializer( m_equipment, 'C' )
{
}

std::string ActionWriteUI_C_blockU::traceName() const
{
	return "writing UI C bloc U";
}

Action::Result ActionWriteUI_C_blockU::start()
{
	m_uiSerializer << UISerializer::BlockU( m_parameters );

	m_uiSerializer.finalize();

	m_actionSendUI.reset( new ActionSendUI(m_equipment, m_uiSerializer) );
	return startSubAction( castDevIOSharedPtr(m_actionSendUI) );
}

Action::Result ActionWriteUI_C_blockU::processEvent(const EventEndSubAction & event)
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
