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
#include "TBoxIE/ActionIdent.h"
#include "TBoxIE/Equipment.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/Error.h"
#include "DevIOKitTrace.h"
#include "TComm.h"

namespace DevIO { namespace TBoxIE {


// class ActionIdent
ActionIdent::ActionIdent(Equipment & equipment,  FileAlternateChannelId aAlternateChannelId)
	: Action( equipment )
	, m_AlternateChannelId( aAlternateChannelId )
{
}

std::string ActionIdent::traceName() const
{
	return "identification of equipment";
}

void ActionIdent::clean()
{
	m_TCommLogon2Thread.wait();
	Action::clean();

}

Action::Result ActionIdent::start()
{
									
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.findOrCreate(m_AlternateChannelId);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionIdent not found & not create alternateChannel for:[%s]")%m_AlternateChannelId;
		return Failed;
	}

	hFileInUse = AltChannel->m_hFile;



	m_equipment.nStation = 0; //les fcts de TComm attendent un int!
	
	if(Interface::global().m_dwTimeout)
		AltChannel->setTimeOut((DWORD) Interface::global().m_dwTimeout);

	m_equipment.TboxINFO.cbSize = sizeof(TCOMMINFOEX); //init taille de la reponse de TCommLogon2()

	m_TCommLogon2Thread.start(this, &ActionIdent::processingTCommLogon2);
	AltChannel->m_iRefeq++;
	return StillActive;
}


Action::Result ActionIdent::processEvent(const EventEndFunction & event)
{
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(m_AlternateChannelId);
	if(AltChannel)
	{
		AltChannel->m_iRefeq--;
	}
	
	if(!event.bRet)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nERROR ActionIdent::processEvent=> GETINFO for[%s]")
			% m_equipment.id;										
		return Failed;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionIdent::processEvent=> GETINFO for[%s]") % m_equipment.id;
		m_equipment.traceTboxINFO();

		DevIOReqUnsollicitedCall(   (PSZ) Interface::global().serverName().c_str(),
										 DEVIO_RID_UNSOLLICITED_CONNECTION,
										(PSZ) m_AlternateChannelId.channelInterface.c_str(),
										(PSZ) m_AlternateChannelId.channelAddress.c_str(),
										(PSZ) makeDevioAddress().c_str(),
										(PSZ) m_AlternateChannelId.equipmentCallAddress.c_str());
		
		return Completed;
	}

}

std::string ActionIdent::makeDevioAddress(VOID)
{
	std::ostringstream ssReturn;
	ssReturn << (PSZ) m_equipment.TboxINFO.szStationName << " / " <<  static_cast<USHORT>(m_equipment.TboxINFO.nAddress);

	return ssReturn.str();
}

DWORD ActionIdent::processingTCommLogon2(LPVOID unused)
{
	int nOperation = TCOMM_GETINFO;
	ULONG ulErrorCode=0;
	BOOL bRet=FALSE;
	try{
		bRet = TCommLogon2(hFileInUse,
							m_equipment.nStation,
							NULL,
							0,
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
		new EventEndFunction( m_equipment.id, bRet, ulErrorCode )
		);
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventEndFunction");



	return 0;
}

}}
