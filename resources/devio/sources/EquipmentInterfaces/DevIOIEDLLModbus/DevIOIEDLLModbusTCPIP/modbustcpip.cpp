
#pragma warning( disable: 4786 )

#include "modbustcpip.hpp"
#include "DevIOCreateThread.h"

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

ModbusTCPIP::ModbusTCPIP()
{
	receive_cb = 0;
	hRecThread = 0;
}

ModbusTCPIP::~ModbusTCPIP()
{
	CloseHandle( hRecThread );
}

USHORT ModbusTCPIP::initialize( PDEVIOIEDLLINIT request )
{
	internalName = (char *)request->aucInternalName;
	serverName = (char *)request->aucServerName;
	arguments = (char *)request->psInitialisation->sEquipmentInterface.aucArguments;
	receive_cb = request->CallBackReceive;
	ulTimeOut = request->psInitialisation->sEquipmentInterface.ulTimeOut;
	usMaxRetry = request->psInitialisation->sEquipmentInterface.usMaxRetry;
	ServerIsMaster = request->ServerIsMaster == FALSE ? false:true;  

	DWORD thid;
	if(!(request->IeTransmitReceive))
	{
		ThreadFn<ModbusTCPIP> threadFn1( *this, &ModbusTCPIP::receiveThread );
		hRecThread = DevIOCreateThread( 0, 0, startThread, threadFn1.copy(), 0, &thid );
	}

	return DEVIO_OK;
}

bool ModbusTCPIP::connect( const EquipmentId &key, bool s, const char *address, ULONG to, USHORT retry )
{
	bool ret = false;
	ScopedLock lock( mutexEquipments );

	EquipmentMap::iterator it = equipmentMap.find( key );
	if ( it == equipmentMap.end() )
	{
		// Ajout de l'équipement
		std::pair<EquipmentMap::iterator,bool> r = equipmentMap.insert( std::make_pair( key, new Equipment ) );
		Equipment::Ptr equipment = r.first->second;
		equipment->timeout = to;
		equipment->maxRetry = retry;
		equipment->address = address;
		equipment->server = s;
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nConnect new equipment %s - server: %d - socket %lu - timeout %lu", address, s ? 1 : 0, key.socket, to );
		ret = true;
	} else {
		// Mise à jour des paramètres
		Equipment::Ptr equipment = it->second;
		equipment->timeout = to;
		equipment->maxRetry = retry;
		equipment->address = address;
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nConnect existing equipment %s - server: %d - socket %lu - timeout %lu", address, equipment->server ? 1 : 0, key.socket, to );
		ret = true; // A enlever si equipment retire du map a la déconnexion
	}
	return ret;
}

