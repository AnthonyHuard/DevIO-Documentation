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
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "TBoxIE/EventEndFunction.h"
#include "TBoxIE/ActionConnect.h"
#include "TBoxIE/Equipment.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/Error.h"
#include "DevIOKitTrace.h"
#include "TComm.h"

namespace DevIO { namespace TBoxIE {

// class ActionSlaveIncomingCall
ActionSlaveIncomingCall::ActionSlaveIncomingCall(Equipment & equipment,std::string achannelInterface)
	: Action( equipment )	
{
	m_channelInterface.append(achannelInterface);
}
std::string ActionSlaveIncomingCall::traceName() const
{
	return "Incoming Call mode Slave";
}
Action::Result ActionSlaveIncomingCall::start()
{
	m_equipment.setConnected(true);
	DevIOReqUnsollicitedCall(	(PSZ)   Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_CONNECTION,
										(PSZ) m_channelInterface.c_str(),
										(PSZ) m_equipment.id.equipmentAddress.c_str(),
										"",
										(PSZ) m_equipment.id.equipmentCallAddress.c_str());
	return Completed;
}

// class ActionSlaveCnx
ActionSlaveCnx::ActionSlaveCnx(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionSlaveCnx::traceName() const
{
	return "connecting SLAVE equipment";
}

void ActionSlaveCnx::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionSlaveCnx::start()
{
	m_equipment.EqAddWhenSlave = std::string(reinterpret_cast<const char *> (m_connectRequest->sEquipment[0].aucAddress));
	m_equipment.setConnected(true);
	while(!m_equipment.m_UnsollDatas.empty())
	{
		std::set <DEVIO_SRV_READ>::iterator itUnsolData;
		itUnsolData = m_equipment.m_UnsollDatas.begin();
		m_equipment.sendUnsollData(*itUnsolData);
		m_equipment.m_UnsollDatas.erase(itUnsolData);		
	}	
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionSlaveCnx::processEvent(const EventEndSubAction & event)
{


	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): BUG") % m_equipment.id ;
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
}
// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	m_TCommLogon2Thread.wait();
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::start()
{
	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}
	//recherche ou création du alternate channel
	FileAlternateChannelId AlternateChannelId(	m_connectRequest->sHeader.aucChannelInterface,
												m_connectRequest->sHeader.aucChannelAddress,
												m_connectRequest->sEquipment[0].aucEquipmentCallAddress);
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.findOrCreate(AlternateChannelId);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionConnect not found & not create alternateChannel for:[%s]")%AlternateChannelId;
		return Failed;
	}
	AltChannel->SetConnect();
	hFileInUse = AltChannel->m_hFile;


	// Maj des paramètres de l'équipement
	if ( !m_equipment.setEquipmentParameters(m_connectRequest->sEquipment[0].aucParameters) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionConnect error in parameters %s") % m_connectRequest->sEquipment[0].aucParameters;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	ULONG ulStation;
	std::string eqAddress = (PCSTR) m_connectRequest->sEquipment[0].aucAddress;
	if(!Interface::global().parameters[ Interface::ParamIeJbusAddress ]
		.in( eqAddress.c_str() )
		.getValue( ulStation) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionConnect not found nStation in %s") % eqAddress;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}
	else
	{
		if(ulStation > 255)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionConnect invalid nStation=%d") % ulStation;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}
		else
		{
			m_equipment.nStation = (int) ulStation; //les fcts de TComm attendent un int!
		}

	}	
	if(m_connectRequest->sEquipment[0].ulTimeOut)
		AltChannel->setTimeOut((DWORD) m_connectRequest->sEquipment[0].ulTimeOut);// time out réponse
	else if(Interface::global().m_dwTimeout)
		AltChannel->setTimeOut((DWORD) Interface::global().m_dwTimeout);

	m_equipment.TboxINFO.cbSize = sizeof(TCOMMINFOEX); //init taille de la reponse de TCommLogon2()
	m_state = e_WaitingGetInfo;

	m_TCommLogon2Thread.start(this, &ActionConnect::processingTCommLogon2);
	AltChannel->m_iRefeq++;
	return StillActive;
}

Action::Result ActionConnect::processEvent(const EventEndSubAction & event)
{


	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): BUG") % m_equipment.id ;
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
}
Action::Result ActionConnect::processEvent(const EventEndFunction & event)
{
	if(!event.bRet)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nERROR ActionConnect::processEvent=> LOGON for[%s]")
			% m_equipment.id;
		FileAlternateChannelId AlternateChannelId(	m_connectRequest->sHeader.aucChannelInterface,
												m_connectRequest->sHeader.aucChannelAddress,
												m_connectRequest->sEquipment[0].aucEquipmentCallAddress);
		FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(AlternateChannelId);
		if(AltChannel)
		{
			AltChannel->m_iRefeq--;
		}	
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if(m_state == e_WaitingGetInfo)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionConnect::processEvent=> GETINFO for[%s]") % m_equipment.id;
		m_equipment.traceTboxINFO();
		m_state = e_WaitingLogon;
		m_TCommLogon2Thread.start(this, &ActionConnect::processingTCommLogon2);
		return StillActive;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionConnect::processEvent=> LOGON OK for[%s]") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		m_equipment.setConnected(true);
		return Completed;
	}

}

DWORD ActionConnect::processingTCommLogon2(LPVOID unused)
{
	int nOperation = TCOMM_LOGON;
	if(m_state == e_WaitingGetInfo)
	{
		nOperation = TCOMM_GETINFO; //strUserName & nPassword ignored, 
	}
	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		bRet = TCommLogon2(hFileInUse,
							m_equipment.nStation,
							m_equipment.strUserName.c_str(),
							m_equipment.nPassword,
							nOperation,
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
		new EventEndFunction( m_equipment.id, bRet , ulErrorCode )
		);
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventEndFunction");



	return 0;
}

}}
