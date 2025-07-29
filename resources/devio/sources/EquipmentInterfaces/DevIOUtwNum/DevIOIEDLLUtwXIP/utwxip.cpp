
#pragma warning( disable: 4786 4275 4251 )

#include "utwxip.hpp"
#include "DevIOCreateThread.h"

#include <boost/shared_array.hpp>

#include "EventChannel.h"
#include "EventTimer.h"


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


/**
 * classes pour permettre le lancement d'une fonction membre en thread
 **/
class ThreadFunction {
	public:
		virtual ~ThreadFunction () {}
		virtual void run () = 0;
		virtual ThreadFunction *copy () = 0;
};

template<class T>
class ThreadFn : public ThreadFunction {
	public:
		ThreadFn( T &o, void (T::*f)(void) ) : obj( o ), fct( f ) {}
		ThreadFn( const ThreadFn &r ) : obj( r.obj ), fct( r.fct ) {}
		void run () { (obj.*fct)(); }
		ThreadFunction *copy () { return new ThreadFn( *this ); }
	private:
		T &obj;
		void (T::*fct)(void);
};

static DWORD WINAPI startThread( void *pFct )
{
	ThreadFunction *fonction = (ThreadFunction *)pFct;
	fonction->run();
	delete fonction;
	return 0;
}

/** fin des classes de thread **/

UtwXIP::UtwXIP()
{
	receive_cb = 0;
	hRecThread = 0;
}

UtwXIP::~UtwXIP()
{
	CloseHandle( hRecThread );
}

USHORT UtwXIP::initialize( PDEVIOIEDLLINIT request )
{
	internalName = (char *)request->aucInternalName;
	serverName = (char *)request->aucServerName;
	arguments = (char *)request->psInitialisation->sEquipmentInterface.aucArguments;
	receive_cb = request->CallBackReceive;

	eventManager.startEventProcessing();

	DWORD thid;
//	if(!(request->IeTransmitReceive))
	{
		ThreadFn<UtwXIP> threadFn1( *this, &UtwXIP::receiveThread );
		hRecThread = DevIOCreateThread( 0, 0, startThread, threadFn1.copy(), 0, &thid );
	}

	return DEVIO_OK;
}

bool UtwXIP::connect( const EquipmentId &key, const char *address, const char *parameters, ULONG to, USHORT retry )
{
	bool ret = false;
	ScopedLock lock( mutexEquipments );

	EquipmentInListPtr equipment = equipments.findOrCreate(key);

	equipment->timeout = to;
	equipment->maxRetry = retry;
	equipment->address = address;
	equipment->parameters = parameters;

	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nConnect equipment %s - socket %lu", address, key.socket );

	return true;
}

USHORT UtwXIP::connect( DEVIO_SRV_EQUIPMENT &equip, DEVIO_SRV_HEADER &header, ULONG ulSocket )
{
	if ( connect( EquipmentId( (const char *)header.aucChannelAddress, (const char *)equip.aucEquipmentCallAddress, ulSocket ),
					(const char *)equip.aucAddress, (const char *)equip.aucParameters, equip.ulTimeOut, equip.usMaxRetry ) )
	{
		// l'équipement est enregistré sur ce canal 
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n XIP connection for <%s><%s> on <%s><%s> socket <%lu>", 
											equip.aucEquipmentCallAddress,
											equip.aucAddress,
											header.aucChannelInterface,
											header.aucChannelAddress,
											ulSocket );			
	}
	equip.sStatus.iFreeCodification = (INT)DEVIO_OK;
	equip.sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return DEVIO_OK;
}