USHORT ModbusTCPIP::connect( DEVIO_SRV_EQUIPMENT &equip, DEVIO_SRV_HEADER &header, ULONG ulSocket )
{
	if ( connect( EquipmentId( (const char *)equip.aucEquipmentCallAddress, ulSocket ), false,
					(const char *)equip.aucAddress, equip.ulTimeOut, equip.usMaxRetry ) )
	{
		// l'équipement est enregistré sur ce canal 
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n MODBUS connection for <%s><%s> on <%s><%s> socket <%lu>", 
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

USHORT ModbusTCPIP::disconnect( DEVIO_SRV_EQUIPMENT &equip, ULONG ulSocket )
{
	ScopedLock lock( mutexEquipments );

	EquipmentId key( (char *)equip.aucEquipmentCallAddress, ulSocket );
	EquipmentMap::iterator eqi = equipmentMap.find( key );
	if ( eqi != equipmentMap.end() )
	{
		Equipment::Ptr equipment = eqi->second;
		MessageMap::iterator mi = equipment->messages.begin();
		while ( mi != equipment->messages.end() )
		{
			if ( mi->second.request )
				mi->second.request->usPDULen = 0;
			signalClientAndEraseMessage( equipment, mi++, DEVIO_EQUIPMENT_DISCONNECTION, DEVIO_DISCONNECTION );
		}
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDisconnect equipment %s - server: %d", equipment->address.c_str(), equipment->server ? 1 : 0 );
		equipmentMap.erase( eqi );
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n MODBUS <%s> Disconnexion ",equip.aucAddress) ;
	}
	equip.sStatus.iFreeCodification = (INT)DEVIO_OK;
	equip.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return DEVIO_OK;
}

USHORT ModbusTCPIP::updateEquipmentAddress(PSZ szChannelInterface,
										   PSZ szChannelAddress,
										   PSZ szEquipmentCallAddress,
										   PSZ szCurrentEquipmentAddress,
										   PSZ szNewEquipmentAddress)
{
	USHORT erreur = DEVIO_NOT_FOUND;

	ScopedLock lock( mutexEquipments );

	for ( EquipmentMap::iterator eqi = equipmentMap.begin(); eqi != equipmentMap.end(); ++eqi )
	{
		if ( eqi->first.address == szEquipmentCallAddress )
		{
			// Mise à jour de l'adresse
			Equipment::Ptr equipment = eqi->second;
			equipment->address = szNewEquipmentAddress;
			erreur = DEVIO_OK;
		}
	}

	return erreur;
}

void ModbusTCPIP::signalClientAndEraseMessage( Equipment::Ptr equipment, MessageMap::iterator &mit, USHORT sEquip, USHORT sChannel )
{
	PDEVIOIEDLLSENDRECEIVE request;
	{
		ScopedLock lock( mutexEquipments );

		request = mit->second.request;
		mit->second.request = 0; // Ne pas désallouer la requête tant qu'elle n'est pas transmise

		bool currentMessage = equipment->currentMessage() == mit;
		equipment->messages.erase( mit );
		if ( currentMessage )
			equipment->clearCurrentMessage();
	} // Relachement du lock avant d'appeler la callback

	request->sStatus.usEquipment = sEquip;
	request->sStatus.usEquipmentInterface = DEVIO_OK;
	request->sStatus.usChannelInterface = DEVIO_OK;
	request->sStatus.usChannel = sChannel;

	receive_cb( request );
	DevIOMemFree( (PCHAR)request );
}

void ModbusTCPIP::timerHandler( const std::string &name, ULONG s, USHORT mid )
{
	ScopedLock lock( mutexEquipments );

	DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: MODBUS Time Out <%s,%lu>", name.c_str(), s );

	EquipmentMap::iterator eqi = equipmentMap.find( EquipmentId( name, s ) );
	if ( eqi != equipmentMap.end() )
	{
		Equipment::Ptr equipment = eqi->second;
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
					s);

#else
				USHORT erreur = DevIOLnkSend((PSZ)message.request->aucChannelInterface,
					(PSZ)message.request->aucChannelAddress,
					(PSZ)message.request->aucEquipmentCallAddress,
					DEVIO_RID_SEND_WITH_NO_ACK,
					message.data.size(),
					message.data.begin(),
					s);
#endif

				if ( erreur == DEVIO_OK )
				{
					message.retry += 1;
					DevIOTimerStart( message.timerId, false, equipment->timeout );
				}
				else
				{
					signalClientAndEraseMessage( equipment, mi, DEVIO_SYSTEM_ERROR );
				}
			}
			else
			{
				signalClientAndEraseMessage( equipment, mi, DEVIO_MAX_ECHANGES );
			}
		}
		else
		{
			DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: Timeout on unknown mid : '%s' %u", name.c_str(), mid );
		}
	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: Timeout on unknown equipment '%s'", name.c_str() );
	}
}

void ModbusTCPIP::timerHandler( USHORT tid )
{
	timerHandler( timerCookies[ tid ].equipmentName, timerCookies[ tid ].socket, timerCookies[ tid ].mid );
}

static void ModbusTimerHandler( USHORT usTimerHandle, PVOID pvCtxtTimer )
{
	static_cast<ModbusTCPIP *>( pvCtxtTimer )->timerHandler( usTimerHandle );
}

void ModbusTCPIP::allocAndStartTimer( Equipment::Ptr equipment, Message &message, const EquipmentId &key, USHORT mid )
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
	DevIOTimerStart( message.timerId, false, equipment->timeout );
}

