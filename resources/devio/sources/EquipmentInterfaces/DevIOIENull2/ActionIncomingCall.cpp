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
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "ActionConnect.h"
#include "ActionIncomingCall.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"


namespace DevIO { namespace IENull {


// class ActionIncomingCall
ActionIncomingCall::ActionIncomingCall(Equipment & equipment, InfoIncomingCall & infosIncoming, bool connected)
	: Action( equipment )
	, m_infosIncomingcall(infosIncoming)
	, m_connected(connected)

{
}

std::string ActionIncomingCall::traceName() const
{
	return "ActionIncomingCall equipment";
}

void ActionIncomingCall::clean()
{
	Action::clean();
//	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionIncomingCall::start()
{
	if(! m_connected)
	{
		DevIOReqUnsollicitedCall( (PSZ)Interface::global().serverName().c_str(),
								DEVIO_RID_UNSOLLICITED_CONNECTION,
								(PSZ)m_infosIncomingcall.ChannelInterface.c_str(),
								(PSZ)m_infosIncomingcall.channelAdress.c_str(),
								(PSZ)m_infosIncomingcall.EquipmentAdress.c_str(),
								"");
		
		m_equipment.startTimer(1000);
		return StillActive;
	}
	else
	{
		return Completed;
	}

}

Action::Result ActionIncomingCall::processEvent(const EventTimerEquipment & event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n processEvent::ActionIncomingCall ........");
	return Completed;	
}

} }
