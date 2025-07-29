//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventIncomingCall.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "DevIOKit.h"
#include "devio.h"
#include "ActionConnect.h"

namespace DevIO { namespace ICNull2 {


//-----------------------------------------------------------------------------
// class EventConnection
//-----------------------------------------------------------------------------
EventIncomingCall::EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingCallRequest, USHORT iTouche)
	: m_incomingCallRequest( incomingCallRequest )
	, m_iTouche(iTouche)
{
}

void EventIncomingCall::process()
{

	if(m_iTouche-49 < m_incomingCallRequest->usNumberOfEquipmentInterface)// De 1 (49) à 8 (56)
	{
		NotifyStatus(DEVIO_RING_INDICATION);
		NotifyStatus(DEVIO_INCOMING_CALL);
		DevIOAnalyserLogWrite( DevIO::kit::FormatedString("MSG: <<<<<<<< EventIncomingCall for IE (%s) ......>>>>>>>> ") 
		%m_incomingCallRequest->aucEquipmentInterface[m_iTouche-49]);

		SocketNullId socketId(""); // Pas de Call adresse 

		if(Interface::global().channelInterface().usType == DEVIO_LNK_RTC )
		{	
			if(Interface::global().sockets.exist())
			{
				SocketNullAutoErasePtr socket = Interface::global().sockets.findOrCreate( socketId );
				socket->notifyUnsolicitedConnection((PSZ)m_incomingCallRequest->aucEquipmentInterface[m_iTouche-49], m_iTouche);
				socket->setIncomingCall(true);
				socket->setConnected(true);
			}
			else
			{
				DevIOAnalyserError( DevIO::kit::FormatedString("Socket(%s):IncomingCall Impossible , socket already connected")
			% socketId );
				return;
			}
		}

		else
		{
			SocketNullAutoErasePtr socket = Interface::global().sockets.findOrCreate( socketId );
			socket->notifyUnsolicitedConnection((PSZ)m_incomingCallRequest->aucEquipmentInterface[m_iTouche-49], m_iTouche);
			socket->setIncomingCall(true);
			socket->setConnected(true);
		}

	}

	else
	{
		return;
	}

}

void EventIncomingCall::NotifyStatus(int usStatusConnection)
{
	DEVIO_SRV_STATUS sSrvStatus;

	memset(&sSrvStatus,0,sizeof(sSrvStatus));

	// identité de l'objet pour le serveur
	sSrvStatus.sObjectId.hObjectHandle		= Interface::global().handle() ;
	sSrvStatus.sObjectId.usObjectType	= DEVIO_CHANNEL ;
	strcpy((PCHAR)sSrvStatus.sObjectId.aucName, Interface::global().channelInterfaceName().c_str());
	
	sSrvStatus.bHeritage = FALSE ;

	sSrvStatus.sStatus.usChannel = usStatusConnection;

	// et faire suivre au serveur
	DevIOReqSend((PCHAR)Interface::global().serverName().c_str(),DEVIO_RID_STATUS,&sSrvStatus,sizeof(sSrvStatus),
							DEVIO_PRIORITY_MIDLE_LOW);

}


} }