USHORT ModbusTCPIP::send( PDEVIOIEDLLSENDRECEIVE request )
{
	USHORT erreur = DEVIO_NOT_FOUND;

	ScopedLock lock( mutexEquipments );

	EquipmentId key( (char *)request->aucEquipmentCallAddress, request->ulControlFlag );

	EquipmentMap::iterator eqi = equipmentMap.find( key );

	if ( eqi != equipmentMap.end() )
	{
		Equipment::Ptr equipment = eqi->second;

		USHORT mid;
		if ( !equipment->server )
			mid = ++equipment->lastMessageId;
		else
			mid = (ULONG)request->pvApplicationId & 0xffff;

		std::pair<MessageMap::iterator,bool> r = equipment->messages.insert( std::make_pair( mid, Message() ) );

		Message &message = r.first->second;

		// Transaction identifier
		message.data.push_back( EndianHelper::fromLittleWord( mid ).bigLowByte() );
		message.data.push_back( EndianHelper::fromLittleWord( mid ).bigHighByte() );
		// Protocol identifier, always 0
		message.data.push_back( 0 );
		message.data.push_back( 0 );
		// Length : inclu le "Unit identifier" et le "Function code" -> +2
		message.data.push_back( EndianHelper::fromLittleWord( request->usPDULen + 2 ).bigLowByte() );
		message.data.push_back( EndianHelper::fromLittleWord( request->usPDULen + 2 ).bigHighByte() );
		// Unit identifier
		message.data.push_back( request->byModbusAddress );
		// Function code
		message.data.push_back( request->byModbusFunction );
		// Data
		USHORT i;
		for ( i = 0; i < request->usPDULen; ++i )
			message.data.push_back( request->abyPDU[ i ] );

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n <%s,%lu> MODBUS IP sending: ", key.address.c_str(), key.socket) ;
		for ( i = 0; i < message.data.size(); ++i )
		{
			DevIOScreenMsg( DEVIO_SCR_BLACK, "%02.2x ", message.data[i] );
		}
#if (_MSC_VER >= 1600)
		erreur = DevIOLnkSend((PSZ)request->aucChannelInterface,
			(PSZ)request->aucChannelAddress,
			(PSZ)request->aucEquipmentCallAddress,
			DEVIO_RID_SEND_WITH_NO_ACK,
			message.data.size(),
			message.data.data(),
			request->ulControlFlag);

#else
		erreur = DevIOLnkSend((PSZ)request->aucChannelInterface,
			(PSZ)request->aucChannelAddress,
			(PSZ)request->aucEquipmentCallAddress,
			DEVIO_RID_SEND_WITH_NO_ACK,
			message.data.size(),
			message.data.begin(),
			request->ulControlFlag);
#endif

		if ( equipment->server )
		{
			equipment->messages.erase( r.first );
		}
		else if ( erreur == DEVIO_OK )
		{
			unsigned long len = sizeof( DEVIOIEDLLSENDRECEIVE );
			if ( request->usPDULen > MODBUS_MAX_BYTES_EXTENDED_PDU )
				len += ( request->usPDULen - MODBUS_MAX_BYTES_EXTENDED_PDU );

			message.request = (PDEVIOIEDLLSENDRECEIVE)DevIOMemAlloc( len );
			::memcpy( message.request, request, len );
			message.retry = 1;
			allocAndStartTimer( equipment, message, key, mid );
		}
		else
		{
			message.request = request; // Réutilisation temporaire de la requete initiale
			signalClientAndEraseMessage( equipment, r.first, DEVIO_SYSTEM_ERROR );
			message.request = 0; // à ne pas déallouer dans le destructeur car elle n'est pas à nous
		}
	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: Cannot sent to unknown equipment '%s,%lu'", key.address.c_str(), request->ulControlFlag );
	}
	return erreur;
}

