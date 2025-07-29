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
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "ActionIncomingCallLacbus.h"
#include "ModbusSender.h"
#include "UISerializer.h"
#include "EventModbus.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {

const char *ActionIncomingCallLacbus::UnknownAddress = "?IncomingCall";

// class ActionIncomingCall
ActionIncomingCallLacbus::ActionIncomingCallLacbus(Equipment & equipment, ULONG s)
	: Action( equipment )
	, m_historicalHandle( 0 )
	, m_signaled( false )
	, m_callback( false )
	, m_connectSocket( s )
{
}

ActionIncomingCallLacbus::~ActionIncomingCallLacbus()
{
	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord( m_historicalHandle, DEVIO_OK );
	}
}

std::string ActionIncomingCallLacbus::traceName() const
{
	return "processing LACBUS-RTU incoming call";
}

USHORT ActionIncomingCallLacbus::connectModbus()
{
	m_connectRequest.reset( new DEVIO_SRV_IOCTRL_EQUIPMENT );

	m_connectRequest->usNumberOfEquipment = 1;
	m_connectRequest->sHeader.ulTimeOut = 20000; // par défaut vingt secondes
	m_connectRequest->sHeader.usNumberOfRetry = 2;
	strcpy((PSZ)m_connectRequest->sEquipment[0].aucAddress,(PSZ)m_equipmentAddress.c_str());
	strcpy((PSZ)m_connectRequest->sEquipment[0].aucParameters,"");
	strcpy((PSZ)m_connectRequest->sEquipment[0].aucEquipmentCallAddress,m_equipment.equipmentCallAddress().c_str());
	strcpy((PSZ)m_connectRequest->sHeader.aucChannelInterface,(PSZ)m_equipment.id.channelInterface.c_str());
	strcpy((PSZ)m_connectRequest->sHeader.aucChannelAddress,(PSZ)m_equipment.id.channelAddress.c_str());

	m_connectRequest->sEquipment[0].ulTimeOut = Interface::global().defaultTimeout();
	m_connectRequest->sEquipment[0].usMaxRetry = Interface::global().defaultMaxRetry();

	m_connectRequest->sIoCtrl.usClass = DEVIO_CNX  ;
	m_connectRequest->sIoCtrl.usFunction = DEVIO_CNX_UNSOLLICITED;


	// Connecter la couche basse modbus
	DEVIOIEDLLCNX sCnx;
	memset( &sCnx, 0, sizeof sCnx );
	m_equipment.setEquipmentCallAddress( m_connectRequest->sEquipment[0].aucEquipmentCallAddress );
	sCnx.byModbusAddress = m_equipment.modbusAddress();
	sCnx.psEqCnx = m_connectRequest.get();
	sCnx.ulSocket = m_connectSocket;

	return Interface::global().getModbusDll( m_equipment.id.channelInterface ).modbusDllFctCnxDcnx(DEVIO_CNX, &sCnx);
}

Action::Result ActionIncomingCallLacbus::start()
{
	m_equipmentAddress = m_equipment.id.equipmentAddress;
	m_equipment.setConnected(true);
	m_equipment.incomingConnection(true);
	return StillActive;
}

Action::Result ActionIncomingCallLacbus::processEvent(const EventTimerEquipment & event)
{
	m_actionSendUI_F.reset( new ActionSendUI_F(m_equipment) );
	return startSubAction( castDevIOSharedPtr(m_actionSendUI_F) );
}