USHORT UtwXIP::disconnect( DEVIO_SRV_EQUIPMENT &equip, DEVIO_SRV_HEADER &header, ULONG ulSocket )
{
	ScopedLock lock( mutexEquipments );

	EquipmentId key( (const char *)header.aucChannelAddress, (char *)equip.aucEquipmentCallAddress, ulSocket );
	EquipmentInListPtr equipment = equipments.find( key );
	if ( equipment.get() )
	{
		MessageMap::iterator mi = equipment->messages.begin();
		while ( mi != equipment->messages.end() )
		{
			if ( mi->second.request )
				mi->second.request->usPDULen = 0;
			signalClientAndEraseMessage( *equipment, mi++, DEVIO_EQUIPMENT_DISCONNECTION, DEVIO_DISCONNECTION );
		}
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDisconnect equipment %s", equipment->address.c_str() );
		equipments.erase( key );
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n XIP <%s> Disconnexion ",equip.aucAddress) ;
	}
	equip.sStatus.iFreeCodification = (INT)DEVIO_OK;
	equip.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return DEVIO_OK;
}

USHORT UtwXIP::updateEquipmentAddress(PSZ szChannelInterface,
										   PSZ szChannelAddress,
										   PSZ szEquipmentCallAddress,
										   PSZ szCurrentEquipmentAddress,
										   PSZ szNewEquipmentAddress)
{
	USHORT erreur = DEVIO_NOT_FOUND;

	ScopedLock lock( mutexEquipments );

	for ( Equipments::iterator eqi = equipments.begin(); eqi != equipments.end(); ++eqi )
	{
		if ( eqi->first.callAddress == szEquipmentCallAddress || eqi->first.channelAddress == szChannelAddress )
		{
			// Mise à jour de l'adresse
			eqi->second->address = szNewEquipmentAddress;
			erreur = DEVIO_OK;
		}
	}

	return erreur;
}

void UtwXIP::signalClientAndEraseMessage( Equipment& equipment, MessageMap::iterator &mit, USHORT sEquip, USHORT sChannel )
{
	PDEVIOIEDLLSENDRECEIVE request;
	{
		ScopedLock lock( mutexEquipments );

		request = mit->second.request;
		mit->second.request = 0; // Ne pas désallouer la requête tant qu'elle n'est pas transmise

		equipment.messages.erase( mit );
		if ( equipment.currentMessage() == mit )
		equipment.clearCurrentMessage();
	} // Relachement du lock avant d'appeler la callback

	request->psServerDevIORequest->sStatus.usEquipment = sEquip;
	request->psServerDevIORequest->sStatus.usEquipmentInterface = DEVIO_OK;
	request->psServerDevIORequest->sStatus.usChannelInterface = DEVIO_OK;
	request->psServerDevIORequest->sStatus.usChannel = sChannel;

	receive_cb( request );
	DevIOMemFree( (PCHAR)request );
}

bool UtwXIP::timerHandler( const std::string &channelAddress, const std::string &callAddress, ULONG s, UCHAR mid )
{
	bool ret = false;
	ScopedLock lock( mutexEquipments );

	DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: XIP Time Out " );

	EquipmentInListPtr equipment = equipments.find( EquipmentId( channelAddress, callAddress, s ) );
	if ( equipment.get() )
	{
		MessageMap::iterator mi = equipment->messages.find( mid );
		if ( mi != equipment->messages.end() )
		{
			Message &message = mi->second;
			if ( message.retry < equipment->maxRetry )
			{

#if (_MSC_VER >= 1600)
				USHORT erreur = DevIOLnkSend((PSZ)message.request->aucChannelInterface,
					(PSZ)message.request->aucChannelAddress,
					(PSZ)message.request->aucEquipmentCallAddress,
					DEVIO_RID_SEND_WITH_NO_ACK,
					message.data.size(),
					message.data.data(),
					0L);

#else
				USHORT erreur = DevIOLnkSend((PSZ)message.request->aucChannelInterface,
					(PSZ)message.request->aucChannelAddress,
					(PSZ)message.request->aucEquipmentCallAddress,
					DEVIO_RID_SEND_WITH_NO_ACK,
					message.data.size(),
					message.data.begin(),
					0L );
#endif

				if ( erreur == DEVIO_OK )
				{
					message.retry += 1;
					DevIOTimerStart( message.timerId, false, equipment->timeout );
					ret = true;
				}
				else
				{
					signalClientAndEraseMessage( *equipment, mi, DEVIO_SYSTEM_ERROR );
				}
			}
			else
			{
				signalClientAndEraseMessage( *equipment, mi, DEVIO_MAX_ECHANGES );
			}
		}
		else
		{
			DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: Timeout on unknown message : '%s'", channelAddress.c_str() );
		}
	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: Timeout on unknown equipment '%s'", channelAddress.c_str() );
	}
	return ret;
}

