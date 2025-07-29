//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 )
#endif

#include "ActionSendUI_F.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "UISerializer.h"

namespace DevIO { namespace LacbusIE {

ActionSendUI_F::ActionSendUI_F(Equipment & equipment)
	: Action(equipment)
	, m_status( DEVIO_OK )
	, m_uiSerializer( m_equipment, 'F' )
{
}

std::string ActionSendUI_F::traceName() const
{
	return "sending UI F";
}

Action::Result ActionSendUI_F::start()
{
	if ( m_equipment.updateTime() )
		m_uiSerializer << UISerializer::BlockH( DevIOTime::now() );

	m_uiSerializer << UISerializer::BlockZ( m_equipment.ackAlarms() );

	m_uiSerializer.finalize();

	m_actionSendUI.reset( new ActionSendUI(m_equipment, m_uiSerializer) );
	return startSubAction( castDevIOSharedPtr(m_actionSendUI) );
}

Action::Result ActionSendUI_F::processEvent(const EventEndSubAction & event)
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