void ModbusTCPIP::processReceivedData( const char *source, PDEVIO_SRV_SEND eventData )
{
	ScopedLock lock( mutexEquipments );

	// 1. retrouver l'équipement
	// 2. retrouver la requête
	// 3. déterminer si la réponse est complète
	// 4. envoyer le résultat
	EquipmentId equipmentId( (char *)eventData->aucEquipmentCallAddress, eventData->ulControlFlag );
	EquipmentMap::iterator eqi = equipmentMap.find( equipmentId );
	if ( eqi == equipmentMap.end() )
	{
		DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n ModbusTCPIP::processReceivedData: <%s,%lu> not found with this handle", equipmentId.address.c_str(), equipmentId.socket) ;
		equipmentId.socket = 0;
		eqi = equipmentMap.find( equipmentId );
		if (eqi != equipmentMap.end())
		{
			Equipment::Ptr eq = eqi->second;
			equipmentMap.erase(eqi);
			equipmentId.socket = eventData->ulControlFlag;
			eqi = equipmentMap.insert(std::make_pair(equipmentId, eq)).first;
		}
		else
			DevIOScreenMsg(DEVIO_SCR_RED, "\n ModbusTCPIP::processReceivedData: <%s,%lu> not found without handle", equipmentId.address.c_str(), equipmentId.socket);
	}

	if ( eqi != equipmentMap.end() )
	{
		Equipment::Ptr equipment = eqi->second;

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n <%s,%lu> MODBUS IP receiving: ", equipmentId.address.c_str(), equipmentId.socket) ;
		for ( ULONG i = 0; i < eventData->ulNumberOfByte; ++i )
		{
			DevIOScreenMsg( DEVIO_SCR_BLACK, "%02.2x ", eventData->abyFrame[i] );
		}
		USHORT usNbDataProcessed = 0;
		while ( usNbDataProcessed < eventData->ulNumberOfByte )
		{
			USHORT datalen = 0;
			USHORT usRemainingData = static_cast<USHORT>(eventData->ulNumberOfByte - usNbDataProcessed);
			PBYTE pbyStartOfData = &eventData->abyFrame[ usNbDataProcessed ];
			if ( equipment->currentMessage() == equipment->messages.end() && usRemainingData >= 8 )
			{
				// C'est le début d'une réponse
				// Transaction identifier
				USHORT mid = EndianHelper::fromBigBytes( pbyStartOfData[0],
														 pbyStartOfData[1] ).littleWord();
				MessageMap::iterator mi = equipment->messages.find( mid );
				if ( equipment->server )
				{
					std::pair<MessageMap::iterator,bool> r = equipment->messages.insert( std::make_pair( mid, Message() ) );
					Message &message = r.first->second;

					equipment->lastMessageId = mid;

					message.protocol = EndianHelper::fromBigBytes( pbyStartOfData[2],
															pbyStartOfData[3] ).littleWord();

					equipment->currentMessage( r.first );
					datalen = EndianHelper::fromBigBytes( pbyStartOfData[4],
															pbyStartOfData[5] ).littleWord();

					unsigned long newlen = sizeof( DEVIOIEDLLSENDRECEIVE );
					if ( datalen > MODBUS_MAX_BYTES_EXTENDED_PDU )
						newlen += ( datalen - MODBUS_MAX_BYTES_EXTENDED_PDU );

					message.request = (PDEVIOIEDLLSENDRECEIVE)DevIOMemAlloc( newlen );

					DEVIOIEDLLSENDRECEIVE &sReceiveDcnx = *message.request;
					strncpy( (char *)sReceiveDcnx.aucChannelInterface, source, sizeof sReceiveDcnx.aucChannelInterface );
					strncpy( (char *)sReceiveDcnx.aucChannelAddress, (const char *)eventData->aucChannelAddress, sizeof sReceiveDcnx.aucChannelAddress );
					strncpy( (char *)sReceiveDcnx.aucEquipmentAddress, equipment->address.c_str(), sizeof sReceiveDcnx.aucEquipmentAddress );
					strncpy( (char *)sReceiveDcnx.aucEquipmentCallAddress, (const char *)eventData->aucEquipmentCallAddress, sizeof sReceiveDcnx.aucEquipmentCallAddress );
					sReceiveDcnx.ulControlFlag = eventData->ulControlFlag;

					message.request->pvApplicationId = (PVOID)( 0x80000000 | mid );

					message.request->usPDULen = datalen - 2; // -2: unit id et code fonction non comptés dans usPDULen
					message.request->byModbusAddress = pbyStartOfData[ 6 ];
					message.request->byModbusFunction = pbyStartOfData[ 7 ];
					USHORT usLenToCopy = datalen - 2;
					if ( usLenToCopy > usRemainingData - 8 ) // 8 : header + function code
						usLenToCopy = usRemainingData - 8;
					::memcpy( message.request->abyPDU, &pbyStartOfData[ 8 ], usLenToCopy );
					message.alreadyReceived = usLenToCopy;
					usNbDataProcessed += usLenToCopy + 8;
				}
				else if ( mi != equipment->messages.end() )
				{
					Message &message = mi->second;

					message.protocol = EndianHelper::fromBigBytes( pbyStartOfData[2],
															pbyStartOfData[3] ).littleWord();

					equipment->currentMessage( mi );
					datalen = EndianHelper::fromBigBytes( pbyStartOfData[4],
															pbyStartOfData[5] ).littleWord();

					if ( datalen > message.request->usPDULen + 2 && datalen > MODBUS_MAX_BYTES_EXTENDED_PDU ) // +2: unit id et code fonction non comptés dans usPDULen
					{
						// réponse plus longue que requête, donc réallocation mémoire
						unsigned long newlen = sizeof( DEVIOIEDLLSENDRECEIVE );
						if ( datalen > MODBUS_MAX_BYTES_EXTENDED_PDU )
							newlen += ( datalen - MODBUS_MAX_BYTES_EXTENDED_PDU );
						message.request = (PDEVIOIEDLLSENDRECEIVE)DevIOMemReAlloc( message.request, newlen );
					}

					message.request->usPDULen = datalen - 2; // -2: unit id et code fonction non comptés dans usPDULen
					message.request->byModbusAddress = pbyStartOfData[ 6 ];
					message.request->byModbusFunction = pbyStartOfData[ 7 ];
					USHORT usLenToCopy = datalen - 2;
					if ( usLenToCopy > usRemainingData - 8 ) // 8 : header + function code
						usLenToCopy = usRemainingData - 8;
					::memcpy( message.request->abyPDU, &pbyStartOfData[ 8 ], usLenToCopy );
					message.alreadyReceived = usLenToCopy;
					usNbDataProcessed += usLenToCopy + 8;
					message.request->ulControlFlag = eventData->ulControlFlag;
				}
				else
				{
					USHORT len = EndianHelper::fromBigBytes( pbyStartOfData[4],
															pbyStartOfData[5] ).littleWord();
					usNbDataProcessed += len + 6;
					DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: Unexpected MID ( already received ? ) - ignoring %u bytes", len + 6 );
				}
			}
			else if ( equipment->currentMessage() != equipment->messages.end() )
			{
				// C'est la suite d'une réponse
				Message &message = equipment->currentMessage()->second;
				datalen = message.request->usPDULen + 2;
				USHORT usLenToCopy = static_cast<USHORT>(datalen - message.alreadyReceived);
				if ( usLenToCopy > usRemainingData )
					usLenToCopy = usRemainingData;
				::memcpy( message.request->abyPDU + message.alreadyReceived, pbyStartOfData, usLenToCopy );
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
				equipment->clearCurrentMessage();
			}
			else
			{
				Message &message = equipment->currentMessage()->second;
				if ( datalen <= message.alreadyReceived + 2 )
				{
					if ( message.protocol == 0 )
					{
						// Datagramme complet - signaler l'interface d'echange et abandonner le message
						signalClientAndEraseMessage( equipment, equipment->currentMessage(), DEVIO_OK );
					}
					else
					{
						DevIOScreenMsg( DEVIO_SCR_RED,"\n Invalid (%u) protocol received in MBAP", message.protocol );
					}
					equipment->clearCurrentMessage();
					// variable "message" invalide après cette ligne dans ce bloc
				}
				else
				{
					allocAndStartTimer( equipment, message, EquipmentId( (char *)eventData->aucEquipmentCallAddress, eventData->ulControlFlag ), equipment->currentMessage()->first );
				}
			}
		}
	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_RED,"\n <%s,%lu> ERROR: Data from LNK for unknown equipment", equipmentId.address.c_str(), eventData->ulControlFlag );
	}
}

