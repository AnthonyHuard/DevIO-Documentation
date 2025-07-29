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
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "TBoxIE/EventEndFunction.h"
#include "TBoxIE/ActionDisconnect.h"
#include "TBoxIE/Equipment.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/Error.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace TBoxIE {

// class ActionSlaveIncomingCall
ActionChannelDisconnection::ActionChannelDisconnection(Equipment & equipment,std::string achannelInterface)
	: Action( equipment )	
{
	m_channelInterface.append(achannelInterface);
}
std::string ActionChannelDisconnection::traceName() const
{
	return "Channel Disconnection";
}
Action::Result ActionChannelDisconnection::start()
{
	DevIOReqUnsollicitedCall(	(PSZ)   Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										(PSZ) m_channelInterface.c_str(),
										(PSZ) m_equipment.id.equipmentAddress.c_str(),
										"",
										(PSZ) m_equipment.id.equipmentCallAddress.c_str());
	return Completed;
}
// class ActionSlaveDcnx
ActionSlaveDcnx::ActionSlaveDcnx(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionSlaveDcnx::traceName() const
{
	return "Disconnecting SLAVE equipment";
}

void ActionSlaveDcnx::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionSlaveDcnx::start()
{
	m_equipment.setConnected(false);
	while(!m_equipment.m_UnsollDatas.empty())
	{
		std::set <DEVIO_SRV_READ>::iterator itUnsolData;
		itUnsolData = m_equipment.m_UnsollDatas.begin();
		m_equipment.sendUnsollData(*itUnsolData);
		m_equipment.m_UnsollDatas.erase(itUnsolData);		
	}	
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Completed;
}

Action::Result ActionSlaveDcnx::processEvent(const EventEndSubAction & event)
{


	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): BUG") % m_equipment.id ;
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
}
// class ActionDisconnect
ActionDisconnect::ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionDisconnect::traceName() const
{
	return "disconnecting equipment";
}

void ActionDisconnect::clean()
{
	m_TCommLogon2Thread.wait();
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionDisconnect::start()
{
	FileAlternateChannelId AlternateChannelId(	m_connectRequest->sHeader.aucChannelInterface,
												m_connectRequest->sHeader.aucChannelAddress,
												m_connectRequest->sEquipment[0].aucEquipmentCallAddress);

	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(AlternateChannelId);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionConnect not found & not create alternateChannel for:[%s]")%AlternateChannelId;
		m_equipment.setConnected(false);
		return Failed;
	}

	if ( !m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already disconnected") % m_equipment.id ;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		AltChannel->m_iRefeq--;
		return Completed;
	}

	hFileInUse = AltChannel->m_hFile;

	m_equipment.TboxINFO.cbSize = sizeof(TCOMMINFOEX); //init taille de la reponse de TCommLogon2()

	m_TCommLogon2Thread.start(this, &ActionDisconnect::processingTCommLogon2);
	
	
	return StillActive;
}

Action::Result ActionDisconnect::processEvent(const EventEndFunction & event)
{
	FileAlternateChannelId AlternateChannelId(	m_connectRequest->sHeader.aucChannelInterface,
												m_connectRequest->sHeader.aucChannelAddress,
												m_connectRequest->sEquipment[0].aucEquipmentCallAddress);
	
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(AlternateChannelId);
	if(AltChannel)
	{
		AltChannel->m_iRefeq--;
	}

	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	if(!event.bRet)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nERROR ActionDisconnect::processEvent=> LOGOFF for[%s]")% m_equipment.id;	
		return Failed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionDisconnect::processEvent=> LOGOFF OK for[%s]") % m_equipment.id;
		return Completed;
	}

}

DWORD ActionDisconnect::processingTCommLogon2(LPVOID unused)
{
	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		bRet = TCommLogon2(hFileInUse,
							m_equipment.nStation,
							m_equipment.strUserName.c_str(),
							m_equipment.nPassword,
							TCOMM_LOGOFF,
							&(m_equipment.TboxINFO),
							m_equipment.bPSTN);
		if(!bRet)
		{ 
			ulErrorCode = GetLastError();
			throw ErrorTComm( ulErrorCode, "for TCommLogon2 CTX[%s]" )% m_equipment.id;
		}
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n%s") % e;
	}

	Interface::global().eventManager.pushEvent(
		new EventEndFunction( m_equipment.id, bRet, ulErrorCode)
		);
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventEndFunction");
	return 0;
}

} }