Action::Result ActionIncomingCallLacbus::processEvent(const EventModbus & event)
{
	if ( m_actionSendUI_F.get() )
	{
		DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
									DEVIO_RID_REQUEST_DISCONNECTION,
									(PSZ)m_equipment.id.channelInterface.c_str(),
									(PSZ)m_equipment.id.channelAddress.c_str(),
									(PSZ)m_equipment.equipmentParameters().c_str(),
									"" );
		m_equipment.setConnected(false);
		return Completed;
	}
	if ( event.m_pModbusEvent->sStatus.usChannel == DEVIO_DISCONNECTION )
	{
		if ( m_signaled )
		{
			DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
										(PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										(PSZ)m_equipmentAddress.c_str(),
										"" );
			m_signaled = false;
		}
		if (m_callback)
		{
			EquipmentId equipmentId(
				m_equipment.id.channelInterface.c_str(),
				m_equipment.id.channelAddress.c_str(),
				m_equipmentAddress.c_str());


			EquipmentAutoErasePtr equipmentOut = Interface::global().equipments.find(equipmentId);
			if (equipmentOut)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment (%s) Already Output Connection (socket: %lu)") % equipmentId% equipmentOut->socket();
				DEVIOIEDLLCNX sCnx;
				memset(&sCnx, 0, sizeof sCnx);
				sCnx.byModbusAddress = equipmentOut->modbusAddress();
				sCnx.ulSocket = equipmentOut->socket();
				PDEVIO_SRV_IOCTRL_EQUIPMENT psEqCnx = 0;
				psEqCnx = new DEVIO_SRV_IOCTRL_EQUIPMENT;
				memset(psEqCnx, 0, sizeof(DEVIO_SRV_IOCTRL_EQUIPMENT));
				equipmentOut->id.channelInterface.copy((PSZ)psEqCnx->sHeader.aucChannelInterface, DEVIO_NAME_LAYER + 1);
				equipmentOut->id.channelAddress.copy((PSZ)psEqCnx->sHeader.aucChannelAddress, DEVIO_LEN_ADDRESS + 1);
				equipmentOut->equipmentCallAddress().copy((PSZ)psEqCnx->sEquipment[0].aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS + 1);
				equipmentOut->id.equipmentAddress.copy((PSZ)psEqCnx->sEquipment[0].aucAddress, DEVIO_LEN_ADDRESS_EQUIPMENT + 1);
				sCnx.psEqCnx = psEqCnx;
				USHORT usErreur = Interface::global().getModbusDll(equipmentOut->id.channelInterface).modbusDllFctCnxDcnx(DEVIO_ABORT, &sCnx);
				if (usErreur == DEVIO_OK)
					DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment (%s) Abort Modbus Message") % equipmentId;
				if (psEqCnx != 0)
					delete psEqCnx;
			}
			else
				m_equipment.renameTo(equipmentId);

			DevIOReqUnsollicitedCallback((PSZ)Interface::global().serverName().c_str(),
				(PSZ)m_equipment.id.channelInterface.c_str(),
				(PSZ)m_equipment.id.channelAddress.c_str(),
				(PSZ)m_equipmentAddress.c_str(),
				"",
				TRUE);
		}

		m_equipment.stopSignalingDisconnection();

		m_equipment.setConnected(false);
		return Completed;
	}

	ModbusSender mRecv( event );

	if ( mRecv.modbusAddress() != 0xFF )
	{
		m_equipment.setConnected(false);
		return Completed;
	}

	switch ( mRecv.functionCode() )
	{
	case ModbusSender::READ_REGISTERS:
	case ModbusSender::READ_REGISTERS_2:
		return processRequest( mRecv );
	case ModbusSender::WRITE_MULTIPLE_REGISTERS:
		return processIncomingUI( mRecv );
	default:
		//sendAck( mRecv, ModbusSender::ILLEGAL_FUNCTION );  ! DDOS
		m_equipment.setConnected(false);
		return Completed;
		break;
	}

	return StillActive;
}

void ActionIncomingCallLacbus::sendAck( ModbusSender &mRecv, BYTE error, USHORT address, USHORT length )
{
	ModbusSender mSend( mRecv );
	mSend.setFunctionCode( static_cast<ModbusSender::Function>( mRecv.functionCode() | ( error == ModbusSender::NO_MODBUS_ERROR ? 0 : 0x80 ) ) );
	mSend.setModbusAddress( mRecv.modbusAddress() );

	if ( error == ModbusSender::NO_MODBUS_ERROR )
	{
		mSend << address;
		mSend << length;
	}
	else
	{
		mSend << error;
	}
	mSend.send();
}

