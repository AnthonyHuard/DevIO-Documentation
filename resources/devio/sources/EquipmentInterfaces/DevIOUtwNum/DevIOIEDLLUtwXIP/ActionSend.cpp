//-----------------------------------------------------------------------------
//                                                                            |
//								  TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "ActionSend.h"
#include "EventChannel.h"
#include "EventTimer.h"
#include "Equipment.h"
#include "UtwXIP.hpp"
#include "DevIOKitTrace.h"

#include <boost/shared_array.hpp>

#define	XIP_LPDU_OFFSET_INVOLKED	 0	  // 2 bytes  3
#define XIP_LPDU_OFFSET_PROTOCOL_ID	 2	  // 2 bytes  5
#define XIP_LPDU_OFFSET_LEN_DATA	 4	  // 2 bytes  7
#define	XIP_LPDU_OFFSET_DST_IDX		 6	  // 1 byte	  9
#define	XIP_LPDU_OFFSET_NPDU_TYPE	 7	  // 1 byte	  10
#define XIP_LPDU_OFFSET_SENDER_ADDR	 8	  // 2 bytes  11
#define XIP_LPDU_OFFSET_DESTI_ADDR	 10	  // 2 bytes  13
#define XIP_LPDU_LEN				 12//12+1  // 15

#define PROTOCOL_UNITE				0x01
#define UTE_V2						0xf9
#define UTE_LVL_ADDR_5				"LVL5"

#define XIP_TYPE_LVL_ADDR_FIVE		5				
#define XIP_TYPE_LVL_ADDR_SIX		8

VOID UTWFillAddrStatNetGate(UCHAR *pucFrame, PUSHORT pusLenOffSetReq,
							const char* pucAddrStation, const char* pucEquipParam, UCHAR ucGate);


// class ActionSend
ActionSend::ActionSend(Equipment & equipment, AutoRequest<DEVIOIEDLLSENDRECEIVE> request, HANDLE e, PUSHORT pError)
	: Action( equipment )
	, m_request( request )
	, m_event( e )
	, m_pError( pError )
{
}

std::string ActionSend::traceName() const
{
	return "sending data";
}

void ActionSend::clean()
{
	Action::clean();

	if (m_pError)
		*m_pError = DEVIO_NO_OK;
	if (m_event)
		SetEvent( m_event );
}

Action::Result ActionSend::start()
{
	Message msg;

	msg.data.resize(12);

	msg.data[XIP_LPDU_OFFSET_INVOLKED] = 0x00;
	msg.data[XIP_LPDU_OFFSET_INVOLKED+1] = 0x00;

	//Protocol ID
	//01 UNITE ; 02 XIP
	msg.data[XIP_LPDU_OFFSET_PROTOCOL_ID] = 0x00;
	msg.data[XIP_LPDU_OFFSET_PROTOCOL_ID+1] = PROTOCOL_UNITE;

	//Dst IDX
	msg.data[XIP_LPDU_OFFSET_DST_IDX] = 0x00;
	msg.data[XIP_LPDU_OFFSET_DST_IDX+1] = 0x00;

	//Type : 0-14 reservé. 15 NPDU DATA
	msg.data[XIP_LPDU_OFFSET_NPDU_TYPE] = 0xf0;

	if( strstr( (char *)m_request->aucEquipmentParameters, UTE_LVL_ADDR_5) != 0 )
	{
		msg.data[XIP_LPDU_OFFSET_NPDU_TYPE] += 0x01;
	}
	else
		msg.data[XIP_LPDU_OFFSET_NPDU_TYPE] += 0x00;

	USHORT usLenOffSetReq;

#if (_MSC_VER >= 1600)
	UTWFillAddrStatNetGate(msg.data.data(), &usLenOffSetReq,
		m_equipment.address.c_str(), m_equipment.parameters.c_str(), m_request->byIdQuestionReponse);

#else
	UTWFillAddrStatNetGate(msg.data.begin(), &usLenOffSetReq,
		m_equipment.address.c_str(), m_equipment.parameters.c_str(), m_request->byIdQuestionReponse);
#endif

	UCHAR mid = msg.data[XIP_LPDU_OFFSET_SENDER_ADDR + 1];
	std::pair<MessageMap::iterator,bool> r = m_equipment.messages.insert( std::make_pair( mid, msg ) );
	if (!r.second)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n XIP Another pending send") ;
		return Failed;
	}

	Message& message = r.first->second;

	message.data[XIP_LPDU_OFFSET_LEN_DATA]   = UtwXIP::EndianHelper::fromLittleWord( m_request->usPDULen + XIP_LPDU_LEN - XIP_LPDU_OFFSET_DST_IDX ).bigLowByte();
	message.data[XIP_LPDU_OFFSET_LEN_DATA+1] = UtwXIP::EndianHelper::fromLittleWord( m_request->usPDULen + XIP_LPDU_LEN - XIP_LPDU_OFFSET_DST_IDX ).bigHighByte();

	USHORT i;
	for ( i = 0; i < m_request->usPDULen; ++i )
		message.data.push_back( m_request->aucPDU[ i ] );

	boost::shared_array<char> frame( new char[message.data.size() * 3 + 1] );
	for ( i = 0; i < message.data.size(); ++i )
	{
		sprintf( frame.get() + (i*3), "%02.2x ", message.data[i] );
	}
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n %s", frame.get());

#if (_MSC_VER >= 1600)
	USHORT erreur = DevIOLnkSend((PSZ)m_request->aucChannelInterface,
		(PSZ)m_request->aucChannelAddress,
		(PSZ)m_request->aucEquipmentCallAddress,
		DEVIO_RID_SEND_WITH_NO_ACK,
		message.data.size(),
		message.data.data(),
		m_request->ulControlFlag);

#else
	USHORT erreur = DevIOLnkSend((PSZ)m_request->aucChannelInterface,
		(PSZ)m_request->aucChannelAddress,
		(PSZ)m_request->aucEquipmentCallAddress,
		DEVIO_RID_SEND_WITH_NO_ACK,
		message.data.size(),
		message.data.begin(),
		m_request->ulControlFlag);
#endif

	if ( erreur == DEVIO_OK )
	{
		unsigned long len = sizeof( DEVIOIEDLLSENDRECEIVE );

		message.request = (PDEVIOIEDLLSENDRECEIVE)DevIOMemAlloc( sizeof( DEVIOIEDLLSENDRECEIVE ) );
		::memcpy( message.request, m_request, len );
		message.retry = 1;

		UtwXIP::global()->allocAndStartTimer( m_equipment, message, m_equipment.id, mid );
	}
	else
	{
		message.request = m_request; // Réutilisation temporaire de la requete initiale
		UtwXIP::global()->signalClientAndEraseMessage( m_equipment, --m_equipment.messages.end(), DEVIO_SYSTEM_ERROR );
		message.request = 0; // à ne pas déallouer dans le destructeur car elle n'est pas à nous
	}

	return StillActive;
}

Action::Result ActionSend::processEvent(const EventChannel & event)
{
	if (UtwXIP::global()->processEventData( m_equipment, event.m_source.c_str(), event.m_eventData ))
		return StillActive;

	return Completed;
}

Action::Result ActionSend::processEvent(const EventTimer & event)
{
	if (UtwXIP::global()->timerHandler( event.m_channelAddress, event.m_callAddress, event.m_socket, event.m_mid ))
		return StillActive;

	return Failed;
}