void UtwXIP::timerHandler( USHORT tid )
{
	eventManager.pushEvent( new EventTimer( timerCookies[ tid ].channelAddress, timerCookies[ tid ].callAddress, timerCookies[ tid ].socket, timerCookies[ tid ].mid ) );
//	timerHandler( timerCookies[ tid ].channelAddress, timerCookies[ tid ].callAddress, timerCookies[ tid ].socket, timerCookies[ tid ].mid );
}

static void ModbusTimerHandler( USHORT usTimerHandle, PVOID pvCtxtTimer )
{
	static_cast<UtwXIP *>( pvCtxtTimer )->timerHandler( usTimerHandle );
}

void UtwXIP::allocAndStartTimer( Equipment& equipment, Message &message, const EquipmentId &key, UCHAR mid )
{
	if ( !message.timerOk )
	{
		DevIOTimerAlloc( ModbusTimerHandler, &message.timerId, 10, this );
		message.timerOk = true;
		timerCookies[ message.timerId ] = TimerCookie( key, mid );
	}
	else
	{
		DevIOTimerStop( message.timerId );
	}
	DevIOTimerStart( message.timerId, false, equipment.timeout );
}


// prefixes réservés à l'adressage standard avec spécification de l'adresse complète de 
// niveau réseau. Prefixes utilisés dans devIo Studio
//Sender
#define  UTW_PREFIXE_CONF_SEND_NET			"S_NET"	
#define  UTW_PREFIXE_CONF_SEND_STAT			"S_STAT"	
#define  UTW_PREFIXE_CONF_SEND_GATE			"S_GATE"
//Desti
#define  UTW_PREFIXE_CONF_DEST_NET			"D_NET"	
#define  UTW_PREFIXE_CONF_DEST_STAT			"D_STAT"	
#define  UTW_PREFIXE_CONF_DEST_GATE			"D_GATE"

#define  UTW_PREFIXE_CONF_SEND_MODULE		"S_MOD"	
#define  UTW_PREFIXE_CONF_SEND_CHANNEL		"S_CHA"

#define  UTW_PREFIXE_CONF_DEST_MODULE		"D_MOD"	
#define  UTW_PREFIXE_CONF_DEST_CHANNEL		"D_CHA"	

#define	 VAL_MAX_NETWORK_GATE			 15 

