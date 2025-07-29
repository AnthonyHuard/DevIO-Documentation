//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "ActionIncomingRemoteConnect.h"

namespace DevIO { namespace JsonMQTTIE {

ActionIncomingRemoteConnect::ActionIncomingRemoteConnect(Equipment& equipment, bool connect)
	: Action( equipment )
	, m_connect( connect)
{
}

std::string ActionIncomingRemoteConnect::traceName() const
{
	return "incoming remote connect/disconnect";
}

Action::Result ActionIncomingRemoteConnect::start()
{
	if(m_connect) // connect
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment([%s]): unsollicited connection") % m_equipment.id;
		USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall( (PSZ)Interface::global().serverName().c_str(),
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
		}
	}
	else // disconnect
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment([%s]): unsollicited disconnection") % m_equipment.id;
		USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall2( (PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										(PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										(PSZ)m_equipment.id.equipmentAddress.c_str(),
										"",
										(PSZ)Interface::global().internalName().c_str());

		if (unsollicitedCallResult != DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
				% m_equipment.id
				% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
		}
	}

	return Completed;
}
}}