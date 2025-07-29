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
   #pragma warning( disable : 4275 4786 4251)
#endif

#include "ActionIdent.h"
#include "ActionCommutTrsII.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"

namespace DevIO { namespace TrsIIIE {

ActionCommutTrsII::ActionCommutTrsII( Equipment &equipment, bool incomingCall )
	: Action( equipment )
	, m_incomingCall(incomingCall)
{
}

std::string ActionCommutTrsII::traceName() const
{
	return "sending Commutation TRSII";
}

Action::Result ActionCommutTrsII::start()
{
	// send trame 1ere trame
	Send send(m_equipment);

//	if(strstr(m_equipment.equipmentCallAddress().c_str(),"-TCP"))
	{
		if( send.sendTrame( "\x1bW06",false ) != DEVIO_OK )
			return Failed;
		m_state = 3;
		m_equipment.startTimer(1000);
	}
	//else
	//{
	//	if( send.sendTrame( "\x01" "15" "\x04", false ) != DEVIO_OK )
	//		return Failed;
	//	m_state = 0;
	//	m_equipment.startTimer(1000);
	//}
	return StillActive;
}

Action::Result ActionCommutTrsII::processEvent(const EventTimerEquipment & event)
{
	Send send(m_equipment);
	switch(m_state)
	{
	case 0:
		if( send.sendTrame( "\x1bW06",false ) != DEVIO_OK )
			return Failed;
		if(m_equipment.getFastConnect())  // Si l'argument ou l'option ""-FASTC"" est présente =====> se connecter rapidement s'il y a pas d'appels entrants
		{
			if(!m_incomingCall)
			{
				m_equipment.startTimer(1000);
				m_equipment.stopTimer();
				return Completed;
			}

			else
			{
				if( send.sendTrame( "\x01" "15" "\x04",false ) != DEVIO_OK )
					return Failed;
				m_equipment.startTimer(1000);
				m_state = 0;
				return StillActive;
			}
		}
		else
		{
			m_equipment.startTimer(1000);
			m_state = 1;
			return StillActive;
		}
		
	case 1:
		if( send.sendTrame( "\x01" "15" "\x04",false ) != DEVIO_OK )
			return Failed;

		m_equipment.startTimer(1000);
		m_state = 2;
		return StillActive;

	case 2:
		if( send.sendTrame( "\x1bW06",false ) != DEVIO_OK )
			return Failed;
		
		m_equipment.startTimer(2000);
		m_state = 3;
		return StillActive;

	case 3:
		return Completed;
	}

	return Failed;
}

Action::Result ActionCommutTrsII::processEvent(const EventChannel & event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n ActionCommutTrsII::processEvent");
	if(event.isDisconnection())
		return Failed;
 
	return StillActive;
}

} }