VOID UTWFillAddrStatNetGate(UCHAR *pucFrame, PUSHORT pusLenOffSetReq,
							const char* pucAddrStation, const char* pucEquipParam, UCHAR ucGate)
{
PCCH	 pcStr;
USHORT	 usBytExt = 0;

	// Spécification de l'adressage réseau....(Réseau, station, porte, module, voie)
	//	  Sender Adr (2 bytes)			  Destination Adr (2 bytes)
	//	 Station Number(1 byte)		Network number(4 bits) Gate number(4 bits)
/*
    //Adr liaison
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_ADR))
        pucFrame[UTW_LPDU_OFFSET_ADR_LIAISON]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_ADR));
    else
        pucFrame[UTW_LPDU_OFFSET_ADR_LIAISON] = 0x64;
*/
	//* ADDR SENDER

	//Adr station sender
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_SEND_STAT))
        pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_STAT));
    else
        pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR] = (char)0xFE;

	//Adr Network sender
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_SEND_NET))
	{
		//Val network sup a 15, complement adr
		if( atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_NET)) > VAL_MAX_NETWORK_GATE )
		{
			pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1]   = 0;//VAL_MAX_NETWORK_GATE;
		 
			//Pour le rajout de l'extension
			usBytExt += 2;

			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2] = 0x01+0x20;
		}
		else
		{
			pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1] = atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_NET)) ;
			pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1] = pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1] << 4;
		}
	}
    else
        pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1]  = 0;

	//Adr Gate sender
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_SEND_GATE))
	{
		//Val gate sup a 15, complement adr
		if( atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_GATE)) > VAL_MAX_NETWORK_GATE )
		{
			pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1]  = pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1] & 0xf0;//VAL_MAX_NETWORK_GATE;

			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0x01;

			//Pour le rajout de l'extension
			usBytExt += 2;
		}
		else
		{
			pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_GATE));		 
		}
	}
    else
        pucFrame[XIP_LPDU_OFFSET_SENDER_ADDR + 1] = ucGate;

	//* ADDR DESTI

	//Adr station sender
	if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_DEST_STAT))
        pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_STAT));
    else
        pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR] = (char)0xFE;

	//Adr Network desti
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_DEST_NET))
	{
		//Val network sup a 15, complement adr
		if( atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_NET)) > VAL_MAX_NETWORK_GATE )
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1]  = 0;//VAL_MAX_NETWORK_GATE;

			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0x01 + 0x3;

			//Pour le rajout de l'extension
			usBytExt += 2;
		}
		else
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_NET));
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1] = pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1] << 4;
		}
	}
    else
        pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1]  = 0;

	//Adr Gate desti
    if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_DEST_GATE))
	{
		//Val gate sup a 15, complement adr
		if( atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_GATE)) > VAL_MAX_NETWORK_GATE )
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1]  = pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1] & 0xf0;//VAL_MAX_NETWORK_GATE;

			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0x01 + 0x1;

			//Pour le rajout de l'extension
			usBytExt += 2;
		}
		else
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1]  = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_GATE));
		}
	}
    else
        pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 1] = ucGate;

	//Niveau d'adressage 3 OU 5
	if( pcStr = strstr(pucEquipParam,UTE_LVL_ADDR_5) )
	{
		//MODULE & CHANNEL SENDER
		if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_SEND_MODULE))
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_MODULE));
			usBytExt += 1;
		}
		else
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0;
			usBytExt += 1;
		}
		if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_SEND_CHANNEL))
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = atoi(pcStr+strlen(UTW_PREFIXE_CONF_SEND_CHANNEL));
			usBytExt += 1;
		}
		else
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0;
			usBytExt += 1;
		}
		//MODULE & CHANNEL DESTI
		if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_DEST_MODULE))
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_MODULE));
			usBytExt += 1;
		}
		else
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0;
			usBytExt += 1;
		}
		if (pcStr = strstr(pucAddrStation,UTW_PREFIXE_CONF_DEST_CHANNEL))
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = atoi(pcStr+strlen(UTW_PREFIXE_CONF_DEST_CHANNEL));
			usBytExt += 1;
		}
		else
		{
			pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0;
			usBytExt += 1;
		}
	}

	//Bit signalant la derniere adresse d'extension
	//pucFrame[XIP_LPDU_OFFSET_DESTI_ADDR + 2 + usBytExt] = 0x08;

	*pusLenOffSetReq = usBytExt;
}