Action::Result ActionIncomingCallLacbus::processIncomingUI( ModbusSender &mRecv )
{
	USHORT address, length;
	BYTE byteLength;
	try{
		mRecv >> address >> length >> byteLength;
		if ( length * 2 != byteLength || mRecv.pduLength() != byteLength + 5 )
		{
			m_uiParser.reset();
			sendAck( mRecv, ModbusSender::ILLEGAL_DATA_VALUE );
			return StillActive;
		}

		if ( address == 0xbb8 )
		{
			m_uiParser.reset( new UIParser( true ) );
			mRecv >> *m_uiParser;
		}
		else if ( m_uiParser && address == 0xbb8 + m_uiParser->length() / 2 )
		{
			mRecv >> *m_uiParser;
		}
		else
		{
			m_uiParser.reset();
			sendAck( mRecv, ModbusSender::ILLEGAL_DATA_ADDRESS );
			return StillActive;
		}
	}
	catch ( ModbusSender::MissingData &)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for Incoming UI") % m_equipment.id ;
		return StillActive;
	}


	UIParser::Header header;
	*m_uiParser >> header;
	if ( header.length == m_uiParser->length() / 2 )
	{
		m_uiParser->setUI( header.type );

		// UI reçue
		UIParser::BlockList blocks;
		try {
			while ( true )
			{
				UIParser::BlockPtr block;
				*m_uiParser >> block;
				blocks.push_back( block );
			}
		}
		catch ( UIParser::MissingData & )
		{
			// End of unit.
		}
		catch ( UIParser::UnknownBlock &b )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Unknown or malformed block %c - length %u") % m_equipment.id % b.type() % b.dataLength();
			m_uiParser.reset();
			sendAck( mRecv, ModbusSender::NO_MODBUS_ERROR, address, length );
			return StillActive;
		}

		if ( header.type == 'V' )
			processUI_V( header.localStationNr, blocks, false );
		else if ( header.type == 'G' )
			processUI_V( header.localStationNr, blocks, m_callback = true ); // Bloc D traité aussi par UI V
		// else non traité mais acquité

		for ( UIParser::BlockList::iterator bi = blocks.begin(); bi != blocks.end(); ++bi )
		{
			(*bi)->sendUnsolicited( m_equipment );
		}
	}
	else if ( header.length > m_uiParser->length() / 2 )
		m_uiParser->rewind( sizeof header ); // UI non complète
	else
	{
		m_uiParser.reset();
		sendAck( mRecv, ModbusSender::ILLEGAL_DATA_ADDRESS );
		return StillActive;
	}

	sendAck( mRecv, ModbusSender::NO_MODBUS_ERROR, address, length );

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord( m_historicalHandle, DEVIO_OK );
		m_historicalHandle = 0;
	}

	return StillActive;
}

void ActionIncomingCallLacbus::setupHistoricalRequest()
{
	if ( !m_historicalHandle )
	{
		DEVIO_SRV_HISTORICAL historicalRequest;
		memset( &historicalRequest, 0, sizeof(historicalRequest) );

		historicalRequest.hEquipmentHandle = DEVIO_NO_HANDLE;
		m_equipmentAddress.copy( (PSZ) historicalRequest.aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );

		historicalRequest.hHandle = DEVIO_NO_HANDLE;
		strcpy( (PSZ) historicalRequest.sHistorical.aucDirFileEquipment, "UI_H" );

		DevIOStartHistoricalRecord( &historicalRequest, &m_historicalHandle );
	}
}

void ActionIncomingCallLacbus::sendHistoricalRecord(bool analog, bool output, USHORT number, DevIOTime time, double value) const
{
	_DEVIO_HISTO_RECORD historicalRecord;
	memset( &historicalRecord, 0, sizeof(historicalRecord) );

	historicalRecord.usState = DEVIO_OK;
	historicalRecord.sTime = time;
	historicalRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

	// Envoyer la valeur de l'item au serveur DevIO
	Equipment::formatLacbusAddress( number, analog, output ).copy( (PSZ) historicalRecord.aucDataAddress, DEVIO_LEN_ADDRESS );
	strcpy( (PSZ)historicalRecord.aucBlocAddress, Interface::global().ihdc() ? "UI_H" : "UI_I" );
	historicalRecord.usObjectType = analog ? DEVIO_DATA_DOUBLE : DEVIO_DATA_BOOL;
	if ( analog )
		historicalRecord.sValue.d = value;
	else
		historicalRecord.sValue.b = ( value == 0.0 ? FALSE : TRUE );

	DevIOSetHistoricalRecord( m_historicalHandle, historicalRecord );
}

