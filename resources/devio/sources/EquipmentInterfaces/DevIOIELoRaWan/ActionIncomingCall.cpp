//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "stdafx.h"
#include "ActionIncomingCall.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace LoRaWANIE {

ActionIncomingCall::ActionIncomingCall(Equipment & equipment)
	: Action( equipment )
{

}
std::string ActionIncomingCall::traceName() const
{
	return "unsolicited call";
}
void ActionIncomingCall::clean()
{
	Action::clean();
}
Action::Result ActionIncomingCall::start()
{
	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment([%s]): already connected") % m_equipment.id;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment([%s]): unsollicited connection") % m_equipment.id;
		USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_CONNECTION, 
										(PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										(PSZ)m_equipment.id.equipmentAddress.c_str(),
										"");

		if (unsollicitedCallResult != DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment([%s]): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_CONNECTION)")
				% m_equipment.id
				% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
			return Action::Failed;
		}

		m_equipment.setEquipmentRetryMaxAndTimeout(Interface::global().defaultMaxRetry(), Interface::global().defaultTimeout());
		m_equipment.setInactivityTimeout(10);
		m_equipment.setConnected(true);
	}

return Action::Completed;
}

}}