bool UtwXIP::processReceivedData( Equipment& equipment, const char *source, PDEVIO_SRV_SEND eventData )
{
	bool ret = false;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n XIP UtwXIP::processReceivedData") ;

	boost::shared_array<char> frame( new char[eventData->ulNumberOfByte * 3 + 1] );
	for ( ULONG i = 0; i < eventData->ulNumberOfByte; ++i )
	{
		sprintf( frame.get() + (i*3), "%02.2x ", eventData->abyFrame[i] );
	}
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n XIP receiving: %s", frame.get());

	USHORT usNbDataProcessed = 0;
	while ( usNbDataProcessed < eventData->ulNumberOfByte )
	{
		USHORT datalen = 0;
		USHORT usRemainingData = static_cast<USHORT>(eventData->ulNumberOfByte - usNbDataProcessed);
		PBYTE pbyStartOfData = &eventData->abyFrame[ usNbDataProcessed ];
		if ( equipment.currentMessage() == equipment.messages.end() && usRemainingData >= 12 )
		{
			// C'est le début d'une réponse
			// Transaction identifier
			UCHAR mid = pbyStartOfData[XIP_LPDU_OFFSET_DESTI_ADDR + 1];
			MessageMap::iterator mi = equipment.messages.find( mid );
			if ( mi != equipment.messages.end() )
			{
				Message &message = mi->second;

				message.protocol = EndianHelper::fromBigBytes( pbyStartOfData[XIP_LPDU_OFFSET_PROTOCOL_ID],
														pbyStartOfData[XIP_LPDU_OFFSET_PROTOCOL_ID+1] ).littleWord();

				equipment.currentMessage( mi );
				datalen = EndianHelper::fromBigBytes( pbyStartOfData[4],
														pbyStartOfData[5] ).littleWord();

				message.request->usPDULen = datalen - 6;

				USHORT usLenToCopy = datalen - 6;
				if ( usLenToCopy > usRemainingData - 12 ) // 8 : header + function code
					usLenToCopy = usRemainingData - 12;
				::memcpy( message.request->aucPDU, &pbyStartOfData[ 12 ], usLenToCopy );
				message.alreadyReceived = usLenToCopy;
				usNbDataProcessed += usLenToCopy + 12;
			}
			else
			{
				USHORT len = EndianHelper::fromBigBytes( pbyStartOfData[4],
														pbyStartOfData[5] ).littleWord();
				usNbDataProcessed += len + 6;
				DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: Unexpected MID ( already received ? ) - ignoring %u bytes", len + 6 );
			}
		}
		else if ( equipment.currentMessage() != equipment.messages.end() )
		{
			// C'est la suite d'une réponse
			Message &message = equipment.currentMessage()->second;
			datalen = message.request->usPDULen + 6;
			USHORT usLenToCopy = static_cast<USHORT>(datalen - message.alreadyReceived);
			if ( usLenToCopy > usRemainingData )
				usLenToCopy = usRemainingData;
			::memcpy( message.request->aucPDU + message.alreadyReceived, pbyStartOfData, usLenToCopy );
			message.alreadyReceived += usLenToCopy;
			usNbDataProcessed += usLenToCopy;
		}
		else
		{
			usNbDataProcessed = static_cast<USHORT>(eventData->ulNumberOfByte); // Trop court, ignorer et sortir de la boucle
		}

		if ( datalen == 0 )
		{
			// requête non trouvée dans les requêtes en cours
			DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: Unexpected MID ( already received ? ) - remaining %u bytes", usRemainingData );
			equipment.clearCurrentMessage();
		}
		else
		{
			Message &message = equipment.currentMessage()->second;
			if ( datalen <= message.alreadyReceived + 6 )
			{
				if ( message.protocol == 1 )
				{
					// Datagramme complet - signaler l'interface d'echange et abandonner le message
					signalClientAndEraseMessage( equipment, equipment.currentMessage(), DEVIO_OK );
				}
				else
				{
					DevIOScreenMsg( DEVIO_SCR_RED,"\n Invalid (%u) protocol received in MBAP", message.protocol );
				}
				equipment.clearCurrentMessage();
				// variable "message" invalide après cette ligne dans ce bloc
			}
			else
			{
				allocAndStartTimer( equipment, message, EquipmentId( (const char *)eventData->aucChannelAddress, (char *)eventData->aucEquipmentCallAddress, eventData->ulControlFlag ), equipment.currentMessage()->first );
				ret = true;
			}
		}
	}

	return ret;
}