void ActionIncomingCallLacbus::processUI_V( USHORT modbusAddress, UIParser::BlockList &blocks, bool callback )
{
	for ( size_t i = 0; i < blocks.size(); ++i )
	{
		UIParser::BlockPtr b = blocks[ i ];
		switch ( b->type() )
		{
		case 'D':
		{
			UIParser::Block_DL *bd = static_cast<UIParser::Block_DL *>( b.get() );

			if (Interface::global().useSerialNumber() && (bd->serialNumber[0] != 0 || bd->serialNumber[1] != 0 ||
						bd->serialNumber[2] != 0 ||	bd->serialNumber[3] != 0 || bd->serialNumber[4] != 0))
			{
				m_equipmentAddress = Equipment::formatSerialNumber(bd->serialNumber, 5, true);
			}
			else if (!Interface::global().useSerialNumber())
			{
			std::ostringstream address;
			address << "-MOD " << (USHORT) modbusAddress
					<< " -ID1 " << bd->id1
					<< " -ID2 " << bd->id2;
			m_equipmentAddress = address.str();
			}
			else
				break; // Le S/N est dans le bloc N
				

			if ( false ) // Ne pas signaler les appels entrants des LSxx
			{
				DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
											DEVIO_RID_UNSOLLICITED_CONNECTION, 
											(PSZ)m_equipment.id.channelInterface.c_str(),
											(PSZ)m_equipment.id.channelAddress.c_str(),
											(PSZ)m_equipmentAddress.c_str(),
											"" );
				m_signaled = true;
			}

			break;
		}
		case 'N':
			if (Interface::global().useSerialNumber() && (m_equipmentAddress.empty() || m_equipmentAddress[0] == '?'))
			{
				UIParser::Block_N *bn = static_cast<UIParser::Block_N *>( b.get() );
				m_equipmentAddress = Equipment::formatSerialNumber(bn->m_data.data(), bn->m_data.size(), false);
				m_equipment.updateEquipmentAddress( m_equipmentAddress );
				connectModbus();
					

				if ( false ) // Ne pas signaler les appels entrants des LSxx
				{
					DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
												DEVIO_RID_UNSOLLICITED_CONNECTION, 
												(PSZ)m_equipment.id.channelInterface.c_str(),
												(PSZ)m_equipment.id.channelAddress.c_str(),
												(PSZ)m_equipmentAddress.c_str(),
												"" );
					m_signaled = true;
				}
			}
			break;
		case 'J':
		{
			// Rien pour l'instant
			break;
		}
		case 'B':
		{
			UIParser::Block_BL *bb = static_cast<UIParser::Block_BL *>( b.get() );

			size_t len = sizeof(DEVIO_SRV_READ) + bb->m_data.size() * sizeof( DEVIO_SRV_OBJECT );
			PDEVIO_SRV_READ psSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc( len );
			memset( psSrvRead, 0, len );

			psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE;
			psSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
			psSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE ;
			psSrvRead->hBlocHandle = DEVIO_NO_HANDLE ;
			psSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			psSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
			psSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
			strcpy(reinterpret_cast<char*>(psSrvRead->aucEquipmentAddress), m_equipmentAddress.c_str());
			strcpy( (PSZ) psSrvRead->aucBlocAddress, "UI_I" );

			DevIOTime time = DevIOTime::now();

			for ( size_t j = 0; j < bb->m_data.size(); ++j )
			{
				UIParser::Block_BL::Data &d = bb->m_data[ j ];
				Equipment::formatLacbusAddress( d.number, d.analog, d.output ).copy( (PSZ) psSrvRead->sObject[j].aucAddress, DEVIO_LEN_ADDRESS );

				if ( d.analog )
				{
					psSrvRead->sObject[j].usType = DEVIO_DATA_DOUBLE;
					psSrvRead->sObject[j].sValue.d = d.value;
				}
				else
				{
					psSrvRead->sObject[j].usType = DEVIO_DATA_BOOL;
					psSrvRead->sObject[j].sValue.b = d.value == 0.0 ? FALSE : TRUE;
				}
				psSrvRead->sObject[j].sTime = time;
				psSrvRead->sObject[j].usState = DEVIO_OK;
			}

			psSrvRead->usNumberOfData = static_cast<USHORT>(bb->m_data.size());

			// transmision des données vers le serveur
			DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
								(USHORT)DEVIO_RID_UNSOLLICITED_READ,
								(PVOID)psSrvRead,
								len,
								(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);

			DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, psSrvRead);

			DevIOMemFree((PCHAR)psSrvRead);

			break;
		}
		case 'E':
		{
			UIParser::Block_EL *be = static_cast<UIParser::Block_EL *>( b.get() );

			setupHistoricalRequest();
			for ( size_t j = 0; j < be->m_data.size(); ++j )
			{
				UIParser::Block_EL::Data &d = be->m_data[ j ];
				sendHistoricalRecord(d.analog, d.output, d.number, d.time, d.analog ? d.d : d.b ? 1.0 : 0.0);
			}
			break;
		}
		case 'H':
		{
			UIParser::Block_H *bh = static_cast<UIParser::Block_H *>( b.get() );

			setupHistoricalRequest();
			for ( size_t j = 0; j < bh->data.size(); ++j )
			{
				sendHistoricalRecord(bh->analog, bh->output, bh->number, bh->data[j].time, bh->data[j].value);
			}
			break;
		}
		case 'T':
		{
			UIParser::Block_T *bt = static_cast<UIParser::Block_T *>( b.get() );

			setupHistoricalRequest();
			for ( size_t j = 0; j < bt->data.size(); ++j )
			{
				sendHistoricalRecord(true, bt->output, bt->number, bt->data[j].time, bt->data[j].value);
			}
			break;
		}
		default:
			break;
		}
	}
}