void ModbusTCPIP::processIncomingCall( const char *source, PDEVIO_SRV_SEND eventData )
{
	if ( connect( EquipmentId( (const char *)eventData->aucEquipmentCallAddress, eventData->ulControlFlag ), !ServerIsMaster, "", ulTimeOut, usMaxRetry ) )
	{
		// l'équipement est enregistré sur ce canal 
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n MODBUS connection for <%s><%s> on <%s><%s>", 
											eventData->aucEquipmentCallAddress,
											"",
											source,
											eventData->aucChannelAddress );

		bool send = false;
		DEVIOIEDLLSENDRECEIVE sReceiveDcnx;
		{
			ScopedLock lock( mutexEquipments );

			EquipmentId equipmentId( (char *)eventData->aucEquipmentCallAddress, eventData->ulControlFlag );
			EquipmentMap::iterator eqi = equipmentMap.find( equipmentId );
			send = ( eqi != equipmentMap.end() );
			if ( send )
			{
				USHORT datalen = 0;
				Equipment::Ptr equipment = eqi->second;

				memset( &sReceiveDcnx, 0, sizeof sReceiveDcnx );

				strncpy( (char *)sReceiveDcnx.aucChannelInterface, source, sizeof sReceiveDcnx.aucChannelInterface );
				strncpy( (char *)sReceiveDcnx.aucChannelAddress, (const char *)eventData->aucChannelAddress, sizeof sReceiveDcnx.aucChannelAddress );
				strncpy( (char *)sReceiveDcnx.aucEquipmentAddress, equipment->address.c_str(), sizeof sReceiveDcnx.aucEquipmentAddress );
				strncpy( (char *)sReceiveDcnx.aucEquipmentCallAddress, (const char *)eventData->aucEquipmentCallAddress, sizeof sReceiveDcnx.aucEquipmentCallAddress );

				sReceiveDcnx.ulControlFlag = eventData->ulControlFlag;

				sReceiveDcnx.sStatus.usChannel = DEVIO_INCOMING_CALL;
			}
		} // Relachement verrou

		if (send)
		{
			receive_cb( &sReceiveDcnx );
		}
	}
}