bool UtwXIP::processDisconnection( Equipment& equipment, const char *source, PDEVIO_SRV_SEND eventData )
{
	bool ret = true;
	bool send = false;
	{
		ScopedLock lock( mutexEquipments );

		EquipmentId equipmentId( (const char *)eventData->aucChannelAddress, (char *)eventData->aucEquipmentCallAddress, eventData->ulControlFlag );
		EquipmentInListPtr equipment = equipments.find( equipmentId );
		if ( !equipment.get() )
		{
			equipmentId.socket = 0;
			equipment = equipments.find( equipmentId );
		}
		send = ( equipment.get() != 0 );
		if ( send )
		{
			MessageMap::iterator mi = equipment->messages.begin();
			while ( mi != equipment->messages.end() )
			{
				DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: abort request %u", mi->first);
				if ( mi->second.request )
					mi->second.request->usPDULen = 0;
				signalClientAndEraseMessage( *equipment, mi++, DEVIO_EQUIPMENT_DISCONNECTION, DEVIO_DISCONNECTION );
			}

			DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: disconnect %s", equipmentId.channelAddress.c_str() );
			// on recevra du serveur un ordre de déconnection pour tous les équipements associés
			// à ce canal..on informe la couche applicative de l'état de déconnexion (y compris si aucune demande n'est
			// en cours..

			DevIOReqUnsollicitedCall(	(PSZ)serverName.c_str(),
										DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
										(PSZ)source,
										(PSZ)eventData->aucChannelAddress,
										(PSZ)equipment->address.c_str(),
										(PSZ)eventData->aucEquipmentCallAddress);

			equipment->clearCurrentMessage();
			equipment->messages.clear();
		}
	} // Relachement verrou

	return ret;
}

bool UtwXIP::processEventData( Equipment& equipment, const char *source, PDEVIO_SRV_SEND eventData )
{
	bool ret = false;

	switch ( eventData->sStatus.usChannel )
	{
		case DEVIO_OK:
			ret = processReceivedData( equipment, source, eventData );
			break;
		case DEVIO_DISCONNECTION:
		case DEVIO_CONNECTION:
			if ( eventData->sStatus.usEquipment == DEVIO_DISCONNECTION )
			{
				processDisconnection( equipment, source, eventData );
				ret = false;
			}
			break;
		default:
			DevIOScreenMsg( DEVIO_SCR_BLACK,"\n Lnk Event %u", eventData->sStatus.usChannel );
			break;
	}

	return ret;
}

void UtwXIP::receiveThread()
{
	while ( true )
	{
		char *name = DevIOGetNameMbxEvent( const_cast<char *>( internalName.c_str() ) );
		CHAR source[ DEVIO_NAME_LAYER + 1 ];
		USHORT rid, priority;
		ULONG id, length;
		USHORT erreur = DevIOReqWaitL( name, source, &rid, &length, &priority, &id, DEVIO_REQUEST_WAIT );

		if ( erreur == DEVIO_OK )
		{
			PDEVIO_SRV_SEND eventData = (PDEVIO_SRV_SEND)DevIOMemAlloc( length );

			if ( eventData )
			{
				erreur = DevIOReqReceiveIdL( name, source, &rid, eventData, &length, &priority, id );						
				if ( erreur == DEVIO_OK )
				{
					switch( rid )
					{
						case DEVIO_RID_EVENT_CHANNEL:
						{
							UtwXIP::global()->eventManager.pushEvent( new EventChannel( source, length, eventData ) );
							eventData = 0;
							break;
						}
					}
						
				}

				if ( eventData != 0 )
					DevIOMemFree( (PCHAR)eventData );
			}
		}
	}
}

Message::~Message()
{
	if ( timerOk )
		DevIOTimerDesalloc( timerId );
	if ( request )
		DevIOMemFree( (PCHAR)request );
}

void Equipment::currentMessage( const MessageMap::iterator &ii )
{
	m_currentMessage = ii;
}

void Equipment::clearCurrentMessage()
{
	m_currentMessage = messages.end();
}

UtwXIP::Ptr UtwXIP::m_holder;
UtwXIP::Ptr UtwXIP::global()
{
	if (!m_holder.get())
		m_holder.reset(new UtwXIP);
	return m_holder;
}