Action::Result ActionIncomingCallLacbus::processRequest( ModbusSender &mRecv )
{
	USHORT address, length;
	try{
		mRecv >> address >> length;
	}
	catch ( ModbusSender::MissingData &)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for Incoming Request") % m_equipment.id ;
		return StillActive;
	}

	if ( ( address == CONTROL_TABLE_ADDRESS || address == CONTROL_TABLE_ADDRESS_ACK ) && length == CONTROL_TABLE_WORD_LENGTH )
	{
		ModbusSender mSend( mRecv );

		mSend << BYTE( CONTROL_TABLE_BYTE_LENGTH );
		mSend << ULONG( SERVICES_SUPPORTED ); // Date Heure présente
		mSend << USHORT( SERVICES_ADDRESS );
		mSend << USHORT( SERVICES_WORD_LENGTH );
		mSend << USHORT( 0 );
		mSend << BYTE( PROTOCOL_VERSION );
		mSend << BYTE( 0 );
		mSend << BYTE( 0 );
		mSend << BYTE( 0 );
		mSend << BYTE( 0 );
		mSend << BYTE( 0 );

		mSend.send();
	}
	else if ( address == SERVICES_ADDRESS && length == SERVICES_WORD_LENGTH )
	{
		ModbusSender mSend( mRecv );

		UISerializer uiSerializer( 'S' );

		uiSerializer << UISerializer::BlockH( DevIOTime::now() );

		uiSerializer.finalize();
		uiSerializer.getfirstbuffer();

		mSend << uiSerializer.lengthInBytes();
		mSend << UISerializer::BufferChunk( uiSerializer, 0, uiSerializer.lengthInWords() );

		mSend.send();
	}
	else
	{
		sendAck( mRecv, ModbusSender::ILLEGAL_DATA_ADDRESS );
	}

	return StillActive;
}

} }