void ModbusTCPIP::processDisconnection( const char *source, PDEVIO_SRV_SEND eventData )
{
	DevIOScreenMsg( DEVIO_SCR_RED,"\n ModbusTCPIP::processDisconnection <%s,%lu>", eventData->aucEquipmentCallAddress, eventData->ulControlFlag );

	bool send = false;
	DEVIOIEDLLSENDRECEIVE sReceiveDcnx;
	{
		ScopedLock lock( mutexEquipments );

		EquipmentId equipmentId( (char *)eventData->aucEquipmentCallAddress, eventData->ulControlFlag );
		EquipmentMap::iterator eqi = equipmentMap.find( equipmentId );
		if ( eqi == equipmentMap.end() )
		{
			DevIOScreenMsg(DEVIO_SCR_YELLOW, "\n ModbusTCPIP::processDisconnection: <%s,%lu> not found with this handle", equipmentId.address.c_str(), equipmentId.socket);
			equipmentId.socket = 0;
			eqi = equipmentMap.find( equipmentId );
		}
		send = ( eqi != equipmentMap.end() );
		if ( send )
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\n ModbusTCPIP::processDisconnection: <%s,%lu> eqt <%s>", equipmentId.address.c_str(), equipmentId.socket, eqi->second->address.c_str());
			Equipment::Ptr equipment = eqi->second;
			MessageMap::iterator mi = equipment->messages.begin();
			while ( mi != equipment->messages.end() )
			{
				DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: abort request %u - %lu", mi->first, (ULONG)mi->second.request->pvApplicationId );
				if ( mi->second.request )
					mi->second.request->usPDULen = 0;
				signalClientAndEraseMessage( equipment, mi++, DEVIO_EQUIPMENT_DISCONNECTION, DEVIO_DISCONNECTION );
			}

			DevIOScreenMsg( DEVIO_SCR_RED,"\n ERROR: disconnect <%s,%lu>", equipmentId.address.c_str(), equipmentId.socket );
			// on recevra du serveur un ordre de déconnection pour tous les équipements associés
			// à ce canal..on informe la couche applicative de l'état de déconnexion (y compris si aucune demande n'est
			// en cours..
			memset( &sReceiveDcnx, 0, sizeof sReceiveDcnx );

			strncpy( (char *)sReceiveDcnx.aucChannelInterface, source, sizeof sReceiveDcnx.aucChannelInterface );
			strncpy( (char *)sReceiveDcnx.aucChannelAddress, (const char *)eventData->aucChannelAddress, sizeof sReceiveDcnx.aucChannelAddress );
			strncpy( (char *)sReceiveDcnx.aucEquipmentAddress, equipment->address.c_str(), sizeof sReceiveDcnx.aucEquipmentAddress );
			strncpy( (char *)sReceiveDcnx.aucEquipmentCallAddress, (const char *)eventData->aucEquipmentCallAddress, sizeof sReceiveDcnx.aucEquipmentCallAddress );

			sReceiveDcnx.sStatus.usChannel = DEVIO_DISCONNECTION;
			sReceiveDcnx.ulControlFlag = eventData->ulControlFlag;

			equipment->clearCurrentMessage();
			equipment->messages.clear();
		}
	} // Relachement verrou
	if (send)
	{
		receive_cb( &sReceiveDcnx );
	}
}

void ModbusTCPIP::processEventData( const char *source, PDEVIO_SRV_SEND eventData )
{
	switch ( eventData->sStatus.usChannel )
	{
		case DEVIO_OK:
			processReceivedData( source, eventData );
			break;
		case DEVIO_DISCONNECTION:
		case DEVIO_CONNECTION:
			if ( eventData->sStatus.usEquipment == DEVIO_DISCONNECTION )
				processDisconnection( source, eventData );
			break;
		case DEVIO_INCOMING_CALL:
			processIncomingCall( source, eventData );
			break;
		default:
			DevIOScreenMsg( DEVIO_SCR_BLACK,"\n Lnk Event %u", eventData->sStatus.usChannel );
			break;
	}
}
void ModbusTCPIP::receive(USHORT usRid,PSZ pszSource,USHORT usLength,PDEVIO_SRV_RECEIVE psRequest)
{
	CHAR source[ DEVIO_NAME_LAYER + 1 ];
	PDEVIO_SRV_SEND eventData = (PDEVIO_SRV_SEND)DevIOMemAlloc( usLength );
	if ( eventData )
	{
		memcpy(source,pszSource,DEVIO_NAME_LAYER + 1);
		memcpy(eventData,psRequest,usLength);
		switch( usRid )
		{
			case DEVIO_RID_EVENT_CHANNEL:
			{
				processEventData( source, eventData );
				break;
			}
		}
		DevIOMemFree( (PCHAR)eventData );
	}
}
void ModbusTCPIP::receiveThread()
{
	while ( true )
	{
		char *name = DevIOGetNameMbxEvent( const_cast<char *>( internalName.c_str() ) );
		CHAR source[ DEVIO_NAME_LAYER + 1 ];
		USHORT rid, length, priority;
		ULONG id;
		USHORT erreur = DevIOReqWait( name, source, &rid, &length, &priority, &id, DEVIO_REQUEST_WAIT );

		if ( erreur == DEVIO_OK )
		{
			PDEVIO_SRV_SEND eventData = (PDEVIO_SRV_SEND)DevIOMemAlloc( length );

			if ( eventData )
			{
				erreur = DevIOReqReceiveId( name, source, &rid, eventData, &length, &priority, id );						
				if ( erreur == DEVIO_OK )
				{
					switch( rid )
					{
						case DEVIO_RID_EVENT_CHANNEL:
						{
							processEventData( source, eventData );
							break;
						}
					}
						
				}

				DevIOMemFree( (PCHAR)eventData );
			}
		}
	}
}

ModbusTCPIP::Equipment::~Equipment()
{
}

ModbusTCPIP::Message::~Message()
{
	if ( timerOk )
		DevIOTimerDesalloc( timerId );
	if ( request )
		DevIOMemFree( (PCHAR)request );
}

void ModbusTCPIP::Equipment::currentMessage( const MessageMap::iterator &ii )
{
	m_currentMessage = ii;
}

void ModbusTCPIP::Equipment::clearCurrentMessage()
{
	m_currentMessage = messages.end();
}
